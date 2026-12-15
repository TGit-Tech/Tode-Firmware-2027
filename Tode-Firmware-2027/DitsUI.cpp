#include "DitsUI.h"

void DitsUI::Begin() { 
  tmpDITName = new char[Dits.DITNameChar];
  pinMode(DISPLIGHTPIN, OUTPUT);
  digitalWrite(DISPLIGHTPIN, DISPLIGHTACTIVE);  
  GFX.setRotation(2);
  GFX.setFont(&OneSlot9pt7b);
  
  //NodeScreen(Adafruit_GFX& _GFX, uint16_t _NScrIdx, DITImplement& _Dits)
  OnScreen = new NodeScreen(GFX,THISNODE,Dits);
  OnScreen->DisplayScreen(); 
}
bool DitsUI::gotValue(uint16_t _NScrIdx, uint16_t _WHandleUID, uint16_t _Value) {
  if(OnScreen->NScrIdx!=_NScrIdx) return false;
  OnScreen->gotValue(_NScrIdx,_WHandleUID,_Value);
}
void DitsUI::DitUpdate(uint8_t nodeIdx) {
  if(OnScreen==nullptr) return;
  if(OnScreen->NScrIdx==NSSETUP||OnScreen->NScrIdx==nodeIdx) {
    delete OnScreen; OnScreen=nullptr;
    OnScreen = new NodeScreen(GFX,nodeIdx,Dits);
    OnScreen->DisplayScreen();
  }
  Dits.DitUpdateOnNode=0;
}
//'''''''''''''''''''''''''''''''''''( UI Navigation )''''''''''''''''''''''''''''''''''''''''''''''''''
// If switching Screens, the navigation belongs here
uint8_t DitsUI::ScreenNavigate(uint8_t _Button) {
  if(OnScreen==nullptr) { DBUIERROR(("DitsUI::ScreenNavigate OnScreen==nullptr\n")) return _Button; }
  uint8_t RtnNavKey = OnScreen->Navigate(_Button);
  DBUIAAINFO((_Button,HEX),(RtnNavKey,HEX),("DitsUI::ScreenNavigate OnScreen->Navigate(_Button) returned(RtnNavKey)\n"))

  // Node Screen Navigation
  if(OnScreen->NScrIdx <= NSNODEMAX) {
    if(RtnNavKey==NAVKEYLEFT||RtnNavKey==NAVKEYRIGHT) {
      DITSEngine::NodeDIT node = Dits.Node(OnScreen->NScrIdx&NODEIDXMASK);
      if(RtnNavKey==NAVKEYLEFT) {
        DBUIINFO(("DitsUI::ScreenNavigate [<=NSNODEMAX] NAVKEYLEFT Previous Node\n"))
        if (node.Prev()) {
          //NodeScreen(Adafruit_GFX& _GFX, uint16_t _NScrIdx, DITImplement& _Dits)
          delete OnScreen; OnScreen=nullptr; 
          OnScreen = new NodeScreen(GFX,node.NodeIdx(),Dits);
          OnScreen->DisplayScreen();
          return NAVKEYNONE;
        }
      }    
      if(RtnNavKey==NAVKEYRIGHT) {
        DBUIINFO(("DitsUI::Navigate [<=NSNODEMAX] NAVKEYRIGHT Next Node\n"))
        if (node.Next()) { 
          delete OnScreen; OnScreen=nullptr; 
          OnScreen = new NodeScreen(GFX,node.NodeIdx(),Dits);
          OnScreen->DisplayScreen();
          return NAVKEYNONE;
        }
      }
    }
    if(RtnNavKey==NAVKEYSET) { // SET on This Node Title triggers Setup Menu
      if((OnScreen->NScrIdx&NODEIDXMASK) == THISNODE && OnScreen->SelectedWHandleUID()==WHTITLE ) {
        DBUIINFO(("DitsUI::Navigate [<=NSNODEMAX] NAVKEYSET Node->SetupMenu\n"))
        delete OnScreen; OnScreen=nullptr;
        OnScreen = new SetupMenu(GFX,NSSETUP,Dits);
        OnScreen->DisplayScreen();
        return NAVKEYNONE;
      }
    }
    
  //-----------------------------------------------------------------------------------------------
  // NSSETUP Menu Navigation
  //-----------------------------------------------------------------------------------------------
  } else if(OnScreen->NScrIdx == NSSETUP) { 
    if(RtnNavKey==NAVKEYLEFT) {
      DBUIINFO(("DitsUI::ScreenNavigate [NSSETUP] NAVKEYLEFT SetupMenu->Node\n"))
      delete OnScreen; OnScreen=nullptr;
      OnScreen = new NodeScreen(GFX,THISNODE,Dits);
      OnScreen->DisplayScreen();
      return NAVKEYNONE;
    }   
    if(RtnNavKey==NAVKEYGET) { 
      switch(OnScreen->SelectedWHandleUID()) {
        case WHTODESETUP: 
          DBUIINFO(("DitsUI::ScreenNavigate [NSSETUP] NAVKEYGET SetupMenu->TodeSetup\n"))
          delete OnScreen; OnScreen=nullptr;
          OnScreen = new TodeSetup(GFX,NSTODESETUP,Dits,Ebyte);
          OnScreen->DisplayScreen();
          return NAVKEYNONE;
        case WHSYSTEM: 
          DBUIINFO(("DitsUI::ScreenNavigate [NSSETUP] NAVKEYGET SetupMenu->SystemMenu\n"))
          delete OnScreen; OnScreen=nullptr;
          OnScreen = new SystemMenu(GFX,NSSYSTEM,Ebyte);
          OnScreen->DisplayScreen();
          return NAVKEYNONE;
      }
    }
    if(RtnNavKey==NAVSETVAL) {
      uint8_t deviceUID = BNONE;
      const char* _name;
      if(OnScreen->SelectedWHandleUID()==WHADDDEV) {
        switch(OnScreen->SelectedWValue()) {
          case DT_ONOFFOUT:   _name="OnOffOut"; break;
          case DT_ONOFFIN:    _name="OnOffIn"; break;
          case DT_ANAOUTPUT:  _name="AnaOut"; break;
          case DT_ANAINPUT:   _name="AnaIn"; break;
          case DT_TESONAR:    _name="Sonar";break;
          case DT_STSTP3W:    _name="StStp";break;
          case DT_DLSETPOINT: _name="StPt";break;
          case DT_DLMATH:     _name="Math";break;
          default:            _name="New";break;
        }
        deviceUID = Dits.AddThisNodeDevice(OnScreen->SelectedWValue(), 0, _name); //devAttr=0 is DRO+DSCALE1
      } else if (OnScreen->SelectedWHandleUID()==WHEDITDEV) {
        deviceUID = OnScreen->SelectedWValue();
      }
      
      if(deviceUID!=BNONE) {
        BeingEdited_devUID = deviceUID;
        delete OnScreen; OnScreen=nullptr;
        OnScreen = new DeviceEdit(GFX,NSDEVICEEDIT,Dits,deviceUID);
        OnScreen->DisplayScreen();
      }
      return NAVKEYNONE;
    }
  // Setup Menu Sub-Screens LEFT Exit->SetupMenu
  } else if(OnScreen->NScrIdx == NSTODESETUP || OnScreen->NScrIdx == NSDEVICEEDIT || OnScreen->NScrIdx == NSSYSTEM) {  
    if(RtnNavKey==NAVKEYLEFT) {
      DBUIINFO(("DitsUI::ScreenNavigate [NSTODESETUP||NSADDDEV||NSSYSTEM] NAVKEYLEFT ->SetupMenu\n"))
      if(OnScreen->NScrIdx==NSDEVICEEDIT) {BeingEdited_devUID=BNONE;}
      delete OnScreen; OnScreen=nullptr;
      OnScreen = new SetupMenu(GFX,NSSETUP,Dits);
      OnScreen->DisplayScreen();
      return NAVKEYNONE;
    }
  }
  return RtnNavKey;
}
