// CCharSkill (CharSkill.cpp, base build PDB; no source): the skills every character type shares. Stateless: the base
// build's members take no `this`. The private members have the PDB's access (it is in their mangled names).
#pragma once
#include <map>
#include <vector>
#include "PosInfo.h"
#include "AegisChanges.h"

class CCharacter;
struct MSG_TYPE4_FIVEDWORD;
struct MSG_TYPE5_SIXDWORD;
struct SKILLATTACK_MSG;
struct STRUCT_SK_SPLASH;

// A cell of a splash area (the base build's PDB): its position and whether it needs a walkable cell
class CSplashCellPosInfo
{
public:
	CSplashCellPosInfo(const int in_X, const int in_Y, const bool in_bCheck) : m_x(in_X), m_y(in_Y), m_bCheck(in_bCheck) {}

	int m_x;
	int m_y;
	bool m_bCheck;
};

class CCharSkill
{
public:
	CCharSkill() {}
	int OperSkillToChar(CCharacter* in_cpSrc, CCharacter* in_cpTarget, int in_SKID, MSG_TYPE4_FIVEDWORD* in_pData);
	int OnGroundSkill(CCharacter* in_cpSrc, int in_TargetAID, int in_SKID, MSG_TYPE5_SIXDWORD* in_pData);
	int OnTouchedSkillObj(CCharacter* in_cpSrc, CCharacter* in_cpTarget, int in_SKID, MSG_TYPE4_FIVEDWORD* in_pData
		);
	int AttSkillToChar(CCharacter* in_cpSrc, CCharacter* in_cpTarget, int in_SKID, MSG_TYPE4_FIVEDWORD* in_pData,
		SKILLATTACK_MSG* in_pMsg);
	bool PreApplySkill(CCharacter*, CCharacter*, SKILLATTACK_MSG*, __int64);
	bool PostApplySkill(CCharacter*, CCharacter*, SKILLATTACK_MSG*, __int64);
	std::vector<CSplashCellPosInfo> GetSplashCells(unsigned long in_Kind, PosInfo in_From, PosInfo in_To, int in_Dist,
		int in_Range) const;
	int GetPlusATTPower_KN_BRANDISHSPEAR(int, int, int, int);
private:
	int UseSkill_ST_FULLSTRIP(CCharacter*, CCharacter*, MSG_TYPE4_FIVEDWORD*);
	int UseSkill_RG_CLOSECONFINE(CCharacter*, CCharacter*, MSG_TYPE4_FIVEDWORD*);
	int UseSkill_HP_ASSUMPTIO(CCharacter*, CCharacter*, MSG_TYPE4_FIVEDWORD*);
	int UseSkill_ASC_METEORASSAULT(CCharacter*, CCharacter*, MSG_TYPE4_FIVEDWORD*);
	int UseSkill_MER_SCAPEGOAT(CCharacter*, CCharacter*, MSG_TYPE4_FIVEDWORD*);
	int UseSkill_NPC_HELLPOWER(CCharacter*, CCharacter*, MSG_TYPE4_FIVEDWORD*);
	int UseSkill_NPC_WIDEHELLDIGNITY(CCharacter*, CCharacter*, MSG_TYPE4_FIVEDWORD*);
	int UseSkill_NPC_INVINCIBLE(CCharacter*, CCharacter*, MSG_TYPE4_FIVEDWORD*);
	int UseSkill_NPC_INVINCIBLEOFF(CCharacter*, CCharacter*, MSG_TYPE4_FIVEDWORD*);
	int UseSkill_GM_SANDMAN(CCharacter*, CCharacter*, MSG_TYPE4_FIVEDWORD*);
	int UseSkill_CASH_BLESSING(CCharacter*, CCharacter*, MSG_TYPE4_FIVEDWORD*);
	int UseSkill_CASH_INCAGI(CCharacter*, CCharacter*, MSG_TYPE4_FIVEDWORD*);
	int UseSkill_CASH_ASSUMPTIO(CCharacter*, CCharacter*, MSG_TYPE4_FIVEDWORD*);
	int UseSkill_NPC_ALLHEAL(CCharacter*, CCharacter*, MSG_TYPE4_FIVEDWORD*);
	int UseSkill_ASC_BREAKER(CCharacter*, CCharacter*, MSG_TYPE4_FIVEDWORD*, SKILLATTACK_MSG*);
	friend struct Asb7NpcSkills;  // NPCSkillAttackAsb7.inc
	int UseSkill_NPC_EARTHQUAKE_K(CCharacter*, MSG_TYPE4_FIVEDWORD*);  // names ours
	int TouchedSkill_NPC_EARTHQUAKE_K(CCharacter*, CCharacter*, MSG_TYPE4_FIVEDWORD*);
	int UseSkill_HW_NAPALMVULCAN(CCharacter*, CCharacter*, MSG_TYPE4_FIVEDWORD*, SKILLATTACK_MSG*);
	int UseSkill_SN_SHARPSHOOTING(CCharacter*, CCharacter*, MSG_TYPE4_FIVEDWORD*, SKILLATTACK_MSG*);
	int UseSkill_HW_GANBANTEIN(CCharacter*, MSG_TYPE5_SIXDWORD*);
	int UseSkill_SA_LANDPROTECTOR(CCharacter*, MSG_TYPE5_SIXDWORD*);
	int TouchedSkill_PF_SPIDERWEB(CCharacter*, CCharacter*, MSG_TYPE4_FIVEDWORD*);
	int TouchedSkill_NPC_EARTHQUAKE(CCharacter*, CCharacter*, MSG_TYPE4_FIVEDWORD*);
	int TouchedSkill_NPC_EVILLAND(CCharacter*, CCharacter*, MSG_TYPE4_FIVEDWORD*);
	bool PreApply_HW_NAPALMVULCAN(CCharacter*, CCharacter*, SKILLATTACK_MSG*, const int);
	bool PreApply_NPC_DRAGONFEAR(CCharacter*, CCharacter*, SKILLATTACK_MSG*);
	bool PreApply_NPC_EARTHQUAKE(CCharacter*, CCharacter*, SKILLATTACK_MSG*, const int);
	bool PreApply_SKILLTYPEINFO2(CCharacter*, CCharacter*, SKILLATTACK_MSG*);
	bool PreApply_NPC_WIDESIGHT(CCharacter*, CCharacter*, SKILLATTACK_MSG*);
	bool PreApply_NPC_EXPULSION(CCharacter*, CCharacter*, SKILLATTACK_MSG*);
	bool PreApply_NPC_SLOWCAST(CCharacter*, CCharacter*, SKILLATTACK_MSG*);
	bool PostApply_ASC_METEORASSAULT(CCharacter*, CCharacter*, SKILLATTACK_MSG*, const int);
	bool PostApply_HW_NAPALMVULCAN(CCharacter*, CCharacter*, SKILLATTACK_MSG*);
	bool PostApply_SKILLTYPEINFO2(CCharacter*, CCharacter*, SKILLATTACK_MSG*);
	int UseSkill_RG_STRIPWEAPON(CCharacter*, CCharacter*, MSG_TYPE4_FIVEDWORD*, bool);
	int UseSkill_RG_STRIPSHIELD(CCharacter*, CCharacter*, MSG_TYPE4_FIVEDWORD*, bool);
	int UseSkill_RG_STRIPARMOR(CCharacter*, CCharacter*, MSG_TYPE4_FIVEDWORD*, bool);
	int UseSkill_RG_STRIPHELM(CCharacter*, CCharacter*, MSG_TYPE4_FIVEDWORD*, bool);
	int UseSkill_PF_SPIDERWEB(CCharacter*, CCharacter*, MSG_TYPE5_SIXDWORD*);
	int UseSkill_NPC_EARTHQUAKE(CCharacter*, MSG_TYPE4_FIVEDWORD*);
	int UseSkill_SKILLTYPEINFO2(CCharacter*, CCharacter*, int, MSG_TYPE4_FIVEDWORD*, SKILLATTACK_MSG*);
	int UseSkill_SOUND(CCharacter*, int, MSG_TYPE4_FIVEDWORD*);
	int UseSkill_GROUND_SKILLTYPEINFO2(CCharacter* in_cpSrc, int in_SKID, int in_SKLevel, int in_X, int in_Y, int in_JobID);
	bool IsEnableStrip(CCharacter*, CCharacter*, int, int&);
	int ExecuteTargetSkill(CCharacter*, CCharacter*, int, MSG_TYPE4_FIVEDWORD*, SKILLATTACK_MSG*);
	int ExecuteSplashSkill(CCharacter*, CCharacter*, STRUCT_SK_SPLASH*, int, MSG_TYPE4_FIVEDWORD*, SKILLATTACK_MSG*);
	bool ParseSkillInfo(CCharacter*, std::map<unsigned long, struct STRUCT_SK*>&, CCharacter*,
		SKILLATTACK_MSG*, bool);
	void BroadcastSkillEffect(CCharacter*, unsigned short, unsigned long, int);
	void BroadcastSkillEffect(CCharacter*, unsigned short, unsigned long, unsigned long, AEGIS_USESKILL_LEVEL, bool);
	void PreApply_NPC_STONESKIN(CCharacter* in_cpTarget, const int in_Level);  // 0x47545d
	void PreApply_NPC_ANTIMAGIC(CCharacter* in_cpTarget, const int in_Level);  // 0x4753ab
	bool SetEffective_SKILLTYPEINFO2(CCharacter*, int, int, int);
};

__declspec(noinline) CCharSkill* GetCharSkill();  // the base build keeps an out-of-line copy
