// ASB6 only (AEGIS_ASB6): the ADL's log records (ASB6 0x405aa2-0x40addf). Included in ItemLog.cpp.
#include "AdvancedDBLog/LogDBWorks.h"
#include "AdvancedDBLog/CPlayTimeMapLogMgr.h"
#include "CMapInfoMgr.h"
#include "HOMUN_DBINFO.h"
#include "MapRes.h"
#include "NpcHomun.h"
#include "NPCMercenaryV2.h"
#include "../../common/luautility/NLuaState.h"
#include "ODBCV2Handler.h"
namespace
{
template <typename T> void ClearFields(T* in_pFirst, void* in_pEnd)
{
	memset(in_pFirst, 0, (char*)in_pEnd - (char*)in_pFirst);
}

// a record of the manager as its own class. Name ours
template <typename T> class CLogWork
{
public:
	CLogDBWorkPtr m_Work;

	CLogWork(const char* in_pName) : m_Work(CAdvancedDBLogMgr::GetObj()->GetWork(std::string(in_pName))) {}
	T* get() const { return static_cast<T*>(m_Work.get()); }
	T* operator->() const { return this->get(); }
};
}

// OFFSET: 0x0040A988
// FUNCTION: fn_00460
CItemLogDB::~CItemLogDB()
{
}

CLevelUPJobChangeLogDB::~CLevelUPJobChangeLogDB()
{
}

CMakingLogDB::~CMakingLogDB()
{
}

CPlayTimeLogDB::~CPlayTimeLogDB()
{
}

CRefiningLogDB::~CRefiningLogDB()
{
}

// --- a hunted boss ---

// OFFSET: 0x0040973C
// FUNCTION: fn_00437
void CBOSSMOBhuntingLogDB::Init()
{
	m_X = 0;
	m_Y = 0;
	m_Attackers.clear();
	SecureZeroMemory(m_MobName, sizeof(m_MobName));
	SecureZeroMemory(m_MapName, sizeof(m_MapName));
}

// OFFSET: 0x004096D1
// FUNCTION: fn_00436
void CBOSSMOBhuntingLogDB::SetBossHuntingLog(int in_MobJob, const char* in_pMobName, const char* in_pMapName, int in_X,
	int in_Y, const std::vector<ATTACKER>& in_Attackers)
{
	m_Key = static_cast<int>(time(NULL));
	m_MobJob = in_MobJob;
	m_X = in_X;
	m_Y = in_Y;
	m_Attackers = in_Attackers;
	_snprintf_s(m_MobName, sizeof(m_MobName), _TRUNCATE, "%s", in_pMobName);
	_snprintf_s(m_MapName, sizeof(m_MapName), _TRUNCATE, "%s", in_pMapName);
}

// one row for each attacker
// OFFSET: 0x00409769
// FUNCTION: fn_00438
int CBOSSMOBhuntingLogDB::Operate(N3ODBCCtrl& in_ODBCCtrl)
{
	N3ODBCHandler handler(in_ODBCCtrl);
	if (!handler.isOK())
		return RESULT_FAIL;

	int key = m_Key;
	SQLINTEGER cbString = SQL_NTS;
	SQLINTEGER cbLong = sizeof(int);
	handler.BindParameter(1, SQL_C_SLONG, SQL_INTEGER, 0, &m_MobJob, 0, &cbLong);
	handler.BindParameter(2, SQL_C_CHAR, SQL_VARCHAR, sizeof(m_MobName), m_MobName, 0, &cbString);
	handler.BindParameter(3, SQL_C_CHAR, SQL_VARCHAR, sizeof(m_MapName), m_MapName, 0, &cbString);
	handler.BindParameter(4, SQL_C_SLONG, SQL_INTEGER, 0, &m_X, 0, &cbLong);
	handler.BindParameter(5, SQL_C_SLONG, SQL_INTEGER, 0, &m_Y, 0, &cbLong);
	ATTACKER attacker(0, 0, 0, 0, 0);
	int isKiller = 0;
	handler.BindParameter(6, SQL_C_SLONG, SQL_INTEGER, 0, &attacker.type, 0, &cbLong);
	handler.BindParameter(7, SQL_C_SLONG, SQL_INTEGER, 0, &attacker.AID, 0, &cbLong);
	handler.BindParameter(8, SQL_C_SLONG, SQL_INTEGER, 0, &attacker.GID, 0, &cbLong);
	handler.BindParameter(9, SQL_C_SLONG, SQL_INTEGER, 0, &attacker.damage, 0, &cbLong);
	handler.BindParameter(10, SQL_C_SLONG, SQL_INTEGER, 0, &isKiller, 0, &cbLong);
	handler.BindParameter(11, SQL_C_SLONG, SQL_INTEGER, 0, &key, 0, &cbLong);

	for (std::vector<ATTACKER>::iterator iter = m_Attackers.begin(); iter != m_Attackers.end(); ++iter)
	{
		attacker = *iter;
		isKiller = attacker.isKiller;
		SQLRETURN ret = handler.ExecDirect("{call usp_bossmobhunting_insert_2(?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)}");
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			handler.OutputErrorString(ADL_SOURCE("CBOSSMOBhuntingLogDB.cpp"), 78, NULL);
			return RESULT_FAIL;
		}
	}
	return RESULT_OK;
}

// --- changed materials ---

// OFFSET: 0x00409BC1
// FUNCTION: fn_00446
void CChangeMaterialLogDB::Init()
{
	SecureZeroMemory(&m_Record, sizeof(m_Record));
}

// OFFSET: 0x00409AEB
// FUNCTION: fn_00445
bool CChangeMaterialLogDB::SetChangeMaterialLog(int in_Action, CPC* in_pc, IVItItem* in_item, int in_Count)
{
	if (in_pc == NULL)
		return false;
	if (in_pc->GetMapRes() == NULL)
		return false;

	m_Key = static_cast<int>(time(NULL));
	m_Record.m_Action = in_Action;
	m_Record.m_ZSID = g_serverInfo.GetLocalServerID();
	m_Record.m_GID = in_pc->GetCharacterID();
	strncpy_s(m_Record.m_MapName, sizeof(m_Record.m_MapName), in_pc->GetMapRes()->GetName(), _TRUNCATE);
	in_pc->GetParameterValue(VAR_CURXPOS, m_Record.m_X);
	in_pc->GetParameterValue(VAR_CURYPOS, m_Record.m_Y);
	if (in_item != NULL)
	{
		m_Record.m_ITID = in_item->GetID();
		m_Record.m_Count = in_Count;
		m_Record.m_Slot1 = in_item->m_slotInfo.info[0];
		m_Record.m_Slot2 = in_item->m_slotInfo.info[1];
		m_Record.m_Slot3 = in_item->m_slotInfo.info[2];
		m_Record.m_Slot4 = in_item->m_slotInfo.info[3];
		m_Record.m_RefiningLevel = in_item->GetType() == INVENTORYITEMTYPE_EQUIPITEM
			? static_cast<IVItEquipItem*>(in_item)->GetRefiningLevel() : 0;
		m_Record.m_SerialNum = in_item->m_unique_identity_number;
	}
	return true;
}

// OFFSET: 0x00409BD1
// FUNCTION: fn_00447
int CChangeMaterialLogDB::Operate(N3ODBCCtrl& in_ODBCCtrl)
{
	N3ODBCHandler handler(in_ODBCCtrl);
	if (!handler.isOK())
		return RESULT_FAIL;

	int key = m_Key;
	SQLINTEGER cbString = SQL_NTS;
	handler.BindParameter(1, SQL_C_LONG, SQL_INTEGER, 0, &m_Record.m_Action, 0, NULL);
	handler.BindParameter(2, SQL_C_LONG, SQL_INTEGER, 0, &m_Record.m_ZSID, 0, NULL);
	handler.BindParameter(3, SQL_C_LONG, SQL_INTEGER, 0, &m_Record.m_GID, 0, NULL);
	handler.BindParameter(4, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_Record.m_MapName)), m_Record.m_MapName, 0,
		&cbString);
	handler.BindParameter(5, SQL_C_LONG, SQL_INTEGER, 0, &m_Record.m_X, 0, NULL);
	handler.BindParameter(6, SQL_C_LONG, SQL_INTEGER, 0, &m_Record.m_Y, 0, NULL);
	handler.BindParameter(7, SQL_C_LONG, SQL_INTEGER, 0, &m_Record.m_ITID, 0, NULL);
	handler.BindParameter(8, SQL_C_LONG, SQL_INTEGER, 0, &m_Record.m_Count, 0, NULL);
	handler.BindParameter(9, SQL_C_LONG, SQL_INTEGER, 0, &m_Record.m_Slot1, 0, NULL);
	handler.BindParameter(10, SQL_C_LONG, SQL_INTEGER, 0, &m_Record.m_Slot2, 0, NULL);
	handler.BindParameter(11, SQL_C_LONG, SQL_INTEGER, 0, &m_Record.m_Slot3, 0, NULL);
	handler.BindParameter(12, SQL_C_LONG, SQL_INTEGER, 0, &m_Record.m_Slot4, 0, NULL);
	handler.BindParameter(13, SQL_C_LONG, SQL_INTEGER, 0, &m_Record.m_RefiningLevel, 0, NULL);
	handler.BindParameter(14, SQL_C_SBIGINT, SQL_BIGINT, 0, &m_Record.m_SerialNum, 0, NULL);
	handler.BindParameter(15, SQL_C_LONG, SQL_INTEGER, 0, &key, 0, NULL);

	SQLRETURN ret = handler.ExecDirect("{ call usp_addchangemateriallog_2( ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		handler.OutputErrorString(ADL_SOURCE("CChangeMaterialLogDB.cpp"), 104, NULL);
		return RESULT_FAIL;
	}
	return RESULT_OK;
}

// --- composed cards ---

// OFFSET: 0x00409EAA
// FUNCTION: fn_00450
void CCompositionLogDB::SetCompositionLog(CPC* in_pc, unsigned long in_CardID, unsigned long in_Slot1,
	unsigned long in_Slot2, unsigned long in_Slot3, unsigned long in_Slot4, unsigned long in_EquipItem, __int64 in_SerialNum)
{
	m_Key = static_cast<int>(time(NULL));
	if (in_pc != NULL)
	{
		m_Record.m_AID = in_pc->m_characterInfo.accountID;
		m_Record.m_GID = in_pc->m_characterInfo.characterID;
		in_pc->GetParameterValue(VAR_CURXPOS, m_Record.m_X);
		in_pc->GetParameterValue(VAR_CURYPOS, m_Record.m_Y);
		_snprintf_s(m_Record.m_AccountName, sizeof(m_Record.m_AccountName), _TRUNCATE, "%s", in_pc->m_characterInfo.accountName);
		_snprintf_s(m_Record.m_CharacterName, sizeof(m_Record.m_CharacterName), _TRUNCATE, "%s",
			in_pc->m_characterInfo.characterName);
		_snprintf_s(m_Record.m_MapName, sizeof(m_Record.m_MapName), _TRUNCATE, "%s", in_pc->m_characterInfo.mapName);
	}
	m_Record.m_CardID = in_CardID;
	m_Record.m_Slot1 = in_Slot1;
	m_Record.m_Slot2 = in_Slot2;
	m_Record.m_Slot3 = in_Slot3;
	m_Record.m_Slot4 = in_Slot4;
	m_Record.m_EquipItem = in_EquipItem;
	m_Record.m_SerialNum = in_SerialNum;
}

// OFFSET: 0x00409F98
// FUNCTION: fn_00452
int CCompositionLogDB::Operate(N3ODBCCtrl& in_ODBCCtrl)
{
	N3ODBCHandler handler(in_ODBCCtrl);
	if (!handler.isOK())
		return RESULT_FAIL;

	int key = m_Key;
	SQLINTEGER cbString = SQL_NTS;
	handler.BindParameter(1, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_AID, 0, NULL);
	handler.BindParameter(2, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_Record.m_AccountName)), m_Record.m_AccountName,
		0, &cbString);
	handler.BindParameter(3, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_GID, 0, NULL);
	handler.BindParameter(4, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_Record.m_CharacterName)),
		m_Record.m_CharacterName, 0, &cbString);
	handler.BindParameter(5, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_Record.m_MapName)), m_Record.m_MapName, 0,
		&cbString);
	handler.BindParameter(6, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_X, 0, NULL);
	handler.BindParameter(7, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_Y, 0, NULL);
	handler.BindParameter(8, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_CardID, 0, NULL);
	handler.BindParameter(9, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_Slot1, 0, NULL);
	handler.BindParameter(10, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_Slot2, 0, NULL);
	handler.BindParameter(11, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_Slot3, 0, NULL);
	handler.BindParameter(12, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_Slot4, 0, NULL);
	handler.BindParameter(13, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_EquipItem, 0, NULL);
	handler.BindParameter(14, SQL_C_SBIGINT, SQL_BIGINT, 0, &m_Record.m_SerialNum, 0, NULL);
	handler.BindParameter(15, SQL_C_SLONG, SQL_INTEGER, 0, &key, 0, NULL);

	SQLRETURN ret = handler.ExecDirect("{ call AddCompositionLog_2( ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ? )}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		handler.OutputErrorString(ADL_SOURCE("CCompositionLogDB.cpp"), 0x82, NULL);
		return RESULT_FAIL;
	}
	return RESULT_OK;
}

// --- homunculi ---

static const char* s_homunDescribe[] = { "CREATED", "DELETED", "DISAPPEARED", "MUTATION", "SELF_FEEDING_ON",
	"SELF_FEEDING_OFF" };  // 0x80fd78
static int s_homunDescribeCount = 6;

// OFFSET: 0x0040A2C6
// FUNCTION: fn_00455
void CHomunLogDB::SetHomunLog(CNpcHomun* in_homun, HOMUN_DBINFO* in_info, short in_Type)
{
	memset(m_Record.m_AccountName, 0, 24);
	memset(m_Record.m_MapName, 0, 16);
	m_Key = static_cast<int>(time(NULL));
	if (in_Type >= 0 && in_Type < s_homunDescribeCount)
		strcpy(m_Record.m_Describe, s_homunDescribe[in_Type]);
	CPC* owner = in_homun->GetOwner();
	if (owner != NULL)
	{
		strcpy(m_Record.m_AccountName, owner->m_characterInfo.accountName);
		m_Record.m_AID = owner->GetAccountID();
		m_Record.m_GID = owner->GetCharacterID();
	}
	strcpy(m_Record.m_CharacterName, in_info->name);
	m_Record.m_Fullness = in_info->fullness;
	m_Record.m_Relation = (int)(in_info->relation * AEGIS_F7(100.0));
	m_Record.m_Job = in_info->job;
	m_Record.m_Level = in_info->clevel;
	m_Record.m_HP = in_info->hp;
	m_Record.m_SP = in_info->sp;
	m_Record.m_MaxHP = in_info->maxhp;
	m_Record.m_MaxSP = in_info->maxsp;
	if (in_homun->GetMapRes() != NULL)
		strcpy(m_Record.m_MapName, in_homun->GetMapRes()->GetName());
	in_homun->GetParameterValue(VAR_CURXPOS, m_Record.m_X);
	in_homun->GetParameterValue(VAR_CURYPOS, m_Record.m_Y);
	m_Record.m_Str = in_info->Str;
	m_Record.m_Agi = in_info->Agi;
	m_Record.m_Vit = in_info->Vit;
	m_Record.m_Int = in_info->Int;
	m_Record.m_Dex = in_info->Dex;
	m_Record.m_Luk = in_info->Luk;
	m_Record.m_SKPoint = in_info->SKPoint;
}

