// SK_TK_MISSION: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include <vector>
#include "Skills/SK_TAEKWON.h"

class SK_TK_MISSION : public SK_TAEKWON
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
	// FOLDED: fn_02905
	virtual short GetSPCost(short level)
	{
		return 10;
	}
	// FOLDED: fn_02907
	virtual short GetPreDelayTime(short level)
	{
		return 1000;
	}
	std::vector<int> m_unknownE8;  // elements of 4 bytes; made at 0x6151d0, freed at 0x616b8e, no reader in the program
};
