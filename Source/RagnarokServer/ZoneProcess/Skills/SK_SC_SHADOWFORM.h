// SK_SC_SHADOWFORM: a skill's type information (base build PDB; inline functions from its copies in SkillTypeBaseInfo, generated
#pragma once

#include "SkillTypeInfo2.h"

class SK_SC_SHADOWFORM : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetReduceSPamount(int in_SKLevel) const;
	int GetLifeTM(int in_SKLevel) const;
	int GetRelayDMGCnt(int in_SKLevel) const;
};