// OFFSET: 0x0040A43D
// FUNCTION: fn_00456
void CHomunLogDB::SetHomunLog(CPC* in_owner, HOMUN_DBINFO in_info, short in_Type)
{
	if (in_owner == NULL)
		return;
	SecureZeroMemory(&m_Record, sizeof(m_Record));
	m_Key = static_cast<int>(time(NULL));
	if (in_Type >= 0 && in_Type < s_homunDescribeCount)
		strncpy_s(m_Record.m_Describe, sizeof(m_Record.m_Describe), s_homunDescribe[in_Type], _TRUNCATE);
	strncpy_s(m_Record.m_AccountName, sizeof(m_Record.m_AccountName), in_owner->m_characterInfo.accountName, _TRUNCATE);
	m_Record.m_AID = in_owner->GetAccountID();
	m_Record.m_GID = in_owner->GetCharacterID();
	strncpy_s(m_Record.m_CharacterName, sizeof(m_Record.m_CharacterName), in_info.name, _TRUNCATE);
	m_Record.m_Fullness = in_info.fullness;
	m_Record.m_Relation = (int)(in_info.relation * 100.0f);
	m_Record.m_Job = in_info.job;
	m_Record.m_Level = in_info.clevel;
	m_Record.m_HP = in_info.hp;
	m_Record.m_SP = in_info.sp;
	m_Record.m_MaxHP = in_info.maxhp;
	m_Record.m_MaxSP = in_info.maxsp;
	strncpy_s(m_Record.m_MapName, sizeof(m_Record.m_MapName), in_owner->GetMapName(), _TRUNCATE);
	m_Record.m_Str = in_info.Str;
	m_Record.m_Agi = in_info.Agi;
	m_Record.m_Vit = in_info.Vit;
	m_Record.m_Int = in_info.Int;
	m_Record.m_Dex = in_info.Dex;
	m_Record.m_Luk = in_info.Luk;
	m_Record.m_SKPoint = in_info.SKPoint;
}

void CHomunLog::AddHomunLog(CNpcHomun* homun, HOMUN_DBINFO* info, short type)
{
	CLogWork<CHomunLogDB> work("CHomunLogDB");
	if (work.get() == NULL)
		return;
	work->SetHomunLog(homun, info, type);
	CAdvancedDBLogMgr::GetObj()->Request(work.m_Work);
}

void CRefiningLog::AddRefiningLog(CPC* pPC, unsigned char bySuccess, unsigned long dwItemID, unsigned long dwItemLevel,
	__int64 dwItemSerialcode)
{
	CLogWork<CRefiningLogDB> work("CRefiningLogDB");
	if (work.get() == NULL)
		return;
	work->SetRefiningLog(pPC, bySuccess, dwItemID, dwItemLevel, dwItemSerialcode , 0);
	CAdvancedDBLogMgr::GetObj()->Request(work.m_Work);
}

void CStatusLog::AddStatusLog(CCharacter* pc, unsigned long str, unsigned long agi, unsigned long vit, unsigned long intel,
	unsigned long dex, unsigned long luk, unsigned long jobPoint)
{
	CLogWork<CStatusLogDB> work("CStatusLogDB");
	if (work.get() == NULL)
		return;
	work->SetStatusLog(pc, str, agi, vit, intel, dex, luk, jobPoint);
	CAdvancedDBLogMgr::GetObj()->Request(work.m_Work);
}

void CPetLog::AddPetLog(const unsigned long in_GID, const PET_PROPERTY in_petProperty, const char* in_mapName,
	const int in_logType)
{
	CLogWork<CPetLogDB> work("CPetLogDB");
	if (work.get() == NULL)
		return;
	work->SetPetLog(in_GID, in_petProperty, in_mapName, in_logType);
	CAdvancedDBLogMgr::GetObj()->Request(work.m_Work);
}

void CChangeMaterialLog::Add(int action, CPC* pc, IVItItem* item, int count)
{
	CLogWork<CChangeMaterialLogDB> work("CChangeMaterialLogDB");
	if (work.get() != NULL && work->SetChangeMaterialLog(action, pc, item, count))
		CAdvancedDBLogMgr::GetObj()->Request(work.m_Work);
}

// OFFSET: 0x0040A5CD
// FUNCTION: fn_00458
int CHomunLogDB::Operate(N3ODBCCtrl& in_ODBCCtrl)
{
	N3ODBCHandler handler(in_ODBCCtrl);
	if (!handler.isOK())
		return RESULT_FAIL;

	SQLINTEGER cbString = SQL_NTS;
	handler.BindParameter(1, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_Record.m_Describe)), m_Record.m_Describe, 0,
		&cbString);
	handler.BindParameter(2, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_AID, 0, NULL);
	handler.BindParameter(3, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_GID, 0, NULL);
	handler.BindParameter(4, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_Record.m_CharacterName)),
		m_Record.m_CharacterName, 0, &cbString);
	handler.BindParameter(5, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_Fullness, 0, NULL);
	handler.BindParameter(6, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_Relation, 0, NULL);
	handler.BindParameter(7, SQL_C_SLONG, SQL_SMALLINT, 0, &m_Record.m_Job, 0, NULL);
	handler.BindParameter(8, SQL_C_SLONG, SQL_SMALLINT, 0, &m_Record.m_Level, 0, NULL);
	handler.BindParameter(9, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_HP, 0, NULL);
	handler.BindParameter(10, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_MaxHP, 0, NULL);
	handler.BindParameter(11, SQL_C_SLONG, SQL_SMALLINT, 0, &m_Record.m_SP, 0, NULL);
	handler.BindParameter(12, SQL_C_SLONG, SQL_SMALLINT, 0, &m_Record.m_MaxSP, 0, NULL);
	handler.BindParameter(13, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_Record.m_MapName)), m_Record.m_MapName, 0,
		&cbString);
	handler.BindParameter(14, SQL_C_SLONG, SQL_SMALLINT, 0, &m_Record.m_X, 0, NULL);
	handler.BindParameter(15, SQL_C_SLONG, SQL_SMALLINT, 0, &m_Record.m_Y, 0, NULL);
	handler.BindParameter(16, SQL_C_SLONG, SQL_SMALLINT, 0, &m_Record.m_Str, 0, NULL);
	handler.BindParameter(17, SQL_C_SLONG, SQL_SMALLINT, 0, &m_Record.m_Agi, 0, NULL);
	handler.BindParameter(18, SQL_C_SLONG, SQL_SMALLINT, 0, &m_Record.m_Vit, 0, NULL);
	handler.BindParameter(19, SQL_C_SLONG, SQL_SMALLINT, 0, &m_Record.m_Int, 0, NULL);
	handler.BindParameter(20, SQL_C_SLONG, SQL_SMALLINT, 0, &m_Record.m_Dex, 0, NULL);
	handler.BindParameter(21, SQL_C_SLONG, SQL_SMALLINT, 0, &m_Record.m_Luk, 0, NULL);
	handler.BindParameter(22, SQL_C_SLONG, SQL_SMALLINT, 0, &m_Record.m_SKPoint, 0, NULL);
	int key = m_Key;
	handler.BindParameter(23, SQL_C_SLONG, SQL_INTEGER, 0, &key, 0, NULL);

	SQLRETURN ret = handler.ExecDirect("{call usp_add_homun_log_2( ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ? )}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		handler.OutputErrorString(ADL_SOURCE("CHomunLogDB.cpp"), 247, NULL);
		return RESULT_FAIL;
	}
	return RESULT_OK;
}

// --- items ---

// the 2013 one, and for a player its job and level
// OFFSET: 0x0040B093
// FUNCTION: fn_00468
void ItemLog_SetUserInfo(SITEMLOG_USERINFO* out_pUserInfo, CCharacter* in_cpCharacter)
{
	if (in_cpCharacter->GetType() == PC_TYPE)
	{
		CPC* pc = static_cast<CPC*>(in_cpCharacter);
		out_pUserInfo->m_nAccountID = pc->m_characterInfo.accountID;
		out_pUserInfo->m_dwCharID = pc->m_characterInfo.characterID;
		strncpy_s(out_pUserInfo->m_szAccount, sizeof(out_pUserInfo->m_szAccount), pc->m_characterInfo.accountName, _TRUNCATE);
		strncpy_s(out_pUserInfo->m_szCharName, sizeof(out_pUserInfo->m_szCharName), pc->m_characterInfo.characterName, _TRUNCATE);
		out_pUserInfo->m_nJob = pc->m_characterInfo.job;
		out_pUserInfo->m_nLevel = pc->m_characterInfo.clevel;
	}
	else
	{
		CNPC* npc = static_cast<CNPC*>(in_cpCharacter);
		strncpy_s(out_pUserInfo->m_szCharName, sizeof(out_pUserInfo->m_szCharName), npc->m_characterInfo.accountName, _TRUNCATE);
	}
}

// OFFSET: 0x0040B322
// FUNCTION: fn_00470
void CItemLogDB::Init()
{
	SecureZeroMemory(&m_Log, sizeof(m_Log));
	m_Data1.clear();
	m_Data2 = 0;
}

// OFFSET: 0x0040ACCD
// FUNCTION: fn_00465
void CItemLogDB::SetMoneyLog(int in_Type, CPC* in_src, CCharacter* in_des, int in_par1, int in_par2,
	unsigned long in_AuctionID, const __int64 in_Identity)
{
	static int nServerID = g_serverInfo.GetLocalServerID();
	m_Key = static_cast<int>(time(NULL));
	m_Log.m_nServerID = nServerID;
	m_Log.m_Identity = in_Identity;
	m_Log.m_ActionType = in_Type;
	in_src->GetParameterValue(VAR_CURXPOS, m_Log.m_nEventPosX);
	in_src->GetParameterValue(VAR_CURYPOS, m_Log.m_nEventPosY);
	ItemLog_SetUserInfo(&m_Log.m_srcUserInfo, in_src);
	if (in_des != NULL)
		ItemLog_SetUserInfo(&m_Log.m_desUserInfo, in_des);
	m_Log.m_nVersion = 2;
	strcpy(m_Log.m_szIP, inet_ntoa(*reinterpret_cast<in_addr*>(&in_src->m_ip)));
	m_Log.m_dwPrice = in_par1;
	m_Log.m_dwItemCount = in_par2;
	m_Log.m_dwAuctionID = in_AuctionID;
	strncpy_s(m_Log.m_szMapName, sizeof(m_Log.m_szMapName), in_src->m_characterInfo.mapName, _TRUNCATE);
	in_src->GetParameterValue(VAR_MONEY, (int&)m_Log.m_dwRemainZeny);
	if (in_des != NULL)
		in_des->GetParameterValue(VAR_MONEY, (int&)m_Log.m_dwDestRemainZeny);
	else
		m_Log.m_dwDestRemainZeny = 0xffffffff;
}

void CItemLogDB::SetMailAuctionLog(unsigned long in_AuctionID, int in_Type, unsigned long in_srcAID, unsigned long in_srcGID,
	const char* in_srcCharName, unsigned long in_desAID, unsigned long in_desGID, const char* in_desCharName,
	CommonItemInfo* in_item, int in_Money)
{
	m_Key = static_cast<int>(time(NULL));
	static int nServerID = g_serverInfo.GetLocalServerID();
	m_Log.m_nServerID = nServerID;
	m_Log.m_ActionType = in_Type;
	m_Log.m_srcUserInfo.m_nAccountID = in_srcAID;
	m_Log.m_srcUserInfo.m_dwCharID = in_srcGID;
	m_Log.m_nEventPosX = 0;
	m_Log.m_nEventPosY = 0;
	strcpy(m_Log.m_srcUserInfo.m_szCharName, in_srcCharName);
	strcpy_s(m_Log.m_srcUserInfo.m_szAccount, sizeof(m_Log.m_srcUserInfo.m_szAccount), "Unknown");
	m_Log.m_desUserInfo.m_nAccountID = in_desAID;
	m_Log.m_desUserInfo.m_dwCharID = in_desGID;
	strcpy(m_Log.m_desUserInfo.m_szCharName, in_desCharName);
	strcpy_s(m_Log.m_desUserInfo.m_szAccount, sizeof(m_Log.m_desUserInfo.m_szAccount), "Unknown");
	m_Log.m_nVersion = 2;
	in_addr ip;
	ip.s_addr = 0;
	strcpy(m_Log.m_szIP, inet_ntoa(ip));

	CITP* itp = g_itpMgr.GetITP(in_item->ITID);
	if (itp != NULL)
	{
		if (in_item->ServerItemType == INVENTORYITEMTYPE_EQUIPITEM)
		{
			m_Log.m_dwItemSerialcode = (unsigned long)in_item->UniqueSerialNum;
			m_Log.m_equipSlotInfo = in_item->slot;
			m_Log.m_nRefingLevel = in_item->refiningLevel;
		}
		m_Log.m_dwITID = in_item->ITID;
		m_Log.m_dwPrice = in_Money;
		m_Log.m_dwItemCount = in_item->count;
		strncpy_s(m_Log.m_szItemName, sizeof(m_Log.m_szItemName), itp->m_name, _TRUNCATE);
		strcpy_s(m_Log.m_szMapName, sizeof(m_Log.m_szMapName), "");
		m_Log.m_NP_bCashItem = itp->IsCashItem();
		m_Log.m_NP_ItemSerialNum = in_item->UniqueSerialNum;
		m_Log.m_NP_ItemHireExpireDate = in_item->HireExpireDate;
	}
	else
	{
		m_Log.m_dwITID = 0;
		m_Log.m_dwItemCount = 0;
		m_Log.m_dwPrice = in_Money;
		strcpy_s(m_Log.m_szItemName, sizeof(m_Log.m_szItemName), "");
		strcpy_s(m_Log.m_szMapName, sizeof(m_Log.m_szMapName), "");
		m_Log.m_NP_ItemSerialNum = 0;
		m_Log.m_NP_ItemHireExpireDate = 0;
	}
	m_Log.m_dwAuctionID = in_AuctionID;
}

bool CItemLogDB::SetMailSendLog(unsigned long in_MailID, int in_Type, CPC* in_src, unsigned long in_desAID,
	unsigned long in_desGID, const char* in_desCharName, CommonItemInfo* in_item, int in_Money)
{
	if (0 == in_item->ITID && 0 == in_Money)
		return false;

	m_Key = static_cast<int>(time(NULL));
	static int nServerID = g_serverInfo.GetLocalServerID();
	m_Log.m_nServerID = nServerID;
	m_Log.m_ActionType = in_Type;
	in_src->GetParameterValue(VAR_CURXPOS, m_Log.m_nEventPosX);
	in_src->GetParameterValue(VAR_CURYPOS, m_Log.m_nEventPosY);
	ItemLog_SetUserInfo(&m_Log.m_srcUserInfo, in_src);
	m_Log.m_desUserInfo.m_nAccountID = in_desAID;
	m_Log.m_desUserInfo.m_dwCharID = in_desGID;
	strncpy_s(m_Log.m_desUserInfo.m_szCharName, sizeof(m_Log.m_desUserInfo.m_szCharName), in_desCharName, _TRUNCATE);
	strcpy_s(m_Log.m_desUserInfo.m_szAccount, sizeof(m_Log.m_desUserInfo.m_szAccount), "Unknown");
	m_Log.m_nVersion = 2;
	strcpy(m_Log.m_szIP, inet_ntoa(*reinterpret_cast<in_addr*>(&in_src->m_ip)));

	CITP* itp = g_itpMgr.GetITP(in_item->ITID);
	if (itp != NULL)
	{
		if (in_item->ServerItemType == INVENTORYITEMTYPE_EQUIPITEM)
		{
			m_Log.m_dwItemSerialcode = (unsigned long)in_item->UniqueSerialNum;
			m_Log.m_equipSlotInfo = in_item->slot;
			m_Log.m_nRefingLevel = in_item->refiningLevel;
		}
		m_Log.m_dwITID = in_item->ITID;
		m_Log.m_dwPrice = in_Money;
		m_Log.m_dwItemCount = in_item->count;
		strncpy_s(m_Log.m_szItemName, sizeof(m_Log.m_szItemName), itp->m_name, _TRUNCATE);
		strcpy_s(m_Log.m_szMapName, sizeof(m_Log.m_szMapName), "");
		m_Log.m_NP_bCashItem = itp->IsCashItem();
		m_Log.m_NP_ItemSerialNum = in_item->UniqueSerialNum;
		m_Log.m_NP_ItemHireExpireDate = in_item->HireExpireDate;
	}
	else
	{
		m_Log.m_dwITID = 0;
		m_Log.m_dwItemCount = 0;
		m_Log.m_dwPrice = in_Money;
		strcpy_s(m_Log.m_szItemName, sizeof(m_Log.m_szItemName), "");
		strcpy_s(m_Log.m_szMapName, sizeof(m_Log.m_szMapName), "");
		m_Log.m_NP_ItemSerialNum = 0;
		m_Log.m_NP_ItemHireExpireDate = 0;
	}
	strncpy_s(m_Log.m_szMapName, sizeof(m_Log.m_szMapName), in_src->m_characterInfo.mapName, _TRUNCATE);
	m_Log.m_dwAuctionID = in_MailID;
	return true;
}

