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
static const char* const TimeframeToleranceStr[32] PROGMEM = {
  "0s", "2s", "4s", "6s", "8s",
  "12s", "20s", "30s", "48s", "1m",
  "2m", "3m", "5m", "8m", "12m",
  "19m", "30m", "39m", "50m", "1h05",
  "1h25", "1h50", "2h20", "3h05", "3h55",
  "5h05", "6h35", "8h35", "11h05", "14h20",
  "18h30", "24h"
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
  NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("Name:"));
  NewWCharVal (row+1,TFT_COL_X(5), TFT_ROW_Y(row), Dits.DITNameChar, true, WHDEVNAME);row++;
    gotValue(NSDEVICEEDIT, WHDEVNAME, tmpDITName);
  
  // DevAttr (Remote Access)
  if(p.WHandle & TITLEWHACCESS) {
  NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("Access:"));
  NewWEnumVal (row+1,TFT_COL_X(7), TFT_ROW_Y(row), true, WHACCESS);row++;
    AddEnum(WHACCESS,DRO,F("RO"));      // DRO-DRWSS defined in rf_dits.h
    AddEnum(WHACCESS,DRW,F("RW"));
    AddEnum(WHACCESS,DLWRO,F("LWRO"));
    AddEnum(WHACCESS,DRWSS,F("RWSS"));
    gotValue(NSDEVICEEDIT, WHACCESS, devAttr & DACCESSMSK);
  }
  // DevAttr (Display Scale)
  if(p.WHandle & TITLEWHSCALE) {
    NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("Scale:"));
    NewWEnumVal (row+1,TFT_COL_X(8), TFT_ROW_Y(row), true, WHSCALE);row++;
      AddEnum(WHSCALE,DSCALE1,F("1"));    // DSCALE1-DSCALE1000 defined in rf_dits.h
      AddEnum(WHSCALE,DSCALE10,F("10"));
      AddEnum(WHSCALE,DSCALE100,F("100"));
      AddEnum(WHSCALE,DSCALE1000,F("1K"));
      gotValue(NSDEVICEEDIT, WHSCALE, devAttr & DSCALEMSK);
  }
  // DevAttr (SetPoint Settable)
  if(p.WHandle & TITLEWHSETPTSETBL) {
    NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("SPTSettable:"));
    NewWEnumVal (row+1,TFT_COL_X(8), TFT_ROW_Y(row), true, WHSPTSETBL);row++;
      AddEnum(WHSPTSETBL,0,F("No"));          // DVARBIT3 for SPTSettable
      AddEnum(WHSPTSETBL,DVARBIT3,F("Yes"));
      gotValue(NSDEVICEEDIT, WHSPTSETBL, devAttr & DVARBIT3);
  }
  while(true) {
    p = theDevice->UIParams();
    if(p.FLabel==nullptr) break;
    if(p.DataType==ENUMLBL) {
      NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), p.FLabel);
      NewWEnumVal (row+1,TFT_COL_X(8), TFT_ROW_Y(row), true, p.WHandle);row++;
      gotValue(NSDEVICEEDIT,p.WHandle,Dits.LDev.Setgs(devUID,devType,highByte(p.WHandle),lowByte(p.WHandle)));
    
    } else if(p.DataType==ENUMENTRY) {
      AddEnum(p.WHandle,p.MinE,p.FLabel);
    
    } else if(p.DataType==ENUMNODES) {
      NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), p.FLabel);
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
      DITSEngine::DeviceDIT dev = Dits.Device();
      while (dev.Next(THISNODE)) {          // Update Delete Device Enum List
        dev.DGetName(tmpDITName);
        AddEnum(p.WHandle,dev.DevUID(),tmpDITName);
      }
      AddEnum(p.WHandle,0xFF,"NONE");
      gotValue(NSDEVICEEDIT,p.WHandle,Dits.LDev.Setgs(devUID,devType,highByte(p.WHandle),lowByte(p.WHandle)));
    } else if (p.DataType==TIMEENUMS) {
      NewWFLabel(0,TFT_COL_X(0), TFT_ROW_Y(row), p.FLabel);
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