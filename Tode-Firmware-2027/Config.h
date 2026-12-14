#pragma once

#define DB_ERROR  1
#define DB_ENTER  1
#define DB_INFO   1
// Debug Flags and Section Active Flags
#define DBUI      1
#define DBHW      1
#define DBDB      1
#define DBL       1
#define DBH       1
#define DBS       1

#define DISPPINS 6,7,5            //BD241S IO-Access backplane Display Pins TFT(cs, dc(rs)(cd), rst)
#define DISPLIGHTPIN 4            //IO-Access backplane Display Backlight Pin
#define DISPLIGHTACTIVE HIGH

#define THISNODEIDX 0

/* Defines in rf_dits.h
// Never change these top defines
#define BNONE     0xFF    ///< Byte NONE/UNSET
#define INONE     0xFFFF  ///< Integer NONE/UNSET
#define SECNETMAX 0x7F    ///< Max Number SecNet can be (code tied, cannot change)
#define PMDITSTOP 0xFE    ///< A sentinel value that marks the end of NDIT and DDIT records in PMEM.
#define THISNODE  0       ///< Just to make the code more readable.
#define VALNOTSET 0x8000  ///< Old Code in RxPacket ValSet I believe

///@defgroup DEVACCESS Device Access Permissions (via DevAttr)
///@{
#define DRO         0x00  ///< 0b0000 0000 Device Read Only
#define DRW         0x40  ///< 0b0100 0000 Device Read/Write
#define DRWSS       0x80  ///< 0b1000 0000 Device Read/Write with Secure Set
#define DNONE       0xC0  ///< 0b1100 0000 Local Device only; not stored in DITS
#define DACCESSMSK  0xC0  ///< Mask DevAttr for Access bits
///@}
///@defgroup DVALSCALE Device Value Scaling (via DevAttr)
///@{
#define DSCALE1     0x00  ///< 0b0000 0000 Device Value No-Scaling
#define DSCALE10    0x10  ///< 0b0001 0000 Device Value  by 10
#define DSCALE100   0x20  ///< 0b0010 0000 Device value  by 100
#define DSCALE1000  0x30  ///< 0b0011 0000 Device value  by 1000
#define DSCALEMSK   0x30  ///< Mask DevAttr for Scaling bits
///@}
///@defgroup DVARIOUS Device Various Flags (via DevAttr)
///@{
#define DVARBIT3    0x08  ///< 0b0000 1000 Various Implementers Choice
#define DVARBIT2    0x04  ///< 0b0000 0100 Various Implementers Choice
#define DVARBIT1    0x02  ///< 0b0000 0010 Various Implementers Choice
#define DVARBIT0    0x01  ///< 0b0000 0001 Various Implementers Choice
#define DVARIOUSMSK 0x0F  ///< Mask DevAttr for Various Flags
///@}
*/