void CItemLogDB::SetMailReceiveLog(CPC* in_des, unsigned long in_srcAID, unsigned long in_srcGID,
	const char* in_srcCharName, CommonItemInfo* in_item, int in_Money)
{
	m_Key = static_cast<int>(time(NULL));
	static int nServerID = g_serverInfo.GetLocalServerID();
	m_Log.m_nServerID = nServerID;
	m_Log.m_ActionType = ITEMLOG_MAIL_RECEIVE;
	in_des->GetParameterValue(VAR_CURXPOS, m_Log.m_nEventPosX);
	in_des->GetParameterValue(VAR_CURYPOS, m_Log.m_nEventPosY);
	ItemLog_SetUserInfo(&m_Log.m_srcUserInfo, in_des);
	m_Log.m_desUserInfo.m_nAccountID = in_srcAID;
	m_Log.m_desUserInfo.m_dwCharID = in_srcGID;
	strncpy_s(m_Log.m_desUserInfo.m_szCharName, sizeof(m_Log.m_desUserInfo.m_szCharName), in_srcCharName, _TRUNCATE);
	strcpy_s(m_Log.m_desUserInfo.m_szAccount, sizeof(m_Log.m_desUserInfo.m_szAccount), "Unknown");
	m_Log.m_nVersion = 2;
	strcpy(m_Log.m_szIP, inet_ntoa(*reinterpret_cast<in_addr*>(&in_des->m_ip)));

	CITP* itp = g_itpMgr.GetITP(in_item->ITID);
	if (itp != NULL)
	{
		if (in_item->ServerItemType == INVENTORYITEMTYPE_EQUIPITEM)
		{
			m_Log.m_dwItemSerialcode = (unsigned long)in_item->UniqueSerialNum;
			m_Log.m_equipSlotInfo = in_item->slot;
			m_Log.m_nRefingLevel = in_item->refiningLevel;
		}
		m_Log.m_dwITID = itp->m_ITID;
		m_Log.m_dwPrice = in_Money;
		m_Log.m_dwItemCount = in_item->count;
		strncpy_s(m_Log.m_szItemName, sizeof(m_Log.m_szItemName), itp->m_name, _TRUNCATE);
		m_Log.m_NP_bCashItem = itp->IsCashItem();
		m_Log.m_NP_ItemSerialNum = in_item->UniqueSerialNum;
		m_Log.m_NP_ItemHireExpireDate = in_item->HireExpireDate;
	}
	else
	{
		m_Log.m_dwITID = 0;
		m_Log.m_dwItemCount = 0;
		m_Log.m_dwPrice = in_Money;
		strcpy_s(m_Log.m_szItemName, sizeof(m_Log.m_szItemName), "");
		m_Log.m_NP_ItemSerialNum = 0;
		m_Log.m_NP_ItemHireExpireDate = 0;
	}
	strncpy_s(m_Log.m_szMapName, sizeof(m_Log.m_szMapName), in_des->m_characterInfo.mapName, _TRUNCATE);
}

namespace
{
enum { CHECK_NONE = 0, CHECK_ITEM = 1, CHECK_MONEY = 2 };  // names ours

inline int CheckItemLog(int in_Type, IVItItem* in_item, int in_par1)
{
	const ITEMID ITID = in_item != NULL ? in_item->GetID() : 0;
	if (0 == ITID)
	{
		if (in_par1 < CGVar::GetObj()->GetMIN_ZENY_ITEMLOG_EXECEXCHANGEITEM())
			return CHECK_NONE;
		return CHECK_MONEY;
	}
	if (0 < ITID)
	{
		if (g_importantItem.IsImportantItem(ITID) || in_Type == ITEMLOG_PURCHASEITEMFROMMCSTORE
			|| in_Type == ITEMLOG_TRADE_ITEM_BUYING_STORE
			|| in_par1 >= CGVar::GetObj()->GetMIN_ZENY_ITEMLOG_EXECEXCHANGEITEM())
			return CHECK_ITEM;
	}
	return CHECK_NONE;
}
}

namespace
{
enum { LOGKIND_NONE = 0, LOGKIND_ITEM = 1, LOGKIND_MONEY = 2 };

class CItemLogKind  // name ours; an object without members in the target too
{
public:
	int operator()(const int in_ITID, const int in_Zeny, const int in_Type) const;
};

// 0x40a9df: is the item, or without one the money, worth a record
int CItemLogKind::operator()(const int in_ITID, const int in_Zeny, const int in_Type) const
{
	if (in_Type == ITEMLOG_MAIL_SEND)
	{
		if (in_ITID > 0)
			return LOGKIND_ITEM;
		return LOGKIND_MONEY;
	}
	if (in_ITID == 0)
	{
		if (in_Zeny >= CGVar::GetObj()->GetMIN_ZENY_ITEMLOG_EXECEXCHANGEITEM() || in_Type == 0x44
			|| in_Type == ITEMLOG_MAIL_RECEIVE || in_Type == 0x4c || in_Type == ITEMLOG_STORE_TAX)
			return LOGKIND_MONEY;
		return LOGKIND_NONE;
	}
	if (in_ITID > 0)
	{
	g_itpMgr.GetITP(in_ITID);  // the answer isn't looked at
	if (g_importantItem.IsImportantItem(in_ITID) || in_Type == ITEMLOG_PURCHASEITEMFROMMCSTORE
		|| in_Type == ITEMLOG_TRADE_ITEM_BUYING_STORE || in_Type == ITEMLOG_ASSISTANT_VENDING
		|| in_Type == ITEMLOG_ASSISTANT_BUYING || in_Type == ITEMLOG_STORE_TAX || in_Type == ITEMLOG_MAIL_RECEIVE
		|| in_Type == 0x3a || in_Type == 0x3b || in_Type == 0x3f || in_Type == 0x40
		|| in_Zeny >= CGVar::GetObj()->GetMIN_ZENY_ITEMLOG_EXECEXCHANGEITEM() || in_Type == 0x4e || in_Type == 0x53)
		return LOGKIND_ITEM;
	}
	return LOGKIND_NONE;
}
}

// OFFSET: 0x0040AC09
// FUNCTION: fn_00464
bool CItemLogDB::SetItemLog(int in_Type, CPC* in_src, CCharacter* in_des, IVItItem* in_item, int in_par1, int in_par2,
	unsigned long in_AuctionID, const __int64 in_Identity, std::string in_Data1, __int64 in_Data2)  // 0x40ac09
{
	bool result = false;
	m_Data1 = in_Data1;
	m_Data2 = in_Data2;
	const CItemLogKind kind;
	switch (kind(in_item != NULL ? in_item->GetID() : 0, in_par1, in_Type))
	{
	case LOGKIND_NONE:
		result = false;
		break;
	case LOGKIND_ITEM:
		result = this->SetItem(in_Type, in_src, in_des, in_item, in_par1, in_par2, in_AuctionID, in_Identity);
		break;
	case LOGKIND_MONEY:
		this->SetMoneyLog(in_Type, in_src, in_des, in_par1, in_par2, 0, in_Identity);
		result = true;
		break;
	}
	return result;
}

