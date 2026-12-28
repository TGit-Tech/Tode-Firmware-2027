#include "UIDevices.h"

//-------------------------------------------------------------------------------------------------
// DeviceEdit
//-------------------------------------------------------------------------------------------------
bool DeviceEdit::LoadELtoIdx(uint8_t _EL) {
  if(theDevice==nullptr) return false;

  // DITS RF Network-level lists don't belong in Local LDevices.
  // Node and Device enum lists are created here in DeviceEdit.
  // LDevices only stores NodeIdx and devUID as references.
  // DITImplement queries LDevices for pending Remote SetValues.
  if(_EL==EL_NODES) {
    if(NewEnumListChar(EL_NODES)) {
      DITSEngine::NodeDIT node=Dits.Node();
      while(node.Next()) {
        node.NGetName(tmpDITName);
        AddEnum(_EL,node.NodeIdx(),tmpDITName);
      }
      AddEnum(_EL,0xFF,"NONE");
    }
  } else if(_EL==EL_DEVS) {
    if(NewEnumListChar(EL_DEVS)) {
      DITSEngine::DeviceDIT dev=Dits.Device();
      while(dev.Next(THISNODE)) {
        if(dev.DevUID()==theDevice->devUID) continue;
        dev.DGetName(tmpDITName);
        AddEnum(_EL,dev.DevUID(),tmpDITName);
      }
      AddEnum(_EL,0xFF,"NONE");
    }
  } else {
    // Load the Enum List from the Device
    bool EL_IsF=false;
    for(uint8_t eEntry=0; eEntry<MAXENUMS; eEntry++) {
      _UIEnums& e=theDevice->UILoadEnums(_EL,eEntry);
      if(e.FLabel==nullptr && e.Label==nullptr) break;
      if(eEntry==0) {
        if(e.Label!=nullptr)      {if(!NewEnumListChar(_EL)) return false;}
        else                      {EL_IsF=true; if(!NewEnumListF(_EL)) return false;}
      }
      if(EL_IsF) {
        if(e.Label!=nullptr) {DBUIERROR(("DeviceEdit::LoadELtoIdx EL_IsF but Label!=nullptr\n"))}
        if(e.FLabel!=nullptr) {
          AddEnum(_EL,e.EVal,e.FLabel);
          DBUIAAAINFO((_EL),(e.EVal),(e.FLabel),("DeviceEdit::LoadELtoIdx AddEnum(_EL,e.EVal,e.FLabel)\n"))
        }
      } else {
        if(e.FLabel!=nullptr) {DBUIERROR(("DeviceEdit::LoadELtoIdx !EL_IsF but FLabel!=nullptr\n"))}
        if(e.Label!=nullptr) {
          AddEnum(_EL,e.EVal,e.Label);
          DBUIAAAINFO((_EL),(e.EVal),(e.Label),("DeviceEdit::LoadELtoIdx AddEnum(_EL,e.EVal,e.Label)\n"))
        }
      }
      delete[] e.Label; e.Label=nullptr;
    }
  }
  return true;
}
void DeviceEdit::DisplayScreen() {
  if(ScreenDisplayed) {return;} else {ScreenDisplayed=true;}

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
  theDevice = Dits.LDev.LoadDevice(devUID,devType);
  if(!theDevice) {DBUIAERROR((devUID,HEX),("(devUID)DeviceEdit::DisplayScreen !theDevice\n")) return;}

  // Scan Entries for page boundaries
  uint8_t Entry = 0, row = 1, pgNo = 0; // Title consumes row 0
  _UIParams p = theDevice->UIParams(0);
  pgEntryStart[0]=1;
  while(true) {
    Entry++;
    p = theDevice->UIParams(Entry);
    if(p.FLabel == nullptr) {pgEntryEnd[pgNo]=Entry-1; break;}
    row++;
    if(row >= TFT_ROWS) {
      pgEntryEnd[pgNo] = Entry;
      if(++pgNo >= MAXPAGES) break;
      pgEntryStart[pgNo] = Entry + 1;
      row = 1;
    }
  }
  // Display first page
  DisplayPage(pgCurrent);
}
void DeviceEdit::DisplayPage(uint8_t _PageNo) {
  if(_PageNo >= MAXPAGES) return;
  _UIParams p = theDevice->UIParams(0);
  if(p.FLabel==nullptr) return;
  ClearScreen(); uint8_t row=0;

  // Every page gets a title
  if(p.WHandle!=WHTITLE) {DBUIERROR(("DeviceEdit::DisplayPage UIParams(0)!=WHTITLE")) return;}
  NewWFLabel  (row+1,TFT_COL_X(0), TFT_ROW_Y(row), p.FLabel,p.WHandle);row++;

  for(uint8_t Entry=pgEntryStart[_PageNo]; Entry<=pgEntryEnd[_PageNo]; Entry++) {
    p = theDevice->UIParams(Entry);
    if(p.FLabel==nullptr) break;    // just a double check
    
    if(p.EnumList!=BNONE && !LoadELtoIdx(p.EnumList)) continue; // Load Enum List
    NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(row), p.FLabel);
    
    if (p.WHandle==WHDEVNAME) {
      NewWCharVal (row+1,TFT_COL_X(strlen_P((PGM_P)p.FLabel)), TFT_ROW_Y(row), Dits.DITNameChar, true, p.WHandle);row++; 
      gotValue(NSDEVICEEDIT, p.WHandle, tmpDITName);
    } else if(p.WHandle==WHACCESS) {
      NewWEnumVal (row+1,TFT_COL_X(strlen_P((PGM_P)p.FLabel)), TFT_ROW_Y(row), p.EnumList, true, p.WHandle);row++;
      gotValue(NSDEVICEEDIT, p.WHandle, devAttr & DACCESSMSK);
    } else if(p.WHandle==WHSCALE) {
      NewWEnumVal (row+1,TFT_COL_X(strlen_P((PGM_P)p.FLabel)), TFT_ROW_Y(row), p.EnumList, true, p.WHandle);row++;
      gotValue(NSDEVICEEDIT, p.WHandle, devAttr & DSCALEMSK);
    } else if(p.WHandle==WHSPTSETBL) { // SetPoint Settable
      NewWEnumVal (row+1,TFT_COL_X(strlen_P((PGM_P)p.FLabel)), TFT_ROW_Y(row), p.EnumList, true, p.WHandle);row++;
      gotValue(NSDEVICEEDIT, p.WHandle, devAttr & DVARBIT3);
    } else {
      if(p.EnumList!=BNONE) {
        NewWEnumVal(row+1,TFT_COL_X(strlen_P((PGM_P)p.FLabel)),TFT_ROW_Y(row),p.EnumList,true,p.WHandle);row++;
      } else {
        NewWNumVal (row+1,TFT_COL_X(strlen_P((PGM_P)p.FLabel)),TFT_ROW_Y(row),p.DataType,p.WHandle,p.FNumRng);row++;
      }
      // Get value
      uint16_t stgsGetVal = Dits.LDev.Setgs(devUID,devType,highByte(p.WHandle),lowByte(p.WHandle));
      DBUIAAAINFO((devUID),(p.WHandle,HEX),(stgsGetVal),("(devUID,p.WHandleHEX,stgsGetVal) DeviceEdit::DisplayPage Non-Enum bfSetgs.get\n"))
      gotValue(NSDEVICEEDIT,p.WHandle,stgsGetVal);
    }
  }
  if(_PageNo!=0) Navigate(NAVKEYDOWN);
}

