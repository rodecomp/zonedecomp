// ZoneProcess2nd.cpp, partial: only the zone's globals that units with source need. The base build's PDB places
// a global's dynamic initializer in the unit that defines it, and LTCG moved the globals themselves into its CIL
// unit (as it does in the test image). The rest of the unit (the other globals) comes with it.
#include "AegisChanges.h"
#define _USE_32BIT_TIME_T  // time_t as the zone has it
#include "stdafx.h"
#include "Log.h"
#include "StackDumpLog.h"
#include "TestButton.h"
#include "PCSkillDB.h"
#include "MakerRankDB.h"
#include "PvPScoreDB.h"
#include "LottoDB.h"
#include "PKInfoMgr.h"
#include "PEventDB.h"
#include "StorePasswordDB.h"
#include "PetDB.h"
#include "GlobalVarDB.h"
#include "CharInfoDB.h"
#include "ZGuildInfoDB.h"
#include "ServerInfo.h"
#include "MEventDB.h"
#include "ITPMgr.h"
#include "CImportantItem.h"
#include "MyMiniDumpUnhandledExceptionHandler.h"
#include "CUnhandledExceptionZsvrLog.h"
#include "NCriticalErrorLog.h"
#include "NTraceLog.h"
#include "N3MessageMgr.h"
#include "NMessageMgr.h"
#include "N3DataTransferMgr.h"
#include "NDataTransferMgrAsb7.h"
#include "NOutputTextMgr.h"
#include "ZoneProcessStuff.h"
#include "CProcessMgr.h"
#include "NNetworkMgr.h"
#include "CZoneProcessLocalConfigMgr.h"
#include "GVar.h"
#include "CThreadAffinityMgr.h"
#include "SiegeTimeAsb6.h"
#include "CProgrammerSupportLog.h"
#include "CZsvrSchedulerIdentity.h"
#include "CDumpAnalysisHelper.h"
#include "Memorial_Dungeon/CMemorialDungeonFileLog.h"
#include "AsyncDBWork/NAsyncWork.h"
#include "NODBCSession.h"
#include <new>
#include <string>
#include <utility>
#include <time.h>

CLog g_errorLog;

CImportantItem g_importantItem;
CStackDumpLog g_stackdumpLog;

CPCSkillDB g_pcSkillDB;
CMakerRankDB g_makerRankDB;
CZGuildInfoDB g_ZGuildDB;
CITPMgr g_itpMgr;

// .\RO.inf, the zone's settings file. LTCG put it in CIL and a constant array has no initializer, so its unit is
// unknown: it stays here with the zone's other globals until a build shows it.
extern const char g_infFile[] = ".\\RO.inf";

// The zone's data folder and the network account it is reached with when it is a share (CPath), read from RO.inf by
// InitFromRoInf; LTCG put them in CIL too.
char g_dataPath[MAX_PATH];

// The global database's password (ServerInfo, ExpParameter, CUserBlockMgr connect with it), read at startup.
char g_GlobaldbPWD[64];
char g_remoteAccount[MAX_PATH];
char g_remotePassword[MAX_PATH];

// the rest of the zone's globals that units with source use, from the base build's linker/CIL.obj
// (LTCG's data). The objects' dynamic initializers are this unit's in the base build; the settings have none (the
// 2005 source has them in ZoneProcess.cpp, this build's ZoneProcess2nd.cpp). Values from CIL.obj's data.
#include "MakerRankMgr.h"
#include "StatpointPerLevel.h"
#include "ZoneScript.h"
#include "ExpParameter.h"
#include "MonParameterMgr.h"
#include "Path.h"
#include "AgitMapRes.h"
#include "Item.h"
#include "ZGuildMgr.h"
#include "ItemLog.h"
#include "AdvancedDBLog/AdvancedDBLogMgr.h"
#include "CZoneProcessConfigMgrAsb6.inl"
#include "ChangeMaterialLog.h"
#include "RoomMgr.h"
#include "PetDefaultValue.h"
#include "StatusPlusInfoByJLV.h"
#include "FSMMgr.h"
#include "MVPInfo.h"
#include "QuestEventMgr.h"
#include "AgitDB.h"
#include "MercenaryDB.h"
#include "ScriptEventMgr.h"

CFSMMgr g_fsmMgr;
CRoomMgr g_roomMgr;
CMonParameterMgr g_monParameter;
CMVPInfo g_mvpInfo;
CExpParameter g_expParameter;
CStatusPlusInfoByJLV g_StatusPlusnfoByJLV;
CZoneScript g_zoneScript;
CItemList g_metalItemList;
CItemList g_weaponItemList;
CItemList g_potionItemList;
CZGuildMgr g_ZGuildMgr;
CItemLog g_itemLog;
CChangeMaterialLog g_ChagneMaterialLog;
CPetDefaultValue g_petDefaultValue;
CStatpointPerLevel g_statpointPerLevel;
CPathData g_pathData;
CPathData g_pathDataNpc;
CScriptEventMgr g_scriptEventMgr;

// RO.inf's settings and the zone's counters (InitFromRoInf, ZsvrStartup1st...)
char g_dbPWD[256];
int g_isNEWHPSP = 1;
int g_isMANNER_POINT = 1;
int SPEEDHACK_DETECTETIME = 30000;
int g_reqUserCount = 1;
int g_isGuildDelete = 1;
int g_isGuildEmergencyCall = 1;
int g_isSendMailOn = 1;
int g_isAddMailItem = 1;
int g_teleportSPCost = 500;
int g_isKillerSystem;
long g_curTime;
int g_maxSkill;
int g_compositionLogVersion;
int g_isNpcSkip;
int g_characterServerPort;
int g_AMTterm;
int g_MaxZenyStore;
int g_MaxZenyStoreLog;
unsigned long g_storePasswordPanaltyTime;
unsigned long g_storePasswordPanaltyCount;
int g_storePasswordCheck;
int g_lottoCheck;
int g_sectionCounter = 0;
int g_isMobileEventOn = 0;
int g_loopCountPerSec;
HWND g_hWnd;
BOOL g_isPacketLog;
int g_deadEquipItemPenalty;
int g_deadExpPenalty;
int g_Free_Server;
int g_refTbl[5][10];  // the refinery success tables, loaded at startup
int g_advancedRefTbl[5][10];
int g_refTblTen[5][10];
int g_isEventMonsterOn;
int g_isGameGuardOn;
__int64 g_KillerExpireTime;
int g_isGameGuardCheckTime;
int g_ZoneInterLoginValue;
int g_ZoneInterLoginError;
int g_gameGuardSwitch;
double g_MaxProcessTime;
double g_ProcessTime;
int g_wrIteNpcEventLog;
unsigned long g_cashShopPasswordPanaltyTime;
unsigned long g_cashShopPasswordPanaltyCount;
int g_cashShopPasswordCheck;
int g_castleMapMoveCheck;
int g_freeServer;
int g_EventLog;
int g_ForeignCode;
int g_ZenyChecksum;
int g_SimpleCashShop;
int g_bPremium_Service;