// OFFSET: 0x0040AE26
// FUNCTION: fn_00466
bool CItemLogDB::SetStoreAssistantLog(int in_Type, CPC* in_pPC, unsigned long in_EmployerAID, unsigned long in_EmployerGID,
	const char* in_EmployerName, IVItItem* in_pItem, int in_Count, int in_Zeny)
{
	static int nServerID = g_serverInfo.GetLocalServerID();
	const CItemLogKind kind;
	const int result = kind(in_pItem != NULL ? in_pItem->GetID() : 0, in_Zeny, in_Type);
	if (result != LOGKIND_MONEY && result != LOGKIND_ITEM)
		return false;
	if (in_pPC == NULL)
		return false;
	m_Key = static_cast<int>(time(NULL));
	m_Log.m_nServerID = nServerID;
	m_Log.m_Identity = 0;
	m_Log.m_ActionType = in_Type;
	in_pPC->GetParameterValue(VAR_CURXPOS, m_Log.m_nEventPosX);
	in_pPC->GetParameterValue(VAR_CURYPOS, m_Log.m_nEventPosY);
	ItemLog_SetUserInfo(&m_Log.m_srcUserInfo, in_pPC);
	strncpy_s(m_Log.m_szMapName, sizeof(m_Log.m_szMapName), in_pPC->m_characterInfo.mapName, _TRUNCATE);
	m_Log.m_desUserInfo.m_nJob = 0;
	m_Log.m_desUserInfo.m_nLevel = 0;
	m_Log.m_desUserInfo.m_nAccountID = in_EmployerAID;
	m_Log.m_desUserInfo.m_dwCharID = in_EmployerGID;
	strncpy_s(m_Log.m_desUserInfo.m_szCharName, sizeof(m_Log.m_desUserInfo.m_szCharName), in_EmployerName, _TRUNCATE);
	m_Log.m_nVersion = 2;
	strcpy(m_Log.m_szIP, inet_ntoa(*reinterpret_cast<in_addr*>(&in_pPC->m_ip)));
	m_Log.m_dwPrice = in_Zeny;
	in_pPC->GetParameterValue(VAR_MONEY, (int&)m_Log.m_dwRemainZeny);
	m_Log.m_dwDestRemainZeny = 0;
	if (in_pItem != NULL)
	{
		CITP* const itp = g_itpMgr.GetITP(in_pItem->GetID());
		if (itp == NULL)
			return false;
		if (in_pItem->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
		{
			m_Log.m_dwItemSerialcode = (unsigned long)in_pItem->m_unique_identity_number;
			m_Log.m_equipSlotInfo = in_pItem->m_slotInfo;
			m_Log.m_nRefingLevel = static_cast<IVItEquipItem*>(in_pItem)->GetRefiningLevel();
			reinterpret_cast<ITEM_RANDOM_OPTIONS&>(m_Log.m_RandomOption) = reinterpret_cast<const ITEM_RANDOM_OPTIONS&>(static_cast<IVItEquipItem*>(in_pItem)->m_randomOption);
		}
		m_Log.m_dwITID = itp->m_ITID;
		m_Log.m_dwItemCount = in_Count;
		strncpy_s(m_Log.m_szItemName, sizeof(m_Log.m_szItemName), itp->m_name, _TRUNCATE);
		m_Log.m_NP_ItemSerialNum = in_pItem->m_unique_identity_number;
		m_Log.m_NP_ItemHireExpireDate = in_pItem->m_hire_expire_date;
		m_Log.m_NP_bCashItem = itp->IsCashItem();
	}
	return true;
}

// 0x40aabb: an item of which only the type is known (the private airplane's ticket); no zeny is written
// OFFSET: 0x0040AABB
// FUNCTION: fn_00463
bool CItemLogDB::SetCITPLog(int in_Type, CPC* in_src, CPC* in_des, CITP* in_pITP, int in_par1, int in_par2)
{
	const unsigned long key = (unsigned long)time(NULL);
	m_Key = static_cast<int>(key);
	static int nServerID = g_serverInfo.GetLocalServerID();
	m_Log.m_nServerID = nServerID;
	m_Log.m_ActionType = in_Type;
	in_src->GetParameterValue(VAR_CURXPOS, m_Log.m_nEventPosX);
	in_src->GetParameterValue(VAR_CURYPOS, m_Log.m_nEventPosY);
	ItemLog_SetUserInfo(&m_Log.m_srcUserInfo, in_src);
	if (in_des != NULL)
		ItemLog_SetUserInfo(&m_Log.m_desUserInfo, in_des);
	m_Log.m_nVersion = 2;
	strcpy(m_Log.m_szIP, inet_ntoa(*reinterpret_cast<in_addr*>(&in_src->m_ip)));
	if (in_pITP == NULL)
		return false;
	m_Log.m_dwITID = in_pITP->m_ITID;
	m_Log.m_dwPrice = in_par1;
	m_Log.m_dwItemCount = in_par2;
	strncpy_s(m_Log.m_szItemName, sizeof(m_Log.m_szItemName), in_pITP->m_name, _TRUNCATE);
	strncpy_s(m_Log.m_szMapName, sizeof(m_Log.m_szMapName), in_src->m_characterInfo.mapName, _TRUNCATE);
	m_Log.m_NP_bCashItem = in_pITP->IsCashItem();
	return true;
}

void CItemLog::AddCITPLog(int type, CPC* src, CPC* des, CITP* itp, int par1, int par2)
{
	CLogWork<CItemLogDB> work("CItemLogDB");
	if (work.get() != NULL && work->SetCITPLog(type, src, des, itp, par1, par2))
		CAdvancedDBLogMgr::GetObj()->Request(work.m_Work);
}

void CItemLog::AddItemLogOnMoney(int type, CPC* src, CCharacter* des, int par1, int par2, unsigned long AuctionID,
	const __int64 in_Identity)
{
	CLogWork<CItemLogDB> work("CItemLogDB");
	if (work.get() == NULL)
		return;
	work->SetMoneyLog(type, src, des, par1, par2, AuctionID, in_Identity);
	CAdvancedDBLogMgr::GetObj()->Request(work.m_Work);
}

void CItemLog::AddMailAuctionLog(unsigned long AuctionID, int type, unsigned long srcAID, unsigned long srcGID,
	char* srcCharName, unsigned long desAID, unsigned long desGID, char* desCharName, CommonItemInfo* item, int Money)
{
	CLogWork<CItemLogDB> work("CItemLogDB");
	if (work.get() == NULL)
		return;
	work->SetMailAuctionLog(AuctionID, type, srcAID, srcGID, srcCharName, desAID, desGID, desCharName, item, Money);
	CAdvancedDBLogMgr::GetObj()->Request(work.m_Work);
}

void CItemLog::AddMailSendLog(unsigned long MailID, int type, CPC* src, unsigned long desAID, unsigned long desGID,
	char* desCharName, CommonItemInfo* item, int Money)
{
	CLogWork<CItemLogDB> work("CItemLogDB");
	if (work.get() != NULL && work->SetMailSendLog(MailID, type, src, desAID, desGID, desCharName, item, Money))
		CAdvancedDBLogMgr::GetObj()->Request(work.m_Work);
}

void CItemLog::AddMailReceiveLog(int type, CPC* des, unsigned long srcAID, unsigned long srcGID, char* srcCharName,
	CommonItemInfo* item, int Money)
{
	CLogWork<CItemLogDB> work("CItemLogDB");
	if (work.get() == NULL)
		return;
	work->SetMailReceiveLog(des, srcAID, srcGID, srcCharName, item, Money);
	CAdvancedDBLogMgr::GetObj()->Request(work.m_Work);
}

// OFFSET: 0x0040B11A
// FUNCTION: fn_00469
bool CItemLogDB::SetItem(int in_Type, CPC* in_src, CCharacter* in_des, IVItItem* in_item, int in_par1, int in_par2,
	unsigned long in_AuctionID,
	const __int64 in_Identity)
{
	static int nServerID = g_serverInfo.GetLocalServerID();
	m_Key = static_cast<int>(time(NULL));
	m_Log.m_nServerID = nServerID;
	m_Log.m_Identity = in_Identity;
	m_Log.m_ActionType = in_Type;
	in_src->GetParameterValue(VAR_CURXPOS, m_Log.m_nEventPosX);
	in_src->GetParameterValue(VAR_CURYPOS, m_Log.m_nEventPosY);
	ItemLog_SetUserInfo(&m_Log.m_srcUserInfo, in_src);
	if (in_des != NULL)
		ItemLog_SetUserInfo(&m_Log.m_desUserInfo, in_des);
	m_Log.m_nVersion = 2;
	strcpy(m_Log.m_szIP, inet_ntoa(*reinterpret_cast<in_addr*>(&in_src->m_ip)));

	CITP* itp = g_itpMgr.GetITP(in_item->GetID());
	if (itp == NULL)
		return false;
	if (in_item->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
	{
		m_Log.m_dwItemSerialcode = (unsigned long)in_item->m_unique_identity_number;
		m_Log.m_equipSlotInfo = in_item->m_slotInfo;
		m_Log.m_nRefingLevel = static_cast<IVItEquipItem*>(in_item)->GetRefiningLevel();
		reinterpret_cast<ITEM_RANDOM_OPTIONS&>(m_Log.m_RandomOption) = reinterpret_cast<const ITEM_RANDOM_OPTIONS&>(static_cast<IVItEquipItem*>(in_item)->m_randomOption);
	}
	m_Log.m_dwITID = itp->m_ITID;
	m_Log.m_dwPrice = in_par1;
	m_Log.m_dwItemCount = in_par2;
	strncpy_s(m_Log.m_szItemName, sizeof(m_Log.m_szItemName), itp->m_name, _TRUNCATE);
	strncpy_s(m_Log.m_szMapName, sizeof(m_Log.m_szMapName), in_src->m_characterInfo.mapName, _TRUNCATE);
	m_Log.m_NP_ItemSerialNum = in_item->m_unique_identity_number;
	m_Log.m_NP_ItemHireExpireDate = in_item->m_hire_expire_date;
	m_Log.m_NP_bCashItem = itp->IsCashItem();
	in_src->GetParameterValue(VAR_MONEY, (int&)m_Log.m_dwRemainZeny);
	if (in_des != NULL)
		in_des->GetParameterValue(VAR_MONEY, (int&)m_Log.m_dwDestRemainZeny);
	else
		m_Log.m_dwDestRemainZeny = 0xffffffff;
	return true;
}

// OFFSET: 0x0040B356
// FUNCTION: fn_00471
int CItemLogDB::Operate(N3ODBCCtrl& in_ODBCCtrl)
{
	N3ODBCHandler handler(in_ODBCCtrl);
	if (!handler.isOK())
		return RESULT_FAIL;

	int key = m_Key;
	SQLINTEGER cbString = SQL_NTS;
	handler.BindParameter(1, SQL_C_LONG, SQL_INTEGER, 0, &m_Log.m_nVersion, 0, NULL);
	handler.BindParameter(2, SQL_C_LONG, SQL_INTEGER, 0, &m_Log.m_nServerID, 0, NULL);
	handler.BindParameter(3, SQL_C_LONG, SQL_INTEGER, 0, &m_Log.m_ActionType, 0, NULL);
	handler.BindParameter(4, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_Log.m_szIP)), m_Log.m_szIP, 0, &cbString);
	handler.BindParameter(5, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_Log.m_szMapName)), m_Log.m_szMapName, 0,
		&cbString);
	handler.BindParameter(6, SQL_C_LONG, SQL_INTEGER, 0, &m_Log.m_nEventPosX, 0, NULL);
	handler.BindParameter(7, SQL_C_LONG, SQL_INTEGER, 0, &m_Log.m_nEventPosY, 0, NULL);
	handler.BindParameter(8, SQL_C_LONG, SQL_INTEGER, 0, &m_Log.m_srcUserInfo.m_nAccountID, 0, NULL);
	handler.BindParameter(9, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_Log.m_srcUserInfo.m_szAccount)),
		m_Log.m_srcUserInfo.m_szAccount, 0, &cbString);
	handler.BindParameter(10, SQL_C_LONG, SQL_INTEGER, 0, &m_Log.m_srcUserInfo.m_dwCharID, 0, NULL);
	handler.BindParameter(11, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_Log.m_srcUserInfo.m_szCharName)),
		m_Log.m_srcUserInfo.m_szCharName, 0, &cbString);
	handler.BindParameter(12, SQL_C_LONG, SQL_INTEGER, 0, &m_Log.m_desUserInfo.m_nAccountID, 0, NULL);
	handler.BindParameter(13, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_Log.m_desUserInfo.m_szAccount)),
		m_Log.m_desUserInfo.m_szAccount, 0, &cbString);
	handler.BindParameter(14, SQL_C_LONG, SQL_INTEGER, 0, &m_Log.m_desUserInfo.m_dwCharID, 0, NULL);
	handler.BindParameter(15, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_Log.m_desUserInfo.m_szCharName)),
		m_Log.m_desUserInfo.m_szCharName, 0, &cbString);
	handler.BindParameter(16, SQL_C_LONG, SQL_INTEGER, 0, &m_Log.m_dwITID, 0, NULL);
	handler.BindParameter(17, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_Log.m_szItemName)), m_Log.m_szItemName, 0,
		&cbString);
	handler.BindParameter(18, SQL_C_LONG, SQL_INTEGER, 0, &m_Log.m_NP_bCashItem, 0, NULL);
	handler.BindParameter(19, SQL_C_SBIGINT, SQL_BIGINT, 0, &m_Log.m_NP_ItemSerialNum, 0, NULL);
	handler.BindParameter(20, SQL_C_LONG, SQL_INTEGER, 0, &m_Log.m_dwItemCount, 0, NULL);
	handler.BindParameter(21, SQL_C_LONG, SQL_INTEGER, 0, &m_Log.m_dwPrice, 0, NULL);
	int slot1 = m_Log.m_equipSlotInfo.info[0];
	int slot2 = m_Log.m_equipSlotInfo.info[1];
	int slot3 = m_Log.m_equipSlotInfo.info[2];
	int slot4 = m_Log.m_equipSlotInfo.info[3];
	handler.BindParameter(22, SQL_C_LONG, SQL_INTEGER, 0, &slot1, 0, NULL);
	handler.BindParameter(23, SQL_C_LONG, SQL_INTEGER, 0, &slot2, 0, NULL);
	handler.BindParameter(24, SQL_C_LONG, SQL_INTEGER, 0, &slot3, 0, NULL);
	handler.BindParameter(25, SQL_C_LONG, SQL_INTEGER, 0, &slot4, 0, NULL);
	handler.BindParameter(26, SQL_C_LONG, SQL_INTEGER, 0, &m_Log.m_nRefingLevel, 0, NULL);
	TIMESTAMP_STRUCT hireExpireDate = CDateTime(m_Log.m_NP_ItemHireExpireDate);
	SQLINTEGER cbTimeStamp = sizeof(TIMESTAMP_STRUCT);
	handler.BindParameter(27, SQL_C_TYPE_TIMESTAMP, SQL_TYPE_TIMESTAMP, 22, &hireExpireDate, sizeof(TIMESTAMP_STRUCT),
		&cbTimeStamp);
	handler.BindParameter(28, SQL_C_LONG, SQL_INTEGER, 0, &m_Log.m_dwAuctionID, 0, NULL);
	handler.BindParameter(29, SQL_C_LONG, SQL_INTEGER, 0, &m_Log.m_dwRemainZeny, 0, NULL);
	handler.BindParameter(30, SQL_C_LONG, SQL_INTEGER, 0, &m_Log.m_dwDestRemainZeny, 0, NULL);
	int reserved = 0;
	handler.BindParameter(31, SQL_C_LONG, SQL_INTEGER, 0, &reserved, 0, NULL);
	handler.BindParameter(32, SQL_C_LONG, SQL_INTEGER, 0, &m_Log.m_srcUserInfo.m_nJob, 0, NULL);
	handler.BindParameter(33, SQL_C_LONG, SQL_INTEGER, 0, &m_Log.m_srcUserInfo.m_nLevel, 0, NULL);
	handler.BindParameter(34, SQL_C_SBIGINT, SQL_BIGINT, 0, &m_Log.m_Identity, 0, NULL);
	handler.BindParameter(35, SQL_C_LONG, SQL_INTEGER, 0, &key, 0, NULL);
	handler.BindParameter(36, SQL_C_SSHORT, SQL_SMALLINT, 0, &m_Log.m_RandomOption[0].index, 0, NULL);
	handler.BindParameter(37, SQL_C_SSHORT, SQL_SMALLINT, 0, &m_Log.m_RandomOption[0].value, 0, NULL);
	handler.BindParameter(38, SQL_C_SSHORT, SQL_SMALLINT, 0, &m_Log.m_RandomOption[1].index, 0, NULL);
	handler.BindParameter(39, SQL_C_SSHORT, SQL_SMALLINT, 0, &m_Log.m_RandomOption[1].value, 0, NULL);
	handler.BindParameter(40, SQL_C_SSHORT, SQL_SMALLINT, 0, &m_Log.m_RandomOption[2].index, 0, NULL);
	handler.BindParameter(41, SQL_C_SSHORT, SQL_SMALLINT, 0, &m_Log.m_RandomOption[2].value, 0, NULL);
	handler.BindParameter(42, SQL_C_SSHORT, SQL_SMALLINT, 0, &m_Log.m_RandomOption[3].index, 0, NULL);
	handler.BindParameter(43, SQL_C_SSHORT, SQL_SMALLINT, 0, &m_Log.m_RandomOption[3].value, 0, NULL);
	handler.BindParameter(44, SQL_C_SSHORT, SQL_SMALLINT, 0, &m_Log.m_RandomOption[4].index, 0, NULL);
	handler.BindParameter(45, SQL_C_SSHORT, SQL_SMALLINT, 0, &m_Log.m_RandomOption[4].value, 0, NULL);
	SQLINTEGER data1Length = m_Data1.size() == 0 ? SQL_NULL_DATA : m_Data1.size();
	handler.BindParameter(46, SQL_C_CHAR, SQL_LONGVARCHAR, __max(1, m_Data1.size()),
		m_Data1.size() == 0 ? const_cast<char*>("") : const_cast<char*>(m_Data1.c_str()), m_Data1.size(), &data1Length);
	handler.BindParameter(47, SQL_C_SBIGINT, SQL_BIGINT, 0, &m_Data2, 0, NULL);

	SQLRETURN ret = handler.ExecDirect("{call usp_add_itemlog9_jpn( ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ? )}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		NCriticalErrorLog::GetObj()->WriteFmt(ADL_SOURCE("CItemLogDB.cpp"), 0x450, "%s", handler.GetErrorString().c_str());
		return RESULT_FAIL;
	}
	return RESULT_OK;
}

// --- level ups, job changes ---

// OFFSET: 0x0040BB2A
// FUNCTION: fn_00475
void CLevelUPJobChangeLogDB::SetLevelUPJobChangeLog(const int& in_AID, const int& in_GID, const int& in_Type,
	const int& in_Level, const int& in_JobLevel, const int& in_Job, const __int64 in_Exp, const char* in_pMapName,
	const int& in_X, const int& in_Y)
{
	m_Key = static_cast<int>(time(NULL));
	m_Record.m_AID = in_AID;
	m_Record.m_GID = in_GID;
	m_Record.m_Type = in_Type;
	m_Record.m_Level = in_Level;
	m_Record.m_JobLevel = in_JobLevel;
	m_Record.m_Job = in_Job;
	m_Record.m_Exp = in_Exp;
	m_Record.m_X = in_X;
	m_Record.m_Y = in_Y;
	strncpy_s(m_Record.m_MapName, sizeof(m_Record.m_MapName), in_pMapName, _TRUNCATE);
}

// OFFSET: 0x0040BBAF
// FUNCTION: fn_00477
int CLevelUPJobChangeLogDB::Operate(N3ODBCCtrl& in_ODBCCtrl)
{
	N3ODBCHandler handler(in_ODBCCtrl);
	if (!handler.isOK())
		return RESULT_FAIL;

	SQLINTEGER cbLong = 0;
	SQLINTEGER cbString = SQL_NTS;
	handler.BindParameter(1, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_AID, 0, &cbLong);
	handler.BindParameter(2, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_GID, 0, &cbLong);
	handler.BindParameter(3, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_Type, 0, &cbLong);
	handler.BindParameter(4, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_Level, 0, &cbLong);
	handler.BindParameter(5, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_JobLevel, 0, &cbLong);
	handler.BindParameter(6, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_Job, 0, &cbLong);
	handler.BindParameter(7, SQL_C_SBIGINT, SQL_BIGINT, 0, &m_Record.m_Exp, 0, &cbLong);
	handler.BindParameter(8, SQL_C_CHAR, SQL_VARCHAR, sizeof(m_Record.m_MapName), m_Record.m_MapName, 0, &cbString);
	handler.BindParameter(9, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_X, 0, &cbLong);
	handler.BindParameter(10, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_Y, 0, &cbLong);
	int key = m_Key;
	handler.BindParameter(11, SQL_C_SLONG, SQL_INTEGER, 0, &key, 0, &cbLong);

	SQLRETURN ret = handler.ExecDirect("{call usp_levelupandjobchange_insert_3(?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways(ADL_SOURCE("CLevelUPJobChangeLogDB.cpp"), 0x68, "%s", handler.GetErrorString().c_str());
		return RESULT_FAIL;
	}
	return RESULT_OK;
}

// --- made items ---

// OFFSET: 0x0040C204
// FUNCTION: fn_00487
void CMakingLogDB::SetMakingLog(CPC* in_pc, unsigned char in_Success, unsigned long in_ItemID, unsigned long in_Material1,
	unsigned long in_Material2, unsigned long in_Material3)
{
	if (in_pc != NULL)
	{
		m_Key = static_cast<int>(time(NULL));
		m_Record.m_AID = in_pc->m_characterInfo.accountID;
		m_Record.m_GID = in_pc->m_characterInfo.characterID;
		in_pc->GetParameterValue(VAR_CURXPOS, m_Record.m_X);
		in_pc->GetParameterValue(VAR_CURYPOS, m_Record.m_Y);
		_snprintf_s(m_Record.m_AccountName, sizeof(m_Record.m_AccountName), _TRUNCATE, "%s", in_pc->m_characterInfo.accountName);
		strcpy_s(m_Record.m_CharacterName, sizeof(m_Record.m_CharacterName), in_pc->m_characterInfo.characterName);
		strcpy_s(m_Record.m_MapName, sizeof(m_Record.m_MapName), in_pc->m_characterInfo.mapName);
	}
	m_Record.m_Success = in_Success;
	m_Record.m_ItemID = in_ItemID;
	m_Record.m_Material1 = in_Material1;
	m_Record.m_Material2 = in_Material2;
	m_Record.m_Material3 = in_Material3;
}

