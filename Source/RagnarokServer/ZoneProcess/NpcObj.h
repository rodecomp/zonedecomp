// CNpc (NpcObj.cpp, base build PDB): a script NPC of the NPC server (not the zone's CNPC actor): its place and
// name, its parameters and the actions of its script with the timer events that run them. Members as the PDB
// declares them (0x1030 bytes).
#pragma once
#include <deque>
#include <string>
#include "AegisChanges.h"
#include "../ScriptLib/TokenData.h"

#define NpcSvrNpcInfo NpcSvrNpcInfo2  // the name in ASB7's RTTI
class NpcSvrNpcInfo2
{
public:
	// OFFSET: 0x0056738A
	// FUNCTION: fn_07421
	NpcSvrNpcInfo2() {}  // 0x56738a
	// OFFSET: 0x006FD950
	// FUNCTION: fn_19178
	NpcSvrNpcInfo2(const NpcSvrNpcInfo2&) = default;
	// OFFSET: 0x005675B2
	// FUNCTION: fn_07429
	virtual ~NpcSvrNpcInfo2() {}
	std::string zone;  // +0x4
	std::string name;  // +0x1c
	int type;
	int x;
	int y;
	int dx;
	int dy;
	int w;
	int h;
	int sprite;
	int direction;
	int regenMin;
	int regenMax;
	int regenType;
	int npcType;
	// --- npc32 additions ---
	void SetDefault();  // ASB7: 0x56885a
	// --- end npc32 additions ---
};
std::string GetMapFileName(std::string in_name);  // 0x734161, name ours: without spaces at the ends, in small letters, with ".gat"

class CNpc
{
public:
	CNpc();
	~CNpc();
	void Clear();
	int GetId() { return m_id; }  // name from the 2010 debug data
	char* GetName() { return (char*)m_name.c_str(); }
	void SetInfo(int id, const NpcSvrNpcInfo* info);
	int GetLocalVarIdx(char* name);
	bool SetLocalVarName(int idx, const char* name);
	void InitTimer();
	void OnTimer();
	void PauseTimer();
	int GetID() { return m_id; }
	// OFFSET: 0x00734140
	// FUNCTION: fn_20671
	int GetElapsedTimer()  // 0x734140, name ours
	{
		int elapsed = 0;
		if (m_timerEventNo != 0)
		{
			timeGetTime();  // (sic: called twice)
			elapsed = timeGetTime() - m_baseTime;
		}
		return elapsed;
	}
	void CopyScript(const CNpc& in_Source);  // 0x6fdc56, name ours: everything but the ID
	int SetActionScript(int action, int pos, std::deque<TokenData>& param);  // base 0x5e4144: the action (eax) first, the script position second
	int GetActionScriptIdx(int action, int num, char* str);
	int GetActionScriptPos(int pos);
	char* GetMapName() { return m_mapName; }

	int m_id;
	int m_type;
	std::string m_name;  // +0x8
	int m_npcType;  // +0x24
	char m_mapName[16];
	int m_param[16];
	char m_ParamName[16][100];
	int m_actionScriptPos[50];
	TokenData m_actionScriptParam[50];
	int m_actionScriptAction[50];
	int m_actionScriptOnTimerActIdx[50];
	int m_timerEventNo;  // +0x1018
	unsigned long m_baseTime;
	int m_onTimerActIdx;
	int m_onTimerActNo;
	int m_actCount;
	bool m_OnInit;
};
