#include "UIDevices.h"

#define WHDEVNAME     0xDC0E
#define WHACCESS      0xDD00
#define WHSCALE       0xDD01

//-------------------------------------------------------------------------------------------------
// DeviceEdit
/*
  AddEnum(WHADDDEV,DT_TESONAR,F("Distance"));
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
  if(!Dits.LDev.LoadDevice(devUID,devType)) {DBUIAERROR((devUID,HEX),("(devUID)DeviceEdit::DisplayScreen !Dits.LDev.LoadDevice")) return;}

  // Title
  if(devType==DT_ONOFFOUT)  {NewWFLabel  (row+1,TFT_COL_X(0), TFT_ROW_Y(row), F("On/Off Out"),WHTITLE);row++;}
  if(devType==DT_ONOFFIN)   {NewWFLabel  (row+1,TFT_COL_X(0), TFT_ROW_Y(row), F("On/Off In"),WHTITLE);row++;}
  if(devType==DT_TESONAR)   {NewWFLabel  (row+1,TFT_COL_X(0), TFT_ROW_Y(row), F("Sonar Dist"),WHTITLE);row++;}
  if(devType==DT_ANAINPUT)  {NewWFLabel  (row+1,TFT_COL_X(0), TFT_ROW_Y(row), F("Analog In"),WHTITLE);row++;}

  // Name
  NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("Name:"));
  NewWCharVal (row+1,TFT_COL_X(5), TFT_ROW_Y(row), Dits.DITNameChar, true, WHDEVNAME);row++;
    gotValue(NSDEVICEEDIT, WHDEVNAME, tmpDITName);
  
  // DevAttr (Remote Access)
  NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("Access:"));
  NewWEnumVal (row+1,TFT_COL_X(7), TFT_ROW_Y(row), true, WHACCESS);row++;
    AddEnum(WHACCESS,DRO,F("RO"));      // DRO-DRWSS defined in rf_dits.h
    AddEnum(WHACCESS,DRW,F("RW"));
    AddEnum(WHACCESS,DLWRO,F("LWRO"));
    AddEnum(WHACCESS,DRWSS,F("RWSS"));
    gotValue(NSDEVICEEDIT, WHACCESS, devAttr & DACCESSMSK);

  // DevAttr (Display Scale)
  if(devType!=DT_ONOFFOUT && devType!=DT_ONOFFIN) {
    NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("Scale:"));
    NewWEnumVal (row+1,TFT_COL_X(8), TFT_ROW_Y(row), true, WHSCALE);row++;
      AddEnum(WHSCALE,DSCALE1,F("1"));    // DSCALE1-DSCALE1000 defined in rf_dits.h
      AddEnum(WHSCALE,DSCALE10,F("10"));
      AddEnum(WHSCALE,DSCALE100,F("100"));
      AddEnum(WHSCALE,DSCALE1000,F("1K"));
      gotValue(NSDEVICEEDIT, WHSCALE, devAttr & DSCALEMSK);
  }

  // Pin1
  if(devType==DT_ONOFFOUT||devType==DT_ONOFFIN) { 
    if(devType==DT_ONOFFOUT){ NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("OPin:"));}
    if(devType==DT_ONOFFIN) { NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("IPin:"));}
    NewWNumVal(row+1,TFT_COL_X(6), TFT_ROW_Y(row), TBYTE+TDEC+TSET, WHJOIN(ONOFFPIN), PINNUMRNG);row++;
    gotValue(NSDEVICEEDIT,WHJOIN(ONOFFPIN),Dits.LDev.Setgs(devUID,devType,ONOFFPIN));
  }
  if(devType==DT_ANAINPUT){ 
    NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("IPin A"));
    NewWNumVal(row+1,TFT_COL_X(6), TFT_ROW_Y(row), TBYTE+TDEC+TSET, WHJOIN(AINPIN),   APINNUMRNG);row++;
    gotValue(NSDEVICEEDIT,WHJOIN(AINPIN),Dits.LDev.Setgs(devUID,devType,AINPIN));
  }
  if(devType==DT_TESONAR) { 
    NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("TrigPin:"));
    NewWNumVal(row+1,TFT_COL_X(8), TFT_ROW_Y(row), TBYTE+TDEC+TSET, WHJOIN(SNRTPIN),  PINNUMRNG);row++;
    gotValue(NSDEVICEEDIT,WHJOIN(SNRTPIN),Dits.LDev.Setgs(devUID,devType,SNRTPIN));
  }

  // Pin1 Active / PullUp / Samples
  uint16_t WHActLow = INONE; uint16_t WHPullUp = INONE; uint16_t WHSamples = INONE;
  switch(devType) {
    case DT_ONOFFOUT: WHActLow=WHJOIN(ONOFFACTLOW); break;
    case DT_TESONAR:  WHActLow=WHJOIN(SNRTPINACTLOW); WHSamples=WHJOIN(SNRSAMPLES);break;
    case DT_ONOFFIN:  WHPullUp=WHJOIN(ONOFFPULLUP); break;
    case DT_ANAINPUT: WHPullUp=WHJOIN(AINPINPULLUP); WHSamples=WHJOIN(AINSAMPLES);break;
  }
  if(WHActLow!=INONE) {
    NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("Active:"));
    NewWEnumVal (row+1,TFT_COL_X(8), TFT_ROW_Y(row), true, WHActLow);row++;
      AddEnum(WHActLow,ACTHIGH,F("High"));
      AddEnum(WHActLow,ACTLOW,F("Low"));
      gotValue(NSDEVICEEDIT,WHActLow,Dits.LDev.Setgs(devUID,devType,highByte(WHActLow),lowByte(WHActLow)));
  }
  if(WHPullUp!=INONE) {
    NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("PullUp:"));
    NewWEnumVal (row+1,TFT_COL_X(8), TFT_ROW_Y(row), true, WHPullUp);row++;
      AddEnum(WHPullUp,false,F("false"));
      AddEnum(WHPullUp,true,F("true"));
      gotValue(NSDEVICEEDIT,WHPullUp,Dits.LDev.Setgs(devUID,devType,highByte(WHPullUp),lowByte(WHPullUp)));
  }
  
  // Pin2
  if(devType==DT_TESONAR) {
    NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("EchoPin:"));
    NewWNumVal  (row+1,TFT_COL_X(8), TFT_ROW_Y(row), TBYTE+TDEC+TSET, WHJOIN(SNREPIN), PINNUMRNG);row++;
    NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("Active:"));
    NewWEnumVal (row+1,TFT_COL_X(8), TFT_ROW_Y(row), true, WHJOIN(SNREPINACTLOW));row++;
      AddEnum(WHJOIN(SNREPINACTLOW),ACTHIGH,F("High"));
      AddEnum(WHJOIN(SNREPINACTLOW),ACTLOW,F("Low"));    
      gotValue(NSDEVICEEDIT,WHJOIN(SNREPINACTLOW),Dits.LDev.Setgs(devUID,devType,SNREPINACTLOW));
    NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("PullUp:"));
    NewWEnumVal (row+1,TFT_COL_X(8), TFT_ROW_Y(row), true, WHJOIN(SNREPINPULLUP));row++;
      AddEnum(WHJOIN(SNREPINPULLUP),false,F("false"));
      AddEnum(WHJOIN(SNREPINPULLUP),true,F("true"));
      gotValue(NSDEVICEEDIT,WHJOIN(SNREPINPULLUP),Dits.LDev.Setgs(devUID,devType,SNREPINPULLUP));
  }

  // Samples
  if(WHSamples!=INONE) {
    NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("Samples(x4:"));
    NewWNumVal  (row+1,TFT_COL_X(13), TFT_ROW_Y(row), TBYTE+TDEC+TSET, WHSamples,0,7);row++;
    gotValue    (NSDEVICEEDIT,WHSamples,Dits.LDev.Setgs(devUID,devType,highByte(WHSamples),lowByte(WHSamples)));
  }

  // Others
  if(devType==DT_ANAINPUT) {
    NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("ROffset:"));
    NewWNumVal  (row+1,TFT_COL_X(8), TFT_ROW_Y(row), TSINT+TDEC+TSETPD, WHJOIN(AINROFFSET));row++;
      gotValue  (NSDEVICEEDIT,WHJOIN(AINROFFSET),Dits.LDev.Setgs(devUID,devType,AINROFFSET));
    NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("Mult/1K:"));
    NewWNumVal  (row+1,TFT_COL_X(8), TFT_ROW_Y(row), TSINT+TDEC+TSETPD, WHJOIN(AINMULT));row++;
      gotValue  (NSDEVICEEDIT,WHJOIN(AINMULT),Dits.LDev.Setgs(devUID,devType,AINMULT));
  } 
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
    Dits.LDev.Setgs(devUID,devType,highByte(SelectedWHandleUID()),lowByte(SelectedWHandleUID()),SelectedWValue());
  }
  return RtnNavKey;
}