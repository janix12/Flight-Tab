#pragma once
#include <esp_http_client.h>
#include <esp_ota_ops.h>
#include "weather_roots.h"

// This fork has no published Tab5 OTA feed.
static void updateBack(){updateScreen=false;dirty=true;}
static void updateTouch(int x,int y){if(cancelButton.contains(x,y))updateBack();}
static void drawUpdateScreen(){
  label(10,40,"Flight Tab / M5Stack Tab5",mint,4);
  label(10,95,String("v")+FW_VERSION,ink);
  label(10,133,tr("Frissítés USB-n","Update over USB"),muted);
  cancelButton.draw(tr("Vissza","Back"),bg,muted,ink);
}
