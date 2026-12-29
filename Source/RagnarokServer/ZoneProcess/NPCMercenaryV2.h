// CNpcMercenary (NPCMercenaryV2.h, base build PDB): a mercenary, a CNPC (0x87c bytes). NPCMercenaryV2.cpp is in
// source (npc42). The access of every method is the base build's (it is in the mangled names); the data members are
// public because rebuilt units read them.
#pragma once
#include <map>
#include <vector>
#include "NPC.h"
#include "CPollTimer.h"
#include "ENEMY_INFO.h"
#include "MSG_TYPE.h"
#include "PCBattleMercenary.h"
#undef GetJob  // winspool.h (through windows.h) would rename CNpcMercenary::GetJob to GetJobA

class CPC;
class CSkillTypeInfo;
struct SKILLINFO;

class CNpcMercenary : public CNPC
{
public:
	virtual int GetSPcostForSkill(const int in_SKID, const int in_Level, const int in_Par, CSkillTypeInfo* in_cpSKTypeInfo);

	enum
	{
		LIFE_TIME_SECOND = 1800,
		SK_BUFSIZE = 256,
		MAX_SKINFO_BUFF = 2048,
		LENGTH_TELEPORT_TO_OWNER = 15,
	};

	struct tagActiveSkillCount
	{
		enum
		{
			MAXCOUNT_SKIDTRAP = 10,
			MAXCOUNT_LANDMINE = 10,
			MAXCOUNT_SANDMAN = 10,
			MAXCOUNT_FREEZINGTRAP = 10,
		};
		int SKIDTRAP;
		int LANDMINE;
		int SANDMAN;
		int FREEZINGTRAP;
	};

	class Teleport
	{
	public:
		// Init, isCheckTime, SetActive and isActive are inline in the base build (no code of their own)
		// OFFSET: 0x00572A6E
		// FUNCTION: fn_07752
		void Init()
		{
			m_timer.Init(timeGetTime(), 3000);
			m_bActive = false;
		}
		bool isCheckTime(const unsigned long in_CurTM)
		{
			if (in_CurTM <= m_timer.m_tick)
				return false;
			m_timer.m_tick = m_timer.m_period + in_CurTM;
			return true;
		}
		void SetActive(const bool in_bActive) { m_bActive = in_bActive; }
		bool isActive() { return m_bActive; }

	private:
		CPollTimer m_timer;
		bool m_bActive;
	};

