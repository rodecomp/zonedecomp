// CCharacter (Character.cpp, base build PDB): what players, NPCs, items and skills on a map have in common: the
// factor variables the effect states set, the instant variables, the command queue, the neighbor cache and the map.
// Its virtual functions are in vftable order with the PDB's signatures; the trivial ones the base build emits from
// other modules (Item.obj, PC.obj) are the header's, the others Character.cpp's.
#pragma once

#include <list>
#include <vector>
#include "Client.h"
#include "FactorVAR.h"
#include "CInstantVar.h"
#include "NeighborCache.h"
#include "MSGpar.h"
#include "AegisBuilds.h"

class CITZMsg;
class CMapRes;
struct MSG_TYPE_SKILLDATA;

// COMMAND_QUEUE (base build PDB): a command a character runs at its time
struct COMMAND_QUEUE
{
	unsigned long commandID;
	unsigned long executionTime;
	unsigned long sender;
	unsigned long par1;
	unsigned long par2;
	unsigned long par3;
	unsigned long par4;
	unsigned long par5;
	unsigned long par6;
	MSGpar::CVar par7;
	__int64 m_unknown28;  // cleared by the constructor (0x496534); the record has 0x30 bytes (0x427a31); no reader found

	COMMAND_QUEUE();
	~COMMAND_QUEUE() {}  // not trivial: vectors of it are copied item by item (0x47ca8c)
};

// par1..par6 zeroed, par7 reset from a temporary;
// commandID, executionTime and sender are left unset as in the base
inline COMMAND_QUEUE::COMMAND_QUEUE()
{
	par1 = 0;
	par2 = 0;
	par3 = 0;
	par4 = 0;
	par5 = 0;
	par6 = 0;
	m_unknown28 = 0;
	par7 = MSGpar::CVar();
}

class CCommandQueueList
{
public:
	typedef std::list<COMMAND_QUEUE>::iterator iterator;

	/* 0000 */ std::list<COMMAND_QUEUE> m_List;

	// INLINED
	CCommandQueueList() {}
	// OFFSET: 0x00684E7C
	// FUNCTION: fn_16139
	~CCommandQueueList() { m_List.clear(); }
	// INLINED
	iterator begin() { return m_List.begin(); }
	// INLINED
	iterator end() { return m_List.end(); }
	// INLINED
	iterator erase(iterator in_Pos) { return m_List.erase(in_Pos); }
	// INLINED
	void push_back(const COMMAND_QUEUE& in_Command) { m_List.push_back(in_Command); }
	// FOLDED: fn_01338
	void DisableCommand(unsigned long in_CommandID)
	{
		for (iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			if (iter->commandID == in_CommandID)
				iter->executionTime = 0;
		}
	}
};

// ASB6 0x6538f4 to 0x653b1f (class names from its RTTI, member names ours): functions by effect state, called with the
// character when a hit has taken its HP (CPC::DispatchCommand 0x441341, CNPCStateUpdater::DispatchInput 0x50b4a8)
class NTriggerSet
{
public:
	virtual void Init() = 0;
	virtual ~NTriggerSet() {}
};

class CTriggerSetAttackedIn : public NTriggerSet
{
public:
	typedef void (*FUNC)(CCharacter* in_cpChar);
	struct lcData
	{
		bool operator==(const lcData& in_rhs) const { return id == in_rhs.id; }
		lcData(const int in_ID, FUNC in_Func) : id(in_ID), func(in_Func) {}
		virtual ~lcData() {}  // 0x6538d4
		int id;
		FUNC func;
	};

