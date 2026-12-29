// CSkillTypeInfo2: a skill whose data (levels, costs, delays, ranges) comes from the skill script by token type, kept
// in m_infoMap. Layout and declarations from the base build's PDB (skilltypeinfo2.h); the inline functions' bodies
// from the base build's copies (SkillTypeBaseInfo.obj).
#pragma once

#include <map>
#include "SkillTypeInfo.h"
#include "AegisBuilds.h"
#include "SkillTableAsb7.h"


// AEGIS_SKVALUE: a skill level's number from a table of the skill script. ASB7 (0x71b85d) gives 0 and a log line
// outside the table's ten levels; the older zones read what lies there.
#define AEGIS_SKVALUE(table, index) (table)->value.GetValue(index)

class CSkillTypeInfo2 : public CSkillTypeInfo
{
public:
	// OFFSET: 0x0071B755
	// FUNCTION: fn_19966
	CSkillTypeInfo2(std::string in_Name = "Unknown") : m_skillName(in_Name), m_maxLevel(0) {}  // 0x71b755
	virtual ~CSkillTypeInfo2();
	// OFFSET: 0x0040FCA3
	// FUNCTION: fn_00591
	virtual void Init() {}
	// OFFSET: 0x00616F22
	// FUNCTION: fn_13886
	virtual short GetMaxLevel() { return m_maxLevel; }
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	virtual short GetAttackRange(int level);
	// OFFSET: 0x00616F2E
	// FUNCTION: fn_13888
	virtual short GetVersion() { return 2; }
	virtual short GetSPCost(short level);
	virtual short GetPreDelayTime(short level);
	virtual short GetPostDelayTM(short level);
	void SetMaxLevel(int level) { m_maxLevel = level; }
	int GetHitPercent(int level);
	int GetATKPercent(int level) const;
	std::string GetSkillName() const;  // 0x71b34d, name ours
	int GetIntValue(int type, int level) const;  // 0x71bec8, name ours
	int GetData(int type, int level) const;  // 0x71bc8a
	bool AddInfo(const int in_Type, STRUCT_SK* const in_pInfo);  // 0x71b9f4: not when it has the type
	bool SetInfo(const int in_Type, const STRUCT_SK_INTVALUE& in_Info);  // 0x71c537: replaces
	bool SetInfo(const int in_Type, const STRUCT_SK_STRINGVALUE& in_Info);  // 0x71c5fe
	STRUCT_SK* FindInfo(const unsigned long in_Type) const;  // 0x71c40f: NULL without a line in the log
	int GetSplashRange(int level);
	void GetSplashRange(int level, int& x, int& y);
	STRUCT_SK* GetInfo(unsigned long tokenType) const;

	friend class CSkillScriptHandler;

protected:
	std::string m_skillName;  // +0xe8: "Unknown" for all, only for the log
	unsigned char m_maxLevel;  // +0x100
	std::map<unsigned long, STRUCT_SK*> m_infoMap;  // +0x104
};