	class MERSkill
	{
	public:
		int m_SKID;
		int m_Level;
		int m_Type;
		MERSkill() : m_SKID(0), m_Level(0), m_Type(0) {}
		MERSkill(const int in_SKID, const int in_Level, const int in_Type) : m_SKID(in_SKID), m_Level(in_Level), m_Type(in_Type) {}
	};
	typedef std::map<int, MERSkill> SKILLCONTAINER;
	typedef SKILLCONTAINER::iterator SKILLCONTAINERITOR;

public:  // data (private in the base build)
	tagActiveSkillCount m_ActiveSkillCount;  // +0x810
	long m_ExpireTM;  // +0x820
	int m_SKPoint;  // +0x824
	int m_approval_monster_kill_counter;  // +0x828
	int m_total_call_number;  // +0x82c
	int m_faith2;  // +0x830
	bool m_bReady;  // +0x834
	CPollTimer m_timerState;  // +0x838
	unsigned long m_gageRefreshTime;  // +0x840
	unsigned long m_AttReqLastTime;  // +0x844
	unsigned long m_lastTargetAID;  // +0x848
	bool m_bDevotion;  // +0x84c
	std::vector<ENEMY_INFO> m_enemyInfo;  // +0x850
	Teleport m_Teleport;  // +0x860
	SKILLCONTAINER m_Skill;  // +0x86c

public:
	void PacketSend_ZC_MER_INIT();
	void PacketSend_ZC_MER_SKILLINFO_LIST();
	void PacketSend_ZC_DEVOTIONLIST(unsigned long in_AID, short in_Range);
	virtual void Send(const int len, char* buf);

private:
	virtual void InitCore();
	void OnTimer();

public:
	bool isEffectApply(const int in_EffectID);

private:
	MERSkill* GetSkill(const int in_SKID) const;
	bool IsSatisfySkill(const int in_SKID, const int in_Level) const;
	void ApplyPassiveSkill(const int in_SKID, const int in_Level);
	void ChkAllEnableSkill();

public:
	bool IsSkillUsable(const unsigned short in_SKID);
	bool IsSkillEnable(const int in_SKID, const int in_Level, CCharacter* const in_cpTarget);
	void StartUseSkill();
	virtual void ReduceSPByUseSkill(int in_SPCost);
	bool ParseEffectData(const int in_Length, const unsigned char* in_pData);
	int GetEffectDBFmt(const unsigned char* out_pBuffer, const int in_MaxLength);
	virtual int OnMsg(CCharacter* sender, CCharacter* receiver, unsigned long msgID, int par1, int par2, int par3,
		MSGpar::CVar par4);
	void OnADDSKILL(SKILLINFO* in_pSkillInfo);
	void OnATKSKILL_TOCHAR_MER(const int in_SKID, const int in_Level, const MSG_TYPE4_FIVEDWORD* in_pMsg);
	void OnGroundSkill_MER(const int in_SKID, const int in_Level, const MSG_TYPE5_SIXDWORD* in_pMsg);
	void UseSkillToCharacter_MER(const int in_SKID, const int in_Level, const MSG_TYPE4_FIVEDWORD* in_pMsg);
	void SPAttackSkillToCharacter_MER(const int in_SKID, const int in_Level, const MSG_TYPE4_FIVEDWORD* in_pMsg);
	void OperationSkillToSelf_MER(const int in_SKID, const int in_Level, const MSG_TYPE4_FIVEDWORD* in_pMsg);
	// the names are ours
	void EndEffect311(CCharacter* in_cpTarget);  // 0x57316d: skill 0x2031 ends the target's EFST 311
	void MER_CRASH(CCharacter* in_cpTarget, const MSG_TYPE4_FIVEDWORD* in_pData, SKILLATTACK_MSG* in_pMsg);  // 0x573088
	void MS_BOWLINGBASH(CCharacter* in_cpTarget, const MSG_TYPE4_FIVEDWORD* in_pData);  // 0x573220
	void OnADD_EXP(CCharacter* in_cpSender, const int in_Exp);
	void OnSHARE_EXP(CCharacter* in_cpSender, const int in_Exp);
	void OnADD_JOBEXP(CCharacter* in_cpSender, const int in_Exp, const int in_Par2, const int in_Par3);
	void OnSHARE_JOBEXP(CCharacter* in_cpSender, const int in_Exp);
	void OnKILLED(CCharacter* const in_cpSender, CCharacter* const in_cpTarget);
	void OnHEAL_HP(const int in_Amount);
	void OnHEAL_SP(const int in_Amount);
	void OnTIME_BODYSTATE(const unsigned long in_Par1, const unsigned long in_Par2, const int in_Par3);
	void OnTIME_HEALTHSTATE(const int in_Par1, const int in_Par2, const int in_Par3);
	void OnDEVOTIONLIST_REMOVE(const int in_AID);
	void OnBLESSING_FROM_ACOLYTE(int in_Par1, int in_Par2);

private:
	void ChangeHP(const int in_Amount);
	void ChangeSP(const int in_Amount);
	void ChangeFAITH(const int in_Amount);
	void BroadcastHP();

public:
	void OnEmployTimeExpire();
	void SetBodyStateTimeInfo(unsigned long in_Par1, unsigned long in_Par2, int in_Par3);
	virtual void OnDead(unsigned long killer , int in_unknown1 = 0, int in_unknown2 = 0);
	virtual void UpdateParameterValue(unsigned short id, PARAMVALUE value);
	virtual bool OpSKToChar_SKID_ML_DEVOTION(CCharacter* target, MSG_TYPE4_FIVEDWORD* data);
	virtual void OpSKToSelf_SKID_ML_DEFENDER(const int level);
	virtual void NotifyParameter(unsigned short in_VarID, PARAMVALUE in_Count);
	virtual void ResetEffective_after_EFST_DEFENDER();
	virtual void OpSKToSelf_SKID_MER_MAGNIFICAT(const int in_SKID, const int in_Level, const int in_Par1, const int in_Par2);
	virtual int GetModifiedValueByEnemySize(int value);
	virtual int IsInitingState();
	virtual CCharacter* GetMyOwner();
	virtual int GetMaxSP();
	short GetJob() const;
	int GetSP() const;
	short GetCRI() const;
	short GetDEF() const;
	short GetVitValue() const;
	short GetDexValue() const;
	virtual int GetMagicAttPower();  // 0x5724fb, slot 0x238: not const, so CNPC's formulas get it
	short GetIntValue() const;
	short GetMdef() const;
	int GetTypicalJob() const;
	static int GetTypicalJob(const int in_Job);
	virtual int GetSKLevel(const int in_SKID) const;
	int GetSKType(const int in_SKID) const;
	CPC* GetOwner();
	int GetDesX() const;
	int GetDesY() const;
	unsigned long GetAttackLastTime();
	void SetAttackLastTime(const unsigned long in_Time);
	int GetSKCastingTM(CSkillTypeInfo* in_cpSKTypeInfo, short in_Level, CCharacter* in_cpTarget, int in_X, int in_Y);
	int GetRemainLifeSECOND() const;
	int GetApprovalMonsterKillCounter() const { return m_approval_monster_kill_counter; }
	virtual int IsTarget(CCharacter* ch, unsigned long flag);
	virtual int IsAvoidable(int race, int _class, int level);  // ASB6 0x5215d6
	virtual void OnProcess();
	void Release();
	void Approval_Monster_Kill();
	int GetHPHealVelocity();
	int GetSPHealVelocity();
	void ProcAutoHPSPCharge(const unsigned long in_Time);
	void ReductionPredelay(int& io_Delay);
	void SetLastTargetAID(const unsigned long in_AID);
	unsigned long GetLastTargetAID();
	int GetMoveHasteValue1();
	int GetMoveHasteValue2();
	virtual bool GetInvincibleTimeInfo(int in_SKID);

private:
	void SetInvincibleTimeInfo(unsigned long in_Time, int in_SKID);

public:
	void InitEnemyInfo();
	ENEMY_INFO* SearchEnemyInfo(unsigned long in_AID);
	void InsertEnemyInfo(ENEMY_INFO* in_pInfo);
	void UpdateEnemyInfo();
	operator CPCBattleMercenary::TypicalJobInfo();
	operator CMercenaryDBV2::DBINFO();
	CNpcMercenary& operator=(const CMercenaryDBV2::DBINFO& in_Info);
	CNpcMercenary& operator=(const CPCBattleMercenary::TypicalJobInfo& in_Info);
	CNpcMercenary();
	virtual ~CNpcMercenary();
};
