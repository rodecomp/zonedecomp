// The Warlock's spell book states' parent (EStateTypeInfo3rd1_blreo.cpp, base build PDB).
// EStateTypeInfoMgr.obj makes them.
#pragma once

#include <string>
#include <vector>
#include "EStateTypeInfo.h"

class ESTATE_SPELLBOOK : public ESTATE
{
public:
	static void GetCurPreservationSK(CActor* in_cpActor, int& out_EfstID, int& out_SPAmount);
	static void ResetAllPreservationSK(CActor* in_cpActor);
	static int GetRandomPreservationSKEfstID(CActor* in_cpActor);
	// OFFSET: 0x005C34B6
	// FUNCTION: fn_10491
	ESTATE_SPELLBOOK(int in_EfstID, std::string in_Name) : ESTATE(in_EfstID, in_Name) { m_EFSTs.push_back(in_EfstID); }
	virtual ~ESTATE_SPELLBOOK() {}
	static std::vector<int> m_EFSTs;  // every spell book state (the constructor adds its own)
};
