// The zone's side of the NPC server. Its functions all work on g_npcSvr: LTCG folds the global's address in for `this`.
#include "AegisChanges.h"
#include <winsock2.h>
#include <windows.h>
#include <mmsystem.h>
#include "NpcSvr.h"
#include "Instant_Map/InstantMapTrace.h"
#include "Character.h"
#include "CharacterMgr.h"
#include "CZNPC2Msg.h"
#include "NCriticalErrorLog.h"
#include "N3MessageMgr.h"
#include "NpcObj.h"
#include "DGNpcBin.h"
#include "Memorial_Dungeon/CMemorialDungeonFileLog.h"
#include "PC.h"
#include "ScriptFileName.h"
#include "ServerInfo.h"
#include <string.h>
#include "MapRes.h"

std::map<int, int> g_mapNormal2BabyJob;
std::map<int, int> g_mapBabyJob2Normal;

namespace
{
#pragma pack(push, 1)
// the answer a character gives (CZNPC2Msg 0x23's par2): the event to answer or the character, the kind and the value
struct NPC_ANSWER
{
	char m_unknown0[6];
	unsigned long m_ID;  // +6
	unsigned char m_Kind;  // +0xa
	int m_Value;  // +0xb
};
#pragma pack(pop)
}


// OFFSET: 0x00737096
// FUNCTION: fn_20753
static void InitBabyJobData()
{
	g_mapNormal2BabyJob[JT_NOVICE] = JT_NOVICE_B;
	g_mapNormal2BabyJob[JT_SWORDMAN] = JT_SWORDMAN_B;
	g_mapNormal2BabyJob[JT_MAGICIAN] = JT_MAGICIAN_B;
	g_mapNormal2BabyJob[JT_ARCHER] = JT_ARCHER_B;
	g_mapNormal2BabyJob[JT_ACOLYTE] = JT_ACOLYTE_B;
	g_mapNormal2BabyJob[JT_MERCHANT] = JT_MERCHANT_B;
	g_mapNormal2BabyJob[JT_THIEF] = JT_THIEF_B;
	g_mapNormal2BabyJob[JT_KNIGHT] = JT_KNIGHT_B;
	g_mapNormal2BabyJob[JT_PRIEST] = JT_PRIEST_B;
	g_mapNormal2BabyJob[JT_WIZARD] = JT_WIZARD_B;
	g_mapNormal2BabyJob[JT_BLACKSMITH] = JT_BLACKSMITH_B;
	g_mapNormal2BabyJob[JT_HUNTER] = JT_HUNTER_B;
	g_mapNormal2BabyJob[JT_ASSASSIN] = JT_ASSASSIN_B;
	g_mapNormal2BabyJob[JT_CRUSADER] = JT_CRUSADER_B;
	g_mapNormal2BabyJob[JT_MONK] = JT_MONK_B;
	g_mapNormal2BabyJob[JT_SAGE] = JT_SAGE_B;
	g_mapNormal2BabyJob[JT_ROGUE] = JT_ROGUE_B;
	g_mapNormal2BabyJob[JT_ALCHEMIST] = JT_ALCHEMIST_B;
	g_mapNormal2BabyJob[JT_BARD] = JT_BARD_B;
	g_mapNormal2BabyJob[JT_DANCER] = JT_DANCER_B;
	g_mapNormal2BabyJob[JT_SUPERNOVICE] = JT_SUPERNOVICE_B;
	g_mapNormal2BabyJob[JT_SUPERNOVICE2] = JT_SUPERNOVICE2_B;
	g_mapNormal2BabyJob[JT_RUNE_KNIGHT] = JT_RUNE_KNIGHT_B;
	g_mapNormal2BabyJob[JT_WARLOCK] = JT_WARLOCK_B;
	g_mapNormal2BabyJob[JT_RANGER] = JT_RANGER_B;
	g_mapNormal2BabyJob[JT_ARCHBISHOP] = JT_ARCHBISHOP_B;
	g_mapNormal2BabyJob[JT_MECHANIC] = JT_MECHANIC_B;
	g_mapNormal2BabyJob[JT_GUILLOTINE_CROSS] = JT_GUILLOTINE_CROSS_B;
	g_mapNormal2BabyJob[JT_ROYAL_GUARD] = JT_ROYAL_GUARD_B;
	g_mapNormal2BabyJob[JT_SORCERER] = JT_SORCERER_B;
	g_mapNormal2BabyJob[JT_MINSTREL] = JT_MINSTREL_B;
	g_mapNormal2BabyJob[JT_WANDERER] = JT_WANDERER_B;
	g_mapNormal2BabyJob[JT_SURA] = JT_SURA_B;
	g_mapNormal2BabyJob[JT_GENETIC] = JT_GENETIC_B;
	g_mapNormal2BabyJob[JT_SHADOW_CHASER] = JT_SHADOW_CHASER_B;
	g_mapBabyJob2Normal[JT_NOVICE_B] = JT_NOVICE;
	g_mapBabyJob2Normal[JT_SWORDMAN_B] = JT_SWORDMAN;
	g_mapBabyJob2Normal[JT_MAGICIAN_B] = JT_MAGICIAN;
	g_mapBabyJob2Normal[JT_ARCHER_B] = JT_ARCHER;
	g_mapBabyJob2Normal[JT_ACOLYTE_B] = JT_ACOLYTE;
	g_mapBabyJob2Normal[JT_MERCHANT_B] = JT_MERCHANT;
	g_mapBabyJob2Normal[JT_THIEF_B] = JT_THIEF;
	g_mapBabyJob2Normal[JT_KNIGHT_B] = JT_KNIGHT;
	g_mapBabyJob2Normal[JT_PRIEST_B] = JT_PRIEST;
	g_mapBabyJob2Normal[JT_WIZARD_B] = JT_WIZARD;
	g_mapBabyJob2Normal[JT_BLACKSMITH_B] = JT_BLACKSMITH;
	g_mapBabyJob2Normal[JT_HUNTER_B] = JT_HUNTER;
	g_mapBabyJob2Normal[JT_ASSASSIN_B] = JT_ASSASSIN;
	g_mapBabyJob2Normal[JT_CRUSADER_B] = JT_CRUSADER;
	g_mapBabyJob2Normal[JT_MONK_B] = JT_MONK;
	g_mapBabyJob2Normal[JT_SAGE_B] = JT_SAGE;
	g_mapBabyJob2Normal[JT_ROGUE_B] = JT_ROGUE;
	g_mapBabyJob2Normal[JT_ALCHEMIST_B] = JT_ALCHEMIST;
	g_mapBabyJob2Normal[JT_BARD_B] = JT_BARD;
	g_mapBabyJob2Normal[JT_DANCER_B] = JT_DANCER;
	g_mapBabyJob2Normal[JT_SUPERNOVICE_B] = JT_SUPERNOVICE;
	g_mapBabyJob2Normal[JT_SUPERNOVICE2_B] = JT_SUPERNOVICE2;
	g_mapBabyJob2Normal[JT_RUNE_KNIGHT_B] = JT_RUNE_KNIGHT;
	g_mapBabyJob2Normal[JT_WARLOCK_B] = JT_WARLOCK;
	g_mapBabyJob2Normal[JT_RANGER_B] = JT_RANGER;
	g_mapBabyJob2Normal[JT_ARCHBISHOP_B] = JT_ARCHBISHOP;
	g_mapBabyJob2Normal[JT_MECHANIC_B] = JT_MECHANIC;
	g_mapBabyJob2Normal[JT_GUILLOTINE_CROSS_B] = JT_GUILLOTINE_CROSS;
	g_mapBabyJob2Normal[JT_ROYAL_GUARD_B] = JT_ROYAL_GUARD;
	g_mapBabyJob2Normal[JT_SORCERER_B] = JT_SORCERER;
	g_mapBabyJob2Normal[JT_MINSTREL_B] = JT_MINSTREL;
	g_mapBabyJob2Normal[JT_WANDERER_B] = JT_WANDERER;
	g_mapBabyJob2Normal[JT_SURA_B] = JT_SURA;
	g_mapBabyJob2Normal[JT_GENETIC_B] = JT_GENETIC;
	g_mapBabyJob2Normal[JT_SHADOW_CHASER_B] = JT_SHADOW_CHASER;
	g_mapNormal2BabyJob[JT_DO_SUMMONER] = JT_DO_SUMMONER_B;
	g_mapBabyJob2Normal[JT_DO_SUMMONER_B] = JT_DO_SUMMONER;
	g_mapNormal2BabyJob[JT_NINJA] = JT_NINJA_B;
	g_mapBabyJob2Normal[JT_NINJA_B] = JT_NINJA;
	g_mapNormal2BabyJob[JT_KAGEROU] = JT_KAGEROU_B;
	g_mapBabyJob2Normal[JT_KAGEROU_B] = JT_KAGEROU;
	g_mapNormal2BabyJob[JT_OBORO] = JT_OBORO_B;
	g_mapBabyJob2Normal[JT_OBORO_B] = JT_OBORO;
	g_mapNormal2BabyJob[JT_TAEKWON] = JT_TAEKWON_B;
	g_mapBabyJob2Normal[JT_TAEKWON_B] = JT_TAEKWON;
	g_mapNormal2BabyJob[JT_STAR] = JT_STAR_B;
	g_mapBabyJob2Normal[JT_STAR_B] = JT_STAR;
	g_mapNormal2BabyJob[JT_LINKER] = JT_LINKER_B;
	g_mapBabyJob2Normal[JT_LINKER_B] = JT_LINKER;
	g_mapNormal2BabyJob[JT_GUNSLINGER] = JT_GUNSLINGER_B;
	g_mapBabyJob2Normal[JT_GUNSLINGER_B] = JT_GUNSLINGER;
	g_mapNormal2BabyJob[JT_REBELLION] = JT_REBELLION_B;
	g_mapBabyJob2Normal[JT_REBELLION_B] = JT_REBELLION;
	g_mapNormal2BabyJob[JT_STAR_EMPEROR] = JT_STAR_EMPEROR_B;
	g_mapBabyJob2Normal[JT_STAR_EMPEROR_B] = JT_STAR_EMPEROR;
	g_mapNormal2BabyJob[JT_SOUL_REAPER] = JT_SOUL_REAPER_B;
	g_mapBabyJob2Normal[JT_SOUL_REAPER_B] = JT_SOUL_REAPER;
}

