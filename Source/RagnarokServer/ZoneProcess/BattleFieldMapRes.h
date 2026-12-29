// CBattleFieldMapRes (BattleFieldMapRes.cpp, base build PDB): a battle field's map. Two camps, A and B, each with a
// respawn point, a score, and a list of the members that are alive; the map tells its players the score and the NPC
// server when a member dies.
#pragma once
#include <list>
#include "MapRes.h"

class CNPC;

class CBattleFieldMapRes : public CMapRes
{
public:
	CBattleFieldMapRes(int in_mapType);
	virtual bool IsBattleField();
	void ClearState();
	void BroadcastToCamp(char campID, int par1, char* par2);
	void SetBattleFieldMapInfo(char* key, char* value);
	void UpdateCampPoint(char campID, int point);
	int GetCampPoint(char campID);
	void UpdateRespawnPoint2ByNPC(char campID);
	void MovePlayerToRespawnPoint(char campID, short par1, unsigned long par2);
	void UpdateRespawnPoint2(char campID, short x, short y);
	void GetPacketBattleFieldPoint(int& len, char* out, int unused);
	void InsertAliveMember(char campID, unsigned long AID);
	void DeleteAliveMember(char campID, unsigned long AID);
	void NotifyCampPoint();
	void RegisterNpc(CNPC* npc);
	void SendNpcServer();
	int GetAliveMemberCount(char campID);
	void StartAliveCheck();
	void SetNpcNotify_Switch(const char* value);
	bool SetBattleFieldMovePostion(char campID, int x, int y);
	bool IsAliveCheck() const { return m_aliveCheck; }
private:
	short m_respawnAX;  // +0x76c
	short m_respawnAY;
	short m_respawnBX;
	short m_respawnBY;
	bool m_pointNotify;  // POINT_NOTIFY ON
public:
	bool IsPKPoint() const { return m_pkPoint; }  // ours: CPC reads it
private:
	bool m_pkPoint;  // PK_POINT ON
	bool m_alivePC;  // ALIVE_PC ON
	bool m_npcNotify;  // NPC_NOTIFY ON
	int m_pointA;
	int m_pointB;
	std::list<unsigned long> m_aliveA;
	std::list<unsigned long> m_aliveB;
	CNPC* m_npc;
	bool m_aliveCheck;
	bool m_npcNotifySwitch;
	bool m_unused79e;
};
