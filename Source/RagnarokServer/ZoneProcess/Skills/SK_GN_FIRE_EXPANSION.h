// SK_GN_FIRE_EXPANSION: a skill's type information (base build PDB; SkillTypeInfo3rd2_Genetic.cpp; the other inline functions are in
// SkillTypeBaseInfo).
#pragma once

#include "SkillTypeInfo2.h"

class SK_GN_FIRE_EXPANSION : public CSkillTypeInfo2
{
private:
	struct NEEDITEM { int itemID; int count; };
	static NEEDITEM m_NeedItem[5];
public:
	static __forceinline int NeedItemID(int level) { return (unsigned int)level <= 5 ? m_NeedItem[level - 1].itemID : 0; }
	static __forceinline int NeedItemCount(int level) { return (unsigned int)level <= 5 ? m_NeedItem[level - 1].count : 0; }
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};
