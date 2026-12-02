///@file    Setgs.h
///@brief   Device Local Settings in Persistant Memory class.
#pragma once
#include <Arduino.h>
#if __has_include("Config.h")
    #include "Config.h"
#endif
#include <TGTDB.h>
#include "BitFields.h"

#define BNONE     0xFF    ///< Byte NONE/UNSET
#define INONE     0xFFFF  ///< Integer NONE/UNSET
#define SINONE    0x8000  ///< Signed Integer NONE/UNSET

//Setpoint 'Enum Timeframe' Multiply all by 2,000 for ms.
void InitRAMMem();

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

constexpr uint8_t ACTHIGH =0;
constexpr uint8_t ACTLOW  =1;

/// @class SetgsDigital
/// @brief Digital Device Storage / Settings (SETG) in PMEM
class SetgsDigital {
  private:
    int args[7];
    BitField bf;
    int devAddr = INONE;
    int empty = INONE;
  public:
    /// @brief Scans the PMEM for existing devUID or finds a spot.
    /// @param devUID The device UID (0-254)
    SetgsDigital(byte devUID);

    /// @brief Mark Deleted
    void Delete();

    /// @brief Set Pin1 number.
    /// @param _PinNo Pin number (0-63)
    void Pin1(byte _PinNo);

    /// @brief Get Pin1 number.
    /// @return byte Pin1 number (0-63)
    byte Pin1();

    /// @brief Set Pin1 Pull-Up.
    /// @param _PullUp INPUT_PULLUP
    void SetgsDigital::Pin1PullUp(bool _PullUp);

    /// @brief Get Pin1 Pull-Up.
    /// @return bool Pin1 Pull-Up
    bool Pin1PullUp();

    /// @brief Set Pin1 ActLow.
    /// @param _ActLow Active Low true/false.
    void SetgsDigital::Pin1ActLow(bool _ActLow);

    /// @brief Get Pin1 ActLow.
    /// @return bool Active Low true/false.
    bool Pin1ActLow();

     /// @brief Set Pin2 number.
    /// @param _PinNo Pin2 number (0-63)
    void Pin2(byte _PinNo);

    /// @brief Get Pin2 number.
    /// @return byte Pin2 number (0-63)
    byte Pin2();

    /// @brief Set Pin2 Pull-Up.
    /// @param _PullUp INPUT_PULLUP
    void SetgsDigital::Pin2PullUp(bool _PullUp);

    /// @brief Get Pin1 Pull-Up.
    /// @return bool Pin1 Pull-Up
    bool Pin2PullUp();

    /// @brief Set Pin2 ActLow.
    /// @param _ActLow Active Low true/false.
    void SetgsDigital::Pin2ActLow(bool _ActLow);

    /// @brief Get Pin1 ActLow.
    /// @return bool Active Low true/false.
    bool Pin2ActLow();
};

/// @class SetgsMath
/// @brief Math Device Storage / Settings (SETG)
class SetgsMath {
  private:
    int args[4];
    BitField bf;
    int devAddr = INONE; 
    int empty = INONE; 
  
  public:
    /// @brief Scans for existing devUID or finds a spot.
    /// @param devUID The device UID (0-254)
    SetgsMath(byte devUID);

    /// @brief Mark Deleted
    void Delete();

    /// @brief Set the first input device UID.
    /// @param _devUID The input device UID (0-63)
    void in1DevUID(byte _devUID);

    /// @brief Get the first input device UID.
    /// @return byte Input device UID (0-63)
    byte in1DevUID();

    /// @brief Set the math operator.
    /// @param _Oper Operator code (0-15, e.g., +,-,*,/,AVE)
    void Operator(byte _Oper);

    /// @brief Get the math operator.
    /// @return byte Operator code (0-15)
    byte Operator();

    /// @brief Set the second input device UID.
    /// @param _devUID The input device UID (0-63)
    void in2DevUID(byte _devUID);

    /// @brief Get the second input device UID.
    /// @return byte Input device UID (0-63)
    byte in2DevUID();
};

/// @class SetgsAnalog
/// @brief Analog Device Storage / Settings (SETG)
class SetgsAnalog {
  private: 
    int args[6];
    BitField bf; int devAddr = INONE; int empty = INONE;

  public:
    /// @brief Scans for existing devUID or finds a spot.
    /// @param devUID The device UID (0-254)
    SetgsAnalog(byte devUID);

    /// @brief Mark Deleted
    void Delete();

    /// @brief Set the multiplier numerator.
    /// @param _MultNumer Multiplier value (-32768 to 32767)
    void MultNumerator(int _MultNumer);

    /// @brief Get the multiplier numerator.
    /// @return int Multiplier value (-32768 to 32767)
    int MultNumerator();

