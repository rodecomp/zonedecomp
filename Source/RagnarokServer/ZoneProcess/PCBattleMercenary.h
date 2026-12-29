// CPCBattleMercenary: a character's mercenaries (summon count and faith per typical job: archer, spearman,
// swordsman), saved as tagDBData; CPCBattle's member. Members as the base build's PDB declares them.
#pragma once
#include <map>
#include <string>
#include <windows.h>
#include <sql.h>
#include <sqlext.h>
#include <sqltypes.h>
#include "ODBCV2.h"

class CMercenaryDBV2
{
public:
	struct DBINFO
	{
		int TypicalJob;
		int Job;
		int RemainLifeSECOND;
		int Property;
		int BodyState;
		int HealthState;
		int EffectState;
		int approval_monster_kill_counter;
		int hp;
		int sp;
	};
	// --- procmgr65 addition: Startup's 3st creates it ---
	static bool CreateInstance(const std::string in_strFileDSN, const std::string in_strPWD,
		const enum CODBCV2Connector::enumConncetType in_eConnectType);
	// MercenaryDBV2.h's class, which this header repeats: CProcessMgr.cpp (that includes this one) calls it
	static void DestoryInstance();
	// --- end procmgr64 additions ---
};

class CPCBattleMercenary
{
public:
	// --- svc45 additions ---
	friend class CAmpLogonPermit;  // the log-on fills m_bCall and m_ProxyDB
	// --- end svc45 additions ---
	// --- battle40 additions ---
	friend class CPCBattle;  // the mercenary calls fill m_ProxyDB and m_WorkStep
	// --- end battle40 additions ---
	struct TypicalJobInfo
	{
		int tatal_call_number;
		int faith;

		TypicalJobInfo() : tatal_call_number(0), faith(0) {}
	};

	struct tagDBData
	{
		int m_Call;
		TypicalJobInfo m_arch;
		TypicalJobInfo m_spear;
		TypicalJobInfo m_sword;
	};

	enum enumWorkStep { WORKSTEP_NONE = 0 };

	class CProxyDB
	{
	public:
		bool m_bLoad;
		CMercenaryDBV2::DBINFO m_Info;
		unsigned char m_EffectData[512];
		int m_EffectLength;
		unsigned char m_StateData[512];
		int m_StateLength;

		CProxyDB() : m_bLoad(false) {}
	};

	enum { JOB_ARCHER = 6017, JOB_SPEARMAN = 6027, JOB_SWORDMAN = 6037, JOB_UNUSED = 6047 };
	void Clear();
	enumWorkStep GetWorkStep() const { return m_WorkStep; }
	void SetWorkStep(const enumWorkStep in_Step) { m_WorkStep = in_Step; }
	bool isCall() const { return m_bCall; }
	bool GetTypicalJobInfo(const int in_Job, TypicalJobInfo& out_Info);
	bool InsertTypicalJobInfo(const int in_Job, TypicalJobInfo in_Info);
	void UpdateTypicalJobInfo(const int in_Job, TypicalJobInfo in_Info);
	void SetCall(const int in_bCall);
	int GetTotalSummonNum(const int in_Job) const;
	int GetFaith(const int in_Job) const;
	void SubFaith(const int in_Job, const int in_Value);
	void AddFaith(const int in_Job, const int in_Value);
	CPCBattleMercenary& operator=(const tagDBData& in_Data);
	operator tagDBData();
	CPCBattleMercenary();
	virtual ~CPCBattleMercenary();
private:
	friend class CCharacterMgr;  // OnDisconnect_STEP_ASYNCDB_SAVE_REQUEST copies m_ProxyDB
	friend class CPCClientUpdater;  // MapMove_OtherServer_Part1 copies m_ProxyDB
	// --- pkt36 additions ---
	friend class CPCPacketHandler;  // OnRestart_QUIT_EXIT_Part1 copies m_ProxyDB
	// --- end pkt36 additions ---

	bool m_bCall;
	bool m_bModify;
	std::map<int, TypicalJobInfo> m_TypicalJobInfoContainer;
	enumWorkStep m_WorkStep;
	CProxyDB m_ProxyDB;
};
