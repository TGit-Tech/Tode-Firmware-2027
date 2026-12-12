#include "UIDevices.h"

#define WHDEVNAME     0xDC0E
#define WHACCESS      0xDD00
#define WHSCALE       0xDD01
#define WHSPTSETBL    0xDD02
// Time Frame Tolerances Enums
static const uint16_t TimeframeTolerance[32] PROGMEM = {
  0, 1, 2, 3, 4,
  6, 10, 15, 24, 38,
  59, 93, 147, 231, 363,
  572, 900, 1165, 1508, 1952,
  2527, 3271, 4234, 5481, 7094,
  9183, 11887, 15387, 19918, 25782,
  33373, 43200
};
static const char TF0[] PROGMEM = "0s";
static const char TF1[] PROGMEM = "2s";
static const char TF2[] PROGMEM = "4s";
static const char TF3[] PROGMEM = "6s";
static const char TF4[] PROGMEM = "8s";
static const char TF5[] PROGMEM = "12s";
static const char TF6[] PROGMEM = "20s";
static const char TF7[] PROGMEM = "30s";
static const char TF8[] PROGMEM = "48s";
static const char TF9[] PROGMEM = "1m";
static const char TF10[] PROGMEM = "2m";
static const char TF11[] PROGMEM = "3m";
static const char TF12[] PROGMEM = "5m";
static const char TF13[] PROGMEM = "8m";
static const char TF14[] PROGMEM = "12m";
static const char TF15[] PROGMEM = "19m";
static const char TF16[] PROGMEM = "30m";
static const char TF17[] PROGMEM = "39m";
static const char TF18[] PROGMEM = "50m";
static const char TF19[] PROGMEM = "1h05";
static const char TF20[] PROGMEM = "1h25";
static const char TF21[] PROGMEM = "1h50";
static const char TF22[] PROGMEM = "2h20";
static const char TF23[] PROGMEM = "3h05";
static const char TF24[] PROGMEM = "3h55";
static const char TF25[] PROGMEM = "5h05";
static const char TF26[] PROGMEM = "6h35";
static const char TF27[] PROGMEM = "8h35";
static const char TF28[] PROGMEM = "11h05";
static const char TF29[] PROGMEM = "14h20";
static const char TF30[] PROGMEM = "18h30";
static const char TF31[] PROGMEM = "24h";

