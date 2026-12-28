// LDevices.cpp
#include "LDevices.h"
constexpr uint16_t JOIN(uint8_t hByte, uint8_t lByte) {return hByte * 256UL + lByte;}
//#define BFMAX(...) BFMAX2(__VA_ARGS__)
//#define BFMAX2(array, DT, idx) ((1UL << ((array[idx] < 0) ? -array[idx]-1 : array[idx])) - 1)
//#define BFMIN(...) BFMIN2(__VA_ARGS__)
//#define BFMIN2(array, DT, idx) ((array[idx] < 0) ? -(1L << (-array[idx]-1)) : 0)
_UIParams param;
_UIEnums enums;

//-------------------------------------------------------------------------------------------------
// LDevices Container
//-------------------------------------------------------------------------------------------------
LDevices::LDevices(BitFields& _bfSetgs) : bfSetgs(_bfSetgs) { 
    // These settings are static per Setgs memory.
    _bfSetgs.defineDataType(DTONEPIN,ONEPINBF);
    _bfSetgs.defineDataType(DTSONAR,SONARBF);
    _bfSetgs.defineDataType(DTS3WIRE,S3WIREBF);
    _bfSetgs.defineDataType(DTANAIN,ANAINBF);
    _bfSetgs.defineDataType(DTMATH,MATHBF);
    _bfSetgs.defineDataType(DTSETPT,SETPTBF);
    
}

uint16_t LDevices::Value(uint8_t _devUID) {
  for(uint8_t i=0; i<LDPidx; i++) {
    if(LDevPool[i]==nullptr) continue;
    if(LDevPool[i]->devUID == _devUID) { 
      uint16_t RtnValue = LDevPool[i]->Value();
      //DBHAAINFO((_devUID,HEX),(RtnValue),("DITDevices::Value[GET](DevUID)(RtnValue)\n"))
      return RtnValue; 
    }
  }
  return 0;
}

bool LDevices::Value(uint8_t _devUID, uint16_t _Value) {
  for(uint8_t i=0; i<LDPidx; i++) {
    if(LDevPool[i]==nullptr) continue;
    if(LDevPool[i]->devUID == _devUID) {  
      bool RtnValue = LDevPool[i]->Value(_Value);
      DBHAAAINFO((_devUID,HEX),(_Value),(RtnValue),("LDevices::Value[SET](DevUID,Value)(RtnValue)\n"))
      return RtnValue;
    }
  }
  return false;
}

uint16_t LDevices::Setgs(uint8_t _devUID, uint8_t _devType, uint8_t _dataType, uint8_t _fieldIdx) {
  if(!LoadDevice(_devUID,_devType)) {DBHERROR(("LDevices::Setgs[GET] !LoadDevice\n")) return 0;};
  return bfSetgs.get(_devUID,_dataType,_fieldIdx);
}
bool LDevices::Setgs(uint8_t _devUID, uint8_t _devType, uint8_t _dataType, uint8_t _fieldIdx, uint16_t _value) {
  if(!LoadDevice(_devUID,_devType,true)) {DBHERROR(("LDevices::Setgs[SET] !LoadDevice\n")) return false;}
  return bfSetgs.set(_devUID,_dataType,_fieldIdx,_value);
}

LDeviceI* LDevices::LoadDevice(uint8_t _devUID, uint8_t _devType, bool _newSettings) {
  DBHAAENTER((_devUID,HEX),(_devType,HEX),("LDevices::LoadDevice(devUID,devType)\n"))
  if(_devUID==BNONE) return nullptr;    // Make sure devUID is set.

  // Check for existing devUID Device
  uint8_t DeletedIdx = BNONE;
  for(uint8_t i=0; i<LDPidx; i++) {
    if(LDevPool[i]==nullptr) {DeletedIdx=i;continue;}
    if(LDevPool[i]->devUID == _devUID) { 
      if(LDevPool[i]->devType!=_devType) { DBHERROR(("LDevices::LoadDevice LDevPool[i]->devType!=_devType\n")) return nullptr; }
      if(_newSettings) LDevPool[i]->NewSettings=true;
      return LDevPool[i]; 
    }
  }

  // If not found.  Create new devUID Device, defaults to _newSettings=true
  if(DeletedIdx==BNONE && LDPidx>=MAXDEVICES) { DBHERROR(("LDevices::LoadDevice LDPidx>=MAXDIGDEVICES\n")) return nullptr; }
  uint8_t UseIdx = (DeletedIdx!=BNONE) ? DeletedIdx : LDPidx;

  switch(_devType) {
    case DT_ONOFFOUT:
    case DT_ONOFFIN:
    case DT_ANAOUTPUT:
      LDevPool[UseIdx] = new LOnePinDev(LDevPool, bfSetgs, _devUID, _devType);
      if(DeletedIdx==BNONE) LDPidx++;
      return LDevPool[UseIdx];
    case DT_ANAINPUT:
      LDevPool[UseIdx] = new LAnalogInDev(LDevPool, bfSetgs, _devUID, _devType);
      if(DeletedIdx==BNONE) LDPidx++;
      return LDevPool[UseIdx];
    case DT_TESONAR:
      LDevPool[UseIdx] = new LSonarDev(LDevPool, bfSetgs, _devUID, _devType);
      if(DeletedIdx==BNONE) LDPidx++;
      return LDevPool[UseIdx];
    case DT_STSTP3W:
      LDevPool[UseIdx] = new LStartStop3W(LDevPool, bfSetgs, _devUID, _devType);
      if(DeletedIdx==BNONE) LDPidx++;
      return LDevPool[UseIdx];
    case DT_DLMATH:
      LDevPool[UseIdx] = new LMathDev(LDevPool, bfSetgs, _devUID, _devType);
      if(DeletedIdx==BNONE) LDPidx++;
      return LDevPool[UseIdx];    
    case DT_DLSETPOINT: 
      LDevPool[UseIdx] = new LSetPoint(LDevPool, bfSetgs, _devUID, _devType);
      if(DeletedIdx==BNONE) LDPidx++;
      return LDevPool[UseIdx]; 
  }
  return nullptr;
}

bool LDevices::DeleteDevice(uint8_t _devUID) {
  for(uint8_t i=0;i<LDPidx;i++) {
    if(LDevPool[i]==nullptr) continue;
    if(LDevPool[i]->devUID==_devUID) {
      delete LDevPool[i]; LDevPool[i] = nullptr;
      bfSetgs.dataDel(_devUID);
      return true;
    }
  } 
  return false;
}

void LDevices::LDevProcLoop(uint8_t _omitdevUID) {
  for(uint8_t i=0; i<LDPidx; i++) {                       // Run Loop on Devices
    if(LDevPool[i]==nullptr) continue;
    if(LDevPool[i]->devUID==_omitdevUID) continue;
    LDevPool[i]->Loop();
  }
}
//-------------------------------------------------------------------------------------------------
// LDeviceI Base Interface
//-------------------------------------------------------------------------------------------------
LDeviceI::LDeviceI(LDeviceI** _pDevPool, uint8_t _bfDataType, BitFields& _bfSetgs, uint8_t _devUID, const uint8_t _devType)
:pDevPool(_pDevPool), bfDataType(_bfDataType), bfSetgs(_bfSetgs), devUID(_devUID), devType(_devType) { }
LDeviceI::~LDeviceI() {}
// public:
bool              LDeviceI::Value(uint16_t _Value)                         {return false;}
void              LDeviceI::Loop()                                         {}
uint64_t          LDeviceI::usingPins()                                    {return 0;}
int               LDeviceI::applyMultiOffset(uint16_t _rawValue)           {return _rawValue;}
uint16_t          LDeviceI::unapplyMultiOffset(int _multoffValue)          {return _multoffValue;}
const _UIParams&  LDeviceI::UIParams(uint8_t pEntry)                       {param={}; return param;}
_UIEnums&         LDeviceI::UILoadEnums(uint8_t _EnumList, uint8_t eEntry) {enums={}; return UILoadEnumsDevI(_EnumList,eEntry);}

