// LDevices.cpp
#include "LDevices.h"

//-------------------------------------------------------------------------------------------------
// LOnOffDevice
//-------------------------------------------------------------------------------------------------
uint16_t LOnOffDev::Value() {
  if(!Valid()) return 0;
  //DBHAAINFO((bfSetgs.get(devUID,ONOFFPIN)),(val),("LOnOffDev::Value[GET] digitalRead(Pin)=(val)\n"))
  bool val = digitalRead(Pin);
  val = ActLow ? !val : val;
  return val;
}
bool LOnOffDev::Value(uint16_t _Value) {   // 0=OFF, 1=ON
  if(!Valid()) return false;
  if(devType==DT_ONOFFIN) return false;
  bool val = (_Value != 0); 
  val = ActLow ? !val : val;
  digitalWrite(Pin,val);
  //DBHAAINFO((Pin),(val),("LOnOffDev::Value[SET] digitalWrite(Pin,val)\n"))
  return true;
}
bool LOnOffDev::Valid() {
  if(!NewSettings) return bIsValid;   // If no new settings were set return IsValid State.
  NewSettings=false; bIsValid=false;  // Mark these settings as checked by below, default invalid till checked.
  
  if(devUID==BNONE) {DBHERROR(("LOnOffDev::Valid _devUID==BNONE\n")) return false;}
  if(!bfSetgs.dataDef(DTONOFF,devUID)) {DBHERROR(("LOnOffDev::Valid !bfSetgs.dataDef(DTONOFF,_devUID)\n")) return false;}
  Pin     =bfSetgs.get(devUID, ONOFFPIN);
  PullUp  =bfSetgs.get(devUID, ONOFFPULLUP);
  ActLow  =bfSetgs.get(devUID, ONOFFACTLOW);

  if( !((Pin>=DIGPINRNGMIN && Pin<=DIGPINRNGMAX) || (Pin>=ANAPINRNGMIN && Pin<=ANAPINRNGMAX)) ) return false;
  if(Pin>=ANAPINRNGMIN && Pin<=ANAPINRNGMAX) Pin=Pin+A0;
  if(devType==DT_ONOFFOUT) {
    digitalWrite(Pin,ActLow ? HIGH : LOW);
    pinMode(Pin,OUTPUT);
  } else if(devType==DT_ONOFFIN) {
    pinMode(Pin,PullUp ? INPUT_PULLUP : INPUT);
  }

  bIsValid=true;
  return bIsValid; 
}
//-------------------------------------------------------------------------------------------------
// LSonarDev
//-------------------------------------------------------------------------------------------------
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
  NewSettings=false; bIsValid=false;  // Mark these settings as checked by below, default invalid till checked.
  
  if(devUID==BNONE) {DBHERROR(("LSonarDev::Valid devUID==BNONE\n")) return false;}
  if(!bfSetgs.dataDef(DTSONAR,devUID)) {DBHERROR(("LSonarDev::Valid !bfSetgs.dataDef(DTSONAR,devUID)\n")) return false;}
  PinT      =bfSetgs.get(devUID, SNRTPIN);
  TActLow   =bfSetgs.get(devUID, SNRTPINACTLOW);
  PinR      =bfSetgs.get(devUID, SNREPIN);
  RPullUp   =bfSetgs.get(devUID, SNREPINPULLUP);
  RActLow   =bfSetgs.get(devUID, SNREPINACTLOW);
  
  if( !((PinT>=DIGPINRNGMIN && PinT<=DIGPINRNGMAX) || (PinT>=ANAPINRNGMIN && PinT<=ANAPINRNGMAX)) ) return false;
  if(PinT>=ANAPINRNGMIN && PinT<=ANAPINRNGMAX) PinT=PinT+A0;
  if( !((PinR>=DIGPINRNGMIN && PinR<=DIGPINRNGMAX) || (PinR>=ANAPINRNGMIN && PinR<=ANAPINRNGMAX)) ) return false;
  if(PinR>=ANAPINRNGMIN && PinR<=ANAPINRNGMAX) PinR=PinR+A0;

  digitalWrite(PinT,TActLow);
  pinMode(PinT,OUTPUT);
  pinMode(PinR,RPullUp ? INPUT_PULLUP : INPUT);

  delete[] samples; samples = nullptr;
  sampleDiv = 0, sampleIdx = 0;
  sampleSize=bfSetgs.get(devUID, SNRSAMPLES)*4;
  if(sampleSize!=0) samples = new uint16_t[sampleSize]();

  bIsValid=true;
  return bIsValid; 
}
//-------------------------------------------------------------------------------------------------
// LAnalogInDevice
//-------------------------------------------------------------------------------------------------
uint16_t LAnalogInDev::Value() {
  if(!Valid()) return 0;
  if(samples==nullptr||!sampleDiv) return analogRead(Pin);
  uint32_t sum = 0;
  for(uint8_t i=0; i<sampleDiv; i++) sum += samples[i];
  DBHAAINFO((sum),(sampleDiv),("(sum,sampleDiv)"))
  return sum / sampleDiv;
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
  if(!NewSettings) return bIsValid; // If no new settings were set return IsValid State.
  if(devUID==BNONE) return false;   // Make sure devUID is set.
  NewSettings=false;                // Mark these settings as checked by below.
  bIsValid=false;                   // New settings default invalid till check complete.
  
  uint8_t bfPin = bfSetgs.get(devUID,AINPIN);
  if(bfPin>=ANAPINRNGMIN && bfPin<=ANAPINRNGMAX) {
    Pin=bfPin+A0; bIsValid=true;
    pinMode(Pin, bfSetgs.get(devUID,AINPINPULLUP) ? INPUT_PULLUP : INPUT );
  }
  
  delete[] samples; samples = nullptr;
  sampleDiv = 0, sampleIdx = 0;
  sampleSize=bfSetgs.get(devUID, AINSAMPLES)*4;
  if(sampleSize!=0) samples = new uint16_t[sampleSize]();

  bIsValid=true;
  return bIsValid;
}
//-------------------------------------------------------------------------------------------------
// LDevices Container
//-------------------------------------------------------------------------------------------------
LDevices::LDevices(BitFields& _bfSetgs) : bfSetgs(_bfSetgs) { 
    // These settings are static per Setgs memory.
    _bfSetgs.defineDataType(DTONOFF,ONOFFBF);
    _bfSetgs.defineDataType(DTSONAR,SONARBF);
    _bfSetgs.defineDataType(DTS3WIRE,S3WIREBF);
    _bfSetgs.defineDataType(DTANAIN,ANAINBF);
    _bfSetgs.defineDataType(DTSETPT,SETPTBF);
  }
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
//-------------------------------------------------------------------------------------------------
bool LDevices::Setgs(uint8_t _devUID, uint8_t _devType, uint8_t _dataType, uint8_t _fieldIdx, uint16_t _value) {
  if(!LoadDevice(_devUID,_devType,true)) {DBHERROR(("LDevices::Setgs[SET] !LoadDevice\n")) return false;}
  return bfSetgs.set(_devUID,_dataType,_fieldIdx,_value);
}
//-------------------------------------------------------------------------------------------------
bool LDevices::LoadDevice(uint8_t _devUID, uint8_t _devType, bool _newSettings) {
  DBHAAENTER((_devUID,HEX),(_devType,HEX),("LDevices::LoadDevice(devUID,devType)\n"))
  if(_devUID==BNONE) return false;    // Make sure devUID is set.

  // Check for existing devUID Device
  uint8_t DeletedIdx = BNONE;
  for(uint8_t i=0; i<LDPidx; i++) {
    if(LDevPool[i]==nullptr) {DeletedIdx=i;continue;}
    if(LDevPool[i]->DevUID() == _devUID) { 
      if(LDevPool[i]->devType!=_devType) { DBHERROR(("LDevices::LoadDevice LDevPool[i]->devType!=_devType\n")) return false; }
      if(_newSettings) LDevPool[i]->NewSettings=true;
      return true; 
    }
  }

  // If not found.  Create new devUID Device, defaults to _newSettings=true
  if(DeletedIdx==BNONE && LDPidx>=MAXDEVICES) { DBHERROR(("LDevices::LoadDevice LDPidx>=MAXDIGDEVICES\n")) return false; }
  uint8_t UseIdx = (DeletedIdx!=BNONE) ? DeletedIdx : LDPidx;

  switch(_devType) {
    case DT_ONOFFOUT:
    case DT_ONOFFIN:
      if(!bfSetgs.dataDef(DTONOFF,_devUID)) {DBHERROR(("LDevices::LoadDevice !bfSetgs.dataDef(DTONOFF,_devUID)\n")) return false;};
      LDevPool[UseIdx] = new LOnOffDev(bfSetgs,_devUID,_devType);   // Setup a new obj & define Setgs dataType
      if(DeletedIdx==BNONE) LDPidx++;
      bfSetgs.set(_devUID,ONOFFPULLUP,0); // set default values
      bfSetgs.set(_devUID,ONOFFACTLOW,0);
      return true;
    case DT_TESONAR:
      if(!bfSetgs.dataDef(DTSONAR,_devUID)) {DBHERROR(("LDevices::LoadDevice !bfSetgs.dataDef(DTSONAR,_devUID)\n")) return false;};
      LDevPool[UseIdx] = new LSonarDev(bfSetgs,_devUID,_devType);   // Setup a new obj & define Setgs dataType
      if(DeletedIdx==BNONE) LDPidx++;
      bfSetgs.set(_devUID,SNRTPINACTLOW,0); // set default values
      bfSetgs.set(_devUID,SNREPINPULLUP,0);
      bfSetgs.set(_devUID,SNREPINACTLOW,0);
      bfSetgs.set(_devUID,SNRSAMPLES,0);
      return true;
    case DT_STSTP3W:  return false;
    case DT_ANAINPUT:
      if(!bfSetgs.dataDef(DTANAIN,_devUID)) {DBHERROR(("LDevices::LoadDevice !bfSetgs.dataDef(DTANAIN,_devUID)\n")) return false;};
      LDevPool[UseIdx] = new LAnalogInDev(bfSetgs,_devUID,_devType);
      if(DeletedIdx==BNONE) LDPidx++;
      bfSetgs.set(_devUID,AINPINPULLUP,0); // set default values
      bfSetgs.set(_devUID,AINMULT,1);
      bfSetgs.set(_devUID,AINROFFSET,0);
      bfSetgs.set(_devUID,AINSAMPLES,0);
      return true;
    case DT_ANAOUTPUT: return false;
    case DT_DLSETPOINT: return false;
    case DT_DLMATH:   return false;
  }
  return false;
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
void LDevices::LDevProcLoop() {
  for(uint8_t i=0; i<LDPidx; i++) {                         // Run Loop on Devices
    if(LDevPool[i]!=nullptr) { LDevPool[i]->Loop(); }
  }
}