// MSGpar::CVar: a message's extra parameter, passed by value (base build PDB: a 4-byte union, a constructor, a copy
// constructor and a destructor; the destructor is empty, 1 byte). Partial: what the units with source use; its unit
// has no source. CCharacter's messages and COMMAND_QUEUE carry it (Character.h). The copy constructor is inline (the
// base build has no copy of it): with it, callers construct a `CVar()` argument in place in its outgoing slot, as the
// base build's do.
#pragma once
#include <string.h>

#include <string>

// ASB7: a number, 0 for none (`push 0` at every call that gives none, no temporary: 0x655e38), of data kept by
// NDataTransferMgr. The functions are in MSGparAsb7.cpp, their names and the structs' ours.
namespace MSGpar
{
	typedef unsigned int CVar;
	struct tagINTS { int first; int second; };
	struct tagCHARS { char first; char second; };
	// they have a constructor: a caller gives the place for the result (0x424242, 0x424335)
	struct INTS : public tagINTS { INTS(const tagINTS in_Value) : tagINTS(in_Value) {} };
	struct CHARS : public tagCHARS { CHARS(const tagCHARS in_Value) : tagCHARS(in_Value) {} };

	std::string GetStr(const CVar in_Var);  // 0x4241f0
	INTS GetInts(const CVar in_Var);  // 0x424242
	int GetInt(const CVar in_Var);  // 0x4242a9
	bool GetBool(const CVar in_Var);  // 0x4242ef
	// one for each member there, all folded into the one above (0x4b30c0: five calls the compiler could not join)
	bool IsRG_STRIPWEAPON_BlockClientNotify(const CVar in_Var);
	bool IsRG_STRIPSHIELD_BlockClientNotify(const CVar in_Var);
	bool IsRG_STRIPARMOR_BlockClientNotify(const CVar in_Var);
	bool IsRG_STRIPHELM_BlockClientNotify(const CVar in_Var);
	bool IsSC_STRIPACCESSARY_BlockClientNotify(const CVar in_Var);
	CHARS GetChars(const CVar in_Var);  // 0x424335
	CVar PutStr(const char* const in_cpStr);  // 0x42438b
	CVar PutInts(const int in_First, const int in_Second);  // 0x4243af
	CVar PutInt(const int in_Value);  // 0x4243d5
	CVar PutBool(const bool in_Value);  // 0x4243f3
	CVar PutChars(const char in_First, const char in_Second);  // 0x424411

	bool IsNotifySkillAck(int, CVar);  // 0x4b3064
}
