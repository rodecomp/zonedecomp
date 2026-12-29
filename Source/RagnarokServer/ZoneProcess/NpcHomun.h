// CNpcHomun (NpcHomun.h, base build PDB): a homunculus, a CNPC (0x868 bytes). NpcHomun.cpp is in source (npc42);
// the MH_* skills, spirits and DB parts are in NpcHomunMutationSkill.cpp (no source). The access of every method is
// the base build's (it is in the mangled names); the data members are public because rebuilt units read them.
#pragma once
#include "AegisBuilds.h"  // ITEMID
#include <map>
#include <set>
#include <vector>
#include "NPC.h"
#include "CPollTimer.h"
#include "HomunDataStuff.h"
#include "AsyncDBWork/Effect3rd.h"
#include "HOMUN_DBINFO.h"
#include "MSG_TYPE.h"
#include "SKILLATTACK_MSG.h"

#include "PC.h"

class CNpcHomun : public CNPC
{
public:
	CNpcHomun();
	virtual ~CNpcHomun();
	virtual void Init();
	virtual int GetParameterValue(unsigned short id, int& value);
	virtual void UpdateParameterValue(unsigned short id, PARAMVALUE value);
	virtual int OnMsg(CCharacter* sender, CCharacter* receiver, unsigned long msgID, int par1, int par2, int par3,
		MSGpar::CVar par4);
	virtual void OnProcess();
	virtual int IsTarget(CCharacter* ch, unsigned long flag);
	virtual int IsAvoidable(int race, int _class, int level);  // ASB6 0x5215d6
	// OFFSET: 0x005726FB
	// FUNCTION: fn_07740
	virtual CCharacter* GetMyOwner() { return GetOwner(); }
	int SkillAttackExt(SKILLATTACK_MSG* in_pMsg, int in_TargetAID, int in_PlusATTPower, const bool in_bSilenceSkill);
	static bool staticIsMutationType(const int in_Job);
	static bool staticIsEvolutionType(const int in_Job);

	enum { MAX_HOMUN_SPIRITS_CNT = 10 };
	typedef std::multiset<unsigned long> SPIRITS_TIME_CONTAINER;

public:  // data (private in the base build)
	SPIRITS_TIME_CONTAINER m_spiritsTime;  // +0x810

