// SK_WM_RANDOMIZESPELL: a skill's type information (base build PDB; inline functions from its copies in SkillTypeBaseInfo, generated
#pragma once

#include "SkillTypeInfo2.h"

class CMapRes;

class SK_WM_RANDOMIZESPELL : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	int GetRandomSKID(void) const;
	// ASB6 0x5ee1c5: a spell that the map lets this type of object use (0: none)
	int GetRandomSKID(CMapRes* in_cpMapRes, int in_ObjectType) const;
	int GetRandomSKspellLevel(int in_SKLevel) const;
};