// OFFSET: 0x00736C74
// FUNCTION: fn_20743
CNpcSvr::CNpcSvr()
{
}

// OFFSET: 0x00736D66
// FUNCTION: fn_20745
CNpcSvr::~CNpcSvr()
{
	Clear();
	m_eventMap.clear();
	m_pool.Clear();
}

// OFFSET: 0x00736F78
// FUNCTION: fn_20749
void CNpcSvr::Clear()
{
	m_binBuf.Clear();
	m_staticNpcMgr.Clear();
	m_eventNo = 0;
	for (std::map<int, CNpcEvent*>::iterator iter = m_eventMap.begin(); iter != m_eventMap.end(); ++iter)
	{
		iter->second->Stop();
		++iter->second->m_DeleteCount;
	}
}

// OFFSET: 0x0073813C
// FUNCTION: fn_20760
bool CNpcSvr::Start()
{
	CNpcEvent::m_serverID = g_serverInfo.GetLocalServerID();
	Clear();
	if (!m_binBuf.Load(GetScriptFileName(SCRIPT_FILE_NPC_BIN)))
	{
		MessageBoxA(NULL, "LoadScript : failure", "error", 0);
		return false;
	}
	m_clearFirstEvent = false;
	RunEvent(0, 0, 0, 0, false);
	InitBabyJobData();
	return true;
}