// protected:
_UIEnums&   LDeviceI::UILoadEnumsDevI(uint8_t _EnumList, uint8_t eEntry) {
  _UIEnums& e = enums;
  switch(_EnumList) {
    case EL_RACCESS:
      e.EnumList=EL_RACCESS;
      switch(eEntry) {
        case 0: e.FLabel=F("RO");   e.EVal=DRO;    break;
        case 1: e.FLabel=F("RW");   e.EVal=DRW;    break;
        case 2: e.FLabel=F("RWSS"); e.EVal=DRWSS;  break;
        case 3: e.FLabel=F("NONE"); e.EVal=DNONE;  break;
      }
      break;
    case EL_DSCALE:
      e.EnumList=EL_DSCALE;
      switch(eEntry) {
        case 0: e.FLabel=F("1");  e.EVal=DSCALE1;   break;  // DSCALE1-DSCALE1000 defined in rf_dits.h
        case 1: e.FLabel=F("10"); e.EVal=DSCALE10;  break;
        case 2: e.FLabel=F("100");e.EVal=DSCALE100; break;
        case 3: e.FLabel=F("1K"); e.EVal=DSCALE1000;break;
      }
      break;
    case EL_YESNO:
      e.EnumList=EL_YESNO;
      switch(eEntry) {
        case 0: e.FLabel=F("Yes");  e.EVal=1;   break;
        case 1: e.FLabel=F("No");   e.EVal=0;   break;
      }
      break;
    case EL_AVAILANAPINS:
    case EL_AVAILIOPINS:
    case EL_AVAILPWMPINS:
      e.EnumList = _EnumList;
      if(eEntry==0) {
        ePinBit=0;
        switch(_EnumList) {
          case EL_AVAILANAPINS: eFreePins=HWANAPINS & ~usedPins(); break;
          case EL_AVAILIOPINS:  eFreePins=HWIOPINS  & ~usedPins(); break;
          case EL_AVAILPWMPINS: eFreePins=HWPWMPINS & ~usedPins(); break;
        }
      }
      for(;ePinBit<64;ePinBit++) {
        if(bitRead64(eFreePins,ePinBit)) {
          bool bAnalog = bitRead64(HWANAPINS,ePinBit);
          uint8_t pin = bAnalog ? ePinBit : ARDIPIN(ePinBit);
          uint8_t len = (pin>=10 ? 2 : 1) + (bAnalog ? 1 : 0);
          delete[] e.Label; e.Label=nullptr;
          e.Label = new char[len+1];
          snprintf(e.Label,len+1,bAnalog ? "A%u" : "%u",pin);
          e.EVal = ePinBit++;
          break;
        }
      }
      break;
  }
  return e;
}
bool      LDeviceI::IsAnPin (uint8_t codepin) {return codepin<16;}
bool      LDeviceI::IsIOPin (uint8_t codepin) {return codepin<16 || (codepin>=28 && codepin<=57);} // A0-A15 || 10 offset D18-D47
bool      LDeviceI::IsPwmPin(uint8_t codepin) {return codepin>=54 && codepin<=56;} // 10 offset D44-D46 offer PWM
uint64_t  LDeviceI::usedPins() {
  uint64_t rtnUsedPins=0;
  for(uint8_t i=0; i<MAXDEVICES; i++) {
    if(pDevPool[i] && pDevPool[i]!=this) { rtnUsedPins |= pDevPool[i]->usingPins(); }
  }
  return rtnUsedPins;
}
bool      LDeviceI::PinAvailable(uint8_t _Pin) {
  if(!IsIOPin(_Pin)) {DBHAERROR((_Pin),("LDeviceI::PinAvailable !IsIOPin(_Pin)\n")) return false; }
  for(uint8_t i=0; i<MAXDEVICES; i++) {
    if(pDevPool[i] && pDevPool[i]!=this) { 
      if(bitRead(pDevPool[i]->usingPins(),_Pin)) {
        DBHAAAERROR((_Pin),(pDevPool[i]->devUID),(pDevPool[i]->devType),("(Pin,devUID,devTypeHEX)LDeviceI::PinAvailable already using Pin\n"))
        return false;
      }
    }
  }
  return true;
}
uint8_t   LDeviceI::freeIOPin(uint64_t _usedPins, uint8_t LastFreeIOPin = BNONE) {
  uint8_t Start = BNONE; if(LastFreeIOPin<BNONE) Start= LastFreeIOPin + 1;
  if(Start>31) {
    // Check Start-D47 then D22-D47
    for(uint8_t i=Start; i<58; i++) { if(!bitRead64(_usedPins,i)) return i; }
    for(uint8_t i=32   ; i<58; i++) { if(!bitRead64(_usedPins,i)) return i; }
  }
  if(Start>27) {
    // Check Start-D21 then D18-D21
    for(uint8_t i=Start; i<32; i++) { if(!bitRead64(_usedPins,i)) return i; }
    for(uint8_t i=28   ; i<32; i++) { if(!bitRead64(_usedPins,i)) return i; }
  }
  if(Start>=0) {
    // Check Start-A15 then A0-A15
    for(uint8_t i=Start; i<16; i++) { if(!bitRead64(_usedPins,i)) return i; }
    for(uint8_t i=0    ; i<16; i++) { if(!bitRead64(_usedPins,i)) return i; }  
  }
  return PINNONE;
}
uint8_t   LDeviceI::freeANPin(uint64_t _usedPins, uint8_t LastFreeANPin = BNONE) {
  uint8_t Start = BNONE; if(LastFreeANPin<BNONE) Start= LastFreeANPin + 1;
  if(Start>=0) {
    // Check Start-A15 then A0-A15
    for(uint8_t i=Start; i<16; i++) { if(!bitRead64(_usedPins,i)) return i; }
    for(uint8_t i=0    ; i<16; i++) { if(!bitRead64(_usedPins,i)) return i; }  
  }
  return PINNONE;
}
uint8_t   LDeviceI::freePWMPin(uint64_t _usedPins, uint8_t LastFreePWMPin = BNONE) {
  uint8_t Start = BNONE; if(LastFreePWMPin<BNONE) Start= LastFreePWMPin + 1;
  if(Start>=54) {
    // Check Start-D44 then D44-D46
    for(uint8_t i=Start; i<57; i++) { if(!bitRead64(_usedPins,i)) return i; }
    for(uint8_t i=54   ; i<57; i++) { if(!bitRead64(_usedPins,i)) return i; }  
  }
  return PINNONE;
}
/* Special Purpose pins to avoid on default assignments
    Pins	Function	Recommendation
    D18–19	Serial1 TX/RX, external interrupts	Reserve
    D20–21	I²C SDA/SCL, external interrupts	Reserve
    D22–23	General GPIO	Available
    D24–43	General GPIO	Available
    D30–37	JTAG functions on ATmega2560	Available if JTAG disabled
    D44–46	PWM outputs	Reserve if you want to preserve PWM
    JTAG: A4–A7 have JTAG alternate functions
*/
//-------------------------------------------------------------------------------------------------
// LOnePinDevice (OnOffIn, OnOffOut, AnalogOut)
//-------------------------------------------------------------------------------------------------
LOnePinDev::LOnePinDev(LDeviceI** _pDevPool, BitFields& _bfSetgs, uint8_t _devUID, const uint8_t _devType)
: LDeviceI(_pDevPool, DTONEPIN, _bfSetgs, _devUID, _devType) {
  
  uint8_t bfDataType = bfSetgs.dataDef(_devUID);    // get dataDef
  if(bfDataType==DTONEPIN) return;                  // previous settings exist
  if(bfDataType!=BNONE) {DBHAAERROR((_devUID),(bfDataType),("(_devUID,bfDataType)LOnePinDev::LOnePinDev bf already defined\n")) return;}

  // New Settings, set defaults
  if(!bfSetgs.dataDef(DTONEPIN,_devUID)) {          // set dataDef
    DBHAERROR((_devUID),("LOnePinDev::LOnePinDev !bfSetgs.dataDef(DTONEPIN,_devUID) bf un-defined, memory or limit breach\n")) 
    return;
  }
  uint64_t UsedPins = usedPins();
  if(_devType==DT_ANAOUTPUT) {bfSetgs.set(_devUID,ONEPIN,freePWMPin(UsedPins)); }
  else                       {bfSetgs.set(_devUID,ONEPIN,freeIOPin(UsedPins));  }
  bfSetgs.set(_devUID,ONEPINPULLUP,0);
  bfSetgs.set(_devUID,ONEPINACTLOW,0);
}
LOnePinDev::~LOnePinDev() {
  if(!bIsValid) return;
  if(Pin!=PINNONE && devType==DT_ANAOUTPUT) digitalWrite(ARDIPIN(Pin),LOW);
  if(Pin!=PINNONE) pinMode(ARDIPIN(Pin),INPUT);
}
uint64_t LOnePinDev::usingPins() {
  if(!Valid()) return 0; uint64_t rtnUsingPins = 0;
  bitSet64(rtnUsingPins,Pin);
  return rtnUsingPins;
}
//-----------------------------------------------------------------------------
uint16_t LOnePinDev::Value() {
  if(!Valid()) return 0;
  if(devType==DT_ANAOUTPUT) { return LastAnalogWriteValue; }
  //DBHAAINFO((bfSetgs.get(devUID,ONEPIN)),(val),("LOnePinDev::Value[GET] digitalRead(Pin)=(val)\n"))
  bool val = digitalRead(ARDIPIN(Pin));
  val = ActLow ? !val : val;
  return val;
}
bool LOnePinDev::Value(uint16_t _Value) {   // 0=OFF, 1=ON
  if(!Valid()) {DBHERROR(("LOnePinDev::Value[SET] !Valid()\n")) return false;}
  if(devType==DT_ONOFFIN) return false;
  if(devType==DT_ANAOUTPUT) { 
    LastAnalogWriteValue = (_Value>255) ? 255 : _Value;
    analogWrite(ARDIPIN(Pin),LastAnalogWriteValue); 
    return true; 
  }
  bool val = (_Value != 0); val = ActLow ? !val : val;
  digitalWrite(ARDIPIN(Pin),val); //DBHAAINFO((Pin),(val),("LOnePinDev::Value[SET] digitalWrite(Pin,val)\n"))
  return true;
}
bool LOnePinDev::Valid() {
  if(!NewSettings) return bIsValid;   // If no new settings were set return IsValid State.
  NewSettings=false;                  // Mark these settings as checked by below.
  bIsValid=false;                     // New settings default invalid till check complete.

  // Check devUID, dataDef then load settings
  if(devUID==BNONE)                     {DBHERROR(("LOnePinDev::Valid devUID==BNONE\n")) return false;}
  if(!bfSetgs.dataDef(DTONEPIN,devUID)) {DBHERROR(("LOnePinDev::Valid !bfSetgs.dataDef(DTONEPIN,_devUID)\n")) return false;}
  Pin     =bfSetgs.get(devUID, ONEPIN);
  PullUp  =bfSetgs.get(devUID, ONEPINPULLUP);
  ActLow  =bfSetgs.get(devUID, ONEPINACTLOW);

  // Check Pin assignment
  if(devType==DT_ANAOUTPUT && !IsPwmPin(Pin)) {DBHAERROR((Pin),("LOnePinDev::Valid devType==DT_ANAOUTPUT && !IsPwmPin(Pin)\n")) return false;}
  if(!IsIOPin(Pin))                           {DBHAERROR((Pin),("LOnePinDev::Valid !IsIOPin(Pin)\n"))                           return false;}
  if(!PinAvailable(Pin))                      {DBHAERROR((Pin),("LOnePinDev::Valid !PinAvailable(Pin)\n"))                      return false;}

  if(devType==DT_ANAOUTPUT)       {pinMode      (ARDIPIN(Pin),OUTPUT);}
    else if(devType==DT_ONOFFOUT) {digitalWrite (ARDIPIN(Pin),ActLow ? HIGH : LOW); pinMode(ARDIPIN(Pin),OUTPUT);}
    else if(devType==DT_ONOFFIN)  {pinMode      (ARDIPIN(Pin),PullUp ? INPUT_PULLUP : INPUT);}
  bIsValid=true;
  return bIsValid; 
}
//-----------------------------------------------------------------------------
const _UIParams& LOnePinDev::UIParams(uint8_t pEntry) { 
  _UIParams& p = (param={});
  switch(devType) {
    case DT_ONOFFOUT:
      switch(pEntry) {
        case 0: p.FLabel=F("On/Off Out");p.WHandle=WHTITLE;   break;
        case 1: p.FLabel=F("Name=");     p.WHandle=WHDEVNAME; break;
        case 2: p.FLabel=F("RAccess=");  p.WHandle=WHACCESS;          p.EnumList=EL_RACCESS;    break;
        case 3: p.FLabel=F("OPin:");     p.WHandle=JOIN(ONEPIN);      p.EnumList=EL_AVAILIOPINS;break;
        case 4: p.FLabel=F("ActLow:");   p.WHandle=JOIN(ONEPINACTLOW);p.EnumList=EL_YESNO;      break;
      }
      break;
    case DT_ONOFFIN:
      switch(pEntry) {
        case 0: p.FLabel=F("On/Off In");p.WHandle=WHTITLE;    break;
        case 1: p.FLabel=F("Name=");    p.WHandle=WHDEVNAME;  break;
        case 2: p.FLabel=F("RAccess="); p.WHandle=WHACCESS;           p.EnumList=EL_RACCESS;    break;
        case 3: p.FLabel=F("IPin:");    p.WHandle=JOIN(ONEPIN);       p.EnumList=EL_AVAILIOPINS;break;
        case 4: p.FLabel=F("PullUp:");  p.WHandle=JOIN(ONEPINPULLUP); p.EnumList=EL_YESNO;      break; 
      }
      break;
    case DT_ANAOUTPUT:
      switch(pEntry) {
        case 0: p.FLabel=F("Analog Out");p.WHandle=WHTITLE;   break;
        case 1: p.FLabel=F("Name=");     p.WHandle=WHDEVNAME; break;
        case 2: p.FLabel=F("RAccess=");  p.WHandle=WHACCESS;      p.EnumList=EL_RACCESS;      break;
        case 3: p.FLabel=F("Scale=");    p.WHandle=WHSCALE;       p.EnumList=EL_DSCALE;       break;
        case 4: p.FLabel=F("OPin:");     p.WHandle=JOIN(ONEPIN);  p.EnumList=EL_AVAILPWMPINS; break; 
      }
      break;
  }
  return p; 
}
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// LAnalogInDevice
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
LAnalogInDev::LAnalogInDev(LDeviceI** _pDevPool, BitFields& _bfSetgs, uint8_t _devUID, const uint8_t _devType)
: LDeviceI(_pDevPool,DTANAIN,_bfSetgs,_devUID,_devType) {
  
  uint8_t bfDataType = bfSetgs.dataDef(_devUID);
  if(bfDataType==DTANAIN) return; // previous settings exist
  if(bfDataType!=BNONE) {DBHAAERROR((_devUID),(bfDataType),("(_devUID,bfDataType)LAnalogInDev::LAnalogInDev bf already defined\n")) return;}
  
  // New Settings, set defaults
  if(!bfSetgs.dataDef(DTANAIN,_devUID)) {DBHAERROR((_devUID),("LAnalogInDev::LAnalogInDev !bfSetgs.dataDef(DTANAIN,_devUID)\n")) return;}
  uint64_t UsedPins = usedPins();
  bfSetgs.set(_devUID,AINPIN,freeANPin(UsedPins));
  bfSetgs.set(_devUID,AINPINPULLUP,0);
  bfSetgs.set(_devUID,AINMULT,1);
  bfSetgs.set(_devUID,AINROFFSET,0);
  bfSetgs.set(_devUID,AINSAMPLES,0);
}
LAnalogInDev::~LAnalogInDev() { 
  delete[] samples; if(!bIsValid) return; 
  if(Pin!=PINNONE) pinMode(ARDIPIN(Pin),INPUT);
}
uint64_t LAnalogInDev::usingPins() {
  if(!Valid()) return 0; uint64_t rtnUsingPins = 0;
  bitSet64(rtnUsingPins,Pin);
  return rtnUsingPins;
}
//-----------------------------------------------------------------------------
uint16_t LAnalogInDev::Value() {
  if(!Valid()) return 0;
  if(samples==nullptr||!sampleDiv) return applyMultiOffset(analogRead(ARDIPIN(Pin)));
  uint32_t sum = 0;
  for(uint8_t i=0; i<sampleDiv; i++) sum += samples[i];
  DBHAAINFO((sum),(sampleDiv),("(sum,sampleDiv)"))
  return applyMultiOffset(sum / sampleDiv);
}
void LAnalogInDev::Loop() {
  if(!Valid()) return;
  if(samples==nullptr) return;
  if(sampleDiv<sampleSize) sampleDiv++;
  samples[sampleIdx] = analogRead(ARDIPIN(Pin));
  //DBHAAINFO((sampleIdx),(samples[sampleIdx]),("sampleIdx,samples[sampleIdx] LAnalogInDev::Loop\n"))
  if(++sampleIdx>=sampleSize) sampleIdx = 0;
}
bool LAnalogInDev::Valid() {
  if(!NewSettings) return bIsValid;   // If no new settings were set return IsValid State.
  NewSettings=false;                  // Mark these settings as checked by below.
  bIsValid=false;                     // New settings default invalid till check complete.
  
  // Check devUID, dataDef
  if(devUID==BNONE) {DBHERROR(("LAnalogInDev::Valid devUID==BNONE\n")) return false;}
  if(!bfSetgs.dataDef(DTANAIN,devUID)) {DBHERROR(("LAnalogInDev::Valid !bfSetgs.dataDef(DTANAIN,_devUID)\n")) return false;}
  Pin = bfSetgs.get(devUID,AINPIN);
  Multi = bfSetgs.get(devUID,AINMULT);
  ROffset = bfSetgs.get(devUID,AINROFFSET);

  // Check Pin assignment
  if(!IsAnPin(Pin))       {DBHAERROR((Pin),("LAnalogInDev::Valid !IsAnPin(Pin)\n"))       return false;}
  if(!PinAvailable(Pin))  {DBHAERROR((Pin),("LAnalogInDev::Valid !PinAvailable(Pin)\n"))  return false;}
  
  if(Multi==0) {DBHERROR(("LAnalogInDev::Valid Multi==0")) return false;}
  pinMode(ARDIPIN(Pin), bfSetgs.get(devUID,AINPINPULLUP) ? INPUT_PULLUP : INPUT );
  
  // Setup samples
  delete[] samples; samples = nullptr;
  sampleDiv = 0, sampleIdx = 0;
  sampleSize=bfSetgs.get(devUID, AINSAMPLES)*4;
  if(sampleSize!=0) samples = new uint16_t[sampleSize]();
  
  // Finally validate
  bIsValid=true;
  return bIsValid;
}
int LAnalogInDev::applyMultiOffset(uint16_t _rawValue) {
  if(!Valid()) return 0;
  return (_rawValue+ROffset)*Multi;
}
uint16_t LAnalogInDev::unapplyMultiOffset(int _multoffValue) { 
  if(!Valid()) return 0;
  return (_multoffValue/Multi)-ROffset;
}
const _UIParams& LAnalogInDev::UIParams(uint8_t pEntry) { 
  _UIParams& p = (param={});
  switch(pEntry) {
    case 0: p.FLabel=F("Analog In");  p.WHandle=WHTITLE;    break;
    case 1: p.FLabel=F("Name=");      p.WHandle=WHDEVNAME;  break;
    case 2: p.FLabel=F("RAccess=");   p.WHandle=WHACCESS;          p.EnumList=EL_RACCESS;        break;
    case 3: p.FLabel=F("Scale=");     p.WHandle=WHSCALE;           p.EnumList=EL_DSCALE;         break;
    case 4: p.FLabel=F("IPin:");      p.WHandle=JOIN(AINPIN);      p.EnumList=EL_AVAILANAPINS;   break;
    case 5: p.FLabel=F("PullUp:");    p.WHandle=JOIN(AINPINPULLUP);p.EnumList=EL_YESNO;          break;
    case 6: p.FLabel=F("ROffset:");   p.WHandle=JOIN(AINROFFSET);  p.FNumRng=F("-1023:1023");    p.DataType=TSINT+TDEC+TSETPD; break;
    case 7: p.FLabel=F("Mult/1K:");   p.WHandle=JOIN(AINMULT);     p.FNumRng=F("-32,767:32,767");p.DataType=TSINT+TDEC+TSETPD; break;
    case 8: p.FLabel=F("Samples(x4:");p.WHandle=JOIN(AINSAMPLES);  p.FNumRng=F("0:7");           p.DataType=TBYTE+TDEC+TSET;   break;
  }
  return p; 
}
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
// LSonarDev
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
LSonarDev::LSonarDev(LDeviceI** _pDevPool, BitFields& _bfSetgs, uint8_t _devUID, const uint8_t _devType)
: LDeviceI(_pDevPool,DTSONAR,_bfSetgs,_devUID,_devType) { 
  uint8_t bfDataType = bfSetgs.dataDef(_devUID);
  if(bfDataType==DTSONAR) return; // previous settings exist
  if(bfDataType!=BNONE) {DBHAAERROR((_devUID),(bfDataType),("(_devUID,bfDataType)LSonarDev::LSonarDev bf already defined\n")) return;}
  
  // New Settings, set defaults
  if(!bfSetgs.dataDef(DTSONAR,_devUID)) {
    DBHAERROR((_devUID),("LOnePinDev::LOnePinDev !bfSetgs.dataDef(DTSONAR,_devUID) bf un-defined, memory or limit breach\n")) return;}
  uint64_t UsedPins = usedPins(); uint8_t freePin1=PINNONE, freePin2=PINNONE;
  freePin1=freeIOPin(UsedPins); bitSet64(UsedPins,freePin1);
  freePin2=freeIOPin(UsedPins,freePin1);
  bfSetgs.set(_devUID,SNRTPIN,freePin1);
  bfSetgs.set(_devUID,SNREPIN,freePin2);
  bfSetgs.set(_devUID,SNRTPINACTLOW,0); // set default values
  bfSetgs.set(_devUID,SNREPINPULLUP,0);
  bfSetgs.set(_devUID,SNREPINACTLOW,0);
  bfSetgs.set(_devUID,SNRSAMPLES,0);
}
LSonarDev::~LSonarDev() { 
  delete[] samples; if(!bIsValid) return;
  if(PinT!=PINNONE) pinMode(ARDIPIN(PinT),INPUT);
  if(PinR!=PINNONE) pinMode(ARDIPIN(PinR),INPUT);
}
uint64_t LSonarDev::usingPins() {
  if(!Valid()) return 0; uint64_t rtnUsingPins = 0;
  bitSet64(rtnUsingPins,PinT);
  bitSet64(rtnUsingPins,PinR);
  return rtnUsingPins;
}
//-----------------------------------------------------------------------------
uint16_t LSonarDev::Value() {
  if(!Valid()) return 0;
  if(samples==nullptr) {
    digitalWrite(ARDIPIN(PinT), TActLow ? HIGH : LOW);delayMicroseconds(2); // generate 10-microsecond pulse to TRIG pin
    digitalWrite(ARDIPIN(PinT), TActLow ? LOW : HIGH);delayMicroseconds(10); 
    digitalWrite(ARDIPIN(PinT), TActLow ? HIGH : LOW);
    unsigned long duration = pulseIn(ARDIPIN(PinR), RActLow ? LOW : HIGH, 30000UL); // measure duration of pulse from ECHO pin
    return (uint16_t)(duration * 100UL / 148UL); // Return in 1/100ths of an inch    
  }
  if(!sampleDiv) return 0;
  uint32_t sum = 0;
  for(uint8_t i=0; i<sampleDiv; i++) sum += samples[i];
  return sum / sampleDiv;
}

