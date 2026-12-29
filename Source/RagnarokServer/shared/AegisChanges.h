// The changes between the zones' sources that have a name, and what decides them. A zone's build gives its
// source's date as AEGIS_SOURCE_DATE (yyyymmdd); without one it is the 2013 zone's.
#pragma once

// By the compiler: Visual C++ 6.0 has no sprintf_s and its like, and no __declspec(noinline)
#if _MSC_VER >= 1400
#define AEGIS_NOINLINE __declspec(noinline)
#else
#define AEGIS_NOINLINE
#define _WINSOCKAPI_  // windows.h leaves winsock.h out: with this compiler it clashes with a later winsock2.h
#define SQLLEN SQLINTEGER  // its ODBC headers are older than these two
#define SQLULEN SQLUINTEGER
#define memcpy_s(to, size, from, count) memcpy(to, from, count)
#define strcpy_s(to, size, from) strcpy(to, from)
#define strncpy_s(to, size, from, count) strncpy(to, from, count)
#endif

// A source file's name in a log call: the compiler was given it with its folder in ASB5.5's build
#define AEGIS_FILE(in_Name) in_Name

// By the date of the source; the day a change came is known only where Gravity wrote it down
// in functions with 2005's text: what they got between 2005 and ASB5.5's date

// ASB7's highest levels: Gravity's own (185 for the third jobs), or 200 when the build defines AEGIS_LEVEL_200. The setting
// The experience, HP, SP and status point tables come from the database and the script files: 200 needs rows for it there.
#ifdef AEGIS_LEVEL_200
#define AEGIS_LEVEL7(in_Own, in_Level200) in_Level200
#else
#define AEGIS_LEVEL7(in_Own, in_Level200) in_Own
#endif

// Types that ASB7 has wider. The names are ours; 2005's compiler gets them as macros, since three more type names change
// its code for a function (CAgitMapRes::TimerProc).
// ITEMID: an item number (ITID), a signed 4 bytes in ASB7 (__GR_CHANGE_ITEMID_TYPE_VALUES_SHORT_TO_INT).
// PARAMVALUE: a character's parameter value (UpdateParameterValue, the parameter packets) and experience, 8 bytes in ASB7.
// LEFTDAMAGE: the damage of the left hand's weapon, 4 bytes in ASB7 (0x57d238, 0x57d426, 0x57c519).
// AEGIS_USESKILL_LEVEL: the level or healed amount in the skill notice, 4 bytes in ASB7's packet 0x9cb (0x55687f, 0x49076b).
typedef int ITEMID;
typedef __int64 PARAMVALUE;
typedef int LEFTDAMAGE;
typedef int AEGIS_USESKILL_LEVEL;

// Who sees someone go away: a wider circle than the other packets' in ASB7 (0x686166's third argument)

// What Skill3rd::Delete deletes: ASB7 can leave the time until the skill can be used again (0x484da9).

// The first two arguments of CSpecialItemMgr::SendMsg: the item comes before the message (ASB5.5 0x568f20, the 2013
// zone's PDB, ASB7 0x7254a8).
