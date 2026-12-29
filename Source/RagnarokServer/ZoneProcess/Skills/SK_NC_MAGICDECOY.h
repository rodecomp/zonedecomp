// SK_NC_MAGICDECOY: a skill's type information (base build PDB; SkillTypeInfo3rd1_Mechanic.cpp; the other inline functions are in
// SkillTypeBaseInfo).
#pragma once

#include "Skills/SK_NC_FAW.h"

class SK_NC_MAGICDECOY : public SK_NC_FAW
{
public:
	struct tagMappingData
	{
		int value;
		int job;
	};
	static const tagMappingData m_MappingDataTbl[4];
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	bool IsExistConditionItem(CPC* in_cpPC) const;
	bool ConsumeItem(CPC* in_cpPC, bool in_bConsume, int in_ITID) const;
	int GetMonsterJob(int in_Value) const;
	int GetLifeTM(int in_SKLevel) const;
	int GetPlusMATKamount(int in_SKLevel) const;
};