void LSonarDev::Loop() {
  if(!Valid()) return;
  if(samples==nullptr) return;
  
  if(sampleDiv<sampleSize) sampleDiv++;
  digitalWrite(ARDIPIN(PinT), TActLow ? HIGH : LOW);delayMicroseconds(2); // generate 10-microsecond pulse to TRIG pin
  digitalWrite(ARDIPIN(PinT), TActLow ? LOW : HIGH);delayMicroseconds(10); 
  digitalWrite(ARDIPIN(PinT), TActLow ? HIGH : LOW);
  unsigned long duration = pulseIn(ARDIPIN(PinR), RActLow ? LOW : HIGH, 30000UL); // measure duration of pulse from ECHO pin
  samples[sampleIdx] = (uint16_t)(duration * 100UL / 148UL); // Return in 1/100ths of an inch.
  if(++sampleIdx>=sampleSize) sampleIdx = 0;
  //DBHAAINFO((sampleIdx),(samples[sampleIdx]),("sampleIdx,samples[sampleIdx] LSonarDev::Loop\n"))
}

bool LSonarDev::Valid() {
  if(!NewSettings) return bIsValid;   // If no new settings were set return IsValid State.
  NewSettings=false;                  // Mark these settings as checked by below.
  bIsValid=false;                     // New settings default invalid till check complete.

  // Check devUID, dataDef & Un-Reserve all last used Pin Numbers.
  if(devUID==BNONE) {DBHERROR(("LSonarDev::Valid devUID==BNONE\n")) return false;}
  if(!bfSetgs.dataDef(DTSONAR,devUID)) {DBHERROR(("LSonarDev::Valid !bfSetgs.dataDef(DTSONAR,_devUID)\n")) return false;}
  PinT      =bfSetgs.get(devUID, SNRTPIN);
  TActLow   =bfSetgs.get(devUID, SNRTPINACTLOW);
  PinR      =bfSetgs.get(devUID, SNREPIN);
  RPullUp   =bfSetgs.get(devUID, SNREPINPULLUP);
  RActLow   =bfSetgs.get(devUID, SNREPINACTLOW);
  
  // Check Pin assignment
  if(!IsIOPin(PinT))      {DBHAERROR((PinT),("LSonarDev::Valid !IsIOPin(PinT)\n"))       return false;}
  if(!PinAvailable(PinT)) {DBHAERROR((PinT),("LSonarDev::Valid !PinAvailable(PinT)\n"))  return false;}
  if(!IsIOPin(PinR))      {DBHAERROR((PinR),("LSonarDev::Valid !IsIOPin(PinR)\n"))       return false;}
  if(!PinAvailable(PinR)) {DBHAERROR((PinR),("LSonarDev::Valid !PinAvailable(PinR)\n"))  return false;}
  if(PinT==PinR) {
    DBHAAERROR((PinT),(PinR),("(PinT,PinR)LSonarDev::Valid Pins not unique\n"))
    return false;
  }

  // Reserve Pin assignment, A0 adj after
  digitalWrite(ARDIPIN(PinT),TActLow ? HIGH : LOW);
  pinMode(ARDIPIN(PinT),OUTPUT);
  pinMode(ARDIPIN(PinR),RPullUp ? INPUT_PULLUP : INPUT);

  delete[] samples; samples = nullptr;
  sampleDiv = 0, sampleIdx = 0;
  sampleSize=bfSetgs.get(devUID, SNRSAMPLES)*4;
  if(sampleSize!=0) samples = new uint16_t[sampleSize]();

  bIsValid=true;
  return bIsValid; 
}
//-----------------------------------------------------------------------------
const _UIParams& LSonarDev::UIParams(uint8_t pEntry) { 
  _UIParams& p = (param={});
  switch(devType) {
    case DT_TESONAR:
      switch(pEntry) {
        case 0: p.FLabel=F("TESonar"); p.WHandle=WHTITLE;         break;
        case 1: p.FLabel=F("Name=");   p.WHandle=WHDEVNAME;       break;
        case 2: p.FLabel=F("RAccess=");p.WHandle=WHACCESS;            p.EnumList=EL_RACCESS;      break;
        case 3: p.FLabel=F("Scale=");  p.WHandle=WHSCALE;             p.EnumList=EL_DSCALE;       break;
        case 4: p.FLabel=F("TriPin:"); p.WHandle=JOIN(SNRTPIN);       p.EnumList=EL_AVAILIOPINS;  break;
        case 5: p.FLabel=F("ActLow:"); p.WHandle=JOIN(SNRTPINACTLOW); p.EnumList=EL_YESNO;        break;
        case 6: p.FLabel=F("EchoPin:");p.WHandle=JOIN(SNREPIN);       p.EnumList=EL_AVAILIOPINS;  break;
        case 7: p.FLabel=F("PullUp:"); p.WHandle=JOIN(SNREPINPULLUP); p.EnumList=EL_YESNO; break; 
        case 8: p.FLabel=F("ActLow:"); p.WHandle=JOIN(SNREPINACTLOW); p.EnumList=EL_YESNO; break;
      }
      break;
    case DT_SERSONAR:
      switch(pEntry) {
        case 0: p.FLabel=F("SerSonar");p.WHandle=WHTITLE;   break;
        case 1: p.FLabel=F("Name=");   p.WHandle=WHDEVNAME; break;    
        case 2: p.FLabel=F("RAccess=");p.WHandle=WHACCESS;      p.EnumList=EL_RACCESS;  break;
        case 3: p.FLabel=F("Scale=");  p.WHandle=WHSCALE;       p.EnumList=EL_DSCALE;   break;
        case 4: p.FLabel=F("Serial:"); p.WHandle=JOIN(ONEPIN);  p.FNumRng=F("1:3");     break;
      }
      break;
    case DT_I2CSONAR:
      switch(pEntry) {
        case 0: p.FLabel=F("I2CSonar");p.WHandle=WHTITLE;   break;
        case 1: p.FLabel=F("Name=");   p.WHandle=WHDEVNAME; break;
        case 2: p.FLabel=F("RAccess=");p.WHandle=WHACCESS;      p.EnumList=EL_RACCESS;  break;
        case 3: p.FLabel=F("Scale=");  p.WHandle=WHSCALE;       p.EnumList=EL_DSCALE;   break;
        case 4: p.FLabel=F("I2C:");    p.WHandle=JOIN(ONEPIN);  p.FNumRng=F("0:1"); break; 
      }
      break;
  }
  return p; 
}
//-------------------------------------------------------------------------------------------------
// LStartStop3W
//-------------------------------------------------------------------------------------------------
LStartStop3W::LStartStop3W(LDeviceI** _pDevPool, BitFields& _bfSetgs, uint8_t _devUID, const uint8_t _devType)
: LDeviceI(_pDevPool,DTS3WIRE,_bfSetgs,_devUID,_devType) { 
  
  uint8_t bfDataType = bfSetgs.dataDef(_devUID);
  if(bfDataType==DTS3WIRE) return; // previous settings exist
  if(bfDataType!=BNONE) {DBHAAERROR((_devUID),(bfDataType),("(_devUID,bfDataType)LStartStop3W::LStartStop3W bf already defined\n")) return;}
  
  // New Settings, set defaults
  if(!bfSetgs.dataDef(DTS3WIRE,_devUID)) {
    DBHAERROR((_devUID),("LOnePinDev::LOnePinDev !bfSetgs.dataDef(DTS3WIRE,_devUID) bf un-defined, memory or limit breach\n")) return;}
  uint64_t UsedPins = usedPins(); uint8_t freePin1=PINNONE, freePin2=PINNONE, freePin3=PINNONE;
  freePin1=freeIOPin(UsedPins); bitSet64(UsedPins,freePin1);
  freePin2=freeIOPin(UsedPins,freePin1); bitSet64(UsedPins,freePin2);
  freePin3=freeIOPin(UsedPins,freePin2);  
  bfSetgs.set(_devUID,S3WSTRPIN,freePin1);
  bfSetgs.set(_devUID,S3WSTPPIN,freePin2);
  bfSetgs.set(_devUID,S3WSTSPIN,freePin3);
  bfSetgs.set(_devUID,S3WSTRACTLOW,0); // set default values
  bfSetgs.set(_devUID,S3WSTPACTLOW,0);
  bfSetgs.set(_devUID,S3WSTSPULLUP,0);
  bfSetgs.set(_devUID,S3WSTSACTLOW,0);
}
LStartStop3W::~LStartStop3W() {
  if(!bIsValid) return;
  if(pinStart!=PINNONE)   pinMode(ARDIPIN(pinStart),INPUT);
  if(pinStop!=PINNONE)    pinMode(ARDIPIN(pinStop),INPUT);
  if(pinStatus!=PINNONE)  pinMode(ARDIPIN(pinStatus),INPUT);
}
uint64_t LStartStop3W::usingPins() {
  if(!Valid()) return 0; uint64_t rtnUsingPins = 0;
  bitSet64(rtnUsingPins,pinStart);
  bitSet64(rtnUsingPins,pinStop);
  bitSet64(rtnUsingPins,pinStatus);
  return rtnUsingPins;
}
//-----------------------------------------------------------------------------
uint16_t LStartStop3W::Value() {
  if(!Valid()) return 0;
  bool val = digitalRead(ARDIPIN(pinStatus));
  val = StatusActLow ? !val : val;
  return val;
}
bool LStartStop3W::Value(uint16_t _Value) {
  if(!Valid()) {DBHERROR(("LStartStop3W::Value[SET] !Valid()\n")) return false;}
  if(bRelease!=false) return false;
  bool val = (_Value != 0);
  if(val) {digitalWrite(ARDIPIN(pinStart),StartActLow ? LOW : HIGH);}
  else    {digitalWrite(ARDIPIN(pinStop),StopActLow ? LOW : HIGH);}
  bRelease=true; msRelease=millis();
  //DBHAAINFO((Pin),(val),("LOnePinDev::Value[SET] digitalWrite(Pin,val)\n"))
  return true;
}
void LStartStop3W::Loop() {
  if(!Valid()) return;
  if(!bRelease) return;
  if(millis()-msRelease>=1000) {
    digitalWrite(ARDIPIN(pinStart),StartActLow ? HIGH : LOW);
    digitalWrite(ARDIPIN(pinStop),StopActLow ? HIGH : LOW);
    bRelease=false;
  }
}
bool LStartStop3W::Valid() {
  if(!NewSettings) return bIsValid;   // If no new settings were set return IsValid State.
  NewSettings=false;                  // Mark these settings as checked by below.
  bIsValid=false;                     // New settings default invalid till check complete.
  
  // Check devUID, dataDef & Un-Reserve all last used Pin Numbers.
  if(devUID==BNONE) {DBHERROR(("LStartStop3W::Valid devUID==BNONE\n")) return false;}
  if(!bfSetgs.dataDef(DTS3WIRE,devUID)) {DBHERROR(("LStartStop3W::Valid !bfSetgs.dataDef(DTS3WIRE,devUID)\n")) return false;}
  pinStart      =bfSetgs.get(devUID, S3WSTRPIN);
  StartActLow   =bfSetgs.get(devUID, S3WSTRACTLOW);
  pinStop       =bfSetgs.get(devUID, S3WSTPPIN);
  StopActLow    =bfSetgs.get(devUID, S3WSTPACTLOW);
  pinStatus     =bfSetgs.get(devUID, S3WSTSPIN);  
  StatusPullUp  =bfSetgs.get(devUID, S3WSTSPULLUP);  
  StatusActLow  =bfSetgs.get(devUID, S3WSTSACTLOW);  

  // Check Pin assignment
  if(!IsIOPin(pinStart))       {DBHAERROR((pinStart),("LStartStop3W::Valid !IsIOPin(pinStart)\n"))         return false;}
  if(!PinAvailable(pinStart))  {DBHAERROR((pinStart),("LStartStop3W::Valid !PinAvailable(pinStart)\n"))    return false;}
  if(!IsIOPin(pinStop))        {DBHAERROR((pinStop),("LStartStop3W::Valid !IsIOPin(pinStop)\n"))           return false;}
  if(!PinAvailable(pinStop))   {DBHAERROR((pinStop),("LStartStop3W::Valid !PinAvailable(pinStop)\n"))      return false;}
  if(!IsIOPin(pinStatus))      {DBHAERROR((pinStatus),("LStartStop3W::Valid !IsIOPin(pinStatus)\n"))       return false;}
  if(!PinAvailable(pinStatus)) {DBHAERROR((pinStatus),("LStartStop3W::Valid !PinAvailable(pinStatus)\n"))  return false;}
  if(pinStart==pinStop || pinStart==pinStatus || pinStop==pinStatus) {
    DBHAAAERROR((pinStart),(pinStop),(pinStatus),("(pinStart,pinStop,pinStatus)LStartStop3W::Valid Pins not unique\n"))
    return false;
  }

  if(StartActLow) digitalWrite(ARDIPIN(pinStart),HIGH);
  pinMode(ARDIPIN(pinStart),OUTPUT);
  if(StopActLow) digitalWrite(ARDIPIN(pinStop),HIGH);
  pinMode(ARDIPIN(pinStop),OUTPUT);
  pinMode(ARDIPIN(pinStatus),StatusPullUp ? INPUT_PULLUP : INPUT);
  
  bIsValid=true;
  return bIsValid;
}
//-----------------------------------------------------------------------------
const _UIParams& LStartStop3W::UIParams(uint8_t pEntry) { 
  _UIParams& p = (param={});
  switch(pEntry) {
    case 0: p.FLabel=F("StartStop3W");p.WHandle=WHTITLE;    break;
    case 1: p.FLabel=F("Name=");      p.WHandle=WHDEVNAME;  break;
    case 2: p.FLabel=F("RAccess=");   p.WHandle=WHACCESS;           p.EnumList=EL_RACCESS;      break;
    case 3: p.FLabel=F("StrPin:");    p.WHandle=JOIN(S3WSTRPIN);    p.EnumList=EL_AVAILIOPINS;  break;
    case 4: p.FLabel=F("ActLow:");    p.WHandle=JOIN(S3WSTRACTLOW); p.EnumList=EL_YESNO;        break;
    case 5: p.FLabel=F("StpPin:");    p.WHandle=JOIN(S3WSTPPIN);    p.EnumList=EL_AVAILIOPINS;  break;
    case 6: p.FLabel=F("ActLow:");    p.WHandle=JOIN(S3WSTPACTLOW); p.EnumList=EL_YESNO;        break;   
    case 7: p.FLabel=F("StsPin:");    p.WHandle=JOIN(S3WSTSPIN);    p.EnumList=EL_AVAILIOPINS;  break;
    case 8: p.FLabel=F("PullUp:");    p.WHandle=JOIN(S3WSTSPULLUP); p.EnumList=EL_YESNO;        break; 
    case 9: p.FLabel=F("ActLow:");    p.WHandle=JOIN(S3WSTSACTLOW); p.EnumList=EL_YESNO;        break;
  }
  return p; 
}
//-------------------------------------------------------------------------------------------------
// LMathDev
//-------------------------------------------------------------------------------------------------
LMathDev::LMathDev(LDeviceI** _pDevPool, BitFields& _bfSetgs, uint8_t _devUID, const uint8_t _devType)
: LDeviceI(_pDevPool,DTMATH,_bfSetgs,_devUID,_devType) { 
  uint8_t bfDataType = bfSetgs.dataDef(_devUID);
  if(bfDataType==DTMATH) return; // previous settings exist
  if(bfDataType!=BNONE) {DBHAAERROR((_devUID),(bfDataType),("(_devUID,bfDataType)LMathDev::LMathDev bf already defined\n")) return;}
  
  // New Settings, set defaults
  if(!bfSetgs.dataDef(DTMATH,_devUID)) {
    DBHAERROR((_devUID),("LMathDev::LMathDev !bfSetgs.dataDef(DTMATH,_devUID) bf un-defined, memory or limit breach\n")) return;}
  bfSetgs.set(_devUID,MATHOPER,0);
}

