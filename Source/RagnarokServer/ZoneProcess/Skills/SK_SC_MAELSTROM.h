// SK_SC_MAELSTROM: a skill's type information (base build PDB; inline functions from its copies in SkillTypeBaseInfo, generated
#pragma once

#include "SkillTypeInfo2.h"

class CSkill;

class SK_SC_MAELSTROM : public CSkillTypeInfo2
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetLifeTime(int in_SKLevel) const;
	virtual std::pair<bool, int> IsSpellConditionGratify2nd(CCharacter* ch, CCharacter* target, const int level,
		const int par) const;  // ASB6 0x5e9a3a
	static bool Suction(CSkill* const in_cpSkill, const unsigned long in_AID, const unsigned int in_SKGroupUniqueID,
		const int in_SKID, const int in_SKLevel);
};
