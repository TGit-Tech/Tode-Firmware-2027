#include "UIDevices.h"

#define WHDEVNAME     0xDC0E
#define WHACCESS      0xDD00
#define WHSCALE       0xDD01

//-------------------------------------------------------------------------------------------------
// DeviceEdit
/*
  AddEnum(WHADDDEV,DT_DIST,F("Distance"));
  AddEnum(WHADDDEV,DT_STSTP3W,F("StartStop3W"));
  AddEnum(WHADDDEV,DT_ANAINPUT,F("AnalogIn"));
  AddEnum(WHADDDEV,DT_ANAOUTPUT,F("AnalogOut"));
  AddEnum(WHADDDEV,DT_DLSETPOINT,F("DLSetPoint"));
  AddEnum(WHADDDEV,DT_DLMATH,F("DLMath"));
*/
//-------------------------------------------------------------------------------------------------
void DeviceEdit::DisplayScreen() {
  if(ScreenDisplayed) {return;} else {ScreenDisplayed=true;}
  ClearScreen(); uint8_t row=0;

  // Load Dit Record to determine devType.
  DITSEngine::DeviceDIT dev = Dits.Device();
  while(dev.Next(THISNODE)) {
    if(dev.DevUID() == devUID) {
      dev.DGetName(tmpDITName);
      devAttr = dev.DevAttr();
      devType = dev.DevType();
      break;
    }
  }
  if(devType==BNONE) {DBUIAERROR((devUID,HEX),("DeviceEdit::DisplayScreen <devUID> Dit Record not Found!")) return;}

  // Title
  if(devType==DT_ONOFFOUT)  {NewWFLabel  (row+1,TFT_COL_X(0), TFT_ROW_Y(row), F("On/Off Out"),WHTITLE);row++;}
  if(devType==DT_ONOFFIN)   {NewWFLabel  (row+1,TFT_COL_X(0), TFT_ROW_Y(row), F("On/Off In"),WHTITLE);row++;}
  if(devType==DT_DIST)      {NewWFLabel  (row+1,TFT_COL_X(0), TFT_ROW_Y(row), F("Sonar Dist"),WHTITLE);row++;}
  if(devType==DT_ANAINPUT)  {NewWFLabel  (row+1,TFT_COL_X(0), TFT_ROW_Y(row), F("Analog In"),WHTITLE);row++;}

  // Name
  NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("Name:"));
  NewWCharVal (row+1,TFT_COL_X(5), TFT_ROW_Y(row), Dits.DITNameChar, true, WHDEVNAME);row++;

  // DevAttr (Access & Scale)
  if(devType==DT_ONOFFOUT) {
    NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("Access:"));
    NewWEnumVal (row+1,TFT_COL_X(7), TFT_ROW_Y(row), true, WHACCESS);row++;
      AddEnum(WHACCESS,DRO,F("RO"));      // DRO-DRWSS defined in rf_dits.h
      AddEnum(WHACCESS,DRW,F("RW"));
      AddEnum(WHACCESS,DLWRO,F("LWRO"));
      AddEnum(WHACCESS,DRWSS,F("RWSS"));
  }
  if(devType!=DT_ONOFFOUT && devType!=DT_ONOFFIN) {
    NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("Scale:"));
    NewWEnumVal (row+1,TFT_COL_X(8), TFT_ROW_Y(row), true, WHSCALE);row++;
      AddEnum(WHSCALE,DSCALE1,F("1"));    // DSCALE1-DSCALE1000 defined in rf_dits.h
      AddEnum(WHSCALE,DSCALE10,F("10"));
      AddEnum(WHSCALE,DSCALE100,F("100"));
      AddEnum(WHSCALE,DSCALE1000,F("1K"));
  }

  // Pin1
  const __FlashStringHelper* pinname; pinname=F("err");uint8_t col=6;
  if(devType==DT_ONOFFOUT) {pinname = F("OPin:");}
  if(devType==DT_ONOFFIN)  {pinname = F("IPin:");}
  if(devType==DT_ANAINPUT) {pinname = F("IPin A");}
  if(devType==DT_DIST)     {pinname = F("TrigPin:");col=8;}
  NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), pinname);
  if(devType==DT_ANAINPUT) { NewWNumVal(row+1,TFT_COL_X(col), TFT_ROW_Y(row), TBYTE+TDEC+TSET, SGPIN1, APINNUMRNG);row++; }
  else                     { NewWNumVal(row+1,TFT_COL_X(col), TFT_ROW_Y(row), TBYTE+TDEC+TSET, SGPIN1, PINNUMRNG);row++; }
  if(devType!=DT_ANAINPUT) {
    NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("Active:"));
    NewWEnumVal (row+1,TFT_COL_X(8), TFT_ROW_Y(row), true, SG1ACTLOW);row++;
      AddEnum(SG1ACTLOW,ACTHIGH,F("High"));
      AddEnum(SG1ACTLOW,ACTLOW,F("Low"));
  }
  if(devType!=DT_ONOFFOUT) {
    NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("PullUp:"));
    NewWEnumVal (row+1,TFT_COL_X(8), TFT_ROW_Y(row), true, SG1PULLUP);row++;
      AddEnum(SG1PULLUP,false,F("false"));
      AddEnum(SG1PULLUP,true,F("true"));
  }
  
  // Pin2
  if(devType==DT_DIST) {
    NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("EchoPin:"));
    NewWNumVal  (row+1,TFT_COL_X(8), TFT_ROW_Y(row), TBYTE+TDEC+TSET, SGPIN2, PINNUMRNG);row++;
    NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("Active:"));
    NewWEnumVal (row+1,TFT_COL_X(8), TFT_ROW_Y(row), true, SG2ACTLOW);row++;
      AddEnum(SG2ACTLOW,ACTHIGH,F("High"));
      AddEnum(SG2ACTLOW,ACTLOW,F("Low"));    
    NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("PullUp:"));
    NewWEnumVal (row+1,TFT_COL_X(8), TFT_ROW_Y(row), true, SG2PULLUP);row++;
      AddEnum(SG2PULLUP,false,F("false"));
      AddEnum(SG2PULLUP,true,F("true"));
  }
  if(devType==DT_ANAINPUT) {
    NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("Samples(x4:"));
    NewWNumVal  (row+1,TFT_COL_X(13), TFT_ROW_Y(row), TBYTE+TDEC+TSET, SGSAMPLES,0,7);row++; 
    NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("ROffset:"));
    NewWNumVal  (row+1,TFT_COL_X(8), TFT_ROW_Y(row), TSINT+TDEC+TSETPD, SGROFFSET);row++;
    NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("Mult/1K:"));
    NewWNumVal  (row+1,TFT_COL_X(8), TFT_ROW_Y(row), TSINT+TDEC+TSETPD, SGMULTNRT);row++;
  }

  // Load Widget Dit Data.
  gotValue(NSDEVICEEDIT, WHDEVNAME, tmpDITName);
  gotValue(NSDEVICEEDIT, WHACCESS, devAttr & DACCESSMSK);
  gotValue(NSDEVICEEDIT, WHSCALE, devAttr & DSCALEMSK);

  // Load Widget LDev Data.
  Dits.LDev.LoadDevice(devUID,devType); // Ensure device exists
  gotValue(NSDEVICEEDIT, SGPIN1,    Dits.LDev.Setg(devUID,SGPIN1));
  gotValue(NSDEVICEEDIT, SG1PULLUP, Dits.LDev.Setg(devUID,SG1PULLUP));
  gotValue(NSDEVICEEDIT, SG1ACTLOW, Dits.LDev.Setg(devUID,SG1ACTLOW));
  gotValue(NSDEVICEEDIT, SGPIN2,    Dits.LDev.Setg(devUID,SGPIN2));
  gotValue(NSDEVICEEDIT, SG2PULLUP, Dits.LDev.Setg(devUID,SG2PULLUP));
  gotValue(NSDEVICEEDIT, SG2ACTLOW, Dits.LDev.Setg(devUID,SG2ACTLOW));
  gotValue(NSDEVICEEDIT, SGMULTNRT, Dits.LDev.Setg(devUID,SGMULTNRT));
  gotValue(NSDEVICEEDIT, SGROFFSET, Dits.LDev.Setg(devUID,SGROFFSET));
  gotValue(NSDEVICEEDIT, SGSAMPLES, Dits.LDev.Setg(devUID,SGSAMPLES));
}
uint8_t DeviceEdit::Navigate(uint8_t _Button) {
  uint8_t RtnNavKey = OnScreenNavigate(_Button);
  DBUIAENTER((RtnNavKey,HEX),("DeviceEdit::Navigate (RtnNavKey)\n"))

  if(RtnNavKey==NAVSETVAL) {
    //UpdateThisNodeDevice(byte _devUID, byte _devAttr, const char* name = nullptr)
    if(SelectedWHandleUID()==WHDEVNAME) {Dits.UpdateThisNodeDevice(devUID,devAttr,tmpDITName);}
    if(SelectedWHandleUID()==WHACCESS)  {
      devAttr = (devAttr & ~DACCESSMSK) | SelectedWValue();
      Dits.UpdateThisNodeDevice(devUID,devAttr);
    }
    if(SelectedWHandleUID()==WHSCALE)   {
      devAttr = (devAttr & ~DSCALEMSK) | SelectedWValue();
      Dits.UpdateThisNodeDevice(devUID,devAttr);
    }
    //-----------------------Set LDev Setgs
    switch(SelectedWHandleUID()) {
      case SGPIN1:    Dits.LDev.Setg(devUID,SGPIN1,   SelectedWValue()); break;
      case SG1PULLUP: Dits.LDev.Setg(devUID,SG1PULLUP,SelectedWValue()); break;
      case SG1ACTLOW: Dits.LDev.Setg(devUID,SG1ACTLOW,SelectedWValue()); break;
      case SGPIN2:    Dits.LDev.Setg(devUID,SGPIN2,   SelectedWValue()); break;
      case SG2PULLUP: Dits.LDev.Setg(devUID,SG2PULLUP,SelectedWValue()); break;
      case SG2ACTLOW: Dits.LDev.Setg(devUID,SG2ACTLOW,SelectedWValue()); break;
      case SGMULTNRT: Dits.LDev.Setg(devUID,SGMULTNRT,SelectedWValue()); break;
      case SGROFFSET: Dits.LDev.Setg(devUID,SGROFFSET,SelectedWValue()); break;
      case SGSAMPLES: Dits.LDev.Setg(devUID,SGSAMPLES,SelectedWValue()); break;
    }
  }
  return RtnNavKey;
}