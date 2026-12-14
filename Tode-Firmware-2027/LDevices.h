/**********************************************************************************************//**
 * @file    LDevices.h
 * @brief   Local Device Definitions, Interface and Container.
 *          Implementation is independent of RF-DITS.
 *          However; the assigned devUID, from DITS, will be the master dev addressing case.
 *          Dits stores the devUID, devAttr and name.
 * @authors<pre>
 *  TGit-Tech     11/2026   Original
 *  </pre>
 * @todo
 *************************************************************************************************/
#pragma once

#include "Config.h"
#include <BitFields.h>
#include <TGTWidgets.h> // For VDataType defines only (i.e. TBYTE+TSETPD)

#define BNONE 0xFF
#define INONE 0xFFFF
#define SPCTLON  0x8000
#define SPCTLOFF 0x7FFF
#define MAXDEVICES    40  // Container LDeviceI[MAXDEVICES] Pool

// Used in UIParams as VDataType additions
#define ENUMLBL    0b00000010       // Bit 1 VDataType for UIParams
#define ENUMENTRY  0b00000011       // Bit 0 VDataType for UIParams
#define ENUMNODES  0b00000100       // Enum all Nodes
#define ENUMDEVS   0b00000101       // Enum all devices
#define TIMEENUMS  0b00000110       // Time Frame Tolerance Enums
#define WHTITLE       0x0A00    // Std Widget Handler for Title
#define WHDEVNAME     0xDC0E
#define WHACCESS      0xDD00
#define WHSCALE       0xDD01
#define WHSPTSETBL    0xDD02

// Board Charactersitics; used in dev.Valid()
#define DIGPINRNGMIN  18  // Valid Digital Pin Range Start
#define DIGPINRNGMAX  47  // Valid Digital Pin Range End
#define ANAPINRNGMIN   0  // Valid Analog Pin Range Start
#define ANAPINRNGMAX  15  // Valid Analog Pin Range End
#define PWMPINRNGMIN  44
#define PWMPINRNGMAX  46

// Other files that need new device driver changes
// UINode, NodeScreen::DisplayScreen; device value widget type per devType
// UITodeSetup, SetupMenu::DisplayScreen, WHADDDEV, AddEnum; how device is added

constexpr uint8_t DT_NOTSET =       0x7F;
//-------------------------------------------------------------------------------------------
// Supported Device Types(DT_XXX)
// with their BitField(bf) Settings(Setgs) Data-Types(DTXXX); range(0-29) set in BitFields.h
// initialized in LDevices constructor i.e. _bfSetgs.defineDataType(DTONEPIN,ONEPINBF)
//vvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvv
constexpr uint8_t     DT_ONOFFOUT   = 0x7E; ///< On/Off Switching Device
constexpr uint8_t     DT_ONOFFIN    = 0x7D; ///< On/Off Reading Device
constexpr uint8_t     DT_ANAOUTPUT  = 0x7C; ///< Analog Output (PWM control) D44,D45,D46
                                 //0,1,2
constexpr int         ONEPINBF[] = {6,1,1};
#define DTONEPIN      0           // OnOff defIdx, i.e. 1st added
#define ONEPIN        DTONEPIN,0   // FieldIdx 0, 6b(0-63),Pin
#define ONEPINPULLUP  DTONEPIN,1   // FieldIdx 1, 1b(0-1), Pin INPUT_PULLUP (Not used on ONOFFIN)
#define ONEPINACTLOW  DTONEPIN,2   // FieldIdx 2, 1b(0-1), Pin Active Low
//vvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvv
constexpr uint8_t     DT_TESONAR      = 0x7B; ///< Distance Sensing Device
constexpr uint8_t     DT_SERSONAR     = 0x7A; ///< Distance Sensing Device
constexpr uint8_t     DT_I2CSONAR     = 0x79; ///< Distance Sensing Device
                                 //0,1,2,3,4,5
constexpr int         SONARBF[] = {6,1,6,1,1,3};
#define DTSONAR       1           // Sonar defIdx, i.e. 2nd added
#define SNRTPIN       DTSONAR,0   // fieldIdx 0, 6b(0-63),Trig Pin
#define SNRTPINACTLOW DTSONAR,1   // fieldIdx 1, 1b(0-1), Trig Pin Active Low
#define SNREPIN       DTSONAR,2   // fieldIdx 2, 6b(0-63),Echo Pin
#define SNREPINPULLUP DTSONAR,3   // fieldIdx 3, 1b(0-1), Echo Pin INPUT_PULLUP
#define SNREPINACTLOW DTSONAR,4   // fieldIdx 4, 1b(0-1), Echo Pin Active Low
#define SNRSAMPLES    DTSONAR,5   // fieldIdx 5, 3b(0-7), 4x Samples (0, 4, 8, 12, 16, 20, 24, 28) per 250ms@28 = 7sec window.
//vvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvv
constexpr uint8_t     DT_STSTP3W =      0x78;    ///< Start Stop 3-Wire
                         // 0,1,2,3,4,5,6
