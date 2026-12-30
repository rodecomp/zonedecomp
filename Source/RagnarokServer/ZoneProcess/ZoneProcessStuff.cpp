// ZoneProcessStuff: the zone's free helper functions (base build: ZoneProcessStuff.obj): the shutdown log, the
// first-class job of a job, the refinery success tables, the server's identity, the random number, the settings and
// the script compile. Written from the base build's code. The tables
// and counters it reads (g_refTbl, g_curTime, g_isNEWHPSP...) belong to units without source: stand-ins in
#include "AegisChanges.h"
#include "stdafx.h"
#include "EQUIPSLOTINFO.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include "ZoneProcessStuff.h"
#include "../shared/NCriticalErrorLog.h"
#include "../shared/ServerInfo.h"
#include "NeoPackageItem.h"
#include "GVar.h"
#include "CharacterNameDictionary.h"
#include "ObjectRecycleMgr.h"
#include "NLuaMonsterAIMgr.h"
#include "AsyncDBWork/LogonPermitADBWork.h"
#include "AsyncDBWork/SaveBodyItemADBWork.h"
#include "AsyncDBWork/SaveCartADBWork.h"
#include "AsyncDBWork/LoadCartADBWork.h"
#include "AsyncDBWork/SaveAllADBWork.h"
#include "AsyncDBWork/EraseQuestDBWork.h"
#include "AsyncDBWork/InsertQuestDBWork.h"
#include "AsyncDBWork/UpdateQuestDBWork.h"
#include "AsyncDBWork/LoadStoreADBWork.h"
#include "AsyncDBWork/SaveStoreADBWork.h"
#include "ITPMgr.h"
#include "MonParameterMgr.h"
#include "SkillTypeInfoMgr.h"
#include "ScriptFileName.h"
#include "ScriptCompiler.h"
#include "../../common/packet.h"
#include "Refining/CRefiningMgr.h"
extern int g_Free_Server;
extern int g_refTbl[5][10];
extern int g_advancedRefTbl[5][10];
extern int g_refTblTen[5][10];

typedef void (*SERVERIDENTITY_CALLBACK)(const char* const);
void ServerIdentity(SERVERIDENTITY_CALLBACK func);

