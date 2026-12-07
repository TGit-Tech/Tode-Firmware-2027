/**********************************************************************************************//**
 * @file    LDevices.h
 * @brief   Local Device Definitions, Interface and Container.
 *          Implementation is independent of RF-DITS.
 *          However; assigned devUID, from DITS, will be the master matching case.
 *          Where the devices naming is stored.
 * @authors<pre>
 *  TGit-Tech     11/2026   Original
 *  </pre>
 * @todo
 *************************************************************************************************/
#pragma once

#include "Config.h"
#include <BitFields.h>
#include <rf_dits.h>

constexpr uint16_t WHJOIN(uint8_t hByte, uint8_t lByte) {return hByte * 256UL + lByte;}
// Supported Device Types(DT)
constexpr uint8_t DT_NOTSET =       0x7F; // DT dataType range (0-29) set in BitFields.h
                          //0,1,2
constexpr int ONOFFBF[] = {6,1,1};
#define DTONOFF 0               // OnOff defIdx, i.e. 1st added
#define ONOFFPIN    DTONOFF,0   // FieldIdx 0, 6b(0-63),Pin
#define ONOFFPULLUP DTONOFF,1   // FieldIdx 1, 1b(0-1), Pin INPUT_PULLUP (Not used on ONOFFIN)
#define ONOFFACTLOW DTONOFF,2   // FieldIdx 2, 1b(0-1), Pin Active Low
constexpr uint8_t DT_ONOFFOUT = 0x7E; ///< On/Off Switching Device
constexpr uint8_t DT_ONOFFIN  = 0x7D; ///< On/Off Reading Device
                          //0,1,2,3,4,5
constexpr int SONARBF[] = {6,1,6,1,1,3};
#define DTSONAR       1           // Sonar defIdx, i.e. 2nd added
#define SNRTPIN       DTSONAR,0   // fieldIdx 0, 6b(0-63),Trig Pin
#define SNRTPINACTLOW DTSONAR,1   // fieldIdx 1, 1b(0-1), Trig Pin Active Low
#define SNREPIN       DTSONAR,2   // fieldIdx 2, 6b(0-63),Echo Pin
#define SNREPINPULLUP DTSONAR,3   // fieldIdx 3, 1b(0-1), Echo Pin INPUT_PULLUP
#define SNREPINACTLOW DTSONAR,4   // fieldIdx 4, 1b(0-1), Echo Pin Active Low
#define SNRSAMPLES    DTSONAR,5   // fieldIdx 5, 3b(0-7), 4x Samples (0, 4, 8, 12, 16, 20, 24, 28) per 250ms@28 = 7sec window.
constexpr uint8_t DT_TESONAR      = 0x7C; ///< Distance Sensing Device
constexpr uint8_t DT_SERSONAR     = 0x7B; ///< Distance Sensing Device
constexpr uint8_t DT_I2CSONAR     = 0x7A; ///< Distance Sensing Device
                          // 0,1,2,3,4,5,6
constexpr int S3WIREBF[] = {6,1,6,1,6,1,1};
#define DTS3WIRE     2           // Start/Stop 3-Wire, i.e. 3rd added
#define S3WSTRPIN     DTS3WIRE,0 // fieldIdx 0, 6b(0-63),Start Pin
#define S3WSTRLOWACT  DTS3WIRE,1 // fieldIdx 1, 1b(0-1), Start Pin Active Low
#define S3WSTPPIN     DTS3WIRE,2 // fieldIdx 2, 6b(0-63),Stop Pin
#define S3WSTPLOWACT  DTS3WIRE,3 // fieldIdx 3, 1b(0-1), Stop Pin Active Low
#define S3WSTSPIN     DTS3WIRE,4 // fieldIdx 4, 6b(0-63),Status Pin
#define S3WSTSPULLUP  DTS3WIRE,5 // fieldIdx 5, 1b(0-1), Status Pin INPUT_PULLUP
#define S3WSTSLOWACT  DTS3WIRE,6 // fieldIdx 6, 1b(0-1), Status Pin Active Low
constexpr uint8_t DT_STSTP3W =      0x7B;    ///< Start Stop 3-Wire
                          //0,1,2  ,3  ,4
