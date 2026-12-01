#pragma once
static void savedBack(){
  notice="";
  if(wifiScreen==WifiScreen::forget)wifiScreen=WifiScreen::detail;
  else if(wifiScreen==WifiScreen::detail)wifiScreen=WifiScreen::list;
  else wifiScreen=WifiScreen::closed;
}
static void savedAction(){
  if(!wifiBook.count || savedIndex>=wifiBook.count)return;
  notice="";
  switch(wifiScreen){
    case WifiScreen::list:wifiScreen=WifiScreen::detail;break;
    case WifiScreen::detail:
      if(joinSaved(savedIndex))wifiScreen=WifiScreen::closed;
      else notice=tr("Mentési hiba","Save failed");
      break;
    case WifiScreen::forget:
      if(forgetSaved(savedIndex)){
        savedIndex=max(0,min(savedIndex,int(wifiBook.count)-1));wifiScreen=WifiScreen::list;
      }else notice=tr("Törlési hiba","Could not remove");
      break;
    default:break;
  }
}
static void drawWifiBook(){
  label(10,36,tr("Mentett hálózatok","Saved networks"),mint,2);
  if(wifiScreen==WifiScreen::list){
    int top=savedIndex/4*4;
    if(!wifiBook.count)label(10,76,tr("Még nincs mentett hálózat.","No saved networks yet."),muted);
    for(int i=top;i<min(top+4,int(wifiBook.count));i++){
      int y=62+(i-top)*28;
      screen.fillRoundRect(8,y-2,viewWidth-16,26,4,i==savedIndex?grid:land);
      String name=wifiBook.entries[i].ssid;
      if(WiFi.status()==WL_CONNECTED && WiFi.SSID()==name)screen.fillCircle(16,y+10,4,mint);
      label(27,y+2,fitText(name,2,viewWidth-71));
      chevron(viewWidth-27,y+11,i==savedIndex?mint:muted);
    }
    if(wifiBook.count>4){
      pill(8,173,50,24);centeredLabel(8,173,50,24,"<",ink);
      centeredLabel(58,173,viewWidth-116,24,String(top/4+1)+" / 2",muted,1);
      pill(viewWidth-58,173,50,24);centeredLabel(viewWidth-58,173,50,24,">",ink);
    }
    saveButton.draw(tr("Új hálózat","Add network"),mint,mint,bg);
  }else{
    String name=wifiBook.entries[savedIndex].ssid;
    label(10,66,fitText(name,2,viewWidth-20),ink);
    if(wifiScreen==WifiScreen::forget)
      label(10,108,tr("Törlöd ezt a mentett hálózatot?","Forget this saved network?"),amber);
    else{
      label(10,102,WiFi.status()==WL_CONNECTED && WiFi.SSID()==name?tr("Kapcsolódva","Connected"):
            tr("Mentve","Saved"),muted);
      pill(saveButton.left,141,EditorButton::width,31);centeredLabel(saveButton.left,141,EditorButton::width,31,tr("Törlés...","Forget..."),amber);
      pill(cancelButton.left,141,EditorButton::width,31);centeredLabel(cancelButton.left,141,EditorButton::width,31,tr("Új jelszó","New password"),mint);
    }
    if(notice.length())label(10,174,notice,amber);
    else label(10,174,String("Tab5 MAC   ")+WiFi.macAddress(),muted,1);
    saveButton.draw(wifiScreen==WifiScreen::forget?tr("Törlés","Forget"):tr("Csatlakozás","Connect"),mint,mint,bg);
  }
  cancelButton.draw(wifiScreen==WifiScreen::forget?tr("Mégse","Cancel"):tr("Vissza","Back"),bg,muted,ink);
}
static void savedTouch(int x,int y){
  if(cancelButton.contains(x,y)){savedBack();return;}
  if(wifiScreen==WifiScreen::list){
    if(saveButton.contains(x,y)){
      wifiScreen=WifiScreen::closed;field=SSID;editing=true;edit="";pickedAuth=-1;pickedSsid="";notice="";
      openNetworkPicker();
    }else if(y>=173 && y<197 && wifiBook.count>4 && ((x>=8 && x<58) || (x>=viewWidth-58 && x<viewWidth-8)))savedIndex=savedIndex<4?4:0;
    else if(x>=8 && x<viewWidth-8 && y>=60 && y<172){
      int i=savedIndex/4*4+(y-60)/28;
      if(i<wifiBook.count){savedIndex=i;savedAction();}
    }
  }else if(saveButton.contains(x,y))savedAction();
  else if(wifiScreen==WifiScreen::detail && x>=saveButton.left && x<saveButton.left+EditorButton::width && y>=141 && y<172)wifiScreen=WifiScreen::forget;
  else if(wifiScreen==WifiScreen::detail && x>=cancelButton.left && x<cancelButton.left+EditorButton::width && y>=141 && y<172){
    pickedSsid=wifiBook.entries[savedIndex].ssid;pickedAuth=-1;
    field=PASS;edit="";notice="";editing=true;wifiScreen=WifiScreen::closed;
  }
}
