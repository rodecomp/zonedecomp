// CGVar: the zone's settings, read from RO.inf at startup. Parameter names are ours.
#include "GVar.h"
#include "../shared/NCriticalErrorLog.h"
#include <new>
#include <windows.h>
#include <psapi.h>

CGVar* CGVar::m_cpSelf = NULL;

// OFFSET: 0x0068D402
// FUNCTION: fn_16394
CGVar::CGVar()
	: m_DBColumnSizeBodyItem(4000),
	  m_DBColumnSizeCartItem(4000),
	  m_character_data_save_interval_minute(12), m_bIsMaskPlayerNameBSI(true), m_bPartySharedBonus(true),
	  m_bFreeServer_Always_PK_in_Agit_Map(true), m_bAgainstServerSiegeWarfare(false)
{
	m_AsyncDBThreadNum = 20;
	m_HSID = 0;
	m_IrMailExpireDay = 31;
	m_MIN_ZENY_ITEMLOG_EXECEXCHANGEITEM = 5000;
	m_DenominatorData = 100000.0f;
	m_bRestraintTrade = false;
	m_RecoverPenaltyOverweight = 50;
	m_BeforeSiegeBlockMoveTime = 0;
	m_bOK = false;
	if (this->Create())
		m_bOK = true;
}

// OFFSET: 0x0068D49A
// FUNCTION: fn_16395
CGVar::~CGVar()
{
}

// OFFSET: 0x0068D82A
// FUNCTION: fn_16402
const bool CGVar::isOK() const
{
	return m_bOK;
}

// OFFSET: 0x0068D726
// FUNCTION: fn_16398
bool CGVar::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new CGVar;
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

// OFFSET: 0x0068D791
// FUNCTION: fn_16399
void CGVar::DestoryInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0068D518
// FUNCTION: fn_16397
bool CGVar::Create()
{
	m_DBColumnSizeBodyItem = GetPrivateProfileIntA("CHECK", "DATABASE_COLUMN_SIZE_BODYITEM", 4000, ".\\RO.inf");
	m_DBColumnSizeCartItem = GetPrivateProfileIntA("CHECK", "DATABASE_COLUMN_SIZE_CARTITEM", 4000, ".\\RO.inf");
	m_character_data_save_interval_minute = GetPrivateProfileIntA("SETTING", "character data save interval minute", 12, ".\\RO.inf");
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\gvar.cpp", 155, "character data save interval minute=%d", m_character_data_save_interval_minute);
	m_UserBlock.when_reassembly_time_out = GetPrivateProfileIntA("user block", "when reassembly time out", 1800, ".\\RO.inf");
	m_UserBlock.when_reassembly_invalid = GetPrivateProfileIntA("user block", "when reassembly invalid", 1800, ".\\RO.inf");
	m_UserBlock.when_reassembly_modifyIMT_winsock = GetPrivateProfileIntA("user block", "when reassembly modify", 1800, ".\\RO.inf");
	m_UserBlock.when_reassembly_modifyIMT_gdi32 = GetPrivateProfileIntA("user block", "when reassembly modify", 9000, ".\\RO.inf");
	m_UserBlock.when_reassembly_hackshield = GetPrivateProfileIntA("user block", "when reassembly hackshield", 0, ".\\RO.inf");
	m_UserBlock.when_found_unknown_packet = GetPrivateProfileIntA("user block", "when found unknown packet", 1800, ".\\RO.inf");
	m_AsyncDBThreadNum = GetPrivateProfileIntA("SETTING", "asynchronous database thread number", 20, ".\\RO.inf");
	if (m_AsyncDBThreadNum < 40)
		m_AsyncDBThreadNum = 40;
	m_valid_client_file_length = 0;
	m_valid_client_file_length = GetPrivateProfileIntA("SETTING", "valid client file length", 0, ".\\RO.inf");
	m_bIsMaskPlayerNameBSI = GetPrivateProfileIntA("SETTING", "mask player name when special item obtain", 1, ".\\RO.inf") != 0;
	m_bPartySharedBonus = GetPrivateProfileIntA("SETTING", "party shared bonus", 1, ".\\RO.inf") != 0;
	m_bFreeServer_Always_PK_in_Agit_Map = GetPrivateProfileIntA("ETC", "free server always pk in agit map", 1, ".\\RO.inf") != 0;
	m_bAgainstServerSiegeWarfare = GetPrivateProfileIntA("SIEGE", "against server", 0, ".\\RO.inf") != 0;
	m_MIN_ZENY_ITEMLOG_EXECEXCHANGEITEM = GetPrivateProfileIntA("ETC", "minimum zeny amount when output zeny log", 10000, ".\\RO.inf");
	if (m_MIN_ZENY_ITEMLOG_EXECEXCHANGEITEM < 0)
		m_MIN_ZENY_ITEMLOG_EXECEXCHANGEITEM = 0;
	if (m_MIN_ZENY_ITEMLOG_EXECEXCHANGEITEM > 10000)
		m_MIN_ZENY_ITEMLOG_EXECEXCHANGEITEM = 10000;
	m_bRestraintTrade = GetPrivateProfileIntA("VERSION", "Restraint Trade", 0, ".\\RO.inf") == 1;
	m_OptionRestrictions = GetPrivateProfileIntA("ITEM", "Option Restrictions", 100, ".\\RO.inf");
	m_RecoverPenaltyOverweight = GetPrivateProfileIntA("SETTING", "recover penalty overweight", 50, ".\\RO.inf");
	if (m_RecoverPenaltyOverweight > 70)
		m_RecoverPenaltyOverweight = 70;
	m_BeforeSiegeBlockMoveTime = GetPrivateProfileIntA("ETC", "BEFORE_SIEGE_BLOCKMOVE_TIME", 0, ".\\RO.inf");
	return true;
}

// OFFSET: 0x0068D7A9
// FUNCTION: fn_16400
unsigned int CGVar::GetUsedMemoryBytes()
{
	PROCESS_MEMORY_COUNTERS pmc = {0};
	HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, GetCurrentProcessId());
	if (hProcess != NULL)
	{
		if (GetProcessMemoryInfo(hProcess, &pmc, sizeof(pmc)))
		{
			CloseHandle(hProcess);
			return pmc.PagefileUsage;
		}
		CloseHandle(hProcess);
	}
	return 0;
}

// OFFSET: 0x0068D811
// FUNCTION: fn_16401
void CGVar::SetWorldFactor(int exp, int death, int drop)
{
	m_WorldFactor.m_nExp = exp;
	m_WorldFactor.m_nDeath = death;
	m_WorldFactor.m_nDrop = drop;
}
