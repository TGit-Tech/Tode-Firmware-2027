#pragma once

#include <TGTWidgets.h>
#include "DITImplement.h"
#include "LDevices.h"
#include <rf_dits.h>

#define WHTITLE       0x0A00
//#define NAVNEWDEVICE  0xCA
#define NSDEVICEEDIT    0x0A06
#define PINNUMRNG     18,69
#define APINNUMRNG    0,15
// D18-D47
// A0-A16 i.e. 54-69
// So Pin Numbers have to exclude 48-53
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
  LDigitalDev* devLDigitalDev = nullptr;
  LAnalogInDev* devLAnalogInDev = nullptr;
  const __FlashStringHelper* EnumPinModes(uint8_t idx) {  // Tode Pin-Modes defined in LDevices.h
    static const __FlashStringHelper* Modes[] = {F("HiON"), F("LoON"), F("UpHiON"), F("UpLoON")};
    return Modes[idx & 0x03];
  }
};