LRESULT CALLBACK WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

// The window's buttons; their menu IDs are the control IDs WndProc's WM_COMMAND handler tells apart.
CTestButton ToggleButtonCriticalLog((HMENU)20);
CTestButton ToggleButtonTraceLog((HMENU)21);
CTestButton ToggleButtonKillZone((HMENU)25);
CTestButton ToggleButtonDisconnectLog((HMENU)26);
CTestButton ToggleButtonIdentifyEnterTraceLog((HMENU)30);  // 0x97ec24

// the window's painting. The window shows the zone's path and ZSID (top), the toggle buttons'
// states beside them, the last lines of the output text (NOutputTextMgr) from y 400 upwards and the zone's counters
// (bottom). MaxOutputLineCnt is the output's line count at the last paint; WM_TIMER repaints when it changed.
#include "CharacterMgr.h"
#include "CRecycleARItemMgr.h"
#include "C2InterServerClient.h"
#include "C2CharacterServerClient.h"
#include "CZSAcceptHandler.h"
#include "CDisconnectLog.h"
#include "CIdentifyEnterTraceLog.h"
#include "MapResMgr.h"
#include "CAuctionCtrl.h"
#include "MercenaryLog.h"
#include "BotMngr.h"
#include "BuffInfoMgr.h"
#include "DBScriptInfo.h"
#include "JobCodeForItem.h"
#include "NpcAddSkillInfo.h"

// the last of the objects whose dynamic initializers and atexit destructors the base build has in
// this unit (until now defined by their classes' units or by stand-in callers). CNPCAddSkillInfo's constructor, the
// buff table's map functions and the logs' destructors the base build keeps here come with them.
CBuffInfoMgr g_buffInfoMgr;
CMercenaryLog g_MercenaryLog;
CZSAcceptHandler g_zsAcceptHandler;
CNPCAddSkillInfo g_npcAddSkillInfo;
CJobCodeForItem g_jobCodeForItem;
CBotMngr g_botMngr;
CDBScriptInfo g_dbScriptInfo;

int MaxOutputLineCnt = -1;  // linker/CIL.obj .data: 0xffffffff

typedef void (*PFNPTR_TRACE)(const char* str, ...);
extern PFNPTR_TRACE Trace;  // shared/shared.cpp
void TraceN(const char* str, ...);  // shared/shared.cpp (ICF-folded with CGuildMgr::Init in the base build)
void TraceF(const char* str, ...);  // shared/shared.cpp
void DisconnectAll();  // ISvrIOPacketHandler.cpp

const DWORD g_startTime = timeGetTime();  // 0x97db4c, name ours

// OFFSET: 0x00691180
// FUNCTION: fn_16468
void UnderPaint(HDC hdc, int in_X, int in_Y)  // 0x691180
{
	if (CCharacterMgr::GetObj() == NULL || C2InterServerClient::GetObj() == NULL || C2CharacterServerClient::GetObj() == NULL)
		return;

	char buf[256] = {0};
	int y = in_Y;
	{
		int hour = 0;
		int minute = 0;
		DWORD runTime = timeGetTime() - g_startTime;
		if (runTime > 3600000)
			hour = runTime / 3600000;
		runTime -= hour * 3600000;
		if (runTime > 60000)
			minute = runTime / 60000;
		runTime -= minute * 60000;
		_snprintf_s(buf, sizeof(buf), _TRUNCATE, "%04d:%02d:%02d", hour, minute, runTime / 1000);
		const COLORREF oldColor = GetTextColor(hdc);
		SetTextColor(hdc, RGB(180, 30, 12));
		y += 32;
		TextOutA(hdc, in_X, y, buf, strlen(buf));
		SetTextColor(hdc, oldColor);
	}

	_snprintf_s(buf, sizeof(buf), _TRUNCATE, "User Cnt: %d / %d : ( Valid(%d) + Dis(%d) + Enter(%d) )",
		CCharacterMgr::GetObj()->GetCurPlayChar(), InstanceCZoneProcessLocalConfigMgr()->GetMaxCharacterCount(),
		CCharacterMgr::GetObj()->GetCurValidPlayChar(), CCharacterMgr::GetObj()->GetCurDisconnectCountPlayChar(),
		CCharacterMgr::GetObj()->GetCurPlayChar() - CCharacterMgr::GetObj()->GetCurValidPlayChar() - CCharacterMgr::GetObj()->GetCurDisconnectCountPlayChar());
	TextOutA(hdc, in_X + 85, y, buf, strlen(buf));

	int line = y;
	_snprintf_s(buf, sizeof(buf), _TRUNCATE, "NPC Cnt: %d (visible + hidden)", CCharacterMgr::GetObj()->GetNPCCount());
	TextOutA(hdc, in_X, line += 16, buf, strlen(buf));

	_snprintf_s(buf, sizeof(buf), _TRUNCATE, "Map Object(Chracter) Cnt: %d (hidden not inclusive) ", InstanceCMapResMgr()->GetTotalSectionSize());
	TextOutA(hdc, in_X, line += 16, buf, strlen(buf));

	_snprintf_s(buf, sizeof(buf), _TRUNCATE, "Skill Object Cnt: %d/%d     ,      Item Object Cnt: %d/%d",
		CCharacterMgr::GetObj()->GetSkillObjCnt(), CCharacterMgr::GetObj()->GetSkillObjCapacity(),
		CCharacterMgr::GetObj()->GetItemObjCnt(), CCharacterMgr::GetObj()->GetItemObjCapacity());
	TextOutA(hdc, in_X, line += 16, buf, strlen(buf));

	_snprintf_s(buf, sizeof(buf), _TRUNCATE, "recycle Item nor+arrow+equip+quest+cash+moeny : %d total. / %d free.",
		CRecycleARItemMgr::GetObj()->GetTotalCount(), CRecycleARItemMgr::GetObj()->GetFreeCount());
	TextOutA(hdc, in_X, line += 16, buf, strlen(buf));

	_snprintf_s(buf, sizeof(buf), _TRUNCATE, "DB Log Cnt: %d/%d  ", CAdvancedDBLogMgr::GetObj()->GetRequestCount(), CAdvancedDBLogMgr::MAX_REQUEST);
	TextOutA(hdc, in_X, line += 16, buf, strlen(buf));

	_snprintf_s(buf, sizeof(buf), _TRUNCATE, "Guild Count:%d Max Size:%d", g_ZGuildMgr.GetGuildSize(), g_ZGuildMgr.GetMaxSize());
	TextOutA(hdc, in_X, line += 16, buf, strlen(buf));

	_snprintf_s(buf, sizeof(buf), _TRUNCATE, "Zone Login - Inter Login : %d , Zone-Inter Login Error : %d ", g_ZoneInterLoginValue, g_ZoneInterLoginError);
	TextOutA(hdc, in_X, line += 16, buf, strlen(buf));

	_snprintf_s(buf, sizeof(buf), _TRUNCATE, "Zone ProcessTime / Max ProcessTime  : %d / %d ", (int)g_ProcessTime, (int)g_MaxProcessTime);
	TextOutA(hdc, in_X, line += 16, buf, strlen(buf));

	_snprintf_s(buf, sizeof(buf), _TRUNCATE, "Auth Inter(%d) Char(%d)", C2InterServerClient::GetObj()->m_bAuthenticated, C2CharacterServerClient::GetObj()->m_bAuthenticated);
	TextOutA(hdc, in_X, line += 16, buf, strlen(buf));
}

