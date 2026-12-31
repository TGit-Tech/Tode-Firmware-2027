#pragma once

#define DB_ERROR  1
#define DB_ENTER  1
#define DB_INFO   1
// Debug Flags and Section Active Flags
#define DBUI      1 // Just U for UI?
#define DBHW      1 // Just H for hardware (remove)
#define DBDB      1 // Just D for Data
#define DBL       1 // L for Link
#define DBH       1 
#define DBS       1 // S for System

#define DISPPINS 6,7,5            //BD241S IO-Access backplane Display Pins TFT(cs, dc(rs)(cd), rst)
#define DISPLIGHTPIN 4            //IO-Access backplane Display Backlight Pin
#define DISPLIGHTACTIVE HIGH
#define DISPLIGHTOFFMS  60000

#define THISNODEIDX 0

// LDevices <-> UIDevices, UIParam Constants
// Setgs uses 6-bit code pin numbers (0–63), matching uint64_t pin-usage bit positions.
// These conversions cover all Mega 2560 pins except D0–D5.
// Conversion is simply A0-A15 = 0-15 codepins and 6-53 = 16-63 codepins (10 offset)
#define ARDIPIN(codepin) ((codepin)<16 ? (codepin)+A0 : (codepin)-10)
#define CODEPIN(ardipin) ((ardipin)>53 ? (ardipin)-54 : (ardipin)+10)

// CodePin Hardware Available Flags
#define HWIOPINS  0x03FFFFFFF000FFFF
#define HWANAPINS 0x000000000000FFFF
#define HWPWMPINS 0x01C0000000000000

// EL_ Enum-List ID's
#define EL_RACCESS      0
#define EL_DSCALE       1
#define EL_SPSETABLE    2
#define EL_YESNO        3
#define EL_AVAILANAPINS 4
#define EL_AVAILIOPINS  5
#define EL_AVAILPWMPINS 6
#define EL_NODES        7   // Enum all Nodes
#define EL_DEVS         8   // Enum all devices
#define EL_MATHOPER     9   //+,-,/,AVE,COPY,ICOPY
#define EL_SPTIMEFR     10  // Time Frame Tolerance Enums
#define EL_SPDOEVENT    11  // Do Events for SetPoint
#define EL_CTLONOFF     12
#define EL_CTLSTPONOFF  13
#define EL_ADDDEV       14
#define EL_RNODES       15
#define EL_EDITDELDEVS  16
#define EL_RADIOID      17
#define EL_RF2USB       18

// Std Widget Handler for Title
#define WHTITLE       0xFFFA  // define same as in TGTWidgets.h
#define WHDEVNAME     0xDC0E
#define WHACCESS      0xDD00
#define WHSCALE       0xDD01
#define WHSPTSETBL    0xDD02

// EXACT COPY from TGTWidgets.h so LDevices won't need an include
// WNumVal DataTypes
#define TTYPEMSK  0b00011000  // Bits 4–3
#define TBYTE     0b00000000  // Byte             0bxxx0 0xxx
#define TUINT     0b00001000  // Unsigned integer 0bxxx0 1xxx
#define TSINT     0b00010000  // Signed integer   0bxxx1 0xxx

#define TBASEMSK  0b00100000  // Bit 5
#define THEX      0b00100000  // Hexadecimal      0bxx1x xxxx
#define TDEC      0b00000000  // Decimal          0bxx0x xxxx

#define TSETMSK   0b11000000  // Bits 7–6
#define TNOSET    0b00000000  // Not settable     0b00xx xxxx
#define TSET      0b01000000  // Settable         0b01xx xxxx
#define TSETPD    0b11000000  // Settable, per digit 0b11xx xxxx

///@defgroup DEVACCESS Device Access Permissions (via DevAttr)
///@{
#define DRO         0x00  ///< 0b0000 0000 Device Read Only
#define DRW         0x40  ///< 0b0100 0000 Device Read/Write
#define DRWSS       0x80  ///< 0b1000 0000 Device Read/Write with Secure Set
#define DNONE       0xC0  ///< 0b1100 0000 Local Device only; not stored in DITS
#define DACCESSMSK  0xC0  ///< Mask DevAttr for Access bits
///@}
///@defgroup DVARIOUS Device Various Flags (via DevAttr)
///@{
#define DVARBIT3    0x08  ///< 0b0000 1000 Various Implementers Choice
#define DVARBIT2    0x04  ///< 0b0000 0100 Various Implementers Choice
#define DVARBIT1    0x02  ///< 0b0000 0010 Various Implementers Choice
#define DVARBIT0    0x01  ///< 0b0000 0001 Various Implementers Choice
#define DVARIOUSMSK 0x0F  ///< Mask DevAttr for Various Flags
///@}
///@defgroup DVALSCALE Device Value Scaling (via DevAttr)
///@{
#define DSCALE1     0x00  ///< 0b0000 0000 Device Value No-Scaling
#define DSCALE10    0x10  ///< 0b0001 0000 Device Value  by 10
#define DSCALE100   0x20  ///< 0b0010 0000 Device value  by 100
#define DSCALE1000  0x30  ///< 0b0011 0000 Device value  by 1000
#define DSCALEMSK   0x30  ///< Mask DevAttr for Scaling bits
///@}
//----------- COMMENTED OUTSIDE DEFINES BELOW FOR REF ONLY --------------------//
  /*
  Variant	Initialization Flag	Notes
  Black Tab	    INITR_BLACKTAB	  Most common 1.8″ variant
  Green Tab	    INITR_GREENTAB	  Different pixel offsets
  Green Tab 2	  INITR_GREENTAB2	  Alternative green tab version
  Red Tab	      INITR_REDTAB	    RGB color order differences
  Mini 160×80	  INITR_MINI160x80	Smaller form factor display
  144 Green Tab	INITR_144GREENTAB	1.44″ square display (128×128)
  */
  
/* Defines in rf_dits.h
// Never change these top defines
#define BNONE     0xFF    ///< Byte NONE/UNSET
#define INONE     0xFFFF  ///< Integer NONE/UNSET
#define SECNETMAX 0x7F    ///< Max Number SecNet can be (code tied, cannot change)
#define PMDITSTOP 0xFE    ///< A sentinel value that marks the end of NDIT and DDIT records in PMEM.
#define THISNODE  0       ///< Just to make the code more readable.
#define VALNOTSET 0x8000  ///< Old Code in RxPacket ValSet I believe



*/