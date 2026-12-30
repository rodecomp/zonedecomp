// CActor (Actor.cpp, base build PDB, 0x4d4 bytes): what players and NPCs share beyond CCharacter: effective states,
// handicap (health) and body states, status amounts, the actor's scheduler. It overrides CCharacter's effective-state
// functions (slots 32-36) and adds the virtual functions of slots 39-93 (vftable order, the PDB's signatures).
#pragma once
#include "AegisBuilds.h"

#include <map>
#include <set>
#include <memory>
#include "Character.h"
#include "PosInfo.h"
#include "CharBuff.h"
#include "ActorScheduler.h"
#include "EFFECTIVE_INFO.h"
#include "AmountValue.h"

class CSkillTypeInfo;
struct ATTACK_INFO;
struct SKILLATTACK_MSG;
struct MSG_TYPE_SKILLDATA;
struct MSG_TYPE1_TWODWORD;
struct EFFECTIVE_INFO;
struct EFFECTIVE_INFO_COPY;
namespace ActorScheduler
{
class CTask;
}
namespace SKcastingTMvarStuff
{
class CItem;
class CIdentity;
}

class CActor : public CCharacter
{
public:
	// --- end pcfx72 additions ---
	// --- formula48 additions ---
	friend class CPCFormula_SkillAttackSupport;  // calls the protected GetPlusPropertyDamage
	friend class CNPCFormula_SkillAttackSupport;  // idem
	// --- end npc32 additions ---
	enum SKILL_RETURN
	{
		SKILL_RETURN_UNKNOWN = 0,
		SKILL_RETURN_FAIL_CONDITION = 1,
		SKILL_RETURN_FAIL = 2,
		SKILL_RETURN_SUCCESS = 3,
		SKILL_RETURN_FAILED_POSTDEALY = 4,
	};
	// ASB7's slots 0xb8 to 0xc0, names ours. The first has 64 bits for the damage and passes on 32 (0x4a7d84)
	// OFFSET: 0x0056D3F5
	// FUNCTION: fn_07602
	virtual void OnNotifySkillAction(CCharacter*, CCharacter*, CCharacter*, PARAMVALUE, short, short, unsigned short, int) {}
	// FOLDED: fn_00643
	virtual void OnProcessEffectATK(CCharacter*, int, int, int, int) {}
	// FOLDED: fn_00123
	virtual bool IsPushable(int in_Flag) { return true; }
	virtual int GetSPcostForSkill(const int, const int, const int, CSkillTypeInfo*);  // vt+0x9c
	virtual int ModifyVariableSKcastingTM(const int, const int);
	virtual void VariableSKcastingTMPropertyAmountAdd(std::tr1::shared_ptr<SKcastingTMvarStuff::CItem>&);
	virtual void VariableSKcastingTMPropertyPermillAdd(std::tr1::shared_ptr<SKcastingTMvarStuff::CItem>&);
	virtual void VariableSKcastingTMPropertyAmountRemove(const SKcastingTMvarStuff::CIdentity&);
	virtual void VariableSKcastingTMPropertyPermillRemove(const SKcastingTMvarStuff::CIdentity&);
	virtual int ModifyFixedSKcastingTM(const int, const int);
	virtual void FixedSKcastingTMPropertyAmountAdd(std::tr1::shared_ptr<SKcastingTMvarStuff::CItem>&);
	virtual void FixedSKcastingTMPropertyPermillAdd(std::tr1::shared_ptr<SKcastingTMvarStuff::CItem>&);
	virtual void FixedSKcastingTMPropertyAmountRemove(const SKcastingTMvarStuff::CIdentity&);
	virtual void FixedSKcastingTMPropertyPermillRemove(const SKcastingTMvarStuff::CIdentity&);
	unsigned long GetHealthStateRemainMS(int in_State) const;
	unsigned long GetBodyStateRemainMS(int in_State) const;
	virtual short GetHealthState();
	virtual void ResetHealthState(short);
protected:
	virtual void SetEffectStateTimeInfo(unsigned long, int) = 0;  // vt+0xd4
public:
	virtual void ResetEffectState(int) = 0;  // vt+0xd8 (protected in the PDB; CCharacterMgr calls it)
protected:
	virtual void SetEffectState(int) = 0;
public:
	int GetStateDBFmt(unsigned char* out_pBuffer, const int in_MaxLength) const;
	void SetStateDBFmt(const unsigned char* in_pData, const int in_Length);  // Actor.cpp, no source
	virtual void ReduceSPByUseSkill(int);  // vt+0xe0
	virtual bool IsExistItem(int, int, bool);
	virtual bool ConsumeItemByUseSkill(int, int, bool);
	virtual short GetAttackSuccessPercent(CCharacter*, const int, int);
	virtual int GetAttackFinalDamage(ATTACK_INFO*);
	virtual int SkillAttack(SKILLATTACK_MSG*, int, int, const bool);
	virtual short SplashAttack(__int64, short, short, int, int, int, unsigned long, void*, __int64, int);  // 0x56ec5d
	virtual int SplashAttack2(int, PosInfo, int, int, int, MSG_TYPE1_TWODWORD*, int, int, PosInfo*);
	// called on the source: `this` is in the first stack slot at every call
	int SetHandicapState(int in_State, CCharacter* in_cpTarget, int in_Time, int in_Delay, unsigned long in_Val1,
		int in_Val2, int in_Val3);  // Actor.cpp
	bool ResetHandicapState(CActor* in_cpTarget, int in_State);  // Actor.cpp
	const unsigned long GetHandcapStateRemainTime(int in_State);  // Actor.cpp, no source
	bool IsHandicapState(int in_State);  // Actor.cpp, no source
	int GetCountInArea(int, int, int, int, int, int);
	virtual int GetModifiedTargetItemDEF(CCharacter*);  // vt+0x100
	virtual int GetModifiedTargetStatusDEF(CCharacter*);
	virtual int GetModifiedTargetItemMDEF(CCharacter*);
	int GetModifiedTargetTotalDEF(CCharacter* in_cpTarget);  // Actor.cpp, no source
	int GetModifiedTargetTotalMDEF(CCharacter* in_cpTarget);
	virtual void ApplyExtraDEF(int&, CCharacter*);
	virtual void ApplyExtraMDEF(int&);
	virtual int GetModifiedDamageByTargetDEF(CCharacter*, const int, const int);
	virtual int GetModifiedDamageByTargetMDEF(CCharacter*, const int, const int);
private:
	virtual int GetModifiedTargetStatusMDEF2(CCharacter*);  // vt+0x11c
	virtual int GetModifiedTargetItemMDEF2(CCharacter*);
	virtual int GetModifiedTargetStatusDEF2(CCharacter*);
	virtual int GetModifiedTargetItemDEF2(CCharacter*);
public:
	virtual bool SetEffective(int, int, int, int, int, bool , bool in_isEnter = false, int in_TotalMS = -1);
	virtual int GetEffective(int, int);
	virtual int UpdateEffective(int, int, int);  // the new value
	virtual void ResetEffective(int, int);
	virtual void ResetAllEffective(int);  // vt+0x12c
	// ASB6 0x517fb0, vt+0x130 of CPC and CNPC: the time and values of an effective state, by value (name inferred)
	virtual EFFECTIVE_INFO_COPY GetEffectiveAll(int index) const;
	bool SetEffectiveCheckup(int index, int& time, int& val1, int& val2, int& val3);  // Actor.cpp
	void SetEffectiveComplete(int index, int time, int val1, int val2, int val3);  // Actor.cpp
	bool ResetEffectiveCheckup(int index, int defaultValue, EFFECTIVE_INFO* info);  // Actor.cpp
	void ResetEffectiveComplete(int index, int old1, int old2, int old3);  // Actor.cpp
	void UpdateEffectiveTime(int in_EfstID, int in_Time);  // Actor.cpp, no source
	EFFECTIVE_INFO* GetEffectiveInfo(int in_Index);  // Actor.cpp, no source
	__int64 IncInstantVar(const CInstantVar::enumVAR in_Var);  // 0x57721e, name ours
	void EndEffective(int in_Fields, int in_EfstID, unsigned long in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x56d398, name ours
	std::vector<int> GetDispellableEffectiveList() const;  // ASB6 0x51a675, name ours
	void ProcessAllEffective();
	virtual bool IsGroundEffective(int, int&, bool&);
	virtual void ProcessGroundEffective(int, int, bool);
	virtual void ProcessCheckEffective(int, EFFECTIVE_INFO*);
	virtual void SetOnShowEFST(int);
	virtual void SetOffShowEFST(int);
	virtual void GetModifiedHealAmount(__int64& io_Amount, int in_unknown = 0);  // 0x56c76a doesn't read the second
	void GetModifiedSPHealAmount(__int64& io_Amount);  // Actor.cpp, no source
	virtual void OnChangeStatusAmount(int, unsigned short, unsigned long, int);  // vt+0x144
	virtual void NotifyStatusAmount(unsigned short, int);
	void ResetStatusAmount(unsigned short in_ID, unsigned short in_Flag);  // Actor.cpp, no source
	void ProcessStatusAmount();
	bool GetPushedPosition(PosInfo in_From, PosInfo in_To, int in_Distance, PosInfo& out_Pos);  // Actor.cpp, no source
	void BeginSkillPostDelay(unsigned short, int);
	void BeginSkillSinglePostDelay(unsigned short, int);
	void BeginSkillGlobalPostDelay(unsigned short, int);
	virtual void SetSkillSinglePostDelay(unsigned short, unsigned long);
protected:
	int GetPlusPropertyDamage(CCharacter* attacker, int property, int value);
	int GetModifyAttackPowerByEffective_Variation(CCharacter* attacker, int property, int value);
public:
	virtual int GetAdditionalSkillSPCost(const int);
	int GetDirection(const PosInfo& in_Target, const PosInfo& in_Pos) const;  // Actor.cpp, no source
	void GetForwardPosition(int in_xPos, int in_yPos, int in_Dir, int in_Distance, PosInfo& out_Pos) const;  // Actor.cpp, no source
protected:
	virtual void Init();  // vt+0xc
public:
	void ValidTest_ItemUseBlock();
	void ValidTest_MoveBlock();  // Actor.cpp, no source
	void ValidTest_SkillUseBlock();
	void ValidTest_MeleeAtkBlock();
	void ValidTest_ChatBlock();
	void Process();
	void InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask> in_Task);
	void DeleteSchedule(unsigned long in_Identity);
	CActor();
	virtual ~CActor();
	// FOLDED: fn_00608
	virtual bool IsActor() { return true; }  // vt+0x1c
	SKILL_RETURN NPC_WIDECRITICALWOUND(int in_Level, CCharacter* in_cpTarget);  // 0x56f8f2
	SKILL_RETURN Actor_ThirdJobSkillAttackToCharacter(unsigned short in_SKID, CCharacter* in_Target,
		MSG_TYPE_SKILLDATA* in_Data, SKILLATTACK_MSG* in_Msg);  // ActorThirdJob.cpp
	SKILL_RETURN Actor_ThirdJobSkillOperateToCharacter(unsigned short in_SKID, CCharacter* in_Target,
		MSG_TYPE_SKILLDATA* in_Data);
	SKILL_RETURN Actor_ThirdJobSkillToGround(unsigned short in_SKID, MSG_TYPE_SKILLDATA* in_Data);
	void RK_DEATHBOUND_REFLECT(CCharacter* attacker, int& damage, LEFTDAMAGE& leftDamage);  // Actor3rd1_sun.cpp
	void KnockBack(CCharacter* in_Target, int in_Distance);
	virtual bool IsRightWeaponItemClass(short, short, short);  // vt+0x154
	void Broadcast_ZC_NOTIFY_SKILL2(int in_AID, unsigned short in_SKID, int in_Level);  // Actor.cpp, no source
	void SendDirect_ZC_NOTIFY_SKILL2(int in_TargetID, int in_SKID, int in_Level);  // ASB6 0x51c691; name ours
	virtual void SkillUseAck(unsigned short, unsigned short, bool, unsigned char);
protected:
	virtual void SetBodyStateImpl(const int);  // vt+0x15c
	virtual void ResetBodyStateImpl(const int);
public:
	virtual void DetectHidingCharacter(int, SKILLATTACK_MSG*, int, int, int);  // vt+0x164
	virtual int UpdateResistByProperty(const int, const int);
	void SetEffective_POISONINGWEAPON(int in_EfstID, CCharacter* in_cpSource, int in_Time);  // Actor3rd1_sun.cpp
	virtual short GetBodyState();  // vt+0x16c
private:
	SKILL_RETURN RK_SONICWAVE(CCharacter* in_Target, MSG_TYPE_SKILLDATA* in_Data, SKILLATTACK_MSG* in_Msg);
	SKILL_RETURN RK_DEATHBOUND(MSG_TYPE_SKILLDATA* in_Data);
public:
	friend class CPC;
	friend struct Small31Callers;  // the stand-in caller
	friend struct AegisPcjob45Calls;  // the stand-in caller
	friend struct AegisElem51Calls;  // the stand-in caller
private:
	SKILL_RETURN RK_WINDCUTTER(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN RK_IGNITIONBREAK(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN RK_DRAGONHOWLING(MSG_TYPE_SKILLDATA* in_Data);
	SKILL_RETURN RK_GIANTGROWTH(MSG_TYPE_SKILLDATA* in_Data);
	SKILL_RETURN GC_CLOAKINGEXCEED(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN GC_PHANTOMMENACE(const MSG_TYPE_SKILLDATA& in_Data);
	SKILL_RETURN GC_HALLUCINATIONWALK(const MSG_TYPE_SKILLDATA& in_Data);
	// the third jobs' skills (Actor3rd1_RuneKnight.cpp has Wind Cutter, Ignition Break and Sonic Wave, Actor3rd1_sun.cpp
	// Death Bound, Dragon Howling, Giant Growth, Cloaking Exceed and Phantom Menace; Hallucination Walk: no source yet)
	void ProcessEffective_ELECTRICSHOCKER();  // Actor3rd1_sun.cpp; called by ProcessAllEffective (Actor.cpp, no source)
public:
	bool IsFailStartUseSkill();
	void SetHandicapStateEFST(CCharacter* in_cpTarget, int in_EfstID, int in_Time, int in_Percent, int in_KeepTime);  // Actor.cpp, no source
	// the members (base build PDB offsets; protected there: public here, as the derived classes' friends read them)
	// the actors that have an effect because of this one (flash kick, soul unity); names ours
	std::map<unsigned long, std::set<unsigned long> > m_effectTargets;  // ASB7 +0x728
	std::map<int, int> m_MspdSlowPercentEfstList;  // +0x378
	std::map<int, int> m_MspdHastePercentEfstList;  // +0x388
	std::map<int, int> m_AspdSlowPercentEfstList;  // +0x398
	std::map<int, int> m_AspdHastePercentEfstList;  // +0x3a8
	int m_BodyStateValue;  // +0x3b8
	unsigned long m_BodyStateTime[3];  // +0x3bc
	unsigned long m_HealthStateTime[9][2];  // +0x3c8
	unsigned long m_HealthStateValue[9];  // +0x410
	std::map<int, unsigned long> m_effectStateTimeL;  // +0x45c
	std::map<int, EFFECTIVE_INFO> m_effectiveList;  // +0x46c
	std::map<int, std::map<unsigned short, AmountValue> > m_statusEffInfo;  // +0x47c
	CCharBuff m_charBuff2;  // +0x48c
	ActorScheduler::CScheduler m_Scheduler;  // +0x4c0
	enum { RESET_EFST_MAPMOVE = 14 };  // ResetAllEffective: name ours

	void InsertAddEffectTarget(unsigned long in_EfstID, unsigned long in_AID);  // 0x56cf8d: through the command queue
	void InsertRemoveEffectTarget(unsigned long in_EfstID, unsigned long in_AID);  // 0x56d75c
	void AddEffectTarget(unsigned long in_EfstID, unsigned long in_AID);  // 0x56cfeb
	void RemoveEffectTarget(unsigned long in_EfstID, unsigned long in_AID);  // 0x56d7ba
	int GetEffectTargetCount(unsigned long in_EfstID) const;  // 0x56b615
	void ResetEffectOfTargets(unsigned long in_EfstID);  // 0x56d81d
	void ResetEffectOfTargets();  // 0x56d99a, on leaving a map or the zone
	void ResetEffectOfTargetsByMapMove();  // 0x56da63, on changing the map; name ours
	void ResetAllEffectTargets();  // 0x56d8d1
	void InsertSetEffective(int in_EfstID, int in_Delay, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x56dec1

	// protected in the PDB (IAE); this is the target. The physics formulas call it too.
	friend class CNPCFormula_PhysicsSupport;
	friend class CPCFormula_PhysicsSupport;
	virtual void SetHealthStateTimeInfo(const int, const int, const int);
	virtual void SetHealthState(short) = 0;  // vt+0x174
};
