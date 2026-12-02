/******************************************************************************************************************/ /**
 * @file    Setgs.cpp
 * @brief   Ref.h
 *********************************************************************************************************************/
#include "Setgs.h"

// Local Device Settings (SETG) EEPROM allocation.
// Defaults are: (80)DigMath@3-bytes/ea, (16)Analog@6-bytes/ea, (20)Setpoints@8-bytes/ea = Total 496 bytes.
// At 4096-bytes - 496 = 3600 / 14b/DIT = 257 DIT Records space (about = to the 255 byte NDIT addressing).
#define DIGMATH_LSETGBYTES  3
#define ANALOG_LSETGBYTES   6
#define SETPOINT_LSETGBYTES 8

#define DIGMATH_MAXSetgs    80
#define ANALOG_MAXSetgs     16
#define SETPOINT_MAXSetgs   20

#define DIGMATH_STARTADDR   0
#define ANALOG_STARTADDR (DIGMATH_STARTADDR + (DIGMATH_MAXSetgs * DIGMATH_LSETGBYTES))
#define SETPOINT_STARTADDR (ANALOG_STARTADDR + (ANALOG_MAXSetgs * ANALOG_LSETGBYTES))
#define SETG_ENDADDR (SETPOINT_STARTADDR + (SETPOINT_MAXSetgs * SETPOINT_LSETGBYTES))

#define DIGMATH_IDXADDR(idx)   (DIGMATH_STARTADDR + (idx * DIGMATH_LSETGBYTES))
#define ANALOG_IDXADDR(idx)    (ANALOG_STARTADDR + (idx * ANALOG_LSETGBYTES))
#define SETPOINT_IDXADDR(idx)  (SETPOINT_STARTADDR + (idx * SETPOINT_LSETGBYTES))

// Comment-out for actual usage (RAM simulation functions)
byte RAMMem[SETG_ENDADDR];                                    // Just a byte[] of RAM memory
void RAMWrite(byte _Addr, byte _Val) {RAMMem[_Addr] = _Val;}  // Sim Function for RAM memory write.
byte RAMRead(uint16_t _Addr) {return RAMMem[_Addr];}          // Sim Function for RAM memory read.
void InitRAMMem() {memset(RAMMem, 0xFF, sizeof(RAMMem));}     // Sim Function to initialize RAMMem to 0xFF.

#define PMEMWRITE      RAMWrite   // Function name to write bytes in memory
#define PMEMREAD       RAMRead    // Function name to read bytes from memory

// -------------------------------------------------------------------------------------------------
// bf 24-bits (3-bytes) per Digital Device. (sonar/serial are 2-pin)
//(0) 8-bits  0-254 devUID
//(1) 6-bits  0-63  Pin1
//(2) 1-bits  0-1   Pin1 Pull-High
//(3) 1-bits  0-1   Pin1 ActLow
//(4) 6-bits  0-63  Pin2
//(5) 1-bits  0-1   Pin2 Pull-High
//(6) 1-bits  0-1   Pin2 ActLow
SetgsDigital::SetgsDigital(byte devUID) : args{8,6,1,1,6,1,1}, bf(args,7) {
  for (int adr=DIGMATH_STARTADDR; adr<ANALOG_STARTADDR ; adr=adr+DIGMATH_LSETGBYTES) { 
    byte rbyte = PMEMREAD(adr);
    if (empty==INONE && rbyte==BNONE) { empty = adr; }  // Store first 'empty' address.
    if (rbyte==devUID) {devAddr = adr; break; }         // Find devUID's address.
  }
  if (devAddr==INONE && empty!=INONE) { devAddr=empty; PMEMWRITE(devAddr,devUID); }
  if (devAddr==INONE) { Serial.println("No DigMath Storage left."); return; }
  for (int i=0; i<bf.totalBytes(); i++) { bf.buff[i] = PMEMREAD(devAddr+i); } // Load the Bytes
  //Serial.print("devAddr: ");Serial.println(devAddr);    // Print devUID's found address.
}
void SetgsDigital::Delete() { bf.setValue(0,BNONE); }
void SetgsDigital::Pin1(byte _PinNo) {bf.setValue(1, _PinNo); }
byte SetgsDigital::Pin1() {return bf.getValue(1);}
void SetgsDigital::Pin1PullUp(bool _PullUp) { bf.setValue(2,_PullUp ? 1 : 0); }
bool SetgsDigital::Pin1PullUp() { return bf.getValue(2)!=0; }
void SetgsDigital::Pin1ActLow(bool _ActLow) { bf.setValue(3,_ActLow ? 1 : 0); }
bool SetgsDigital::Pin1ActLow() { return bf.getValue(3)!=0; }
void SetgsDigital::Pin2(byte _PinNo) {bf.setValue(4, _PinNo); }
byte SetgsDigital::Pin2() {return bf.getValue(4);}
void SetgsDigital::Pin2PullUp(bool _PullUp) { bf.setValue(5,_PullUp ? 1 : 0); }
bool SetgsDigital::Pin2PullUp() { return bf.getValue(5)!=0; }
void SetgsDigital::Pin2ActLow(bool _ActLow) { bf.setValue(6,_ActLow ? 1 : 0); }
bool SetgsDigital::Pin2ActLow() { return bf.getValue(6)!=0; }

