// SK_MH_OVERED_BOOST: a homunculus skill's type information (base build PDB; HomunSKTypeInfo.obj).
#pragma once

#include "SkillTypeInfo2.h"

class SK_MH_OVERED_BOOST : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4);
	int GetFleeValue(int in_SKLevel) const;
	int GetASPDValue(int in_SKLevel) const;
	int GetDelayTime(int in_SKLevel) const;
};