constexpr int ANAINBF[] = {4,1,-16,-11,3};
#define DTANAIN     3           // Analog Input, i.e. 4th added
#define AINPIN        DTANAIN,0 // fieldIdx 0, 4b(0-15),      Input Pin
#define AINPINPULLUP  DTANAIN,1 // fieldIdx 1, 1b(0-1),       Input Pin INPUT_PULLUP
#define AINMULT       DTANAIN,2 // fieldIdx 2, 16b(+-32,767), Multiplier
#define AINROFFSET    DTANAIN,3 // fieldIdx 3, 11b(+-1023),   Raw Read Offset
#define AINSAMPLES    DTANAIN,4 // fieldIdx 4, 3b(0-7),       4x Samples (0, 4, 8, 12, 16, 20, 24, 28) per 250ms@28 = 7sec window.
constexpr uint8_t DT_ANAINPUT =     0x7A;    ///< Analog Device (Pressure, Temperature)
                         // 0,1,2,3  ,4  ,5,6,7,8
constexpr int SETPTBF[] = {8,8,8,-11,-11,5,1,3,3};
#define DTSETPT       4         // Setpoint, i.e. 5th added
#define SETPTINDEV    DTSETPT,0 // fieldIdx 0, 8b(0-254),   Input Device UID
#define SETPTOUTNODE  DTSETPT,1 // fieldIdx 1, 8b(0-254),   Output NodeIdx
#define SETPTOUTDEV   DTSETPT,2 // fieldIdx 2, 8b(0-254),   Output Device UID
#define SETPT         DTSETPT,3 // fieldIdx 3, 11b(+-1024), The Setpoint
#define SETPTTOL      DTSETPT,4 // fieldIdx 4, 11b(+-1024), Setpoint Value Tolerance
#define SETPTTIME     DTSETPT,5 // fieldIdx 5, 5b(0-31),    Enum Timeframe Tolerance
#define SETPTSTS      DTSETPT,6 // fieldIdx 6, 1b(0-1),     Status
#define SETPTBELOWDO  DTSETPT,7 // fieldIdx 7, 3b(0-7),     Below Setpoint do (On, Off, Incr++, Decr--, Alarm, IncrByOff, DecrByOff, Do-Nothing)
#define SETPTABOVEDO  DTSETPT,8 // fieldIdx 8, 3b(0-7),     Above Setpoint do (On, Off, Incr++, Decr--, Alarm, IncrByOff, DecrByOff, Do-Nothing)

constexpr uint8_t DT_ANAOUTPUT =    0x79;    ///< Analog Output (PWM control)
constexpr uint8_t DT_DLSETPOINT =   0x78;    ///< Dev Logic Control Boundary
constexpr uint8_t DT_DLMATH =       0x77;    ///< Dev Logic Compare / Math Device

constexpr uint8_t ACTHIGH =0;
constexpr uint8_t ACTLOW  =1;

#define MAXDEVICES    40     // LDeviceI[MAXDEVICES] Pool
#define DISTSAMPLES   20     // Static Samples for Sonar because not Ana & No Dig Sample Rate Setting.
#define DIGPINRNGMIN  18    // Valid Digital Pin Range Start
#define DIGPINRNGMAX  47    // Valid Digital Pin Range End
#define ANAPINRNGMIN   0    // Valid Analog Pin Range Start
#define ANAPINRNGMAX  15    // Valid Analog Pin Range End

//#define SINONE    0x8000  ///< Signed Integer NONE/UNSET