	CTriggerSetAttackedIn();  // 0x6538f4
	virtual void Init() { m_List.clear(); }  // 0x65397b
	virtual ~CTriggerSetAttackedIn();
	void Add(const int in_ID, FUNC in_Func);  // 0x6539d2
	void Remove(const int in_ID);  // 0x653a4f
	void Call(CCharacter* in_cpChar);  // 0x653ad1

private:
	std::vector<lcData> m_List;
};
// ASB7's second set, of the same code: hits without a skill (its own class by its RTTI)
class CTriggerSetNormalAttackedIn : public NTriggerSet
{
public:
	typedef void (*FUNC)(CCharacter* in_cpChar);
	class lcData
	{
	public:
		bool operator==(const lcData& in_rhs) const { return id == in_rhs.id; }
		lcData(const int in_ID, FUNC in_Func) : id(in_ID), func(in_Func) {}
		// OFFSET: 0x00722C81
		// FUNCTION: fn_20180
		virtual ~lcData() {}
		int id;
		FUNC func;
	};

	CTriggerSetNormalAttackedIn();
	virtual void Init() { m_List.clear(); }
	virtual ~CTriggerSetNormalAttackedIn();
	void Add(const int in_ID, FUNC in_Func);
	void Remove(const int in_ID);
	void Call(CCharacter* in_cpChar);

private:
	std::vector<lcData> m_List;
};

class CCharacter : public CClient
{
public:
	struct CHARACTER_PROPERTY_INFO
	{
		int bodyState;
		int healthState;
		int armor;
		int currentProperty;
		int attack;
		int effectState;
	};
	// ASB7's slots 0x18 to 0x2c; the bodies here do nothing
	// FOLDED: fn_00642
	virtual void OnThirdJobSkillAttackToCharacter(unsigned short, int, MSG_TYPE_SKILLDATA*, MSGpar::CVar) {}
	// FOLDED: fn_00642
	virtual void OnThirdJobSkillOperateToCharacter(unsigned short, int, MSG_TYPE_SKILLDATA*, MSGpar::CVar) {}
	// OFFSET: 0x00410CF7
	// FUNCTION: fn_00632
	virtual void OnThirdJobSkillToGround(unsigned short, MSG_TYPE_SKILLDATA*, MSGpar::CVar) {}
	// OFFSET: 0x00429E9D
	// FUNCTION: fn_01350
	virtual const char* GetNamePtr() const { return "unknown"; }  // CActor's in the older builds
	virtual void RecycleInit();
	// FOLDED: fn_01348
	virtual bool GetInvincibleTimeInfo(int) { return false; }
	int GetInstantVar(const CInstantVar::enumVAR in_Var) { return m_InstantVar(in_Var); }
	void SetInstantVar(const CInstantVar::enumVAR in_Var, const int in_Value) { m_InstantVar(in_Var, in_Value); }
	virtual int GetWeaponProperty(int position, int isArrowProperty);
	virtual void AddErrorCnt(const char* filename, const int line, const unsigned long count, const unsigned long time);
	CCharacter();
	virtual ~CCharacter();
	// FOLDED: fn_01344
	virtual bool IsActor() { return false; }
	virtual void Init();
	// OFFSET: 0x00429FF5
	// FUNCTION: fn_01356
	virtual int GetType() { return m_type; }
	// OFFSET: 0x00429E88
	// FUNCTION: fn_01345
	virtual int GetClientType() { return GetType(); }
	CMapRes* GetMapRes() { return m_mapRes; }
	virtual int IsItPossible(int property);
	virtual int IsSiegeMode();
	virtual unsigned long GetAccountID() = 0;
	virtual int OnMsg(CCharacter* sender, CCharacter* receiver, unsigned long msgID, int par1, int par2, int par3,
		MSGpar::CVar par4);
	virtual int GetParameterValue(unsigned short id, int& value);
	virtual PARAMVALUE GetParameterValue64(unsigned short id);  // ASB7 slot 19, name ours: experience in 64 bits
	virtual void UpdateParameterValue(unsigned short id, PARAMVALUE value);
	virtual void InsertCommand(COMMAND_QUEUE* command) = 0;
	virtual void CheckCommandQueue() = 0;
	virtual void DisableCommand(unsigned long commandID);
	virtual COMMAND_QUEUE* SearchCommand(unsigned long commandID);
	virtual int IsMyArea(CCharacter* ch, int range) = 0;
	virtual unsigned long GetState();
	virtual int GetScale();
	virtual int IsTarget(CCharacter* ch, unsigned long flag) = 0;
	virtual int IsDamageMotionPossible();
	// FOLDED: fn_00180
	virtual int IsRightProperty(int property) { return 0; }
	virtual int IsAvoidable(int race, int _class, int level);
	virtual int IsInitingState();
	virtual int IsLucky();
	// FOLDED: fn_01372
	virtual void OnShowEffect(int effect) {}
	// FOLDED: fn_00632
	virtual void OnShowEffect3(int effect, __int64 numdata) {}
	// FOLDED: fn_01372
	virtual void OnShowScript(const char* script) {}
	void MultiCast(char* buf, int len, int in_range = 18);  // 0x686166
	int IsDirectPath(CCharacter* ch, int isClientPath);
	// FOLDED: fn_01346
	virtual int GetEffectState() { return 0; }
	std::vector<CCharacter*>* GetSectionList();
	void SetSectionList(std::vector<CCharacter*>* sectionList);
	// FOLDED: fn_01349
	virtual void OnMsgFromItemServer(unsigned long par1, CITZMsg* msg) {}
	// FOLDED: fn_01347
	virtual int GetEffective(int index, int defaultValue) { return 0; }
	// OFFSET: 0x0042BA55
	// FUNCTION: fn_01381
	virtual bool SetEffective(int index, int time, int val1, int val2, int val3, bool isSendClient , bool in_isEnter = false, int in_TotalMS = -1) { return 0; }
	// FOLDED: fn_01385
	virtual int UpdateEffective(int index, int val, int defaultValue) { return 0; }
	// FOLDED: fn_01349
	virtual void ResetEffective(int index, int defaultValue) {}
	// FOLDED: fn_01349
	virtual void GetModifiedHealAmount(__int64& amount, int in_unknown = 0) {}
	bool IsBattleFieldMode();
	// FOLDED: fn_01344
	virtual char GetCampID() { return 0; }
	// FOLDED: fn_01372
	virtual void SetCampID(char campID) {}
	bool IsTargetInBattleField(CCharacter* target, unsigned long flag, int& isEnemy);

