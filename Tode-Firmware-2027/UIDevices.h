#pragma once

#include <TGTWidgets.h>
#include "DITImplement.h"
#include "LDevices.h"
#include <rf_dits.h>

#define WHTITLE       0x0A00
//#define NAVNEWDEVICE  0xCA
#define NSDEVICEEDIT    0x0A06
#define PINNUMRNG     18,69     // D18-D47
#define APINNUMRNG    0,15      // A0-A16 i.e. 54-69, but we'll use A(0-15) in Setgs

// General Settings IDs for unified device-pool configuration.
// Lower-Byte reserved for WHandling of dynamic UI-devUID loading.
// Implemented in LDeviceI local device drivers.
constexpr uint16_t SGPIN1        = 0xD000;
constexpr uint16_t SG1PULLUP     = 0xD100;
constexpr uint16_t SG1ACTLOW     = 0xD200;
constexpr uint16_t SGPIN2        = 0xD300;
constexpr uint16_t SG2PULLUP     = 0xD400;
constexpr uint16_t SG2ACTLOW     = 0xD500;

constexpr uint16_t SGMULTNRT     = 0xD600;
constexpr uint16_t SGROFFSET     = 0xD700;
constexpr uint16_t SGSAMPLES     = 0xD800;

constexpr uint16_t SGSETPNT      = 0xD900;
constexpr uint16_t SGINDEV1UID   = 0xDA00;
constexpr uint16_t SGINDEV2UID   = 0xDB00;
constexpr uint16_t SGOPERATOR    = 0xDC00;
constexpr uint16_t SGINTOLR      = 0xDD00;
constexpr uint16_t SGOUTDEVUID   = 0xDE00;
constexpr uint16_t SGTFTOLR      = 0xDF00;
constexpr uint16_t SGBELOWSETDO  = 0xE100;
constexpr uint16_t SGABOVESETDO  = 0xE200;
constexpr uint16_t SGOUTNODEIDX  = 0xE300;
constexpr uint16_t SGISAUTO      = 0xE400;

class DeviceEdit : public TGTScreen {
public:
  DeviceEdit(Adafruit_GFX& _GFX, uint16_t _NScrIdx, DITImplement& _Dits, const uint8_t _devUID)
  : TGTScreen(_GFX,_NScrIdx), Dits(_Dits), devUID(_devUID)
  { tmpDITName = new char[Dits.DITNameChar]; }
  ~DeviceEdit() { delete[] tmpDITName; }

  void DisplayScreen();
  uint8_t Navigate(uint8_t _Button) override;
  
private:
  DITImplement& Dits;
  const uint8_t devUID;
  uint8_t devType = BNONE;
  uint8_t devAttr = 0;
  char* tmpDITName; // General use array for DIT get Names
  LOnOffDev* devLOnOffDev = nullptr;
  LAnalogInDev* devLAnalogInDev = nullptr;
  const __FlashStringHelper* EnumPinModes(uint8_t idx) {  // Tode Pin-Modes defined in LDevices.h
    static const __FlashStringHelper* Modes[] = {F("HiON"), F("LoON"), F("UpHiON"), F("UpLoON")};
    return Modes[idx & 0x03];
  }
};