// OFFSET: 0x00690F42
// FUNCTION: fn_16467
void TopPaint(HDC hdc, int x, int y)  // 0x690f42
{
	char buf[256] = {0};
	y += 16;
	TextOutA(hdc, x, y, "XXXXXXX-XXXXXXX-XXXXXXX-XXXXXXX-XXXXXXX", strlen("XXXXXXX-XXXXXXX-XXXXXXX-XXXXXXX-XXXXXXX"));

	sprintf_s(buf, sizeof(buf), "Path : %s ZSID(%d) ProcessID(%d)", GetRootPath(),
		CServerInfo::GetObj() != NULL ? CServerInfo::GetObj()->GetLocalServerID() : 0, GetCurrentProcessId());
	{
		const COLORREF oldColor = GetTextColor(hdc);
		SetTextColor(hdc, RGB(255, 100, 255));
		y += 16;
		TextOutA(hdc, x, y, buf, strlen(buf));
		SetTextColor(hdc, oldColor);
	}
	if (CZoneProcessConfigMgr::GetObj() != NULL && CZoneProcessConfigMgr::GetObj()->IsRefiningEvent())
	{
		const COLORREF oldColor = GetTextColor(hdc);
		SetTextColor(hdc, RGB(0, 0, 255));
		_snprintf_s(buf, sizeof(buf), _TRUNCATE, "Refining Percentage Increase Event");
		y += 16;
		TextOutA(hdc, x, y, buf, strlen(buf));
		SetTextColor(hdc, oldColor);
	}
	if (CGVar::GetObj() != NULL && CGVar::GetObj()->IsRestraintTrade())
	{
		const COLORREF oldColor = GetTextColor(hdc);
		SetTextColor(hdc, RGB(0, 0, 255));
		_snprintf_s(buf, sizeof(buf), _TRUNCATE, "Restraint Trade");
		y += 16;
		TextOutA(hdc, x, y, buf, strlen(buf));
		SetTextColor(hdc, oldColor);
	}
	if (g_zsAcceptHandler.GetAcceptable() == 0)
	{
		const COLORREF oldColor = GetTextColor(hdc);
		SetTextColor(hdc, RGB(255, 0, 0));
		y += 16;
		TextOutA(hdc, x, y, "Client Accept FALSE ! ! !", strlen("Client Accept FALSE ! ! !"));
		SetTextColor(hdc, oldColor);
	}
	{
		const COLORREF oldColor = GetTextColor(hdc);
		_snprintf_s(buf, sizeof(buf), _TRUNCATE, "_ITEM_VERSIONINFO %d", 6);
		y += 16;
		TextOutA(hdc, x, y, buf, strlen(buf));
		SetTextColor(hdc, oldColor);
	}
}

// the toggle buttons' states, right of each button (KillZone has none)
// OFFSET: 0x0068E4BE
// FUNCTION: fn_16447
void BottonMessagePaint(HDC hdc)
{
	char buf[256] = {0};

	sprintf_s(buf, sizeof(buf), "no");
	if (NCriticalErrorLog::GetObj()->GetOutput())
		sprintf_s(buf, sizeof(buf), "yes");
	TextOutA(hdc, ToggleButtonCriticalLog.GetX() + ToggleButtonCriticalLog.GetWidth() + 5, ToggleButtonCriticalLog.GetY(), buf, strlen(buf));

	_snprintf_s(buf, sizeof(buf), _TRUNCATE, "%s", CIdentifyEnterTraceLog::GetObj()->GetOutput() ? "yes" : "no");
	TextOutA(hdc, ToggleButtonIdentifyEnterTraceLog.GetX() + ToggleButtonIdentifyEnterTraceLog.GetWidth() + 5, ToggleButtonIdentifyEnterTraceLog.GetY(), buf, strlen(buf));

	sprintf_s(buf, sizeof(buf), "no");
	if (Trace == TraceF)
		sprintf_s(buf, sizeof(buf), "yes");
	TextOutA(hdc, ToggleButtonTraceLog.GetX() + ToggleButtonTraceLog.GetWidth() + 5, ToggleButtonTraceLog.GetY(), buf, strlen(buf));

	sprintf_s(buf, sizeof(buf), "%s", CDisconnectLog::GetObj() != NULL ? CDisconnectLog::GetObj()->GetOutput() ? "yes" : "no" : "no");
	TextOutA(hdc, ToggleButtonDisconnectLog.GetX() + ToggleButtonDisconnectLog.GetWidth() + 5, ToggleButtonDisconnectLog.GetY() + 2, buf, strlen(buf));
}