uint16_t LMathDev::Value() {
  if(!Valid()) return 0;
  if(IN1poolIdx==BNONE||IN2poolIdx==BNONE) return 0;
  if(pDevPool[IN1poolIdx]==nullptr || pDevPool[IN2poolIdx]==nullptr) return 0;
  switch(MathOper) {
    case DCLM_ADD:      return pDevPool[IN1poolIdx]->Value() + pDevPool[IN2poolIdx]->Value();
    case DCLM_SUBTRACT: return pDevPool[IN1poolIdx]->Value() - pDevPool[IN2poolIdx]->Value();
    case DCLM_MULTIPLY: return pDevPool[IN1poolIdx]->Value() * pDevPool[IN2poolIdx]->Value();
    case DCLM_DIVIDE:   
      uint16_t divisor = pDevPool[IN2poolIdx]->Value();
      return divisor ? pDevPool[IN1poolIdx]->Value() / divisor : 0;

    case DCLM_AVERAGE: return 0;
    case DCLM_COPY: return 0;
    case DCLM_ICOPY: return 0;
  }
  return 0;
}
bool LMathDev::Valid() {
  if(!NewSettings) return bIsValid;   // If no new settings were set return IsValid State.
  NewSettings=false;                  // Mark these settings as checked by below.
  bIsValid=false;                     // New settings default invalid till check complete.
  
  // Check devUID, dataDef & Un-Reserve all last used Pin Numbers.
  if(devUID==BNONE) {DBHERROR(("LMathDev::Valid devUID==BNONE\n")) return false;}
  if(!bfSetgs.dataDef(DTMATH,devUID)) {DBHERROR(("LMathDev::Valid !bfSetgs.dataDef(DTMATH,devUID)\n")) return false;}

  IN1devUID =bfSetgs.get(devUID, MATHDEVIN1);
  IN2devUID =bfSetgs.get(devUID, MATHDEVIN2);
  MathOper  =bfSetgs.get(devUID, MATHOPER);
  
  IN1poolIdx=BNONE;IN2poolIdx=BNONE;
  if(IN1devUID==devUID){DBHERROR(("LMathDev::Valid IN1devUID==devUID\n")) return false;}
  if(IN2devUID==devUID){DBHERROR(("LMathDev::Valid IN2devUID==devUID\n")) return false;}
  if(pDevPool==nullptr) {DBHERROR(("LMathDev::Valid pDevPool==nullptr\n")) return false;}
  if(IN1devUID!=BNONE) {
    for(uint8_t devi=0;devi<MAXDEVICES;devi++) { 
      if(pDevPool[devi]==nullptr) continue;
      if(pDevPool[devi]->devUID==IN1devUID) {IN1poolIdx=devi; break;}
    }
    if(IN1poolIdx==BNONE) {DBHERROR(("LMathDev::Valid IN1poolIdx==BNONE\n")) return false;}
  }
  if(IN2devUID!=BNONE) {
    for(uint8_t devi=0;devi<MAXDEVICES;devi++) {
      if(pDevPool[devi]==nullptr) continue;
      if(pDevPool[devi]->devUID==IN2devUID) {IN2poolIdx=devi; break;}
    }
    if(IN2poolIdx==BNONE) {DBHERROR(("LMathDev::Valid IN2poolIdx==BNONE\n")) return false;}
  }

  bIsValid=true;
  return bIsValid;
}
//-----------------------------------------------------------------------------
_UIEnums&  LMathDev::UILoadEnums(uint8_t _EnumList, uint8_t eEntry) {
  _UIEnums& e = (enums={});
  switch(_EnumList) {
    case EL_MATHOPER:
      e.EnumList=EL_MATHOPER;
      switch(eEntry) {
        case 0: e.FLabel=F("+");      e.EVal=DCLM_ADD;      break;
        case 1: e.FLabel=F("-");      e.EVal=DCLM_SUBTRACT; break;
        case 2: e.FLabel=F("x");      e.EVal=DCLM_MULTIPLY; break;
        case 3: e.FLabel=F("/");      e.EVal=DCLM_DIVIDE;   break;
        case 4: e.FLabel=F("AVE");    e.EVal=DCLM_AVERAGE;  break;
        case 5: e.FLabel=F("COPY");   e.EVal=DCLM_COPY;     break;
        case 6: e.FLabel=F("ICOPY");  e.EVal=DCLM_ICOPY;    break;
      }
      return e;
    default:
      return UILoadEnumsDevI(_EnumList, eEntry);  // Check Common Enums in Base Class
  }
}
        