constexpr int S3WIREBF[] = {6,1,6,1,6,1,1};
#define DTS3WIRE      2          // Start/Stop 3-Wire, i.e. 3rd added
#define S3WSTRPIN     DTS3WIRE,0 // fieldIdx 0, 6b(0-63),Start Pin
#define S3WSTRACTLOW  DTS3WIRE,1 // fieldIdx 1, 1b(0-1), Start Pin Active Low
#define S3WSTPPIN     DTS3WIRE,2 // fieldIdx 2, 6b(0-63),Stop Pin
#define S3WSTPACTLOW  DTS3WIRE,3 // fieldIdx 3, 1b(0-1), Stop Pin Active Low
#define S3WSTSPIN     DTS3WIRE,4 // fieldIdx 4, 6b(0-63),Status Pin
#define S3WSTSPULLUP  DTS3WIRE,5 // fieldIdx 5, 1b(0-1), Status Pin INPUT_PULLUP
#define S3WSTSACTLOW  DTS3WIRE,6 // fieldIdx 6, 1b(0-1), Status Pin Active Low
//vvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvv
constexpr uint8_t     DT_ANAINPUT =     0x77;    ///< Analog Device (Pressure, Temperature, etc)
                                 //0,1,_2_,_3_,4
constexpr int         ANAINBF[] = {4,1,-16,-11,3};
#define DTANAIN       3         // Analog Input, i.e. 4th added
#define AINPIN        DTANAIN,0 // fieldIdx 0, 4b(0-15),      Input Pin
#define AINPINPULLUP  DTANAIN,1 // fieldIdx 1, 1b(0-1),       Input Pin INPUT_PULLUP
#define AINMULT       DTANAIN,2 // fieldIdx 2, 16b(+-32,767), Multiplier
#define AINROFFSET    DTANAIN,3 // fieldIdx 3, 11b(+-1023),   Raw Read Offset
#define AINSAMPLES    DTANAIN,4 // fieldIdx 4, 3b(0-7),       4x Samples (0, 4, 8, 12, 16, 20, 24, 28) per 250ms@28 = 7sec window.
//vvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvv
constexpr uint8_t DT_DLMATH =       0x75;    ///< Dev Logic - Compare / Math Device
                               // 0,1,2
constexpr int         MATHBF[] = {8,8,3};
#define DTMATH        5         ///< Math bf data-type
#define MATHDEVIN1    DTMATH,0  ///< fieldIdx 0, 8b(0-254), Input Device1 UID
#define MATHDEVIN2    DTMATH,1  ///< fieldIdx 1, 8b(0-254), Input Device2 UID
#define MATHOPER      DTMATH,2  ///< fieldIdx 2, 3b(0-7),   Math Operation DCLM
//-----------------------------------------------
///@defgroup DCLM [DT] Device Control Logic Mathematics. 
///@{
#define DCLM_ADD        0x00    ///< Less Than or Equal To
#define DCLM_SUBTRACT   0x01    ///< Greater Than or Equal To
#define DCLM_MULTIPLY   0x02    ///< Equal To
#define DCLM_DIVIDE     0x03    ///< Not Equal To
#define DCLM_AVERAGE    0x04
#define DCLM_COPY       0x05
#define DCLM_ICOPY      0x06
///@}
//vvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvv
constexpr uint8_t     DT_DLSETPOINT =   0x76;    ///< Dev Logic - Setpoint Control Boundary
                                // 0,1,2,3_,4,_5,6,7,8,9,10