// OFFSET: 0x0068F62C
// FUNCTION: fn_16463
void OnWM_PAINT(HWND hWnd)
{
	PAINTSTRUCT ps = {0};
	RECT rect = {0};
	BeginPaint(hWnd, &ps);
	GetClientRect(hWnd, &rect);
	FillRect(ps.hdc, &rect, (HBRUSH)GetStockObject(WHITE_BRUSH));

	BottonMessagePaint(ps.hdc);
	TopPaint(ps.hdc, 10, 0);

	if (NOutputTextMgr::GetObj() != NULL)
	{
		MaxOutputLineCnt = NOutputTextMgr::GetObj()->GetMaxLineCnt();
		int line = 0;
		for (int y = 400; y > 160; ++line, y -= 16)
		{
			std::string text = NOutputTextMgr::GetObj()->GetText(MaxOutputLineCnt - line);
			if (text.size() == 0)
				break;
			TextOutA(ps.hdc, 10, y, text.c_str(), text.size());
		}
	}

	UnderPaint(ps.hdc, 10, 400);
	EndPaint(hWnd, &ps);
}

// OFFSET: 0x0068F551
// FUNCTION: fn_16462
void OnWM_CREATE(HWND hWnd, UINT message, LPARAM lParam)
{
	const int baseX = LOWORD(GetDialogBaseUnits());
	const int baseY = HIWORD(GetDialogBaseUnits());
	int y = baseY + 16;
	ToggleButtonCriticalLog.OnCreate(hWnd, reinterpret_cast<LPCREATESTRUCT>(lParam)->hInstance, baseX + 400, y += 22, 160, 21, "critical log");
	ToggleButtonIdentifyEnterTraceLog.OnCreate(hWnd, reinterpret_cast<LPCREATESTRUCT>(lParam)->hInstance, baseX + 400, y += 22, 160, 21, "IdentifyEnterTraceLog");
	ToggleButtonTraceLog.OnCreate(hWnd, reinterpret_cast<LPCREATESTRUCT>(lParam)->hInstance, baseX + 400, y += 22, 160, 21, "trace log");
	ToggleButtonKillZone.OnCreate(hWnd, reinterpret_cast<LPCREATESTRUCT>(lParam)->hInstance, baseX + 400, y += 22, 160, 21, "KillZone");
	ToggleButtonDisconnectLog.OnCreate(hWnd, reinterpret_cast<LPCREATESTRUCT>(lParam)->hInstance, baseX + 400, y += 22, 160, 21, "Disconnect Log");
}

// the buttons: 20 toggles the critical log, 21 the trace (TraceF or nothing), 25 shuts every user out, 26 toggles
// the disconnect log
// OFFSET: 0x0068F4B9
// FUNCTION: fn_16461
void OnWM_COMMAND(HWND hWnd, UINT wParam, LPARAM lParam)
{
	switch (LOWORD(wParam))
	{
	case 20:
		NCriticalErrorLog::GetObj()->SetOutput(!NCriticalErrorLog::GetObj()->GetOutput());
		InvalidateRect(hWnd, NULL, FALSE);
		break;
	case 21:
		if (Trace == TraceN)
			Trace = TraceF;
		else
			Trace = TraceN;
		InvalidateRect(hWnd, NULL, FALSE);
		break;
	case 25:
		DisconnectAll();
		break;
	case 26:
		CDisconnectLog::GetObj()->SetOutput(!CDisconnectLog::GetObj()->GetOutput());
		break;
	case 30:
		CIdentifyEnterTraceLog::GetObj()->SetOutput(!CIdentifyEnterTraceLog::GetObj()->GetOutput());
		InvalidateRect(hWnd, NULL, FALSE);
		break;
	}
}

// OFFSET: 0x0068F736
// FUNCTION: fn_16464
void OnWM_TIMER(HWND hWnd)
{
	if (NOutputTextMgr::GetObj() != NULL && MaxOutputLineCnt != NOutputTextMgr::GetObj()->GetMaxLineCnt())
		InvalidateRect(hWnd, NULL, TRUE);
}

// WM_USER + 300: the daemon server's shutdown request (OutputDebugLog logs it)
// OFFSET: 0x006918EF
// FUNCTION: fn_16470
LRESULT CALLBACK WndProc(HWND in_hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	HWND hWnd = in_hWnd;
	switch (uMsg)
	{
	case WM_CREATE:
		OnWM_CREATE(hWnd, wParam, lParam);
		break;
	case WM_DESTROY:
		PostQuitMessage(0);
		break;
	case WM_TIMER:
		OnWM_TIMER(hWnd);
		break;
	case WM_PAINT:
		OnWM_PAINT(hWnd);
		break;
	case WM_COMMAND:
		OnWM_COMMAND(hWnd, wParam, lParam);
		break;
	case WM_RBUTTONDOWN:
		InvalidateRect(hWnd, NULL, TRUE);
		break;
	}
	return DefWindowProcA(hWnd, uMsg, wParam, lParam);
}

// The log users' password for the character database (g_dbPWD, defined above).
const char* const GetCharDBPwd()
{
	return g_dbPWD;
}

// InitInstance registers the "Ragnarok" window class, makes the zone's 700 x 700 window with the
// build's version and date in its title, shows it and starts the 1 second timer (id 1000, no callback). WndProc is
// above.
HINSTANCE g_hInst;
const char* g_BuildTime = "Mar 23 2020 16:02:03";  // 0x94e46c, name ours

// OFFSET: 0x0068F17B
// FUNCTION: fn_16459
int InitInstance(HINSTANCE hInstance, int nCmdShow)
{
	const int windowHeight = 700;
	g_hInst = hInstance;

	WNDCLASSEXA wc;
	wc.cbSize = sizeof(WNDCLASSEXA);
	wc.style = 0x48;
	wc.lpfnWndProc = WndProc;
	wc.cbClsExtra = 0;
	wc.cbWndExtra = 0;
	wc.hInstance = GetModuleHandleA(NULL);
	wc.hIcon = NULL;
	wc.hCursor = NULL;
	wc.hbrBackground = NULL;
	wc.lpszMenuName = NULL;
	wc.lpszClassName = "Ragnarok";
	wc.hIconSm = NULL;
	RegisterClassExA(&wc);

	std::string title;
	char version[256];
	sprintf_s(version, sizeof(version), "RO - INTERNATIONAL SC%d.%d.%d", 14, 2, 2);
	title += version;
	char caption[256];
	sprintf_s(caption, sizeof(caption), "%s (%s)", title.c_str(), g_BuildTime);

	g_hWnd = CreateWindowExA(0, "Ragnarok", caption, WS_OVERLAPPEDWINDOW, 100, 100, 700, windowHeight, GetDesktopWindow(), NULL, wc.hInstance, NULL);
	if (g_hWnd == NULL)
	{
		MessageBoxA(NULL, "failed window", "error", 0);
		return 0;
	}
	ShowWindow(g_hWnd, nCmdShow);
	UpdateWindow(g_hWnd);
	SetTimer(g_hWnd, 0, 1000, NULL);
	return 1;
}

