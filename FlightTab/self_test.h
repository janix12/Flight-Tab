#pragma once
struct BenchResults {bool active;unsigned taps;int x,y;};
static BenchResults bench;
static constexpr int touchTargets[][2]={{90,108},{1188,138},{1092,594}};
static unsigned targetIndex;
static void benchTouch(int x,int y){
  ++bench.taps;bench.x=x;bench.y=y;
  if(targetIndex>=3)return;
  const int dx=x-touchTargets[targetIndex][0],dy=y-touchTargets[targetIndex][1];
  Serial.printf("BENCH touch target=%u offset=%d,%d\n",targetIndex+1,dx,dy);
  if(abs(dx)<=42 && abs(dy)<=42)++targetIndex;
}
static void benchReport(){
  Serial.printf("BENCH Tab5 panel=%dx%d touch=%d taps=%u xy=%d,%d PSRAM=%u SHT30=%d QMP6988=%d T=%.2f RH=%.2f hPa=%.2f\n",
    panel.width(),panel.height(),touchOK,bench.taps,bench.x,bench.y,ESP.getPsramSize(),shtOK,baroOK,temperature,humidity,pressure);
}
static void benchStart(){bench={true,0,0,0};targetIndex=0;benchReport();dirty=true;}
static void benchScreen(){
  screen.fillSprite(bg);
  label(9,8,tr("Tab5 hardverteszt","Tab5 hardware test"),mint,4);
  label(10,60,String(panel.width())+" x "+panel.height()+" / "+String(ESP.getPsramSize()/1048576)+" MiB PSRAM");
  label(10,95,String("ENV III   ")+number(temperature,1)+" C   "+number(humidity,1)+" %");
  label(10,127,number(pressure,1)+" hPa");
  label(10,160,String("Touch   ")+bench.taps+"   ("+bench.x+", "+bench.y+")");
  if(targetIndex<3){
    const int x=touchTargets[targetIndex][0]/uiScale,y=touchTargets[targetIndex][1]/uiScale;
    screen.drawCircle(x,y,11,mint);screen.drawFastHLine(x-6,y,13,mint);screen.drawFastVLine(x,y-6,13,mint);
    label(10,180,tr("Koppints a célkereszt közepére","Tap the centre of the crosshair"),mint);
  }else label(10,180,tr("Mindhárom érintés érzékelve","All three touches detected"),mint);
  cancelButton.draw(tr("Vissza","Back"),bg,muted,ink);
  presentScreen();
}
