// CProcessMgr.cpp: the zone's main thread (CProcessMgr) with its startup and cleanup steps, and the globals the base
// build defines here (the log recorder and the database logs, the attack motion times, the NPC server...). Startup and
// base build's cut.
#define _USE_32BIT_TIME_T  // time_t as the zone has it
#include "AegisBuilds.h"
#include <new>
#include <time.h>
#include <process.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CProcessMgr.h"
#include "N3MessageMgr.h"
#include "NOutputTextMgr.h"
#include "CNewLogRecoder.h"
#include "CThreadAffinityMgr.h"
#include "CDumpAnalysisHelper.h"
#include "CZSAcceptHandler.h"
#include "CZSAcceptThread.h"
#include "CImportantItem.h"
#include "Path.h"
#include "NpcSvr.h"
#include "CharMTInfo.h"
#include "CUserBlockMgr.h"
#include "MakingLog.h"
#include "RefiningLog.h"
#include "SkillLog.h"
#include "StatusLog.h"
#include "CompositionLog.h"
#include "PresentLog.h"
#include "HomunLog.h"
#include "ItemLog.h"
#include "PetLog.h"
#include "MercenaryLog.h"
#include "ChangeMaterialLog.h"
#include "GMWhisperLog.h"
#include "LevelLog.h"
#include "MapResMgr.h"
#include "ScriptEventMgr.h"
#include "CharacterMgr.h"
#include "Client/C2ClientMgr.h"
#include "QuestEventMgr.h"
#include "CashItemShopDB.h"
#include "MakerRankMgr.h"
#include "ServerInfo.h"
#include "NIPAddr.h"
#include <mmsystem.h>
#include "CAuctionCtrl.h"
#include "AsyncDBWork/NAsyncDBMgr.h"
#include "AdvancedDBLog/AdvancedDBLogMgr.h"
#include "CZoneProcessConfigMgr.h"
#include "CAsyncStreamRecycleMgr.h"
#include "CEnumConditionStateMgr.h"
#include "CFPS.h"
#include "CObjectAIDGenerator.h"
#include "CRecyclePCObjectMgr.h"
#include "CRecycleARItemMgr.h"
#include "CReassemblyPacketMgr.h"
#include "CScriptEnumMgr.h"
#include "CSmeltingSystem.h"
#include "CTWSSCashDB.h"
#include "Instant_Map/InstantMapMgr.h"
#include "NLuaMonsterAIMgr.h"
#include "NpcMobRecycleMgr.h"
#include "PartyBookingSystemMgr.h"
#include "SSIMgr.h"
#include "TimeEventNotify.h"
#include "AsyncDBWork/NAsyncWork.h"
#include "QuestArlimiMgr.h"
#include "QuestEventMgr.h"
#include "NNetworkMgr.h"
#include "CFontShopMgr.h"
#include "CZoneProcessLocalConfigMgr.h"
#include "ITPMgr.h"
#include "SkillTypeInfoMgr.h"
#include "ItemReuseLimit.h"
#include "DSNFiles.h"
#include "Memorial_Dungeon/MemorialDungeonMgr.h"
#include "N2System/N2SystemMgr.h"
#include "AsyncDBWork/NSystemMgr.h"
#include "MercenaryConfiguration.h"
#include "MercenarySkillMgr.h"
#include "PCBattleMercenary.h"  // its CMercenaryDBV2 (MercenaryDBV2.h repeats the class)
#include "ZoneProcessStuff.h"
#include "CMonsterTransformMgr.h"
#include "Achievement/CAchievementMgr.h"
#include "CheckAttendance/CCheckAttendanceMgr.h"
#include "Rodex/CRodexMgr.h"
#include "ItemRandomOption/CItemRandomOptMgr.h"
#include "MacroDetector/CMacroDetectorMgr.h"
#include "CStoreAssistant.h"
#include "LapineBox/CLapineBoxMgr.h"
#include "PreventDuplicateUse/CPCPreventDuplicateUseItemMgr.h"
#include "PrivateAirplane/CPrivateAirplaneMgr.h"
#include "CCountSummonMgr.h"
#include "CSummonMonsterOnDeathMgr.h"
#include "CDynamicNpcMgr.h"
#include "CMonParameterFlagger.h"
#include "PetEvolution/CPetEvolutionMgr.h"
#include "Refining/CRefiningMgr.h"
#include "StylingShop/CStylingShopMgr.h"
#include "Banking/CBankingMgr.h"
#include "CRecycleQuestEventObjectMgr.h"
#include "CZoneStrMgr.h"
#include "CBigMonster.h"
#include "CCollection.h"
#include "NeoPackageItem.h"
#include "CreatePackageScript.h"
#include "ItemPackageScript.h"
#include "MobTombInfo.h"
#include "BroadCastingSpecialItemListMgr.h"
#include "GeneticSlingItemMgr.h"
#include "ObjectRecycleMgr.h"
#include "AsyncDBWork/SaveBodyItemADBWork.h"
#include "AsyncDBWork/SaveCartADBWork.h"
#include "AsyncDBWork/LoadCartADBWork.h"
#include "AsyncDBWork/SaveStoreADBWork.h"
#include "AsyncDBWork/GuildStorageADBWorks.h"
#include "AsyncDBWork/BankingADBWorks.h"
#include "AsyncDBWork/LoadStoreADBWork.h"
#include "AsyncDBWork/EraseQuestDBWork.h"
#include "AsyncDBWork/InsertQuestDBWork.h"
#include "AsyncDBWork/UpdateQuestDBWork.h"
#include "AsyncDBWork/SaveAllADBWork.h"
#include "AsyncDBWork/PartyBookingInsertADBWork.h"
#include "AsyncDBWork/PartyBookingDeleteADBWork.h"
#include "AmpLogonPermit.h"
#include "NPCElemental.h"
#include "PartyBookingSearchWork.h"
#include "Genetic3rd2SkillDataMgr.h"
#include "ChangeMaterialMgr.h"
#include "UseItemBlockWhenSitdownMgr.h"
#include "CSKCastingApplyObjMgr.h"
#include "LevelPenaltyMgr.h"
#include "ZoneSkillGroupUniqueIDGenerator.h"
#include "ZoneUniqueIDGenerator.h"
#include "CDisconnectLog.h"
#include "SectionLog.h"
#include "CStaticNPCAIDGenerator.h"
#include "CCookingSystem.h"
#include "CClanSystem.h"
#include "CEntryQueueMgr.h"
#include "AsyncDBWork/BargainSaleADBWorks.h"
#include "NewPoisonItemInfo.h"
#include "MapTypePropertyMgr.h"
#include "EStateTypeInfoMgr.h"
#include "CMapInfoMgr.h"
#include "SimpleCashItemShopScript.h"
#include "CharacterNameDictionary.h"
#include "CheckUseItemList.h"
#include "CAgitInvestMgr.h"
#include "UIDGenerator.h"
#include "StatpointPerLevel.h"
#include "FSMMgr.h"
#include "ExpParameter.h"
#include "MaxHpSp.h"
#include "MonParameterMgr.h"
#include "AgitDB.h"
#include "MEventDB.h"
#include "PEventDB.h"
#include "GlobalVarDB.h"
#include "StorePasswordDB.h"
#include "LottoDB.h"
#include "JobCodeForItem.h"
#include "RoomMgr.h"
#include "ZoneScript.h"
#include "PetDefaultValue.h"
#include "ItemServer/specialitemmgr.h"
#include "PvPScoreDB.h"
#include "CharInfoDB.h"
#include "PetDB.h"
#include "MercenaryDB.h"
#include "PCSkillDB.h"
#include "MakerRankDB.h"
#include "PKInfoMgr.h"
#include "StatusPlusInfoByJLV.h"
#include "ZGuildInfoDB.h"
#include "ZGuildMgr.h"
#include "MVPInfo.h"
#include "CashItemShopScript.h"