constexpr int         SETPTBF[] = {8,8,8,10,1,10,5,1,3,3,3};
#define DTSETPT       4           ///< Setpoint bf data-type
#define SETPTINDEV    DTSETPT,0   ///< fieldIdx 0, 8b(0-254),   Input Device UID
#define SETPTOUTNODE  DTSETPT,1   ///< fieldIdx 1, 8b(0-254),   Output NodeIdx
#define SETPTOUTDEV   DTSETPT,2   ///< fieldIdx 2, 8b(0-254),   Output Device UID
#define SETPT         DTSETPT,3   ///< fieldIdx 3, 10b(0-1023), Raw Setpoint  (RF packet Bits(1-15) i.e. >>1 for value)
#define SETPTCTRL     DTSETPT,4   ///< fieldIdx 4, 1b(0-1),     Automation Control On/Off (RF packet Bit(0))
#define SETPTTOL      DTSETPT,5   ///< fieldIdx 5, 10b(0-1023), Raw Setpoint Value Tolerance (+/- variation allowed from setpoint)
#define SETPTTIME     DTSETPT,6   ///< fieldIdx 6, 5b(0-31),    Enum Timeframe Tolerance (how long out-of-tolerance values are ignored)
#define SETPTDOONCE   DTSETPT,7   ///< fieldIdx 7, 1b(0-1),     Do per state change else Do every loop (every loop blocks outside settings)
#define SETPTBELOWDO  DTSETPT,8   ///< fieldIdx 7, 3b(0-7),     Below SETPTDO(On, Off, Incr++, Decr--, Alarm, IncrByOff, DecrByOff, Do-Nothing)
#define SETPTABOVEDO  DTSETPT,9   ///< fieldIdx 8, 3b(0-7),     Above SETPTDO(On, Off, Incr++, Decr--, Alarm, IncrByOff, DecrByOff, Do-Nothing)
#define SETPTEQUALDO  DTSETPT,10  ///< fieldIdx 10,3b(0-7),     Equal SETPTDO(On, Off, Incr++, Decr--, Alarm, IncrByOff, DecrByOff, Do-Nothing)
// SetPoint UISettable goes in devAttr
// - PSI Control: On/Off
// - PSI SetPoint: 32 (if devAttr flags for it)
//-----------------------------------------------
///@defgroup SETPTDO [DT] Setpoint-do enumeration
///@{
#define SETPTDO_NONE      0   ///<
#define SETPTDO_ON        1   ///<
#define SETPTDO_OFF       2   ///<
#define SETPTDO_INCR      3   ///<
#define SETPTDO_DECR      4   ///<
#define SETPTDO_ALRM      5   ///<
#define SETPTDO_INCRBYOFF 6   ///<
#define SETPTDO_DECRBYOFF 7   ///<
#define SETPTSTATENONE    0
#define SETPTSTATEEQUAL   1
#define SETPTSTATEBELOW   2
#define SETPTSTATEABOVE   3
///@}
//---------------------------------------------------------------------------------------------------------------------
///@class   _UIParams
///@brief   Structure for passing device's specific parameters/settings to the UI via DeviceEdit::DisplayScreen
///@details 
struct _UIParams {
  const __FlashStringHelper*  FLabel = nullptr;
  uint16_t  WHandle = INONE;
  uint8_t   DataType = TBYTE+TDEC+TSET;
  uint16_t  MinE = 0;
  uint16_t  Max = 47;
};
extern _UIParams param;
//---------------------------------------------------------------------------------------------------------------------
///@class   LDeviceI
///@brief   Base LDeviceI interface for all devices; the means to communicate with all devices through one interface
///@details 
class LDeviceI {
public:
  LDeviceI(uint8_t _bfDataType, BitFields& _bfSetgs, uint8_t _devUID, const uint8_t _devType)
  : bfDataType(_bfDataType), bfSetgs(_bfSetgs), devUID(_devUID), devType(_devType) { }
  virtual ~LDeviceI() {}
  
  const uint8_t     devType;            // 
  const uint8_t     bfDataType;         // setPoint access to InDev's bfDataType
  bool              NewSettings = true; // Flag to determine if new settings were assigned