	friend void AegisNpc43Callers(unsigned char* dest, unsigned long n);  // stand-in caller
private:
	void AddSpirits(const int in_Count);
	void MinusSpirits(const int in_Count);
	void UpdateSpiritsInfo();
	void NotifySpiritsInfo();
	void ParseSpiritsSaveInfo();
	void SetEffectiveSpiritsSaveInfo();
	virtual void SetSkillSinglePostDelay(unsigned short in_SKID, unsigned long in_Delay);
	bool IsEndPostdelaySkill(const unsigned short in_SKID);
	int GetOwnerCategoryThirdJob();
	bool IsMutationType();
	short GetCategoryMutationJobType();
	short GetCategoryEvolutionJobType();
	short GetCategoryBirthJobType();
	int IsSatisfySkill(const unsigned short in_SKID, const short in_Level, const short in_Job);
	ITEMID GetHomunFoodItemID();
	void SaveHomunData();
	void OnOpSkillToCharacterMER(const unsigned short in_SKID, const int in_Level, MSG_TYPE4_FIVEDWORD* in_pMsg);
	void OnOpSkillToGroundMER(const unsigned short in_SKID, const int in_Level, MSG_TYPE5_SIXDWORD* in_pMsg);
	void OnTouchedSkillObjectMER(int par1, int par2, int par3);
	void OnProcessEffect_Attack(CCharacter* in_cpTarget, const int in_Damage, const int in_Par2, const int in_Par3, const int in_Par4);
	// OFFSET: 0x00592ABF
	// FUNCTION: fn_08534
	virtual void OnProcessEffectATK(CCharacter* in_cpTarget, int in_damage, int in_isRangeAttack, int in_flag, int in_unknown)  // 0x592abf
	{
		OnProcessEffect_Attack(in_cpTarget, in_damage, in_isRangeAttack, in_flag, in_unknown);
	}
	CActor::SKILL_RETURN MH_NEEDLE_OF_PARALYZE(CCharacter* in_cpTarget, SKILLATTACK_MSG& io_Msg);
	CActor::SKILL_RETURN MH_PAIN_KILLER(CCharacter* in_cpTarget, const int in_Level);
	CActor::SKILL_RETURN MH_POISON_MIST(const int in_X, const int in_Y, const int in_Level);
	void MH_POISON_MIST_OnTouched(CCharacter* in_cpTarget, const unsigned long in_SkillObjAID, const int in_Par, const int in_Par2, const short in_Level);
	CActor::SKILL_RETURN MH_SUMMON_LEGION(CCharacter* in_cpTarget, const int in_Level);
	CActor::SKILL_RETURN MH_ERASER_CUTTER(CCharacter* in_cpTarget, SKILLATTACK_MSG& io_Msg);
	CActor::SKILL_RETURN MH_XENO_SLASHER(const int in_X, const int in_Y, const int in_Level);
	CActor::SKILL_RETURN MH_OVERED_BOOST(CPC* in_cpOwner, const int in_Level);
	CActor::SKILL_RETURN MH_SILENT_BREEZE(CCharacter* in_cpTarget, const int in_Level);
	CActor::SKILL_RETURN MH_LIGHT_OF_REGENE(CPC* in_cpOwner, const int in_Level);
	CActor::SKILL_RETURN MH_STYLE_CHANGE();
	void MH_STYLE_CHANGEoperation(const bool in_bFighter);
	CActor::SKILL_RETURN MH_SONIC_CLAW(CCharacter* in_cpTarget, SKILLATTACK_MSG& io_Msg);
	CActor::SKILL_RETURN MH_SILVERVEIN_RUSH(const int in_Level);
	CActor::SKILL_RETURN MH_MIDNIGHT_FRENZY(const int in_Level);
	CActor::SKILL_RETURN MH_STAHL_HORN(CCharacter* in_cpTarget, SKILLATTACK_MSG& io_Msg);
	CActor::SKILL_RETURN MH_GOLDENE_FERSE(const int in_Level);
	CActor::SKILL_RETURN MH_STEINWAND(const int in_Level);
	CActor::SKILL_RETURN MH_HEILIGE_STANGE(CCharacter* in_cpTarget, SKILLATTACK_MSG& io_Msg);
	CActor::SKILL_RETURN MH_ANGRIFFS_MODUS(const int in_Level);
	CActor::SKILL_RETURN MH_TINDER_BREAKER(CCharacter* in_cpTarget, SKILLATTACK_MSG& io_Msg);
	CActor::SKILL_RETURN MH_CBC(const int in_Level);
	CActor::SKILL_RETURN MH_EQC(const int in_Level);
	CActor::SKILL_RETURN MH_MAGMA_FLOW(const int in_Level);
	void MH_MAGMA_FLOWoperation();
	CActor::SKILL_RETURN MH_GRANITIC_ARMOR(const int in_Level);
	CActor::SKILL_RETURN MH_LAVA_SLIDE(const int in_X, const int in_Y, const int in_Level);
	void MH_LAVA_SLIDE_OnTouched(CCharacter* in_cpTarget, const unsigned long in_SkillObjAID, const int in_Par, const int in_Par2, const short in_Level);
	CActor::SKILL_RETURN MH_PYROCLASTIC(const int in_Level);
	CActor::SKILL_RETURN MH_VOLCANIC_ASH(const int in_X, const int in_Y, const int in_Level);
	void MH_VOLCANIC_ASH_OnTouched(CCharacter* in_cpTarget, const unsigned long in_SkillObjAID, const int in_Level, const int in_Par, const short in_Par2);

public:
	void UpdateSkillDB(const unsigned short in_SKID, HO_SKINFO& in_Info);
	void LoadSkill(const std::map<unsigned short, HO_SKINFO>& in_Skill);
	bool IsReadyMutationHomun();
	void CompleteMutationHomun(const int in_OldJob, const HOMUN_DBINFO* in_pInfo, const std::map<unsigned short, HO_SKINFO>& in_Skill);
	void GetEffectData(std::vector<Effect3rd::tagEffect3rdDBFmt>& out_List);
	void SetEffectData(const std::vector<Effect3rd::tagEffect3rdDBFmt>& in_List);
	void GetSkillData(std::map<unsigned short, HO_SKINFO>& out_Skill) const;
	void OnAttacked(const int in_Damage);
	int GetNumOfSpirits();
	virtual int GetBaseFlee();
	virtual void Send(const int len, char* buf);
	void SendStateHomun(char in_State, int in_Data);
	void OnTimerHomun();
	void OnReqRename(char* in_Name);
	void SetCharInfo(HOMUN_DBINFO* in_pInfo);
	void InitProperty();
	void InitTimer(unsigned long in_Time);
	void InitConditionTime();
	void IsLevelUp();
	void UpdateHomunDBInfo(HOMUN_DBINFO* out_pInfo);
	void SetModifiedState(int in_State);
	void ResetModifiedState(int in_State);
	int EvolutionHomun();
	int IsEvolutionType();
	void StartUseSkill();
	int IsSkillUsable(unsigned short in_SKID);
	int IsSkillEnable(unsigned short in_SKID, int in_Level, CCharacter* in_cpTarget);
	short GetSKLevel(unsigned short in_SKID);
	void UpgradeSKLevel(unsigned short in_SKID);
	CPC* GetOwner();
	int GetSP();
	virtual int GetMaxHP();
	virtual int GetMaxSP();
	short GetStrValue();
	virtual short GetDexValue();
	short GetVitValue();
	virtual short GetIntValue();
	short GetAgiValue();
	int GetLukValue() const { return m_characterInfo.LukAmount + m_characterInfo.Luk; }
	int GetFullness();
	int GetRelation();
	void ProcessEffect_ATK(CCharacter* in_cpTarget, int& io_Damage, int in_IsRangeAttack, int in_Par);
	virtual bool GetInvincibleTimeInfo(int in_SKID);
	short GetJobType();
	short GetRelationGrade(short in_Relation);
	virtual void NotifyStatusAmount(unsigned short in_Type, int in_Amount);
	virtual bool ApplyStatusAmount(unsigned short in_Type, int& io_Amount);

private:
	virtual void InitCore();
	virtual int IsRechargeTime();
	void ApplyLevelStatWeight();
	virtual int GetMagicAttPower();
	virtual int GetDefencePoint();
	virtual int GetStatusDef();
	void NotifyParameter(const int in_VarID, const __int64 in_Count) const;
	void UpdateMagicItemDefPower();
	virtual int GetStatusMagicDef();
	virtual int GetItemMagicDef();
	int GetMATKPoint_Client() const;
	int GetMDEF_Client();

public:  // data (private in the base build)
	struct
	{
		int minimum;
		int maximum;
	} m_MATK;  // +0x820

private:
	virtual int GetItemAttPower();
	virtual int GetStatusAttPower();
	int GetItemPowerMin();
	int GetItemPowerMax();
	int GetStatusMagicPower();
	int GetMagicItemPowerMin();
	// OFFSET: 0x0058D0E2
	// FUNCTION: fn_08405
	int GetMagicItemPowerMax()
	{
		return (GetLukValue() + GetIntValue() + GetDexValue()) / 2;
	}
	virtual short GetAvoidPercent_Client();
	void CheckState(unsigned long in_Time);
	void SaveCharInfo(int in_Type);
	void DeleteCharInfo(int in_Type);
	int AddSkill(unsigned short in_SKID, HO_SKINFO* in_pInfo, bool in_bNotify, int in_Par);
	HO_SKINFO* GetSkill(unsigned short in_SKID);
	void NotifyAllSKInfo();
	void NotifySKInfo(unsigned short in_SKID, int in_Par);
	void ChkAllEnableSkill();
	void ApplyPassiveSkill(unsigned short in_SKID, short in_Level);
	void AddFinalSkill();
	void OnChangedHP();
	void OnChangedSP();
	void OnFeed(CPC* in_cpOwner);
	void OnADD_EXP(CCharacter* in_cpSender, int in_Exp);  // these five names ours, after the mercenary's
	void OnSHARE_EXP(CCharacter* in_cpSender, int in_Exp);
	void OnADD_JOBEXP(CCharacter* in_cpSender, int in_Exp);
	void OnSHARE_JOBEXP(CCharacter* in_cpSender, int in_Exp);
	void OnAddOwnerExp(CCharacter* in_cpSender, int in_Exp);
	void ModifyFullness(int in_Amount);
	void ModifyRelationship(float in_Amount);
	void SendProperty();
	void SetInvincibleTimeInfo(unsigned long in_Time, int in_SKID);
	void SetBodyStateTimeInfo(unsigned long in_Par1, unsigned long in_Par2, int in_Par3);
	short GetATKPoint_Client();
	short GetCRI_Client();
	short GetDEF_Client();
	short GetATKTime_Client();
	int GetFullnessGrade(int in_Fullness);
	int GetRecoverSPD_HP();
	int GetRecoverSPD_SP();
	int GetEmotion_Feed(int in_Par1, int in_Par2);
	void UpdateStatusATKpower();
	void UpgradeStatus_LevelUp();
	void OPSkillToSelf(int in_SKID, int in_Level, int in_Par);
	void ATKSkillToChar(int in_SKID, int in_Level, int in_TargetAID);
	int SK_LIF_Heal(CPC* in_cpOwner, const MSG_TYPE4_FIVEDWORD& in_Msg);
	int SK_LIF_Avoid(CPC* in_cpOwner, MSG_TYPE4_FIVEDWORD* in_pMsg);
	int SK_LIF_Change(CPC* in_cpOwner, MSG_TYPE4_FIVEDWORD* in_pMsg);
	int SK_AMI_Castle(CPC* in_cpOwner);
	int SK_AMI_Defence(CPC* in_cpOwner, MSG_TYPE4_FIVEDWORD* in_pMsg);
	int SK_AMI_BloodLust(CPC* in_cpOwner, MSG_TYPE4_FIVEDWORD* in_pMsg);
	int SK_FLI_Fleet(CPC* in_cpOwner, MSG_TYPE4_FIVEDWORD* in_pMsg);
	int SK_FLI_Speed(MSG_TYPE4_FIVEDWORD* in_pMsg);
	int SK_VAN_Chaotic(CPC* in_cpOwner, MSG_TYPE4_FIVEDWORD* in_pMsg);
	int SK_VAN_Explosion(CPC* in_cpOwner, MSG_TYPE4_FIVEDWORD* in_pMsg);

public:  // data (private in the base build)
	CPollTimer m_timerF;  // +0x828
	CPollTimer m_timerHunger;  // +0x830
	CPollTimer m_timerState;  // +0x838
	int m_modified;  // +0x840
	int m_fullGrade;  // +0x844
	int m_fullness;  // +0x848
	float m_relation;  // +0x84c
	int m_SKPoint;  // +0x850
	std::map<unsigned short, HO_SKINFO> m_skill;  // +0x854
	struct EXTInfo
	{
		short DEF;
	} m_EXTInfo;  // +0x864
};
