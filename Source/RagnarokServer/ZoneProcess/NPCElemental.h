// CNpcElemental (NPCElemental.cpp, base build PDB): the elemental a sorcerer summons, a CNpcMob (0x878 bytes) that
// works for its owner (the PC at m_myParentAID): its HP and SP, the enemies that hit it and its elemental skills.
#pragma once
#include "NpcMob.h"
#include <vector>
#include "AsyncDBWork/ElementalStuff.h"
#include "AsyncDBWork/Effect3rd.h"
#include "ENEMY_INFO.h"
#include "MSG_TYPE.h"

class CPC;

struct MSG_TYPE_SKILLDATA;

class CNpcElemental : public CNpcMob
{
public:
	virtual void OnThirdJobSkillAttackToCharacter(unsigned short in_SKID, int in_Par2, MSG_TYPE_SKILLDATA* in_pData,
		MSGpar::CVar in_Var);
	virtual void OnThirdJobSkillOperateToCharacter(unsigned short in_SKID, int in_Par2, MSG_TYPE_SKILLDATA* in_pData,
		MSGpar::CVar in_Var);
	virtual int GetModifiedValueByEnemySize(int value);
	virtual void NotifyParameter(unsigned short in_VarID, PARAMVALUE in_Count);
	virtual void OnDead(unsigned long killer , int in_unknown1 = 0, int in_unknown2 = 0);
	virtual CCharacter* GetMyOwner();
	virtual void UpdateParameterValue(unsigned short id, PARAMVALUE value);
	virtual int IsTarget(CCharacter* ch, unsigned long flag);
	virtual int IsAvoidable(int race, int _class, int level);  // ASB6 0x5215d6
	virtual void Reset();
	virtual int GetBaseFlee();
	virtual int GetBaseHit();
	virtual int GetMaxSP();
	virtual int GetSpeed();
	CPC* GetOwner() const;  // NPCElemental.cpp, no source
	void ChangeControlMode(int in_Mode);
	virtual int OnMsg(CCharacter* sender, CCharacter* receiver, unsigned long msgID, int par1, int par2, int par3,
		MSGpar::CVar par4);
	virtual void ReduceSPByUseSkill(int in_SPCost);
	void PacketSend_ZC_EL_INIT();  // idem
	void InsertEnemyInfo(struct ENEMY_INFO* in_pInfo);  // NPCElemental.cpp, no source
	int GetSummonKind() { return m_Kind; }  // name ours
	int GetSummonScale() { return m_Scale; }  // name ours
	void UpdateEnemyInfo();  // public in the base build (Q)
	void SetSummaryData(const ElementalStuff::enumKind in_Kind, const ElementalStuff::enumScale in_Scale,
		const ElementalStuff::ESummaryData& in_SummaryData);  // NPCElemental.cpp, no source
	void SetEfstData(const std::vector<Effect3rd::tagEffect3rdDBFmt>& in_EfstList);  // idem
	void GetSummaryData(ElementalStuff::ESummaryData& out_SummaryData) const;  // idem
	void GetEffectData(std::vector<Effect3rd::tagEffect3rdDBFmt>& out_EfstList) const;  // idem
	CNpcElemental();
	virtual ~CNpcElemental();
	// --- end elem51 additions ---
private:
	virtual int GetMagicAttPower();
	virtual void InitCore();
	bool IsEnableThirdJobSkillOperate(int in_SKID, CCharacter* in_Target, CSkillTypeInfo* in_Info);
	// --- end buff skills ---

	void ChangeHP(int in_Amount);
	void ChangeSP(int in_Amount);
	void BroadcastHP();
	struct ENEMY_INFO* SearchEnemyInfo(unsigned long in_AID);
	void OnThirdJobSkillOperateToCharacter(unsigned short in_SKID, int in_Par2, MSG_TYPE_SKILLDATA* in_pData, int in_Par4);
	void OnThirdJobSkillAttackToCharacter(unsigned short in_SKID, int in_Par2, MSG_TYPE_SKILLDATA* in_pData, int in_Par4);
	void OnTouchedSkillObject(int in_Par1, int in_Par2, int in_Par3);
	void OnADD_EXP(CCharacter* in_pSender, int in_Exp);
	void OnSHARE_EXP(CCharacter* in_pSender, int in_Exp);
	int OnGET_GRID_IFEXPSHARE(CCharacter* in_pSender, int in_A, int in_B, int in_C, MSGpar::CVar in_Var);
	void OnADD_JOBEXP(CCharacter* in_pSender, int in_Exp, int in_Par2, int in_Par3);
	void OnSHARE_JOBEXP(CCharacter* in_pSender, int in_Exp);
	void EL_FIRE_MANTLE_OnTouched(CCharacter* in_cpCh, int in_Level, unsigned long in_SrcAID);
	void EL_WATER_BARRIER_OnTouched(CCharacter* in_cpCh, int in_Level, unsigned long in_SrcAID);
	void EL_ZEPHYR__OnTouched(CCharacter* in_cpCh, int in_Level, unsigned long in_SrcAID);
	void EL_POWER_OF_GAIA_OnTouched(CCharacter* in_cpCh, int in_Level, unsigned long in_SrcAID);
	CActor::SKILL_RETURN EL_CIRCLE_OF_FIRE(const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_FIRE_CLOAK(const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_FIRE_MANTLE(const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_WATER_SCREEN(const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_WATER_DROP(const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_WATER_BARRIER(const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_WIND_STEP(const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_WIND_CURTAIN(const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_ZEPHYR(const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_SOLID_SKIN(const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_STONE_SHIELD(const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_POWER_OF_GAIA(const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_PYROTECHNIC(const MSG_TYPE_SKILLDATA& in_Data);
	// --- buff skills ---
	CActor::SKILL_RETURN EL_HEATER(const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_TROPIC(const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_AQUAPLAY(const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_COOLER(const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_CHILLY_AIR(const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_GUST(const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_BLAST(const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_WILD_STORM(const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_PETROLOGY(const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_CURSED_SOIL(const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_UPHEAVAL(const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_FIRE_ARROW(CCharacter* in_Target, const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_FIRE_BOMB(CCharacter* in_Target, const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_FIRE_WAVE(CCharacter* in_Target, const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_ICE_NEEDLE(CCharacter* in_Target, const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_WATER_SCREW(CCharacter* in_Target, const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_TIDAL_WEAPON(CCharacter* in_Target, const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_WIND_SLASH(CCharacter* in_Target, const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_HURRICANE(CCharacter* in_Target, const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_TYPOON_MIS(CCharacter* in_Target, const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_STONE_HAMMER(CCharacter* in_Target, const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_ROCK_CRUSHER(CCharacter* in_Target, const MSG_TYPE_SKILLDATA& in_Data);
	CActor::SKILL_RETURN EL_STONE_RAIN(CCharacter* in_Target, const MSG_TYPE_SKILLDATA& in_Data);

	std::vector<ENEMY_INFO> m_enemyInfo;  // +0x854, 16 bytes in this STL
public:  // ours: the elemental's skills and the Sorcerer's read these two
	int m_Kind;  // +0x864, 1 after Reset
	int m_Scale;  // +0x868, 1 after Reset
private:
	int m_baseFlee;  // +0x86c
	int m_baseHit;  // +0x870
	int m_unk874;
};