const _UIParams& LMathDev::UIParams(uint8_t pEntry) { 
  _UIParams& p = (param={});
  switch(pEntry) {
    case 0: p.FLabel=F("Math");    p.WHandle=WHTITLE;   break;
    case 1: p.FLabel=F("Name=");   p.WHandle=WHDEVNAME; break;
    case 2: p.FLabel=F("RAccess=");p.WHandle=WHACCESS;        p.EnumList=EL_RACCESS;  break;
    case 3: p.FLabel=F("Scale=");  p.WHandle=WHSCALE;         p.EnumList=EL_DSCALE;   break;
    case 4: p.FLabel=F("IN1:");    p.WHandle=JOIN(MATHDEVIN1);p.EnumList=EL_DEVS;     break;
    case 5: p.FLabel=F("IN2:");    p.WHandle=JOIN(MATHDEVIN2);p.EnumList=EL_DEVS;     break;
    case 6: p.FLabel=F("Oper:");   p.WHandle=JOIN(MATHOPER);  p.EnumList=EL_MATHOPER; break;
  }
  return p;
}
//-------------------------------------------------------------------------------------------------
// LSetPoint
//-------------------------------------------------------------------------------------------------
LSetPoint::LSetPoint(LDeviceI** _pDevPool, BitFields& _bfSetgs, uint8_t _devUID, const uint8_t _devType)
: LDeviceI(_pDevPool,DTSETPT,_bfSetgs,_devUID,_devType) { 
  
  uint8_t bfDataType = bfSetgs.dataDef(_devUID);
  if(bfDataType==DTSETPT) return; // previous settings exist
  if(bfDataType!=BNONE) {DBHAAERROR((_devUID),(bfDataType),("(_devUID,bfDataType)LSetPoint::LSetPoint bf already defined\n")) return;}
  
  // New Settings, set defaults
  if(!bfSetgs.dataDef(DTSETPT,_devUID)) {
    DBHAERROR((_devUID),("LSetPoint::LSetPoint !bfSetgs.dataDef(DTSETPT,_devUID) bf un-defined, memory or limit breach\n")) return;}
  bfSetgs.set(_devUID,SETPTINDEV,BNONE);
  bfSetgs.set(_devUID,SETPTOUTNODE,0);
  bfSetgs.set(_devUID,SETPTOUTDEV,BNONE);
  bfSetgs.set(_devUID,SETPT,0);
  bfSetgs.set(_devUID,SETPTCTRL,0);
  bfSetgs.set(_devUID,SETPTTOL,0);
  bfSetgs.set(_devUID,SETPTTIME,0);
  bfSetgs.set(_devUID,SETPTDOONCE,1);
  bfSetgs.set(_devUID,SETPTBELOWDO,SETPTDO_NONE);
  bfSetgs.set(_devUID,SETPTABOVEDO,SETPTDO_NONE);
  bfSetgs.set(_devUID,SETPTEQUALDO,SETPTDO_NONE);
}
bool LSetPoint::Value(uint16_t _Value) {
  if(_Value == SPCTLON) {CtrlrOn = true; bfSetgs.set(devUID, SETPTCTRL, 1); return true;}
  if(_Value == SPCTLOFF) {CtrlrOn = false; bfSetgs.set(devUID, SETPTCTRL, 0); return true;}
  if(!Valid()) return false;

  LDeviceI* pINdev = pDevPool[INdevPoolIdx];
  if(!pINdev || pINdev->devUID!=INdevUID) {NewSettings=true; return false;}
  uint16_t rawSetPoint = pINdev->unapplyMultiOffset((int16_t)_Value);
  if(rawSetPoint > 1023) return false;
  SetPoint = (int16_t)_Value;
  bfSetgs.set(devUID, SETPT, rawSetPoint);
  return true;
}
uint16_t LSetPoint::Value() {
  if(!Valid()) return 0;

  LDeviceI* pINdev = pDevPool[INdevPoolIdx];
  if(!pINdev || pINdev->devUID!=INdevUID) {NewSettings=true; return 0;}

  int sp = pINdev->applyMultiOffset(SetPoint);
  return ((uint16_t)sp << 1) | CtrlrOn;
}
void LSetPoint::Loop() {
  if(!Valid()) return;
  if(!CtrlrOn) return;
  LDeviceI* pINdev = pDevPool[INdevPoolIdx];
  if(!pINdev || pINdev->devUID!=INdevUID) {NewSettings=true; return;}

  // Check INdev against StPt
  uint32_t ms = millis();
  int val = (int)pINdev->Value();
  int setPT = pINdev->applyMultiOffset(SetPoint);
  uint16_t TimeTolerance = pgm_read_word(&TimeframeTolerance[TimeFrame]);
  uint8_t spState = SETPTSTATENONE;
  if(val>setPT+Tolerance) {
    DBHAAAINFO((val),(SetPoint),(setPT),("(pINdev->Value)(SetPoint)(applyMultiOffset(SetPoint))LSetPoint::Loop val>setPT+Tolerance\n"))
    uiBelowOffBy = 0;
    if(uiAboveOffBy) {uiAboveOffBy=(uiAboveOffBy+(val-setPT))/2;} else {uiAboveOffBy=val-setPT;}
    msOutOfTolAbove += ms-msLastLoop;
    if(msOutOfTolAbove > TimeTolerance * 2000UL) spState=SETPTSTATEABOVE;
  } else if(val<setPT-Tolerance) {
    DBHAAAINFO((val),(SetPoint),(setPT),("(pINdev->Value)(SetPoint)(applyMultiOffset(SetPoint))LSetPoint::Loop val<setPT-Tolerance\n"))
    uiAboveOffBy = 0;
    if(uiBelowOffBy) {uiBelowOffBy=(uiBelowOffBy+(setPT-val))/2;} else {uiBelowOffBy=setPT-val;}
    msOutOfTolBelow += ms-msLastLoop;
    if(msOutOfTolBelow > TimeTolerance * 2000UL) spState=SETPTSTATEBELOW;
  } else {
    spState=SETPTSTATEEQUAL;
    msOutOfTolAbove=0;msOutOfTolBelow=0;
    uiAboveOffBy = 0; uiBelowOffBy = 0;
  }
  msLastLoop=ms;
  if(spState==lastSPState) { if(DoOnce) return; }
  lastSPState=spState;

  if(OUTnode==0) {
    // Local Output
    LDeviceI* pOUTdev = pDevPool[OUTdevPoolIdx];
    if(!pOUTdev || pOUTdev->devUID!=OUTdevUID) {NewSettings=true; return;}
    uint8_t Do = SETPTDO_NONE;
    if(spState==SETPTSTATEABOVE) {Do=AboveDo;}
    else if(spState==SETPTSTATEBELOW) {Do=BelowDo;}
    else if(spState==SETPTSTATEEQUAL) {Do=EqualDo;}
    switch(Do) {
      case SETPTDO_NONE:      break;
      case SETPTDO_ON:        pOUTdev->Value(1); break;
      case SETPTDO_OFF:       pOUTdev->Value(0); break;
      case SETPTDO_INCR:      pOUTdev->Value(pOUTdev->Value()+1); break;
      case SETPTDO_DECR:      pOUTdev->Value(pOUTdev->Value()-1); break;
      case SETPTDO_ALRM:      break; // for remote only
      case SETPTDO_INCRBYOFF: pOUTdev->Value(pOUTdev->Value() + (spState==SETPTSTATEABOVE ? uiAboveOffBy : uiBelowOffBy)); break;
      case SETPTDO_DECRBYOFF: pOUTdev->Value(pOUTdev->Value() - (spState==SETPTSTATEABOVE ? uiAboveOffBy : uiBelowOffBy)); break;
    }
  } else {
    // Remote Output
  }

}
bool LSetPoint::Valid() {
  if(!NewSettings) return bIsValid;   // If no new settings were set return IsValid State.
  NewSettings=false;                  // Mark these settings as checked by below.
  bIsValid=false;                     // New settings default invalid till check complete.
  
  // Check devUID, dataDef
  if(devUID==BNONE) {DBHERROR(("LSetPoint::Valid devUID==BNONE\n")) return false;}
  if(!bfSetgs.dataDef(DTSETPT,devUID)) {DBHERROR(("LSetPoint::Valid !bfSetgs.dataDef(DTSETPT,devUID)\n")) return false;}

  uint16_t rawSetPoint=0;
  INdevUID    = bfSetgs.get(devUID, SETPTINDEV);
  OUTnode     = bfSetgs.get(devUID, SETPTOUTNODE);
  OUTdevUID   = bfSetgs.get(devUID, SETPTOUTDEV);
  rawSetPoint = bfSetgs.get(devUID, SETPT);
  CtrlrOn     = bfSetgs.get(devUID, SETPTCTRL);
  Tolerance   = bfSetgs.get(devUID, SETPTTOL);
  TimeFrame   = bfSetgs.get(devUID, SETPTTIME);
  DoOnce      = bfSetgs.get(devUID, SETPTDOONCE);
  BelowDo     = bfSetgs.get(devUID, SETPTBELOWDO);
  AboveDo     = bfSetgs.get(devUID, SETPTABOVEDO);
  EqualDo     = bfSetgs.get(devUID, SETPTEQUALDO);

  // dev Check
  INdevPoolIdx=BNONE, OUTdevPoolIdx=BNONE;
  if(INdevUID==devUID)  {DBHERROR(("LSetPoint::Valid INdevUID==devUID\n")) return false;}
  if(pDevPool==nullptr) {DBHERROR(("LSetPoint::Valid pDevPool==nullptr\n")) return false;}
  if(INdevUID==BNONE)   {DBHERROR(("LSetPoint::Valid INdevUID==BNONE\n")) return false;}
  if(OUTdevUID==BNONE)  {DBHERROR(("LSetPoint::Valid OUTdevUID==BNONE\n")) return false;}
  for(uint8_t devi=0;devi<MAXDEVICES;devi++) { 
    if(pDevPool[devi]==nullptr) continue;
    uint8_t dUID = pDevPool[devi]->devUID;
    if(OUTnode==0 && dUID==OUTdevUID) OUTdevPoolIdx=devi;
    if(dUID==INdevUID) {SetPoint=pDevPool[devi]->applyMultiOffset(rawSetPoint); INdevPoolIdx=devi;}
    if(OUTnode!=0 && INdevPoolIdx!=BNONE) break;
    if(OUTnode==0 && INdevPoolIdx!=BNONE && OUTdevPoolIdx!=BNONE) break;
  }
  if(INdevPoolIdx==BNONE) {DBHERROR(("LSetPoint::Valid INdevPoolIdx==BNONE\n")) return false;}
  if(OUTnode==0 && OUTdevPoolIdx==BNONE) {DBHERROR(("LSetPoint::Valid OUTdev not found\n")) return false;}
  // NOTE: a remote OUTnode (i.e. !=0) will have to look into Dit records before sending

  bIsValid=true;
  msLastLoop=millis();
  return bIsValid;
}
//-----------------------------------------------------------------------------
const uint16_t LSetPoint::TimeframeTolerance[32] PROGMEM = {
  0, 1, 2, 3, 4, 6, 10, 15, 24, 38, 59, 93, 147, 231, 363,
  572, 900, 1165, 1508, 1952, 2527, 3271, 4234, 5481, 7094,
  9183, 11887, 15387, 19918, 25782, 33373, 43200
};
_UIEnums&  LSetPoint::UILoadEnums(uint8_t _EnumList, uint8_t eEntry) {
  _UIEnums& e = (enums={});
  switch(_EnumList) {
    case EL_SPSETABLE:
      e.EnumList=EL_SPSETABLE;
      switch(eEntry) {
        case 0: e.FLabel=F("No"); e.EVal=0; break;
        case 1: e.FLabel=F("Yes");e.EVal=DVARBIT3; break; // Flag DVARBIT3 for SPTSettable
      }
      return e;
    case EL_SPTIMEFR:
      e.EnumList=EL_SPTIMEFR;
      switch(eEntry) {
        case  0: e.FLabel=F("0s");    e.EVal=0;  break;
        case  1: e.FLabel=F("2s");    e.EVal=1;  break;
        case  2: e.FLabel=F("4s");    e.EVal=2;  break;
        case  3: e.FLabel=F("6s");    e.EVal=3;  break;
        case  4: e.FLabel=F("8s");    e.EVal=4;  break;
        case  5: e.FLabel=F("12s");   e.EVal=5;  break;
        case  6: e.FLabel=F("20s");   e.EVal=6;  break;
        case  7: e.FLabel=F("30s");   e.EVal=7;  break;
        case  8: e.FLabel=F("48s");   e.EVal=8;  break;
        case  9: e.FLabel=F("1m");    e.EVal=9;  break;
        case 10: e.FLabel=F("2m");    e.EVal=10; break;
        case 11: e.FLabel=F("3m");    e.EVal=11; break;
        case 12: e.FLabel=F("5m");    e.EVal=12; break;
        case 13: e.FLabel=F("8m");    e.EVal=13; break;
        case 14: e.FLabel=F("12m");   e.EVal=14; break;
        case 15: e.FLabel=F("19m");   e.EVal=15; break;
        case 16: e.FLabel=F("30m");   e.EVal=16; break;
        case 17: e.FLabel=F("39m");   e.EVal=17; break;
        case 18: e.FLabel=F("50m");   e.EVal=18; break;
        case 19: e.FLabel=F("1h05");  e.EVal=19; break;
        case 20: e.FLabel=F("1h25");  e.EVal=20; break;
        case 21: e.FLabel=F("1h50");  e.EVal=21; break;
        case 22: e.FLabel=F("2h20");  e.EVal=22; break;
        case 23: e.FLabel=F("3h05");  e.EVal=23; break;
        case 24: e.FLabel=F("3h55");  e.EVal=24; break;
        case 25: e.FLabel=F("5h05");  e.EVal=25; break;
        case 26: e.FLabel=F("6h35");  e.EVal=26; break;
        case 27: e.FLabel=F("8h35");  e.EVal=27; break;
        case 28: e.FLabel=F("11h05"); e.EVal=28; break;
        case 29: e.FLabel=F("14h20"); e.EVal=29; break;
        case 30: e.FLabel=F("18h30"); e.EVal=30; break;
        case 31: e.FLabel=F("24h");   e.EVal=31; break;
      }
      return e;
    case EL_SPDOEVENT:
      e.EnumList=EL_SPDOEVENT;
      switch(eEntry) {
        case 0: e.FLabel=F("None");       e.EVal=SETPTDO_NONE;      break;
        case 1: e.FLabel=F("On");         e.EVal=SETPTDO_ON;        break;
        case 2: e.FLabel=F("Off");        e.EVal=SETPTDO_OFF;       break;
        case 3: e.FLabel=F("Incr");       e.EVal=SETPTDO_INCR;      break;
        case 4: e.FLabel=F("Decr");       e.EVal=SETPTDO_DECR;      break;
        case 5: e.FLabel=F("Alarm");      e.EVal=SETPTDO_ALRM;      break;
        case 6: e.FLabel=F("IncrByOff");  e.EVal=SETPTDO_INCRBYOFF; break;
        case 7: e.FLabel=F("DecrByOff");  e.EVal=SETPTDO_DECRBYOFF; break;
      }
      return e;
    default:
      return UILoadEnumsDevI(_EnumList, eEntry);  // Check Common Enums in Base Class
  }
}
const _UIParams& LSetPoint::UIParams(uint8_t pEntry) {
  _UIParams& p = (param={});
  switch(pEntry) {
    case 0: p.FLabel=F("SetPoint"); p.WHandle=WHTITLE;    break;
    case 1: p.FLabel=F("Name=");    p.WHandle=WHDEVNAME;  break;
    case 2: p.FLabel=F("RAccess="); p.WHandle=WHACCESS;           p.EnumList=EL_RACCESS;    break;
    case 3: p.FLabel=F("Scale=");   p.WHandle=WHSCALE;            p.EnumList=EL_DSCALE;     break;
    case 4: p.FLabel=F("StPtStbl=");p.WHandle=WHSPTSETBL;         p.EnumList=EL_SPSETABLE;  break;
    case 5: p.FLabel=F("InDev:");   p.WHandle=JOIN(SETPTINDEV);   p.EnumList=EL_DEVS;       break;
    case 6: p.FLabel=F("OutNode:"); p.WHandle=JOIN(SETPTOUTNODE); p.EnumList=EL_NODES;      break;
    case 7: p.FLabel=F("OutDev:");  p.WHandle=JOIN(SETPTOUTDEV);  p.EnumList=EL_DEVS;       break;
    case 8: p.FLabel=F("SetPoint:");p.WHandle=JOIN(SETPT);        p.FNumRng=F("0:1023");    break;
    case 9: p.FLabel=F("SetPTol:"); p.WHandle=JOIN(SETPTTOL);     p.FNumRng=F("0:1023");    break;
    case 10:p.FLabel=F("TimeTol:"); p.WHandle=JOIN(SETPTTIME);    p.EnumList=EL_SPTIMEFR;   break;
    case 11:p.FLabel=F("DoOnece:"); p.WHandle=JOIN(SETPTDOONCE);  p.EnumList=EL_YESNO;      break;    
    case 12:p.FLabel=F("BelowDo:"); p.WHandle=JOIN(SETPTBELOWDO); p.EnumList=EL_SPDOEVENT;  break;
    case 13:p.FLabel=F("AboveDo:"); p.WHandle=JOIN(SETPTABOVEDO); p.EnumList=EL_SPDOEVENT;  break;
    case 14:p.FLabel=F("EqualDo:"); p.WHandle=JOIN(SETPTEQUALDO); p.EnumList=EL_SPDOEVENT;  break;
  }
  return p;
}