#pragma once

// Render at native resolution. Map coordinates have the same scale on both axes.
constexpr int uiScale=3, appWidth=1280, appHeight=720, formWidth=320;
constexpr int viewWidth=(appWidth+uiScale-1)/uiScale;
static M5Canvas pixels(&M5.Display);
struct Tab5Canvas {
  static void fillSprite(uint16_t c){pixels.fillScreen(c);}
  static void fillRect(int x,int y,int w,int h,uint16_t c){pixels.fillRect(3*x,3*y,3*w,3*h,c);}
  static void drawPixel(int x,int y,uint16_t c){fillRect(x,y,1,1,c);}
  static void drawFastHLine(int x,int y,int w,uint16_t c){fillRect(x,y,w,1,c);}
  static void drawFastVLine(int x,int y,int h,uint16_t c){fillRect(x,y,1,h,c);}
  static void drawLine(int x,int y,int x2,int y2,uint16_t c){pixels.drawWideLine(3*x+1,3*y+1,3*x2+1,3*y2+1,1.1f,c);}
  static void fillCircle(int x,int y,int r,uint16_t c){pixels.fillSmoothCircle(3*x+1,3*y+1,3*r,c);}
  static void drawCircle(int x,int y,int r,uint16_t c){
    pixels.drawCircle(3*x+1,3*y+1,3*r,c);pixels.drawCircle(3*x+1,3*y+1,3*r-1,c);
  }
  static void fillRoundRect(int x,int y,int w,int h,int r,uint16_t c,int trimPx=0){pixels.fillSmoothRoundRect(3*x,3*y,3*w-trimPx,3*h,3*r,c);}
  static void drawRoundRect(int x,int y,int w,int h,int r,uint16_t c){
    pixels.drawRoundRect(3*x,3*y,3*w,3*h,3*r,c);
    pixels.drawRoundRect(3*x+1,3*y+1,3*w-2,3*h-2,3*r-1,c);
  }
  static void fillTriangle(int x,int y,int x2,int y2,int x3,int y3,uint16_t c){
    pixels.fillTriangle(3*x+1,3*y+1,3*x2+1,3*y2+1,3*x3+1,3*y3+1,c);
  }
  static void setClipRect(int x,int y,int w,int h){pixels.setClipRect(3*x,3*y,3*w,3*h);}
  static void clearClipRect(){pixels.clearClipRect();}
};
static Tab5Canvas screen;

extern "C" const uint8_t barlow24[],barlow30[],barlow33[],barlow45[],barlow72[],barlow138[];
enum FontIndex { mapFont,tabletFont,smallFont,normalFont,titleFont,clockFont,fontCount };
static lgfx::VLWfont faces[fontCount];
static lgfx::PointerWrapper fontData[fontCount];
static bool loadTab5Fonts(){
  const uint8_t *data[]={barlow24,barlow30,barlow33,barlow45,barlow72,barlow138};
  for(int i=0;i<fontCount;++i){
    fontData[i].set(data[i]);
    if(!faces[i].loadFont(&fontData[i]))return false;
  }
  return true;
}