// the logs of the pools and managers the zone writes when it shuts down (the critical error log's output is switched
// on for it)
// OFFSET: 0x006923BF
// FUNCTION: fn_16488
void shutdownlog()
{
	bool output = NCriticalErrorLog::GetObj()->GetOutput();
	NCriticalErrorLog::GetObj()->SetOutput(true);

	if (!NEO_PACKAGEITEM::CActualNeoPackageItem::GetObj()->SaveGift_NumberInfo())
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\zoneprocessstuff.cpp", 63, "error  NEO_PACKAGEITEM::CNeoPackageItem::SaveGift_NumberInfo()");

	if (CGVar::GetObj() != NULL)
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\zoneprocessstuff.cpp", 69, "used memory = %.2f Mbytes(%u Bytes)",
			CGVar::GetObj()->GetUsedMemoryBytes() / 1024.0 / 1024.0, CGVar::GetObj()->GetUsedMemoryBytes());

	if (CCharacterNameDictionary::GetObj() != NULL)
		CCharacterNameDictionary::GetObj()->shutdownlog();

	if (CObjectRecycleMgr<CLogonPermitADBWork>::Instance() != NULL)
	{
		CObjectRecycleMgr<CLogonPermitADBWork>* mgr = CObjectRecycleMgr<CLogonPermitADBWork>::Instance();
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\zoneprocessstuff.cpp", 84, "LogonPermitADBWorkRecycleMgr Max Object new(%d) delete(%d) max(%d)", mgr->GetObjectNewCnt(),
			mgr->GetObjectDeleteCnt(), mgr->GetObjectMaxCnt());
	}
	if (CObjectRecycleMgr<CSaveBodyItemADBWork>::Instance() != NULL)
	{
		CObjectRecycleMgr<CSaveBodyItemADBWork>* mgr = CObjectRecycleMgr<CSaveBodyItemADBWork>::Instance();
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\zoneprocessstuff.cpp", 96, "SaveBodyItemADBWork RecycleMgr Max Object new(%d) delete(%d) max(%d)", mgr->GetObjectNewCnt(),
			mgr->GetObjectDeleteCnt(), mgr->GetObjectMaxCnt());
	}
	if (CObjectRecycleMgr<CSaveCartADBWork>::Instance() != NULL)
	{
		CObjectRecycleMgr<CSaveCartADBWork>* mgr = CObjectRecycleMgr<CSaveCartADBWork>::Instance();
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\zoneprocessstuff.cpp", 108, "SaveCartADBWork RecycleMgr Max Object new(%d) delete(%d) max(%d)", mgr->GetObjectNewCnt(),
			mgr->GetObjectDeleteCnt(), mgr->GetObjectMaxCnt());
	}
	if (CObjectRecycleMgr<CLoadCartADBWork>::Instance() != NULL)
	{
		CObjectRecycleMgr<CLoadCartADBWork>* mgr = CObjectRecycleMgr<CLoadCartADBWork>::Instance();
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\zoneprocessstuff.cpp", 118, "LoadCartADBWork RecycleMgr Max Object new(%d) delete(%d) max(%d)", mgr->GetObjectNewCnt(),
			mgr->GetObjectDeleteCnt(), mgr->GetObjectMaxCnt());
	}
	if (CObjectRecycleMgr<CSaveAllADBWork>::Instance() != NULL)
	{
		CObjectRecycleMgr<CSaveAllADBWork>* mgr = CObjectRecycleMgr<CSaveAllADBWork>::Instance();
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\zoneprocessstuff.cpp", 128, "SaveAllADBWorkRecycleMgr Max Object new(%d) delete(%d) max(%d)", mgr->GetObjectNewCnt(),
			mgr->GetObjectDeleteCnt(), mgr->GetObjectMaxCnt());
	}
	if (CObjectRecycleMgr<CEraseQuestDBWork>::Instance() != NULL)
	{
		CObjectRecycleMgr<CEraseQuestDBWork>* mgr = CObjectRecycleMgr<CEraseQuestDBWork>::Instance();
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\zoneprocessstuff.cpp", 151, "CEraseQuestDBWork RecycleMgr Max Object new(%d) delete(%d) max(%d)", mgr->GetObjectNewCnt(),
			mgr->GetObjectDeleteCnt(), mgr->GetObjectMaxCnt());
	}
	if (CObjectRecycleMgr<CInsertQuestDBWork>::Instance() != NULL)
	{
		CObjectRecycleMgr<CInsertQuestDBWork>* mgr = CObjectRecycleMgr<CInsertQuestDBWork>::Instance();
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\zoneprocessstuff.cpp", 159, "CInsertQuestDBWork RecycleMgr Max Object new(%d) delete(%d) max(%d)", mgr->GetObjectNewCnt(),
			mgr->GetObjectDeleteCnt(), mgr->GetObjectMaxCnt());
	}
	if (CObjectRecycleMgr<CUpdateQuestDBWork>::Instance() != NULL)
	{
		CObjectRecycleMgr<CUpdateQuestDBWork>* mgr = CObjectRecycleMgr<CUpdateQuestDBWork>::Instance();
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\zoneprocessstuff.cpp", 167, "CUpdateQuestDBWork RecycleMgr Max Object new(%d) delete(%d) max(%d)", mgr->GetObjectNewCnt(),
			mgr->GetObjectDeleteCnt(), mgr->GetObjectMaxCnt());
	}
	if (CObjectRecycleMgr<CEraseQuestDBWorkEX>::Instance() != NULL)
	{
		CObjectRecycleMgr<CEraseQuestDBWorkEX>* mgr = CObjectRecycleMgr<CEraseQuestDBWorkEX>::Instance();
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\zoneprocessstuff.cpp", 176, "CEraseQuestDBWorkEX RecycleMgr Max Object new(%d) delete(%d) max(%d)",
			mgr->GetObjectNewCnt(), mgr->GetObjectDeleteCnt(), mgr->GetObjectMaxCnt());
	}
	if (CObjectRecycleMgr<CInsertQuestDBWorkEX>::Instance() != NULL)
	{
		CObjectRecycleMgr<CInsertQuestDBWorkEX>* mgr = CObjectRecycleMgr<CInsertQuestDBWorkEX>::Instance();
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\zoneprocessstuff.cpp", 184, "CInsertQuestDBWorkEX RecycleMgr Max Object new(%d) delete(%d) max(%d)",
			mgr->GetObjectNewCnt(), mgr->GetObjectDeleteCnt(), mgr->GetObjectMaxCnt());
	}
	if (CObjectRecycleMgr<CUpdateQuestDBWorkEX>::Instance() != NULL)
	{
		CObjectRecycleMgr<CUpdateQuestDBWorkEX>* mgr = CObjectRecycleMgr<CUpdateQuestDBWorkEX>::Instance();
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\zoneprocessstuff.cpp", 192, "CUpdateQuestDBWorkEX RecycleMgr Max Object new(%d) delete(%d) max(%d)",
			mgr->GetObjectNewCnt(), mgr->GetObjectDeleteCnt(), mgr->GetObjectMaxCnt());
	}
	if (CObjectRecycleMgr<CLoadStoreADBWork>::Instance() != NULL)
	{
		CObjectRecycleMgr<CLoadStoreADBWork>* mgr = CObjectRecycleMgr<CLoadStoreADBWork>::Instance();
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\zoneprocessstuff.cpp", 205, "LoadStoreADBWorkRecycleMgr Max Object new(%d) delete(%d) max(%d)", mgr->GetObjectNewCnt(),
			mgr->GetObjectDeleteCnt(), mgr->GetObjectMaxCnt());
	}
	if (CObjectRecycleMgr<CSaveStoreADBWork>::Instance() != NULL)
	{
		CObjectRecycleMgr<CSaveStoreADBWork>* mgr = CObjectRecycleMgr<CSaveStoreADBWork>::Instance();
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\zoneprocessstuff.cpp", 215, "SaveStoreADBWorkRecycleMgr Max Object new(%d) delete(%d) max(%d)", mgr->GetObjectNewCnt(),
			mgr->GetObjectDeleteCnt(), mgr->GetObjectMaxCnt());
	}

	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\zoneprocessstuff.cpp", 236, "__LUAMONSTERAI %.2f Mbytes",
		NLuaMonsterAIMgr::GetObj() != NULL ? NLuaMonsterAIMgr::GetObj()->GetUsedMemoryBytes() / 1024.0 / 1024.0 : 0.0);

	NCriticalErrorLog::GetObj()->SetOutput(output);
}

