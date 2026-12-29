// CSkillTypeInfoMgr (SkillTypeInfoMgr.cpp; layout and member names from the base build's PDB): the skill types (by
// name and by skill ID, from CSkillTypeBaseInfo), the skill trees of the jobs, the guild, the homunculi and the
// mercenaries, and the skill delay tables. The one instance is g_skillTypeInfoMgr, so LTCG passes no `this` to it.
#pragma once
#include "AegisBuilds.h"
#include "../shared/FuncResult.h"

#include <map>
#include "SkillTypeBaseInfo.h"
#include "MSGpar.h"

class CSkillTypeInfo;
class CCharacter;

class CSkillTypeInfoMgr : public CSkillTypeBaseInfo
{
public:
	struct SKID_CLEVEL
	{
		unsigned short SKID;
		short cLevel;
	};
	CSkillTypeInfoMgr();
	virtual ~CSkillTypeInfoMgr();
	void Init();
	void Reset();
	unsigned short GetSKID(const char* name) const;
	void LoadSKInfoFromDB();
	int SendMsg(CCharacter* sender, int SKID, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	CSkillTypeInfo* SearchSkillTypeInfo(unsigned short SKID) const;
	short GetSkillSPCost(unsigned short SKID, short level);
	char* GetSkillName(unsigned short SKID);
	bool IsNextLevelUpgradable(unsigned short SKID, short level, short job);
	int GetSkillPattern(unsigned short SKID);
	int GetSKClass(int SKID) const;
	void AddSkill(CCharacter* ch, short job);
	void AddSkill_Homun(CCharacter* ch, short job);
	int GetType(unsigned short SKID);
	short GetAttackRange(unsigned short SKID, int level);
	int GetProperty(unsigned short SKID);
	int IsAvailableJob(short job, unsigned short SKID);
	int IsConditionalSkill(short job, unsigned short SKID);
	int IsConditionSkill_HO(short job, unsigned short SKID);
	int IsGuildSkill(int SKID);
	std::map<unsigned short, int>* GetLowerSkillTreeInfo(short job, unsigned short SKID);
	void InheritFirstJobSkill(short job, short firstJob);
	void InheritPreJobSkill_HO(short job, short preJob);
	std::map<unsigned short, std::map<unsigned short, int> >* GetAllAvailableSkill(short job);
	int IsSkillCategory(unsigned short SKID, int category);
	unsigned long GetFlag(unsigned short SKID);
	bool InitSkillScript();
	void LoadSkillDelay(const char* fileName, void (CSkillTypeInfo::*setDelay)(short level, int delay));
	int GetSkillSinglePostDelay(unsigned short SKID, int level);
	int GetSkillGlobalPostDelay(unsigned short SKID, int level);
	bool GetSkillTypeInfo2_SkillData(unsigned short SKID, unsigned long infoType, short level, int& value);
	bool IsThirdSkill(int in_SKID) const;    // 0x67a435
	bool IsFourthSkill(int in_SKID) const;   // 0x67a48b, name ours: the skills after the third jobs' (none is in this zone's skill table)
	bool IsWarlockSkill(int in_SKID) const;  // 0x67aa91
	bool IsSpellConditionSkill(int in_SKID) const;
private:
	FUNC_RESULT LoadSkillTree(const char* fileName);  // 0x67b70e
	int LoadGDSkillTree();
	int LoadSKTree_Homun(const char* fileName);
	int LoadSKTree_Merce(const char* fileName);
public:
	int GetCLevel_SKTreeHomun(short job, unsigned short SKID);
private:

	std::map<short, std::map<unsigned short, std::map<unsigned short, int> > > m_skillTreeInfo;  // +0x24
	std::map<unsigned short, std::map<unsigned short, int> > m_GDSkillTreeInfo;  // +0x34
	std::map<short, std::map<unsigned short, std::map<unsigned short, int> > > m_SKTree_Homun;  // +0x44
	std::map<short, std::map<unsigned short, int> > m_SKTree_Merce;  // +0x54
	std::multimap<short, SKID_CLEVEL> m_SKTree_Homun_ByCLevel;  // +0x64
};

std::map<int, int> GetSkillCategoryTbl();

extern CSkillTypeInfoMgr g_skillTypeInfoMgr;

// Name inferred (InstanceCMapResMgr's pattern): ASB6's code passes `this` to this class's functions at every call, which LTCG
// does once one call goes through such an accessor; the base build has none and passes nothing.
inline CSkillTypeInfoMgr* InstanceCSkillTypeInfoMgr() { return &g_skillTypeInfoMgr; }