// OFFSET: 0x00737C28
// FUNCTION: fn_20754
bool CNpcSvr::IsExistScriptEvent(int in_NpcID, int in_Action)
{
	CNpc* npc = m_staticNpcMgr.Get(in_NpcID);
	if (npc == NULL || !npc->m_OnInit)
		return false;
	if (npc->GetActionScriptIdx(in_Action, 0, NULL) != 0)
		return true;
	return false;
}

// OFFSET: 0x00737FBD
// FUNCTION: fn_20759
int CNpcSvr::SendMsg(unsigned long senderAID, unsigned long receiverAID, CZNPC2Msg* msg)
{
	if (msg == NULL)
		return 0;
	if (msg->GetMsgID() == 0x23)
	{
		NPC_ANSWER* answer = reinterpret_cast<NPC_ANSWER*>(msg->par2);
		if (answer == NULL)
			return 0;
		if (answer->m_Kind == 4)
		{
			reinterpret_cast<CNpcEvent*>(answer->m_ID)->Answer(4, answer->m_Value);
		}
		else
		{
			CPC* pc = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(answer->m_ID, 0));
			if (pc == NULL)
				return 0;
			std::map<int, CNpcEvent*>::iterator iter = m_eventMap.find(pc->GetEventNo());
			if (iter != m_eventMap.end())
				iter->second->Answer(answer->m_Kind, answer->m_Value);
		}
	}
	else if (msg->GetMsgID() == 0x25)
	{
		CNpc* npc = m_staticNpcMgr.Get(receiverAID);
		if (npc == NULL)
			return 0;
		bool bFirst = false;
		int index;
		switch (msg->par1)
		{
		case 1:
			index = npc->GetActionScriptIdx(msg->par1, 0, NULL);
			bFirst = true;
			break;
		case 6:
			index = npc->GetActionScriptIdx(msg->par1, 0, reinterpret_cast<char*>(msg->par2));
			break;
		case 5:
			index = npc->GetActionScriptIdx(msg->par1, msg->par2, NULL);
			break;
		case 11:
			index = npc->GetActionScriptIdx(msg->par1, 0, NULL);
			break;
		case 12:
			index = npc->GetActionScriptIdx(msg->par1, 0, reinterpret_cast<char*>(msg->par2));
			break;
		default:
			if (npc->m_OnInit != true)
				return 0;
			index = npc->GetActionScriptIdx(msg->par1, 0, NULL);
			break;
		}
		if (index > 0)
			return RunEvent(senderAID, receiverAID, index, 0, bFirst);
	}
	else if (msg->GetMsgID() == 0x44)
	{
		if (msg->par1 == 1)
		{
			N3MessageMgr::GetObj()->Post(msg->par2, (0x65000a), 1, 0);
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcsvr.cpp", 457, "PostInterMessage  MSG_SCRIPT_FIRSTEVENT_COMPLETE");
		}
		else
		{
			m_clearFirstEvent = true;
		}
	}
	return 0;
}