// a job's pure (first-class) job: the high and baby jobs map to their base, the rest to themselves
// OFFSET: 0x00691E5C
// FUNCTION: fn_16480
int GetPureJob(int job)
{
	switch (job)
	{
	case JT_NOVICE:
	case JT_NOVICE_H:
	case JT_NOVICE_B:
		return JT_NOVICE;
	case JT_SWORDMAN:
	case JT_SWORDMAN_H:
	case JT_SWORDMAN_B:
		return JT_SWORDMAN;
	case JT_MAGICIAN:
	case JT_MAGICIAN_H:
	case JT_MAGICIAN_B:
		return JT_MAGICIAN;
	case JT_ARCHER:
	case JT_ARCHER_H:
	case JT_ARCHER_B:
		return JT_ARCHER;
	case JT_ACOLYTE:
	case JT_ACOLYTE_H:
	case JT_ACOLYTE_B:
		return JT_ACOLYTE;
	case JT_MERCHANT:
	case JT_MERCHANT_H:
	case JT_MERCHANT_B:
		return JT_MERCHANT;
	case JT_THIEF:
	case JT_THIEF_H:
	case JT_THIEF_B:
		return JT_THIEF;
	case JT_KNIGHT:
	case JT_KNIGHT_H:
	case JT_KNIGHT_B:
		return JT_KNIGHT;
	case JT_PRIEST:
	case JT_PRIEST_H:
	case JT_PRIEST_B:
		return JT_PRIEST;
	case JT_WIZARD:
	case JT_WIZARD_H:
	case JT_WIZARD_B:
		return JT_WIZARD;
	case JT_BLACKSMITH:
	case JT_BLACKSMITH_H:
	case JT_BLACKSMITH_B:
		return JT_BLACKSMITH;
	case JT_HUNTER:
	case JT_HUNTER_H:
	case JT_HUNTER_B:
		return JT_HUNTER;
	case JT_ASSASSIN:
	case JT_ASSASSIN_H:
	case JT_ASSASSIN_B:
		return JT_ASSASSIN;
	case JT_CRUSADER:
	case JT_CRUSADER_H:
	case JT_CRUSADER_B:
		return JT_CRUSADER;
	case JT_MONK:
	case JT_MONK_H:
	case JT_MONK_B:
		return JT_MONK;
	case JT_SAGE:
	case JT_SAGE_H:
	case JT_SAGE_B:
		return JT_SAGE;
	case JT_ROGUE:
	case JT_ROGUE_H:
	case JT_ROGUE_B:
		return JT_ROGUE;
	case JT_ALCHEMIST:
	case JT_ALCHEMIST_H:
	case JT_ALCHEMIST_B:
		return JT_ALCHEMIST;
	case JT_BARD:
	case JT_BARD_H:
	case JT_BARD_B:
		return JT_BARD;
	case JT_DANCER:
	case JT_DANCER_H:
	case JT_DANCER_B:
		return JT_DANCER;
	case JT_RUNE_KNIGHT:
	case JT_RUNE_KNIGHT_H:
	case JT_RUNE_KNIGHT_B:
		return JT_RUNE_KNIGHT;
	case JT_ARCHBISHOP:
	case JT_ARCHBISHOP_H:
	case JT_ARCHBISHOP_B:
		return JT_ARCHBISHOP;
	case JT_WARLOCK:
	case JT_WARLOCK_H:
	case JT_WARLOCK_B:
		return JT_WARLOCK;
	case JT_MECHANIC:
	case JT_MECHANIC_H:
	case JT_MECHANIC_B:
		return JT_MECHANIC;
	case JT_RANGER:
	case JT_RANGER_H:
	case JT_RANGER_B:
		return JT_RANGER;
	case JT_GUILLOTINE_CROSS:
	case JT_GUILLOTINE_CROSS_H:
	case JT_GUILLOTINE_CROSS_B:
		return JT_GUILLOTINE_CROSS;
	case JT_ROYAL_GUARD:
	case JT_ROYAL_GUARD_H:
	case JT_ROYAL_GUARD_B:
		return JT_ROYAL_GUARD;
	case JT_SURA:
	case JT_SURA_H:
	case JT_SURA_B:
		return JT_SURA;
	case JT_SORCERER:
	case JT_SORCERER_H:
	case JT_SORCERER_B:
		return JT_SORCERER;
	case JT_SHADOW_CHASER:
	case JT_SHADOW_CHASER_H:
	case JT_SHADOW_CHASER_B:
		return JT_SHADOW_CHASER;
	case JT_GENETIC:
	case JT_GENETIC_H:
	case JT_GENETIC_B:
		return JT_GENETIC;
	case JT_MINSTREL:
	case JT_MINSTREL_H:
	case JT_MINSTREL_B:
		return JT_MINSTREL;
	case JT_WANDERER:
	case JT_WANDERER_H:
	case JT_WANDERER_B:
		return JT_WANDERER;
	case JT_DO_SUMMONER:
	case JT_DO_SUMMONER_B:
		return JT_DO_SUMMONER;
	case JT_SUPERNOVICE:
	case JT_SUPERNOVICE_B:
		return JT_SUPERNOVICE;
	case JT_SUPERNOVICE2:
	case JT_SUPERNOVICE2_B:
		return JT_SUPERNOVICE2;
	case JT_NINJA:
	case JT_NINJA_B:
		return JT_NINJA;
	case JT_KAGEROU:
	case JT_KAGEROU_B:
		return JT_KAGEROU;
	case JT_OBORO:
	case JT_OBORO_B:
		return JT_OBORO;
	case JT_TAEKWON:
	case JT_TAEKWON_B:
		return JT_TAEKWON;
	case JT_STAR:
	case JT_STAR_B:
		return JT_STAR;
	case JT_LINKER:
	case JT_LINKER_B:
		return JT_LINKER;
	case JT_GUNSLINGER:
	case JT_GUNSLINGER_B:
		return JT_GUNSLINGER;
	case JT_REBELLION:
	case JT_REBELLION_B:
		return JT_REBELLION;
	case JT_STAR_EMPEROR:
	case JT_STAR_EMPEROR_B:
		return JT_STAR_EMPEROR;
	case JT_SOUL_REAPER:
	case JT_SOUL_REAPER_B:
		return JT_SOUL_REAPER;
	}
	return job;
}

