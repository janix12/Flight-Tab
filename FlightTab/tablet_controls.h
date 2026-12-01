#pragma once

constexpr int keyboardRows=4;
static bool tabletEditor(){
  return page==2 && editing && !choosingNetwork && !menuOpen && !sleeping &&
         !bench.active && !calibrating && !mapPrompt && !mapUpdate::showProgress;
}
static bool sideControls(){
  return page==1 && !sleeping && !bench.active && !calibrating;
}
static const char *keyRow(int row){
  static const char *letters[]={"qwertyuiop","asdfghjkl","zxcvbnm"};
  static const char *hungarian[]={"qwertzuiopőú","asdfghjkléáű","yxcvbnmíöüó"};
  static const char *hungarianUpper[]={"QWERTZUIOPŐÚ","ASDFGHJKLÉÁŰ","YXCVBNMÍÖÜÓ"};
  static const char *numbers[]={"12345","67890",".,:-+/"};
  static const char *symbols[]={"!@#$%^&*()",R"keys(-_=+[]{}<>|\)keys",R"keys(;:'",./?`~)keys"};
  if(keyLayer==KeyLayer::numbers)return numbers[row];
  if(keyLayer==KeyLayer::symbols)return symbols[row];
  if(!english())return upperKeys?hungarianUpper[row]:hungarian[row];
  return letters[row];
}
static void tabletButton(int x,int y,int w,int h,const String &title,bool accent=false){
  panel.fillRoundRect(x+3,y+3,w-6,h-6,8,accent?mint:land);
  panel.setTextColor(accent?bg:ink);
  panel.setTextDatum(lgfx::textdatum_t::middle_center);
  panel.drawString(title,x+w/2,y+h/2);
}
static void keyboardRow(int row,int touchX=-1){
  const bool characters=row<keyboardRows-1;
  const String chars=characters?keyRow(row):"";
  int count=characters?0:7;
  for(int pos=0;pos<int(chars.length());pos=nextCharEnd(chars,pos))++count;
  int start=0;
  const int w=panel.width(),pitch=(panel.height()-keyboardTop)/keyboardRows;
  for(int i=0;i<count;i++){
    int left=w*i/count,right=w*(i+1)/count;
    int end=characters?nextCharEnd(chars,start):0;
    String glyph=chars.substring(start,end);
    start=end;
    if(touchX>=0 && (touchX<left || touchX>=right))continue;
    if(upperKeys && keyLayer==KeyLayer::letters && english())glyph.toUpperCase();
    if(touchX>=0){
      if(characters){
        if(glyph.length()==1)key(glyph[0]);
        else if(edit.length()+glyph.length()<=64){
          if(field==SSID)pickedAuth=-1;
          edit+=glyph;
        }
      }
      else switch(i){
        case 0:keyLayer=keyLayer==KeyLayer::numbers?KeyLayer::letters:KeyLayer::numbers;break;
        case 1:keyLayer=keyLayer==KeyLayer::symbols?KeyLayer::letters:KeyLayer::symbols;break;
        case 2:upperKeys=!upperKeys;keyLayer=KeyLayer::letters;break;
        case 3:key(' ');break;
        case 4:key(8);break;
        case 5:key(27);break;
        case 6:key(13);break;
      }
      dirty=true;return;
    }
    const char *actions[]={keyLayer==KeyLayer::numbers?"ABC":"123",keyLayer==KeyLayer::symbols?"ABC":"#+=",upperKeys?"abc":"A/a",tr("Szóköz","Space"),
                           tr("Törlés","Delete"),tr("Mégse","Cancel"),tr("Mentés","Save")};
    tabletButton(left,keyboardTop+row*pitch,right-left,pitch,characters?glyph:String(actions[i]),!characters && i==6);
  }
}
static void drawTabletControls(){
  const int sideX=formWidth*uiScale,w=panel.width()-sideX;
  const bool editor=tabletEditor();
  // Redraw only when controls change. The map refreshes independently.
  const unsigned state=unsigned(page)|(unsigned(editor)<<3)|(unsigned(choosingNetwork)<<4)|
    (unsigned(upperKeys)<<5)|(unsigned(keyLayer)<<14)|(unsigned(sleeping)<<7)|
    (unsigned(bench.active)<<8)|(unsigned(mapPrompt || mapUpdate::showProgress)<<9)|
    (unsigned(english())<<10)|(unsigned(cfg[THEME].toInt())<<11);
  static unsigned previous=UINT_MAX;
  if(previous==state)return;
  previous=state;
  if(!editor && !sideControls())return;
  if(editor){
    panel.setFont(&faces[normalFont]);
    panel.fillRect(0,keyboardTop,panel.width(),panel.height()-keyboardTop,bg);
    for(int row=0;row<keyboardRows;row++)keyboardRow(row);
    return;
  }
  panel.setFont(&faces[tabletFont]);
  panel.fillRect(sideX,0,w,panel.height(),bg);
  panel.setTextDatum(lgfx::textdatum_t::top_left);
  panel.setTextColor(mint);
  panel.drawString("Flight Tab",sideX+20,26);
  panel.setTextColor(muted);
  panel.drawString("M5Stack Tab5",sideX+20,64);
  if(!mapPrompt && !mapUpdate::showProgress){
    for(int i=0;i<6;i++)tabletButton(sideX+6,116+i*78,w-12,70,menuTitle(i),menuPages[i]==page);
  }
}
static void handleTabletTouch(bool down,int x,int y){
  static bool held=false,appGesture=false;
  static int lastX,lastY;
  if(calibrating){
    if(appGesture)touchInput(false,lastX,lastY);
    if(down && !held){interact();calibrationTap(x,y);}
    held=down;appGesture=false;return;
  }
  if(down){x=touchCorrection.x(x);y=touchCorrection.y(y);}
  if(!down && !held)return;
  if(!down){
    if(appGesture)touchInput(false,lastX,lastY);
    held=appGesture=false;return;
  }
  if(!held){
    held=true;
    if(!interact())return;
    if(bench.active){
      benchTouch(x,y);
      if(x<appWidth && cancelButton.contains(x/uiScale,y/uiScale))bench.active=false;
      dirty=true;return;
    }
    if(tabletEditor() && y>=keyboardTop){
      keyboardRow(std::min<int>(keyboardRows-1,(y-keyboardTop)*keyboardRows/(panel.height()-keyboardTop)),x);return;
    }
    if(sideControls() && x>=formWidth*uiScale){
      if(mapPrompt || mapUpdate::showProgress)return;
      if(y>=116 && y<116+6*78 && (y-116)%78<70)goPage(menuPages[(y-116)/78]);
      return;
    }
    appGesture=true;
  }
  if(appGesture){
    lastX=constrain(x/uiScale,0,viewWidth-1);lastY=constrain(y/uiScale,0,239);
    touchInput(true,lastX,lastY);
  }
}

struct TouchSample {bool down;int16_t x,y;};
static QueueHandle_t touchSamples;

// Keep contact edges even when a full map frame is being drawn. Only the UI
// task acts on touches; the sampler never modifies the active page or editor.
static void sampleTouch(void*){
  auto *controller=panel.touch();
  TouchSample previous{};
  unsigned emptyReads=0;
  for(;;){
    lgfx::touch_point_t point{};
    bool down=controller->getTouchRaw(&point,1)>0;
    if(down)panel.convertRawXY(&point,1);
    TouchSample sample{down,down?int16_t(point.x):previous.x,down?int16_t(point.y):previous.y};
    if(down)emptyReads=0;
    else if(previous.down && ++emptyReads<2){vTaskDelay(pdMS_TO_TICKS(10));continue;}
    if(sample.down!=previous.down){
      xQueueSend(touchSamples,&sample,portMAX_DELAY);
      previous=sample;
    }else if(down && (sample.x!=previous.x || sample.y!=previous.y) && uxQueueSpacesAvailable(touchSamples)>2){
      xQueueSend(touchSamples,&sample,0);
      previous=sample;
    }
    vTaskDelay(pdMS_TO_TICKS(10));
  }
}
static void startTouchSampling(){
  if(!touchOK)return;
  touchSamples=xQueueCreate(32,sizeof(TouchSample));
  if(touchSamples && xTaskCreatePinnedToCore(sampleTouch,"touch",4096,nullptr,2,nullptr,1)!=pdPASS){
    vQueueDelete(touchSamples);touchSamples=nullptr;
  }
  Serial.printf("Tab5 touch sampler=%d period_ms=10\n",touchSamples!=nullptr);
}
static void input(){
  if(!touchSamples){
    int x=0,y=0;
    const bool down=touchOK && panel.getTouch(&x,&y);
    handleTabletTouch(down,x,y);
    return;
  }
  TouchSample sample;
  while(xQueueReceive(touchSamples,&sample,0)==pdTRUE)
    handleTabletTouch(sample.down,sample.x,sample.y);
}