// OFFSET: 0x0040C2CC
// FUNCTION: fn_00489
int CMakingLogDB::Operate(N3ODBCCtrl& in_ODBCCtrl)
{
	N3ODBCHandler handler(in_ODBCCtrl);
	if (!handler.isOK())
		return RESULT_FAIL;

	SQLINTEGER cbString = SQL_NTS;
	handler.BindParameter(1, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_AID, 0, NULL);
	handler.BindParameter(2, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_Record.m_AccountName)), m_Record.m_AccountName,
		0, &cbString);
	handler.BindParameter(3, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_GID, 0, NULL);
	handler.BindParameter(4, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_Record.m_CharacterName)),
		m_Record.m_CharacterName, 0, &cbString);
	// ASB6 binds the map's name as a number (0x408338), so the procedure gets its first four letters
	handler.BindParameter(5, SQL_C_SLONG, SQL_INTEGER, __max(1, strlen(m_Record.m_MapName)), m_Record.m_MapName, 0,
		&cbString);
	handler.BindParameter(6, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_X, 0, NULL);
	handler.BindParameter(7, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_Y, 0, NULL);
	handler.BindParameter(8, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_Success, 0, NULL);
	handler.BindParameter(9, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_ItemID, 0, NULL);
	handler.BindParameter(10, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_Material1, 0, NULL);
	handler.BindParameter(11, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_Material2, 0, NULL);
	handler.BindParameter(12, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_Material3, 0, NULL);
	int key = m_Key;
	handler.BindParameter(13, SQL_C_SLONG, SQL_INTEGER, 0, &key, 0, NULL);

	SQLRETURN ret = handler.ExecDirect("{call AddMakingLog_2(?,?,?,?,?,?,?,?,?,?,?,?,?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		handler.OutputErrorString(ADL_SOURCE("CMakingLogDB.cpp"), 0x67, NULL);
		return RESULT_FAIL;
	}
	return RESULT_OK;
}

// --- mercenaries ---

// OFFSET: 0x0040C682
// FUNCTION: fn_00493
void CMercenaryLogDB::Init()
{
	m_Type = 0;
	m_AID = 0;
	SecureZeroMemory(m_AccountName, sizeof(m_AccountName));
	m_GID = 0;
	SecureZeroMemory(m_CharacterName, sizeof(m_CharacterName));
	m_Job = 0;
	m_RemainLife = 0;
	m_KillCount = 0;
}

// OFFSET: 0x0040C5B4
// FUNCTION: fn_00492
void CMercenaryLogDB::SetMercenaryLog(int in_Type, CNpcMercenary* in_mercenary, CPC* in_pc)
{
	m_Key = static_cast<int>(time(NULL));
	m_Type = in_Type;
	if (in_pc != NULL)
	{
		m_AID = in_pc->GetAccountID();
		_snprintf_s(m_AccountName, sizeof(m_AccountName), _TRUNCATE, "%s", in_pc->GetAccountName());
		m_GID = in_pc->GetCharacterID();
		_snprintf_s(m_CharacterName, sizeof(m_CharacterName), _TRUNCATE, "%s", in_pc->m_characterInfo.characterName);
	}
	else
	{
		m_AID = 0;
		_snprintf_s(m_AccountName, sizeof(m_AccountName), _TRUNCATE, "unknown");
		m_GID = 0;
		_snprintf_s(m_CharacterName, sizeof(m_CharacterName), _TRUNCATE, "unknown");
	}
	if (in_mercenary != NULL)
	{
		m_Job = in_mercenary->GetJob();
		m_RemainLife = in_mercenary->GetRemainLifeSECOND();
		m_KillCount = in_mercenary->GetApprovalMonsterKillCounter();
	}
	else
	{
		m_Job = 0;
		m_RemainLife = 0;
		m_KillCount = 0;
	}
}

// OFFSET: 0x0040C6B6
// FUNCTION: fn_00494
int CMercenaryLogDB::Operate(N3ODBCCtrl& in_ODBCCtrl)
{
	N3ODBCHandler handler(in_ODBCCtrl);
	if (!handler.isOK())
		return RESULT_FAIL;

	int key = m_Key;
	SQLINTEGER cbString = SQL_NTS;
	SQLINTEGER cbLong = sizeof(int);
	handler.BindParameter(1, SQL_C_LONG, SQL_INTEGER, 0, &m_Type, sizeof(int), &cbLong);
	handler.BindParameter(2, SQL_C_LONG, SQL_INTEGER, 0, &m_AID, sizeof(int), &cbLong);
	handler.BindParameter(3, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_AccountName)), m_AccountName,
		sizeof(m_AccountName), &cbString);
	handler.BindParameter(4, SQL_C_LONG, SQL_INTEGER, 0, &m_GID, sizeof(int), &cbLong);
	handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_CharacterName)), 0, m_CharacterName,
		strlen(m_CharacterName), &cbString);
	handler.BindParameter(6, SQL_C_LONG, SQL_INTEGER, 0, &m_Job, sizeof(int), &cbLong);
	handler.BindParameter(7, SQL_C_LONG, SQL_INTEGER, 0, &m_RemainLife, sizeof(int), &cbLong);
	handler.BindParameter(8, SQL_C_LONG, SQL_INTEGER, 0, &m_KillCount, sizeof(int), &cbLong);
	handler.BindParameter(9, SQL_C_LONG, SQL_INTEGER, 0, &key, sizeof(int), &cbLong);

	SQLRETURN ret = handler.ExecDirect("{ call usp_add_mercenary_log_3( ?, ?, ?, ?, ?, ?, ?, ?, ? )} ");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		handler.OutputErrorString(ADL_SOURCE("CMercenaryLogDB.cpp"), 0x7c, NULL);
		return RESULT_FAIL;
	}
	return RESULT_OK;
}

// --- pets ---

// OFFSET: 0x0040CEC7
// FUNCTION: fn_00504
void CPetLogDB::Init()
{
	m_GID = 0;
	m_LogType = 0;
	SecureZeroMemory(&m_Property, sizeof(m_Property));
	SecureZeroMemory(m_MapName, sizeof(m_MapName));
}

// OFFSET: 0x0040CE3E
// FUNCTION: fn_00503
void CPetLogDB::SetPetLog(const unsigned long in_GID, const PET_PROPERTY in_Property, const char* in_pMapName,
	const int in_LogType)
{
	m_Key = static_cast<int>(time(NULL));
	memcpy_s(&m_Property, sizeof(m_Property), &in_Property, sizeof(in_Property));
	m_GID = in_GID;
	m_LogType = in_LogType;
	_snprintf_s(m_MapName, sizeof(m_MapName), _TRUNCATE, "%s", in_pMapName);
}

// OFFSET: 0x0040CEEE
// FUNCTION: fn_00505
int CPetLogDB::Operate(N3ODBCCtrl& in_ODBCCtrl)
{
	N3ODBCHandler handler(in_ODBCCtrl);
	if (!handler.isOK())
		return RESULT_FAIL;

	int key = m_Key;
	SQLINTEGER cbString = SQL_NTS;
	SQLINTEGER cbLong = sizeof(int);
	handler.BindParameter(1, SQL_C_LONG, SQL_INTEGER, 0, &m_GID, 0, &cbLong);
	handler.BindParameter(2, SQL_C_LONG, SQL_INTEGER, 0, &m_Property.dbkey, 0, &cbLong);
	handler.BindParameter(3, SQL_C_CHAR, SQL_VARCHAR, sizeof(m_Property.name), m_Property.name, 0, &cbString);
	handler.BindParameter(4, SQL_C_TINYINT, SQL_INTEGER, 0, &m_Property.modified, 0, &cbLong);
	handler.BindParameter(5, SQL_C_LONG, SQL_INTEGER, 0, &m_Property.spriteType, 0, &cbLong);
	handler.BindParameter(6, SQL_C_LONG, SQL_INTEGER, 0, &m_Property.level, 0, &cbLong);
	handler.BindParameter(7, SQL_C_LONG, SQL_INTEGER, 0, &m_Property.fullness, 0, &cbLong);
	handler.BindParameter(8, SQL_C_LONG, SQL_INTEGER, 0, &m_Property.relationship, 0, &cbLong);
	handler.BindParameter(9, SQL_C_LONG, SQL_INTEGER, 0, &m_Property.accessary, 0, &cbLong);
	handler.BindParameter(10, SQL_C_CHAR, SQL_VARCHAR, sizeof(m_MapName), m_MapName, 0, &cbString);
	handler.BindParameter(11, SQL_C_LONG, SQL_INTEGER, 0, &m_LogType, 0, &cbLong);
	handler.BindParameter(12, SQL_C_LONG, SQL_INTEGER, 0, &key, 0, &cbLong);

	SQLRETURN ret = handler.ExecDirect("{call AddPetLog_2( ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ? )}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways(ADL_SOURCE("CPetLogDB.cpp"), 0x60, "%s", handler.GetErrorString().c_str());
		return RESULT_FAIL;
	}
	return RESULT_OK;
}

// --- play time on the listed maps ---

// OFFSET: 0x0040D22F
// FUNCTION: fn_00510
void CPlayTimeLogDB::Init()
{
	SecureZeroMemory(&m_Record, sizeof(m_Record));
}

// OFFSET: 0x0040D1C3
// FUNCTION: fn_00509
void CPlayTimeLogDB::SetPlayTimeLog(const std::string in_MapName, int in_MapID, int in_GID, int in_Job, int in_PlaySeconds)
{
	m_Key = static_cast<int>(time(NULL));
	memcpy_s(m_Record.m_MapName, sizeof(m_Record.m_MapName), in_MapName.c_str(),
		__min(sizeof(m_Record.m_MapName), in_MapName.size()));
	m_Record.m_MapID = in_MapID;
	m_Record.m_GID = in_GID;
	m_Record.m_Job = in_Job;
	m_Record.m_PlaySeconds = in_PlaySeconds;
}

// OFFSET: 0x0040D23E
// FUNCTION: fn_00511
int CPlayTimeLogDB::Operate(N3ODBCCtrl& in_ODBCCtrl)
{
	N3ODBCHandler handler(in_ODBCCtrl);
	if (!handler.isOK())
		return RESULT_FAIL;

	SQLINTEGER cbString = SQL_NTS;
	int key = m_Key;
	handler.BindParameter(1, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_Record.m_MapName)), m_Record.m_MapName, 0,
		&cbString);
	handler.BindParameter(2, SQL_C_LONG, SQL_INTEGER, 0, &m_Record.m_MapID, 0, NULL);
	handler.BindParameter(3, SQL_C_LONG, SQL_INTEGER, 0, &m_Record.m_GID, 0, NULL);
	handler.BindParameter(4, SQL_C_LONG, SQL_INTEGER, 0, &m_Record.m_Job, 0, NULL);
	handler.BindParameter(5, SQL_C_LONG, SQL_INTEGER, 0, &m_Record.m_PlaySeconds, 0, NULL);
	handler.BindParameter(6, SQL_C_LONG, SQL_INTEGER, 0, &key, 0, NULL);

	SQLRETURN ret = handler.ExecDirect("{ call usp_add_playtime_map_log( ?, ?, ?, ?, ?, ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		handler.OutputErrorString(ADL_SOURCE("CPlayTimeLogDB.cpp"), 0x3c, NULL);
		return RESULT_FAIL;
	}
	return RESULT_OK;
}

CPlayTimeMapLogMgr* CPlayTimeMapLogMgr::m_cpSelf = NULL;

// OFFSET: 0x0040D868
// FUNCTION: fn_00522
CPlayTimeMapLogMgr::CPlayTimeMapLogMgr()
{
	m_bOK = true;
}

CPlayTimeMapLogMgr::~CPlayTimeMapLogMgr()
{
}

// OFFSET: 0x0040DAE3
// FUNCTION: fn_00532
bool CPlayTimeMapLogMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CPlayTimeMapLogMgr;
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x0040DB4D
// FUNCTION: fn_00533
void CPlayTimeMapLogMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0040DB70
// FUNCTION: fn_00535
bool CPlayTimeMapLogMgr::IsLogMap(const unsigned long in_MapID)
{
	std::map<unsigned long, std::string>::iterator iter = m_Maps.find(in_MapID);
	if (m_Maps.end() == iter)
		return false;
	return true;
}

// OFFSET: 0x0040DD09
// FUNCTION: fn_00537
void CPlayTimeMapLogMgr::AddMap(const std::string in_MapName, const unsigned long in_MapID)
{
	if (in_MapName.size() == 0 || in_MapID == 0)
		return;
	m_Maps.insert(std::pair<const unsigned long, std::string>(in_MapID, in_MapName));
}

// SetPlayTimeMapList(map name, a number nothing reads: 0x409020)
// OFFSET: 0x0040E0A0
// FUNCTION: fn_00550
static int SetPlayTimeMapList(lua_State* L)
{
	if (!lua_isstring(L, -2))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, std::string("Argument 1st is must string.").c_str());
		return 2;
	}
	if (!lua_isnumber(L, -1))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, std::string("Argument 2nd is must number.").c_str());
		return 2;
	}

	std::string mapName = lua_tostring(L, -2);
	const int mapID = CMapInfoMgr::GetObj()->GetMapID(mapName);
	if (mapID != 0)
	{
		CPlayTimeMapLogMgr::GetObj()->AddMap(mapName, mapID);
		lua_pushboolean(L, true);
		lua_pushstring(L, std::string("good").c_str());
	}
	else
	{
		char message[MAX_PATH] = { 0 };
		_snprintf_s(message, sizeof(message), _TRUNCATE, "unknown map : %s", mapName.c_str());
		lua_pushboolean(L, false);
		lua_pushstring(L, message);
	}
	return 2;
}

// OFFSET: 0x0040DB9A
// FUNCTION: fn_00536
bool CPlayTimeMapLogMgr::Load()
{
	NLuaState luaState;
	if (!luaState.isOK())
		return false;

	luaL_openlibs(luaState);
	lua_register(luaState, "SetPlayTimeMapList", SetPlayTimeMapList);
	if (luaL_loadfile(luaState, "PlayTimeMapDBLogConfig.lua") != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "CPlayTimeMapLogMgr", MB_OK);
		return false;
	}
	if (lua_pcall(luaState, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "CPlayTimeMapLogMgr", MB_OK);
		return false;
	}
	lua_getglobal(luaState, "main");
	if (lua_pcall(luaState, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "CPlayTimeMapLogMgr", MB_OK);
		return false;
	}
	if (!lua_isstring(luaState, -1))
	{
		MessageBoxA(NULL, "second return value is not string...", "CPlayTimeMapLogMgr", MB_OK);
		return false;
	}
	if (!lua_toboolean(luaState, -2))
	{
		std::string message = std::string("error found :") + std::string(lua_tostring(luaState, -1));
		MessageBoxA(NULL, message.c_str(), "CPlayTimeMapLogMgr", MB_OK);
		return false;
	}
	return true;
}

// OFFSET: 0x0040DB65
// FUNCTION: fn_00534
bool CPlayTimeMapLogMgr::LoadLuaFile()
{
	if (!this->Load())
		return false;
	return true;
}

// --- presents ---

// OFFSET: 0x0040E320
// FUNCTION: fn_00553
void CPresentLogDB::SetPresentLog(CPC* in_pc, unsigned long in_ItemID)
{
	m_Key = static_cast<int>(time(NULL));
	m_Record.m_AID = in_pc->m_characterInfo.accountID;
	m_Record.m_GID = in_pc->m_characterInfo.characterID;
	in_pc->GetParameterValue(VAR_CURXPOS, m_Record.m_X);
	in_pc->GetParameterValue(VAR_CURYPOS, m_Record.m_Y);
	_snprintf_s(m_Record.m_AccountName, sizeof(m_Record.m_AccountName), _TRUNCATE, "%s", in_pc->m_characterInfo.accountName);
	_snprintf_s(m_Record.m_CharacterName, sizeof(m_Record.m_CharacterName), _TRUNCATE, "%s", in_pc->m_characterInfo.characterName);
	_snprintf_s(m_Record.m_MapName, sizeof(m_Record.m_MapName), _TRUNCATE, "%s", in_pc->m_characterInfo.mapName);
	m_Record.m_ItemID = in_ItemID;
}

