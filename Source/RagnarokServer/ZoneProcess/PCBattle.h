// CPCBattle (PCBattle.cpp; base build PDB, 0xab0 bytes): a player's battle state: the item and card effects on
// attacks, auto spells, the homunculus and the mercenary. Moved out of PC.h (battle40).
#pragma once
#include <list>
#include <map>
#include "MSG_TYPE.h"
#include "MSGpar.h"
#include "AegisBuilds.h"
#include "OptionInfo.h"
#include "CRACE_INFO.h"
#include "HOMUN_DBINFO.h"
#include "MERSOL_DBINFO.h"
#include "PCBattleMercenary.h"
#include "PCBattleHomun.h"
#include "AsyncDBWork/LogonPermitADBWork.h"
#include "CAutoSpellVar.h"
// how many items give a skill its push, and how far it goes (0x4dde9b reads the range at the node's +0x18); name ours
struct PUSHSKILL_INFO
{
	int data1;
	int data2;
};
#include "AMOUNT_INFO.h"
#include "PropTM_Info.h"
#include "HEAL_REGULARLY_INFO.h"
#include "AUTO_ACT_ITEMINFO.h"
#include "AUTO_ACT_ITEMSCRIPT.h"
#include "TARGET_ATTACKED_BUFF.h"
#include "SKILL_AUTOSPELL.h"
#include "_SKILL_ACTIVE_INFO.h"
#include "SKILL_HANDICAP.h"
#include "AUTOSPELL_MAGIC.h"

class CPC;
class CCharacter;
class CNpcHomun;
class CNpcMercenary;
class CSkillTypeInfo;
struct SKILLATTACK_MSG;

namespace { struct WM_SATURDAY_NIGHT_FEVERoperation; }


class CPCBattle
{
public:
	// --- end svc45 additions ---
	// PDB: CPCBattle's nested types (the tag* structs of unionSkillStdOption are 4 bytes each; ints here)
	struct stBADSTATE_EFST_INFO
	{
		unsigned short wPercent;
		unsigned long dwKeepTime;
	};
	union unionSkillStdOption
	{
		int m_tagSkillSP;
		int m_tagSkillDelay;
		int m_tagSkillData;
		int m_tagSkillStateCastTime;
	};
	class CAttackInfoForRace
	{
	public:
		struct stValues
		{
			int value1;
			int value2;
			int value3;
			stValues() : value1(0), value2(0), value3(0) {}
			stValues(const int in_Value1, const int in_Value2, const int in_Value3) : value1(in_Value1), value2(in_Value2), value3(in_Value3) {}
		};
		~CAttackInfoForRace() { m_RaceAtkInfo.clear(); }
		const std::map<int, stValues>& GetInfo(int in_race);
		const stValues& GetInfo(int in_race, int in_type);
		void AddAttackInfoForRace(int in_race, int in_type, int in_value1, int in_value2, int in_value3);
	private:
		void add(int in_race, int in_type, int in_value1, int in_value2, int in_value3);
	public:
		std::map<int, std::map<int, stValues> > m_RaceAtkInfo;
	};

	enum enumMercenary_CallType
	{
		CREATE = 0,
		LOAD = 1,
	};

