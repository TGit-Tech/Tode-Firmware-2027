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
#include "Setgs.h"        // EEPROM Local Device Settings via BitFields
#include <rf_dits.h>

// Supported Device Types(DT)
constexpr uint8_t DT_NOTSET =       0x7F;
constexpr uint8_t DT_ONOFFOUT =     0x7E;    ///< On/Off Switching Device
constexpr uint8_t DT_ONOFFIN =      0x7D;    ///< On/Off Reading Device
constexpr uint8_t DT_DIST =         0x7C;    ///< Distance Sensing Device
constexpr uint8_t DT_STSTP3W =      0x7B;    ///< Start Stop 3-Wire
constexpr uint8_t DT_ANAINPUT =     0x7A;    ///< Analog Device (Pressure, Temperature)
constexpr uint8_t DT_ANAOUTPUT =    0x79;    ///< Analog Output (PWM control)
constexpr uint8_t DT_DLSETPOINT =   0x78;    ///< Dev Logic Control Boundary
constexpr uint8_t DT_DLMATH =       0x77;    ///< Dev Logic Compare / Math Device

#define MAXDEVICES    40     // LDeviceI[MAXDEVICES] Pool
#define DISTSAMPLES   20     // Static Samples for Sonar because not Ana & No Dig Sample Rate Setting.
#define DIGPINRNGMIN  18    // Valid Digital Pin Range Start
#define DIGPINRNGMAX  47    // Valid Digital Pin Range End
#define ANAPINRNGMIN   0    // Valid Analog Pin Range Start
#define ANAPINRNGMAX  15    // Valid Analog Pin Range End
//--------------------------------------------------
// Local Device Interface for all Devices.
class LDeviceI {
public:
  LDeviceI(uint8_t _devUID, const uint8_t _devType): devUID(_devUID), devType(_devType) {}
  virtual ~LDeviceI() {}
  virtual uint16_t Value() = 0;
  virtual bool Value(uint16_t _Value) { return false; }
  virtual void Loop() {}
  virtual uint8_t DevUID() { return devUID; }
  virtual bool Setg(uint16_t _setg, uint16_t _value) { return false; }
  virtual uint16_t Setg(uint16_t _setg) { return 0; }
  const uint8_t devType;
protected:
  uint8_t devUID = BNONE;
  bool bNewSetgs = false;
  bool bIsValid = false;
};
//---------------------------------------------------------------------------------------
class LDigitalDev : public LDeviceI, protected SetgsDigital {
public:
  LDigitalDev(uint8_t _devUID, const uint8_t _devType): LDeviceI(_devUID,_devType), SetgsDigital(_devUID)
  { if(_devType==DT_DIST) samples = new uint16_t[DISTSAMPLES](); }
  ~LDigitalDev() { delete[] samples; }
  
  uint16_t  Value() override;
  bool      Value(uint16_t _Value) override;
  void      Loop() override;
  bool      Setg(uint16_t _setg, uint16_t _value) override;
  uint16_t  Setg(uint16_t _setg) override;
private:
  bool      Valid();
  uint8_t   Pin1Offset=0, Pin2Offset=0, sampleDiv = 0, sampleIdx = 0;
  uint16_t* samples = nullptr;
};
//---------------------------------------------------------------------------------------
class LAnalogInDev : public LDeviceI, protected SetgsAnalog {
public:
  LAnalogInDev(uint8_t _devUID, const uint8_t _devType): LDeviceI(_devUID,_devType), SetgsAnalog(_devUID) { }
  ~LAnalogInDev() { delete[] samples; }
  uint16_t  Value() override;
  void      Loop() override;
  bool      Setg(uint16_t _setg, uint16_t _value) override;
  uint16_t  Setg(uint16_t _setg) override;
private:
  bool      Valid();
  uint16_t* samples = nullptr;
  uint8_t   Pin1Offset = 0, sampleDiv = 0, sampleIdx = 0;
};
//---------------------------------------------------------------------------------------
// Local Devices Container by Setgs Type
class LDevices{
public:
  uint16_t  Value(uint8_t _devUID);
  bool      Value(uint8_t _devUID, uint16_t _Value);
  bool      LoadDevice(uint8_t _devUID, uint8_t _devType);
  bool      DeleteDevice(uint8_t _devUID);
  bool      Setg(uint8_t _devUID, uint16_t _setg, uint16_t _value);
  uint16_t  Setg(uint8_t _devUID, uint16_t _setg);
  void      LDevProcLoop();
  
private:
  LDeviceI* LDevPool[MAXDEVICES] = {nullptr}; uint8_t LDPidx = 0;
  char* tmpname; // General use array for DIT get Names
};