// ASB6 0x667421: one answer an event waited for has come
// OFFSET: 0x00737D2D
// FUNCTION: fn_20756
void CNpcSvr::OnAnswer(int eventNo)
{
	std::map<int, CNpcEvent*>::iterator it;
	it = m_eventMap.find(eventNo);
	if (it != m_eventMap.end())
		it->second->m_answerWaitCount--;
}

// OFFSET: 0x00737D5F
// FUNCTION: fn_20757
int CNpcSvr::RunEvent(int in_PCID, int in_NpcID, int in_Index, int in_Time, bool in_OnInit)
{
	CNpc* npc = m_staticNpcMgr.Get(in_NpcID);
	int type;
	if (npc != NULL && (type = npc->m_npcType) == 1)
		return RunEvent_Dungeon(in_PCID, in_NpcID, in_Index, in_Time, std::string(npc->m_mapName), 0, in_OnInit);

	CNpcEvent* event;
	event = m_pool.Alloc();
	if (event == NULL)
		return 0;
	if (!event->Run(&m_staticNpcMgr, &m_binBuf, in_PCID, in_NpcID, in_Index))
	{
		m_pool.Free(event);
		return 0;
	}
	event->m_reserveTime = in_Time;
	event->m_OnInit = in_OnInit;
	++m_eventNo;
	m_eventMap[m_eventNo] = event;
	return m_eventNo;
}

// OFFSET: 0x00736F2D
// FUNCTION: fn_20748
void CNpcSvr::CancelEvent(int eventNo)
{
	std::map<int, CNpcEvent*>::iterator iter = m_eventMap.find(eventNo);
	if (iter == m_eventMap.end())
		return;
	CNpcEvent* event = iter->second;
	if (event->m_reserveTime > 0)
	{
		event->m_reserveTime = 0xffffffff;
	}
	else
	{
		event->Stop();
		++event->m_DeleteCount;
	}
}

// OFFSET: 0x00737C5F
// FUNCTION: fn_20755
void CNpcSvr::Process()
{
	for (std::map<int, CNpcEvent*>::iterator iter = m_eventMap.begin(); iter != m_eventMap.end(); ++iter)
	{
		CNpcEvent* event = iter->second;
		if (event->m_DeleteCount > 0)
			continue;
		unsigned long time = event->m_reserveTime;
		if (time != 0)
		{
			if (time == 0xffffffff)
			{
				++event->m_DeleteCount;
				continue;
			}
			if (time > timeGetTime())
				continue;
		}
		int count = 0;
		do
		{
			unsigned int result = event->Proc(false);
			if (result == 0)
			{
				event->Stop();
				++event->m_DeleteCount;
				break;
			}
			if (result == 2)
				break;
			++count;
		} while (count < 50);
	}
	for (std::map<int, CNpcEvent*>::const_iterator iter = m_eventMap.begin(); iter != m_eventMap.end();)
	{
		if (iter->second->m_DeleteCount > 0)
		{
			m_pool.Free(iter->second);
			iter = m_eventMap.erase(iter);
		}
		else
		{
			++iter;
		}
	}
}

