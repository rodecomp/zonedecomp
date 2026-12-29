#pragma once

#include <vector>
#include "SkillTypeInfo2.h"

class CPC;

class SK_SC_AUTOSHADOWSPELL : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	std::vector<int> GetImitationSKlist(CPC*) const;
	bool IsAllowSkill(CPC*, unsigned short) const;
	int GetLifeTM(int) const;
	int GetAutoSpellMiliPercent(int) const;
	int GetAutoSpellLevel(int, int) const;
	bool LoadAllowSkillListFile();  // SkillTypeInfo3rd2_ShadowChaser.cpp
private:
	std::vector<int> m_list;  // +0xfc (element type unknown: a pointer-sized type)
};