// OFFSET: 0x0040E3C9
// FUNCTION: fn_00555
int CPresentLogDB::Operate(N3ODBCCtrl& in_ODBCCtrl)
{
	N3ODBCHandler handler(in_ODBCCtrl);
	if (!handler.isOK())
		return RESULT_FAIL;

	int key = m_Key;
	SQLINTEGER cbString = SQL_NTS;
	handler.BindParameter(1, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_AID, 0, NULL);
	handler.BindParameter(2, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_Record.m_AccountName)), m_Record.m_AccountName,
		0, &cbString);
	handler.BindParameter(3, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_GID, 0, NULL);
	handler.BindParameter(4, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_Record.m_CharacterName)),
		m_Record.m_CharacterName, 0, &cbString);
	handler.BindParameter(5, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_Record.m_MapName)), m_Record.m_MapName, 0,
		&cbString);
	handler.BindParameter(6, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_X, 0, NULL);
	handler.BindParameter(7, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_Y, 0, NULL);
	handler.BindParameter(8, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_ItemID, 0, NULL);
	handler.BindParameter(9, SQL_C_SLONG, SQL_INTEGER, 0, &key, 0, NULL);

	SQLRETURN ret = handler.ExecDirect("{ call AddPresentLog_2( ?, ?, ?, ?, ?, ?, ?, ?, ? )}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		handler.OutputErrorString(ADL_SOURCE("CPresentLogDB.cpp"), 0x53, NULL);
		return RESULT_FAIL;
	}
	return RESULT_OK;
}

// --- refined items ---

// OFFSET: 0x0040E658
// FUNCTION: fn_00558
void CRefiningLogDB::SetRefiningLog(CPC* in_pc, unsigned char in_Success, unsigned long in_ItemID,
	unsigned long in_ItemLevel, __int64 in_SerialNum, int in_unknown98)
{
	m_Key = static_cast<int>(time(NULL));
	m_Record.m_AID = in_pc->m_characterInfo.accountID;
	m_Record.m_GID = in_pc->m_characterInfo.characterID;
	in_pc->GetParameterValue(VAR_CURXPOS, m_Record.m_X);
	in_pc->GetParameterValue(VAR_CURYPOS, m_Record.m_Y);
	strcpy(m_Record.m_CharacterName, in_pc->m_characterInfo.characterName);
	strcpy(m_Record.m_AccountName, in_pc->m_characterInfo.accountName);
	strcpy(m_Record.m_MapName, in_pc->m_characterInfo.mapName);
	m_Record.m_Success = in_Success;
	m_Record.m_ItemID = in_ItemID;
	m_Record.m_ItemLevel = in_ItemLevel;
	m_Record.m_SerialNum = in_SerialNum;
	m_Record.m_unknown98 = in_unknown98;
}

// OFFSET: 0x0040E708
// FUNCTION: fn_00559
int CRefiningLogDB::Operate(N3ODBCCtrl& in_ODBCCtrl)
{
	N3ODBCHandler handler(in_ODBCCtrl);
	if (!handler.isOK())
		return RESULT_FAIL;

	SQLINTEGER cbString = SQL_NTS;
	handler.BindParameter(1, SQL_C_LONG, SQL_INTEGER, 0, &m_Record.m_AID, 0, NULL);
	handler.BindParameter(2, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_Record.m_AccountName)), m_Record.m_AccountName,
		0, &cbString);
	handler.BindParameter(3, SQL_C_LONG, SQL_INTEGER, 0, &m_Record.m_GID, 0, NULL);
	handler.BindParameter(4, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_Record.m_CharacterName)),
		m_Record.m_CharacterName, 0, &cbString);
	handler.BindParameter(5, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_Record.m_MapName)), m_Record.m_MapName, 0,
		&cbString);
	handler.BindParameter(6, SQL_C_LONG, SQL_INTEGER, 0, &m_Record.m_X, 0, NULL);
	handler.BindParameter(7, SQL_C_LONG, SQL_INTEGER, 0, &m_Record.m_Y, 0, NULL);
	handler.BindParameter(8, SQL_C_LONG, SQL_INTEGER, 0, &m_Record.m_Success, 0, NULL);
	handler.BindParameter(9, SQL_C_LONG, SQL_INTEGER, 0, &m_Record.m_ItemID, 0, NULL);
	handler.BindParameter(10, SQL_C_LONG, SQL_INTEGER, 0, &m_Record.m_ItemLevel, 0, NULL);
	handler.BindParameter(11, SQL_C_SBIGINT, SQL_BIGINT, 0, &m_Record.m_SerialNum, 0, NULL);
	int key = m_Key;
	handler.BindParameter(12, SQL_C_LONG, SQL_INTEGER, 0, &key, 0, NULL);

	SQLRETURN ret = handler.ExecDirect("{call AddRefiningLogV2_2(?,?,?,?,?,?,?,?,?,?,?,?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		handler.OutputErrorString(ADL_SOURCE("CRefiningLogDB.cpp"), 0x89, NULL);
		return RESULT_FAIL;
	}
	return RESULT_OK;
}

// --- learned skills ---

// OFFSET: 0x0040E9E6
// FUNCTION: fn_00562
void CSkillLogDB::SetSkillLog(CPC* in_pc, unsigned long in_SkillID, unsigned long in_SkillLevel,
	unsigned long in_ExtraSkillPoint)
{
	m_Key = static_cast<int>(time(NULL));
	m_Record.m_AID = in_pc->m_characterInfo.accountID;
	m_Record.m_GID = in_pc->m_characterInfo.characterID;
	in_pc->GetParameterValue(VAR_CURXPOS, m_Record.m_X);
	in_pc->GetParameterValue(VAR_CURYPOS, m_Record.m_Y);
	strcpy(m_Record.m_AccountName, in_pc->m_characterInfo.accountName);
	strcpy(m_Record.m_CharacterName, in_pc->m_characterInfo.characterName);
	strcpy(m_Record.m_MapName, in_pc->m_characterInfo.mapName);
	m_Record.m_SkillID = in_SkillID;
	m_Record.m_SkillLevel = in_SkillLevel;
	m_Record.m_ExtraSkillPoint = in_ExtraSkillPoint;
}

// OFFSET: 0x0040EA8B
// FUNCTION: fn_00564
int CSkillLogDB::Operate(N3ODBCCtrl& in_ODBCCtrl)
{
	N3ODBCHandler handler(in_ODBCCtrl);
	if (!handler.isOK())
		return RESULT_FAIL;

	SQLINTEGER cbString = SQL_NTS;
	handler.BindParameter(1, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_AID, 0, NULL);
	handler.BindParameter(2, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_Record.m_AccountName)), m_Record.m_AccountName,
		0, &cbString);
	handler.BindParameter(3, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_GID, 0, NULL);
	handler.BindParameter(4, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_Record.m_CharacterName)),
		m_Record.m_CharacterName, 0, &cbString);
	handler.BindParameter(5, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_Record.m_MapName)), m_Record.m_MapName, 0,
		&cbString);
	handler.BindParameter(6, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_X, 0, NULL);
	handler.BindParameter(7, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_Y, 0, NULL);
	handler.BindParameter(8, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_SkillID, 0, NULL);
	handler.BindParameter(9, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_SkillLevel, 0, NULL);
	handler.BindParameter(10, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_ExtraSkillPoint, 0, NULL);
	int key = m_Key;
	handler.BindParameter(11, SQL_C_SLONG, SQL_INTEGER, 0, &key, 0, NULL);

	SQLRETURN ret = handler.ExecDirect("{call AddSkillLog_2(?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		handler.OutputErrorString(ADL_SOURCE("CSkillLogDB.cpp"), 0x60, NULL);
		return RESULT_FAIL;
	}
	return RESULT_OK;
}

// --- status points ---

// OFFSET: 0x0040ED4C
// FUNCTION: fn_00567
void CStatusLogDB::SetStatusLog(CCharacter* in_character, unsigned long in_Str, unsigned long in_Agi, unsigned long in_Vit,
	unsigned long in_Int, unsigned long in_Dex, unsigned long in_Luk, unsigned long in_JobPoint)
{
	if (in_character != NULL)
	{
		m_Key = static_cast<int>(time(NULL));
		in_character->GetParameterValue(VAR_CURXPOS, m_Record.m_X);
		in_character->GetParameterValue(VAR_CURYPOS, m_Record.m_Y);
		switch (in_character->GetType())
		{
		case PC_TYPE:
			{
				CPC* pc = static_cast<CPC*>(in_character);
				m_Record.m_AID = pc->m_characterInfo.accountID;
				m_Record.m_GID = pc->m_characterInfo.characterID;
				strcpy(m_Record.m_AccountName, pc->m_characterInfo.accountName);
				strcpy(m_Record.m_CharacterName, pc->m_characterInfo.characterName);
				strcpy(m_Record.m_MapName, pc->m_characterInfo.mapName);
			}
			break;
		case NPC_HO_TYPE:
			{
				// its fullness and relation take the IDs' places, as in 2013
				CNpcHomun* homun = static_cast<CNpcHomun*>(in_character);
				m_Record.m_AID = homun->m_fullness;
				m_Record.m_GID = (int) homun->m_relation;
				memset(m_Record.m_AccountName, 0, 24);
				CPC* owner = homun->GetOwner();
				if (owner != NULL)
					strcpy(m_Record.m_AccountName, owner->m_characterInfo.accountName);
				strcpy(m_Record.m_CharacterName, homun->m_characterInfo.accountName);
				strcpy(m_Record.m_MapName, homun->m_characterInfo.mapName);
			}
			break;
		}
	}
	m_Record.m_Str = in_Str;
	m_Record.m_Agi = in_Agi;
	m_Record.m_Vit = in_Vit;
	m_Record.m_Int = in_Int;
	m_Record.m_Dex = in_Dex;
	m_Record.m_Luk = in_Luk;
	m_Record.m_JobPoint = in_JobPoint;
}

// OFFSET: 0x0040EE95
// FUNCTION: fn_00569
int CStatusLogDB::Operate(N3ODBCCtrl& in_ODBCCtrl)
{
	N3ODBCHandler handler(in_ODBCCtrl);
	if (!handler.isOK())
		return RESULT_FAIL;

	SQLINTEGER cbString = SQL_NTS;
	handler.BindParameter(1, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_AID, 0, NULL);
	handler.BindParameter(2, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_Record.m_AccountName)), m_Record.m_AccountName,
		0, &cbString);
	handler.BindParameter(3, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_GID, 0, NULL);
	handler.BindParameter(4, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_Record.m_CharacterName)),
		m_Record.m_CharacterName, 0, &cbString);
	handler.BindParameter(5, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_Record.m_MapName)), m_Record.m_MapName, 0,
		&cbString);
	handler.BindParameter(6, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_X, 0, NULL);
	handler.BindParameter(7, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_Y, 0, NULL);
	handler.BindParameter(8, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_Str, 0, NULL);
	handler.BindParameter(9, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_Agi, 0, NULL);
	handler.BindParameter(10, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_Vit, 0, NULL);
	handler.BindParameter(11, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_Int, 0, NULL);
	handler.BindParameter(12, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_Dex, 0, NULL);
	handler.BindParameter(13, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_Luk, 0, NULL);
	handler.BindParameter(14, SQL_C_SLONG, SQL_INTEGER, 0, &m_Record.m_JobPoint, 0, NULL);
	int key = m_Key;
	handler.BindParameter(15, SQL_C_SLONG, SQL_INTEGER, 0, &key, 0, NULL);

	SQLRETURN ret = handler.ExecDirect("{call AddStatusLog_2(?, ?, ?, ?, ?, ?,?, ?, ?, ?, ?,?, ?, ?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		handler.OutputErrorString(ADL_SOURCE("CStatusLogDB.cpp"), 0x9a, NULL);
		return RESULT_FAIL;
	}
	return RESULT_OK;
}

// --- a player whose zeny does not fit its check sum ---

// OFFSET: 0x0040FC2A
// FUNCTION: fn_00590
void CZenyCheckSumDBLog::SetZenyCheckSumLog(const std::string in_ServerName, int in_ZSID, int in_AID, int in_GID,
	const std::string in_CharacterName, int in_Zeny, int in_CheckSumZeny)
{
	m_Time = m_Key = static_cast<int>(time(NULL));
	m_ServerName = in_ServerName;
	m_ZSID = in_ZSID;
	m_AID = in_AID;
	m_GID = in_GID;
	m_CharacterName = in_CharacterName;
	m_Zeny = in_Zeny;
	m_CheckSumZeny = in_CheckSumZeny;
}

// OFFSET: 0x0040FCA4
// FUNCTION: fn_00592
int CZenyCheckSumDBLog::Operate(N3ODBCCtrl& in_ODBCCtrl)
{
	N3ODBCHandler handler(in_ODBCCtrl);
	if (!handler.isOK())
		return RESULT_FAIL;

	int key = m_Key;
	char serverName[20] = { 0 };
	_snprintf_s(serverName, sizeof(serverName), _TRUNCATE, "%s", m_ServerName.c_str());
	char characterName[24] = { 0 };
	_snprintf_s(characterName, sizeof(characterName), _TRUNCATE, "%s", m_CharacterName.c_str());
	SQLINTEGER cbString = SQL_NTS;
	SQLINTEGER cbLong = 0;
	handler.BindParameter(1, SQL_C_SLONG, SQL_INTEGER, 0, &key, 0, &cbLong);
	handler.BindParameter(2, SQL_C_CHAR, SQL_VARCHAR, sizeof(serverName), serverName, 0, &cbString);
	handler.BindParameter(3, SQL_C_SLONG, SQL_INTEGER, 0, &m_ZSID, 0, &cbLong);
	handler.BindParameter(4, SQL_C_SLONG, SQL_INTEGER, 0, &m_AID, 0, &cbLong);
	handler.BindParameter(5, SQL_C_SLONG, SQL_INTEGER, 0, &m_GID, 0, &cbLong);
	handler.BindParameter(6, SQL_C_CHAR, SQL_VARCHAR, sizeof(characterName), characterName, 0, &cbString);
	handler.BindParameter(7, SQL_C_SLONG, SQL_INTEGER, 0, &m_Zeny, 0, &cbLong);
	handler.BindParameter(8, SQL_C_SLONG, SQL_INTEGER, 0, &m_CheckSumZeny, 0, &cbLong);

	SQLRETURN ret = handler.ExecDirect("{ call usp_add_zenychecksumlog( ?, ?, ?, ?, ?, ?, ?, ? )}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		handler.OutputErrorString(ADL_SOURCE("CZenyCheckSumDBLog.cpp"), 0x51, NULL);
		return RESULT_FAIL;
	}
	return RESULT_OK;
}

// OFFSET: 0x00402BAF
// FUNCTION: fn_00144
void CAdvancedDBLogMgr::AddZenyCheckSumLog(const std::string in_ServerName, int in_ZSID, int in_AID, int in_GID,
	const std::string in_CharacterName, int in_Zeny, int in_CheckSumZeny)
{
	CLogDBWorkPtr work = CAdvancedDBLogMgr::GetObj()->GetWork("CZenyCheckSumDBLog");
	CZenyCheckSumDBLog* log = static_cast<CZenyCheckSumDBLog*>(work.get());
	if (log != NULL)
	{
		log->SetZenyCheckSumLog(in_ServerName, in_ZSID, in_AID, in_GID, in_CharacterName, in_Zeny, in_CheckSumZeny);
		CAdvancedDBLogMgr::GetObj()->Request(work);
	}
}