	friend class CPC;
	friend class CActorFormula_CommonSupport;  // Check_SHIELDSPELL_DEF calls ReflectDamage (formula46)
	friend class CPCFormula_CommonSupport;  // calls ReflectDamage (formula48)
	friend struct WM_SATURDAY_NIGHT_FEVERoperation;  // anonymous-namespace functor in PC3rd2_WandererMinstrel.cpp; final(CPC*) calls ReflectDamage
	CPCBattle();
	virtual ~CPCBattle();  // PC.cpp (the base build keeps it in PC.obj)
	void Init();
	void Reset();
	void CheckStateChange();
	void CheckConsumedArrow(int);
	void ActSkillToChar_ATK(int, int, int);
	void OPSkillToCharacter(int, int, int);
	void OPSkillToCharacter_AL_HEAL(int, int, int, const MSG_TYPE4_FIVEDWORD*, int, int, int, CCharacter*);
	void OPSkillToSelf(int, int, int);
	int GetMagicATKPower(CCharacter*, bool);
	int GetDamagePercent(unsigned long, unsigned short);
	int GetDamagePercent_SKID(int, int) const;
	int GetHealPercent_ITEM(ITEMID);
	int GetSKCastingTM(CSkillTypeInfo*, short, CCharacter*, int, int, int);
	int GetSoulLinkSKCastingTM(unsigned short, short, int);
	void SetHealPercent_ITEM(ITEMID, int);
	void SetAutoSpell2(int, int, int, int, unsigned int);
	void SetAutoSpell2_MLEATKED(int, int, int, int, unsigned int);
	void SetAutoSpell2_MLEATKED_Short(int, int, int, int, unsigned int);
	void SetAutoSpell2_MLEATKED_Long(int, int, int, int, unsigned int);
	void SetAutoSpell2_MAGATKED(int, int, int, int, unsigned int);
	void SetAutoSpell2_MLEATK(int, int, int, int, unsigned int);
	void SetAutoSpell2_RANGEATK(int, int, int, int, unsigned int);
	void ResetAutoSpell2(int, int, unsigned int);
	void ResetAutoSpell2_MLEATKED(int, int, unsigned int);
	void ResetAutoSpell2_MLEATKED_Short(int, int, unsigned int);
	void ResetAutoSpell2_MLEATKED_Long(int, int, unsigned int);
	void ResetAutoSpell2_MAGATKED(int, int, unsigned int);
	void ResetAutoSpell2_MLEATK(int, int, unsigned int);
	void ResetAutoSpell2_RANGEATK(int, int, unsigned int);
	void PauseAutoSpell2(int, int, unsigned int);
	void PauseAutoSpell2_MLEATKED(int, int, unsigned int);
	void PauseAutoSpell2_MLEATKED_Short(int, int, unsigned int);
	void PauseAutoSpell2_MLEATKED_Long(int, int, unsigned int);
	void PauseAutoSpell2_MAGATKED(int, int, unsigned int);
	void PauseAutoSpell2_MLEATK(int, int, unsigned int);
	void PauseAutoSpell2_RANGEATK(int, int, unsigned int);
	void ResumeAutoSpell2(int, int, unsigned int);
	void ResumeAutoSpell2_MLEATKED(int, int, unsigned int);
	void ResumeAutoSpell2_MLEATKED_Short(int, int, unsigned int);
	void ResumeAutoSpell2_MLEATKED_Long(int, int, unsigned int);
	void ResumeAutoSpell2_MAGATKED(int, int, unsigned int);
	void ResumeAutoSpell2_MLEATK(int, int, unsigned int);
	void ResumeAutoSpell2_RANGEATK(int, int, unsigned int);
	void SetPushingSkill(int, int);
	void SetATKPercentInfo(int, unsigned long, int);
	void SetDEFPercentInfo(int, unsigned long, int);
	void SetMATKPercentInfo(int, unsigned long, int);
	void SetMDEFPercentInfo(int, unsigned long, int);
	void SetDamagePercent_PROP(unsigned short, int, unsigned short);
	void SetDamagePercent_SKID(unsigned short, int, unsigned short);
	void SetDamagePercent_MON(unsigned short, int, unsigned short);
	void SetMagicDamagePercent_MON(unsigned short, int, unsigned short);
	void SetMagicDamagePercent_PROP(unsigned short, int);
	int GetMagicDamagePercent_PROP(unsigned short);
	void SetSkillMagicDamagePercent_PROP(unsigned short in_Key, int in_Percent, unsigned short in_Type);  // ASB6 0x497cad
	int GetSkillMagicDamagePercent_PROP(unsigned short in_Key, unsigned short in_Type);
	void SetBadState_ArrowATK(int, int, unsigned short);
	void SetBadState_MLEATK(int, int, unsigned short);
	void SetBadState_MLEAttacked(int, int, unsigned short);
	void SetBadState_MATK(int, int, unsigned short);
	void SetBadState_MAttacked(int, int, unsigned short);
	void SetDropItemOfRace_KILL(int, ITEMID, int);
	void SetDamage_PropTM(ITEMID, unsigned short, int, int, unsigned short);
	void ResetPushingSkill(int);
	void ResetATKPercentInfo(int);
	void ResetDEFPercentInfo(int);
	void ResetMATKPercentInfo(int);
	void ResetMDEFPercentInfo(int);
	void ModifyDamage_ATKED(CCharacter*, int&, int, int, int, int, int);
	void ModifyDamage_MATK(CCharacter*, int&);
	void ProcessEffect_ATK(CCharacter*, int, int, int, int in_unknown = 0);
	void ProcessEffectOnKill(CCharacter*, int, unsigned short);
	inline void HealOnRangeKill();  // in 0x4e467f, name ours
	void ApplyEffect_ATKED(CCharacter*, int, int, unsigned short, __int64);
	int ReflectMagic(CCharacter*, SKILLATTACK_MSG*, int);
	int IsImmuneMagic(CCharacter*, int);
	void OnDoubleCasting(int, int, int, int);
	int SetEffectiveByTarotCard(CCharacter*);
	void SetSkillCastTimePercent(unsigned short, int);
	int GetSkillCastTimePercent(unsigned short);
	void SetHPAmountTime(ITEMID, unsigned long, short);
	void SetSPAmountTime(ITEMID, unsigned long, short);
	void SetHPPercentTime(ITEMID, unsigned long, short);
	void SetSPPercentTime(ITEMID, unsigned long, short);
	void ProcessItemHealRegularly();
	void SetSkillAutoSpell(unsigned long, unsigned long, unsigned long, short, short);
	void ResetSkillAutoSpell(unsigned long, unsigned long, unsigned long, short, short);
	void SetHomunDBInfo(HOMUN_DBINFO*);
	CNpcHomun* CallHomun(short);
	void RemoveHomun();
	int GetMyHomunID() { return m_myHomunID; }
	void GetHomunDBFmt(HomunDataStuff::CHomunData& out_Data) { m_Homun.GetHomunDBFmt(GetMyHomun(), out_Data); }
	CNpcHomun* GetMyHomun();
	short IsCallableHomun();
	int RestHomun(int);
	void EvolutionHomun();
	bool SetReadyMutationHomun();
	bool MutationHomun(int);
	void SetHomunDBFmt(const CLogonPermitADBWork::CHomunLogonData& in_Data);  // AmpLogonPermit.obj
	void SetMerceDBInfo(MERSOL_DBINFO*);
	void SetDropItemOfMonster_Kill(unsigned short, ITEMID, int);
	bool GetDropItemOfMonster_Kill(unsigned short, std::map<ITEMID, int>&);
	std::map<int, int>& GetDropItemOfRace_KILL(const int in_Race);  // 0x4de6e9
	bool MercenaryCall(enumMercenary_CallType, int);
	bool MercenaryCall_Create(int);
	bool MercenaryCall_Load();
	void Mercenary_Delete(int);
	void Mercenary_Release(bool);
	void MercenaryCall_Create_After(int);
	void MercenaryCall_Delete_After(int);
	void Mercenary_TYPICALJOBINFO_CHANGED();
	void Mercenary_SaveToProxyDB();
	void SetMercenaryID(int);
	int GetMercenaryID() { return m_mercenaryID; }
	void SetHomunSpeed();  // 0x4ddcc9, name ours
	void SetMercenarySpeed();  // 0x4ddcee, name ours
	CNpcMercenary* GetMercenary();
	short GetMercenaryJob();
	int GetMercenary_Type();
	void CheckSkillSpecialOption(unsigned long, CCharacter*, short, short);
	void SetSkillActivate(unsigned long, unsigned long, unsigned long, unsigned long);
	void EndSkillActivate(unsigned long in_ItemID, unsigned long in_SKID);
	void ResetSkillActivate(unsigned long, unsigned long, unsigned long, unsigned long);
	void AddState_SKID(short, unsigned long, short, int);
	void SubState_SKID(short, unsigned long, short, int);
	void SetAutoSpellMagic(unsigned long, short, short, int);
	void ResetAutoSpellMagic(unsigned long, short, short, int);
	short IsHomunState();
private:
	void ReflectDamage(CCharacter*, int);
	void ProcessAutoSpell(CCharacter*, int);
	void ProcessAutoSpell_ATKED(CCharacter*, int, int);
	void UseAutoSpell(unsigned short, CCharacter*, short, MSGpar::CVar);
	void UseAutoSpellToGround(unsigned short, short, short, short);
	void AutoSpell(const std::map<unsigned short, CAutoSpellVar>&, CCharacter*, bool);
	void ProcessRegionSkill(int, short, CCharacter*, int, int);
	int PartySkill(int, short);
	void CheckAutoActItem(unsigned char);
	void ProcessAutoActItemScript();
	void AddAutoActItem(unsigned char, unsigned long, short, short);
	void SubAutoActItem(unsigned char, unsigned long, short, short);
	void AddAutoActItemScript(unsigned char, unsigned long, unsigned long);
	void SubAutoActItemScript(unsigned char, unsigned long);
	int GetTotalHealRegularlyAmount(std::map<BATTLEITEMKEY, HEAL_REGULARLY_INFO>*);
	void ProcessTargetAttackedBuff(CCharacter*, unsigned short);
	void SetTargetAttackedBuff(unsigned long, short, unsigned short, unsigned long, unsigned long);
	void ResetTargetAttackedBuff(unsigned long, short, unsigned short, unsigned long, unsigned long);
	void ProcessSkillActivate();
	void CheckSkillAutoSpell(unsigned long, CCharacter*, short, short);
	void CheckSkillActivate(unsigned long);
	void CheckSkillHandicap(unsigned long, CCharacter*, short);
	void CheckAutoSpellMagic(CCharacter*);
	void CheckPushingSkill(unsigned long, CCharacter*);
	int SK_SM_Bash(MSG_TYPE4_FIVEDWORD*, SKILLATTACK_MSG*, CCharacter*);
	int SK_TF_SprinkleSand(MSG_TYPE4_FIVEDWORD*, SKILLATTACK_MSG*, CCharacter*);
	int SK_TF_ThrowStone(MSG_TYPE4_FIVEDWORD*, SKILLATTACK_MSG*, CCharacter*);
	void SK_KN_ChargeATK(MSG_TYPE4_FIVEDWORD*, SKILLATTACK_MSG*, CCharacter*);
	void SK_WZ_SightBlaster(MSG_TYPE4_FIVEDWORD*);
	int SK_BA_PangVoice(MSG_TYPE4_FIVEDWORD*, CCharacter*);
	int SK_DC_WinkCharm(MSG_TYPE4_FIVEDWORD*, CCharacter*);
	int SK_BS_Greed(MSG_TYPE4_FIVEDWORD*);
	void SK_PR_Redemtio(int in_SP);
	int SK_MO_KITranslation(MSG_TYPE4_FIVEDWORD*, CCharacter*);
	int SK_MO_Balkyoung(MSG_TYPE4_FIVEDWORD*, SKILLATTACK_MSG*, CCharacter*);
	int SK_RG_CloseConfine(MSG_TYPE4_FIVEDWORD*, CCharacter*);
	void SK_SA_CreateConverter(MSG_TYPE4_FIVEDWORD*);
	int SK_SA_ElementalCHG(MSG_TYPE4_FIVEDWORD*, CCharacter*);
	int SK_GS_Glittering(MSG_TYPE4_FIVEDWORD*);
	int SK_GS_Fling(MSG_TYPE4_FIVEDWORD*, CCharacter*);
	int SK_GS_BullsEye(MSG_TYPE4_FIVEDWORD*, SKILLATTACK_MSG*, CCharacter*);
	int SK_GS_MadnessCancel(MSG_TYPE4_FIVEDWORD*);
	int SK_GS_Adjustment(MSG_TYPE4_FIVEDWORD*);
	int SK_GS_Increasing(MSG_TYPE4_FIVEDWORD*);
	int SK_GS_MagicalBullet(MSG_TYPE4_FIVEDWORD*, SKILLATTACK_MSG*, CCharacter*);
	int SK_GS_Cracker(MSG_TYPE4_FIVEDWORD*, CCharacter*);
	int SK_GS_FullBuster(MSG_TYPE4_FIVEDWORD*, SKILLATTACK_MSG*);
	void SK_GS_SingleAction(MSG_TYPE4_FIVEDWORD*);
	void SK_GS_SnakeEye(MSG_TYPE4_FIVEDWORD*);
	void SK_NJ_TobidoUgu(MSG_TYPE4_FIVEDWORD*);
	void SK_NJ_NinPou(MSG_TYPE4_FIVEDWORD*);
	int SK_GS_Disarm(MSG_TYPE4_FIVEDWORD*, CCharacter*);
	int SK_GS_PiercingShot(MSG_TYPE4_FIVEDWORD*, SKILLATTACK_MSG*, CCharacter*);
	int SK_GS_Desperado(MSG_TYPE4_FIVEDWORD*);
	void SK_GS_GatlingFever(MSG_TYPE4_FIVEDWORD*);
	int SK_NJ_Syuriken(MSG_TYPE4_FIVEDWORD*, SKILLATTACK_MSG*, CCharacter*);
	int SK_NJ_Kunai(MSG_TYPE4_FIVEDWORD*, SKILLATTACK_MSG*, CCharacter*);
	int SK_NJ_ZenyNage(MSG_TYPE4_FIVEDWORD*, SKILLATTACK_MSG*, CCharacter*);
	void SK_NJ_TatamiGaeshi(MSG_TYPE4_FIVEDWORD*);
	int SK_NJ_KasumiKiri(MSG_TYPE4_FIVEDWORD*, SKILLATTACK_MSG*, CCharacter*);
	void SK_NJ_ShadowJump(MSG_TYPE5_SIXDWORD*);
	int SK_NJ_KiriKage(MSG_TYPE4_FIVEDWORD*, SKILLATTACK_MSG*, CCharacter*);
	int SK_NJ_Utsusemi(MSG_TYPE4_FIVEDWORD*);
	int SK_NJ_BunsinJyutsu(MSG_TYPE4_FIVEDWORD*);
	int SK_NJ_KaenSin(MSG_TYPE4_FIVEDWORD*);
	int SK_NJ_BakuenRyu(MSG_TYPE4_FIVEDWORD*, CCharacter*);
	int SK_NJ_HyousenSou(MSG_TYPE4_FIVEDWORD*, SKILLATTACK_MSG*);
	void SK_NJ_SuiTon(MSG_TYPE5_SIXDWORD*);
	int SK_NJ_HyouSyouRaku(MSG_TYPE4_FIVEDWORD*);
	int SK_NJ_Nen(MSG_TYPE4_FIVEDWORD*);
	int SK_NJ_Issen(MSG_TYPE4_FIVEDWORD*, SKILLATTACK_MSG*, CCharacter*);
	int SK_ALL_PARTYFLEE(MSG_TYPE4_FIVEDWORD*);
	int SK_ALL_ANGEL_PROTECT(MSG_TYPE4_FIVEDWORD*, CCharacter*);
	int ALL_SONKRAN(const MSG_TYPE4_FIVEDWORD&, CCharacter*);
	int ALL_ODINS_POWER(CCharacter*, int, int);
	int ALL_SKILL_5074(CCharacter*, int);
public:
	void SetBadState_EFSTATK(int, unsigned short, unsigned short, int, unsigned short);
	void ResetBadState_EFSTATK();
	void SetHandicapState_Race(int, int, int, int);
	void SetNumDef_Race(int, int, int, int);
	void SetNumMDef_Race(int, int, int, int);
	void SetPerDef_Self(int);
	void SetPerMDef_Self(int);
	void SetPerDamage_Race(int, int, int);
private:
	void OperateSkillStdOption(unsigned short, unsigned long, const unionSkillStdOption&);
	void OperateFUNC_ADDSKILLSP(unsigned short, int);
	void OperateFUNC_ADDSKILLDELAY(unsigned short, int);
	void OperateFUNC_ADDSTATECASTTIME(unsigned short, int);
	const unionSkillStdOption* GetSkillStdOption(unsigned short, unsigned long);
	int GetAdditionalSkillSPCost(unsigned short);
public:
	CPCBattleMercenary m_Mercenary;  // +0x4
	CPC* m_pc;  // +0x454
	int m_enemyAID;
	int m_isReflectedMAGIC;
	unsigned short m_DoubleCastingSKID;  // +0x460
	OptionInfo m_optionInfo;  // +0x464
	int m_myHomunID;  // +0x4c0
private:
	int GetAdditionalSkillDelayTime(unsigned short);
	int GetAdditionalSkillStateCastTime(unsigned short);
public:

	HOMUN_DBINFO m_homunDBInfo;  // +0x4c4
	CPCBattleHomun m_Homun;  // +0x510

	MERSOL_DBINFO m_merceDBInfo;  // +0x530
	int m_mercenaryID;  // +0x55c
	short m_faith;  // +0x560
	short m_summonCount[3];  // +0x562
	std::map<int, AMOUNT_INFO> m_ATKPercentList;  // +0x568
	std::map<int, AMOUNT_INFO> m_DEFPercentList;
	std::map<int, AMOUNT_INFO> m_MATKPercentList;
	std::map<int, AMOUNT_INFO> m_MDEFPercentList;
	std::map<unsigned short, PUSHSKILL_INFO> m_pushSkillList;  // +0x5a8
	std::map<unsigned short, int> m_damagePercent_SKID[2];
	std::map<unsigned short, int> m_damagePercent_MON[2];
	std::map<unsigned short, int> m_magicDamagePercent_MON[2];
	std::map<BATTLEITEMKEY, PropTM_Info> m_damageTM_PROP[2];  // +0x648
	std::map<unsigned short, CAutoSpellVar> m_AutoSpell[2];  // +0x668
	std::map<unsigned short, CAutoSpellVar> m_AutoSpell_MLEATKED[2];
	std::map<unsigned short, CAutoSpellVar> m_AutoSpell_MLEATKED_Short[2];
	std::map<unsigned short, CAutoSpellVar> m_AutoSpell_MLEATKED_Long[2];
	std::map<unsigned short, CAutoSpellVar> m_AutoSpell_MAGATKED[2];
	std::map<unsigned short, CAutoSpellVar> m_AutoSpell_MLEATK[2];
	std::map<unsigned short, CAutoSpellVar> m_AutoSpell_RANGEATK[2];
	std::map<unsigned short, unsigned short> m_badState_ArrowATK[2];  // +0x748
	std::map<unsigned short, unsigned short> m_badState_MLEATK[2];
	std::map<unsigned short, unsigned short> m_badState_MLEAttacked[2];
	std::map<unsigned short, unsigned short> m_badState_MATK[2];
	std::map<unsigned short, unsigned short> m_badState_MAttacked[2];
	std::map<int, stBADSTATE_EFST_INFO> m_badSate_EFST_ATK[6][2];  // +0x7e8
	CAttackInfoForRace m_AttackInfoForRace;  // +0x8a8
	std::map<ITEMID, int> m_healPercent_ITEM;  // +0x8b8
	std::map<ITEMID, int> m_dropItemOfRace_KILL[CRACE_INFO::RACE_COUNT];
	std::map<unsigned short, std::map<ITEMID, int> > m_dropItemOfMonster_KILL;  // +0x978
	std::map<unsigned short, int> m_skillCastTimePercent;
	std::map<BATTLEITEMKEY, HEAL_REGULARLY_INFO> m_HPhealRegularlyAmountInfo;  // +0x998
	std::map<BATTLEITEMKEY, HEAL_REGULARLY_INFO> m_SPhealRegularlyAmountInfo;
	std::map<BATTLEITEMKEY, HEAL_REGULARLY_INFO> m_HPhealRegularlyPercentInfo;
	std::map<BATTLEITEMKEY, HEAL_REGULARLY_INFO> m_SPhealRegularlyPercentInfo;
	std::map<unsigned char, std::list<AUTO_ACT_ITEMINFO> > m_autoActItemInfo;  // +0x9d8
	std::list<AUTO_ACT_ITEMSCRIPT> m_autoActItemScriptList;  // +0x9e8
	std::list<TARGET_ATTACKED_BUFF> m_targetAttackedBuff;  // +0x9f4
	std::map<unsigned long, std::list<SKILL_AUTOSPELL> > m_skillAutoSpellInfo;  // +0xa50
	_SKILL_ACTIVE_INFO m_skillActiveInfo;  // +0xa60
	std::map<unsigned long, std::list<SKILL_HANDICAP> > m_skillHandicapInfo;  // +0xa84
	std::list<AUTOSPELL_MAGIC> m_autoSpellMagicList;  // +0xa94
	class REDUCE_SPCOST_PERCENT
	{
	public:
		~REDUCE_SPCOST_PERCENT();
		int Apply(const int in_SKID, const int in_SP);  // 0x4b21da

		// INLINED
		int& operator[](const int& in_SKID) { return m_List[in_SKID]; }
		// INLINED
		int& operator[](int&& in_SKID) { return m_List[std::move(in_SKID)]; }
		// INLINED
		void clear() { m_List.clear(); }

	private:
		/* 0000 */ std::map<int, int> m_List;
	};
	REDUCE_SPCOST_PERCENT m_reduceSPcostPercent;  // ASB7 +0x7bc
	std::map<unsigned short, std::map<unsigned short, unionSkillStdOption> > m_SkillSTD;  // +0xaa0
};