// -------------------------------------------------------------------------------------------------
// bf 24-bits (3-bytes) per Math Device.
//(0) 8-bits  0-254   devUID
//(1) 6-bits  0-63    Input devUID1
//(2) 4-bits          Math Operator (+,-,*,/,AVE)
//(3) 6-bits  0-63    Input devUID2
SetgsMath::SetgsMath(byte devUID) : args{8,6,4,6}, bf(args,4) {
  for (int adr=DIGMATH_STARTADDR; adr<ANALOG_STARTADDR ; adr=adr+DIGMATH_LSETGBYTES) { 
    byte rbyte = PMEMREAD(adr);
    if (empty==INONE && rbyte==BNONE) { empty = adr; }
    if (rbyte==devUID) {devAddr = adr; break; }
  }
  if (devAddr==INONE && empty!=INONE) { devAddr=empty; PMEMWRITE(devAddr,devUID); }
  if (devAddr==INONE) { Serial.println("No DigMath Storage left."); return; }
  for (int i=0; i<bf.totalBytes(); i++) { bf.buff[i] = PMEMREAD(devAddr+i); } // Load the Bytes
  //Serial.print("devAddr: ");Serial.println(devAddr);
}
void SetgsMath::Delete() { bf.setValue(0,BNONE); }
void SetgsMath::in1DevUID(byte _devUID) { bf.setValue(1,_devUID); }
byte SetgsMath::in1DevUID() { return bf.getValue(1); }
void SetgsMath::Operator(byte _Oper) { bf.setValue(2,_Oper); }
byte SetgsMath::Operator() { return bf.getValue(2); }
void SetgsMath::in2DevUID(byte _devUID) { bf.setValue(3,_devUID); }
byte SetgsMath::in2DevUID() { return bf.getValue(3); }
// -------------------------------------------------------------------------------------------------
// bf   44-bits (6-bytes); per Analog Device.
// (0)  8-bits    devUID
// (1)  16-bits   +-32,767  Signed Integer (Multiplier/const-1000).
// (2)  5-bits    0-31      Pin ID
// (3)  11-bits   +-1023    Raw-Read Offset
// (4)  1-bit     0-1       PullUp
// (5)  3-bit     0-7       Samples (0, 4, 8, 12, 16, 20, 24, 28) per 250ms@28 = 7sec window.
SetgsAnalog::SetgsAnalog(byte devUID) : args{8,-16,5,-11,1,3}, bf(args,6) {
  for (int adr=ANALOG_STARTADDR; adr<SETPOINT_STARTADDR ; adr=adr+ANALOG_LSETGBYTES) { 
    byte rbyte = PMEMREAD(adr);
    if (empty==INONE && rbyte==BNONE) { empty = adr; }
    if (rbyte==devUID) {devAddr = adr; break; }
  }
  if (devAddr==INONE && empty!=INONE) { devAddr=empty; PMEMWRITE(devAddr,devUID); }
  if (devAddr==INONE) { Serial.println("No DigMath Storage left."); return; }
  for (int i=0; i<bf.totalBytes(); i++) { bf.buff[i] = PMEMREAD(devAddr+i); } // Load the Bytes
  //Serial.print("devAddr: ");Serial.println(devAddr);
}
void SetgsAnalog::Delete() {bf.setValue(0, BNONE);}
void SetgsAnalog::MultNumerator(int _MultNumer) { bf.setValue(1, _MultNumer); }
int SetgsAnalog::MultNumerator() { return bf.getValue(1); }
void SetgsAnalog::Pin(byte _Pin) { bf.setValue(2, _Pin); }
byte SetgsAnalog::Pin() { return bf.getValue(2); }
void SetgsAnalog::RawOffset(int _ROffset) { bf.setValue(3, _ROffset); }
int SetgsAnalog::RawOffset() { return bf.getValue(3); }
void SetgsAnalog::PullUp(bool _PullUp) { bf.setValue(4, _PullUp); }
bool SetgsAnalog::PullUp() { return bf.getValue(4); }
void SetgsAnalog::Samples(byte _Samples) { bf.setValue(5, _Samples); }
byte SetgsAnalog::Samples() { return bf.getValue(5); }
// -------------------------------------------------------------------------------------------------
// bf 61-bits (8-bytes) per Setpoint Device.
// (0)8-bits    0-255   devUID
// (1)6-bits    0-63    Input devUID
// (2)11-bits   +-1024  The Setpoint
// (3)11-bits   +-1024  Input Tolerance Value
// (4)5-bits    0-31    Enum Timeframe Tolerance
// (5)1-bit     0-1     Status
// (6)6-bits    0-63    Output NodeIdx
// (7)6-bits    0-63    Output devUID
// (8)3-bits    0-7     Below Setpoint do (On, Off, Incr++, Decr--, Alarm, IncrByOff, DecrByOff, Do-Nothing)
// (9)3-bits    0-7     Above Setpoint do (On, Off, Incr++, Decr--, Alarm, IncrByOff, DecrByOff, Do-Nothing)
SetgsSetpoint::SetgsSetpoint(byte devUID) : args{8,6,-11,-11,5,1,6,6,3,3}, bf(args,10) {
  for (int adr=SETPOINT_STARTADDR; adr<SETG_ENDADDR ; adr=adr+SETPOINT_LSETGBYTES) { 
    byte rbyte = PMEMREAD(adr);
    if (empty==INONE && rbyte==BNONE) { empty = adr; }
    if (rbyte==devUID) {devAddr = adr; break; }
  }
  if (devAddr==INONE && empty!=INONE) { devAddr=empty; PMEMWRITE(devAddr,devUID); }
  if (devAddr==INONE) { Serial.println("No DigMath Storage left."); return; }
  for (int i=0; i<bf.totalBytes(); i++) { bf.buff[i] = PMEMREAD(devAddr+i); } // Load the Bytes
  //Serial.print("devAddr: ");Serial.println(devAddr);
}
void SetgsSetpoint::Delete() { bf.setValue(0, BNONE);}
void SetgsSetpoint::inDevUID(byte _devUID) { bf.setValue(1,_devUID); }
byte SetgsSetpoint::inDevUID() { return bf.getValue(1); }
void SetgsSetpoint::Setpoint(int _setPoint) { bf.setValue(2, _setPoint); }
int SetgsSetpoint::Setpoint() { return bf.getValue(2); }
void SetgsSetpoint::inTolerance(int _inTol) { bf.setValue(3,_inTol); }
int SetgsSetpoint::inTolerance() { return bf.getValue(3); }
void SetgsSetpoint::TimeFrameTol(byte _eTimeFT) { bf.setValue(4,_eTimeFT); }
byte SetgsSetpoint::TimeFrameTol() { return bf.getValue(4); }
void SetgsSetpoint::IsAuto(bool _IsAuto) { bf.setValue(5,_IsAuto?1:0); }
bool SetgsSetpoint::IsAuto() { return bf.getValue(5) != 0; }
void SetgsSetpoint::outNodeIdx(byte _NodeIdx) { bf.setValue(6,_NodeIdx); }
byte SetgsSetpoint::outNodeIdx() { return bf.getValue(6); }
void SetgsSetpoint::outDevUID(byte _devUID) { bf.setValue(7,_devUID); }
byte SetgsSetpoint::outDevUID() { return bf.getValue(7); }
void SetgsSetpoint::BelowSetDo(byte _belowDo) { bf.setValue(8,_belowDo); }
byte SetgsSetpoint::BelowSetDo() { return bf.getValue(8); }
void SetgsSetpoint::AboveSetDo(byte _aboveDo) { bf.setValue(9,_aboveDo); }
byte SetgsSetpoint::AboveSetDo() { return bf.getValue(9); }

uint32_t SetgsSetpoint::TimeFrameTolMS() {
  if (devAddr==INONE) return 0xFFFFFFFF;
  byte enumNo = bf.getValue(4);;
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

const char* SetgsSetpoint::TimeFrameTolStr() {
  switch(bf.getValue(4)) {
    case 0: return "24h";   case 1: return "21h";   case 2: return "18h";   case 3: return "15h";   case 4: return "12h";
    case 5: return "10h30"; case 6: return "9h";    case 7: return "7h30";  case 8: return "6h";    case 9: return "5h15";
    case 10: return "4h30"; case 11: return "3h45"; case 12: return "3h";   case 13: return "2h30"; case 14: return "2h";
    case 15: return "1h30"; case 16: return "1h";   case 17: return "60m";  case 18: return "45m";  case 19: return "30m";
    case 20: return "15m";  case 21: return "12m";  case 22: return "10m";  case 23: return "7m";   case 24: return "5m";
    case 25: return "3m";   case 26: return "2m";   case 27: return "1m";   case 28: return "59s";  case 29: return "45s";
    case 30: return "30s";  case 31: return "1s";   default: return "";
  }
}
//_____________________________________________________________________________________________________________________