// CNpcSvr (NpcSvr.cpp, base build PDB): the zone's side of the NPC server's events, one global (g_npcSvr): the script
// NPCs (CStaticNpcMgr), the events running (CNpcEvent, from a pool, by event number) and the memorial dungeons' NPCs.
#pragma once
#include <map>
#include <set>
#include <string>
#include "../ScriptLib/BinBuf.h"
#include "CStaticNpcMgr.h"
#include "DGNpcMgr.h"
#include "NpcEvent.h"
#include "pool.h"

class CZNPC2Msg;

// the Baby jobs of the normal ones (InitBabyJobData, NpcSvr.cpp's) and back
extern std::map<int, int> g_mapNormal2BabyJob;
extern std::map<int, int> g_mapBabyJob2Normal;

class CNpcSvr
{
public:
	// --- npc33 additions ---
	friend class CNpcEvent;
	CNpcSvr();
	~CNpcSvr();
	bool Start();
	void Process();
	int SendMsg(unsigned long senderAID, unsigned long receiverAID, CZNPC2Msg* msg);
	int RunEvent(int in_PCID, int in_NpcID, int in_Index, int in_Time, bool in_OnInit);
	void CancelEvent(int eventNo);
	bool IsExistScriptEvent(int in_NpcID, int in_Action);
	void OnAnswer(int eventNo);  // ASB6 0x667421, name ours
	int FinalNpcEvent(class CMapRes* in_mapRes);  // ASB6 0x66756a
	void FinalNpcEvent(std::string in_mapName);
	void FinalDungeonNpc(int in_AID);
	bool AddDunGeon(const char* in_MapName, unsigned int in_InstantID);
	template<class T> void AddNpcName(T& in_Name) { m_npcNames.insert(in_Name); }  // name ours; in line in both originals
	CNpc* GetNpcFromName(const char* in_Name) { return m_staticNpcMgr.GetFromName(in_Name); }  // 0x97ab10, name ours
	bool IsFirstEventCleared() const { return m_clearFirstEvent; }  // procmgr65
	int RunEvent_Dungeon(int in_PCID, int in_NpcID, int in_Index, int in_Time, std::string in_MapName,
		unsigned int in_InstantID, bool in_OnInit);
private:
	void Clear();

	std::multiset<std::string> m_npcNames;  // +0
	std::set<std::string> m_cmdothernpcNames;  // +0x10
	CBinBuf m_binBuf;  // +0x20
public:  // ours: CNpcMob adds and deletes its NPC here
	CStaticNpcMgr m_staticNpcMgr;  // +0x28 (base build and ASB6)
private:
	int m_eventNo;  // +0x3c
	bool m_clearFirstEvent;  // +0x40
	pool<CNpcEvent> m_pool;  // +0x44
	std::map<int, CNpcEvent*> m_eventMap;  // +0x54
	CDGNpcMgr m_dungeonNpcMgr;  // +0x64
};

extern CNpcSvr g_npcSvr;