// the refinery's success percents by item kind and level (the free server's tables are harder), the tables for
// levels 10 to 19 behind the advanced one
void InitRefinerySuccessPercent()
{
	int refTblFree[5][10] = {
		{80, 70, 70, 60, 60, 40, 40, 20, 20, 10},
		{90, 90, 80, 80, 70, 70, 60, 60, 40, 20},
		{90, 80, 80, 70, 70, 60, 60, 40, 20, 20},
		{80, 80, 70, 70, 60, 60, 50, 20, 20, 20},
		{80, 70, 70, 60, 60, 40, 40, 20, 20, 10}
	};
	int advancedTblFree[5][10] = {
		{100, 100, 100, 100, 60, 40, 40, 20, 20, 10},
		{100, 100, 100, 100, 100, 100, 100, 60, 40, 20},
		{100, 100, 100, 100, 100, 100, 60, 40, 20, 20},
		{100, 100, 100, 100, 100, 60, 50, 20, 20, 20},
		{100, 100, 100, 100, 60, 40, 40, 20, 20, 10}
	};
	int tenTblFree[5][10] = {
		{7, 7, 7, 7, 6, 6, 6, 6, 4, 4},
		{16, 16, 16, 16, 16, 15, 15, 15, 13, 13},
		{16, 16, 16, 16, 16, 15, 15, 15, 13, 13},
		{16, 16, 16, 16, 16, 15, 15, 15, 13, 13},
		{7, 7, 7, 7, 7, 6, 6, 6, 4, 4}
	};
	int refTbl[5][10] = {
		{100, 100, 100, 100, 60, 40, 40, 20, 20, 10},
		{100, 100, 100, 100, 100, 100, 100, 60, 40, 20},
		{100, 100, 100, 100, 100, 100, 60, 40, 20, 20},
		{100, 100, 100, 100, 100, 60, 50, 20, 20, 20},
		{100, 100, 100, 100, 60, 40, 40, 20, 20, 10}
	};
	int advancedTbl[5][10] = {
		{100, 100, 100, 100, 90, 60, 60, 30, 30, 10},
		{100, 100, 100, 100, 100, 100, 100, 90, 60, 20},
		{100, 100, 100, 100, 100, 100, 90, 60, 30, 20},
		{100, 100, 100, 100, 100, 90, 75, 30, 30, 20},
		{100, 100, 100, 100, 90, 60, 60, 30, 30, 10}
	};
	int tenTbl[5][10] = {
		{8, 8, 8, 8, 7, 7, 7, 7, 5, 5},
		{18, 18, 18, 18, 18, 17, 17, 17, 15, 15},
		{18, 18, 18, 18, 18, 17, 17, 17, 15, 15},
		{18, 18, 18, 18, 18, 17, 17, 17, 15, 15},
		{8, 8, 8, 8, 8, 7, 7, 7, 5, 5}
	};

	if (g_Free_Server == 1)
	{
		memcpy_s(g_refTbl, sizeof(g_refTbl), refTblFree, sizeof(refTblFree));
		memcpy_s(g_advancedRefTbl, sizeof(g_advancedRefTbl), advancedTblFree, sizeof(advancedTblFree));
		memcpy_s(g_refTblTen, sizeof(g_refTblTen), tenTblFree, sizeof(tenTblFree));
	}
	else
	{
		memcpy_s(g_refTbl, sizeof(g_refTbl), refTbl, sizeof(refTbl));
		memcpy_s(g_advancedRefTbl, sizeof(g_advancedRefTbl), advancedTbl, sizeof(advancedTbl));
		memcpy_s(g_refTblTen, sizeof(g_refTblTen), tenTbl, sizeof(tenTbl));
	}
}

