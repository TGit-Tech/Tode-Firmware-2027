#include "UITodeSetup.h"

// Widgets Handled within Screen so keep WH defines local/hidden (in .cpp).
// Tode Edit Widget Handles
#define WHNODENAME      0xDA02    // D for Widget
#define WHSECNET        0xDA03
#define WHRADIOID       0xDA04
#define WHNETID         0xDA05
#define WHRFADDR        0xDA06
#define WHRFFREQ        0xDA07
#define WHFACTRST       0xDA08
#define RF2USB          0xDA09
// SetupMenu, Most do Screen Change except Add Remote Node WH
#define WHADDRNODE    0xDB07

#define RFSERIAL Serial3
//-------------------------------------------------------------------------------------------------
// SetupMenu
//-------------------------------------------------------------------------------------------------
void SetupMenu::DisplayScreen() {
  ClearScreen();
  if(NewEnumListF(EL_ADDDEV)) {
    AddEnum(EL_ADDDEV,DT_ONOFFOUT,F("OnOffOut"));
    gotValue(NSSETUP,WHADDDEV,DT_ONOFFOUT); // 1st Enum First.
    AddEnum(EL_ADDDEV,DT_ONOFFIN,F("OnOffIn"));
    AddEnum(EL_ADDDEV,DT_TESONAR,F("TESonar"));
    AddEnum(EL_ADDDEV,DT_STSTP3W,F("StStp3w"));
    AddEnum(EL_ADDDEV,DT_ANAINPUT,F("AnalogIn"));
    AddEnum(EL_ADDDEV,DT_ANAOUTPUT,F("AnalogOut"));
    AddEnum(EL_ADDDEV,DT_DLSETPOINT,F("SetPoint"));
    AddEnum(EL_ADDDEV,DT_DLMATH,F("Math"));
  }

  if(NewEnumListChar(EL_RNODES)) {
    bool FirstEnum=false;
    DITSEngine::NodeDIT node = Dits.Node();
    while(node.Next()) {
      if(node.NodeIdx()==0) continue;
      node.NGetName(tmpDITName);
      AddEnum(EL_RNODES, node.NodeIdx(),tmpDITName);
      if(!FirstEnum) { gotValue(NSSETUP,WHDELRNODE,node.NodeIdx()); FirstEnum=true; }
      DBUIAAINFO((node.NodeIdx()),(tmpDITName),("SetupMenu::DisplayScreen AddEnum(EL_RNODES, (NodeIdx),(tmpDITName))"))
    }
  }

  if(NewEnumListChar(EL_EDITDELDEVS)) {
    bool FirstEnum=false;
    DITSEngine::DeviceDIT dev = Dits.Device();
    while (dev.Next(THISNODE)) {
      dev.DGetName(tmpDITName);
      AddEnum(EL_EDITDELDEVS,dev.DevUID(),tmpDITName);
      if(!FirstEnum) {
        gotValue(NSSETUP,WHDELDEV,dev.DevUID());
        gotValue(NSSETUP,WHEDITDEV,dev.DevUID());
        FirstEnum=true;
      }
    }
  }

  NewWFLabel  (1,TFT_COL_X(0),  TFT_ROW_Y(0), F("Setup Menu"),      WHTITLE);
  NewWFLabel  (0,TFT_COL_X(0),  TFT_ROW_Y(1), F("AddRT"));
  NewWNumVal  (2,TFT_COL_X(6),  TFT_ROW_Y(1), TUINT+THEX+TSETPD,    WHADDRNODE);
  NewWFLabel  (0,TFT_COL_X(0),  TFT_ROW_Y(2), F("DelRT"));
  NewWEnumVal (3,TFT_COL_X(6),  TFT_ROW_Y(2), EL_RNODES,  true,     WHDELRNODE);
  NewWFLabel  (0,TFT_COL_X(0),  TFT_ROW_Y(3), F("AddDev"));
  NewWEnumVal (4,TFT_COL_X(7),  TFT_ROW_Y(3), EL_ADDDEV, true,      WHADDDEV);
  NewWFLabel  (0,TFT_COL_X(0),  TFT_ROW_Y(4), F("DelDev"));
  NewWEnumVal (5,TFT_COL_X(7),  TFT_ROW_Y(4), EL_EDITDELDEVS, true, WHDELDEV);
  NewWFLabel  (0,TFT_COL_X(0),  TFT_ROW_Y(5), F("EdtDev"));
  NewWEnumVal (6,TFT_COL_X(7),  TFT_ROW_Y(5), EL_EDITDELDEVS, true, WHEDITDEV);
  NewWFLabel  (7,TFT_COL_X(0),  TFT_ROW_Y(6), F("Tode Setup"),      WHTODESETUP);
  NewWFLabel  (8,TFT_COL_X(0),  TFT_ROW_Y(7), F("System"),          WHSYSTEM);
}
uint8_t SetupMenu::Navigate(uint8_t _Button) {
  uint8_t RtnNavKey = OnScreenNavigate(_Button);
  DBUIAAENTER((_Button,HEX),(RtnNavKey,HEX),("SetupMenu::Navigate(_Button)[RtnNavKey]\n"))

  if(RtnNavKey==NAVSETVAL) {

    // Add/Edit Device goes to Add/Edit Device Screen i.e. Handled by DitsUI ScreenNavigate.
    if(SelectedWHandleUID()==WHADDRNODE) { 
      Dits.TxAddRemoteNode(SelectedWValue());
      DBUIAINFO((SelectedWValue(),HEX),("SetupMenu::Navigate [Dits.TxAddRemoteNode(RFAddr)]\n"))
      return NAVKEYNONE;
    }
    if(SelectedWHandleUID()==WHDELRNODE) {
      Dits.DelRemoteNode(SelectedWValue());
      WDisplay(WHDELRNODE,true);  // Clear old
      DelEnums(EL_RNODES);
      DITSEngine::NodeDIT node = Dits.Node();
      while(node.Next()) {
        if(node.NodeIdx()==0) continue;
        node.NGetName(tmpDITName);
        AddEnum(EL_RNODES, node.NodeIdx(),tmpDITName);
        DBUIAAINFO((node.NodeIdx()),(tmpDITName),("SetupMenu::DisplayScreen AddEnum(WHDELRNODE, (NodeIdx),(tmpDITName))"))
      }
      WDisplay(WHDELRNODE); // Display new
      return NAVKEYNONE;
    }
    if(SelectedWHandleUID()==WHDELDEV) {
      Dits.DelThisNodeDevice(SelectedWValue());
      Dits.LDev.DeleteDevice(SelectedWValue());
      WDisplay(WHDELDEV,true);  // Edit/Del use same dev List
      WDisplay(WHEDITDEV,true); // Clear old
      DelEnums(EL_EDITDELDEVS); 
      DITSEngine::DeviceDIT dev = Dits.Device();
      while (dev.Next(THISNODE)) {
        dev.DGetName(tmpDITName);
        AddEnum(EL_EDITDELDEVS,dev.DevUID(),tmpDITName);
      }
      WDisplay(WHDELDEV);   // Display new list
      WDisplay(WHEDITDEV);
    }
    return RtnNavKey;
  }
}
//-------------------------------------------------------------------------------------------------
// TodeSetup
//-------------------------------------------------------------------------------------------------
void TodeSetup::DisplayScreen() {
  ClearScreen();
  node.NGetName(tmpDITName);
  if(NewEnumListF(EL_RADIOID)) {
    AddEnum(EL_RADIOID,0,F("NOTGOT"));
    AddEnum(EL_RADIOID,1,F("UNKNOWN"));
    AddEnum(EL_RADIOID,2,F("E22400T30D"));
    AddEnum(EL_RADIOID,3,F("E22400T33D"));
    AddEnum(EL_RADIOID,4,F("E22900T30D"));
    AddEnum(EL_RADIOID,5,F("E32433T20D"));
    AddEnum(EL_RADIOID,6,F("E32433T30D"));
    AddEnum(EL_RADIOID,7,F("E220400T30D"));
  }
  NewWFLabel  (1,TFT_COL_X(0), TFT_ROW_Y(0), F("Tode Setup"),WHTITLE);
  NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(1), F("Name:"));
  NewWCharVal (2,TFT_COL_X(5), TFT_ROW_Y(1), Dits.DITNameChar, true, WHNODENAME);
  NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(2), F("SecNet:"));
  NewWNumVal  (3,TFT_COL_X(7), TFT_ROW_Y(2), TBYTE+THEX+TSETPD, WHSECNET);
  NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(3), F("Radio:"));
  NewWEnumVal (0,TFT_COL_X(6), TFT_ROW_Y(3), EL_RADIOID, false, WHRADIOID);
  NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(4), F("NetID:"));
  NewWNumVal  (4,TFT_COL_X(6), TFT_ROW_Y(4), TBYTE+THEX+TSETPD, WHNETID, F("0:FF"));
  NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(5), F("RFAddr:"));
  NewWNumVal  (5,TFT_COL_X(7), TFT_ROW_Y(5), TUINT+THEX+TSETPD, WHRFADDR, F("0:FFFF"));
  NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(6), F("Freq:"));
  NewWNumVal  (6,TFT_COL_X(7), TFT_ROW_Y(6), TUINT+TDEC+TSETPD, WHRFFREQ, F("850:930"));

  getValues();
}
uint8_t TodeSetup::Navigate(uint8_t _Button) {
  uint8_t RtnNavKey = OnScreenNavigate(_Button);
  DBUIAENTER((RtnNavKey,HEX),("TodeSetup::Navigate (RtnNavKey)\n"))

  if(RtnNavKey==NAVSETVAL) {
    if(SelectedWHandleUID()==WHNODENAME) { Dits.UpdateThisNodeName(SelectedWchValue()); }
    if(SelectedWHandleUID()==WHSECNET)   { Dits.SecNetCode(SelectedWValue()); }
    if(SelectedWHandleUID()==WHNETID)    { Ebyte.NetID(SelectedWValue()); }
    if(SelectedWHandleUID()==WHRFADDR)   { Ebyte.Address(SelectedWValue()); }
    if(SelectedWHandleUID()==WHRFFREQ)   { Ebyte.Frequency(SelectedWValue()); }
    getValues(true);
    return NAVKEYNONE;
  }
  return RtnNavKey;
}
void TodeSetup::getValues(bool SelOnly) {
  if(SelectedWHandleUID()==WHNODENAME||!SelOnly) {
    DITSEngine::NodeDIT node = Dits.Node(0); node.NGetName(tmpDITName);
    gotValue(NSTODESETUP, WHNODENAME, tmpDITName);
  }
  if(SelectedWHandleUID()==WHSECNET ||!SelOnly) { gotValue(NSTODESETUP, WHSECNET,  Dits.SecNetCode()); }
  if(SelectedWHandleUID()==WHRADIOID||!SelOnly) { gotValue(NSTODESETUP, WHRADIOID, Ebyte.RadioID()); }
  if(SelectedWHandleUID()==WHNETID  ||!SelOnly) { gotValue(NSTODESETUP, WHNETID,   Ebyte.NetID()); }
  if(SelectedWHandleUID()==WHRFADDR ||!SelOnly) { gotValue(NSTODESETUP, WHRFADDR,  Ebyte.Address()); }
  if(SelectedWHandleUID()==WHRFFREQ ||!SelOnly) { gotValue(NSTODESETUP, WHRFFREQ,  Ebyte.Frequency()); }
}
//-------------------------------------------------------------------------------------------------
// SystemMenu
//-------------------------------------------------------------------------------------------------
void SystemMenu::DisplayScreen() {
  ClearScreen();
  if(NewEnumListF(EL_YESNO)) {
    AddEnum(EL_YESNO,0,F("No"));
    AddEnum(EL_YESNO,1,F("Yes"));
  }
  if(NewEnumListF(EL_RF2USB)) {
    AddEnum(EL_RF2USB,1,F("Yes"));
  }
  NewWFLabel  (1,TFT_COL_X(0),  TFT_ROW_Y(0), F("System Menu"),    WHTITLE);
  NewWFLabel  (0,TFT_COL_X(0),  TFT_ROW_Y(1), F("TodeFW:"));
  NewWFLabel  (0,TFT_COL_X(8),  TFT_ROW_Y(1), TODEFW);
  NewWFLabel  (0,TFT_COL_X(0),  TFT_ROW_Y(2), F("DITSver:"));
  NewWFLabel  (0,TFT_COL_X(9),  TFT_ROW_Y(2), DITSVER);
  NewWFLabel  (0,TFT_COL_X(0),  TFT_ROW_Y(3), F("FactRst:"));
  NewWEnumVal (2,TFT_COL_X(8),  TFT_ROW_Y(3), EL_YESNO, true, WHFACTRST);
    gotValue(NSSYSTEM,WHFACTRST,0);
  NewWFLabel  (0,TFT_COL_X(0),  TFT_ROW_Y(4), F("RF2USB:"));
  NewWEnumVal (3,TFT_COL_X(8),  TFT_ROW_Y(4), EL_RF2USB, true, RF2USB);
    gotValue(NSSYSTEM,RF2USB,1);
}
uint8_t SystemMenu::Navigate(uint8_t _Button) {
  uint8_t RtnNavKey = OnScreenNavigate(_Button);
  DBUIAENTER((RtnNavKey,HEX),("SystemMenu::Navigate (RtnNavKey)\n"))

  if(RtnNavKey==NAVSETVAL) {
    if(SelectedWHandleUID()==WHFACTRST) { 
      if(SelectedWValue()==1) {
        for(int i=0; i<EEPROM.length(); i++) { EEPROM.update(i, 0xFF); }
        wdt_enable(WDTO_15MS); // Reboot
        while(1);
      }
    }
    if(SelectedWHandleUID()==RF2USB) {
      Serial.begin(9600);
      Ebyte.Mode(ERFSETMODE);
      delay(15);
      while(digitalRead(2)==HIGH) {
        if(RFSERIAL.available()) Serial.write(RFSERIAL.read());
        if(Serial.available()) RFSERIAL.write(Serial.read());
      }
      Ebyte.Mode(ERFNORMMODE);
      Serial.begin(115200);
    }
    return NAVKEYNONE;
  }
  return RtnNavKey;
}