uint8_t DeviceEdit::Navigate(uint8_t _Button) {
  uint8_t RtnNavKey = OnScreenNavigate(_Button);
  DBUIAENTER((RtnNavKey,HEX),("DeviceEdit::Navigate (RtnNavKey)\n"))

  if(SelectedWHandleUID()!=WHTITLE) {
    if(RtnNavKey==NAVKEYRIGHT) {
      if(pgCurrent+1<MAXPAGES && pgEntryStart[pgCurrent+1]!=0 && pgEntryEnd[pgCurrent+1]!=0) {
        pgCurrent++; DisplayPage(pgCurrent);
        return NAVKEYNONE;
      }
    }
    if(RtnNavKey==NAVKEYLEFT){
      if(pgCurrent>0 && pgEntryStart[pgCurrent-1]!=0 && pgEntryEnd[pgCurrent-1]!=0) {
        pgCurrent--; DisplayPage(pgCurrent);
        return NAVKEYNONE;
      }
    }
  }
  if(RtnNavKey==NAVSETVAL) {
    //UpdateThisNodeDevice(byte _devUID, byte _devAttr, const char* name = nullptr)
    switch(SelectedWHandleUID()) {
      case WHDEVNAME:
        Dits.UpdateThisNodeDevice(devUID,devAttr,tmpDITName); break;
      case WHACCESS:
        devAttr = (devAttr & ~DACCESSMSK) | SelectedWValue();
        Dits.UpdateThisNodeDevice(devUID,devAttr); break;
      case WHSCALE:
        devAttr = (devAttr & ~DSCALEMSK) | SelectedWValue();
        Dits.UpdateThisNodeDevice(devUID,devAttr); break;
      case WHSPTSETBL:
        devAttr = (devAttr & ~DVARBIT3) | SelectedWValue();
        Dits.UpdateThisNodeDevice(devUID,devAttr); break;
      default:
        Dits.LDev.Setgs(devUID,devType,highByte(SelectedWHandleUID()),lowByte(SelectedWHandleUID()),SelectedWValue());
    }
  }
  return RtnNavKey;
}