#pragma once

#include <TGTWidgets.h>
#include "DITImplement.h"
#include "LDevices.h"
#include <rf_dits.h>

#define NSDEVICEEDIT  0x0A06    // Device Setgs Screen
#define MAXPAGES 2

///@class   DeviceEdit
///@brief   Edit settings/parameters of local devices
///@details Responsibilities:
class DeviceEdit : public TGTScreen {
public:
  DeviceEdit(Adafruit_GFX& _GFX, uint16_t _NScrIdx, DITImplement& _Dits, const uint8_t _devUID)
  : TGTScreen(_GFX,_NScrIdx), Dits(_Dits), devUID(_devUID)
  { tmpDITName = new char[Dits.DITNameChar]; }
  ~DeviceEdit() { delete[] tmpDITName; }

  void DisplayScreen();
  uint8_t Navigate(uint8_t _Button) override;
  void DisplayPage(uint8_t _PageNo);
  
private:
  DITImplement& Dits;
  LDeviceI*     theDevice = nullptr;
  const uint8_t devUID;
  uint8_t       devType = BNONE;
  uint8_t       devAttr = 0;
  char*         tmpDITName; // General use array for DIT get Names
  uint8_t       pgEntryStart[MAXPAGES] = {0};
  uint8_t       pgEntryEnd[MAXPAGES] = {0};
  uint8_t       pgCurrent = 0;

  char*         charBuf = nullptr;
  bool          LoadELtoIdx(uint8_t _EL);
};