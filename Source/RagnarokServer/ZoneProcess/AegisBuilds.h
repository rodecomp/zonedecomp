// Use flags for the later builds: the base build (twRO 2013-04-23) has none of them defined. A bundle flag
#pragma once

#include "../shared/AegisChanges.h"  // the types ITEMID, PARAMVALUE and LEFTDAMAGE

// ASB6 (ASB6 Beta 2/6 zone, linked 2016-03-29): the class layouts measured from its numbers_only functions.

// Version 5 needs the 32-bit wear state in the item classes.
// Its equipment code asks the map for the ineffective items.

// The storages' number and name are members of the ASB6 layout.

// The source line a log call names: the base build's and ASB6's (each number is the one in that build's exe).
// values that ASB7 keeps in a factor variable and the older builds in an array of ints (FactorVAR.h)
// a player's resistance to handicap state in_Ind (from 0; the variable counts from 1), the index a neighbour is found by

// CPC's hotkeys and whether they changed: ASB7 has them beside CharacterInfo

// the item pools of a player: a member of the inventory manager (ASB7's are for all players, CRecycleARItemMgr)

// A skill's table of ten numbers by level from the skill script (CSkillTypeInfo2::GetInfo): plain numbers up to ASB6, an
// object in ASB7 (SkillTableAsb7.h).

// What SplashAttack gets by pointer: ASB7 always hands it the three values (0x474977, 0x4bb86c, 0x4c07e5, 0x4c8dcd), as
// MSG_TYPE1_TWODWORD has two 64-bit ones there.

// the account of the player who called a monster: CNPCSkill has it, in ASB7 CNpcMob (asked by a virtual function)

// where ASB5.5's is known too

// A character message written as a number in the source: ASB5.5's numbers are other ones (ZoneEnums.h), so it takes the name
#define AEGIS_CM(in_Number, in_Name) in_Name
// a parameter or an argument that ASB7's functions don't have; AEGIS_AND_NOT7 with the comma before it (VC6 knows no `...`)
#define AEGIS_NOT7(in_Text)
#define AEGIS_AND_NOT7(in_Text)
#define AEGIS_ONLY7(in_Text) in_Text  // the other way round
#define AEGIS_F7(in_Num) in_Num##f  // ASB7 counts these in float
// What CCharSkill's PreApplySkill and PostApplySkill get of the skill's data: a pointer to it, in ASB7 the third value itself
// (0x55d541, 0x5276c7) or nothing (0x474b08, 0x55cdb3).
// SetEffective_SKILLTYPEINFO2's last two: ASB7 has the effect before the level
// an amount or a pointer that ASB7's messages and functions carry in 64 bits
// a pooled ODBC session's name: ASB7 has them as pointers (NODBCSession.h)
// the state machine's inputs, which are the command queue's numbers too: ASB7 has five more before the 34th (0x4859a4, 0x536f..), so
// from there on its numbers are five higher
#define AEGIS_INPUT(in_No) (in_No + 5)
// a place in the state machine's table: ASB7 has no walking NPCs, eight rows less (0x5380a1)
#define AEGIS_FSM_ROW(in_No) in_No - 8
// NotifyUseSkill's level: an int in ASB7, which doesn't cut it down (0x4d6ff1)
// a skill's kind, set in its Init: ASB7 by CSkillTypeInfo::SetType, which isn't inline there (0x658ec7)
// a place on the map as a ground skill's message gets it: two numbers, 64 bits each in ASB7 (0x46690a, 0x469a4d, 0x46e430)
#define AEGIS_POSINT __int64

// a parameter's value into a variable: ASB7 has GetParameterValue64, which returns it (slot 0x4c); used where its program calls that
// a new item object: ASB7 clears it first (0x6fa450 ..)
// the messages' extra parameter as an int
// The order of some functions' arguments. ASB7's calls show it, and the 2013 zone's PDB has the parameters in the same
// order; ASB6 lies between them. ASB5.5 and 2005 keep the order their sources were written with.
// GetMagicAttackModifiedPower 0x57b33a, 0x5777b1: the percent, the hit's percent, the skill, the magic power
// GetNormalAttackPower's last two arguments: ASB7 has the property first and then whether the attack is a ranged one
// (0x57bfe7, 0x4bd1a8), the others a 0 and the property
// GetPlusPropertyDamageWithBlackSmithWeapon: the power, the flags and the property (the 2013 zone's PDB, ASB7 0x57e2da)
// a log call's line in ASB7's source
#define BATTLEITEMKEY int  // CPCBattle's timed tables compare their keys with a sign (0x4e90c9, 0x4e8862); name ours
// two more words that a death hands on to DropItem, which does not read them (0x541f5d, 0x55fb48, 0x5607d7 ret 0xc)
// the package items' singleton: ASB7 has two classes on CNeoPackageItem, the real one and the GM's test
// CPCBattle's m_pushSkillList: two ints in ASB7 too, whose MSG_TYPE1_TWODWORD is 64 bits wide
// the same for ASB7's numbers alone, and 2005's own

// a message's value, 64-bit in ASB7's messages, that its program reads as an int
// a state of another character: ASB7 asks the character itself, its GetParameterValue no longer answers 92 (0x489aa1)

// Whether the account is in the list `in_Type` of the zone's script table. ASB7 asks with the account's number too, so that
// one without a number is in none (0x4741b0; 70 callers); the earlier builds look the name up themselves.

// Literal offsets into the character classes, given as the base build has them: ASB6's measured shifts.
// Only for places where the source has no member to name; the base build's value is the argument itself.
// CCharacter, its factor variables and all of CSkill and CItem; CActor's part of CPC and CNPC
// a slot of CCharacter's virtual table, for the calls by slot: ASB7 has new slots at 0x8, 0x18 to 0x24, 0x2c and 0x4c.
// UpdateParameterValue (0x34) takes 64 bits there and needs a real call.

// SetEffective's last parameter in ASB6: the effect is only being restored, so the client gets ZC_EFST_SET_ENTER.
// AEGIS_EFST_ENTER_ARG passes it (nothing in the base build). ASB7 has one more: the effect's whole time for the client's
// clock, -1: the time given; only the players' saved effects pass it (AEGIS_EFST_ENTER_TOTAL_ARG).
#define AEGIS_EFST_ENTER_ARG(in_Value) , in_Value, -1
#define AEGIS_EFST_ENTER_TOTAL_ARG(in_Value, in_Total) , in_Value, in_Total

// The type of an equipment position (a mask of wear locations): ASB6 has positions above 0xffff (the shadow items).
typedef unsigned long WEARLOCATION;

// ASB5.5: AEGIS_ASB55, one flag, since the zone is
// older than the base in every unit. Its class definitions come from the PDB of the same program half a year later
// (2010-12-21), checked against ASB5.5's own bytes; `// hand` marks what ASB5.5 itself has otherwise. Members keep our
// names where the base has them too. Compile it with VS2008 and ASB5.5's options (AEGIS_COMPILER=vs2008).

// An inventory's entry: ASB7 counts an item's users (CARItemPtr, CRecycleARItemMgr.h), the others keep the pointer