// Settings read from RO.inf only by InitFromRoInf (linker/CIL.obj .data in the base build holds the defaults).
int g_IsAbleDrop = 1;
short g_mEventMaxCount = 10;
int g_empelium_hp = 1;
int g_StoreMaxItemSize = 300;
int g_BotDenyManner = 0;
int g_isGameGuardInitTime = 0;
short g_isGameGuardLogLevel = 0;
int g_siegeV15On = 0;
int g_npcDisappear = 0;
unsigned long g_BootyItem = 0;

char g_npcDataPath[260];  // RO.inf ZONE_PATH/NPC_DATA_PATH (linker/CIL.obj .data: 260 zero bytes)
unsigned long g_agitExpelGuildTime = 60;  // linker/CIL.obj in the base build
void Decrypt(const char* encBuf, unsigned char* decBuf);  // shared/shared.cpp
void InitializeSharedLib(BOOL isInstallFilter, int logOption);  // shared/shared.cpp

// the three kinds of siege: a missing TIME or PERIOD skips the kind, one that fails stops the start
// OFFSET: 0x0068F315
// FUNCTION: fn_16460
static std::pair<bool, std::string> InitSiegeTime()
{
	{
		char szTime[0x40] = {0};
		GetPrivateProfileStringA("SIEGE", "TIME", "", szTime, sizeof(szTime), g_infFile);
		const int period = GetPrivateProfileIntA("SIEGE", "PERIOD", 0, g_infFile);
		if (szTime[0] != 0 && period != 0)
		{
			if (!CSiegeMgr::GetObj()->Set(1, szTime, period))
				return std::make_pair(false, "SiegeTime setup failed");
		}
	}
	{
		char szTime[0x40] = {0};
		GetPrivateProfileStringA("SIEGE_V15", "TIME", "", szTime, sizeof(szTime), g_infFile);
		const int period = GetPrivateProfileIntA("SIEGE_V15", "PERIOD", 0, g_infFile);
		if (szTime[0] != 0 && period != 0)
		{
			if (!CSiegeMgr::GetObj()->Set(2, szTime, period))
				return std::make_pair(false, "SiegeTime_V15 setup failed");
			g_siegeV15On = 1;
		}
	}
	{
		char szTime[0x40] = {0};
		GetPrivateProfileStringA("SIEGE_LOWLEVEL", "TIME", "", szTime, sizeof(szTime), g_infFile);
		const int period = GetPrivateProfileIntA("SIEGE_LOWLEVEL", "PERIOD", 0, g_infFile);
		if (szTime[0] != 0 && period != 0)
		{
			if (!CSiegeMgr::GetObj()->Set(3, szTime, period))
				return std::make_pair(false, "SIEGE_LOWLEVEL setup failed");
		}
	}
	return std::make_pair(true, "good");
}

