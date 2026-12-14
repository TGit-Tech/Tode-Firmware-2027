// LDevices.cpp
#include "LDevices.h"
constexpr uint16_t JOIN(uint8_t hByte, uint8_t lByte) {return hByte * 256UL + lByte;}
#define BFMAX(...) BFMAX2(__VA_ARGS__)
#define BFMAX2(array, DT, idx) ((1UL << ((array[idx] < 0) ? -array[idx]-1 : array[idx])) - 1)
#define BFMIN(...) BFMIN2(__VA_ARGS__)
#define BFMIN2(array, DT, idx) ((array[idx] < 0) ? -(1L << (-array[idx]-1)) : 0)
_UIParams param;

static const uint16_t TimeframeTolerance[32] PROGMEM = {
  0, 1, 2, 3, 4,
  6, 10, 15, 24, 38,
  59, 93, 147, 231, 363,
  572, 900, 1165, 1508, 1952,
  2527, 3271, 4234, 5481, 7094,
  9183, 11887, 15387, 19918, 25782,
  33373, 43200
};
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
//-------------------------------------------------------------------------------------------------
uint16_t LDevices::Value(uint8_t _devUID) {
  for(uint8_t i=0; i<LDPidx; i++) {
    if(LDevPool[i]==nullptr) continue;
    if(LDevPool[i]->DevUID() == _devUID) { 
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
    if(LDevPool[i]->DevUID() == _devUID) {  
      bool RtnValue = LDevPool[i]->Value(_Value);
      DBHAAAINFO((_devUID,HEX),(_Value),(RtnValue),("LDevices::Value[SET](DevUID,Value)(RtnValue)\n"))
      return RtnValue;
    }
  }
  return false;
}
//-------------------------------------------------------------------------------------------------
uint16_t LDevices::Setgs(uint8_t _devUID, uint8_t _devType, uint8_t _dataType, uint8_t _fieldIdx) {
  if(!LoadDevice(_devUID,_devType)) {DBHERROR(("LDevices::Setgs[GET] !LoadDevice\n")) return 0;};
  return bfSetgs.get(_devUID,_dataType,_fieldIdx);
}
bool LDevices::Setgs(uint8_t _devUID, uint8_t _devType, uint8_t _dataType, uint8_t _fieldIdx, uint16_t _value) {
  if(!LoadDevice(_devUID,_devType,true)) {DBHERROR(("LDevices::Setgs[SET] !LoadDevice\n")) return false;}
  return bfSetgs.set(_devUID,_dataType,_fieldIdx,_value);
}
//-------------------------------------------------------------------------------------------------
LDeviceI* LDevices::LoadDevice(uint8_t _devUID, uint8_t _devType, bool _newSettings) {
  DBHAAENTER((_devUID,HEX),(_devType,HEX),("LDevices::LoadDevice(devUID,devType)\n"))
  if(_devUID==BNONE) return nullptr;    // Make sure devUID is set.

  // Check for existing devUID Device
  uint8_t DeletedIdx = BNONE;
  for(uint8_t i=0; i<LDPidx; i++) {
    if(LDevPool[i]==nullptr) {DeletedIdx=i;continue;}
    if(LDevPool[i]->DevUID() == _devUID) { 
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
      LDevPool[UseIdx] = new LOnePinDev(bfSetgs,_devUID,_devType);
      if(DeletedIdx==BNONE) LDPidx++;
      return LDevPool[UseIdx];
    case DT_ANAINPUT:
      LDevPool[UseIdx] = new LAnalogInDev(bfSetgs,_devUID,_devType);
      if(DeletedIdx==BNONE) LDPidx++;
      return LDevPool[UseIdx];
    case DT_TESONAR:
      LDevPool[UseIdx] = new LSonarDev(bfSetgs,_devUID,_devType);
      if(DeletedIdx==BNONE) LDPidx++;
      return LDevPool[UseIdx];
    case DT_STSTP3W:
      LDevPool[UseIdx] = new LStartStop3W(bfSetgs,_devUID,_devType);
      if(DeletedIdx==BNONE) LDPidx++;
      return LDevPool[UseIdx];
    case DT_DLMATH:
      LDevPool[UseIdx] = new LMathDev(bfSetgs,_devUID,_devType,LDevPool);
      if(DeletedIdx==BNONE) LDPidx++;
      return LDevPool[UseIdx];    
    case DT_DLSETPOINT: 
      LDevPool[UseIdx] = new LSetPoint(bfSetgs,_devUID,_devType,LDevPool);
      if(DeletedIdx==BNONE) LDPidx++;
      return LDevPool[UseIdx]; 
  }
  return nullptr;
}
//-------------------------------------------------------------------------------------------------
bool LDevices::DeleteDevice(uint8_t _devUID) {
  for(uint8_t i=0;i<LDPidx;i++) {
    if(LDevPool[i]==nullptr) continue;
    if(LDevPool[i]->DevUID()==_devUID) {
      delete LDevPool[i]; LDevPool[i] = nullptr;
      bfSetgs.dataDel(_devUID);
      return true;
    }
  } 
  return false;
}
//-------------------------------------------------------------------------------------------------
void LDevices::LDevProcLoop(uint8_t _omitdevUID) {
  for(uint8_t i=0; i<LDPidx; i++) {                       // Run Loop on Devices
    if(LDevPool[i]==nullptr) continue;
    if(LDevPool[i]->DevUID()==_omitdevUID) continue;
    LDevPool[i]->Loop();
  }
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
LOnePinDev::LOnePinDev(BitFields& _bfSetgs, uint8_t _devUID, const uint8_t _devType)
: LDeviceI(DTONEPIN,_bfSetgs,_devUID,_devType) {
  uint8_t bfDataType = bfSetgs.dataDef(_devUID);
  if(bfDataType==DTONEPIN) return; // previous settings exist
  if(bfDataType!=BNONE) {DBHAAERROR((_devUID),(bfDataType),("(_devUID,bfDataType)LOnePinDev::LOnePinDev bf already defined\n")) return;}
  // New Settings, set defaults
  if(!bfSetgs.dataDef(DTONEPIN,_devUID)) {
    DBHAERROR((_devUID),("LOnePinDev::LOnePinDev !bfSetgs.dataDef(DTONEPIN,_devUID) bf un-defined, memory or limit breach\n")) 
    return;
  }
  uint8_t defPin=BNONE;
  if(_devType==DT_ANAOUTPUT) {for(uint8_t p=44;p<=46;p++) {if(!bitRead(bfSetgs.UsedPins,p)) {defPin=p;break;}} }
  else                       {for(uint8_t p=22;p<=47;p++) {if(!bitRead(bfSetgs.UsedPins,p)) {defPin=p;break;}} }
  if(defPin==BNONE) {defPin=(_devType==DT_ANAOUTPUT) ? 44 : 18;}
  bfSetgs.set(_devUID,ONEPIN,defPin);
  bfSetgs.set(_devUID,ONEPINPULLUP,0);
  bfSetgs.set(_devUID,ONEPINACTLOW,0);
}
LOnePinDev::~LOnePinDev() {
  if(Pin!=BNONE) { bitClear(bfSetgs.UsedPins,(Pin>=ANAPINRNGMIN && Pin<=ANAPINRNGMAX) ? Pin-A0 : Pin); }
}
uint16_t LOnePinDev::Value() {
  if(!Valid()) return 0;
  if(devType==DT_ANAOUTPUT) { return LastAnalogWriteValue; }
  //DBHAAINFO((bfSetgs.get(devUID,ONEPIN)),(val),("LOnePinDev::Value[GET] digitalRead(Pin)=(val)\n"))
  bool val = digitalRead(Pin);
  val = ActLow ? !val : val;
  return val;
}
bool LOnePinDev::Value(uint16_t _Value) {   // 0=OFF, 1=ON
  if(!Valid()) {DBHERROR(("LOnePinDev::Value[SET] !Valid()\n")) return false;}
  if(devType==DT_ONOFFIN) return false;
  if(devType==DT_ANAOUTPUT) { 
    LastAnalogWriteValue = (_Value>255) ? 255 : _Value;
    analogWrite(Pin,LastAnalogWriteValue); 
    return true; 
  }
  bool val = (_Value != 0); 
  val = ActLow ? !val : val;
  digitalWrite(Pin,val);
  //DBHAAINFO((Pin),(val),("LOnePinDev::Value[SET] digitalWrite(Pin,val)\n"))
  return true;
}
bool LOnePinDev::Valid() {
  if(!NewSettings) return bIsValid;   // If no new settings were set return IsValid State.
  NewSettings=false;                  // Mark these settings as checked by below.
  bIsValid=false;                     // New settings default invalid till check complete.

  // Check devUID, dataDef & Un-Reserve all last used Pin Numbers.
  if(devUID==BNONE) {DBHERROR(("LOnePinDev::Valid devUID==BNONE\n")) return false;}
  if(!bfSetgs.dataDef(DTONEPIN,devUID)) {DBHERROR(("LOnePinDev::Valid !bfSetgs.dataDef(DTONEPIN,_devUID)\n")) return false;}
  // Copy to destructor to release pins on deviceDel
  if(Pin!=BNONE) { bitClear(bfSetgs.UsedPins,(Pin>=ANAPINRNGMIN && Pin<=ANAPINRNGMAX) ? Pin-A0 : Pin); }

  Pin     =bfSetgs.get(devUID, ONEPIN);
  PullUp  =bfSetgs.get(devUID, ONEPINPULLUP);
  ActLow  =bfSetgs.get(devUID, ONEPINACTLOW);

  // Check Pin assignment; BNONE all fails so destructor won't un-set a pin# that failed
  if(devType==DT_ANAOUTPUT && !(Pin>=44 && Pin<=46)) {Pin=BNONE; return false;}
  if( !((Pin>=DIGPINRNGMIN && Pin<=DIGPINRNGMAX) || (Pin>=ANAPINRNGMIN && Pin<=ANAPINRNGMAX)) ) {Pin=BNONE; return false;}
  if(bitRead(bfSetgs.UsedPins,Pin)) {DBHERROR(("LOnePinDev::Valid bitRead(bfSetgs.UsedPins,Pin)")) Pin=BNONE; return false;}
  
  // Reserve Pin assignment, A0 adj after, set pinModes
  bitSet(bfSetgs.UsedPins,Pin);
  if(Pin>=ANAPINRNGMIN && Pin<=ANAPINRNGMAX) Pin=Pin+A0;

  if(devType==DT_ANAOUTPUT) {
    pinMode(Pin,OUTPUT);
  } else if(devType==DT_ONOFFOUT) {
    digitalWrite(Pin,ActLow ? HIGH : LOW);
    pinMode(Pin,OUTPUT);
  } else if(devType==DT_ONOFFIN) {
    pinMode(Pin,PullUp ? INPUT_PULLUP : INPUT);
  }

  bIsValid=true;
  return bIsValid; 
}
const _UIParams& LOnePinDev::UIParams(uint8_t pEntry) { 
  _UIParams& p = (param={});
  switch(devType) {
    case DT_ONOFFOUT:
      switch(pEntry) {
        case 0: p.FLabel=F("On/Off Out");p.WHandle=WHTITLE; break;
        case 1: p.FLabel=F("Name=");     p.WHandle=WHDEVNAME; break;
        case 2: p.FLabel=F("RAccess=");  p.WHandle=WHACCESS; break;
        case 3: p.FLabel=F("OPin:");     p.WHandle=JOIN(ONEPIN); break;
        case 4: p.FLabel=F("ActLow:");   p.WHandle=JOIN(ONEPINACTLOW); p.DataType=ENUMLBL; break;
        case 5: p.FLabel=F("No");        p.WHandle=JOIN(ONEPINACTLOW); p.MinE=0; p.DataType=ENUMENTRY; break;
        case 6: p.FLabel=F("Yes");       p.WHandle=JOIN(ONEPINACTLOW); p.MinE=1; p.DataType=ENUMENTRY;break;
      }
      break;
    case DT_ONOFFIN:
      switch(pEntry) {
        case 0: p.FLabel=F("On/Off In");p.WHandle=WHTITLE; break;
        case 1: p.FLabel=F("Name=");    p.WHandle=WHDEVNAME; break;
        case 2: p.FLabel=F("RAccess="); p.WHandle=WHACCESS; break;
        case 3: p.FLabel=F("IPin:");    p.WHandle=JOIN(ONEPIN);       p.Max=15; break;
        case 4: p.FLabel=F("PullUp:");  p.WHandle=JOIN(ONEPINPULLUP); p.DataType=ENUMLBL; break; 
        case 5: p.FLabel=F("No");       p.WHandle=JOIN(ONEPINPULLUP); p.MinE=0; p.DataType=ENUMENTRY; break;
        case 6: p.FLabel=F("Yes");      p.WHandle=JOIN(ONEPINPULLUP); p.MinE=1; p.DataType=ENUMENTRY; break;
      }
      break;
    case DT_ANAOUTPUT:
      switch(pEntry) {
        case 0: p.FLabel=F("Analog Out");p.WHandle=WHTITLE; break;
        case 1: p.FLabel=F("Name=");     p.WHandle=WHDEVNAME; break;
        case 2: p.FLabel=F("RAccess=");  p.WHandle=WHACCESS; break;
        case 3: p.FLabel=F("Scale=");    p.WHandle=WHSCALE; break;
        case 4: p.FLabel=F("OPin:");     p.WHandle=JOIN(ONEPIN); p.MinE=44; p.Max=46; break; 
      }
      break;
  }
  return p; 
}
//-------------------------------------------------------------------------------------------------
// LAnalogInDevice
//-------------------------------------------------------------------------------------------------
LAnalogInDev::LAnalogInDev(BitFields& _bfSetgs, uint8_t _devUID, const uint8_t _devType)
: LDeviceI(DTANAIN,_bfSetgs,_devUID,_devType) {
  uint8_t bfDataType = bfSetgs.dataDef(_devUID);
  if(bfDataType==DTANAIN) return; // previous settings exist
  if(bfDataType!=BNONE) {DBHAAERROR((_devUID),(bfDataType),("(_devUID,bfDataType)LAnalogInDev::LAnalogInDev bf already defined\n")) return;}
  // New Settings, set defaults
  if(!bfSetgs.dataDef(DTANAIN,_devUID)) {
    DBHAERROR((_devUID),("LOnePinDev::LOnePinDev !bfSetgs.dataDef(DTANAIN,_devUID) bf un-defined, memory or limit breach\n")) return;}
  uint8_t defPin=BNONE;
  for(uint8_t p=0;p<=15;p++) { if(!bitRead(bfSetgs.UsedPins,p)) {defPin=p;break;}}
  bfSetgs.set(_devUID,AINPIN,(defPin==BNONE) ? 0 : defPin);
  bfSetgs.set(_devUID,AINPINPULLUP,0); // set default values
  bfSetgs.set(_devUID,AINMULT,1);
  bfSetgs.set(_devUID,AINROFFSET,0);
  bfSetgs.set(_devUID,AINSAMPLES,0);
}
LAnalogInDev::~LAnalogInDev() { 
  delete[] samples;
  if(Pin!=BNONE) { bitClear(bfSetgs.UsedPins,(Pin>=ANAPINRNGMIN && Pin<=ANAPINRNGMAX) ? Pin-A0 : Pin); }
}
uint16_t LAnalogInDev::Value() {
  if(!Valid()) return 0;
  if(samples==nullptr||!sampleDiv) return analogRead(Pin);
  uint32_t sum = 0;
  for(uint8_t i=0; i<sampleDiv; i++) sum += samples[i];
  DBHAAINFO((sum),(sampleDiv),("(sum,sampleDiv)"))
  return applyMultiOffset(sum / sampleDiv);
}
void LAnalogInDev::Loop() {
  if(!Valid()) return;
  if(samples==nullptr) return;
  if(sampleDiv<sampleSize) sampleDiv++;
  samples[sampleIdx] = analogRead(Pin);
  //DBHAAINFO((sampleIdx),(samples[sampleIdx]),("sampleIdx,samples[sampleIdx] LAnalogInDev::Loop\n"))
  if(++sampleIdx>=sampleSize) sampleIdx = 0;
}
bool LAnalogInDev::Valid() {
  if(!NewSettings) return bIsValid;   // If no new settings were set return IsValid State.
  NewSettings=false;                  // Mark these settings as checked by below.
  bIsValid=false;                     // New settings default invalid till check complete.
  
  // Check devUID, dataDef & Un-Reserve all last used Pin Numbers.
  if(devUID==BNONE) {DBHERROR(("LAnalogInDev::Valid devUID==BNONE\n")) return false;}
  if(!bfSetgs.dataDef(DTANAIN,devUID)) {DBHERROR(("LAnalogInDev::Valid !bfSetgs.dataDef(DTANAIN,_devUID)\n")) return false;}
  // Copy to destructor to release pins on deviceDel
  if(Pin!=BNONE) { bitClear(bfSetgs.UsedPins,(Pin>=ANAPINRNGMIN && Pin<=ANAPINRNGMAX) ? Pin-A0 : Pin); }

  Pin = bfSetgs.get(devUID,AINPIN);
  Multi = bfSetgs.get(devUID,AINMULT);
  ROffset = bfSetgs.get(devUID,AINROFFSET);

  // Check Pin assignment
  if(!(Pin>=ANAPINRNGMIN && Pin<=ANAPINRNGMAX)) {Pin=BNONE; return false;}
  if(bitRead(bfSetgs.UsedPins,Pin)) {DBHERROR(("LAnalogInDev::Valid bitRead(bfSetgs.UsedPins,Pin)")) Pin=BNONE; return false;}
  
  if(Multi==0) {DBHERROR(("LAnalogInDev::Valid Multi==0")) Pin=BNONE; return false;}
  // Reserve Pin assignment, A0 adj after
  bitSet(bfSetgs.UsedPins,Pin); Pin=Pin+A0;
  pinMode(Pin, bfSetgs.get(devUID,AINPINPULLUP) ? INPUT_PULLUP : INPUT );
  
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
    case 0: p.FLabel=F("Analog In");  p.WHandle=WHTITLE; break;
    case 1: p.FLabel=F("Name=");      p.WHandle=WHDEVNAME; break;
    case 2: p.FLabel=F("RAccess=");   p.WHandle=WHACCESS; break;
    case 3: p.FLabel=F("Scale=");     p.WHandle=WHSCALE; break;
    case 4: p.FLabel=F("IPin A");     p.WHandle=JOIN(ONEPIN); break;
    case 5: p.FLabel=F("PullUp:");    p.WHandle=JOIN(AINPINPULLUP);            p.DataType=ENUMLBL; break;
    case 6: p.FLabel=F("No");         p.WHandle=JOIN(AINPINPULLUP);p.MinE=0;  p.DataType=ENUMENTRY; break;
    case 7: p.FLabel=F("Yes");        p.WHandle=JOIN(AINPINPULLUP);p.MinE=1;  p.DataType=ENUMENTRY;break;
    case 8: p.FLabel=F("ROffset:");   p.WHandle=JOIN(AINROFFSET);  p.MinE=BFMIN(ANAINBF,AINROFFSET);p.Max=BFMAX(ANAINBF,AINROFFSET); p.DataType=TSINT+TDEC+TSETPD; break;
    case 9: p.FLabel=F("Mult/1K:");   p.WHandle=JOIN(AINMULT);     p.MinE=BFMIN(ANAINBF,AINMULT);   p.Max=BFMAX(ANAINBF,AINMULT);    p.DataType=TSINT+TDEC+TSETPD; break;
    case 10:p.FLabel=F("Samples(x4:");p.WHandle=JOIN(AINSAMPLES);  p.MinE=BFMIN(ANAINBF,AINSAMPLES);p.Max=BFMAX(ANAINBF,AINSAMPLES); break;
  }
  return p; 
}
//-------------------------------------------------------------------------------------------------
// LSonarDev
//-------------------------------------------------------------------------------------------------
LSonarDev::LSonarDev(BitFields& _bfSetgs, uint8_t _devUID, const uint8_t _devType)
: LDeviceI(DTSONAR,_bfSetgs,_devUID,_devType) { 
  uint8_t bfDataType = bfSetgs.dataDef(_devUID);
  if(bfDataType==DTSONAR) return; // previous settings exist
  if(bfDataType!=BNONE) {DBHAAERROR((_devUID),(bfDataType),("(_devUID,bfDataType)LSonarDev::LSonarDev bf already defined\n")) return;}
  // New Settings, set defaults
  if(!bfSetgs.dataDef(DTSONAR,_devUID)) {
    DBHAERROR((_devUID),("LOnePinDev::LOnePinDev !bfSetgs.dataDef(DTSONAR,_devUID) bf un-defined, memory or limit breach\n")) return;}
  uint8_t defPinT=BNONE, defPinR=BNONE;
  for(uint8_t p=22;p<=47;p++) {
    if(!bitRead(bfSetgs.UsedPins,p)) {
      if(defPinT==BNONE) defPinT=p;
      else if(defPinR==BNONE) defPinR=p;
      if(defPinT!=BNONE && defPinR!=BNONE) break;
    }
  }
  bfSetgs.set(_devUID,SNRTPIN,(defPinT==BNONE) ? 18 : defPinT);
  bfSetgs.set(_devUID,SNREPIN,(defPinR==BNONE) ? 19 : defPinR);
  bfSetgs.set(_devUID,SNRTPINACTLOW,0); // set default values
  bfSetgs.set(_devUID,SNREPINPULLUP,0);
  bfSetgs.set(_devUID,SNREPINACTLOW,0);
  bfSetgs.set(_devUID,SNRSAMPLES,0);
}
LSonarDev::~LSonarDev() {
  delete[] samples;
  if(PinT!=BNONE) { bitClear(bfSetgs.UsedPins,(PinT>=ANAPINRNGMIN && PinT<=ANAPINRNGMAX) ? PinT-A0 : PinT); }
  if(PinR!=BNONE) { bitClear(bfSetgs.UsedPins,(PinR>=ANAPINRNGMIN && PinR<=ANAPINRNGMAX) ? PinR-A0 : PinR); }
}
uint16_t LSonarDev::Value() {
  if(!Valid()) return 0;
  if(samples==nullptr) {
    digitalWrite(PinT, TActLow ? HIGH : LOW);delayMicroseconds(2); // generate 10-microsecond pulse to TRIG pin
    digitalWrite(PinT, TActLow ? LOW : HIGH);delayMicroseconds(10); 
    digitalWrite(PinT, TActLow ? HIGH : LOW);
    unsigned long duration = pulseIn(PinR, RActLow ? LOW : HIGH, 30000UL); // measure duration of pulse from ECHO pin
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
  digitalWrite(PinT, TActLow ? HIGH : LOW);delayMicroseconds(2); // generate 10-microsecond pulse to TRIG pin
  digitalWrite(PinT, TActLow ? LOW : HIGH);delayMicroseconds(10); 
  digitalWrite(PinT, TActLow ? HIGH : LOW);
  unsigned long duration = pulseIn(PinR, RActLow ? LOW : HIGH, 30000UL); // measure duration of pulse from ECHO pin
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
  // Copy to destructor to release pins on deviceDel
  if(PinT!=BNONE) { bitClear(bfSetgs.UsedPins,(PinT>=ANAPINRNGMIN && PinT<=ANAPINRNGMAX) ? PinT-A0 : PinT); }
  if(PinR!=BNONE) { bitClear(bfSetgs.UsedPins,(PinR>=ANAPINRNGMIN && PinR<=ANAPINRNGMAX) ? PinR-A0 : PinR); }

  PinT      =bfSetgs.get(devUID, SNRTPIN);
  TActLow   =bfSetgs.get(devUID, SNRTPINACTLOW);
  PinR      =bfSetgs.get(devUID, SNREPIN);
  RPullUp   =bfSetgs.get(devUID, SNREPINPULLUP);
  RActLow   =bfSetgs.get(devUID, SNREPINACTLOW);
  
  // Check Pin assignment
  if( !((PinT>=DIGPINRNGMIN && PinT<=DIGPINRNGMAX) || (PinT>=ANAPINRNGMIN && PinT<=ANAPINRNGMAX)) ) {PinT=BNONE;PinR=BNONE;return false;}
  if( !((PinR>=DIGPINRNGMIN && PinR<=DIGPINRNGMAX) || (PinR>=ANAPINRNGMIN && PinR<=ANAPINRNGMAX)) ) {PinT=BNONE;PinR=BNONE;return false;}
  if(bitRead(bfSetgs.UsedPins,PinT)) {DBHERROR(("LSonarDev::Valid bitRead(bfSetgs.UsedPins,PinT)\n")) PinT=BNONE;PinR=BNONE;return false;}
  if(bitRead(bfSetgs.UsedPins,PinR)) {DBHERROR(("LSonarDev::Valid bitRead(bfSetgs.UsedPins,PinR)\n")) PinT=BNONE;PinR=BNONE;return false;}
  if(PinT==PinR) {DBHERROR(("LSonarDev::Valid PinT==PinR\n")) PinT=BNONE;PinR=BNONE;return false;}

  // Reserve Pin assignment, A0 adj after
  bitSet(bfSetgs.UsedPins,PinT);
  bitSet(bfSetgs.UsedPins,PinR);
  if(PinT>=ANAPINRNGMIN && PinT<=ANAPINRNGMAX) PinT=PinT+A0;
  if(PinR>=ANAPINRNGMIN && PinR<=ANAPINRNGMAX) PinR=PinR+A0;

  digitalWrite(PinT,TActLow ? HIGH : LOW);
  pinMode(PinT,OUTPUT);
  pinMode(PinR,RPullUp ? INPUT_PULLUP : INPUT);

  delete[] samples; samples = nullptr;
  sampleDiv = 0, sampleIdx = 0;
  sampleSize=bfSetgs.get(devUID, SNRSAMPLES)*4;
  if(sampleSize!=0) samples = new uint16_t[sampleSize]();

  bIsValid=true;
  return bIsValid; 
}
const _UIParams& LSonarDev::UIParams(uint8_t pEntry) { 
  _UIParams& p = (param={});
  switch(devType) {
    case DT_TESONAR:
      switch(pEntry) {
        case 0: p.FLabel=F("TESonar"); p.WHandle=WHTITLE; break;
        case 1: p.FLabel=F("Name=");   p.WHandle=WHDEVNAME; break;
        case 2: p.FLabel=F("RAccess=");p.WHandle=WHACCESS; break;
        case 3: p.FLabel=F("Scale=");  p.WHandle=WHSCALE; break;
        case 4: p.FLabel=F("TriPin:"); p.WHandle=JOIN(SNRTPIN); break;
        case 5: p.FLabel=F("ActLow:"); p.WHandle=JOIN(SNRTPINACTLOW); p.DataType=ENUMLBL; break;
        case 6: p.FLabel=F("No");      p.WHandle=JOIN(SNRTPINACTLOW); p.MinE=0;  p.DataType=ENUMENTRY; break;
        case 7: p.FLabel=F("Yes");     p.WHandle=JOIN(SNRTPINACTLOW); p.MinE=1;  p.DataType=ENUMENTRY;break;
        case 8: p.FLabel=F("EchoPin:");p.WHandle=JOIN(SNREPIN); break;
        case 9: p.FLabel=F("PullUp:"); p.WHandle=JOIN(SNREPINPULLUP); p.DataType=ENUMLBL; break;
        case 10:p.FLabel=F("No");      p.WHandle=JOIN(SNREPINPULLUP); p.MinE=0;  p.DataType=ENUMENTRY; break;
        case 11:p.FLabel=F("Yes");     p.WHandle=JOIN(SNREPINPULLUP); p.MinE=1;  p.DataType=ENUMENTRY;break; 
        case 12:p.FLabel=F("ActLow:"); p.WHandle=JOIN(SNREPINACTLOW); p.DataType=ENUMLBL; break;
        case 13:p.FLabel=F("No");      p.WHandle=JOIN(SNREPINACTLOW); p.MinE=0;  p.DataType=ENUMENTRY; break;
        case 14:p.FLabel=F("Yes");     p.WHandle=JOIN(SNREPINACTLOW); p.MinE=1;  p.DataType=ENUMENTRY;break;
      }
      break;
    case DT_SERSONAR:
      switch(pEntry) {
        case 0: p.FLabel=F("SerSonar");p.WHandle=WHTITLE; break;
        case 1: p.FLabel=F("Name=");   p.WHandle=WHDEVNAME; break;
        case 2: p.FLabel=F("RAccess=");p.WHandle=WHACCESS; break;
        case 3: p.FLabel=F("Scale=");  p.WHandle=WHSCALE; break;
        case 4: p.FLabel=F("Serial:"); p.WHandle=JOIN(ONEPIN); p.Max=3; break;
      }
      break;
    case DT_I2CSONAR:
      switch(pEntry) {
        case 0: p.FLabel=F("I2CSonar");p.WHandle=WHTITLE; break;
        case 1: p.FLabel=F("Name=");   p.WHandle=WHDEVNAME; break;
        case 2: p.FLabel=F("RAccess=");p.WHandle=WHACCESS; break;
        case 3: p.FLabel=F("Scale=");  p.WHandle=WHSCALE; break;
        case 4: p.FLabel=F("I2C:");    p.WHandle=JOIN(ONEPIN); p.Max=1; break; 
      }
      break;
  }
  return p; 
}
//-------------------------------------------------------------------------------------------------
// LStartStop3W
//-------------------------------------------------------------------------------------------------
LStartStop3W::LStartStop3W(BitFields& _bfSetgs, uint8_t _devUID, const uint8_t _devType)
: LDeviceI(DTS3WIRE,_bfSetgs,_devUID,_devType) { 
  uint8_t bfDataType = bfSetgs.dataDef(_devUID);
  if(bfDataType==DTS3WIRE) return; // previous settings exist
  if(bfDataType!=BNONE) {DBHAAERROR((_devUID),(bfDataType),("(_devUID,bfDataType)LStartStop3W::LStartStop3W bf already defined\n")) return;}
  // New Settings, set defaults
  if(!bfSetgs.dataDef(DTS3WIRE,_devUID)) {
    DBHAERROR((_devUID),("LOnePinDev::LOnePinDev !bfSetgs.dataDef(DTS3WIRE,_devUID) bf un-defined, memory or limit breach\n")) return;}
  uint8_t defStrPin=BNONE, defStpPin=BNONE, defStsPin=BNONE;
  for(uint8_t p=22;p<=47;p++) {
    if(!bitRead(bfSetgs.UsedPins,p)) {
      if(defStrPin==BNONE) defStrPin=p;
      else if(defStpPin==BNONE) defStpPin=p;
      else if(defStsPin==BNONE) defStsPin=p;
      if(defStrPin!=BNONE && defStpPin!=BNONE && defStsPin!=BNONE) break;
    }
  }
  bfSetgs.set(_devUID,S3WSTRPIN,(defStrPin==BNONE) ? 18 : defStrPin);
  bfSetgs.set(_devUID,S3WSTPPIN,(defStpPin==BNONE) ? 19 : defStpPin);
  bfSetgs.set(_devUID,S3WSTSPIN,(defStsPin==BNONE) ? 20 : defStsPin);
  bfSetgs.set(_devUID,S3WSTRACTLOW,0); // set default values
  bfSetgs.set(_devUID,S3WSTPACTLOW,0);
  bfSetgs.set(_devUID,S3WSTSPULLUP,0);
  bfSetgs.set(_devUID,S3WSTSACTLOW,0);
}
LStartStop3W::~LStartStop3W() {
  if(pinStart!=BNONE) { bitClear(bfSetgs.UsedPins,(pinStart>=ANAPINRNGMIN && pinStart<=ANAPINRNGMAX) ? pinStart-A0 : pinStart); }
  if(pinStop!=BNONE) { bitClear(bfSetgs.UsedPins,(pinStop>=ANAPINRNGMIN && pinStop<=ANAPINRNGMAX) ? pinStop-A0 : pinStop); }
  if(pinStatus!=BNONE) { bitClear(bfSetgs.UsedPins,(pinStatus>=ANAPINRNGMIN && pinStatus<=ANAPINRNGMAX) ? pinStatus-A0 : pinStatus); }  
}
uint16_t LStartStop3W::Value() {
  if(!Valid()) return 0;
  bool val = digitalRead(pinStatus);
  val = StatusActLow ? !val : val;
  return val;
}
bool LStartStop3W::Value(uint16_t _Value) {
  if(!Valid()) {DBHERROR(("LStartStop3W::Value[SET] !Valid()\n")) return false;}
  if(bRelease!=false) return false;
  bool val = (_Value != 0);
  if(val) {digitalWrite(pinStart,StartActLow ? LOW : HIGH);}
  else    {digitalWrite(pinStop,StopActLow ? LOW : HIGH);}
  bRelease=true; msRelease=millis();
  //DBHAAINFO((Pin),(val),("LOnePinDev::Value[SET] digitalWrite(Pin,val)\n"))
  return true;
}
void LStartStop3W::Loop() {
  if(!Valid()) return;
  if(!bRelease) return;
  if(millis()-msRelease>=1000) {
    digitalWrite(pinStart,StartActLow ? HIGH : LOW);
    digitalWrite(pinStop,StopActLow ? HIGH : LOW);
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
  // Copy to destructor to release pins on deviceDel
  if(pinStart!=BNONE) { bitClear(bfSetgs.UsedPins,(pinStart>=ANAPINRNGMIN && pinStart<=ANAPINRNGMAX) ? pinStart-A0 : pinStart); }
  if(pinStop!=BNONE) { bitClear(bfSetgs.UsedPins,(pinStop>=ANAPINRNGMIN && pinStop<=ANAPINRNGMAX) ? pinStop-A0 : pinStop); }
  if(pinStatus!=BNONE) { bitClear(bfSetgs.UsedPins,(pinStatus>=ANAPINRNGMIN && pinStatus<=ANAPINRNGMAX) ? pinStatus-A0 : pinStatus); }

  pinStart      =bfSetgs.get(devUID, S3WSTRPIN);
  StartActLow   =bfSetgs.get(devUID, S3WSTRACTLOW);
  pinStop       =bfSetgs.get(devUID, S3WSTPPIN);
  StopActLow    =bfSetgs.get(devUID, S3WSTPACTLOW);
  pinStatus     =bfSetgs.get(devUID, S3WSTSPIN);  
  StatusPullUp  =bfSetgs.get(devUID, S3WSTSPULLUP);  
  StatusActLow  =bfSetgs.get(devUID, S3WSTSACTLOW);  
  
  // Check Pin assignments
  bool pinFail=false;
  if( !((pinStart>=DIGPINRNGMIN && pinStart<=DIGPINRNGMAX) || (pinStart>=ANAPINRNGMIN && pinStart<=ANAPINRNGMAX)) ) {pinFail=true;}
  if( !((pinStop>=DIGPINRNGMIN && pinStop<=DIGPINRNGMAX) || (pinStop>=ANAPINRNGMIN && pinStop<=ANAPINRNGMAX)) ) {pinFail=true;}
  if( !((pinStatus>=DIGPINRNGMIN && pinStatus<=DIGPINRNGMAX) || (pinStatus>=ANAPINRNGMIN && pinStatus<=ANAPINRNGMAX)) ) {pinFail=true;}
  if(!pinFail) {
    if(bitRead(bfSetgs.UsedPins,pinStart)) {DBHERROR(("LStartStop3W::Valid bitRead(bfSetgs.UsedPins,pinStart)\n")) pinFail=true;}
    if(bitRead(bfSetgs.UsedPins,pinStop)) {DBHERROR(("LStartStop3W::Valid bitRead(bfSetgs.UsedPins,pinStop)\n")) pinFail=true;}
    if(bitRead(bfSetgs.UsedPins,pinStatus)) {DBHERROR(("LStartStop3W::Valid bitRead(bfSetgs.UsedPins,pinStatus)\n")) pinFail=true;}
  }
  if(pinStart==pinStop || pinStart==pinStatus || pinStop==pinStatus) {pinFail=true;}
  if(pinFail) {pinStart=BNONE;pinStop=BNONE;pinStatus=BNONE;return false;}

  // Reserve Pin assignment, A0 adj after
  bitSet(bfSetgs.UsedPins,pinStart);
  bitSet(bfSetgs.UsedPins,pinStop);
  bitSet(bfSetgs.UsedPins,pinStatus);

  if(pinStart>=ANAPINRNGMIN && pinStart<=ANAPINRNGMAX) pinStart=pinStart+A0;
  if(pinStop>=ANAPINRNGMIN && pinStop<=ANAPINRNGMAX) pinStop=pinStop+A0;
  if(pinStatus>=ANAPINRNGMIN && pinStatus<=ANAPINRNGMAX) pinStatus=pinStatus+A0;

  if(StartActLow) digitalWrite(pinStart,HIGH);
  pinMode(pinStart,OUTPUT);
  if(StopActLow) digitalWrite(pinStop,HIGH);
  pinMode(pinStop,OUTPUT);
  pinMode(pinStatus,StatusPullUp ? INPUT_PULLUP : INPUT);
  
  bIsValid=true;
  return bIsValid;
}
const _UIParams& LStartStop3W::UIParams(uint8_t pEntry) { 
  _UIParams& p = (param={});
  switch(pEntry) {
    case 0: p.FLabel=F("StartStop3W");p.WHandle=WHTITLE; break;
    case 1: p.FLabel=F("Name=");      p.WHandle=WHDEVNAME; break;
    case 2: p.FLabel=F("RAccess=");   p.WHandle=WHACCESS; break;
    case 3: p.FLabel=F("StrPin:");    p.WHandle=JOIN(S3WSTRPIN); break;
    case 4: p.FLabel=F("ActLow:");    p.WHandle=JOIN(S3WSTRACTLOW); p.DataType=ENUMLBL; break;
    case 5: p.FLabel=F("No");         p.WHandle=JOIN(S3WSTRACTLOW); p.MinE=0;  p.DataType=ENUMENTRY; break;
    case 6: p.FLabel=F("Yes");        p.WHandle=JOIN(S3WSTRACTLOW); p.MinE=1;  p.DataType=ENUMENTRY;break;
    case 7: p.FLabel=F("StpPin:");    p.WHandle=JOIN(S3WSTPPIN); break;
    case 8: p.FLabel=F("ActLow:");    p.WHandle=JOIN(S3WSTPACTLOW); p.DataType=ENUMLBL; break;
    case 9: p.FLabel=F("No");         p.WHandle=JOIN(S3WSTPACTLOW); p.MinE=0;  p.DataType=ENUMENTRY; break;
    case 10:p.FLabel=F("Yes");        p.WHandle=JOIN(S3WSTPACTLOW); p.MinE=1;  p.DataType=ENUMENTRY;break;    
    case 11:p.FLabel=F("StsPin:");    p.WHandle=JOIN(S3WSTSPIN); break;
    case 12:p.FLabel=F("PullUp:");    p.WHandle=JOIN(S3WSTSPULLUP); p.DataType=ENUMLBL; break;
    case 13:p.FLabel=F("No");         p.WHandle=JOIN(S3WSTSPULLUP); p.MinE=0;  p.DataType=ENUMENTRY; break;
    case 14:p.FLabel=F("Yes");        p.WHandle=JOIN(S3WSTSPULLUP); p.MinE=1;  p.DataType=ENUMENTRY;break; 
    case 15:p.FLabel=F("ActLow:");    p.WHandle=JOIN(S3WSTSACTLOW); p.DataType=ENUMLBL; break;
    case 16:p.FLabel=F("No");         p.WHandle=JOIN(S3WSTSACTLOW); p.MinE=0;  p.DataType=ENUMENTRY; break;
    case 17:p.FLabel=F("Yes");        p.WHandle=JOIN(S3WSTSACTLOW); p.MinE=1;  p.DataType=ENUMENTRY;break;
  }
  return p; 
}
//-------------------------------------------------------------------------------------------------
// LMathDev
//-------------------------------------------------------------------------------------------------
LMathDev::LMathDev(BitFields& _bfSetgs, uint8_t _devUID, const uint8_t _devType, LDeviceI** _pDevPool)
: LDeviceI(DTMATH,_bfSetgs,_devUID,_devType), pDevPool(_pDevPool) { 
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
      if(pDevPool[devi]->DevUID()==IN1devUID) {IN1poolIdx=devi; break;}
    }
    if(IN1poolIdx==BNONE) {DBHERROR(("LMathDev::Valid IN1poolIdx==BNONE\n")) return false;}
  }
  if(IN2devUID!=BNONE) {
    for(uint8_t devi=0;devi<MAXDEVICES;devi++) {
      if(pDevPool[devi]==nullptr) continue;
      if(pDevPool[devi]->DevUID()==IN2devUID) {IN2poolIdx=devi; break;}
    }
    if(IN2poolIdx==BNONE) {DBHERROR(("LMathDev::Valid IN2poolIdx==BNONE\n")) return false;}
  }

  bIsValid=true;
  return bIsValid;
}
const _UIParams& LMathDev::UIParams(uint8_t pEntry) { 
  _UIParams& p = (param={});
  switch(pEntry) {
    case 0: p.FLabel=F("Math");    p.WHandle=WHTITLE; break;
    case 1: p.FLabel=F("Name=");   p.WHandle=WHDEVNAME; break;
    case 2: p.FLabel=F("RAccess=");p.WHandle=WHACCESS; break;
    case 3: p.FLabel=F("Scale=");  p.WHandle=WHSCALE; break;
    case 4: p.FLabel=F("IN1:");    p.WHandle=JOIN(MATHDEVIN1);p.DataType=ENUMDEVS; break;
    case 5: p.FLabel=F("IN2:");    p.WHandle=JOIN(MATHDEVIN2);p.DataType=ENUMDEVS; break;
    case 6: p.FLabel=F("Oper:");   p.WHandle=JOIN(MATHOPER);  p.DataType=ENUMLBL; break;
    case 7: p.FLabel=F("+");       p.WHandle=JOIN(MATHOPER);  p.MinE=DCLM_ADD;      p.DataType=ENUMENTRY; break;
    case 8: p.FLabel=F("-");       p.WHandle=JOIN(MATHOPER);  p.MinE=DCLM_SUBTRACT; p.DataType=ENUMENTRY;break;    
    case 9: p.FLabel=F("x");       p.WHandle=JOIN(MATHOPER);  p.MinE=DCLM_MULTIPLY; p.DataType=ENUMENTRY; break;
    case 10:p.FLabel=F("/");       p.WHandle=JOIN(MATHOPER);  p.MinE=DCLM_DIVIDE;   p.DataType=ENUMENTRY;break; 
    case 11:p.FLabel=F("AVE");     p.WHandle=JOIN(MATHOPER);  p.MinE=DCLM_AVERAGE;  p.DataType=ENUMENTRY; break;
    case 12:p.FLabel=F("COPY");    p.WHandle=JOIN(MATHOPER);  p.MinE=DCLM_COPY;     p.DataType=ENUMENTRY;break; 
    case 13:p.FLabel=F("ICOPY");   p.WHandle=JOIN(MATHOPER);  p.MinE=DCLM_ICOPY;    p.DataType=ENUMENTRY; break;
  }
  return p;
}
//-------------------------------------------------------------------------------------------------
// LSetPoint
//-------------------------------------------------------------------------------------------------
LSetPoint::LSetPoint(BitFields& _bfSetgs, uint8_t _devUID, const uint8_t _devType, LDeviceI** _pDevPool)
: LDeviceI(DTSETPT,_bfSetgs,_devUID,_devType), pDevPool(_pDevPool) { 
  
  uint8_t bfDataType = bfSetgs.dataDef(_devUID);
  if(bfDataType==DTSETPT) return; // previous settings exist
  if(bfDataType!=BNONE) {DBHAAERROR((_devUID),(bfDataType),("(_devUID,bfDataType)LSetPoint::LSetPoint bf already defined\n")) return;}
  
  // New Settings, set defaults
  if(!bfSetgs.dataDef(DTSETPT,_devUID)) {
    DBHAERROR((_devUID),("LSetPoint::LSetPoint !bfSetgs.dataDef(DTSETPT,_devUID) bf un-defined, memory or limit breach\n")) return;}
  bfSetgs.set(_devUID,SETPTINDEV,BNONE);
  bfSetgs.set(_devUID,SETPTOUTNODE,BNONE);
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
  if(!pINdev || pINdev->DevUID()!=INdevUID) {NewSettings=true; return false;}
  uint16_t rawSetPoint = pINdev->unapplyMultiOffset((int16_t)_Value);
  if(rawSetPoint > 1023) return false;
  SetPoint = (int16_t)_Value;
  bfSetgs.set(devUID, SETPT, rawSetPoint);
  return true;
}
uint16_t LSetPoint::Value() {
  if(!Valid()) return 0;

  LDeviceI* pINdev = pDevPool[INdevPoolIdx];
  if(!pINdev || pINdev->DevUID()!=INdevUID) {NewSettings=true; return 0;}

  int sp = pINdev->applyMultiOffset(SetPoint);
  return ((uint16_t)sp << 1) | CtrlrOn;
}
void LSetPoint::Loop() {
  if(!Valid()) return;
  if(!CtrlrOn) return;
  LDeviceI* pINdev = pDevPool[INdevPoolIdx];
  if(!pINdev || pINdev->DevUID()!=INdevUID) {NewSettings=true; return;}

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
    if(!pOUTdev || pOUTdev->DevUID()!=OUTdevUID) {NewSettings=true; return;}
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
    uint8_t dUID = pDevPool[devi]->DevUID();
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
const _UIParams& LSetPoint::UIParams(uint8_t pEntry) {
  _UIParams& p = (param={});
  
  switch(pEntry) {
    case 0: p.FLabel=F("SetPoint"); p.WHandle=WHTITLE; break;
    case 1: p.FLabel=F("Name=");    p.WHandle=WHDEVNAME; break;
    case 2: p.FLabel=F("RAccess="); p.WHandle=WHACCESS; break;
    case 3: p.FLabel=F("Scale=");   p.WHandle=WHSCALE; break;
    case 4: p.FLabel=F("StPtStbl=");p.WHandle=WHSPTSETBL; break;
    case 5: p.FLabel=F("InDev:");   p.WHandle=JOIN(SETPTINDEV);  p.MinE=BFMIN(SETPTBF,SETPTINDEV);  p.Max=BFMAX(SETPTBF,SETPTINDEV);p.DataType=ENUMDEVS;  break;
    case 6: p.FLabel=F("OutNode:"); p.WHandle=JOIN(SETPTOUTNODE);p.MinE=BFMIN(SETPTBF,SETPTOUTNODE);p.Max=BFMAX(SETPTBF,SETPTOUTNODE);p.DataType=ENUMNODES; break;
    case 7: p.FLabel=F("OutDev:");  p.WHandle=JOIN(SETPTOUTDEV); p.MinE=BFMIN(SETPTBF,SETPTOUTDEV); p.Max=BFMAX(SETPTBF,SETPTOUTDEV);p.DataType=ENUMDEVS;  break;
    case 8: p.FLabel=F("SetPoint:");p.WHandle=JOIN(SETPT);       p.MinE=BFMIN(SETPTBF,SETPT);       p.Max=BFMAX(SETPTBF,SETPT);break;
    case 9: p.FLabel=F("SetPTol:"); p.WHandle=JOIN(SETPTTOL);    p.MinE=BFMIN(SETPTBF,SETPTTOL);    p.Max=BFMAX(SETPTBF,SETPTTOL);break;
    case 10:p.FLabel=F("TimeTol:"); p.WHandle=JOIN(SETPTTIME);   p.DataType=TIMEENUMS; break;
    case 11:p.FLabel=F("DoOnece:"); p.WHandle=JOIN(SETPTDOONCE);p.DataType=ENUMLBL;   break;
      case 12:p.FLabel=F("Yes");      p.WHandle=JOIN(SETPTDOONCE);p.DataType=ENUMENTRY; p.MinE=1;break;
      case 13:p.FLabel=F("No");       p.WHandle=JOIN(SETPTDOONCE);p.DataType=ENUMENTRY; p.MinE=0;break;    
    case 14:p.FLabel=F("BelowDo:"); p.WHandle=JOIN(SETPTBELOWDO);p.DataType=ENUMLBL;   break;
      case 15:p.FLabel=F("None");     p.WHandle=JOIN(SETPTBELOWDO);p.DataType=ENUMENTRY; p.MinE=SETPTDO_NONE;break;
      case 16:p.FLabel=F("On");       p.WHandle=JOIN(SETPTBELOWDO);p.DataType=ENUMENTRY; p.MinE=SETPTDO_ON;break;
      case 17:p.FLabel=F("Off");      p.WHandle=JOIN(SETPTBELOWDO);p.DataType=ENUMENTRY; p.MinE=SETPTDO_OFF;break;
      case 18:p.FLabel=F("Incr");     p.WHandle=JOIN(SETPTBELOWDO);p.DataType=ENUMENTRY; p.MinE=SETPTDO_INCR;break;
      case 19:p.FLabel=F("Decr");     p.WHandle=JOIN(SETPTBELOWDO);p.DataType=ENUMENTRY; p.MinE=SETPTDO_DECR;break;
      case 20:p.FLabel=F("Alarm");    p.WHandle=JOIN(SETPTBELOWDO);p.DataType=ENUMENTRY; p.MinE=SETPTDO_ALRM;break;
      case 21:p.FLabel=F("IncrByOff");p.WHandle=JOIN(SETPTBELOWDO);p.DataType=ENUMENTRY; p.MinE=SETPTDO_INCRBYOFF;break;
      case 22:p.FLabel=F("DecrByOff");p.WHandle=JOIN(SETPTBELOWDO);p.DataType=ENUMENTRY; p.MinE=SETPTDO_DECRBYOFF;break;
    case 23:p.FLabel=F("AboveDo:"); p.WHandle=JOIN(SETPTABOVEDO);p.DataType=ENUMLBL;   break;
      case 24:p.FLabel=F("None");     p.WHandle=JOIN(SETPTABOVEDO);p.DataType=ENUMENTRY; p.MinE=SETPTDO_NONE;break;
      case 25:p.FLabel=F("On");       p.WHandle=JOIN(SETPTABOVEDO);p.DataType=ENUMENTRY; p.MinE=SETPTDO_ON;break;
      case 26:p.FLabel=F("Off");      p.WHandle=JOIN(SETPTABOVEDO);p.DataType=ENUMENTRY; p.MinE=SETPTDO_OFF;break;
      case 27:p.FLabel=F("Incr");     p.WHandle=JOIN(SETPTABOVEDO);p.DataType=ENUMENTRY; p.MinE=SETPTDO_INCR;break;
      case 28:p.FLabel=F("Decr");     p.WHandle=JOIN(SETPTABOVEDO);p.DataType=ENUMENTRY; p.MinE=SETPTDO_DECR;break;
      case 29:p.FLabel=F("Alarm");    p.WHandle=JOIN(SETPTABOVEDO);p.DataType=ENUMENTRY; p.MinE=SETPTDO_ALRM;break;
      case 30:p.FLabel=F("IncrByOff");p.WHandle=JOIN(SETPTABOVEDO);p.DataType=ENUMENTRY; p.MinE=SETPTDO_INCRBYOFF;break;
      case 31:p.FLabel=F("DecrByOff");p.WHandle=JOIN(SETPTABOVEDO);p.DataType=ENUMENTRY; p.MinE=SETPTDO_DECRBYOFF;break;
    case 32:p.FLabel=F("EqualDo:"); p.WHandle=JOIN(SETPTEQUALDO);p.DataType=ENUMLBL;   break;
      case 33:p.FLabel=F("None");     p.WHandle=JOIN(SETPTEQUALDO);p.DataType=ENUMENTRY; p.MinE=SETPTDO_NONE;break;
      case 34:p.FLabel=F("On");       p.WHandle=JOIN(SETPTEQUALDO);p.DataType=ENUMENTRY; p.MinE=SETPTDO_ON;break;
      case 35:p.FLabel=F("Off");      p.WHandle=JOIN(SETPTEQUALDO);p.DataType=ENUMENTRY; p.MinE=SETPTDO_OFF;break;
      case 36:p.FLabel=F("Incr");     p.WHandle=JOIN(SETPTEQUALDO);p.DataType=ENUMENTRY; p.MinE=SETPTDO_INCR;break;
      case 37:p.FLabel=F("Decr");     p.WHandle=JOIN(SETPTEQUALDO);p.DataType=ENUMENTRY; p.MinE=SETPTDO_DECR;break;
      case 38:p.FLabel=F("Alarm");    p.WHandle=JOIN(SETPTEQUALDO);p.DataType=ENUMENTRY; p.MinE=SETPTDO_ALRM;break;
      case 39:p.FLabel=F("IncrByOff");p.WHandle=JOIN(SETPTEQUALDO);p.DataType=ENUMENTRY; p.MinE=SETPTDO_INCRBYOFF;break;
      case 40:p.FLabel=F("DecrByOff");p.WHandle=JOIN(SETPTEQUALDO);p.DataType=ENUMENTRY; p.MinE=SETPTDO_DECRBYOFF;break;
  }
  return p;
}