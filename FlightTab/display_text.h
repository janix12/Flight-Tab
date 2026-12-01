#pragma once

static FontIndex uiFont(int font){
  switch(font){case 1:return smallFont;case 4:return titleFont;case 6:return clockFont;default:return normalFont;}
}
static int textSpan(const String &s,FontIndex font){
  return (pixels.textWidth(s,&faces[font])+uiScale-1)/uiScale;
}
static int labelWidth(const String &s,int font){return textSpan(s,uiFont(font));}
static int nextCharEnd(const String &s,int at){
  ++at;
  while(at<int(s.length()) && (uint8_t(s[at])&0xc0)==0x80)++at;
  return at;
}
static int labelPrefixBytes(const String &s,int font,int available){
  int first=0;
  while(first<int(s.length())){
    int end=nextCharEnd(s,first);
    if(labelWidth(s.substring(0,end),font)>available)break;
    first=end;
  }
  return first;
}
static String fitText(const String &s,int font,int width){
  if(labelWidth(s,font)<=width)return s;
  const String dots="...";
  return s.substring(0,labelPrefixBytes(s,font,width-labelWidth(dots,font)))+dots;
}
static String editorLine(const String &s,int width){
  int first=0;
  while(first<int(s.length()) && labelWidth(s.substring(first)+"_",2)>width)first=nextCharEnd(s,first);
  return s.substring(first)+"_";
}
static void nativeText(int x,int y,const String &s,uint16_t color,FontIndex font,lgfx::textdatum_t anchor){
  pixels.setTextColor(color);
  pixels.setTextDatum(anchor);
  pixels.drawString(s,x,y,&faces[font]);
}
static void label(int x,int y,const String &s,uint16_t color=ink,int font=2){
  // The upstream y positions mark a line box. Align its center with the native face.
  const int line=font==1?10:font==4?27:font==6?48:18;
  nativeText(x*uiScale,y*uiScale+line*uiScale/2,s,color,uiFont(font),lgfx::textdatum_t::middle_left);
}
static void centeredLabel(int x,int y,int w,int h,const String &s,uint16_t color,int font=2){
  nativeText((2*x+w)*uiScale/2,(2*y+h)*uiScale/2,s,color,uiFont(font),lgfx::textdatum_t::middle_center);
}
static void mapLabel(int x,int y,const String &s,uint16_t color=ink,int font=2){
  nativeText(x*uiScale,y*uiScale,s,color,font==1?mapFont:normalFont,lgfx::textdatum_t::top_left);
}