namespace
{
// ours: the target has these calls written out in every Operate
__forceinline void BindLong(N3ODBCHandler& in_Handler, int in_Num, void* in_pValue)
{
	in_Handler.BindParameter(in_Num, SQL_C_LONG, SQL_INTEGER, 0, in_pValue, 0, NULL);
}

__forceinline void BindBigInt(N3ODBCHandler& in_Handler, int in_Num, void* in_pValue)
{
	in_Handler.BindParameter(in_Num, SQL_C_SBIGINT, SQL_BIGINT, 0, in_pValue, 0, NULL);
}

__forceinline void BindString(N3ODBCHandler& in_Handler, int in_Num, char* in_pValue, SQLINTEGER* in_pNts)
{
	in_Handler.BindParameter(in_Num, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(in_pValue)), in_pValue, 0, in_pNts);
}
}

// --- mails (RODEX) ---

CRoDexLogDB::~CRoDexLogDB()
{
}

// OFFSET: 0x004100FD
// FUNCTION: fn_00602
void CRoDexLogDB::Init()
{
	SecureZeroMemory(&m_Item, sizeof(m_Item));
	m_MailID = 0;
	m_SenderAID = 0;
	m_SenderGID = 0;
	m_ReceiverAID = 0;
	m_ReceiverGID = 0;
	m_SenderName[0] = 0;
	m_ReceiverName[0] = 0;
	m_MapID = 0;
	m_Zeny = 0;
	m_Type = 0;
	SecureZeroMemory(&m_SendTime, sizeof(m_SendTime));
	SecureZeroMemory(&m_ExpireTime, sizeof(m_ExpireTime));
}

// 0x40ffac
// OFFSET: 0x0040FFAC
// FUNCTION: fn_00599
void CRoDexLogDB::Set(const __int64 in_MailID, const int in_SenderAID, const int in_SenderGID, const int in_ReceiverAID,
	const int in_ReceiverGID, const char* in_SenderName, const char* in_ReceiverName, const int in_MapID,
	const unsigned char in_Type, const TIMESTAMP_STRUCT& in_SendTime, const TIMESTAMP_STRUCT& in_ExpireTime)
{
	m_Key = static_cast<int>(time(NULL));
	m_MailID = in_MailID;
	m_SenderAID = in_SenderAID;
	m_SenderGID = in_SenderGID;
	m_ReceiverAID = in_ReceiverAID;
	m_ReceiverGID = in_ReceiverGID;
	strcpy_s(m_SenderName, sizeof(m_SenderName), in_SenderName);
	strcpy_s(m_ReceiverName, sizeof(m_ReceiverName), in_ReceiverName);
	m_MapID = in_MapID;
	SecureZeroMemory(&m_Item, sizeof(m_Item));
	m_Zeny = 0;
	m_Type = in_Type;
	m_SendTime = in_SendTime;
	m_ExpireTime = in_ExpireTime;
}

// 0x41004d
// OFFSET: 0x0041004D
// FUNCTION: fn_00600
void CRoDexLogDB::Set(const __int64 in_MailID, const int in_SenderAID, const int in_SenderGID, const int in_ReceiverAID,
	const int in_ReceiverGID, const char* in_SenderName, const char* in_ReceiverName, const int in_MapID,
	const unsigned char in_Type, const TIMESTAMP_STRUCT& in_SendTime, const TIMESTAMP_STRUCT& in_ExpireTime,
	const ITEM& in_Item)
{
	Set(in_MailID, in_SenderAID, in_SenderGID, in_ReceiverAID, in_ReceiverGID, in_SenderName, in_ReceiverName, in_MapID, in_Type,
		in_SendTime, in_ExpireTime);
	memcpy_s(&m_Item, sizeof(m_Item), &in_Item, sizeof(in_Item));
}

// 0x4100b7
// OFFSET: 0x004100B7
// FUNCTION: fn_00601
void CRoDexLogDB::Set(const __int64 in_MailID, const int in_SenderAID, const int in_SenderGID, const int in_ReceiverAID,
	const int in_ReceiverGID, const char* in_SenderName, const char* in_ReceiverName, const int in_MapID,
	const unsigned char in_Type, const TIMESTAMP_STRUCT& in_SendTime, const TIMESTAMP_STRUCT& in_ExpireTime,
	const __int64 in_Zeny)
{
	Set(in_MailID, in_SenderAID, in_SenderGID, in_ReceiverAID, in_ReceiverGID, in_SenderName, in_ReceiverName, in_MapID, in_Type,
		in_SendTime, in_ExpireTime);
	m_Zeny = in_Zeny;
}

// 0x41015f
// OFFSET: 0x0041015F
// FUNCTION: fn_00603
int CRoDexLogDB::Operate(N3ODBCCtrl& in_ODBCCtrl)
{
	N3ODBCHandler handler(in_ODBCCtrl);
	if (!handler.isOK())
		return RESULT_FAIL;

	SQLINTEGER nts = SQL_NTS;
	SQLINTEGER cbTime = SQL_NTS;
	int key = m_Key;
	handler.BindParameter(1, SQL_C_UBIGINT, SQL_BIGINT, 0, &m_MailID, 0, NULL);
	handler.BindParameter(2, SQL_C_UTINYINT, SQL_TINYINT, 0, &m_Type, 0, NULL);
	handler.BindParameter(3, SQL_C_LONG, SQL_INTEGER, 0, &m_SenderAID, 0, NULL);
	handler.BindParameter(4, SQL_C_LONG, SQL_INTEGER, 0, &m_SenderGID, 0, NULL);
	handler.BindParameter(5, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_SenderName)), m_SenderName, 0, &nts);
	handler.BindParameter(6, SQL_C_LONG, SQL_INTEGER, 0, &m_ReceiverAID, 0, NULL);
	handler.BindParameter(7, SQL_C_LONG, SQL_INTEGER, 0, &m_ReceiverGID, 0, NULL);
	handler.BindParameter(8, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_ReceiverName)), m_ReceiverName, 0, &nts);
	std::pair<bool, CMapInfo> mapInfo = CMapInfoMgr::GetObj()->GetMapInfo(m_MapID);
	handler.BindParameter(9, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(mapInfo.second.Name)), mapInfo.second.Name, 0, &nts);
	handler.BindParameter(10, SQL_C_LONG, SQL_INTEGER, 0, &m_Item.ITID, 0, NULL);
	char* itemName = g_itpMgr.GetItemName(m_Item.ITID) != NULL ? g_itpMgr.GetItemName(m_Item.ITID) : const_cast<char*>(" ");
	handler.BindParameter(11, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(itemName)), itemName, 0, &nts);
	handler.BindParameter(12, SQL_C_SHORT, SQL_SMALLINT, 0, &m_Item.Count, 0, NULL);
	handler.BindParameter(13, SQL_C_SBIGINT, SQL_BIGINT, 0, &m_Item.UniqueID, 0, NULL);
	handler.BindParameter(14, SQL_C_SBIGINT, SQL_BIGINT, 0, &m_Zeny, 0, NULL);
	handler.BindParameter(15, SQL_C_TYPE_TIMESTAMP, SQL_TYPE_TIMESTAMP, 0x16, &m_SendTime, sizeof(m_SendTime), &cbTime);
	handler.BindParameter(16, SQL_C_TYPE_TIMESTAMP, SQL_TYPE_TIMESTAMP, 0x16, &m_ExpireTime, sizeof(m_ExpireTime), &cbTime);
	handler.BindParameter(17, SQL_C_LONG, SQL_INTEGER, 0, &key, 0, NULL);
	SQLRETURN ret = handler.ExecDirect("{call usp_add_RoDex_log2(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		NCriticalErrorLog::GetObj()->WriteFmt(ADL_SOURCE("CRoDexLogDB.cpp"), 0xaf,
			"call usp_add_RoDex_log(%I64d ,%d, %d, %d, %s, %d, %d, %s, %s, %s, %d, %I64d, %I64d, date,date, %u  )",
			m_MailID, m_Type, m_SenderAID, m_SenderGID, m_SenderName, m_ReceiverAID, m_ReceiverGID, m_ReceiverName,
			mapInfo.second.Name, itemName, (unsigned short)m_Item.Count, m_Item.UniqueID, m_Zeny, key);
		handler.OutputErrorString(ADL_SOURCE("CRoDexLogDB.cpp"), 0xc1, NULL);
		return RESULT_OK;  // 0x4104c8: the line is given up, not tried again over a new connection
	}
	return RESULT_OK;
}

// --- macro detector ---

// OFFSET: 0x0040C915
// FUNCTION: fn_00496
CPackageItemTestLogDB::~CPackageItemTestLogDB()
{
}

// OFFSET: 0x0040CA2C
// FUNCTION: fn_00499
void CPackageItemTestLogDB::Init()
{
	m_MapName = "";
	m_CharacterID = 0;
	m_xPos = 0;
	m_yPos = 0;
	m_AccountName = "";
	m_CharacterName = "";
	m_IP = 0;
	m_PackageITID = 0;
	m_ITID = 0;
	m_Times = 0;
}

// OFFSET: 0x0040C9A9
// FUNCTION: fn_00498
void CPackageItemTestLogDB::SetLog(const char* in_MapName, const int in_CharacterID, const unsigned short in_xPos, const unsigned short in_yPos,
	const char* in_AccountName, const char* in_CharacterName, const unsigned long in_IP, const int in_PackageITID, const int in_ITID, const int in_Times)
{
	m_Key = _time32(NULL);
	m_MapName = in_MapName;
	m_CharacterID = in_CharacterID;
	m_xPos = in_xPos;
	m_yPos = in_yPos;
	m_AccountName = in_AccountName;
	m_CharacterName = in_CharacterName;
	m_IP = in_IP;
	m_PackageITID = in_PackageITID;
	m_ITID = in_ITID;
	m_Times = in_Times;
}

// OFFSET: 0x0040CA83
// FUNCTION: fn_00500
int CPackageItemTestLogDB::Operate(N3ODBCCtrl& in_ODBCCtrl)
{
	N3ODBCHandler handler(in_ODBCCtrl);
	if (!handler.isOK())
		return RESULT_FAIL;
	SQLINTEGER cbLong = 0;
	SQLINTEGER cbString = SQL_NTS;
	int serverID = g_serverInfo.GetLocalServerID();
	char IP[24];
	strcpy(IP, inet_ntoa(*reinterpret_cast<in_addr*>(&m_IP)));
	char* const packageName = g_itpMgr.GetItemName(m_PackageITID);
	char* const itemName = g_itpMgr.GetItemName(m_ITID);
	handler.BindParameter(1, SQL_C_SLONG, SQL_INTEGER, 0, &serverID, 0, NULL);
	handler.BindParameter(2, SQL_C_CHAR, SQL_VARCHAR, __max(1, m_MapName.length()), (SQLPOINTER)m_MapName.c_str(), 0, &cbString);
	handler.BindParameter(3, SQL_C_SHORT, SQL_SMALLINT, 0, &m_xPos, 0, NULL);
	handler.BindParameter(4, SQL_C_SHORT, SQL_SMALLINT, 0, &m_yPos, 0, NULL);
	handler.BindParameter(5, SQL_C_CHAR, SQL_VARCHAR, __max(1, m_AccountName.length()), (SQLPOINTER)m_AccountName.c_str(), 0, &cbString);
	handler.BindParameter(6, SQL_C_SLONG, SQL_INTEGER, 0, &m_CharacterID, 0, &cbLong);
	handler.BindParameter(7, SQL_C_CHAR, SQL_VARCHAR, __max(1, m_CharacterName.length()), (SQLPOINTER)m_CharacterName.c_str(), 0, &cbString);
	handler.BindParameter(8, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(IP)), IP, 0, &cbString);
	handler.BindParameter(9, SQL_C_SLONG, SQL_INTEGER, 0, &m_PackageITID, 0, NULL);
	if (packageName != NULL)
		handler.BindParameter(10, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(packageName)), packageName, 0, &cbString);
	else
		handler.BindParameter(10, SQL_C_CHAR, SQL_VARCHAR, strlen("unknwon"), (SQLPOINTER)"unknwon", 0, &cbString);
	handler.BindParameter(11, SQL_C_SLONG, SQL_INTEGER, 0, &m_ITID, 0, NULL);
	if (itemName != NULL)
		handler.BindParameter(12, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(itemName)), itemName, 0, &cbString);
	else
		handler.BindParameter(12, SQL_C_CHAR, SQL_VARCHAR, strlen("unknwon"), (SQLPOINTER)"unknwon", 0, &cbString);
	handler.BindParameter(13, SQL_C_SLONG, SQL_INTEGER, 0, &m_Times, 0, NULL);
	const SQLRETURN ret = handler.ExecDirect("{ call usp_add_PackageItemLog2(?,?,?,?,?,?,?,?,?,?,?,?,?) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		handler.OutputErrorString(ADL_SOURCE("CPackageItemTestLogDB.cpp"), 0x7e, NULL);
		return RESULT_FAIL;
	}
	return RESULT_OK;
}

CMacroDetectorLogDB::~CMacroDetectorLogDB()
{
}

// OFFSET: 0x0040BF61
// FUNCTION: fn_00483
void CMacroDetectorLogDB::Init()
{
	m_Type = 0;
	m_ReporterGID = 0;
	m_AID = 0;
	m_GID = 0;
	m_ImageID = 0;
	SecureZeroMemory(m_ReporterName, sizeof(m_ReporterName));
	SecureZeroMemory(m_Name, sizeof(m_Name));
	SecureZeroMemory(m_Answer, sizeof(m_Answer));
}

// OFFSET: 0x0040BE75
// FUNCTION: fn_00481
void CMacroDetectorLogDB::SetLog(int in_Type, int in_AID, int in_GID, const char* in_Name, int in_ImageID,
	const char* in_Answer, std::string, int, int)
{
	m_Key = static_cast<int>(time(NULL));
	m_Type = (unsigned char)in_Type;
	m_AID = in_AID;
	m_GID = in_GID;
	_snprintf_s(m_Name, sizeof(m_Name), _TRUNCATE, "%s", in_Name);
	m_ImageID = in_ImageID;
	_snprintf_s(m_Answer, sizeof(m_Answer), _TRUNCATE, "%s", in_Answer);
}

// OFFSET: 0x0040BEE9
// FUNCTION: fn_00482
void CMacroDetectorLogDB::SetReportLog(int in_ReporterGID, const char* in_ReporterName, int in_AID, int in_GID,
	const char* in_Name, int in_ImageID, std::string, int, int)
{
	m_Key = static_cast<int>(time(NULL));
	m_Type = 1;
	m_ReporterGID = in_ReporterGID;
	_snprintf_s(m_ReporterName, sizeof(m_ReporterName), _TRUNCATE, "%s", in_ReporterName);
	m_AID = in_AID;
	m_GID = in_GID;
	_snprintf_s(m_Name, sizeof(m_Name), _TRUNCATE, "%s", in_Name);
	m_ImageID = in_ImageID;
}

// OFFSET: 0x0040BFA0
// FUNCTION: fn_00484
int CMacroDetectorLogDB::Operate(N3ODBCCtrl& in_ODBCCtrl)
{
	N3ODBCHandler handler(in_ODBCCtrl);
	if (!handler.isOK())
		return RESULT_FAIL;
	int key = m_Key;
	SQLINTEGER nts = SQL_NTS;
	SQLINTEGER cbLong = 0;
	handler.BindParameter(1, SQL_C_UTINYINT, SQL_TINYINT, 0, &m_Type, 0, &cbLong);
	handler.BindParameter(2, SQL_C_SLONG, SQL_INTEGER, 0, &m_ReporterGID, 0, &cbLong);
	handler.BindParameter(3, SQL_C_CHAR, SQL_VARCHAR, 0x18, m_ReporterName, 0, &nts);
	handler.BindParameter(4, SQL_C_SLONG, SQL_INTEGER, 0, &m_AID, 0, &cbLong);
	handler.BindParameter(5, SQL_C_SLONG, SQL_INTEGER, 0, &m_GID, 0, &cbLong);
	handler.BindParameter(6, SQL_C_CHAR, SQL_VARCHAR, 0x18, m_Name, 0, &nts);
	handler.BindParameter(7, SQL_C_SLONG, SQL_INTEGER, 0, &m_ImageID, 0, &cbLong);
	handler.BindParameter(8, SQL_C_CHAR, SQL_VARCHAR, 0x10, m_Answer, 0, &nts);
	handler.BindParameter(9, SQL_C_LONG, SQL_INTEGER, 0, &key, 0, &cbLong);
	SQLRETURN ret = handler.ExecDirect("{ call usp_add_macrodetector_log( ?, ?, ?, ?, ?, ?, ?, ?, ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		handler.OutputErrorString(ADL_SOURCE("CMacroDetectorLogDB.cpp"), 0x88, NULL);
		return RESULT_FAIL;
	}
	return RESULT_OK;
}