static const char* const TimeframeToleranceStr[32] PROGMEM = {
  TF0, TF1, TF2, TF3, TF4, TF5, TF6, TF7,
  TF8, TF9, TF10, TF11, TF12, TF13, TF14, TF15,
  TF16, TF17, TF18, TF19, TF20, TF21, TF22, TF23,
  TF24, TF25, TF26, TF27, TF28, TF29, TF30, TF31
};
//return uint32_t(pgm_read_word(&TimeframeTolerance[enumNo])) * 2000;
//-------------------------------------------------------------------------------------------------
// DeviceEdit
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
  if(devType==BNONE) {DBUIAERROR((devUID,HEX),("DeviceEdit::DisplayScreen <devUID> Dit Record not Found!\n")) return;}
  LDeviceI* theDevice = Dits.LDev.LoadDevice(devUID,devType);
  if(!theDevice) {DBUIAERROR((devUID,HEX),("(devUID)DeviceEdit::DisplayScreen !theDevice\n")) return;}

  _UIParams p = theDevice->UIParams(true);
  if(p.DataType!=SCRTITLE) {DBUIERROR(("DeviceEdit::DisplayScreen p.DataType!=SCRTITLE\n")) return;}
  if(p.FLabel==nullptr) {DBUIERROR(("DeviceEdit::DisplayScreen p.FLabel==nullptr\n")) return;}
  NewWFLabel  (row+1,TFT_COL_X(0), TFT_ROW_Y(row), p.FLabel,WHTITLE);row++;

  // Name
  NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("Name="));
  NewWCharVal (row+1,TFT_COL_X(5), TFT_ROW_Y(row), Dits.DITNameChar, true, WHDEVNAME);row++;
    gotValue(NSDEVICEEDIT, WHDEVNAME, tmpDITName);
  
  // Every Device needs RAccess assigned.
  NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("RAccess="));
  NewWEnumVal (row+1,TFT_COL_X(8), TFT_ROW_Y(row), true, WHACCESS);row++;
    AddEnum(WHACCESS,DRO,F("RO"));      // DRO-DNONE defined in rf_dits.h
    AddEnum(WHACCESS,DRW,F("RW"));
    AddEnum(WHACCESS,DRWSS,F("RWSS"));
    AddEnum(WHACCESS,DNONE,F("NONE"));
    gotValue(NSDEVICEEDIT, WHACCESS, devAttr & DACCESSMSK);

  // DevAttr (Display Scale)
  if(p.WHandle & TITLEWHSCALE) {
    NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("Scale="));
    NewWEnumVal (row+1,TFT_COL_X(6), TFT_ROW_Y(row), true, WHSCALE);row++;
      AddEnum(WHSCALE,DSCALE1,F("1"));    // DSCALE1-DSCALE1000 defined in rf_dits.h
      AddEnum(WHSCALE,DSCALE10,F("10"));
      AddEnum(WHSCALE,DSCALE100,F("100"));
      AddEnum(WHSCALE,DSCALE1000,F("1K"));
      gotValue(NSDEVICEEDIT, WHSCALE, devAttr & DSCALEMSK);
  }
  // DevAttr (SetPoint Settable)
  if(p.WHandle & TITLEWHSETPTSETBL) {
    NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("StPtSetable="));
    NewWEnumVal (row+1,TFT_COL_X(12), TFT_ROW_Y(row), true, WHSPTSETBL);row++;
      AddEnum(WHSPTSETBL,0,F("No"));          // DVARBIT3 for SPTSettable
      AddEnum(WHSPTSETBL,DVARBIT3,F("Yes"));
      gotValue(NSDEVICEEDIT, WHSPTSETBL, devAttr & DVARBIT3);
  }
  // Past SCRTITLE
  while(row < TFT_ROWS - 1) {
    p = theDevice->UIParams();
    if(p.FLabel==nullptr) break;
    if(p.DataType==ENUMLBL) {
      NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), p.FLabel);
      NewWEnumVal (row+1,TFT_COL_X(strlen_P((PGM_P)p.FLabel)), TFT_ROW_Y(row), true, p.WHandle);row++;
      gotValue(NSDEVICEEDIT,p.WHandle,Dits.LDev.Setgs(devUID,devType,highByte(p.WHandle),lowByte(p.WHandle)));
    
    } else if(p.DataType==ENUMENTRY) {
      AddEnum(p.WHandle,p.MinE,p.FLabel);
    
    } else if(p.DataType==ENUMNODES) {
      NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), p.FLabel);
      NewWEnumVal (row+1,TFT_COL_X(strlen_P((PGM_P)p.FLabel)), TFT_ROW_Y(row), true, p.WHandle);row++;
      DITSEngine::NodeDIT node = Dits.Node();
      while(node.Next()) {
        if(node.NodeIdx()==0) continue;
        node.NGetName(tmpDITName);
        AddEnum(p.WHandle,node.NodeIdx(),tmpDITName);
      }
      AddEnum(p.WHandle,0xFF,"NONE");
      gotValue(NSDEVICEEDIT,p.WHandle,Dits.LDev.Setgs(devUID,devType,highByte(p.WHandle),lowByte(p.WHandle)));
    } else if(p.DataType==ENUMDEVS) {
      NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), p.FLabel);
      NewWEnumVal (row+1,TFT_COL_X(strlen_P((PGM_P)p.FLabel)), TFT_ROW_Y(row), true, p.WHandle);row++;
      DITSEngine::DeviceDIT dev = Dits.Device();
      while (dev.Next(THISNODE)) {          // Update Delete Device Enum List
        dev.DGetName(tmpDITName);
        AddEnum(p.WHandle,dev.DevUID(),tmpDITName);
      }
      AddEnum(p.WHandle,0xFF,"NONE");
      gotValue(NSDEVICEEDIT,p.WHandle,Dits.LDev.Setgs(devUID,devType,highByte(p.WHandle),lowByte(p.WHandle)));
    } else if (p.DataType==TIMEENUMS) {
      NewWFLabel(0,TFT_COL_X(0), TFT_ROW_Y(row), p.FLabel);
      NewWEnumVal (row+1,TFT_COL_X(strlen_P((PGM_P)p.FLabel)), TFT_ROW_Y(row), true, p.WHandle);row++;
      for(uint8_t i=0; i<32; i++) {
        AddEnum(p.WHandle,
          pgm_read_word(&TimeframeTolerance[i]),
          (const __FlashStringHelper*)pgm_read_ptr(&TimeframeToleranceStr[i]));
      }
      gotValue(NSDEVICEEDIT,p.WHandle,
        Dits.LDev.Setgs(devUID,devType,highByte(p.WHandle),lowByte(p.WHandle)));
    } else {
      NewWFLabel(0,    TFT_COL_X(0),  TFT_ROW_Y(row),p.FLabel);
      NewWNumVal(row+1,TFT_COL_X(strlen_P((PGM_P)p.FLabel)),TFT_ROW_Y(row),p.DataType,p.WHandle,p.MinE,p.Max);row++;
      gotValue(NSDEVICEEDIT,p.WHandle,Dits.LDev.Setgs(devUID,devType,highByte(p.WHandle),lowByte(p.WHandle)));
    }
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
    if(SelectedWHandleUID()==WHSPTSETBL) {
      devAttr = (devAttr & ~DVARBIT3) | SelectedWValue();
      Dits.UpdateThisNodeDevice(devUID,devAttr);
    }
    //-----------------------Set LDev Setgs
    Dits.LDev.Setgs(devUID,devType,highByte(SelectedWHandleUID()),lowByte(SelectedWHandleUID()),SelectedWValue());
  }
  return RtnNavKey;
}