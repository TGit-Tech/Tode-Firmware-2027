#pragma once

#include <TGTWidgets.h>
#include "DITImplement.h"
#include "LDevices.h"
#include <rf_dits.h>

#define WHTITLE       0x0A00    // Std Widget Handler for Title
#define NSDEVICEEDIT  0x0A06    // Device Setgs Screen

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
  uint8_t       devType = BNONE;
  uint8_t       devAttr = 0;
  char*         tmpDITName; // General use array for DIT get Names
};