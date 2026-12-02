// LDevices.cpp
#include "LDevices.h"

//-------------------------------------------------------------------------------------------------
// LDigitalDevice
//-------------------------------------------------------------------------------------------------
uint16_t LDigitalDev::Value() {
  if(!Valid()) return 0;
  if(devType==DT_ONOFFOUT||devType==DT_ONOFFIN) {
    //DBHAAINFO((Pin1()),(val),("LDigitalDev::Value[GET] digitalRead(Pin)=(val)\n"))
    bool val = digitalRead(Pin1()+Pin1Offset);
    val = (Pin1ActLow()) ? !val : val;
    return val;
  } else if(devType==DT_DIST) {
    if(!sampleDiv) return 0;
    uint32_t sum = 0;
    for(uint8_t i=0; i<sampleDiv; i++) sum += samples[i];
    DBHAAINFO((sum),(sampleDiv),("(sum,sampleDiv)"))
    return sum / sampleDiv;
  }
  return 0;
}
bool LDigitalDev::Value(uint16_t _Value) {   // 0=OFF, 1=ON
  if(!Valid()) return false;
  if(devType==DT_ONOFFIN) return false;
  if(devType==DT_DIST) return false;
  bool val = (_Value != 0); 
  val = Pin1ActLow() ? !val : val;
  digitalWrite(Pin1()+Pin1Offset,val);
  //DBHAAINFO((Pin1()),(val),("LDigitalDev::Value[SET] digitalWrite(Pin,val)\n"))
  return true;
}
void LDigitalDev::Loop() {
  if(!Valid()) return;
  // generate 10-microsecond pulse to TRIG pin
  if(samples!=nullptr) {
    //DBHAAINFO((Pin1()),(Pin2()),("LDigitalDev::Value() (TrigPin,EchoPin) devType==DT_DIST\n"))
    if(sampleDiv<DISTSAMPLES) sampleDiv++;
    digitalWrite(Pin1()+Pin1Offset, LOW);delayMicroseconds(2);
    digitalWrite(Pin1()+Pin1Offset, HIGH);delayMicroseconds(10); 
    digitalWrite(Pin1()+Pin1Offset, LOW);
    unsigned long duration = pulseIn(Pin2()+Pin2Offset, HIGH, 30000UL); // measure duration of pulse from ECHO pin
    samples[sampleIdx] = (uint16_t)(duration * 100UL / 148UL); // Return in 1/100ths of an inch.
    //DBHAAINFO((sampleIdx),(samples[sampleIdx]),("<sampleIdx><samples[sampleIdx]>"))
    if(++sampleIdx>=DISTSAMPLES) sampleIdx = 0;
  }
}
bool LDigitalDev::Setg(uint16_t _setg, uint16_t _value) {
  switch(_setg) {
    case SGPIN1:    if(Pin1()!=_value)        {bNewSetgs=true;Pin1(_value);       } return true;
    case SG1PULLUP: if(Pin1PullUp()!=_value)  {bNewSetgs=true;Pin1PullUp(_value); } return true;
    case SG1ACTLOW: if(Pin1ActLow()!=_value)  {bNewSetgs=true;Pin1ActLow(_value); } return true;
    case SGPIN2:    if(Pin2()!=_value)        {bNewSetgs=true;Pin2(_value);       } return true;
    case SG2PULLUP: if(Pin2PullUp()!=_value)  {bNewSetgs=true;Pin2PullUp(_value); } return true;
    case SG2ACTLOW: if(Pin2ActLow()!=_value)  {bNewSetgs=true;Pin2ActLow(_value); } return true;
  }
  return false;
}
uint16_t LDigitalDev::Setg(uint16_t _setg) {
  switch(_setg) {
    case SGPIN1:    return Pin1();
    case SG1PULLUP: return Pin1PullUp();
    case SG1ACTLOW: return Pin1ActLow();
    case SGPIN2:    return Pin2();
    case SG2PULLUP: return Pin2PullUp();
    case SG2ACTLOW: return Pin2ActLow();
  }
  return 0;  
}
bool LDigitalDev::Valid() {
  if(!bNewSetgs) return bIsValid; // If no new settings were set return IsValid State.
  bNewSetgs=false;                // Mark these settings as checked by below.
  bIsValid=false;                 // New settings default invalid till check complete.

  bool Pin1OK=false;
  if(!Pin1OK && Pin1()>=DIGPINRNGMIN && Pin1()<=DIGPINRNGMAX ) {Pin1Offset=0;Pin1OK=true;}
  if(!Pin1OK && Pin1()>=ANAPINRNGMIN && Pin1()<=ANAPINRNGMAX ) {Pin1Offset=A0;Pin1OK=true;}
  
  bool Pin2OK=false;
  if(devType==DT_DIST) {
    if(!Pin2OK && Pin2()>=DIGPINRNGMIN && Pin2()<=DIGPINRNGMAX ) {Pin2Offset=0;Pin2OK=true;}
    if(!Pin2OK && Pin2()>=ANAPINRNGMIN && Pin2()<=ANAPINRNGMAX ) {Pin2Offset=A0;Pin2OK=true;}
  }

  bool pinModeSetOK = false;
  if(Pin1OK) {
    if(devType==DT_ONOFFOUT) {
      digitalWrite(Pin1()+Pin1Offset, Pin1ActLow() ? HIGH : LOW);
      pinMode(Pin1()+Pin1Offset,OUTPUT);
      pinModeSetOK=true;
    } else if (devType==DT_ONOFFIN) {
      pinMode(Pin1()+Pin1Offset, Pin1PullUp() ? INPUT_PULLUP : INPUT);
      pinModeSetOK=true;
    } else if (devType==DT_DIST && Pin2OK && Pin1()+Pin1Offset!=Pin2()+Pin2Offset) {
      digitalWrite(Pin1()+Pin1Offset, Pin1ActLow() ? HIGH : LOW);
      pinMode(Pin1()+Pin1Offset,OUTPUT);
      pinMode(Pin2()+Pin2Offset,Pin2PullUp() ? INPUT_PULLUP : INPUT);
      pinModeSetOK=true;
    }
  }
  bIsValid=pinModeSetOK;
  return bIsValid; 
}
//-------------------------------------------------------------------------------------------------
// LAnalogInDevice
//-------------------------------------------------------------------------------------------------
uint16_t LAnalogInDev::Value() {
  if(!Valid()) return 0;
  if(Samples()==0 || samples==nullptr || !sampleDiv) return analogRead(Pin()+Pin1Offset);
  uint32_t sum = 0;
  for(uint8_t i=0; i<sampleDiv; i++) sum += samples[i];
  DBHAAINFO((sum),(sampleDiv),("(sum,sampleDiv)"))
  return sum / sampleDiv;
}
void LAnalogInDev::Loop() {
  if(!Valid()) return;
  if(Samples()==0) return;
  if(samples!=nullptr) {
    //DBHAAINFO((Pin1()),(Pin2()),("LAnalogInDev::Value() (TrigPin,EchoPin) devType==DT_DIST\n"))
    if(sampleDiv<Samples()*4) sampleDiv++;
    samples[sampleIdx] = analogRead(Pin()+Pin1Offset);
    //DBHAAINFO((sampleIdx),(samples[sampleIdx]),("<sampleIdx><samples[sampleIdx]>"))
    if(++sampleIdx>=Samples()*4) sampleIdx = 0;
  }
}
bool LAnalogInDev::Setg(uint16_t _setg, uint16_t _value) {
  switch(_setg) {
    case SGPIN1:    if(Pin()!=_value)           {bNewSetgs=true;Pin(_value);DBHAINFO((_value),("Pin(_value)"))       }     return true;
    case SG1PULLUP: if(PullUp()!=_value)        {bNewSetgs=true;PullUp(_value); }     return true;    
    case SGMULTNRT: if(MultNumerator()!=_value) {bNewSetgs=true;MultNumerator(_value); }  return true;
    case SGROFFSET: if(RawOffset()!=_value)     {bNewSetgs=true;RawOffset(_value); }      return true;
    case SGSAMPLES: if(Samples()!=_value)       {bNewSetgs=true;Samples(_value); }        return true;
  }
  return false;
}
uint16_t LAnalogInDev::Setg(uint16_t _setg) {
  switch(_setg) {
    case SGPIN1:    return Pin();
    case SG1PULLUP: return PullUp();
    case SGMULTNRT: return MultNumerator();
    case SGROFFSET: return RawOffset();
    case SGSAMPLES: return Samples();
  }
  return 0;
}
bool LAnalogInDev::Valid() {
  if(!bNewSetgs) return bIsValid; // If no new settings were set return IsValid State.
  bNewSetgs=false;                // Mark these settings as checked by below.
  bIsValid=false;                 // New settings default invalid till check complete.

  if(Pin()>=ANAPINRNGMIN && Pin()<=ANAPINRNGMAX) {
    Pin1Offset=A0;
    pinMode(Pin()+Pin1Offset, PullUp() ? INPUT_PULLUP : INPUT );
    bIsValid=true;
  }

  delete[] samples; samples = nullptr;
  sampleDiv = 0, sampleIdx = 0;
  if(Samples()!=0) samples = new uint16_t[Samples()*4]();

  return bIsValid;
}
//-------------------------------------------------------------------------------------------------
// LDevices Container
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
      //DBHAAAINFO((_devUID,HEX),(_Value),(RtnValue),("DITDevices::Value(DevUID,[SET]Value)(RtnValue)\n"))
      return RtnValue;
    }
  }
  return false;
}
bool LDevices::Setg(uint8_t _devUID, uint16_t _setg, uint16_t _value) {
  DBHAAAENTER((_devUID,HEX),(_setg,HEX),(_value),("LDevices::Setg[SET](DevUID,Setg,value)\n"))
  for(uint8_t i=0; i<LDPidx; i++) {
    if(LDevPool[i]==nullptr) continue;
    if(LDevPool[i]->DevUID() == _devUID) {  
      DBHINFO(("LDevices::Setg[SET] devUID Found\n"))
      return LDevPool[i]->Setg(_setg,_value);
    }
  }
  DBHINFO(("LDevices::Setg[SET] devUID Not Found\n"))
  return false;  
}
uint16_t LDevices::Setg(uint8_t _devUID, uint16_t _setg) {
  DBHAAENTER((_devUID,HEX),(_setg,HEX),("LDevices::Setg[GET](DevUID,Setg) devUID Found\n"))
  for(uint8_t i=0; i<LDPidx; i++) {
    if(LDevPool[i]==nullptr) continue;
    if(LDevPool[i]->DevUID() == _devUID) {  
      DBHAAINFO((_devUID,HEX),(_setg,HEX),("LDevices::Setg[GET](DevUID,Setg) devUID Found\n"))
      return LDevPool[i]->Setg(_setg);
    }
  }
  return 0;  
}
//-------------------------------------------------------------------------------------------------
void LDevices::LDevProcLoop() {
  for(uint8_t i=0; i<LDPidx; i++) {                         // Run Loop on Devices
    if(LDevPool[i]!=nullptr) { LDevPool[i]->Loop(); }
  }
}
//-------------------------------------------------------------------------------------------------
bool LDevices::LoadDevice(uint8_t _devUID, uint8_t _devType) {
  DBHAAENTER((_devUID,HEX),(_devType,HEX),("LDevices::LoadDevice(devUID,devType)\n"))
  
  // Check for existing devUID
  uint8_t DeletedIdx = BNONE;
  for(uint8_t i=0; i<LDPidx; i++) {
    if(LDevPool[i]==nullptr) {DeletedIdx=i;continue;}
    if(LDevPool[i]->DevUID() == _devUID) { 
      if(LDevPool[i]->devType!=_devType) { DBHERROR(("LDevices::LoadDevice LDevPool[i]->devType!=_devType\n")) return false; }
      return true; 
    }
  }
  if(LDPidx>=MAXDEVICES) { DBHERROR(("LDevices::LoadDevice LDPidx>=MAXDIGDEVICES\n")) return false; }
  uint8_t UseIdx = (DeletedIdx!=BNONE) ? DeletedIdx : LDPidx;
  switch(_devType) {
    case DT_ONOFFOUT:
    case DT_ONOFFIN:
    case DT_DIST:
      LDevPool[UseIdx] = new LDigitalDev(_devUID,_devType);
      break;
    case DT_STSTP3W:  break;
    case DT_ANAINPUT:
      LDevPool[UseIdx] = new LAnalogInDev(_devUID,_devType);
      break;
    case DT_ANAOUTPUT: break;
    case DT_DLSETPOINT: break;
    case DT_DLMATH:   break;
    default:          return false;
  }
  if(DeletedIdx==BNONE) LDPidx++;
  return true;
}
//-------------------------------------------------------------------------------------------------
bool LDevices::DeleteDevice(uint8_t _devUID) {
  for(uint8_t i=0;i<LDPidx;i++) {
    if(LDevPool[i]==nullptr) continue;
    if(LDevPool[i]->DevUID()==_devUID) {
      delete LDevPool[i]; LDevPool[i] = nullptr;
      return true;
    }
  } 
  return false;
}