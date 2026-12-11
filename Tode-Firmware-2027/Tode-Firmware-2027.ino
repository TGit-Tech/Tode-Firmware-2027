#include "Config.h"
#include "DITImplement.h"   // Includes rf_dits.h
#include "LDevices.h"
#include "DitsUI.h"
#include <Adafruit_ST7735.h>
#include <DigKeyPadBD241S.h>
#include <TGTEbyte.h>
#include <BitFields.h>

#define RFSERIAL Serial3  // Tode 'Serial1' JMP-wire (Also Line#92 in DITImplement.h), BD241S 'Serial3' Ebyte
//#define RELAYNODE       // On Compile: Comment out for Handheld.  Leave for Node connected to Relays.
#define DEVLOOPPERSEC 4   // Determines readings/compare per second on devices. Dig exc.sonar is instant.

// Common #define syntax
// WH - Widget Handlers uint16_t
// NS - Navigate Screens uint16_t
// NAV - Button and RtnKeys uint8_t
// BF - Bit Field
class bfMem : public BitFields {
public:
  bfMem() : BitFields(0,0x02FF) { 
    memset(RAM_EEPROM, 0xFF, sizeof(RAM_EEPROM)); 
    UsedPins = 0xFFFF00000003C000ULL; // 16-17 & 48-63 un-available
  }
protected:
  uint8_t pmemRead(int _addr) override { return RAM_EEPROM[_addr]; }
  void pmemWrite(int _addr, uint8_t _value) override { RAM_EEPROM[_addr]=_value; }
private:
  uint8_t RAM_EEPROM[0x0300];
};

Adafruit_ST7735 oDSP(/*cs*/6,/*dc*/7,/*rst*/5);             // TFT Display driver (cs, dc(rs)(cd), rst)
KeyPad*         ButtonCapture = nullptr;                    // Keypad Button Capture
bfMem           bfSetgs;                                    // Local Device Settings storage
LDevices        LDevs(bfSetgs);                             // Local Devices Container
DITImplement    DITS(RFSERIAL, LDevs);                      // RF-DITS Engine Implementation
TGTEbyte        oEbyte(RFSERIAL,/*M0*/9,/*M1*/8,/*AUX*/50); // Ebyte Radio Interface
DitsUI          dUI(oDSP,DITS,oEbyte);                      // Tode User-Interface

uint32_t msLastDevLoop = 0; // Local Device Loop spacer
uint8_t NavKey = 0;         // Button pressed
char* tmpname;              // General use array for DIT get Names

//-------------------------------------
// Debug Displays to track Test Steps
//-------------------------------------
void DumpDITS() {
  Serial.println(F("\nnvvvvvvvvvvvvvvvvvvvvvvvvvv RADIO1 DITS vvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvv"));
  // Step 1: Iterate through Nodes
  DITSEngine::NodeDIT node = DITS.Node();
  while (node.Next()) {
    node.NGetName(tmpname);
    Serial.print(F("NODE ["));Serial.print(node.NodeIdx());Serial.print(F("] "));
    Serial.print(tmpname);Serial.print(F(" (RF: 0x"));Serial.print(node.NRFAddr(), HEX);
    Serial.print(F(") (NDITVer: "));Serial.print(node.NDITVer());Serial.println(")");
   // Step 2: Iterate through ALL devices to find children of this node
    DITSEngine::DeviceDIT dev = DITS.Device();
    while (dev.Next(node.NodeIdx())) {    // List Devices matching node.
      dev.DGetName(tmpname);
      Serial.print(F("  |-- DevUID: "));Serial.print(dev.DevUID());
      Serial.print(F(" | Type: "));Serial.print(dev.DevType(), HEX);
      Serial.print(F(" | Attr: 0x"));Serial.print(dev.DevAttr(), HEX);
      Serial.print(F(" | Name: "));Serial.println(tmpname);
    }
  }
  Serial.println(F("^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n"));
}