extern "C" void CleanupGameguardAuth();  // ggsrvlib (GameGuard's server library)
extern CPathData g_pathData;           // ZoneProcess.cpp
extern int g_isGameGuardOn;              // ZoneProcess.cpp
extern long g_curTime;                   // ZoneProcess.cpp: the time of the main loop's turn
extern int g_loopCountPerSec;            // ZoneProcess.cpp: main loop turns per second
extern double g_ProcessTime;             // ZoneProcess.cpp: the last turn's time (ms)
extern double g_MaxProcessTime;          // ZoneProcess.cpp: the longest turn's time (ms)

CNpcSvr g_npcSvr;
CNewLogRecoder g_logRecorder;
CCharMTInfo g_charMTInfo;
CUserBlockMgr g_UserBlockMgr;
CMakingLog g_makingLog;
CRefiningLog g_refiningLog;
CSkillLog g_skillLog;
CStatusLog g_statusLog;
CCompositionLog g_compositionLog;
CPresentLog g_presentLog;
CHomunLog g_homunLog;
CGMWhisperLog g_gmWhisperLog;

CProcessMgr* CProcessMgr::m_cpSelf = NULL;

extern int g_isNpcSkip;
const char* const GetCharDBPwd();
extern CItemList g_metalItemList;
extern CItemList g_weaponItemList;
extern CItemList g_potionItemList;
extern CPCSkillDB g_pcSkillDB;
extern CMakerRankDB g_makerRankDB;
extern char g_GlobaldbPWD[64];
extern int g_isMobileEventOn;
extern int g_storePasswordCheck;   // ZoneProcess.cpp, no source
extern int g_cashShopPasswordCheck;
extern int g_lottoCheck;
extern "C" int InitGameguardAuth(const char* in_path, int in_count);  // ggsrvlib
extern CZGuildInfoDB g_ZGuildDB;   // ZoneProcess2nd.cpp
extern char g_dbPWD[64];
extern int g_characterServerPort;
void Decrypt(const char* encBuf, unsigned char* decBuf);  // shared/shared.cpp
extern CItemLog g_itemLog;
extern CPetLog g_petLog;
extern CChangeMaterialLog g_ChagneMaterialLog;

