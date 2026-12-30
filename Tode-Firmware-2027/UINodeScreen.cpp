#include "UINodeScreen.h"

// SetPoint with devAttr,DVARBIT3 need SetPoint value & Ctl-On/Off
// SetPoint Value[SET] uses sentinels SPCTLON:SPCTLOFF Value[GET] uses bit0
bool NodeScreen::gotValue(uint16_t _NScrIdx,  uint16_t _WHandleUID,  int _Value) {
  if (_NScrIdx!=NScrIdx) return false;
  for(uint8_t s=0;s<SPdevsCnt;s++) { 
    if(SPdevsUID[s]==_WHandleUID) { 
      // This is a SetPoint Device;  1st load Ctrl status
      for (int i=0; i<WIdx; i++) { 
        if(Widget[i]->WHandleUID==_WHandleUID) {Widget[i]->Value( bitRead(_Value,0)?SPCTLON:SPCTLOFF ); break;}
      }
      // 2nd if Setable load the value
      if(SPdevUIDstbl[s]) {
        for (int i=0; i<WIdx; i++) { if(Widget[i]->WHandleUID==(_WHandleUID|0x0100)) { Widget[i]->Value(_Value<<1); break;} }
      }
      return true;
    }
  }
  for (int i=0; i<WIdx; i++) { if(Widget[i]->WHandleUID==_WHandleUID) { Widget[i]->Value(_Value); return true; }}  
  return false;
}

void NodeScreen::DisplayScreen() {
  uint8_t row=0; SPdevsCnt=0; ClearScreen();
  node.NGetName(tmpDITName);
  NewWChLabel(row+1,TFT_COL_X(0), TFT_ROW_Y(row),Dits.DITNameChar,tmpDITName,WHTITLE);

  DITSEngine::DeviceDIT dev = Dits.Device();
  while (row < TFT_ROWS - 1 && dev.Next(node.NodeIdx())) {
    row++; // Note: WHandleUID is DevUID
    dev.DGetName(tmpDITName);
    
    // Cache SetPoint devices
    if(dev.DevType()==DT_DLSETPOINT) {          // Label in switch
      SPdevsUID[SPdevsCnt]=dev.DevUID();
      SPdevUIDstbl[SPdevsCnt]= (dev.DevAttr() & DVARBIT3)!=0;
      if(SPdevsCnt<20) SPdevsCnt++;
    } else {
      NewWChLabel(0,TFT_COL_X(0), TFT_ROW_Y(row),Dits.DITNameChar,tmpDITName);
    }

    switch(dev.DevType()) {
      case DT_ONOFFOUT:
      case DT_STSTP3W:
        if(NewEnumListF(EL_CTLONOFF)) {
          AddEnum(EL_CTLONOFF,0,F("OFF"));
          AddEnum(EL_CTLONOFF,1,F("ON"));          
        }
        NewWEnumVal (row+1,TFT_COL_X(10), TFT_ROW_Y(row), EL_CTLONOFF, true, dev.DevUID(),node.NodeIdx()!=THISNODE);
        break;
      case DT_TESONAR:
        NewWNumVal( row+1,TFT_COL_X(10), TFT_ROW_Y(row), TUINT+TDEC,dev.DevUID(),nullptr,node.NodeIdx()!=THISNODE);
        break;
      case DT_ANAINPUT:
        NewWNumVal( row+1,TFT_COL_X(10), TFT_ROW_Y(row),  TUINT+TDEC,dev.DevUID(),nullptr,node.NodeIdx()!=THISNODE);
        break;
      case DT_ANAOUTPUT:
        NewWNumVal( row+1,TFT_COL_X(10), TFT_ROW_Y(row),  TUINT+TDEC+TSETPD,dev.DevUID(),F("0:255"),node.NodeIdx()!=THISNODE);
        break;
      case DT_DLSETPOINT:
        if(NewEnumListF(EL_CTLSTPONOFF)) {
          AddEnum(EL_CTLSTPONOFF,SPCTLOFF,F("OFF"));
          AddEnum(EL_CTLSTPONOFF,SPCTLON,F("ON"));
        }
        if(Dits.DITNameChar>3) {
          tmpDITName[Dits.DITNameChar-3]='C';
          tmpDITName[Dits.DITNameChar-2]='T';
          tmpDITName[Dits.DITNameChar-1]='L';
        }
        NewWChLabel(0,TFT_COL_X(0), TFT_ROW_Y(row),Dits.DITNameChar,tmpDITName);
        NewWEnumVal (row+1,TFT_COL_X(10), TFT_ROW_Y(row), EL_CTLSTPONOFF, true, dev.DevUID(),node.NodeIdx()!=THISNODE);
        // DVARBIT3 = WHSPTSETBL
        if((dev.DevAttr()&DVARBIT3)!=0) {
          row++;
          NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), F("SetPoint"));
          NewWNumVal( row+1,TFT_COL_X(10), TFT_ROW_Y(row), TSINT+TDEC+TSETPD, 0x0100|dev.DevUID());
        }
        break;
      case DT_DLMATH:
        NewWNumVal( row+1,TFT_COL_X(10), TFT_ROW_Y(row),  TUINT+TDEC,dev.DevUID(),nullptr,node.NodeIdx()!=THISNODE);
        break;
    }
  }
}
uint8_t NodeScreen::Navigate(uint8_t _Button) {
  uint8_t RtnNavKey = OnScreenNavigate(_Button);
  DBUIAENTER((RtnNavKey,HEX),("NodeScreen::Navigate (RtnNavKey)\n"))

  if(RtnNavKey==NAVSETVAL) {
    uint8_t setdevUID = SelectedWHandleUID()&0x00FF;
    if(NScrIdx==THISNODE) {
      // This Node value Set //Value(uint8_t _devUID, uint16_t _Value)
      DBUIAINFO((SelectedWValue()),("NodeScreen::Navigate RtnNavKey==NAVSETVAL NScrIdx==THISNODE Dits.LDev.Value[SET](SelectedWValue)\n"))
      Dits.LDev.Value(setdevUID,SelectedWValue());
    } else {
      // Remote Node value Set
      Dits.TxSetRemoteDevVal(node.NodeIdx(), setdevUID, SelectedWValue());
    }
  }
  if(RtnNavKey==NAVKEYGET) {
    if(NScrIdx!=THISNODE) Dits.TxGetRemoteDevVals(node.NodeIdx());
    gettingValue();
  }
  return RtnNavKey;
}