// SK_SA_AUTOSPELL: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include <vector>

#include "Skills/SK_SAGE.h"

class SK_SA_AUTOSPELL : public SK_SAGE
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13947
	virtual short GetSPCost(short level)
	{
		return 0x23;
	}
	// FOLDED: fn_02947
	virtual short GetPreDelayTime(short level)
	{
		return 3000;
	}
	// the names are ours
	static std::vector<int> GetAllSkills();  // 0x659604
	static int GetSkillCount(int level);  // 0x65976c
	std::vector<int> GetSkillList(int level);  // 0x6596d7
	bool IsListedSkill(int SKID);  // 0x65b8f5
};