  virtual uint16_t  Value() = 0;
  virtual bool      Value(uint16_t _Value) { return false; }
  virtual void      Loop() {}
  virtual uint8_t   DevUID() { return devUID; }
  virtual int       applyMultiOffset(uint16_t _rawValue) { return _rawValue; }
  virtual uint16_t  unapplyMultiOffset(int _multoffValue) { return _multoffValue; }
  virtual const _UIParams&  UIParams(uint8_t pEntry) { param={}; return param; }

protected:
  BitFields&  bfSetgs;
  uint8_t     devUID = BNONE;
  bool        bIsValid = false;
};
//---------------------------------------------------------------------------------------------------------------------
///@class   LOnePinDev
///@brief   A OnePin local device driver for devices who's settings can be stored in dataType ONEPINBF
///@details Supports devType's DT_ONOFFOUT, DT_ONOFFIN, DT_ANAOUTPUT
class LOnePinDev : public LDeviceI {
public:
  LOnePinDev(BitFields& _bfSetgs, uint8_t _devUID, const uint8_t _devType);
  ~LOnePinDev();
  uint16_t  Value() override;
  bool      Value(uint16_t _Value) override;
  const _UIParams&  UIParams(uint8_t pEntry) override;

private:
  bool      Valid();
  uint8_t   Pin=BNONE;
  bool      PullUp=false, ActLow=false;
  uint8_t   LastAnalogWriteValue=0;
};
//---------------------------------------------------------------------------------------------------------------------
///@class   LAnalogInDev
///@brief   Analog Input device driver
///@details Includes parameters AINMULT, AINROFFSET, AINSAMPLES
class LAnalogInDev : public LDeviceI {
public:
  LAnalogInDev(BitFields& _bfSetgs, uint8_t _devUID, const uint8_t _devType);
  ~LAnalogInDev();
  uint16_t  Value() override;
  void      Loop() override;
  const _UIParams&  UIParams(uint8_t pEntry) override;
  int       applyMultiOffset(uint16_t _rawValue) override;
  uint16_t  unapplyMultiOffset(int _multoffValue) override;

private:
  bool      Valid();
  uint16_t* samples = nullptr;
  bool      PullUp=false, ActLow=false;
  uint8_t   Pin=BNONE, sampleDiv = 0, sampleIdx = 0, sampleSize = 0;
  int       Multi=1, ROffset=0;
};
//---------------------------------------------------------------------------------------
class LSonarDev : public LDeviceI {
public:
  LSonarDev(BitFields& _bfSetgs, uint8_t _devUID, const uint8_t _devType);
  ~LSonarDev();
  uint16_t  Value() override;
  void      Loop() override;
  const _UIParams&  UIParams(uint8_t pEntry) override; 
private:
  bool      Valid();
  uint16_t* samples = nullptr;
  bool      RPullUp=false, RActLow=false, TActLow=false;
  uint8_t   PinT=BNONE, PinR=BNONE, sampleDiv = 0, sampleIdx = 0, sampleSize = 0;
};
//---------------------------------------------------------------------------------------
class LStartStop3W : public LDeviceI {
public:
  LStartStop3W(BitFields& _bfSetgs, uint8_t _devUID, const uint8_t _devType);
  ~LStartStop3W();
  uint16_t  Value() override;
  bool      Value(uint16_t _Value) override;
  void      Loop() override;
  const _UIParams&  UIParams(uint8_t pEntry) override; 
private:
  bool      Valid();
  bool      StartActLow=false, StopActLow=false, StatusPullUp=false, StatusActLow=false, bRelease=false;
  uint8_t   pinStart=BNONE, pinStop=BNONE, pinStatus = 0;
  uint32_t  msRelease=0; 
};
//---------------------------------------------------------------------------------------
class LMathDev : public LDeviceI {
public:
  LMathDev(BitFields& _bfSetgs, uint8_t _devUID, const uint8_t _devType, LDeviceI** _pDevPool);
  uint16_t  Value() override;
  const _UIParams&  UIParams(uint8_t pEntry) override; 
private:
  bool      Valid();
  uint8_t   IN1devUID = BNONE, IN2devUID = BNONE, MathOper = BNONE, IN1poolIdx=BNONE, IN2poolIdx=BNONE;
  LDeviceI** pDevPool = nullptr;
};
//---------------------------------------------------------------------------------------
class LSetPoint : public LDeviceI {
public:
  LSetPoint(BitFields& _bfSetgs, uint8_t _devUID, const uint8_t _devType, LDeviceI** _pDevPool);
  uint16_t  Value() override;
  bool      Value(uint16_t _Value) override;
  void      Loop() override;
  const _UIParams&  UIParams(uint8_t pEntry) override; 
private:
  bool        Valid();
  uint8_t     INdevUID=BNONE, OUTnode=BNONE, OUTdevUID=BNONE;
  uint8_t     INdevPoolIdx=BNONE, OUTdevPoolIdx=BNONE;
  LDeviceI**  pDevPool = nullptr;
  uint8_t     TimeFrame=0, BelowDo=0, AboveDo=0, EqualDo=0, lastSPState=SETPTSTATENONE;
  uint16_t    Tolerance=0;
  uint32_t    msOutOfTolAbove=0, msOutOfTolBelow=0, msLastLoop=0;
  uint16_t    uiAboveOffBy=0, uiBelowOffBy=0;
  bool        SPSettable=false, CtrlrOn=false, DoOnce=true;
  int         SetPoint=0;
};
//---------------------------------------------------------------------------------------
// Local Devices Container
class LDevices{
public:
  LDevices(BitFields& _bfSetgs);
  uint16_t    Value(uint8_t _devUID);
  bool        Value(uint8_t _devUID, uint16_t _Value);
  LDeviceI*   LoadDevice(uint8_t _devUID, uint8_t _devType, bool _newSettings = false);
  bool        DeleteDevice(uint8_t _devUID);
  void        LDevProcLoop(uint8_t _omitdevUID = BNONE);
  uint16_t    Setgs(uint8_t _devUID, uint8_t _devType, uint8_t _dataType, uint8_t _fieldIdx);
  bool        Setgs(uint8_t _devUID, uint8_t _devType, uint8_t _dataType, uint8_t _fieldIdx, uint16_t _value);
  uint64_t    UsedPins=0;
protected:  
  BitFields&  bfSetgs;
private:
  LDeviceI* LDevPool[MAXDEVICES] = {nullptr}; uint8_t LDPidx = 0;
  char* tmpname; // General use array for DIT get Names
};
