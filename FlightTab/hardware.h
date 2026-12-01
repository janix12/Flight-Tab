#pragma once
#include <M5Unified.h>
#include <Wire.h>
#include <SPI.h>
#include <SdFat.h>
#include <TinyGPS++.h>
#include <QMP6988.h>
#include <esp_random.h>
#include <esp_timer.h>
#include "board.h"
#include "storage_io.h"

static auto &panel=M5.Display;
#include "tab5_canvas.h"
struct ScreenRect { int x,y,w,h; };
static bool sdInputPending;
static uint32_t sdInputAt;
constexpr int keyboardTop=360;
static bool sideControls();
static bool tabletEditor();
static void presentScreen(const ScreenRect *rects=nullptr,int count=0){
  if(rects && count){
    for(int i=0;i<count;i++){
      auto r=rects[i];
      panel.setClipRect(r.x*uiScale,r.y*uiScale,r.w*uiScale,r.h*uiScale);
      pixels.pushSprite(&panel,0,0);
    }
    panel.clearClipRect();
  }else{
    if(tabletEditor())panel.setClipRect(0,0,appWidth,keyboardTop);
    else if(sideControls())panel.setClipRect(0,0,formWidth*uiScale,appHeight);
    pixels.pushSprite(&panel,0,0);
    panel.clearClipRect();
  }
  sdInputPending=false;
  storageIO::framePending=false;
}
#include "splash.h"