// -------------------------------------------------------------------------------------------------
// Local Device Interface for all Devices.
class LDeviceI {
public:
  LDeviceI(BitFields& _bfSetgs, uint8_t _devUID, const uint8_t _devType): bfSetgs(_bfSetgs), devUID(_devUID), devType(_devType) { }
  virtual ~LDeviceI() {}
  virtual uint16_t  Value() = 0;
  virtual bool      Value(uint16_t _Value) { return false; }
  virtual void      Loop() {}
  virtual uint8_t   DevUID() { return devUID; }
  const uint8_t     devType;
  bool              NewSettings = true;
protected:
  BitFields&  bfSetgs;
  uint8_t     devUID = BNONE;
  bool        bIsValid = false;
};
//---------------------------------------------------------------------------------------
class LOnOffDev : public LDeviceI {
public:
  LOnOffDev(BitFields& _bfSetgs, uint8_t _devUID, const uint8_t _devType)
  : LDeviceI(_bfSetgs,_devUID,_devType) { }
  uint16_t  Value() override;
  bool      Value(uint16_t _Value) override;
private:
  bool      Valid();
  uint8_t   Pin=BNONE;
  bool      PullUp=false, ActLow=false;
};
//---------------------------------------------------------------------------------------
class LSonarDev : public LDeviceI {
public:
  LSonarDev(BitFields& _bfSetgs, uint8_t _devUID, const uint8_t _devType)
  : LDeviceI(_bfSetgs,_devUID,_devType) { }
  ~LSonarDev() { delete[] samples; }
  uint16_t  Value() override;
  void      Loop() override; 
private:
  bool      Valid();
  uint16_t* samples = nullptr;
  bool      RPullUp=false, RActLow=false, TActLow=false;
  uint8_t   PinT=BNONE, PinR=BNONE, sampleDiv = 0, sampleIdx = 0, sampleSize = 0;
};
//---------------------------------------------------------------------------------------
class LAnalogInDev : public LDeviceI {
public:
  LAnalogInDev(BitFields& _bfSetgs, uint8_t _devUID, const uint8_t _devType)
  : LDeviceI(_bfSetgs,_devUID,_devType) { }
  ~LAnalogInDev() { delete[] samples; }
  uint16_t  Value() override;
  void      Loop() override;
private:
  bool      Valid();
  uint16_t* samples = nullptr;
  bool      PullUp=false, ActLow=false;
  uint8_t   Pin=BNONE, sampleDiv = 0, sampleIdx = 0, sampleSize = 0;
};
//---------------------------------------------------------------------------------------
// Local Devices Container by Setgs Type
class LDevices{
public:
  LDevices(BitFields& _bfSetgs);
  uint16_t    Value(uint8_t _devUID);
  bool        Value(uint8_t _devUID, uint16_t _Value);
  bool        LoadDevice(uint8_t _devUID, uint8_t _devType, bool _newSettings = false);
  bool        DeleteDevice(uint8_t _devUID);
  void        LDevProcLoop();
  uint16_t    Setgs(uint8_t _devUID, uint8_t _devType, uint8_t _dataType, uint8_t _fieldIdx);
  bool        Setgs(uint8_t _devUID, uint8_t _devType, uint8_t _dataType, uint8_t _fieldIdx, uint16_t _value);
  uint64_t    UsedPins=0;
protected:  
  BitFields&  bfSetgs;
private:
  LDeviceI* LDevPool[MAXDEVICES] = {nullptr}; uint8_t LDPidx = 0;
  char* tmpname; // General use array for DIT get Names

  uint32_t LDevices::TimeFrameTolMS(uint8_t enumNo) {
    //if (devAddr==INONE) return 0xFFFFFFFF;
    //byte enumNo = bf.getValue(4);
    static const uint16_t TimeframeTolerance[32] PROGMEM = {
      43200, 37800, 32400, 27000, 21600,
      18900, 16200, 13500, 10800,
      9000, 7200, 5400, 3600,
      3000, 2400, 1800, 1200,
      930, 660, 390, 120,
      95, 70, 45, 20,
      15, 10, 5,
      3, 2, 1, 0 };
    return uint32_t(pgm_read_word(&TimeframeTolerance[enumNo])) * 2000;
  }

  const char* LDevices::TimeFrameTolStr(uint8_t enumNo) {
    //switch(bf.getValue(4)) {
    switch(enumNo) {
      case 0: return "24h";   case 1: return "21h";   case 2: return "18h";   case 3: return "15h";   case 4: return "12h";
      case 5: return "10h30"; case 6: return "9h";    case 7: return "7h30";  case 8: return "6h";    case 9: return "5h15";
      case 10: return "4h30"; case 11: return "3h45"; case 12: return "3h";   case 13: return "2h30"; case 14: return "2h";
      case 15: return "1h30"; case 16: return "1h";   case 17: return "60m";  case 18: return "45m";  case 19: return "30m";
      case 20: return "15m";  case 21: return "12m";  case 22: return "10m";  case 23: return "7m";   case 24: return "5m";
      case 25: return "3m";   case 26: return "2m";   case 27: return "1m";   case 28: return "59s";  case 29: return "45s";
      case 30: return "30s";  case 31: return "1s";   default: return "";
    }
  }
};
