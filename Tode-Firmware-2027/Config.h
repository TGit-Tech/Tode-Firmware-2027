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

///@defgroup PMO Persistant Memory Offsets. 0 is stored/used Locally Only  
///@{
// NodeDIT PMEM Offsets (per Node table)
#define PMO_NODEIDX     0   ///< Local; Index (1 byte, 0xFF delete, 0xFE DITSTOP)
#define PMO_NRFADDRH    1   ///< Node RF high byte (1 byte)
#define PMO_NRFADDRL    2   ///< Node RF low byte (1 byte)
#define PMO_NDITVER     3   ///< Node DIT Version (Table Version) (1 byte)
// DeviceDIT PMEM Offsets (per Device table)
#define PMO_DNODEIDX    0   ///< Local; Device's Node-Index (1 byte, 0xFF delete, 0xFE DITSTOP)
#define PMO_DEVTYPE     1   ///< Cannot be 0 due to '\0' check on previous DIT name record.
#define PMO_DEVATTR     2   ///< Device ATTR (1 byte)
#define PMO_DEVUID      3   ///< Device UID per Node (1 byte)
// Both Node and Device Name Offset must be the same.
#define PMO_NAME        4   ///< Name offset for both [N]ode & [D]evice
///@}

///@defgroup PKB Radio Packet Byte Order/Offsets idx 
///@{
#define PKB_TYPE        0   ///< Rx/Tx Packet-Type
#define PKB_SECH        1   ///< Rx/Tx SecNet High-Byte
#define PKB_SECL        2   ///< Rx/Tx SecNet Low-Byte
#define PKB_FROM_RFH    3   ///< Rx/Tx Source Node RFAddr High-Byte
#define PKB_FROM_RFL    4   ///< Rx/Tx Source Node RFAddr Low-Byte
#define PKB_DITVER      5   ///< Rx/Tx Source Node DIT-Table Version
#define PKB_DEVUID      6   ///< Rx/Tx Device UID per Node
#define PKB_VALUEH      7   ///< Rx/Tx Device Value Int-High-Byte
#define PKB_VALUEL      8   ///< Rx/Tx Device Value Int-Low-Byte

#define PKB_XDATA_BEG   6   ///< XDATA Start DITINFO & VALS
///@}
///@defgroup PKT Radio Packet-Types 
///@{
// Packet Constants
#define PKC_RADIOPKTMAXBYTES_MIN      10    ///< Minimum allowed value for 'RadioPktMaxBytes'
#define PKC_RADIOPKTMAXBYTES_DEFAULT  58    ///< Default for 'RadioPktMaxBytes'
#define PKC_RADIOPKTMAXBYTES_MAX      512   ///< Maximum allowed value for 'RadioPktMaxBytes'

// REQuest PacKet-Types (0x7F-0x60 bit5=1)
#define PKT_TYPEMIN                 0xF0  ///< Used to boundry check arguments
#define PKT_REQDITINFO              0xF0  ///< REQ the DIT info
#define PKT_REQVALS                 0xF1  ///< REQ all dev values
#define PKT_REQVAL                  0xF2  ///< REQ a dev value
#define PKT_REQNONCE                0xF3  ///< REQ a Nonce Response
#define PKT_SETVAL                  0xF4  ///< REQ to SET a Device Value
#define PKT_DITINFO                 0xF5  ///< The DIT-Table information
#define PKT_VALS                    0xF6  ///< All Device values on a Node
#define PKT_VAL                     0xF7  ///< A Device value
#define PKT_NONCERSP                0xF8  ///< The Req-nonce response
#define PKT_TYPEMAX                 0xF8  ///< Used to boundry check arguments
///@}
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