// Reads RO.inf. The order of the reads follows the base build; the unlabelled ETC/ENCRYPT read's result is dropped.
// OFFSET: 0x0068ECB5
// FUNCTION: fn_16458
bool InitFromRoInf()
{
	const char* file = g_infFile;
	InitializeSharedLib(TRUE, GetPrivateProfileIntA("ETC", "LOG", 0, file));


	if (GetPrivateProfileIntA("SETTING", "NEWHPSP", 1, file) == 0)
		g_isNEWHPSP = 0;
	if (GetPrivateProfileIntA("SETTING", "MANNER_POINT", 1, file) == 0)
		g_isMANNER_POINT = 0;
	g_isKillerSystem = GetPrivateProfileIntA("SETTING", "KILLER_SYSTEM", 0, file);
	g_KillerExpireTime = (unsigned __int64)GetPrivateProfileIntA("SETTING", "KILLER_EXPIRE_TIME", 0x5a0, file) * 0x23c34600;
	g_characterServerPort = GetPrivateProfileIntA("VERSION", "ASERVER_PORT", 0, file);
	g_isNpcSkip = GetPrivateProfileIntA("ETC", "NPC_SKIP", 0, file);
	SPEEDHACK_DETECTETIME = GetPrivateProfileIntA("ETC", "SPEEDHACK", 0x4e20, file);
	g_IsAbleDrop = GetPrivateProfileIntA("ETC", "ITEMDROP", 1, file);
	g_deadExpPenalty = GetPrivateProfileIntA("ETC", "DEAD_EXP", 1, file);
	g_deadEquipItemPenalty = GetPrivateProfileIntA("ETC", "DEAD_EQUIPITEM", 5, file);

	const std::pair<bool, std::string> siegeResult = InitSiegeTime();
	if (!siegeResult.first)
	{
		MessageBoxA(0, siegeResult.second.c_str(), "SIEGE TIME", 0);
		return false;
	}

	g_isMobileEventOn = GetPrivateProfileIntA("ETC", "MOBILE_EVENT", 0, file);
	g_AMTterm = GetPrivateProfileIntA("ETC", "ATTACK_MOTION_TIME_TERM", 0x64, file);
	g_maxSkill = GetPrivateProfileIntA("ETC", "MAX_SKILL", 0x7d0, file);
	const int criticalLog = GetPrivateProfileIntA("ETC", "CRITICAL_LOG", 0, file);
	NCriticalErrorLog::GetObj()->SetOutput(criticalLog != 0);
	g_isPacketLog = GetPrivateProfileIntA("ETC", "PACKET_LOG", 0, file);
	g_reqUserCount = GetPrivateProfileIntA("ETC", "REQ_USER_COUNT", 1, file);
	g_extensionDropTime = GetPrivateProfileIntA("ETC", "DELAY_ITEM_TIME", 0, file);
	g_MaxZenyStore = 1000000000;  // not a setting any more
	g_MaxZenyStoreLog = GetPrivateProfileIntA("ETC", "MAX_STORE_LOG", 0x7fffffff, file);
	g_BotDenyManner = GetPrivateProfileIntA("ETC", "BOT_MANNER", 0xbb8, file);
	g_isGuildDelete = GetPrivateProfileIntA("ETC", "GUILD_DISORGANIZATION", 1, file);
	g_isGuildEmergencyCall = GetPrivateProfileIntA("ETC", "GUILD_EMERGENCY_CALL", 1, file);

	GetPrivateProfileStringA("ZONE_PATH", "DATA_PATH", "", g_dataPath, 0x104, file);
	GetPrivateProfileStringA("ZONE_PATH", "NPC_DATA_PATH", "", g_npcDataPath, 0x104, file);
	g_pathData.Init(g_dataPath);
	if (strlen(g_npcDataPath) != 0)
		g_pathDataNpc.Init(g_npcDataPath);
	else
		g_pathDataNpc.Init(g_dataPath);

	g_storePasswordPanaltyTime = GetPrivateProfileIntA("STORE_PASSWORD", "STORE_PASSWORD_PANALTY_TIME", 1, file) * 0x3c;
	g_storePasswordPanaltyCount = GetPrivateProfileIntA("STORE_PASSWORD", "STORE_PASSWORD_PANALTY_COUNT", 10, file);
	g_storePasswordCheck = GetPrivateProfileIntA("STORE_PASSWORD", "STORE_PASSWORD_CHECK", 0, file);
	g_lottoCheck = GetPrivateProfileIntA("ETC", "LOTTO", 0, file);
	g_cashShopPasswordPanaltyTime = GetPrivateProfileIntA("CASHSHOP_PASSWORD", "CASHSHOP_PASSWORD_PANALTY_TIME", 1, file) * 0x3c;
	g_cashShopPasswordPanaltyCount = GetPrivateProfileIntA("CASHSHOP_PASSWORD", "CASHSHOP_PASSWORD_PANALTY_COUNT", 10, file);
	g_cashShopPasswordCheck = GetPrivateProfileIntA("CASHSHOP_PASSWORD", "CASHSHOP_PASSWORD_CHECK", 0, file);
	g_castleMapMoveCheck = GetPrivateProfileIntA("ETC", "CASTLE_MAP_MOVE_CHECK", 0, file);

	g_empelium_hp = GetPrivateProfileIntA("ETC", "AGIT_EMPLIUM_HP_SETTING", 1, file);
	g_isEventMonsterOn = GetPrivateProfileIntA("ETC", "EVENT_MONSTER", 0, file);
	g_isSendMailOn = GetPrivateProfileIntA("ETC", "SEND_MAIL", 1, file);
	g_isAddMailItem = GetPrivateProfileIntA("ETC", "ADD_MAIL_ITEM", 1, file);
	g_BootyItem = GetPrivateProfileIntA("ETC", "BOOTY_ITEM", 0, file);
	g_ForeignCode = GetPrivateProfileIntA("FOREIGN", "FOREIGN_CODE", 0, file);
	g_freeServer = GetPrivateProfileIntA("ETC", "KOREA_FREE_SERVER", 0, file);
	g_npcDisappear = GetPrivateProfileIntA("ETC", "NPC_DISAPPEAR", 0, file);
	g_Free_Server = GetPrivateProfileIntA("ETC", "FREE_SERVER", 0, file);
	if (g_Free_Server == 1)
		g_teleportSPCost = GetPrivateProfileIntA("ETC", "SKILL_TELEPORT_SP", 500, file);


	g_ZenyChecksum = GetPrivateProfileIntA("ETC", "ZENY_CHECKSUM", 0, file);
	g_StoreMaxItemSize = GetPrivateProfileIntA("ETC", "MAX_STROR_SIZE", 300, file);
	g_bPremium_Service = GetPrivateProfileIntA("ETC", "PREMIUM_SERVICE", 0, file);
	if (g_bPremium_Service == 1)
		g_StoreMaxItemSize = 600;
	int mevent = GetPrivateProfileIntA("ETC", "MEVENT_MAX_COUNT", 10, file);
	if (mevent > 15)
		g_mEventMaxCount = 15;  // base stores only the capped value; a configured value up to 15 leaves the default
	g_agitExpelGuildTime = GetPrivateProfileIntA("ETC", "AGIT_EXPEL_GUILD_TIME", 0x3c, file);
	return true;
}

namespace
{
// The zone's startup and exit around the window's message loop: Startup creates the singletons, sets the timer
// resolution (timeBeginPeriod) and takes the zone's mutex; Cleanup gives both back between the singletons'
// destruction. The base build has Startup out of line, Cleanup inlined into WinMain.
class lcApp
{
public:
	lcApp() : m_hMutex(NULL), m_TimerPeriod(0) {}
	virtual ~lcApp() {}

	std::pair<bool, std::string> Startup();

	// OFFSET: 0x0068E6D4
	// FUNCTION: fn_16448
	void Cleanup()  // 0x60526b, ASB7 0x68e6d4
	{
		NNetworkMgr::DestroyInstance();
		CServerInfo::DestroyInstance();
		NODBCSessionMgr::GetObj()->Stop();
		NODBCSessionMgr::DestroyInstance();
		CAsyncWorkMgr::DestroyInstance();
		CAsyncWorkSerializeMgr::DestroyInstance();
		CAsyncWorkIdentityMgr::DestroyInstance();
		NMessageMgr::DestroyInstance();
		NDataTransferMgr::DestroyInstance();  // 0x68e705
		CAsyncWorkNotifyCompleteMgr::DestroyInstance();
		if (m_hMutex != NULL)
		{
			CloseHandle(m_hMutex);
			m_hMutex = NULL;
		}
		CZoneProcessLocalConfigMgr::DestroyInstance();
		CZoneProcessConfigMgr::DestroyInstance();
		CGVar::DestoryInstance();
		CSiegeMgr::DestroyInstance();
		CThreadAffinityMgr::DestroyInstance();
		if (m_TimerPeriod != 0)
			timeEndPeriod(m_TimerPeriod);
		CMemorialDungeonFileLog::DestroyInstance();
		CProgrammerSupportLog::DestroyInstance();
		CZsvrSchedulerIdentity::DestroyInstance();
		CDumpAnalysisHelper::DestroyInstance();
	}

private:
	HANDLE m_hMutex;      // 0x4
	UINT m_TimerPeriod;   // 0x8
};

// ASB6 0x603f4c: tells the character database that this zone starts
std::pair<bool, std::string> ZSVRBootDBSPCall()
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	int nSID = g_serverInfo.GetLocalServerID();
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &nSID, 0, &cbInt);

	SQLRETURN ret = Handler.ExecDirect("{ call usp_zsvr_boot( ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("ZoneProcess2nd.cpp", 1976, NULL);
			Handler.Disconnect();
		}
		return std::make_pair(false, "usp_zsvr_boot call");
	}

	return std::make_pair(true, "good");
}

