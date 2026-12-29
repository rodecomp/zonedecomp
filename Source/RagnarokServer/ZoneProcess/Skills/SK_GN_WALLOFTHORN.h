// SK_GN_WALLOFTHORN: a skill's type information (base build PDB; SkillTypeInfo3rd2_Genetic.cpp; the other inline functions are in
// SkillTypeBaseInfo).
#pragma once

#include "SkillTypeInfo2.h"

class SK_GN_WALLOFTHORN : public CSkillTypeInfo2
{
public:
	// --- gen52 additions ---
	struct InstallOffsetPos { int x; int y; };
	static InstallOffsetPos m_InstallOffsetPosTbl[16];
	// the tables' index is checked (names ours)
	// OFFSET: 0x004C843D
	// FUNCTION: fn_04778
	static int GetInstallOffsetPosX(const unsigned int in_Index) { return in_Index >= 16 ? 0 : m_InstallOffsetPosTbl[in_Index].x; }
	// OFFSET: 0x004C8455
	// FUNCTION: fn_04779
	static int GetInstallOffsetPosY(const unsigned int in_Index) { return in_Index >= 16 ? 0 : m_InstallOffsetPosTbl[in_Index].y; }
	// the place of an offset in the table, or -1 (ASB7 0x715e3b)
	// OFFSET: 0x00715E3B
	// FUNCTION: fn_19866
	static int GetInstallOffsetPosIndex(const int in_X, const int in_Y)
	{
		for (int i = 0; i < 16; ++i)
		{
			if (m_InstallOffsetPosTbl[i].x == in_X && m_InstallOffsetPosTbl[i].y == in_Y)
				return i;
		}
		return -1;
	}
	// --- end gen52 additions ---
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetLifeTM(int in_SKLevel) const;
	int GetObjHP(int in_SKLevel) const;
};
