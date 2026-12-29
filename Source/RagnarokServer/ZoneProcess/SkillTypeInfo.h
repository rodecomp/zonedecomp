// CSkillTypeInfo: what a skill is (its ID, type, ranges, delays) and how it answers the messages of its use. Layout,
// virtual functions and declarations from the base build's PDB (skilltypeinfo.h); the inline functions' bodies from
// the base build's copies (SkillTypeBaseInfo.obj keeps them). Each derived skill class has its own header in Skills/.
#pragma once

#include "AegisBuilds.h"
#include <utility>
#include "MSGpar.h"
#include "../../common/JobNames.h"

class CCharacter;

class CSkillTypeInfo
{
public:
	// --- pkt35 additions ---
	friend class CNPCSkill;  // ours: OnUseSkill reads m_type
	friend class CPCPacketHandler;  // reads m_type and m_pattern
	// --- end pkt35 additions ---
	CSkillTypeInfo();
	virtual ~CSkillTypeInfo() {}

	virtual void Init() = 0;
	void SetName(const char* name);
	// OFFSET: 0x0061C198
	// FUNCTION: fn_14150
	void SetSKID(unsigned short SKID) { m_SKID = SKID; }
	void SetType(int type);  // 0x658ec7: not inline, the Init functions call it
	void SetFlag(unsigned long flag) { m_flag = flag; }
	void AddFlag(unsigned long flag);  // 0x658e18, name ours; SkillSpecialLuaAsb7.inc
	void SetReferSKRNG(unsigned short SKID) { m_referSKRNG = SKID; }
	void SetPattern(int pattern) { m_pattern = pattern; }
	// OFFSET: 0x00650A6F
	// FUNCTION: fn_14155
	char* GetName() { return m_name; }
	unsigned short GetSKID() { return m_SKID; }
	int GetType() { return m_type; }
	int GetPattern() { return m_pattern; }
	// OFFSET: 0x00616F07
	// FUNCTION: fn_13882
	virtual int GetGNDRange(short level) { return m_GNDRange; }
	unsigned long GetFlag() { return m_flag; }
	unsigned short GetReferSKRNG() { return m_referSKRNG; }
	int IsEventSkill() { return m_isEventSkill; }
	void SetEventSkill(int flag) { m_isEventSkill = flag; }
	// OFFSET: 0x0067A614
	// FUNCTION: fn_15878
	bool IsNextLevelUpgradable(short level, char job)
	{
		if (m_isEventSkill)
			return false;
		return level < this->GetMaxLevel();
	}
	// OFFSET: 0x00429E8D
	// FUNCTION: fn_01346
	virtual short GetMaxLevel() { return 0; }
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	// FOLDED: fn_00180
	virtual short GetSPCost(short level) { return 0; }
	virtual int IsAvailableJob(short job);
	// OFFSET: 0x00616E6B
	// FUNCTION: fn_13866
	virtual short GetAttackRange(int level) { return m_attackRange; }
	// FOLDED: fn_00180
	virtual short GetPreDelayTime(short level) { return 0; }
	// FOLDED: fn_00180
	virtual short GetPostDelayTM(short level) { return 0; }
	virtual unsigned long GetProperty();
	virtual void SetProperty(unsigned long property);
	int IsPossibleDispel() { return m_dispel; }
	void SetAvailableJobLevel(int joblevel, int joblevel_ValidJob)
	{
		m_joblevel_ValidJob = joblevel_ValidJob;
		m_joblevel = joblevel;
	}
	int GetAvailableJobLevel() { return m_joblevel; }
	int GetAvailableJobLevel_ValidJob() { return m_joblevel_ValidJob; }
	// OFFSET: 0x004A6A09
	// FUNCTION: fn_04487
	int IsKeptByCancel()  // 0x4a6a09, name ours: a cancel without force leaves this skill's casting
	{
		if (m_flag & 1)
			return 1;
		return m_dispel;
	}
	// slot 12 (0x61c0d9): the skill script's SKFLAG_EF_WARNING_PLANE (0x800): the clients show where it will strike while
	// it is cast. The name is ours.
	// OFFSET: 0x0061C0D9
	// FUNCTION: fn_14146
	virtual bool IsWarningPlane() { return (m_flag >> 11 & 1) != 0; }
	// OFFSET: 0x0057147D
	// FUNCTION: fn_07692
	virtual short GetVersion() { return 1; }
	virtual bool IsEnableIgnoreMagicImmune(int skLevel);
	int GetSinglePostDelay(short level) { return m_singlePostDelay[level - 1]; }
	int GetGlobalPostDelay(short level) { return m_globalPostDelay[level - 1]; }
	void SetSinglePostDelay(short level, int delay) { m_singlePostDelay[level - 1] = delay; }
	void SetGlobalPostDelay(short level, int delay) { m_globalPostDelay[level - 1] = delay; }
	void SetCastFixedDelay(short level, int delay) { m_castFixedDelay[level - 1] = delay; }
	int GetCastFixedDelay(short level) { return m_castFixedDelay[level - 1]; }
	void SetCastStatDelay(short level, int delay) { m_castStatDelay[level - 1] = delay; }
	int GetCastStatDelay(short level) { return m_castStatDelay[level - 1]; }
	// OFFSET: 0x004666F4
	// FUNCTION: fn_02963
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
	{
		return 1;
	}
	// OFFSET: 0x0061C0F3
	// FUNCTION: fn_14148
	virtual std::pair<bool, int> IsSpellConditionGratify2nd(CCharacter* ch, CCharacter* target, const int level,
		const int par) const
	{
		int result = 10;
		if (!this->IsSpellConditionGratify(ch, target, level, result))
			return std::pair<bool, int>(false, result);
		return std::pair<bool, int>(true, 0);
	}

protected:
	int m_singlePostDelay[10];  // +0x4
	int m_globalPostDelay[10];  // +0x2c
	int m_castFixedDelay[10];  // +0x54
	int m_castStatDelay[10];  // +0x7c
	unsigned long m_property;  // +0xa4
	unsigned long m_flag;  // +0xa8
	unsigned short m_SKID;  // +0xac
	unsigned short m_referSKRNG;  // +0xae
	int m_pattern;  // +0xb0
	int m_isEventSkill;  // +0xb4
	int m_type;  // +0xb8
	short m_attackRange;  // +0xbc
	char m_name[24];  // +0xbe
	int m_dispel;  // +0xd8
	int m_joblevel;  // +0xdc
	int m_joblevel_ValidJob;  // +0xe0
	int m_GNDRange;  // +0xe4
};