int GetRefinerySuccessPercent(int in_Kind, int in_Level, bool in_Advanced)
{
	return CRefiningMgr::GetObj()->GetPercent(in_Kind, in_Level, in_Advanced);  // 0x712b92
}

// OFFSET: 0x00691DF6
// FUNCTION: fn_16479
int GetLocalServerID()
{
	static int g_serverID = g_serverInfo.GetLocalServerID();
	return g_serverID;
}

// a number between the two, from rand and the performance counter
// OFFSET: 0x006921F2
// FUNCTION: fn_16482
int GetServerRandom(int in_Min, int in_Max)
{
	int range = abs(in_Max - in_Min) + 1;
	LARGE_INTEGER counter;
	QueryPerformanceCounter(&counter);
	if (in_Min >= in_Max)
		in_Min = in_Max;
	return in_Min + (unsigned int)(rand() + counter.LowPart) % range;
}

extern int g_isNEWHPSP;
extern int g_isMANNER_POINT;
extern int g_isKillerSystem;
extern long g_curTime;

// OFFSET: 0x00692235
// FUNCTION: fn_16484
int IsSetting(unsigned int in_Kind)
{
	int result = 0;
	switch (in_Kind)
	{
	case 0:
		result = g_isNEWHPSP;
		break;
	case 1:
		result = g_isMANNER_POINT;
		break;
	case 2:
		result = g_isKillerSystem;
		break;
	}
	return result;
}

