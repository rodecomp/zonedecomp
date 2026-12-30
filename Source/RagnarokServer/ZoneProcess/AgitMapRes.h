// CAgitMapRes: a guild castle's map (AgitMapRes.cpp, base build PDB). Every function of the base build's unit is in
// source; the members' names and types are the base build's PDB.
#pragma once
#include "MapRes.h"
#include <map>
#include <string>
#include <vector>
struct AGIT_DBINFO;
class CNPC;

class CAgitMapRes : public CMapRes
{
public:
	CAgitMapRes(int in_mapType);  // stand-in only; size 0x838 as the base build's
	virtual ~CAgitMapRes();  // AgitMapRes.cpp
	virtual void Reset();
	virtual void OnTimer();
	// CMapRes's virtuals the castle overrides (base build AgitMapRes.obj)
	virtual int Load(const char* fName, int mapID, int mapType);
	static bool SetSiegeTime(const char* str, int period);
	static bool SetSiegeTime_v15(const char* str, int period);
	void InitAgit(const AGIT_DBINFO&);
	struct PROPERTY  // name ours: a script's castle value; type 1: a text
	{
		PROPERTY(const __int64 in_Value, const int in_Type) : type(in_Type), value(in_Value) {}
		__int64 value;
		int type;
	};
	PROPERTY GetProperty(int key);
	int SetProperty(int, int); // int return as in the base build
	int Method(int, int, int);
	int NpcGetProperty(int npc, int key, int* value, int* type);
	int NpcSetProperty(int npc, int key, int value);
	int RegisterNPC(int type, CNPC* npc, int* isRegistered);  // stand-in only
	void RegisterNPC(CNPC* npc);
	CNPC* GetNPC(int in_id);
	void ChangeOwner(unsigned long in_GDID);  // stand-in only
	virtual unsigned long GetGDID();
	void Schedule(long in_Time, int in_Msg);
	bool IsAigitMapInit(unsigned long in_GDID);
	static int GetLastSiegemsg(int in_mapID);
	static void UpdateLastSiegeMsg(int in_mapID, int in_msg);
	static bool RegisterFlag(const char* mapName, CNPC* npc);
	static void InsertTable(const char* in_MapName, int in_GuildID, const char* in_AgitName);
	static void OnNotifyFromInter(const char* in_mapName, int in_GDID);
	static int IsSiegeTime();
	static int IsSiegeTime(CMapRes* in_pMapRes);
	static int IsSiegeTime_v15();
	static int OpenHour_SiegeMode(short in_type, unsigned long in_hour);
	int GetSiegeTimeVersion() const { return m_siegeTimeVersion; }  // name ours
	bool IsBeforeSiege();  // 0x696dbd, name ours: no guild call in the last minutes before the siege
	static int GetProPertyByMapName(char* mapName, int key, int& type);
	virtual bool IsAgit();  // returns true (base ?IsAgit@CAgitMapRes@@UAE_NXZ, folded with CAsyncMonopolyProcess::operator())
	void IncAgitEconomy(int);  // AgitMapRes.cpp, no source
private:
	static std::map<std::string, struct FLAG_INFO*> m_agitTable;
public:
	void DecAgitEconomy(int);
private:
	void TimerProc(long in_time, unsigned long in_msg);
	int GetInvestMoney(int in_level, int in_table[], int in_trigger);
	int GetECondition();
	void InvestEconomy();
	int GetDCondition();
	void InvestDefense();
	void OnChangeDefense(int in_flag);
	void MakeTreasure();
	void Flush(int in_flag);
	int m_guildID;  // +0x76c
	char m_agitName[24];
	int m_economy;  // +0x788
	int m_defense;
	int m_triggerE;
	int m_triggerD;
	long m_incTime;  // +0x798
	long m_payTime;
	int m_noGuardian;  // +0x7a0
	CNPC* m_guardianArray[8];
	CNPC* m_npcArray[3];  // +0x7c4
	unsigned char m_visibleC;  // +0x7d0
	unsigned char m_visibleG[8];
	std::vector<CNPC*> m_flagNpc;  // +0x7dc
	std::vector<CNPC*> m_treasureNpc;  // +0x7ec: see MakeTreasure
	std::multimap<long, int> m_timerQ;  // +0x7fc: time -> message
	int m_isPKTime;  // +0x80c
	int m_isDisableSkill;
	int m_createCount;
	int m_siegeTimeVersion;  // +0x818
	char m_empeliumConqueror[24];
	bool m_bInstantMapBlockRequest;  // +0x834
	void OnChangeOwner(int in_oldOwner);
	void SetNextSaveTime();
public:
	int GetEconomy() const { return m_economy; }  // ours: the script functions read it
	int IsPKTime() const { return m_isPKTime; }  // ours: CPC, CNPC and CNPCUpdater read it
	// the flag of a guild in the castle (GD_CHARGESHOUT_FLAG), one for each guild; the names are ours
	class lcChargeShoutFlagInfo
	{
	public:
		// INLINED
		lcChargeShoutFlagInfo(unsigned long in_AID, int in_xPos, int in_yPos) : AID(in_AID), xPos(in_xPos), yPos(in_yPos) {}
		// OFFSET: 0x004A30A1
		// FUNCTION: fn_04432
		virtual ~lcChargeShoutFlagInfo() {}
		unsigned long AID;
		int xPos;
		int yPos;
	};
	lcChargeShoutFlagInfo GetGuildFlag(unsigned long in_GDID) const;
	void AddGuildFlag(unsigned long in_GDID, unsigned long in_AID, int in_xPos, int in_yPos);  // 0x697777
	virtual void RemoveGuildFlag(unsigned long in_GDID, unsigned long in_AID);  // 0x6964cf
private:
	void ClearGuildFlags();  // 0x69644c
	std::map<unsigned long, lcChargeShoutFlagInfo> m_guildFlags;  /* 081c */
private:
	void Save(bool in_bSetNext);
	int GetTreasureBoxCount();
	void ExpelOtherGuild();
};
