// CSkillTypeBaseInfo (SkillTypeBaseInfo.obj, base build PDB): the skill types by name and by skill ID; CSkillTypeInfoMgr's
// base. Members at their offsets in the base build's code (the one instance is g_skillTypeInfoMgr).
#pragma once

#include <map>
#include <string>

class CSkillTypeInfo;

class CSkillTypeBaseInfo
{
public:
	CSkillTypeBaseInfo();
	virtual ~CSkillTypeBaseInfo();
	void SetSKTyepBase();
	void BeginSetSKType();  // name ours; empty in the program, too (called at 0x61c1e8)
	void InitGDSkill();
	void InitHomunSkill();
	void InitMercenarySkill();
	void InitElementalSkill();
	int SaveToFile(const char* fileName);
	void AddSkillType(CSkillTypeInfo* skill);
protected:

	std::map<std::string, unsigned short> m_skillNameMap;  // +0x4
	std::map<unsigned short, CSkillTypeInfo*> m_skillMap;  // +0x14, head at +0x18
};