// OFFSET: 0x00692265
// FUNCTION: fn_16485
void OutputServerIdentity(const char* const in_Name)
{
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\zoneprocessstuff.cpp", 0x398, in_Name);
}

extern const char* g_BuildTime;  // ZoneProcess2nd.cpp
// OFFSET: 0x0069231E
// FUNCTION: fn_16487
void ZoneServerIdentity()
{
	bool output = NCriticalErrorLog::GetObj()->GetOutput();
	NCriticalErrorLog::GetObj()->SetOutput(true);
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\zoneprocessstuff.cpp", 0x3b8, "========== server identity check start ...");
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\zoneprocessstuff.cpp", 953, "build version : %s", g_BuildTime);
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\zoneprocessstuff.cpp", 956, "XXXXXXX-XXXXXXX-XXXXXXX-XXXXXXX-XXXXXXX");  // 0x692375
	ServerIdentity(OutputServerIdentity);
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\zoneprocessstuff.cpp", 962, "========== server identity check end ...");
	NCriticalErrorLog::GetObj()->SetOutput(output);
}

// OFFSET: 0x00691DC1
// FUNCTION: fn_16478
void CopyEquipItemSlotInfo(EQUIPSLOTINFO* out_Slot, EQUIPSLOTINFO* in_Slot)
{
	if (out_Slot == NULL)
		return;

	if (in_Slot != NULL)
	{
		out_Slot->info[0] = in_Slot->info[0];
		out_Slot->info[1] = in_Slot->info[1];
		out_Slot->info[2] = in_Slot->info[2];
		out_Slot->info[3] = in_Slot->info[3];
	}
	else
	{
		out_Slot->info[0] = 0;
		out_Slot->info[1] = 0;
		out_Slot->info[2] = 0;
		out_Slot->info[3] = 0;
	}
}

// OFFSET: 0x0069222F
// FUNCTION: fn_16483
long GetServerTime()
{
	return g_curTime;
}

// writes the item, monster and skill definition files and compiles the scripts
// OFFSET: 0x00692285
// FUNCTION: fn_16486
bool ScriptCompile()
{
	CScriptCompiler compiler;
	g_itpMgr.Save(GetScriptFileName(SCRIPT_FILE_ITP_DEF));
	g_monParameter.SaveToFileMobName(GetScriptFileName(SCRIPT_FILE_MOBNAME_DEF));
	g_monParameter.SaveToFileNpcSpr(GetScriptFileName(SCRIPT_FILE_NPCSPR_DEF));
	g_skillTypeInfoMgr.SaveToFile(GetScriptFileName(SCRIPT_FILE_SKILL_DEF));
	if (!compiler.Init())
	{
		MessageBoxA(NULL, "SCRIPT COMPILE FAIL !!", "ERROR", 0);
		return false;
	}
	return true;
}

// OFFSET: 0x006921BD
// FUNCTION: fn_16481
const char* GetRootPath()
{
	static bool bFirstTime = true;
	static char szPath[MAX_PATH];
	if (bFirstTime)
	{
		bFirstTime = false;
		GetModuleFileNameA(NULL, szPath, MAX_PATH);
		*strrchr(szPath, '\\') = 0;
	}
	return szPath;
}

void OutputDebugLog(bool in_Flag)
{
	NCriticalErrorLog* log = NCriticalErrorLog::GetObj();
	bool output = log->GetOutput();
	log->SetOutput(true);
	NCriticalErrorLog::GetObj()->WriteFmt("ZoneProcessStuff.cpp", 990, "[DaemonServer] shotdown request from daemonserver");
	NCriticalErrorLog::GetObj()->SetOutput(output);
}