void setup() {
  RFSERIAL.begin(9600);        // Start Radio Communications for DITS
  Serial.begin(115200);

  Serial.println(F("DitsUI Test"));
  Serial.print("bfSetgs.dataDef(0)=");
  Serial.println(bfSetgs.dataDef(0));

  tmpname = new char[DITS.DITNameChar];

  DITS.begin();               // Start RF-DITS protocol
  oEbyte.Begin();
  /*
  Variant	Initialization Flag	Notes
  Black Tab	    INITR_BLACKTAB	  Most common 1.8″ variant
  Green Tab	    INITR_GREENTAB	  Different pixel offsets
  Green Tab 2	  INITR_GREENTAB2	  Alternative green tab version
  Red Tab	      INITR_REDTAB	    RGB color order differences
  Mini 160×80	  INITR_MINI160x80	Smaller form factor display
  144 Green Tab	INITR_144GREENTAB	1.44″ square display (128×128)
  */
  oDSP.initR(INITR_BLACKTAB);   //Initialize ST7735 of the GFX
  
  ButtonCapture = new KeyPad(/*Debounce*/300, /*HoldRepeat*/2000, /*BuzzPin*/0xFF);
  ButtonCapture->StartCapture();

  // Standard RF-DITS protocol settings.
  DITS.RadioPktMaxBytes(58);          // 58 is the default.  This can be deleted.
  DITS.RxExpireMS(500);               // 30s is the default.  We keep small for wired-comm.
  DITS.UpdateThisNodeName("DITS");  // Make sure this node has a readable name.
  DITS.SecNetCode(0);                 // Assign the 'User' network security code.

  #if defined(RELAYNODE)
    uint8_t R1devUID = 0xFF, R2devUID = 0xFF, R3devUID = 0xFF, R4devUID = 0xFF;
    DITS.UpdateThisNodeName("Relays");  // Make sure this node has a readable name.
    //DITS.UpdateThisNodeRFAddr(0x0001);  // Make sure DITS has the correct RF Address on record. DON'T USE WITH RADIO
    // Add some local devices to DITS
    R1devUID = DITS.AddThisNodeDevice(DT_ONOFFOUT, DRW, "Relay1");
    DBSAINFO((R1devUID),("DITS.AddThisNodeDevice(DT_ONOFFOUT, DRW, Relay1)=(devUID)\n"))
    R2devUID = DITS.AddThisNodeDevice(DT_ONOFFOUT, DRW, "Relay2");
    DBSAINFO((R2devUID),("DITS.AddThisNodeDevice(DT_ONOFFOUT, DRW, Relay2)=(devUID)\n"))
    R3devUID = DITS.AddThisNodeDevice(DT_STSTP3W, DRW, "StrStp");
    //DBSAINFO((R3devUID),("DITS.AddThisNodeDevice(DT_ONOFFOUT, DRW, Relay3)=(devUID)\n"))
    //R4devUID = DITS.AddThisNodeDevice(DT_STSTP3W, DRW, "Relay4");
    //DBSAINFO((R4devUID),("DITS.AddThisNodeDevice(DT_ONOFFOUT, DRW, Relay4)=(devUID)\n"))
  
    // Assign local device settings
    LDevs.LoadDevice(R1devUID, DT_ONOFFOUT);
    //Setgs(uint8_t _devUID, uint8_t _devType, uint8_t _dataType, uint8_t _fieldIdx, uint16_t _value)
    LDevs.Setgs(R1devUID, DT_ONOFFOUT, ONEPIN, 20);
    LDevs.Setgs(R1devUID, DT_ONOFFOUT, ONEPINPULLUP, false);
    LDevs.Setgs(R1devUID, DT_ONOFFOUT, ONEPINACTLOW, true);
    
    LDevs.LoadDevice(R2devUID, DT_ONOFFOUT);
    LDevs.Setgs(R2devUID, DT_ONOFFOUT, ONEPIN, 21);
    LDevs.Setgs(R2devUID, DT_ONOFFOUT, ONEPINPULLUP, false);
    LDevs.Setgs(R2devUID, DT_ONOFFOUT, ONEPINACTLOW, true);
    
    LDevs.LoadDevice(R3devUID, DT_STSTP3W);
    LDevs.Setgs(R3devUID, DT_STSTP3W, S3WSTRPIN, 22);
    LDevs.Setgs(R3devUID, DT_STSTP3W, S3WSTRACTLOW, true);
    LDevs.Setgs(R3devUID, DT_STSTP3W, S3WSTPPIN, 23);
    LDevs.Setgs(R3devUID, DT_STSTP3W, S3WSTPACTLOW, true);
    LDevs.Setgs(R3devUID, DT_STSTP3W, S3WSTSPIN, false);
    LDevs.Setgs(R3devUID, DT_STSTP3W, S3WSTSACTLOW, true);
    //LDevs.LoadDevice(R4devUID, DT_ONOFFOUT);
    //LDevs.Setgs(R4devUID, DT_ONOFFOUT, ONEPIN, 23);
    //LDevs.Setgs(R4devUID, DT_ONOFFOUT, ONEPINPULLUP, false);
    //LDevs.Setgs(R4devUID, DT_ONOFFOUT, ONEPINACTLOW, true);

  #else
    DITS.UpdateThisNodeName("Handheld");
    //DITS.UpdateThisNodeRFAddr(0x0002);  // Make sure DITS has the correct RF Address on record. DON'T USE WITH RADIO
    //DITS.TxAddRemoteNode(0x0001);
  #endif
  // Start DitsUI
  dUI.Begin();
  if(!oEbyte.FixedTransmission()) oEbyte.FixedTransmission(true);
  oEbyte.AirSpeed(2);
  DITS.setRadioChannel(oEbyte.Channel());
  oEbyte.Mode(ERFNORMMODE);
  DITS.UpdateThisNodeRFAddr(oEbyte.Address());

  DITS.LoadDevices();
}