void CNpcSvr::FinalNpcEvent(std::string in_mapName)
{
	if (in_mapName.size() == 0)
		return;
	std::string ident = in_mapName.substr(0, 3);
	for (std::map<int, CNpcEvent*>::iterator iter = m_eventMap.begin(); iter != m_eventMap.end(); ++iter)
	{
		CNpcEvent* event = iter->second;
		if (event == NULL || event->m_npc == NULL)
			continue;
		CNpc* npc = event->m_npc;
		if (strcmp(event->GetDungeonIdent(), ident.c_str()) == 0 && strcmp(npc->m_mapName, in_mapName.c_str()) == 0
			&& npc->m_npcType == 1)
		{
			event->StopDungern();
			++event->m_DeleteCount;
		}
	}
}

// ASB6 0x66756a: by the instance's map; the number of events it ended, so the caller can ask again until none is left
// OFFSET: 0x00736FC5
// FUNCTION: fn_20750
int CNpcSvr::FinalNpcEvent(CMapRes* in_mapRes)
{
	if (in_mapRes == NULL)
		return 0;
	std::string mapName = in_mapRes->m_mapName;
	int count = 0;
	for (std::map<int, CNpcEvent*>::const_iterator iter = m_eventMap.begin(); iter != m_eventMap.end(); ++iter)
	{
		CNpcEvent* event = iter->second;
		if (event == NULL || event->m_npc == NULL)
			continue;
		CNpc* npc = event->m_npc;
		if (npc->m_npcType == 1 && strcmp(npc->m_mapName, mapName.c_str()) == 0)
		{
			++count;
			event->StopDungern();
			++event->m_DeleteCount;
		}
	}
	return count;
}

// OFFSET: 0x0073705A
// FUNCTION: fn_20751
void CNpcSvr::FinalDungeonNpc(int in_AID)
{
	m_staticNpcMgr.Delete(in_AID);
}

// OFFSET: 0x00736E27
// FUNCTION: fn_20746
bool CNpcSvr::AddDunGeon(const char* in_MapName, unsigned int in_InstantID)
{
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcsvr.cpp", 799, "Start Dungeon Script Start mapName = %s ident %d",
		in_MapName, in_InstantID);
	int result = RunEvent_Dungeon(0, 0, 0, 0, std::string(in_MapName), in_InstantID, false);
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcsvr.cpp", 803, "End Dungeon Script Start mapName = %s ident %d",
		in_MapName, in_InstantID);
	return result != 0 ? true : false;
}

// OFFSET: 0x00737E22
// FUNCTION: fn_20758
int CNpcSvr::RunEvent_Dungeon(int in_PCID, int in_NpcID, int in_Index, int in_Time, std::string in_MapName,
	unsigned int in_InstantID, bool in_OnInit)
{
	CNpcEvent* event = m_pool.Alloc();
	if (event == NULL)
		return 0;
	if (in_MapName.size() < 1)
		return 0;

	// an instance map's name without its 3 byte number and ".gat"
	std::string name = in_MapName.substr(3, in_MapName.size() - 7);
	CDGNpcBin* bin = CDGNpcMgr::GetObj()->FindDunGeonBin(name.c_str());
	if (bin == NULL)
	{
		WriteInstantMapTrace(g_cpInstantMapTraceLog, "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcsvr.cpp", 0x331, 0, 0, "instantmap script not found!!! [%s]", in_MapName.c_str());
		WriteInstantMapTrace(g_cpInstantMapTraceLog, "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcsvr.cpp", 0x332, 0, 0, "instantmap please check /npcdata/DungeonList.txt");
		MemorialDungeon::WriteLog(CMemorialDungeonFileLog::GetObj(), "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcsvr.cpp", 0x337, 0, 0,
			"instantmap script not found!!! [%s]", in_MapName.c_str());
		MemorialDungeon::WriteLog(CMemorialDungeonFileLog::GetObj(), "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcsvr.cpp", 0x338, 0, 0,
			"instantmap please check /npcdata/DungeonList.txt");
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcsvr.cpp", 825, "Please Check File : /npcdata/DungeonList.txt ");
		m_pool.Free(event);
		// 0x66779b: no script is a failure
		return 0;
	}
	if (!event->Run_Dungeon(&m_staticNpcMgr, &bin->m_binBuf, in_MapName.substr(0, 3).c_str(), in_InstantID, in_PCID,
			in_NpcID, in_Index))
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npcserver\\npcsvr.cpp", 832, "Please Check File : /npcdata/DungeonList.txt ");
		m_pool.Free(event);
		return 0;
	}
	event->m_reserveTime = in_Time;
	event->m_OnInit = in_OnInit;
	++m_eventNo;
	m_eventMap[m_eventNo] = event;
	return m_eventNo;
}