	// the factor variables (FactorVAR.h), +0x28
	// ASB7's order (constructor 0x683699). Names of what the other builds don't have are ours, after what reads it
	CTriggerSetAttackedIn m_attackedEvent;  // +0x28
	CTriggerSetNormalAttackedIn m_normalAttackedEvent;  // +0x38: hit without a skill
	std::vector<NTriggerSet*> m_events;  // +0x48
	FactorVAR::SUMHISTORYvar m_asb6Fvar4c;  // +0x54: the resistance to a race changed by Anti-Material Blast
	FactorVAR::MAXHISTORYvar m_fvarmh_Physics_Damage_INC_Percent;  // +0x68: 0x5763cf
	FactorVAR::MAXHISTORYvar m_fvarmh_Physics_Damage_DEC_Percent;  // +0x7c
	FactorVAR::SUMHISTORYvar m_fvarshistory_Magic_Damage_INC_Percent;  // +0x90
	FactorVAR::SUMHISTORYvar m_fvarshistory_Magic_Damage_DEC_Percent;  // +0xa4
	FactorVAR::SUMvar m_fvars_MaxItemWeight_INC_Amount;  // +0xb8: 0x7090ec
	FactorVAR::BOOLvar m_fvarb_BODYSTATE_FREEZING_Cancel;  // +0xc8
	FactorVAR::BOOLvar m_fvarb_BODYSTATE_STUN_Cancel;  // +0xd8
	FactorVAR::BOOLvar m_fvarb_BODYSTATE_SLEEP_Cancel;  // +0xe8
	FactorVAR::BOOLvar m_fvarb_HEALTH_POISON_Cancel;  // +0xf8
	FactorVAR::BOOLvar m_fvarb_HEALTH_CURSE_Cancel;  // +0x108
	FactorVAR::BOOLvar m_fvarb_HEALTH_SILENCE_Cancel;  // +0x118
	FactorVAR::BOOLvar m_fvarb_HEALTH_CONFUSION_Cancel;  // +0x128
	FactorVAR::BOOLvar m_fvarb_HEALTH_BLIND_Cancel;  // +0x138
	FactorVAR::BOOLvar mfvarb_RNG_Physics_ATKED_Cancel;  // +0x148
	FactorVAR::BOOLvar mfvarb_Skill_ATKED_Cancel;  // +0x158
	FactorVAR::MAXvar mfvarm_Melee_Physics_ATKED_Cancel_Percent;  // +0x168
	FactorVAR::MAXvar mfvarm_Magic_ATKED_Cancel_Percent;  // +0x178
	FactorVAR::MAXvar m_fvarm_Item_DEF_INC_Percent;  // +0x188
	FactorVAR::MAXvar m_fvarm_Item_DEF_DEC_Percent;  // +0x198
	FactorVAR::SUMvar m_fvars_Item_DEF_INC_Amount;  // +0x1a8
	FactorVAR::MAXvar m_fvarm_Status_DEF_INC_Percent;  // +0x1b8
	FactorVAR::SUMvar m_fvars_Status_DEF_INC_Amount;  // +0x1c8
	FactorVAR::BOOLvar m_fvarb_HEALTH_BLOODING_Cancel;  // +0x1d8
	FactorVAR::BOOLvar m_fvarb_BODYSTATE_STONECURSE_Cancel;  // +0x1e8
	FactorVAR::MAXvar m_fvarm_Move_Speed_DEC_Percent;  // +0x1f8
	FactorVAR::INDvar m_fvarind_Appoint_Skill_MATK_Percent;  // +0x208
	FactorVAR::INDHISTORYvar m_fvarindhistory_Appoint_Skill_Change_Property;  // +0x214
	FactorVAR::INDMAXHISTORYvar m_fvarindmaxhistory_UseSkill_ConsumItem_CancelPermil;  // +0x220
	FactorVAR::SUMHISTORYvar m_fvarshistory_ItemMATK_Amount;  // +0x22c
	FactorVAR::INDSUMHISTORYvar m_fvarindsumhistory_GlobalPostDelay_Percent;  // +0x240
	FactorVAR::SUMvar m_fvars_Item_MDEF_INC_Amount;  // +0x24c
	FactorVAR::MAXvar m_fvarm_Item_MDEF_INC_Percent;  // +0x25c
	FactorVAR::MAXvar m_fvarm_Item_MDEF_DEC_Percent;  // +0x26c
	FactorVAR::INDMINHISTORYvar m_fvarindminhistory_UseSkill_SPcost_Percent;  // +0x27c
	FactorVAR::HISTORYvar m_fvarh_ATK_Property;  // +0x288
	FactorVAR::SUMHISTORYvar m_fvarshistory_INC_ItemATK_Percent;  // +0x29c
	FactorVAR::SUMHISTORYvar m_fvarshistory_ItemATK_Amount;  // +0x2b0
	FactorVAR::SUMvar m_fvars_FinalDamage_DEC_Amount;  // +0x2c4
	FactorVAR::SUMHISTORYvar m_asb6Fvar320;  // +0x2d4
	FactorVAR::PassiveSKHPSPRecovery m_fvarPassiveSKHPRecovery;  // +0x2e8
	FactorVAR::PassiveSKHPSPRecovery m_fvarPassiveSKSPRecovery;  // +0x300
	FactorVAR::SUMHISTORYvar m_fvarshistory_NearPhysicsAtkPercent;  // +0x318
	FactorVAR::BOOLvar m_fvarb_WearTakeOff_Forbid;  // +0x32c
	FactorVAR::BOOLvar m_fvarb_MoveBlock;  // +0x33c
	FactorVAR::BOOLvar m_fvarb_SkillUseBlock;  // +0x34c
	FactorVAR::BOOLvar m_fvarb_ItemUseBlock;  // +0x35c
	FactorVAR::BOOLvar m_fvarb_MeleeAtkBlock;  // +0x36c
	FactorVAR::BOOLvar m_fvarb_ItemMoveBlock;  // +0x37c: no item is picked up or dropped
	FactorVAR::BOOLvar m_asb6Fvar400;  // +0x38c
	FactorVAR::INDvar m_asb6Fvar418;  // +0x39c
	FactorVAR::MINvar m_fvarmin_SetNumDEF;  // +0x3a8: the status part only; the items' is +0x3c8
	FactorVAR::MINvar m_fvarmin_SetNumMDEF;  // +0x3b8
	FactorVAR::MINvar m_fvarmin_SetNumItemDEF;  // +0x3c8
	FactorVAR::MINvar m_fvarmin_SetNumItemMDEF;  // +0x3d8
	FactorVAR::BOOLvar m_fvarb_HideFromMonster;  // +0x3e8: monsters don't look for this one and lose it (0x561447)
	FactorVAR::MAXvar m_fvarm_Move_Speed_INC_Percent;  // +0x3f8: 0x4892ed, 0x53fffa
	// what items give against and for a property, a race, a class and a size: in the player's battle data in the older
	// builds. The limits (r: [ITEM] "Option Restrictions") are set in the constructor
	FactorVAR::INDvar_Restrict m_fvarind_AttackedDamagePercent_Property;  // +0x408: -r; SetDamagePercent_PROP type 0
	FactorVAR::INDvar_Restrict m_fvarind_AttackedMDamagePercent_Property;  // +0x418: -r; 0x4e944d type 0
	FactorVAR::INDvar m_fvarind_AttackDamagePercent_Property;  // +0x428: type 1
	FactorVAR::INDvar m_fvarind_AttackMDamagePercent_Property;  // +0x434: type 1
	FactorVAR::INDvar m_fvarind_MagicDamagePercent_Property;  // +0x440
	FactorVAR::INDvar_Restrict m_resistByProperty;  // +0x44c: r; an array of CActor's in the older builds
	FactorVAR::INDvar_Restrict m_fvarind_MeleeTolerance_Property;  // +0x45c: r
	FactorVAR::INDvar_Restrict m_fvarind_MagicTolerance_Property;  // +0x46c: r
	FactorVAR::INDvar m_fvarind_IgnoreDEFCount_Race;  // +0x47c: the races' fields by number in 0x4a019c (Set) and 0x48b0b1 (Get)
	FactorVAR::INDvar m_fvarind_ComaPercent_Race;  // +0x488
	FactorVAR::INDvar m_fvarind_SPAmount_Kill_Race;  // +0x494
	FactorVAR::INDvar_Restrict m_fvarind_PlusDamageSelf_Race;  // +0x4a0: -r
	FactorVAR::INDvar m_fvarind_PlusEXPPercent_Race;  // +0x4b0
	FactorVAR::INDvar m_fvarind_PlusCRIPercent_Race;  // +0x4bc
	FactorVAR::INDvar m_fvarind_PlusMDamagePercent_Race;  // +0x4c8
	FactorVAR::INDvar m_fvarind_IgnoreMDEFPercent_Race;  // +0x4d4
	FactorVAR::INDvar m_fvarind_IgnoreDEFPercent_Race;  // +0x4e0
	FactorVAR::INDvar m_fvarind_SPAmount_Attack_Race[2];  // +0x4ec
	FactorVAR::INDvar m_fvarind_PlusDamage_Race;  // +0x504
	FactorVAR::INDvar_Restrict m_fvarind_Tolerance_Race;  // +0x510: r
	FactorVAR::INDvar_Restrict m_fvarind_AttackedDamagePercent_Scale;  // +0x520: -r
	FactorVAR::INDvar m_fvarind_AttackDamagePercent_Scale;  // +0x530
	FactorVAR::INDvar_Restrict m_fvarind_AttackedMDamagePercent_Scale;  // +0x53c: -r
	FactorVAR::INDvar m_fvarind_AttackMDamagePercent_Scale;  // +0x54c
	FactorVAR::INDvar_Restrict m_fvarind_AttackedDamage_Class;  // +0x558: -r
	FactorVAR::INDvar m_fvarind_AttackDamage_Class;  // +0x568
	FactorVAR::NonKeySUMvar m_fvars_DestroySP_Probability;  // +0x574
	FactorVAR::NonKeySUMvar m_fvars_DestroySP_Percent;  // +0x57c
	FactorVAR::NonKeySUMvar m_fvars_SPAmount_Action;  // +0x584
	FactorVAR::NonKeySUMvar m_fvars_PerfectDodge;  // +0x58c
	FactorVAR::NonKeySUMvar_Restrict m_fvars_AttackedDamagePercent_RNG;  // +0x594: -r
	FactorVAR::NonKeySUMvar m_fvars_AttackDamagePercent_RNG;  // +0x5a0
	FactorVAR::NonKeySUMvarArray m_fvars_ResistHandicapState;  // +0x5a8
	FactorVAR::NonKeySUMvarArray_Restrict m_fvars_AttackedWeaponPowerPercent_Race;  // +0x5b4: -r
	FactorVAR::NonKeySUMvar_Restrict m_fvars_AttackedRangeWeaponPowerPercent;  // +0x5c4: -r
	FactorVAR::NonKeySUMvar m_fvars_AttackRangeWeaponPowerPercent;  // +0x5d0
	/* 05D8 */ FactorVAR::BOOLvar m_fvarb_ImmuneProperty_Nothing;
	/* 05E8 */ FactorVAR::BOOLvar m_fvarb_ImmuneProperty_Water;
	/* 05F8 */ FactorVAR::BOOLvar m_fvarb_ImmuneProperty_Ground;
	/* 0608 */ FactorVAR::BOOLvar m_fvarb_ImmuneProperty_Fire;
	/* 0618 */ FactorVAR::BOOLvar m_fvarb_ImmuneProperty_Wind;
	/* 0628 */ FactorVAR::BOOLvar m_fvarb_ImmuneProperty_Poison;
	/* 0638 */ FactorVAR::BOOLvar m_fvarb_ImmuneProperty_Saint;
	/* 0648 */ FactorVAR::BOOLvar m_fvarb_ImmuneProperty_Darkness;
	/* 0658 */ FactorVAR::BOOLvar m_fvarb_ImmuneProperty_Telekinesis;
	/* 0668 */ FactorVAR::BOOLvar m_fvarb_ImmuneProperty_Undead;
	/* 0678 */ FactorVAR::BOOLvar m_fvarb_DamageHeal1;
	/* 0688 */ FactorVAR::BOOLvar m_fvarb_DamageHeal2;
	/* 0698 */ FactorVAR::BOOLvar m_fvarb_DamageHeal3;
	FactorVAR::NonKeySUMvar m_fvars_Clairvoyance;  // +0x6a8
	std::vector<FactorVAR::Fvar*> m_fvars;  // +0x2ec: all of the above, for RecycleInit

	CInstantVar m_InstantVar;  // +0x2fc
	CHARACTER_PROPERTY_INFO m_characterPInfo;  // +0x310
	int m_type;  // +0x328
	CCommandQueueList m_commandQueue;  // +0x32c
	CNeighborCache m_neighborCache;  // +0x338
	CMapRes* m_mapRes;  // +0x370
	std::vector<CCharacter*>* m_sectionList;  // +0x374
};
void ConstraintReflectDamage(CCharacter* const in_cpCharacter, int& io_Damage);
