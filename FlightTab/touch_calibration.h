#pragma once

// Coordinates are already rotated by M5GFX. Calibrate only offset and scale.
struct TouchCorrection {
  float sx=1,sy=1,dx=0,dy=0;
  bool valid() const{
    return sx>=.85f && sx<=1.15f && sy>=.85f && sy<=1.15f &&
           fabsf(dx)<=90 && fabsf(dy)<=72;
  }
  int x(int v) const{return constrain(int(lroundf(sx*v+dx)),0,appWidth-1);}
  int y(int v) const{return constrain(int(lroundf(sy*v+dy)),0,appHeight-1);}
};
static TouchCorrection touchCorrection,proposedCorrection;
struct CalPoint {int x,y;};
static constexpr CalPoint calTargets[]={{90,140},{1188,140},{1188,540},{90,540},{640,340}};
static CalPoint calSamples[4];
static int calStep;
static bool calibrating;
static String calMessage;
static void loadCalibration(){
  TouchCorrection saved;
  if(prefs.getBytesLength("touchCal1")==sizeof(saved) &&
     prefs.getBytes("touchCal1",&saved,sizeof(saved))==sizeof(saved) && saved.valid())touchCorrection=saved;
}
static bool fitCalibration(){
  const float left=(calSamples[0].x+calSamples[3].x)*.5f,right=(calSamples[1].x+calSamples[2].x)*.5f;
  const float top=(calSamples[0].y+calSamples[1].y)*.5f,bottom=(calSamples[2].y+calSamples[3].y)*.5f;
  if(right<=left || bottom<=top)return false;
  auto &c=proposedCorrection;
  c.sx=(calTargets[1].x-calTargets[0].x)/(right-left);c.dx=calTargets[0].x-c.sx*left;
  c.sy=(calTargets[2].y-calTargets[0].y)/(bottom-top);c.dy=calTargets[0].y-c.sy*top;
  if(!c.valid())return false;
  for(int i=0;i<4;i++)if(abs(c.x(calSamples[i].x)-calTargets[i].x)>25 ||
                          abs(c.y(calSamples[i].y)-calTargets[i].y)>25)return false;
  return true;
}
static void beginCalibration(){calStep=0;calMessage="";calibrating=true;dirty=true;}
static void calibrationTap(int x,int y){
  dirty=true;
  const int ux=touchCorrection.x(x)/uiScale,uy=touchCorrection.y(y)/uiScale;
  if(cancelButton.contains(ux,uy)){calibrating=false;return;}
  if(saveButton.contains(ux,uy)){
    const TouchCorrection next=calStep==5?proposedCorrection:TouchCorrection{};
    if(prefs.putBytes("touchCal1",&next,sizeof(next))==sizeof(next)){
      touchCorrection=next;calibrating=false;
    }else calMessage=tr("Mentési hiba","Save failed");
    return;
  }
  if(calStep==5)return;
  const auto target=calTargets[calStep];
  if(abs(x-target.x)>100 || abs(y-target.y)>80){
    calMessage=tr("Koppints a kereszt közepére","Tap the centre of the cross");return;
  }
  calMessage="";
  if(calStep<4){
    calSamples[calStep++]={x,y};
    if(calStep!=4 || fitCalibration())return;
  }else if(abs(proposedCorrection.x(x)-target.x)<=25 && abs(proposedCorrection.y(y)-target.y)<=25){
    ++calStep;return;
  }
  calStep=0;calMessage=tr("Pontatlan mérés. Ismételd meg.","Try the targets again.");
}
static void drawCalibration(){
  screen.fillSprite(bg);
  centeredLabel(8,3,viewWidth-16,26,tr("Érintőkalibráció","Touch calibration"),ink);
  if(calStep<5){
    const auto p=calTargets[calStep];
    pixels.drawCircle(p.x,p.y,25,mint);
    pixels.drawWideLine(p.x-16,p.y,p.x+16,p.y,1,mint);
    pixels.drawWideLine(p.x,p.y-16,p.x,p.y+16,1,mint);
    const String prompt=String(calStep+1)+" / 5   "+tr("Koppints a kereszt közepére","Tap the centre of the cross");
    centeredLabel(8,65,viewWidth-16,24,prompt,muted,1);
  }else centeredLabel(8,81,viewWidth-16,28,tr("A középső pont ellenőrizve","Centre point verified"),mint);
  if(calMessage.length())centeredLabel(8,138,viewWidth-16,22,calMessage,amber,1);
  saveButton.draw(calStep==5?tr("Mentés","Save"):tr("Gyári érték","Factory default"),calStep==5?mint:land,grid,calStep==5?bg:ink);
  cancelButton.draw(tr("Mégse","Cancel"),bg,muted,ink);
  presentScreen();
}