std::pair<bool, std::string> lcApp::Startup()
{
	if (!CDumpAnalysisHelper::CreateInstance())
		return std::make_pair(false, "CDumpAnalysisHelper::CreateInstance()");
	if (!CZsvrSchedulerIdentity::CreateInstance())
		return std::make_pair(false, "CZsvrSchedulerIdentity::CreateInstance()");
	if (!CProgrammerSupportLog::CreateInstance())
		return std::make_pair(false, "CProgrammerSupportLog::CreateInstance()");
	if (!CMemorialDungeonFileLog::CreateInstance())
		return std::make_pair(false, "CMemorialDungeonFileLog::CreateInstance()");

	TIMECAPS tc = {0};
	if (timeGetDevCaps(&tc, sizeof(tc)) == TIMERR_NOERROR)
	{
		m_TimerPeriod = min(max(tc.wPeriodMin, 1), tc.wPeriodMax);
		timeBeginPeriod(m_TimerPeriod);
	}

	if (!CThreadAffinityMgr::CreateInstance())
		return std::make_pair(false, "CThreadAffinityMgr::CreateInstance()");
	if (!CSiegeMgr::CreateInstance())
		return std::make_pair(false, "CSiegeMgr::CreateInstance()");
	if (!InitFromRoInf())
		return std::make_pair(false, "InitFromRoInf()");
	if (!CZoneProcessConfigMgr::CreateInstance())
		return std::make_pair(false, "CZoneProcessConfigMgr::CreateInstance()");
	if (!CZoneProcessLocalConfigMgr::CreateInstance())
		return std::make_pair(false, "CZoneProcessLocalConfigMgr::CreateInstance()");
	if (!InstanceCZoneProcessLocalConfigMgr()->Init())
		return std::make_pair(false, "InstanceCZoneProcessLocalConfigMgr()->Init()");

	// one zone per executable: the mutex is named after the exe's path ('\\', ':' and '.' made spaces)
	char szMutexName[MAX_PATH] = {0};
	GetModuleFileNameA(NULL, szMutexName, MAX_PATH);
	for (unsigned int i = 0; i < strlen(szMutexName); ++i)
	{
		if (szMutexName[i] == '\\')
			szMutexName[i] = ' ';
		if (szMutexName[i] == ':')
			szMutexName[i] = ' ';
		if (szMutexName[i] == '.')
			szMutexName[i] = ' ';
	}
	m_hMutex = CreateMutexA(NULL, FALSE, szMutexName);
	if (WaitForSingleObject(m_hMutex, 0) != WAIT_OBJECT_0)
		return std::make_pair(false, "Another Zone Server is Still Executing");

	if (!CGVar::CreateInstance())
		return std::make_pair(false, "CGvar Init faile zoneserver error");

	g_curTime = (long)time(NULL);
	if (!CAsyncWorkNotifyCompleteMgr::CreateInstance())
		return std::make_pair(false, "CAsyncWorkNotifyCompleteMgr::CreateInstance()");
	if (!NDataTransferMgr::CreateInstance())  // 0x68fbe3
		return std::make_pair(false, "NDataTransferMgr::CreateInstance()");
	if (!NMessageMgr::CreateInstance())
		return std::make_pair(false, "NMessageMgr::CreateInstance()");
	if (!CAsyncWorkIdentityMgr::CreateInstance())
		return std::make_pair(false, "CAsyncWorkIdentityMgr::CreateInstance()");
	if (!CAsyncWorkSerializeMgr::CreateInstance())
		return std::make_pair(false, "CAsyncWorkSerializeMgr::CreateInstance()");
	if (!CAsyncWorkMgr::CreateInstance(10))
		return std::make_pair(false, "CAsyncWorkMgr::CreateInstance() ");
	if (!NODBCSessionMgr::CreateInstance())
		return std::make_pair(false, "NODBCSessionMgr::CreateInstance()");
	if (!NODBCSessionMgr::GetObj()->Start())
		return std::make_pair(false, "InstanceNODBCSessionMgr()->Start()");

	const int threadCount = CAsyncWorkMgr::GetObj()->GetThreadCount() + 5;
	// how the connections call themselves on the database server
	char app[1024] = {0};
	_snprintf_s(app, sizeof(app), _TRUNCATE, "APP=ZSVR(OLD)-(%04d)", InstanceCZoneProcessLocalConfigMgr()->GetZSID());
	const std::string GlobalConnection = std::string("FILEDSN=.\\") + std::string("globalinfo.dsn") + std::string(";PWD=")
		+ CZoneProcessConfigMgr::GetObj()->GetGlobalInfoPwd() + std::string(";");
	std::pair<bool, std::string> GlobalResult = NODBCSessionMgr::GetObj()->AddSession(DBNAME::global, GlobalConnection + std::string(app), threadCount);
	if (!GlobalResult.first)
		return std::make_pair(false, GlobalResult.second);
	const std::string CharacterConnection = std::string("FILEDSN=.\\") + std::string("character.dsn") + std::string(";PWD=")
		+ CZoneProcessConfigMgr::GetObj()->GetCharacterPwd() + std::string(";");
	std::pair<bool, std::string> CharacterResult = NODBCSessionMgr::GetObj()->AddSession(DBNAME::character, CharacterConnection + std::string(app), threadCount);
	if (!CharacterResult.first)
		return std::make_pair(false, CharacterResult.second);
	const std::string ScriptConnection = std::string("FILEDSN=.\\") + std::string("script.dsn") + std::string(";PWD=")
		+ CZoneProcessConfigMgr::GetObj()->GetScriptPwd() + std::string(";");
	std::pair<bool, std::string> ScriptResult = NODBCSessionMgr::GetObj()->AddSession(DBNAME::script, ScriptConnection + std::string(app), 10);
	if (!ScriptResult.first)
		return std::make_pair(false, ScriptResult.second);
	const std::string IPInfoConnection = std::string("FILEDSN=.\\") + std::string("ipinfo.dsn") + std::string(";PWD=")
		+ CZoneProcessConfigMgr::GetObj()->GetIPInfoPwd() + std::string(";");
	std::pair<bool, std::string> IPInfoResult = NODBCSessionMgr::GetObj()->AddSession(DBNAME::ipinfo, IPInfoConnection + std::string(app), 2);
	if (!IPInfoResult.first)
		return std::make_pair(false, IPInfoResult.second);
	const std::string LogConnection = std::string("FILEDSN=.\\") + std::string("log.dsn") + std::string(";PWD=")
		+ CZoneProcessConfigMgr::GetObj()->GetLogPwd() + std::string(";");
	std::pair<bool, std::string> LogResult = NODBCSessionMgr::GetObj()->AddSession(DBNAME::log, LogConnection + std::string(app), 20);
	if (!LogResult.first)
		return std::make_pair(false, LogResult.second);
	const std::string CashConnection = std::string("FILEDSN=.\\") + std::string("cashshop.dsn") + std::string(";PWD=")
		+ CZoneProcessConfigMgr::GetObj()->GetCashShopPwd() + std::string(";");
	std::pair<bool, std::string> CashResult = NODBCSessionMgr::GetObj()->AddSession(DBNAME::cash, CashConnection + std::string(app), 5);
	if (!CashResult.first)
		return std::make_pair(false, CashResult.second);

	if (!CServerInfo::CreateInstance())
		return std::make_pair(false, "CServerInfoMgr::CreateInstance()");
	if (!g_serverInfo.Init2(ZONEPROCESSSERVERTYPE, InstanceCZoneProcessLocalConfigMgr()->GetZSID()))
		return std::make_pair(false, "InstanceCServerInfoMgr()->Init2()");
	std::pair<bool, std::string> BootResult = ZSVRBootDBSPCall();
	if (!BootResult.first)
		return std::make_pair(false, std::string("ZSVRBootDBSPCall()") + std::string("\n") + BootResult.second);

	if (!NNetworkMgr::CreateInstance())
		return std::make_pair(false, "NNetworkMgr::CreateInstance()");
	return std::make_pair(true, "good");
}
}