void loop() {
  uint8_t RtnProcLoop = DITS.ProcLoop();
  if(DITS.RNodeValsMaxIdx!=0) { /*Send Received Remote Values to UI*/ 
    uint16_t OnScreenIdx = dUI.OnScreen->NScrIdx;
    if(OnScreenIdx==DITS.RNodeValsNodeIdx) {
      for(int i=0; i<DITS.RNodeValsMaxIdx; i++) {
        dUI.gotValue(OnScreenIdx, DITS.RdevUID[i], DITS.RdevVal[i]);
      }
    }
    DITS.RdevValReset();
  }
  if(DITS.DitUpdateOnNode!=0) { 
    DBSAINFO((DITS.DitUpdateOnNode),("loop() DITS.DitUpdateOnNode!=0 <DitUpdateOnNode>\n"))
    dUI.DitUpdate(DITS.DitUpdateOnNode); 
  }

  //---------------------------------------------------------------------------
  // Local Device Looping / Updates
  //---------------------------------------------------------------------------
  uint32_t msNow = millis();
  if(msNow - msLastDevLoop >= (1000 / DEVLOOPPERSEC)) {
    msLastDevLoop = msNow;
    // Only Call Dev Loop outside Setup Screens (Check this works with omitEdited)
    // Otherwise pinModes get set before pins are assigned.
    LDevs.LDevProcLoop(dUI.BeingEdited_devUID);
    if(dUI.OnScreen!=nullptr) {   // Load Local Device Values on Every Loop
      if(dUI.OnScreen->NScrIdx==THISNODE) {
        DITSEngine::DeviceDIT dev = DITS.Device();
        while (dev.Next(0)) { dUI.gotValue( 0, dev.DevUID(),  LDevs.Value(dev.DevUID()) ); }
      }
    }
  }
  //---------------------------------------------------------------------------
  // Send Button Presses
  //---------------------------------------------------------------------------
  uint8_t yButton = ButtonCapture->Button();
  if(yButton!=NAVKEYNONE) { 
    NavKey = dUI.ScreenNavigate(yButton);
  
    if(NavKey==NAVSETVAL) {
      uint16_t ScrIdx = dUI.OnScreen->NScrIdx;
      uint16_t WHdevUID = dUI.OnScreen->SelectedWHandleUID();
      uint16_t WValue = dUI.OnScreen->SelectedWValue();
      if(ScrIdx==THISNODE) {
        // A Device was Set on This Node.
        uint16_t WHdevUID = dUI.OnScreen->SelectedWHandleUID();
        LDevs.Value(WHdevUID,dUI.OnScreen->SelectedWValue());
      } else if (ScrIdx<=NSNODEMAX) {
        // A Device was Set on a Remote Node.
        uint8_t NodeIndex = ScrIdx & 0xFF;
        DITS.TxSetRemoteDevVal(NodeIndex, WHdevUID, WValue);
      } else if (ScrIdx==NSSETUP) {
        // Add Remote Node
        //if(WHdevUID==WHADDRNODE) { DITS.TxAddRemoteNode(WValue); }
      }
    }
  }
}
