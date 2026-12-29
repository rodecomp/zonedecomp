// SK_WL_READING_SB: a Warlock skill's type information (base build PDB; SkillTypeInfo3rd1_Warlock.obj makes the functions declared
// here, the rest of the class comes with its other units).
#pragma once

#include "SkillTypeInfo2.h"
#include <map>

class SK_WL_READING_SB : public CSkillTypeInfo2
{
	virtual int OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4);
public:
	const std::map<int, int>& GetSpellBookList() const { return m_SpellBooks; }
	bool GetSKIDandPOINT(int in_Key, int& out_SKID, int& out_Point) const;
private:
	std::map<int, int> m_SpellBooks;  // +0xfc
public:
	SK_WL_READING_SB();
};
