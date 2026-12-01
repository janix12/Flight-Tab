#pragma once
#include "firmware_version.h"
static uint32_t splashUntil;
static void showSplash(){
  pixels.fillScreen(uint16_t(0x1106));
  pixels.setTextDatum(lgfx::textdatum_t::middle_center);
  pixels.setTextColor(uint16_t(0x7f17));
  pixels.drawString("Flight Tab",appWidth/2,appHeight/2-25,&faces[titleFont]);
  pixels.setTextColor(uint16_t(0xffff));
  pixels.drawString("M5Stack Tab5   /   v" FW_VERSION,appWidth/2,appHeight/2+46,&faces[tabletFont]);
  pixels.pushSprite(&panel,0,0);
  splashUntil=millis()+2500;
}