namespace {

typedef std::tr1::tuple<bool, std::string, std::string> StartupResult;

const char LOG_DSN_FILE[] = "log.dsn";
const char GLOBALINFO_DSN_FILE[] = "globalinfo.dsn";
// the UID generator, the party booking, the item/monster/guild/map data and the databases, the scripts and the game guard
StartupResult ZsvrStartup1st()
{
#define FAIL_CREATE(name) return StartupResult(false, "CreateInstance()", name)
#define FAIL_INIT(name) return StartupResult(false, "Init()", name)
	if (!CUIDGenerator::CreateInstance())
		FAIL_CREATE("CUIDGenerator");
	if (!CUIDGenerator::GetObj()->Init())
		FAIL_INIT("CUIDGenerator");
	if (!CPartyBookingSystemMgr::CreateInstance(CHARACTER_DSN_FILE, CZoneProcessConfigMgr::GetObj()->GetCharacterPwd().c_str()))
		FAIL_CREATE("CPartyBookingSystemMgr");
	if (!CObjectRecycleMgr<CPartyBookingUpdateADBWork>::CreateInstance(50))
		FAIL_CREATE("CObjectRecycleMgr<CPartyBookingUpdateADBWork>");
	if (!CObjectRecycleMgr<CPartyBookingInsertADBWork>::CreateInstance(50))
		FAIL_CREATE("CObjectRecycleMgr<CPartyBookingInsertADBWork>");
	if (!CObjectRecycleMgr<CPartyBookingDeleteADBWork>::CreateInstance(50))
		FAIL_CREATE("CObjectRecycleMgr<CPartyBookingDeleteADBWork>");
	if (!CObjectRecycleMgr<CPartyBookingSearchWork>::CreateInstance(50))
		FAIL_CREATE("CObjectRecycleMgr<CPartyBookingSearchWork>");
	if (!CCheckUseItemList::CreateInstance())
		FAIL_CREATE("CCheckUseItemList");
	g_statpointPerLevel.LoadStatpointPerLevel();
	g_fsmMgr.Init();
	NOutputTextMgr::GetObj()->InsertFmt("exp information loading...");
	g_expParameter.Init();
	NOutputTextMgr::GetObj()->InsertFmt("exp information loading complete...");
	NOutputTextMgr::GetObj()->InsertFmt("item information loading...");
	g_itpMgr.Init();
	NOutputTextMgr::GetObj()->InsertFmt("item information loading...complete");
	g_metalItemList.LoadFromFile(g_pathData.SetFileName("metalitemlist.scp"), 0x1317d93);
	g_weaponItemList.LoadFromFile(g_pathData.SetFileName("weaponitemList.scp"), 0x1317d93);
	g_potionItemList.LoadFromFile(g_pathData.SetFileName("potionitemList.scp"), 0x131a433);
	if (!CMonParameterFlagger::CreateInstance())
		FAIL_CREATE("CMonParameterFlagger");
	if (!CMonParameterFlagger::GetObj()->InitFlagTable())
		return StartupResult(false, "InitFlagTable()", "InstanceCMonParameterFlagger()");
	NOutputTextMgr::GetObj()->InsertFmt("monster information loading...");
	g_monParameter.Init();
	if (!CSummonMonsterOnDeathMgr::CreateInstance())
		FAIL_CREATE("CSummonMonsterOnDeathMgr");
	NOutputTextMgr::GetObj()->InsertFmt("monster information loading...complete");
	g_maxHpSp.Init();
	g_maxHpSp.LoadMaxHPSP();
	if (!CMapResMgr::CreateInstance())
		FAIL_CREATE("CMapResMgr");
	if (!CAgitInvestMgr::CreateInstance())
		FAIL_CREATE("CAgitInvestMgr");
	if (!InstanceCAgitInvestMgr()->Init())
		FAIL_INIT("CAgitInvestMgr");
	if (!CAgitDB::CreateInstance())
		FAIL_CREATE("CAgitDB");
	g_mvpInfo.LoadInfoFromDB();
	g_charMTInfo.Init();
	if (g_characterServerPort)
		g_serverInfo.SetServerPort(g_serverInfo.GetDestinationSID(1), g_characterServerPort);
	g_ZGuildMgr.Init(GetPrivateProfileIntA("ETC", "MAXGUILD", 0, ".\\RO.inf"));
	NOutputTextMgr::GetObj()->InsertFmt("guild max number = %d", g_ZGuildMgr.GetFreeSize());
	if (!CCharacterNameDictionary::CreateInstance())
		FAIL_CREATE("CCharacterNameDictionary");
	if (!CSimpleCashShopScript::CreateInstance())
		FAIL_CREATE("CSimpleCashShopScript");
	if (!CCashItemShopScript::GetObj()->Init())
		FAIL_INIT("CCashItemShopScript");
	g_importantItem.LoadImportantItem();
	if (!CMapInfoMgr::CreateInstance())
		FAIL_CREATE("CMapInfoMgr");
	if (!CPvPScoreDB::CreateInstance())
		FAIL_CREATE("CPvPScoreDB");
	if (!CCharInfoDB::CreateInstance())
		FAIL_CREATE("CCharInfoDB");
	if (!CPetDB::CreateInstance())
		FAIL_CREATE("CPetDB");
	g_skillTypeInfoMgr.Init();
	if (!CMakerRankMgr::CreateInstance())
		FAIL_CREATE("CRankingMgr");
	if (!CPKInfoMgr::CreateInstance())
		FAIL_CREATE("CPKInfoMgr");
	g_StatusPlusnfoByJLV.Init();
	if (!EStateTypeInfoMgr::CreateInstance())
		FAIL_CREATE("EStateTypeInfoMgr");
	if (!CMapTypePropertyMgr::CreateInstance())
		FAIL_CREATE("CMapTypePropertyMgr");
	const std::pair<bool, std::string> mapResult = InstanceCMapResMgr()->Init(g_serverInfo.GetLocalServerID());
	if (!mapResult.first)
		return StartupResult(false, "Init()", mapResult.second);
	if (!CRecycleARItemMgr::CreateInstance())
		return StartupResult(false, "CreateInstance", "CRecycleARItemMgr");
	if (!CCharacterMgr::CreateInstance())
		FAIL_CREATE("CCharacterMgr");
	NOutputTextMgr::GetObj()->InsertFmt("characterMgr Init(%d)", InstanceCZoneProcessLocalConfigMgr()->GetMaxCharacterCount());
	InstanceCCharacterMgr()->Init(InstanceCZoneProcessLocalConfigMgr()->GetMaxCharacterCount());
	if (!CRecyclePCObjectMgr::CreateInstance(InstanceCZoneProcessLocalConfigMgr()->GetMaxCharacterCount()))
		FAIL_CREATE("CRecyclePCObjectMgr");
	NOutputTextMgr::GetObj()->InsertFmt("roomMgr Init(%d)", 0x1388);
	g_roomMgr.Init(0x1388);
	g_summonItemTable.LoadFromFile(g_pathData.SetFileName("ItemSummonList.txt"));
	g_summonMonsterTable.LoadFromFile(g_pathData.SetFileName("MonsterSummonList.txt"));
	g_summonMobBySkillTable.LoadFromFile(g_pathData.SetFileName("ClassChange.txt"));
	if (!CClanSystem::CreateInstance())
		FAIL_CREATE("CClanSystem");
	if (!g_petDefaultValue.Load(g_pathData.SetFileName("PetTable.txt")))
		return StartupResult(false, "Check... PetTable.txt", "g_petDefaultValue");
	if (!CPetEvolutionMgr::CreateInstance())  // 0x68a575
		return StartupResult(false, "CreateInstance()", "CPetEvolutionMgr");
	if (!CPCPreventDuplicateUseItemMgr::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CPCPreventDuplicateUseItemMgr");
	if (!CPCPreventDuplicateUseEfstItemMgr::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CPCPreventDuplicateUseEfstItemMgr");
	if (!g_npcAddSkillInfo.Load(g_pathData.SetFileName("NpcAddSkillInfo.txt")))
		return StartupResult(false, "Check NpcAddSkillInfo.txt", "g_npcAddSkillInfo");
	if (!CScriptEnumMgr::CreateInstance())
		return StartupResult(false, "CreateInstance", "CScriptEnumMgr");
	if (!ScriptCompile())
		return StartupResult(false, "error", "ScriptCompile");
	if (!EStateTypeInfoMgr::GetObj()->InitScript())
		return StartupResult(false, "InitScript()", "InstanceEStateTypeInfoMgr");
	if (!CCookingSystem::CreateInstance())
		return StartupResult(false, "CCookingSystem::CreateInstance()", "CCookingSystem");
	if (!CSmeltingSystem::CreateInstance())
		return StartupResult(false, "CSmeltingSystem::CreateInstance()", "CSmeltingSystem");
	NOutputTextMgr::GetObj()->InsertFmt("zone script init");
	g_zoneScript.Init();
	if (!CNewPoisonItemInfo::CreateInstance())
		FAIL_CREATE("CNewPoisonItemInfo");
	NOutputTextMgr::GetObj()->InsertFmt("item special init...");
	if (!g_specialItmMgr.Init())
		FAIL_INIT("g_specialItmMgr");
	NOutputTextMgr::GetObj()->InsertFmt("item special init...complete");
	if (!CMEventDB::CreateInstance())
		FAIL_CREATE("CMEventDB");
	if (!CPEventDB::CreateInstance())
		FAIL_CREATE("CPEventDB");
	if (!CGlobalVarDB::CreateInstance())
		FAIL_CREATE("CGlobalVarDB");
	if (!g_jobCodeForItem.Init())
		return StartupResult(false, "JobCodeForItem.scp error", "g_jobCodeForItem");
	if (!CStorePasswordDB::CreateInstance())
		FAIL_CREATE("CStorePasswordDB");
	if (!CLottoDB::CreateInstance())
		FAIL_CREATE("CLottoDB");
	if (!CTWSSCashDB::CreateInstance())
		FAIL_CREATE("CTWSSCashDB");
	return StartupResult(true, "", "");
#undef FAIL_CREATE
#undef FAIL_INIT
}
// pool sizes read from RO.inf: at least the default. The base keeps the raw value and clamps it at each use.
__forceinline int ReadPoolSize(const char* key, int def)
{
	return GetPrivateProfileIntA("ASYNC DATABASE WORK", key, def, ".\\RO.inf");
}
__forceinline int AtLeast(int n, int def)
{
	return n < def ? def : n;
}
// the id generators, logs, package item scripts, the NPC server, the Lua managers and the database work pools
StartupResult ZsvrStartup2st()
{
	if (!CObjectAIDGenerator::CreateInstance(1, 99999))
		return StartupResult(false, "CreateInstance()", "CObjectAIDGenerator");
	if (!CDisconnectLog::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CDisconnectLog");
	if (!CZoneUniqueIDGenerator::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CZoneUniqueIDGenerator");
	if (!CZoneSkillGroupUniqueIDGenerator::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CZoneSkillGroupUniqueIDGenerator");
	if (!CReassemblyPacketMgr::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CReassemblyPacketMgr");
	if (!NEO_PACKAGEITEM::CActualNeoPackageItem::CreateInstance())
		return StartupResult(false, "CreateInstance()", "NEO_PACKAGEITEM::CActualNeoPackageItem");
	if (!NEO_PACKAGEITEM::CActualNeoPackageItem::GetObj()->IsExistLuaFile())
	{
		if (!CCreatePackageScript::CreateInstance())
			return StartupResult(false, "CreateInstance()", "CCreatePackageScript");
		if (!CCreatePackageScript::GetObj()->Init())
			return StartupResult(false, "Init()", "CCreatePackageScript");
		if (!CItemPackageScript::CreateInstance())
			return StartupResult(false, "CreateInstance()", "CItemPackageScript");
		if (!CItemPackageScript::GetObj()->Init())
			return StartupResult(false, "Init()", "CItemPackageScript");
		if (!CCreatePackageScript::GetObj()->Convert_NeoPakcageItem())
			return StartupResult(false, "Convert_NeoPakcageItem()", "InstanceCCreatePackageScript");
		if (!CItemPackageScript::GetObj()->Convert_NeoPakcageItem())
			return StartupResult(false, "Convert_NeoPakcageItem()", "InstanceCItemPackageScript");
		if (!NEO_PACKAGEITEM::CActualNeoPackageItem::GetObj()->MakeLuaFile2())
			return StartupResult(false, "MakeLuaFile()", "InstanceCNeoPackageItem");
		NEO_PACKAGEITEM::CActualNeoPackageItem::GetObj()->PackageListClear();
		CCreatePackageScript::DestroyInstance();
		CItemPackageScript::DestroyInstance();
	}
	// the base tests success (0) first, then 1, 2 and 3; any other value goes on
	const NEO_PACKAGEITEM::RESULT_VALUES packageResult = NEO_PACKAGEITEM::CActualNeoPackageItem::GetObj()->Init();
	if (packageResult != NEO_PACKAGEITEM::REULST_SUCCESS)
	{
		if (packageResult == NEO_PACKAGEITEM::RESULT_NULL_PTR)
			return StartupResult(false, "Init()  Null_Pointer Error!!", "NEO_PACKAGEITEM::InstanceCNeoPackageItem()");
		if (packageResult == NEO_PACKAGEITEM::RESULT_LUAFILE_LOADING_FAILED)
			return StartupResult(false, "Init()  Check ! Lua File(packageitem.lua) loading error", "NEO_PACKAGEITEM::InstanceCNeoPackageItem()");
		if (packageResult == NEO_PACKAGEITEM::RESULT_RANDOM_INT_MAX_OVER)
			return StartupResult(false, "Init()  Check ! Lua File(packageitem.lua) total random values > MAX_INT ] , error package info -> CriticalError.txt", "NEO_PACKAGEITEM::InstanceCNeoPackageItem()");
	}
	if (!NEO_PACKAGEITEM::CTestNeoPackageItem::CreateInstance())
		return StartupResult(false, "CreateInstance()", "NEO_PACKAGEITEM::CTestNeoPackageItem");
	NEO_PACKAGEITEM::CTestNeoPackageItem::GetObj()->CopyFrom(NEO_PACKAGEITEM::CActualNeoPackageItem::GetObj());
	if (!CLevelPenaltyMgr::CreateInstance())
		return StartupResult(false, "CreateInstance", "CLevelPenaltyMgr");
	if (!CSKCastingApplyObjMgr::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CSKCastingApplyObjMgr");
	if (!CUseItemBlockWhenSitdownMgr::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CUseItemBlockWhenSitdownMgr");
	if (!CNpcMobRecycleMgr::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CNpcMobRecycleMgr");
	if (g_isNpcSkip == 0 && !g_npcSvr.Start())
		return StartupResult(false, "Error Npc Server Start Fail 2", "g_npcSvr.Start()");
	if (!NLuaMonsterAIMgr::CreateInstance())
		return StartupResult(false, "CreateInstance()", "NLuaMonsterAIMgr");
	const std::pair<bool, std::string> ai = NLuaMonsterAIMgr::GetObj()->Init();
	if (!ai.first)
		return StartupResult(false, ai.second, "InstanceNLuaMonsterAIMgr()->Init()");
	if (!CChangeMaterialMgr::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CChangeMaterialMgr");
	if (!CGenetic3rd2SkillDataMgr::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CGenetic3rd2SkillDataMgr");
	if (!CObjectRecycleMgr<CNpcElemental>::CreateInstance(50))
		return StartupResult(false, "CreateInstance", "CObjectRecycleMgr<CNpcElemental>");
	int n = ReadPoolSize("max num of logonpermit object recycle mgr", 100);
	if (!CObjectRecycleMgr<CLogonPermitADBWork>::CreateInstance(AtLeast(n, 100)))
		return StartupResult(false, "CreateInstance()", "CObjectRecycleMgr<CLogonPermitADBWork>");
	n = ReadPoolSize("max num of saveall object recycle mgr", 200);
	if (!CObjectRecycleMgr<CSaveAllADBWork>::CreateInstance(AtLeast(n, 200)))
		return StartupResult(false, "CreateInstance()", "CObjectRecycleMgr<CSaveAllADBWork>");
	n = ReadPoolSize("max num of quest_renewal object recycle mgr", 100);
	if (!CObjectRecycleMgr<CEraseQuestDBWork>::CreateInstance(AtLeast(n, 100)))
		return StartupResult(false, "CreateInstance()", "CObjectRecycleMgr<CEraseQuestDBWork>");
	if (!CObjectRecycleMgr<CInsertQuestDBWork>::CreateInstance(AtLeast(n, 100)))
		return StartupResult(false, "CreateInstance()", "CObjectRecycleMgr<CInsertQuestDBWork>");
	if (!CObjectRecycleMgr<CUpdateQuestDBWork>::CreateInstance(AtLeast(n, 100)))
		return StartupResult(false, "CreateInstance()", "CObjectRecycleMgr<CUpdateQuestDBWork>");
	if (!CObjectRecycleMgr<CInsertQuestDBWorkEX>::CreateInstance(AtLeast(n, 100)))
		return StartupResult(false, "CreateInstance()", "CObjectRecycleMgr<CInsertQuestDBWorkEX>");
	if (!CObjectRecycleMgr<CEraseQuestDBWorkEX>::CreateInstance(AtLeast(n, 100)))
		return StartupResult(false, "CreateInstance()", "CObjectRecycleMgr<CEraseQuestDBWorkEX>");
	if (!CObjectRecycleMgr<CUpdateQuestDBWorkEX>::CreateInstance(AtLeast(n, 100)))
		return StartupResult(false, "CreateInstance()", "CObjectRecycleMgr<CUpdateQuestDBWorkEX>");
	n = ReadPoolSize("max num of loadstore object recycle mgr", 100);
	if (!CObjectRecycleMgr<CLoadStoreADBWork>::CreateInstance(AtLeast(n, 100)))
		return StartupResult(false, "CreateInstance()", "CObjectRecycleMgr<CLoadStoreADBWork>");
	n = ReadPoolSize("max num of savestore object recycle mgr", 100);
	if (!CObjectRecycleMgr<CSaveStoreADBWork>::CreateInstance(AtLeast(n, 100)))
		return StartupResult(false, "CreateInstance()", "CObjectRecycleMgr<CSaveStoreADBWork>");
	n = ReadPoolSize("max num of loadcart object recycle mgr", 100);
	if (!CObjectRecycleMgr<CLoadCartADBWork>::CreateInstance(AtLeast(n, 100)))
		return StartupResult(false, "CreateInstance()", "CObjectRecycleMgr<CLoadCartADBWork>");
	n = ReadPoolSize("max num of savecart object recycle mgr", 100);
	if (!CObjectRecycleMgr<CSaveCartADBWork>::CreateInstance(AtLeast(n, 100)))
		return StartupResult(false, "CreateInstance()", "CObjectRecycleMgr<CSaveCartADBWork>");
	n = ReadPoolSize("max num of savebodyitem object recycle mgr", 100);
	if (!CObjectRecycleMgr<CSaveBodyItemADBWork>::CreateInstance(AtLeast(n, 100)))
		return StartupResult(false, "CreateInstance()", "CObjectRecycleMgr<CSaveBodyItemADBWork>");
	n = ReadPoolSize("max num of savebodyitem object recycle mgr", 100);
	if (!CObjectRecycleMgr<CBankingDepositADBWork>::CreateInstance(AtLeast(n, 100)))
		return StartupResult(false, "CreateInstance()", "CObjectRecycleMgr< CBankingDepositADBWork >");
	if (!CObjectRecycleMgr<CBankingWithdrawADBWork>::CreateInstance(AtLeast(n, 100)))
		return StartupResult(false, "CreateInstance()", "CObjectRecycleMgr< CBankingWithdrawADBWork >");
	if (!CObjectRecycleMgr<CBankingCheckADBWork>::CreateInstance(AtLeast(n, 100)))
		return StartupResult(false, "CreateInstance()", "CObjectRecycleMgr< CBankingCheckADBWork >");
	if (!CCashBargainSaleMgr::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CCashBargainSaleMgr");
	// the bargain sale's and the guild storage's pools take the body item pool's size, each read again
	n = ReadPoolSize("max num of savebodyitem object recycle mgr", 100);
	if (!CObjectRecycleMgr<CBargainSaleItemInitADBWork>::CreateInstance(AtLeast(n, 100)))
		return StartupResult(false, "CreateInstance()", "CObjectRecycleMgr< CBargainSaleItemInitADBWork >");
	if (!CObjectRecycleMgr<CBargainSaleItemSelectADBWork>::CreateInstance(AtLeast(n, 100)))
		return StartupResult(false, "CreateInstance()", "CObjectRecycleMgr< CBargainSaleItemSelectADBWork >");
	if (!CObjectRecycleMgr<CBargainSaleItemInsertADBWork>::CreateInstance(AtLeast(n, 100)))
		return StartupResult(false, "CreateInstance()", "CObjectRecycleMgr< CBargainSaleItemInsertADBWork >");
	if (!CObjectRecycleMgr<CBargainSaleItemUpdateADBWork>::CreateInstance(AtLeast(n, 100)))
		return StartupResult(false, "CreateInstance()", "CObjectRecycleMgr< CBargainSaleItemUpdateADBWork >");
	if (!CObjectRecycleMgr<CBargainSaleItemDeleteADBWork>::CreateInstance(AtLeast(n, 100)))
		return StartupResult(false, "CreateInstance()", "CObjectRecycleMgr< CBargainSaleItemDeleteADBWork >");
	n = ReadPoolSize("max num of savebodyitem object recycle mgr", 100);
	if (!CObjectRecycleMgr<CLoadGuildStoreADBWork>::CreateInstance(AtLeast(n, 100)))
		return StartupResult(false, "CreateInstance()", "CObjectRecycleMgr< CLoadGuildStoreADBWork >");
	if (!CObjectRecycleMgr<CGuildStoreUpdateItemADBWork>::CreateInstance(AtLeast(n, 100)))
		return StartupResult(false, "CreateInstance()", "CObjectRecycleMgr< CGuildStoreUpdateItemADBWork >");
	if (!CObjectRecycleMgr<CInsertGuildStorageLogADBWork>::CreateInstance(AtLeast(n, 100)))
		return StartupResult(false, "CreateInstance()", "CObjectRecycleMgr< CInsertGuildStorageLogADBWork >");
	if (!CObjectRecycleMgr<CSelectGuildStorageLogADBWork>::CreateInstance(AtLeast(n, 100)))
		return StartupResult(false, "CreateInstance()", "CObjectRecycleMgr< CSelectGuildStorageLogADBWork >");
	if (!CGeneticSlingItemMgr::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CGeneticSlingItemMgr");
	if (!CBroadCastingSpecialItemListMgr::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CBroadCastingSpecialItemListMgr");
	if (!STORE_SEARCH2::CStoreSearchMgr2::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CStoreSearchMgr2");
	if (!CScriptMobTombInfo::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CScriptMobTombInfo");
	if (!InstanceCScriptMobTombInfo()->LoadLuaFIle())
		return StartupResult(false, "LoadLuaFIle()", "InstanceCScriptMobTombInfo");
	if (!CBigMonster::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CBigMonster");
	if (!InstanceCBigMonster()->LoadLuaFile())
		return StartupResult(false, "LoadLuaFile()", "InstanceCBigMonster()");
	if (!CCollection::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CCollection");
	if (!InstanceCCollection()->LoadLuaFile())
		return StartupResult(false, "LoadLuaFile()", "InstanceCCollection()");
	if (!CMonsterTransformMgr::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CMonsterTransformMgr");
	if (!InstanceCMonsterTransformMgr()->LoadLuaFile())
		return StartupResult(false, "LoadLuaFile()", "InstanceCMonsterTransformMgr()");
	if (!CItemRandomOptMgr::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CItemRandomOptMgr");
	if (!CItemRandomOptMgr::GetObj()->Init())
		return StartupResult(false, "Init()", "CItemRandomOptMgr");
	return StartupResult(true, "", "");
}
// item lists, skill scripts, the mercenary data and the asynchronous database manager
StartupResult ZsvrStartup3st()
{
	if (!g_BuyingStoreItemList.OpenFileBuyingStoreItemList())
		return StartupResult(false, "OpenFileBuyingStoreItemList()", "g_BuyingStoreItemList()");
	if (!g_skillTypeInfoMgr.InitSkillScript())
		return StartupResult(false, "InitSkillScript()", "g_skillTypeInfoMgr");
	const FUNC_RESULT reuseResult = g_itemReuseLimit.Init();
	if (!std::get<0>(reuseResult))
		return StartupResult(false, FuncResultText(reuseResult), "g_itemReuseLimit");
	if (!CMercenarySkillMgr::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CMercenarySkillMgr");
	if (!CMercenaryConfiguration::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CMercenaryConfiguration");
	if (!NSystemMgr::CreateInstance())
		return StartupResult(false, "CreateInstance()", "NSystemMgr");
	const std::string connection = std::string("FILEDSN=.\\") + std::string(CHARACTER_DSN_FILE) + std::string(";PWD=") + CZoneProcessConfigMgr::GetObj()->GetCharacterPwd() + std::string(";");
	if (!NAsyncDBMgr::CreateInstance(connection))
		return StartupResult(false, "CreateInstance()", "NAsyncDBMgr");
	if (!NAsyncDBMgr::GetObj()->Start())
		return StartupResult(false, "Start()", "InstanceNAsyncDBMgr");
	std::string logConnection = std::string("FILEDSN=.\\") + std::string(LOG_DSN_FILE) + std::string(";PWD=") + CZoneProcessConfigMgr::GetObj()->GetLogPwd();
	char app[1024] = { 0 };  // how the log connections call themselves on the database server
	_snprintf_s(app, sizeof(app), _TRUNCATE, ";APP=ZSVR(OLD)-(%04d)-AV;", InstanceCZoneProcessLocalConfigMgr()->GetZSID());
	logConnection += std::string(app);
	if (!CAdvancedDBLogMgr::CreateInstance(logConnection, 10))
		return StartupResult(false, "CreateInstance()", "CLogDBManager");
	if (!CAdvancedDBLogMgr::GetObj()->Start())
		return StartupResult(false, "Start()", "InstanceCLogDBManager");
	CAdvancedDBLogMgr::GetObj()->ConnectAll();
	return StartupResult(true, "", "");
}
// the instant map, memorial dungeon and font shop managers, the accept handler, the network and the client manager
StartupResult ZsvrStartup4st()
{
	if (!N2SystemMgr::CreateInstance())
		return StartupResult(false, "CreateInstance()", "N2SystemMgr");
	if (!CInstantMapMgr::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CInstantMapMgr");
	if (!CMemorialDungeonMgr::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CMemorialDungeonMgr");
	if (!CInstantMapMgr::GetObj()->Start())
		return StartupResult(false, "Start()", "InstanceCInstantMapMgr");
	if (!CFontShopMgr::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CFontShopMgr");
	if (!CAsyncStreamRecycleMgr::CreateInstance(InstanceCZoneProcessLocalConfigMgr()->GetMaxCharacterCount()))
		return StartupResult(false, "CreateInstance()", "CAsyncStreamRecycleMgr");
	if (!InstanceNNetworkMgr()->Start())
		return StartupResult(false, "Start()", "InstanceNNetworkMgr");
	NOutputTextMgr::GetObj()->InsertFmt("network manager start");
	if (!C2ClientMgr::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CClientMgr");
	if (!TIME_EVENT_NOTIFY::CTimeEventNotifyMgr::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CTimeEventNotifyMgr");
	if (!TIME_EVENT_NOTIFY::CTimeEventNotifyMgr::GetObj()->Start())
		return StartupResult(false, "thread start error!!", "CTimeEventNotifyMgr");
	return StartupResult(true, "", "");
}

// the database logs connect and join the log recorder's thread
StartupResult ZsvrStartupLog()
{
	g_logRecorder.BeginSaveToDatabase();
	NOutputTextMgr::GetObj()->InsertFmt("logRecoder start");
	g_UserBlockMgr.ConnectToDatabase(GLOBALINFO_DSN_FILE);
	g_logRecorder.Add(&g_UserBlockMgr);
	return StartupResult(true, "", "");
}

// the quest events, the quest alarms and the cash shop's trade NPC
StartupResult ZsvrStartup5st()
{
	if (!CQuestEventMgr::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CQuestMgr");
	if (!CQuestArlimiMgr::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CQuestArlimiMgr");
	if (!CDynamicNpcMgr::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CDynamicNPCMgr");
	if (!CEntryLobbyMgr::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CEntryLobbyMgr");
	if (!CEntryQueueMgr::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CEntryQueueMgr");
	DWORD startTime = timeGetTime();
	NOutputTextMgr::GetObj()->InsertFmt("run script first event for cashtradenpc...start");
	while (!g_npcSvr.IsFirstEventCleared())
	{
		Sleep(1);
		g_npcSvr.Process();
	}
	NOutputTextMgr::GetObj()->InsertFmt("run script first event for cashtradenpc...end");
	NOutputTextMgr::GetObj()->InsertFmt("run script first event for cashtradenpc %.2f second", (double)(timeGetTime() - startTime) / 1000.0);
	return StartupResult(true, "", "");
}

// the first NPC script events run to the end before the zone opens
StartupResult StartupNpcFirstEvent()
{
	DWORD startTime = timeGetTime();
	NOutputTextMgr::GetObj()->InsertFmt("run script first event...start");
	while (!g_npcSvr.IsFirstEventCleared())
	{
		Sleep(1);
		g_npcSvr.Process();
	}
	NOutputTextMgr::GetObj()->InsertFmt("run script first event...end");
	NOutputTextMgr::GetObj()->InsertFmt("run script first event %.2f second", (double)(timeGetTime() - startTime) / 1000.0);
	return StartupResult(true, "", "");
}

StartupResult ZsvrStartup7st()  // 0x68c7dc: a step that does nothing
{
	return StartupResult(true, "", "");
}

StartupResult ZsvrStartup6st()
{
	if (!g_questEventMgr.ReplaceAllMonsterName())
		return StartupResult(false, "ReplaceAllMonsterName()", "g_questEventMgr");
	CCashBargainSaleMgr::GetObj()->RequestInit();
	// ASB7 0x68c49c, in its order
	if (!CBankingMgr::CreateInstance())
		return StartupResult(false, "CreateInstance()()", "CBankingMgr");
	if (!RODEX_SYSTEM::CRoDexMgr::CreateInstance())
		return StartupResult(false, "CreateInstance()", "RODEX_SYSTEM::CRoDexMgr");
	if (!CAchievementMgr::CreateInstance())
		return StartupResult(false, "CreateInstance", "CAchievementMgr");
	if (!CStylingShopMgr::CreateInstance())
		return StartupResult(false, "CreateInstance", "CStylingShopMgr");
	if (!CLapineDdukddakBoxMgr::CreateInstance())
		return StartupResult(false, "CreateInstance", "CLapineDdukddakBoxMgr");
	if (!CLapineUpgradeBoxMgr::CreateInstance())
		return StartupResult(false, "CreateInstance", "CLapineUpgradeBoxMgr");
	if (!CMacroDetectorMgr::CreateInstance())
		return StartupResult(false, "Createinstance", "CMacroDetectorMgr");
	if (!StoreAssistant::RestoreAssistantVending())
		return StartupResult(false, "StoreAssistantEmployment", "RestoreAssistantVending()");
	if (!StoreAssistant::RestoreAssistantBuying())
		return StartupResult(false, "StoreAssistantEmployment", "RestoreAssistantBuying()");
	if (!CRefiningMgr::CreateInstance())
		return StartupResult(false, "Createinstance", "CRefiningMgr");
	if (!CCountSummonMgr::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CCountSummonMgr");
	if (!EnumConditionState::CEnumConditionStateMgr::CreateInstance())
		return StartupResult(false, "Createinstance", "CEnumConditionStateMgr");
	if (!CPrivateAirplaneMgr::CreateInstance())
		return StartupResult(false, "CreateInstance", "CPrivateAirplaneMgr");
	if (!CZoneStrMgr::CreateInstance())
		return StartupResult(false, "CreateInstance", "CZoneStrMgr");
	if (!CRecycleQuestEventObjectMgr::CreateInstance())
		return StartupResult(false, "CreateInstance", "CRecycleQuestEventObjectMgr");
	if (!CCheckAttendanceMgr::CreateInstance())
		return StartupResult(false, "CreateInstance", "CCheckAttendanceMgr");
	return StartupResult(true, "", "");
}

// the last step: the socket clients connect to
StartupResult ZsvrStartupLastFirst()
{
	if (!CZSAcceptThread::CreateInstance())
		return StartupResult(false, "CreateInstance()", "CZSAcceptThread");
	std::pair<bool, std::string> r = InstanceCZSAcceptThread()->Start(
		g_serverInfo.GetLocalIPAddr(PUBLIC_OR_PRIVATE_IP_ADDRESS), g_serverInfo.GetLocalServerPort(), &g_zsAcceptHandler);
	if (!r.first)
		return StartupResult(false, r.second.c_str(), "CZSAcceptThread");
	NOutputTextMgr::GetObj()->InsertFmt("client accept thread start (%s:%d)",
		NIPAddapter(NIPAddr(g_serverInfo.GetLocalIPAddr(PUBLIC_OR_PRIVATE_IP_ADDRESS))), g_serverInfo.GetLocalServerPort());
	if (!CDumpAnalysisHelper::GetObj()->Init())
		return StartupResult(false, "CDumpAnalysisHelper", "Init()");
	return StartupResult(true, "", "");
}

}  // namespace

// OFFSET: 0x0068924C
// FUNCTION: fn_16345
std::tr1::tuple<bool, std::string, std::string> CProcessMgr::Startup()
{
	StartupResult r;
#define AEGIS_STEP_PRINT(in_Step)
#define AEGIS_STEP_TIME(in_Step)
	r = ZsvrStartup1st();
	if (!std::tr1::get<0>(r)) return r;
	NOutputTextMgr::GetObj()->InsertFmt("ZsvrStartup1st");
	AEGIS_STEP_TIME("ZsvrStartup1st")
	r = ZsvrStartup2st();
	if (!std::tr1::get<0>(r)) return r;
	NOutputTextMgr::GetObj()->InsertFmt("ZsvrStartup2st");
	AEGIS_STEP_TIME("ZsvrStartup2st")
	r = ZsvrStartup3st();
	if (!std::tr1::get<0>(r)) return r;
	NOutputTextMgr::GetObj()->InsertFmt("ZsvrStartup3st");
	AEGIS_STEP_TIME("ZsvrStartup3st")
	r = ZsvrStartup4st();
	if (!std::tr1::get<0>(r)) return r;
	NOutputTextMgr::GetObj()->InsertFmt("ZsvrStartup4st");
	AEGIS_STEP_TIME("ZsvrStartup4st")
	r = ZsvrStartupLog();
	if (!std::tr1::get<0>(r)) return r;
	NOutputTextMgr::GetObj()->InsertFmt("ZsvrStartupLog");
	AEGIS_STEP_TIME("ZsvrStartupLog")
	r = ZsvrStartup5st();
	if (!std::tr1::get<0>(r)) return r;
	NOutputTextMgr::GetObj()->InsertFmt("ZsvrStartup5st");
	AEGIS_STEP_TIME("ZsvrStartup5st")
	r = StartupNpcFirstEvent();
	if (!std::tr1::get<0>(r)) return r;
	NOutputTextMgr::GetObj()->InsertFmt("StartupNpcFirstEvent");
	AEGIS_STEP_TIME("StartupNpcFirstEvent")
	r = ZsvrStartup6st();
	if (!std::tr1::get<0>(r)) return r;
	NOutputTextMgr::GetObj()->InsertFmt("ZsvrStartup6st");
	AEGIS_STEP_TIME("ZsvrStartup6st")
	r = ZsvrStartup7st();
	if (!std::tr1::get<0>(r)) return r;
	NOutputTextMgr::GetObj()->InsertFmt("ZsvrStartup7st");
	r = ZsvrStartupLastFirst();
	if (!std::tr1::get<0>(r)) return r;
	NOutputTextMgr::GetObj()->InsertFmt("ZsvrStartupLastFirst");
	AEGIS_STEP_PRINT("ZsvrStartupLastFirst")
	return StartupResult(true, "", "");
}
#undef AEGIS_STEP_TIME
#undef AEGIS_STEP_PRINT

// Importantitem.txt: one item ID a line (lines shorter than 3 characters skipped)
// OFFSET: 0x0068907E
// FUNCTION: fn_16340
inline void CImportantItem::LoadImportantItem()
{
	FILE* fp = fopen(g_pathData.SetFileName("Importantitem.txt"), "r");
	if (fp == NULL)
	{
		MessageBoxA(NULL, "CImportantItem::LoadImportantItem() Fail!\n", "", MB_OK);
		return;
	}

	char buffer[256] = {0};
	unsigned long ITID = 0;
	while (!feof(fp))
	{
		fgets(buffer, 256, fp);
		if (strlen(buffer) < 3)
			continue;
		sscanf(buffer, "%d\n", &ITID);
		m_mapImportantItem[ITID] = 0;
	}
	fclose(fp);
}

// OFFSET: 0x006878AF
// FUNCTION: fn_16262
CProcessMgr::CProcessMgr()
	: N3Thread("ProcessMgr"), m_bReqExit(false)
	, m_isStarted(false)
{
	m_bOK = false;
	N3MessageMgr::GetObj()->Insert(this->GetMyID(), this);
	m_Scheduler.Init();
	m_bOK = true;
}

// OFFSET: 0x00687B80
// FUNCTION: fn_16269
CProcessMgr::~CProcessMgr()
{
	N3MessageMgr::GetObj()->Remove(this->GetMyID(), this);
}

// 0x5fd0ef
// OFFSET: 0x0068904A
// FUNCTION: fn_16339
void CProcessMgr::InsertSchedule(N3Scheduler<CProcessMgr>::TASKPTR in_Task)
{
	m_Scheduler.Insert(in_Task);
}

// 0x5fd0f9
// OFFSET: 0x006891FA
// FUNCTION: fn_16343
void CProcessMgr::DeleteSchedule(const unsigned long in_Identity)
{
	m_Scheduler.Delete(in_Identity);
}

namespace
{

void ZsvrCleanupLastFirst()
{
	if (InstanceCZSAcceptThread() == NULL)
		return;
	InstanceCZSAcceptThread()->Stop();
	CZSAcceptThread::DestroyInstance();
}

void ZsvrCleanup6st()  // 0x689c06
{
	CCheckAttendanceMgr::DestroyInstance();
	CRecycleQuestEventObjectMgr::DestroyInstance();
	CZoneStrMgr::DestroyInstance();
	CPrivateAirplaneMgr::DestroyInstance();
	EnumConditionState::CEnumConditionStateMgr::DestroyInstance();
	CCountSummonMgr::DestroyInstance();
	CRefiningMgr::DestroyInstance();
	CMacroDetectorMgr::DestroyInstance();
	CLapineUpgradeBoxMgr::DestroyInstance();
	CLapineDdukddakBoxMgr::DestroyInstance();
	CStylingShopMgr::DestroyInstance();
	CAchievementMgr::DestroyInstance();
	RODEX_SYSTEM::CRoDexMgr::DestroyInstance();
	CBankingMgr::DestroyInstance();
}

void ZsvrCleanup5st()
{
	CEntryQueueMgr::DestroyInstance();
	CEntryLobbyMgr::DestroyInstance();
	CDynamicNpcMgr::DestroyInstance();
	CQuestArlimiMgr::DestroyInstance();
	CQuestEventMgr::DestroyInstance();
}

void ZsvrCleanup4st()
{
	TIME_EVENT_NOTIFY::CTimeEventNotifyMgr::GetObj()->Stop();
	TIME_EVENT_NOTIFY::CTimeEventNotifyMgr::DestroyInstance();
	C2ClientMgr::DestroyInstance();
	InstanceNNetworkMgr()->Stop();
	NOutputTextMgr::GetObj()->InsertFmt("network manager stop");
	CAsyncStreamRecycleMgr::DestroyInstance();  // 0x689bc9
	CFontShopMgr::DestroyInstance();
	CInstantMapMgr::GetObj()->Stop();
	CMemorialDungeonMgr::DestroyInstance();
	CInstantMapMgr::DestoryInstance();
	N2SystemMgr::DestoryInstance();
}

void ZsvrCleanup3st()
{
	NAsyncDBMgr::GetObj()->Stop();
	NAsyncDBMgr::DestoryInstance();
	CAdvancedDBLogMgr::GetObj()->Stop();
	CAdvancedDBLogMgr::DestroyInstance();
	NSystemMgr::DestoryInstance();
	CMercenaryConfiguration::DestroyInstance();
	CMercenarySkillMgr::DestoryInstance();
}

void ZsvrCleanup2st()
{
	shutdownlog();
	CItemRandomOptMgr::DestroyInstance();
	CMonsterTransformMgr::DestroyInstance();
	CCollection::DestroyInstance();
	CBigMonster::DestroyInstance();
	NEO_PACKAGEITEM::CTestNeoPackageItem::DestroyInstance();
	NEO_PACKAGEITEM::CActualNeoPackageItem::DestroyInstance();
	CScriptMobTombInfo::DestroyInstance();
	STORE_SEARCH2::CStoreSearchMgr2::DestroyInstance();
	CBroadCastingSpecialItemListMgr::DestroyInstance();
	CGeneticSlingItemMgr::DestroyInstance();
	CObjectRecycleMgr<CSaveBodyItemADBWork>::DestoryInstance();
	CObjectRecycleMgr<CBargainSaleItemInitADBWork>::DestoryInstance();
	CObjectRecycleMgr<CBargainSaleItemSelectADBWork>::DestoryInstance();
	CObjectRecycleMgr<CBargainSaleItemInsertADBWork>::DestoryInstance();
	CObjectRecycleMgr<CBargainSaleItemUpdateADBWork>::DestoryInstance();
	CObjectRecycleMgr<CBargainSaleItemDeleteADBWork>::DestoryInstance();
	CObjectRecycleMgr<CBankingCheckADBWork>::DestoryInstance();
	CObjectRecycleMgr<CBankingDepositADBWork>::DestoryInstance();
	CObjectRecycleMgr<CBankingWithdrawADBWork>::DestoryInstance();
	CCashBargainSaleMgr::DestroyInstance();
	CObjectRecycleMgr<CLoadGuildStoreADBWork>::DestoryInstance();
	CObjectRecycleMgr<CGuildStoreUpdateItemADBWork>::DestoryInstance();
	CObjectRecycleMgr<CInsertGuildStorageLogADBWork>::DestoryInstance();
	CObjectRecycleMgr<CSelectGuildStorageLogADBWork>::DestoryInstance();
	CObjectRecycleMgr<CSaveCartADBWork>::DestoryInstance();
	CObjectRecycleMgr<CLoadCartADBWork>::DestoryInstance();
	CObjectRecycleMgr<CSaveStoreADBWork>::DestoryInstance();
	CObjectRecycleMgr<CLoadStoreADBWork>::DestoryInstance();
	CObjectRecycleMgr<CEraseQuestDBWork>::DestoryInstance();
	CObjectRecycleMgr<CInsertQuestDBWork>::DestoryInstance();
	CObjectRecycleMgr<CUpdateQuestDBWork>::DestoryInstance();
	CObjectRecycleMgr<CInsertQuestDBWorkEX>::DestoryInstance();
	CObjectRecycleMgr<CEraseQuestDBWorkEX>::DestoryInstance();
	CObjectRecycleMgr<CUpdateQuestDBWorkEX>::DestoryInstance();
	CObjectRecycleMgr<CSaveAllADBWork>::DestoryInstance();
	CObjectRecycleMgr<CLogonPermitADBWork>::DestoryInstance();
	CGenetic3rd2SkillDataMgr::DestroyInstance();
	CChangeMaterialMgr::DestroyInstance();
	CObjectRecycleMgr<CNpcElemental>::DestoryInstance();
	NLuaMonsterAIMgr::DestroyInstance();
	CUseItemBlockWhenSitdownMgr::DestroyInstance();
	CSKCastingApplyObjMgr::DestroyInstance();
	CLevelPenaltyMgr::DestroyInstance();
	CReassemblyPacketMgr::DestroyInstance();
	CZoneSkillGroupUniqueIDGenerator::DestroyInstance();
	CZoneUniqueIDGenerator::DestroyInstance();
	CNpcMobRecycleMgr::DestroyInstance();
	CDisconnectLog::DestroyInstance();
	CObjectAIDGenerator::DestroyInstance();
}

void ZsvrCleanup1st()
{
	CTWSSCashDB::DestroyInstance();
	CRecyclePCObjectMgr::DestroyInstance();
	CCharacterMgr::DestroyInstance();
	CRecycleARItemMgr::DestroyInstance();
	CCookingSystem::DestroyInstance();
	CSmeltingSystem::DestroyInstance();
	CClanSystem::DestroyInstance();
	CLottoDB::DestroyInstance();
	CGlobalVarDB::DestroyInstance();
	CPEventDB::DestroyInstance();
	CMEventDB::DestroyInstance();
	CStorePasswordDB::DestroyInstance();
	CPetDB::DestroyInstance();
	CPKInfoMgr::DestroyInstance();
	CCharInfoDB::DestroyInstance();
	CPvPScoreDB::DestroyInstance();
	CNewPoisonItemInfo::DestroyInstance();
	CMapTypePropertyMgr::DestroyInstance();
	EStateTypeInfoMgr::DestoryInstance();
	CMapInfoMgr::DestroyInstance();
	CSimpleCashShopScript::DestroyInstance();
	CCharacterNameDictionary::DestroyInstance();
	CSummonMonsterOnDeathMgr::DestroyInstance();
	CMonParameterFlagger::DestroyInstance();
	CScriptEnumMgr::DestroyInstance();
	CPetEvolutionMgr::DestroyInstance();
	CPCPreventDuplicateUseItemMgr::DestroyInstance();
	CPCPreventDuplicateUseEfstItemMgr::DestroyInstance();
	CCheckUseItemList::DestroyInstance();
	CAgitInvestMgr::DestroyInstance();
	CAgitDB::DestroyInstance();
	CMapResMgr::DestroyInstance();
	CPartyBookingSystemMgr::DestroyInstance();
	CObjectRecycleMgr<CPartyBookingSearchWork>::DestoryInstance();
	CObjectRecycleMgr<CPartyBookingInsertADBWork>::DestoryInstance();
	CObjectRecycleMgr<CPartyBookingDeleteADBWork>::DestoryInstance();
	CUIDGenerator::DestroyInstance();
}

void ZsvrCleanupLog()
{
	g_logRecorder.EndSaveToDatabase();
}

}  // namespace

// OFFSET: 0x00687CBC
// FUNCTION: fn_16275
void CProcessMgr::Cleanup()
{
	ZsvrCleanupLastFirst();
	ZsvrCleanup6st();
	ZsvrCleanup5st();
	ZsvrCleanupLog();
	ZsvrCleanup4st();
	ZsvrCleanup3st();
	ZsvrCleanup2st();
	ZsvrCleanup1st();
}

// OFFSET: 0x00689206
// FUNCTION: fn_16344
bool CProcessMgr::Start()
{
	if (!CAsyncWorkMgr::GetObj()->Start())
		return false;
	if (this->Begin() == true)
	{
		this->SetThreadAffinityMask(InstanceCThreadAffinityMgr()->GetThreadAffinityMask());
	CDumpAnalysisHelper::GetObj()->SetProcessThreadID(GetThreadID());
		return true;
	}
	return false;
}

// OFFSET: 0x006896F9
// FUNCTION: fn_16347
void CProcessMgr::Stop()  // 0x5ffc64
{
	CAsyncWorkMgr::GetObj()->Stop();
	this->End();
}

// up to 100 messages a turn: the accepted sockets (handed to the accept handler, closed if it refuses them) and the
// quit message (false)
// OFFSET: 0x00689179
// FUNCTION: fn_16341
bool CProcessMgr::MessageProcess()
{
	for (int i = 1; i <= 100; ++i)
	{
		if (WaitForSingleObject(m_MessageQueue.GetSemaphoreHandle(), 0) != WAIT_OBJECT_0)
			continue;

		std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> mRet = m_MessageQueue.Get();
		if (std::tr1::get<0>(mRet) != true)
			continue;

		switch (std::tr1::get<1>(mRet))
		{
		case N3MSGID(N3Object::ProcessMgr, MSG_THREAD_QUIT):
			return false;
		case N3MSGID(N3Object::ProcessMgr, MSG_ACCEPT):
		{
			const unsigned int sock = std::tr1::get<2>(mRet);
			if (!g_zsAcceptHandler.OnConnect(sock, std::tr1::get<3>(mRet)))
				closesocket(sock);
		}
			break;
		}
	}
	return true;
}

namespace
{
// What the loop does a little of at the end of each turn (names ours)
class lcRemainderProcessList
{
public:
	lcRemainderProcessList() { this->Init(); }
	~lcRemainderProcessList() { m_list.clear(); }
	void Process()
	{
		for (std::vector<CRemainderProcess*>::iterator it = m_list.begin(); it != m_list.end(); ++it)
			(*it)->Process();
	}

private:
	void Init();

private:
	std::vector<CRemainderProcess*> m_list;
};

// 0x688fc5
void lcRemainderProcessList::Init()
{
	m_list.push_back(CBankingMgr::GetObj());
	m_list.push_back(TIME_EVENT_NOTIFY::CTimeEventNotifyMgr::GetObj());
	m_list.push_back(CRecycleARItemMgr::GetObj());
	m_list.push_back(CRecyclePCObjectMgr::GetObj());
	m_list.push_back(CAsyncStreamRecycleMgr::GetObj());
	m_list.push_back(CRecycleQuestEventObjectMgr::GetObj());
}
}

// OFFSET: 0x0068970F
// FUNCTION: fn_16348
unsigned int CProcessMgr::ThreadFunction()
{
	CFPS fps;
	srand(timeGetTime() + _getpid());

	m_isStarted = false;
	std::tr1::tuple<bool, std::string, std::string> ret = this->Startup();
	if (std::tr1::get<0>(ret) == false)
	{
		std::string errorMsg = std::tr1::get<1>(ret);
		std::string errorTitle = std::tr1::get<2>(ret);
		MessageBoxA(NULL, errorMsg.c_str(), errorTitle.c_str(), MB_OK);
		this->Cleanup();
		ExitProcess(0);
		return 0;
	}

	lcRemainderProcessList remainders;
	NOutputTextMgr::GetObj()->InsertFmt("Zone Server Start...");
	m_isStarted = true;

	while (!m_bReqExit)
	{
		fps.Check(60000);
		DWORD startTime = timeGetTime();
		g_curTime = static_cast<long>(time(NULL));
		CDumpAnalysisHelper::GetObj()->Process();

		if (!this->MessageProcess())
			break;

		InstanceCMapResMgr()->Process();
		g_npcSvr.Process();
		g_scriptEventMgr.Process();
		InstanceCCharacterMgr()->ProcessAllCharacter();
		InstanceC2ClientMgr()->Process();
		NAsyncDBMgr::GetObj()->Process();
		CInstantMapMgr::GetObj()->Process();
		NLuaMonsterAIMgr::GetObj()->Process();
		CNpcMobRecycleMgr::GetObj()->Process();
		CPartyBookingSystemMgr::GetObj()->Process();
		STORE_SEARCH2::CStoreSearchMgr2::GetObj()->Proc();
		CAdvancedDBLogMgr::GetObj()->Process();
		m_Scheduler.Process(this);
		CAsyncWorkMgr::GetObj()->Process(1000);
		remainders.Process();

		DWORD elapsed = timeGetTime() - startTime;
		g_loopCountPerSec = 1000 / (elapsed < 1 ? 1 : elapsed);
		if (elapsed < 20)
			Sleep(20 - elapsed);

		double processTime = elapsed;
		if (processTime > g_MaxProcessTime)
			g_MaxProcessTime = processTime;
		g_ProcessTime = processTime;
	}

	this->Cleanup();
	return 0;
}

// OFFSET: 0x006891E4
// FUNCTION: fn_16342
void CProcessMgr::PostThreadQuitMessage()
{
	m_bReqExit = true;
	m_MessageQueue.Put(N3MSGID(N3Object::ProcessMgr, MSG_THREAD_QUIT), 0, 0);
}

// FOLDED: fn_00412
void CProcessMgr::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam)
{
	m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}

// OFFSET: 0x00688AD6
// FUNCTION: fn_16306
bool CProcessMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new(std::nothrow) CProcessMgr();
	if (m_cpSelf == NULL)
		return false;

	if (!m_cpSelf->isOK())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}

	return true;
}

// OFFSET: 0x00688F74
// FUNCTION: fn_16336
void CProcessMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

#include "CCashBargainSaleMgrAsb6.inl"