    /// @brief Set the Pin number.
    /// @param _Pin Pin number (0-31)
    void Pin(byte _Pin);

    /// @brief Get the Pin number.
    /// @return byte Pin number (0-31)
    byte Pin();

    /// @brief Set the raw read offset.
    /// @param _ROffset Offset value (-1024 to 1024)
    void RawOffset(int _ROffset);

    /// @brief Get the raw read offset.
    /// @return int Offset value (-1024 to 1024)
    int RawOffset();

    /// @brief Set Input_PullUp.
    /// @param _PullUp bool Input_PullUp
    void PullUp(bool _PullUp);

    /// @brief Get Input_PullUp.
    /// @return bool Input_PullUp
    bool PullUp();

    /// @brief Set the number of samples.
    /// @param _Samples Samples count (0-7)val*4
    void Samples(byte _Samples);

    /// @brief Get the number of samples.
    /// @return byte Samples count (0-7)val*4
    byte Samples(); 
};

// Output Node; Need sentianl for All Nodes in Registry + Alarm const devUID
/// @class SetgsSetpoint
/// @brief Setpoint Device Storage / Settings (SETG)
class SetgsSetpoint {
  private: 
    int args[10];
    BitField bf; int devAddr= INONE;  int empty= INONE;

  public:
    /// @brief Scans for existing devUID or finds a spot.
    /// @param devUID The device UID (0-254)
    SetgsSetpoint(byte devUID);

    /// @brief Mark Deleted
    void Delete();

    /// @brief Set the setpoint value.
    /// @param _setPoint Setpoint (-1024 to 1024)
    void Setpoint(int _setPoint);

    /// @brief Get the setpoint value.
    /// @return int Setpoint (-1024 to 1024)
    int Setpoint();

    /// @brief Set the input device UID.
    /// @param _devUID Input device UID (0-63)
    void inDevUID(byte _devUID);

    /// @brief Get the input device UID.
    /// @return byte Input device UID (0-63)
    byte inDevUID();

    /// @brief Set the input tolerance value.
    /// @param _inTol Tolerance (-1024 to 1024)
    void inTolerance(int _inTol);

    /// @brief Get the input tolerance value.
    /// @return int Tolerance (-1024 to 1024)
    int inTolerance();

    /// @brief Set the output device UID.
    /// @param _devUID Output device UID (0-63)
    void outDevUID(byte _devUID);

    /// @brief Get the Output Device UID.
    /// @return byte The stored output device UID (0-63)
    byte outDevUID();

    /// @brief Set the Timeframe Tolerance enum.
    /// @param _eTimeFT Enum value (0-31) representing the timeframe tolerance
    void TimeFrameTol(byte _eTimeFT);

    /// @brief Get the Timeframe Tolerance enum.
    /// @return byte Enum value (0-31) stored for timeframe tolerance
    byte TimeFrameTol();

    /// @brief Get the Timeframe Tolerance in milliseconds.
    /// @return uint32_t Timeframe in milliseconds corresponding to the enum
    uint32_t TimeFrameTolMS();

    /// @brief Get the Timeframe Selected in a String Literal.
    /// @return String Literal representing the Set Timeframe.
    const char* TimeFrameTolStr();

    /// @brief Set the action to perform when the input is below the setpoint.
    /// @param _belowDo Action code (On, Off, Incr++, Decr--, Alarm, IncrByOff, DecrByOff, Do-Nothing)
    void BelowSetDo(byte _belowDo);

    /// @brief Get the action configured for below setpoint.
    /// @return byte Action code (On, Off, Incr++, Decr--, Alarm, IncrByOff, DecrByOff, Do-Nothing)
    byte BelowSetDo();

    /// @brief Set the Output Node Index (0-63).
    /// @param _NodeIdx Node index to write
    void outNodeIdx(byte _NodeIdx);

    /// @brief Get the Output Node Index.
    /// @return byte Node index (0-63)
    byte outNodeIdx();

    /// @brief Set the action to perform when the input is above the setpoint.
    /// @param _aboveDo Action code (On, Off, Incr++, Decr--, Alarm, IncrByOff, DecrByOff, Do-Nothing)
    void AboveSetDo(byte _aboveDo);

    /// @brief Get the action configured for above setpoint.
    /// @return byte Action code (On, Off, Incr++, Decr--, Alarm, IncrByOff, DecrByOff, Do-Nothing)
    byte AboveSetDo();

    /// @brief Set whether the device is in Auto mode.
    /// @param _IsAuto true for Auto mode, false for OFF
    void IsAuto(bool _IsAuto);

    /// @brief Get whether the device is in Auto mode.
    /// @return bool true if Auto, false if OFF
    bool IsAuto();  
};
//_____________________________________________________________________________________________________________________