// --- the Taiwanese cash shop ---
// These two write on a session of the pool "log", and a record that fails is given up; the others keep to the thread's
// connection and wait for it.

CTWSSCashDBLog::~CTWSSCashDBLog()
{
}

// OFFSET: 0x0040F215
// FUNCTION: fn_00574
void CTWSSCashDBLog::Init()
{
	m_ID = 0;
	m_ZSID = 0;
	m_MapName[0] = 0;
	m_AID = 0;
	m_AccountName[0] = 0;
	m_GID = 0;
	m_CharacterName[0] = 0;
	m_IP[0] = 0;
	m_X = 0;
	m_Y = 0;
	m_ShopName[0] = 0;
	m_UsedCash = 0;
	m_UsedPoint = 0;
	m_BeforeCash = 0;
	m_AfterCash = 0;
	m_BeforePoint = 0;
	m_AfterPoint = 0;
}

// OFFSET: 0x0040F1C6
// FUNCTION: fn_00573
void CTWSSCashDBLog::Set(__int64 in_ID, CPC* in_pPC, CCharacter* in_pShopNPC, int in_ITID, int in_Count, int in_UsedCash,
	int in_UsedPoint, int in_BeforeCash, int in_AfterCash, int in_BeforePoint, int in_AfterPoint)
{
	m_Key = static_cast<int>(time(NULL));
	m_ID = in_ID;
	SetShop(in_pShopNPC);
	SetPC(in_pPC);
	SetCash(in_UsedCash, in_UsedPoint, in_BeforeCash, in_AfterCash, in_BeforePoint, in_AfterPoint);
}

// OFFSET: 0x0040F573
// FUNCTION: fn_00576
void CTWSSCashDBLog::SetCash(int in_UsedCash, int in_UsedPoint, int in_BeforeCash, int in_AfterCash, int in_BeforePoint,
	int in_AfterPoint)
{
	m_UsedCash = in_UsedCash;
	m_UsedPoint = in_UsedPoint;
	m_BeforeCash = in_BeforeCash;
	m_AfterCash = in_AfterCash;
	m_BeforePoint = in_BeforePoint;
	m_AfterPoint = in_AfterPoint;
}

// OFFSET: 0x0040F5B0
// FUNCTION: fn_00577
void CTWSSCashDBLog::SetPC(CPC* in_pPC)
{
	m_ZSID = g_serverInfo.GetLocalServerID();
	if (in_pPC == NULL)
		return;
	const CharacterInfo& info = in_pPC->m_characterInfo;
	_snprintf_s(m_MapName, sizeof(m_MapName), _TRUNCATE, "%s", info.mapName);
	m_AID = info.accountID;
	_snprintf_s(m_AccountName, sizeof(m_AccountName), _TRUNCATE, "%s", info.accountName);
	m_GID = info.characterID;
	_snprintf_s(m_CharacterName, sizeof(m_CharacterName), _TRUNCATE, "%s", info.characterName);
	in_addr addr;
	addr.s_addr = in_pPC->m_ip;
	_snprintf_s(m_IP, sizeof(m_IP), _TRUNCATE, "%s", inet_ntoa(addr));
	in_pPC->GetParameterValue(VAR_CURXPOS, m_X);
	in_pPC->GetParameterValue(VAR_CURYPOS, m_Y);
}

// OFFSET: 0x0040F675
// FUNCTION: fn_00578
void CTWSSCashDBLog::SetShop(CCharacter* in_pShopNPC)
{
	if (in_pShopNPC != NULL)
		_snprintf_s(m_ShopName, sizeof(m_ShopName), _TRUNCATE, "%s", static_cast<CNPC*>(in_pShopNPC)->m_characterInfo.accountName);
	else
		_snprintf_s(m_ShopName, sizeof(m_ShopName), _TRUNCATE, "%s", "simple cash shop");
}

// OFFSET: 0x0040F269
// FUNCTION: fn_00575
int CTWSSCashDBLog::Operate(N3ODBCCtrl&)
{
	NODBCSessionHandler handler(DBNAME::log);
	int key = m_Key;
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbMapName = strlen(m_MapName);
	SQLINTEGER cbAccountName = strlen(m_AccountName);
	SQLINTEGER cbCharacterName = strlen(m_CharacterName);
	SQLINTEGER cbIP = strlen(m_IP);
	SQLINTEGER cbShopName = strlen(m_ShopName);
	SQLINTEGER cbID = sizeof(m_ID);
	handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &key, 0, &cbInt);
	handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT, sizeof(m_ID), 0, &m_ID, sizeof(m_ID), &cbID);
	handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &m_ZSID, 0, &cbInt);
	handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(m_MapName), 0, m_MapName, sizeof(m_MapName), &cbMapName);
	handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &m_AID, 0, &cbInt);
	handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(m_AccountName), 0, m_AccountName, sizeof(m_AccountName), &cbAccountName);
	handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &m_GID, 0, &cbInt);
	handler.BindParameter(8, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(m_CharacterName), 0, m_CharacterName, sizeof(m_CharacterName), &cbCharacterName);
	handler.BindParameter(9, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(m_IP), 0, m_IP, sizeof(m_IP), &cbIP);
	handler.BindParameter(10, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &m_X, 0, &cbInt);
	handler.BindParameter(11, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &m_Y, 0, &cbInt);
	handler.BindParameter(12, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(m_ShopName), 0, m_ShopName, sizeof(m_ShopName), &cbShopName);
	handler.BindParameter(13, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &m_UsedCash, 0, &cbInt);
	handler.BindParameter(14, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &m_UsedPoint, 0, &cbInt);
	handler.BindParameter(15, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &m_BeforeCash, 0, &cbInt);
	handler.BindParameter(16, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &m_AfterCash, 0, &cbInt);
	handler.BindParameter(17, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &m_BeforePoint, 0, &cbInt);
	handler.BindParameter(18, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &m_AfterPoint, 0, &cbInt);
	const SQLRETURN ret = handler.ExecDirect("{ call usp_add_cash_log( ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret && SQL_NO_DATA != ret)
	{
		handler.OutputErrorString(ADL_SOURCE("CTWSSCashDBLog.cpp"), 0x62, NULL);
		handler.Disconnect();
	}
	return RESULT_OK;
}

// OFFSET: 0x00714CE0
// FUNCTION: fn_19847
int CNprotectGameguardCSAuthDBLog::Operate(N3ODBCCtrl&)
{
	NODBCSessionHandler handler(DBNAME::log);
	char accountName[25] = {0};
	_snprintf_s(accountName, sizeof(accountName), _TRUNCATE, "%s", m_AccountName.c_str());
	char characterName[25] = {0};
	_snprintf_s(characterName, sizeof(characterName), _TRUNCATE, "%s", m_CharacterName.c_str());
	char IP[16] = {0};
	_snprintf_s(IP, sizeof(IP), _TRUNCATE, "%s", NIPAddapter(m_IP));
	int key = m_Key;
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbAccountName = strlen(accountName);
	SQLINTEGER cbCharacterName = strlen(characterName);
	SQLINTEGER cbIP = strlen(IP);
	handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &key, 0, &cbInt);
	handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &m_AID, 0, &cbInt);
	handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(accountName) - 1, 0, accountName, sizeof(accountName), &cbAccountName);
	handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &m_GID, 0, &cbInt);
	handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(characterName) - 1, 0, characterName, sizeof(characterName), &cbCharacterName);
	handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(IP) - 1, 0, IP, sizeof(IP), &cbIP);
	const SQLRETURN ret = handler.ExecDirect("{ call usp_add_nprotectgameguard_csauth_log( ?, ?, ?, ?, ?, ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret && SQL_NO_DATA != ret)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("CNprotectGameguardCSAuthDBLog.cpp", 0x44, "%s", handler.GetErrorString().c_str());
		handler.Disconnect();
	}
	return RESULT_OK;
}

CTWSSCashShopDBLog::~CTWSSCashShopDBLog()
{
}

// OFFSET: 0x0040F7AD
// FUNCTION: fn_00583
void CTWSSCashShopDBLog::Init()
{
	m_Type = TYPE_GIVEN;
	m_PurchaseID = 0;
	m_AID = 0;
	m_GID = 0;
	m_ITID = 0;
	m_ItemName[0] = 0;
	m_Count = 0;
	m_ItemUniqueID = 0;
	SecureZeroMemory(m_Slot, sizeof(m_Slot));
	m_RefiningLevel = 0;
}

// OFFSET: 0x0040F76B
// FUNCTION: fn_00582
void CTWSSCashShopDBLog::Set(int in_Type, __int64 in_PurchaseID, CPC* in_pPC, int in_Price, IVItItem* in_pItem)
{
	m_Key = static_cast<int>(time(NULL));
	m_Type = in_Type;
	m_PurchaseID = in_PurchaseID;
	m_Price = in_Price;
	SetPC(in_pPC);
	SetItem(in_pItem);
}

// OFFSET: 0x0040FA76
// FUNCTION: fn_00585
void CTWSSCashShopDBLog::SetItem(IVItItem* in_pItem)
{
	if (in_pItem == NULL)
		return;
	m_ITID = in_pItem->GetID();
	m_Count = 1;
	m_ItemUniqueID = in_pItem->GetUniqueIdentityNumV2();
	*(EQUIPSLOTINFO*)m_Slot = *(const EQUIPSLOTINFO*)((const char*)in_pItem + 8);  // IVItItem::m_slotInfo (protected)
	if (in_pItem->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
		m_RefiningLevel = in_pItem->GetRefiningLevel();
	CITP* const itp = g_itpMgr.GetITP(in_pItem->GetID());
	if (itp != NULL)
		_snprintf_s(m_ItemName, sizeof(m_ItemName), _TRUNCATE, "%s", itp->m_name);
}

// OFFSET: 0x0040FAFB
// FUNCTION: fn_00586
void CTWSSCashShopDBLog::SetPC(CPC* in_pPC)
{
	if (in_pPC == NULL)
		return;
	m_AID = in_pPC->GetAccountID();
	m_GID = in_pPC->GetCharacterID();
}

// OFFSET: 0x0040F7E5
// FUNCTION: fn_00584
int CTWSSCashShopDBLog::Operate(N3ODBCCtrl&)
{
	NODBCSessionHandler handler(DBNAME::log);
	int key = m_Key;
	SQLINTEGER cbInt = 0;
	int slot1 = m_Slot[0];
	int slot2 = m_Slot[1];
	int slot3 = m_Slot[2];
	int slot4 = m_Slot[3];
	SQLINTEGER cbPurchaseID = sizeof(m_PurchaseID);
	SQLINTEGER cbItemName = strlen(m_ItemName);
	SQLINTEGER cbItemUniqueID = sizeof(m_ItemUniqueID);
	handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &key, 0, &cbInt);
	handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT, sizeof(m_PurchaseID), 0, &m_PurchaseID, sizeof(m_PurchaseID), &cbPurchaseID);
	handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &m_Type, 0, &cbInt);
	handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &m_AID, 0, &cbInt);
	handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &m_GID, 0, &cbInt);
	handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &m_Price, 0, &cbInt);
	handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &m_ITID, 0, &cbInt);
	handler.BindParameter(8, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(m_ItemName), 0, m_ItemName, sizeof(m_ItemName), &cbItemName);
	handler.BindParameter(9, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &m_Count, 0, &cbInt);
	handler.BindParameter(10, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT, sizeof(m_ItemUniqueID), 0, &m_ItemUniqueID, sizeof(m_ItemUniqueID), &cbItemUniqueID);
	handler.BindParameter(11, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &slot1, 0, &cbInt);
	handler.BindParameter(12, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &slot2, 0, &cbInt);
	handler.BindParameter(13, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &slot3, 0, &cbInt);
	handler.BindParameter(14, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &slot4, 0, &cbInt);
	handler.BindParameter(15, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &m_RefiningLevel, 0, &cbInt);
	const SQLRETURN ret = handler.ExecDirect("{ call usp_add_cashshop_log( ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret && SQL_NO_DATA != ret)
	{
		handler.OutputErrorString(ADL_SOURCE("CTWSSCashShopDBLog.cpp"), 0x51, NULL);
		handler.Disconnect();
	}
	return RESULT_OK;
}

// --- the bank ---

CBankingLogDB::~CBankingLogDB()
{
}

// OFFSET: 0x0040931A
// FUNCTION: fn_00428
void CBankingLogDB::Init()
{
	m_AID = 0;
	m_GID = 0;
	m_Money = 0;
	m_Amount = 0;
	m_Balance = 0;
	m_Type = 0;
	SecureZeroMemory(m_MapName, sizeof(m_MapName));
}

// OFFSET: 0x0040927E
// FUNCTION: fn_00427
void CBankingLogDB::SetBankingLog(int in_AID, int in_GID, std::string in_MapName, int in_Money, int in_Amount,
	__int64 in_Balance, short in_Type, __int64)
{
	m_Key = static_cast<int>(time(NULL));
	m_AID = in_AID;
	m_GID = in_GID;
	memcpy_s(m_MapName, sizeof(m_MapName), in_MapName.c_str(), sizeof(m_MapName));
	m_Money = in_Money;
	m_Amount = in_Amount;
	m_Balance = in_Balance;
	m_Type = in_Type;
}

// OFFSET: 0x00409343
// FUNCTION: fn_00429
int CBankingLogDB::Operate(N3ODBCCtrl& in_ODBCCtrl)
{
	N3ODBCHandler handler(in_ODBCCtrl);
	if (!handler.isOK())
		return RESULT_FAIL;

	int key = m_Key;
	SQLINTEGER cbLong = 0;
	SQLINTEGER nts = SQL_NTS;
	handler.BindParameter(1, SQL_C_SLONG, SQL_INTEGER, 0, &m_AID, 0, &cbLong);
	handler.BindParameter(2, SQL_C_SLONG, SQL_INTEGER, 0, &m_GID, 0, &cbLong);
	handler.BindParameter(3, SQL_C_CHAR, SQL_VARCHAR, __max(1, strlen(m_MapName)), m_MapName, 0, &nts);
	handler.BindParameter(4, SQL_C_SLONG, SQL_INTEGER, 0, &m_Money, 0, &cbLong);
	handler.BindParameter(5, SQL_C_SLONG, SQL_INTEGER, 0, &m_Amount, 0, &cbLong);
	handler.BindParameter(6, SQL_C_SBIGINT, SQL_BIGINT, 0, &m_Balance, 0, &cbLong);
	handler.BindParameter(7, SQL_C_SHORT, SQL_TINYINT, 0, &m_Type, 0, &cbLong);
	handler.BindParameter(8, SQL_C_SLONG, SQL_INTEGER, 0, &key, 0, &cbLong);
	SQLRETURN ret = handler.ExecDirect("{ call usp_add_banking_log( ?, ?, ?, ?, ?, ?, ?, ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		handler.OutputErrorString(ADL_SOURCE("CBankingLogDB.cpp"), 0x54, NULL);
		return RESULT_FAIL;
	}
	return RESULT_OK;
}