#include "CCreateLog.h"
#include "CCreateLogAsb6.inl"

#include <io.h>
#include <set>

// 0x68e75f, name ours: only the three newest .dmp files of this program stay in its folder
// OFFSET: 0x0068E75F
// FUNCTION: fn_16449
void DeleteOldDumpFiles()
{
	char path[MAX_PATH] = {0};
	char name[MAX_PATH] = {0};
	GetModuleFileNameA(NULL, path, sizeof(path));
	if (strrchr(path, '\\') == NULL)
		return;
	strncpy_s(name, sizeof(name), strrchr(path, '\\') + 1, _TRUNCATE);
	*strrchr(path, '\\') = 0;
	*strrchr(name, '.') = 0;

	std::set<std::string> files;
	char pattern[MAX_PATH] = {0};
	_snprintf_s(pattern, sizeof(pattern), _TRUNCATE, "%s\\%s*.dmp", path, name);
	WIN32_FIND_DATAA data = {0};
	const HANDLE find = FindFirstFileA(pattern, &data);
	if (find != INVALID_HANDLE_VALUE)
	{
		do
		{
			files.insert(data.cFileName);
		} while (FindNextFileA(find, &data));
		FindClose(find);
	}
	while (files.size() > 3)
	{
		std::set<std::string>::iterator iter = files.begin();
		if (iter == files.end())
			break;
		const std::string file = *iter;
		char target[MAX_PATH] = {0};
		_snprintf_s(target, sizeof(target), _TRUNCATE, "%s\\%s", path, file.c_str());
		_unlink(target);
		files.erase(iter);
	}
}

// OFFSET: 0x00691BEE
// FUNCTION: fn_16477
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	DeleteOldDumpFiles();
	if (!CMyMiniDumpUnhandledExceptionHandler::CreateInstance(UnhandledExceptionZsvrLogOutput))
		return 0;
	if (!NCriticalErrorLog::CreateInstance())
		return 0;
	if (!CIdentifyEnterTraceLog::CreateInstance())
		return 0;
	if (!NTraceLog::CreateInstance())
		return 0;
	NTraceLog::GetObj()->SetOutput(true);
	if (!CCreateLog::CreateInstance())
		return 0;
	if (!N3MessageMgr::CreateInstance())
		return 0;
	if (!N3DataTransferMgr::CreateInstance())
		return 0;
	ZoneServerIdentity();
	if (!NOutputTextMgr::CreateInstance())
		return 0;
	if (!CProcessMgr::CreateInstance())
		return 0;

	if (!InitInstance(hInstance, nCmdShow))
	{
		MessageBoxA(NULL, "failed init window", NULL, MB_OK);
		return 0;
	}

	lcApp* app = new(std::nothrow) lcApp();
	if (app == NULL)
		return 0;

	std::pair<bool, std::string> result = app->Startup();
	if (!result.first)
	{
		MessageBoxA(NULL, result.second.c_str(), "Startup()", MB_OK);
		return 0;
	}

	if (!InstanceCProcessMgr()->Start())
	{
		MessageBoxA(NULL, "Start Fail", "InsanceCProcessMgr", MB_OK);
		return 0;
	}

	MSG msg = { 0 };
	while (msg.message != WM_QUIT)
	{
		if (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE))
		{
			TranslateMessage(&msg);
			DispatchMessageA(&msg);
		}
		else
		{
			WaitMessage();
		}
	}

	InstanceCProcessMgr()->Stop();
	app->Cleanup();
	delete app;
	CProcessMgr::DestroyInstance();
	NOutputTextMgr::DestroyInstance();
	N3MessageMgr::DestroyInstance();
	N3DataTransferMgr::DestroyInstance();
	CCreateLog::DestroyInstance();
	NTraceLog::DestroyInstance();
	CIdentifyEnterTraceLog::DestroyInstance();
	NCriticalErrorLog::DestroyInstance();
	CMyMiniDumpUnhandledExceptionHandler::DestroyInstance();
	ExitProcess(0);
}

// The health states of a bit mask (the base build's list: one entry per bit 0x1 to 0x100). The cut builds the list in
// a function of its own, GetHealthStateList, at the first call.
namespace HELP_HEALTHSTATE
{
// OFFSET: 0x0068EA1F
// FUNCTION: fn_16452
__declspec(noinline) std::vector<int> GetHealthStateList()
{
	std::vector<int> list;
	list.push_back(0x1);
	list.push_back(0x2);
	list.push_back(0x4);
	list.push_back(0x8);
	list.push_back(0x10);
	list.push_back(0x20);
	list.push_back(0x40);
	list.push_back(0x80);
	list.push_back(0x100);
	return list;
}

// OFFSET: 0x0068EBC3
// FUNCTION: fn_16456
std::vector<int> GetMyHealthStateList(const int in_HealthState)
{
	static std::vector<int> HealthStateList = GetHealthStateList();
	std::vector<int> result;
	for (std::vector<int>::const_iterator it = HealthStateList.begin(); it != HealthStateList.end(); ++it)
	{
		if (in_HealthState & *it)
			result.push_back(*it);
	}
	return result;
}
}