static TinyGPSPlus gps;
static SdFs card;
static uint32_t cardMiB,volumeMiB,spaceEntry,freeClusters,spaceStarted,spaceReported;
static uint64_t volumeBytes;
static int64_t sdFreeBytes=-1;
static bool storageNeedsScan,sdOK,touchOK,micOK,speakerOK,shtOK,baroOK;
static float voltage=NAN,temperature=NAN,pressure=NAN,humidity=NAN;
static bool externalPower;
static int batteryLevel=-1,micPeak;
static String sensor="--",busList;
static QMP6988 barometer;
static uint32_t shtStarted;
static bool shtPresent;
static void invalidateSpace(){
  spaceEntry=0;freeClusters=0;sdFreeBytes=-1;storageNeedsScan=sdOK;
}
static bool responds(uint8_t address){
  Wire.beginTransmission(address);
  return Wire.endTransmission()==0;
}
static void startEnv(){
  int sda=M5.getPin(m5::pin_name_t::port_a_sda),scl=M5.getPin(m5::pin_name_t::port_a_scl);
  Wire.begin(sda,scl,100000);
  shtPresent=responds(0x44);
  if(shtPresent)busList="44 ";
  for(uint8_t address:{0x70,0x56}){
    if(responds(address) && barometer.begin(&Wire,address,sda,scl,100000)){
      baroOK=true;sensor="QMP6988";busList+=String(address,HEX);break;
    }
  }
  Serial.printf("Tab5 Port.A SDA=%d SCL=%d SHT30=%d QMP6988=%d\n",sda,scl,shtPresent,baroOK);
}
static uint8_t shtCrc(const uint8_t *p){
  uint8_t crc=0xff;
  for(int n=0;n<2;++n){
    crc^=p[n];
    for(int bit=0;bit<8;++bit)crc=(crc&0x80)?(crc<<1)^0x31:crc<<1;
  }
  return crc;
}
static void readSht(){
  if(!shtStarted || millis()-shtStarted<20)return;
  shtStarted=0;
  uint8_t data[6];
  shtOK=Wire.requestFrom(uint8_t(0x44),sizeof(data))==sizeof(data)
    && Wire.readBytes(data,sizeof(data))==sizeof(data)
    && shtCrc(data)==data[2] && shtCrc(data+3)==data[5];
  temperature=shtOK?-45.f+175.f*((data[0]<<8)|data[1])/65535.f:NAN;
  humidity=shtOK?100.f*((data[3]<<8)|data[4])/65535.f:NAN;
}
static void sampleEnvironment(){
  if(shtPresent && !shtStarted){
    Wire.beginTransmission(0x44);Wire.write(0x24);Wire.write(0x00);
    if(Wire.endTransmission()==0)shtStarted=millis();
    else {shtOK=false;temperature=humidity=NAN;}
  }
  pressure=baroOK?barometer.calcPressure()/100.f:NAN;
  if(pressure<300 || pressure>1200)pressure=NAN;
  int mv=M5.Power.getBatteryVoltage();
  voltage=mv>0?mv/1000.f:NAN;
  batteryLevel=M5.Power.getBatteryLevel();
  externalPower=M5.Power.getVBUSVoltage()>4000 || M5.Power.isCharging();
}
static void beep(){if(speakerOK)M5.Speaker.tone(850,110);}
static void sampleInputs(){
  static int16_t samples[128];
  if(micOK && !M5.Mic.isRecording()){
    micPeak=0;for(auto v:samples)micPeak=std::max(micPeak,abs(int(v)));
    M5.Mic.record(samples,128,16000);
  }
}
static void backlight(int light){panel.setBrightness((constrain(light,1,16)*255+8)/16);}
static cid_t mountedCid;
static bool haveMountedCid;
// No card-detect GPIO is wired on the T-Deck. A short CMD0 probe avoids
// running SdFat's full initialization timeout on every poll of an empty slot.
static bool cardResponds(){
  SPI.beginTransaction(SPISettings(400000,MSBFIRST,SPI_MODE0));
  digitalWrite(BOARD_SDCARD_CS,HIGH);
  for(int i=0;i<10;i++)SPI.transfer(0xff);
  digitalWrite(BOARD_SDCARD_CS,LOW);
  const uint8_t idle[]={0x40,0,0,0,0,0x95};
  for(uint8_t b:idle)SPI.transfer(b);
  uint8_t reply=0xff;
  for(int i=0;i<16 && (reply&0x80);i++)reply=SPI.transfer(0xff);
  digitalWrite(BOARD_SDCARD_CS,HIGH);SPI.transfer(0xff);SPI.endTransaction();
  return reply==1;
}
static uint8_t lastSdError,lastSdErrorData;
static bool retryCard,verifyRequested;
static void mountCard(){
  uint32_t sectors=0;
  uint32_t spiHz=0;
  for(uint32_t hz:{4000000u,800000u}){
    spiHz=hz;
    const bool ready=storageIO::run("card-init",[&]{
      return card.cardBegin(SdSpiConfig(BOARD_SDCARD_CS,SHARED_SPI,hz,&storageIO::spi));
    });
    sdOK=ready && storageIO::run("volume-mount",[&]{
      sectors=card.card()->sectorCount();
      return sectors && card.volumeBegin();
    });
    if(sdOK)break;
  }
  cardMiB=sectors/2048;
  haveMountedCid=sdOK && storageIO::run("card-id",[]{return card.card()->readCID(&mountedCid);},true);
  volumeBytes=sdOK?uint64_t(card.clusterCount())*card.bytesPerCluster():0;
  volumeMiB=volumeBytes/(1024*1024);
  lastSdError=card.sdErrorCode();lastSdErrorData=card.sdErrorData();
  invalidateSpace();
  Serial.printf("SD mounted=%d card_MiB=%u volume_MiB=%u error=%u/%u spi_hz=%lu\n",
                sdOK,cardMiB,volumeMiB,lastSdError,lastSdErrorData,(unsigned long)spiHz);
}
#include "storage_space.h"
static void sampleStorage(){
  if(!sdOK || !storageNeedsScan)return;
  // Writers have closed/synced their files. Yield to normal navigation and tile
  // loading after at most eight sectors, even on a nearly empty large card.
  alignas(4) static uint8_t data[4096];
  const uint8_t fat=card.fatType();
  bool bitmap=fat==FAT_TYPE_EXFAT;
  const unsigned perSector=bitmap?4096:(fat==16?256:128);
  const uint32_t entries=card.clusterCount()+(bitmap?0:2);
  if(!spaceEntry){
    spaceStarted=spaceReported=millis();
    Serial.printf("SD begin step=free-space fs=%u\n",fat);
  }
  const uint32_t n=std::min<uint32_t>(8u*perSector,entries-spaceEntry);
  // SdFat's exFAT allocator reads its bitmap from the cluster heap start.
  const uint32_t base=bitmap?card.dataStartSector():card.fatStartSector();
  bool ok=(bitmap || fat==16 || fat==32) && storageIO::run("free-space-read",[&]{
    return card.card()->readSectors(base+spaceEntry/perSector,data,(n+perSector-1)/perSector);
  },true);
  if(ok){
    freeClusters+=freeInSpaceChunk(data,fat,spaceEntry,n);
    spaceEntry+=n;
    if(spaceEntry<entries){
      if(millis()-spaceReported>=2000){
        spaceReported=millis();
        Serial.printf("SD progress step=free-space entries=%u/%u\n",spaceEntry,entries);
      }
      return;
    }
  }
  sdFreeBytes=ok?int64_t(freeClusters)*card.bytesPerCluster():-1;
  storageNeedsScan=false;
  Serial.printf("SD end step=free-space ok=%d elapsed_ms=%lu\n",ok,(unsigned long)(millis()-spaceStarted));
}
static void loadMap(bool retry=false,bool revalidate=false);

static void startBoard(int light){
  auto config=M5.config();
  config.output_power=true;
  M5.begin(config);
  if(panel.width()<panel.height())panel.setRotation(panel.getRotation()^1);
  panel.fillScreen(TFT_BLACK);
  backlight(light);
  pixels.setPsram(true);pixels.setColorDepth(16);
  if(!pixels.createSprite(appWidth,appHeight) || !loadTab5Fonts()){Serial.println("Tab5 canvas allocation failed");return;}
  showSplash();
  touchOK=panel.touch()!=nullptr;
  startEnv();
  pinMode(BOARD_SDCARD_CS,OUTPUT);digitalWrite(BOARD_SDCARD_CS,HIGH);
  SPI.begin(BOARD_SPI_SCK,BOARD_SPI_MISO,BOARD_SPI_MOSI,BOARD_SDCARD_CS);
  micOK=M5.Mic.isEnabled() && M5.Mic.begin();
  speakerOK=M5.Speaker.isEnabled() && M5.Speaker.begin();
  M5.Speaker.setVolume(64);
  sampleEnvironment();
  Serial.printf("Flight Tab Tab5 panel=%dx%d touch=%d\n",panel.width(),panel.height(),touchOK);
}
