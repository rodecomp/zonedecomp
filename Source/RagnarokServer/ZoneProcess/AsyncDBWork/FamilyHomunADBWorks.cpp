// The homunculus and family works of ASB7 (see the header).
#include "PC.h"
#include "FamilyHomunADBWorks.h"

#include "CharacterMgr.h"
#include "HomunLog.h"
#include "NpcHomun.h"
#include "NCriticalErrorLog.h"
#include "NODBCSession.h"

#include "AdvancedDBLog/LogDBWorks.h"
#include <algorithm>
#include <vector>

namespace
{
enum { RESULT_OK = 0, RESULT_FAILED = 1 };

// OFFSET: 0x006CCA8F
// FUNCTION: fn_17997
std::vector<int> GetHoumunJobList()
{
	const int jobs[] = { 6048, 6049, 6050, 6051, 6052, 6001, 6002, 6003, 6004, 6005, 6006, 6007, 6008, 6009, 6010, 6011,
		6012, 6013, 6014, 6015, 6016 };
	std::vector<int> jobList;
	jobList.insert(jobList.end(), jobs, jobs + _countof(jobs));
	return jobList;
}

// OFFSET: 0x006CCB90
// FUNCTION: fn_18000
bool IsHomunJob(const int in_Job)
{
	// GLOBAL: gl_03464
	static const std::vector<int> jobList = GetHoumunJobList();
	return jobList.end() != std::find(jobList.begin(), jobList.end(), in_Job);
}
}

// OFFSET: 0x006CCA28
// FUNCTION: fn_17995
CInsertHomunADBWork::~CInsertHomunADBWork()
{
}

// --- CInsertHomunADBWork ---
// OFFSET: 0x006CC9BF
// FUNCTION: fn_17994
CInsertHomunADBWork::CInsertHomunADBWork() : NAsyncWork(WORKNAME::InsertHomun)
{
	m_Result = RESULT_FAILED;
	m_GID = 0;
	m_AID = 0;
	SecureZeroMemory(&m_Info, sizeof(m_Info));
}

// OFFSET: 0x006CCB6C
// FUNCTION: fn_17999
void CInsertHomunADBWork::Reset()
{
	m_Result = RESULT_FAILED;
	m_GID = 0;
	m_AID = 0;
	SecureZeroMemory(&m_Info, sizeof(m_Info));
}

// OFFSET: 0x006CCB16
// FUNCTION: fn_17998
void CInsertHomunADBWork::Init(const unsigned long in_AID, const unsigned long in_GID, const HOMUN_DBINFO* in_pInfo)
{
	m_Key = in_AID;
	m_GID = in_GID;
	m_AID = in_AID;
	memcpy_s(&m_Info, sizeof(m_Info), in_pInfo, sizeof(*in_pInfo));
}

// OFFSET: 0x006CCD4C
// FUNCTION: fn_18002
bool CInsertHomunADBWork::Operate()
{
	if (!IsHomunJob(m_Info.job))
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cinserthomunadbwork.cpp",
			0x64, "%s GID(%d) Job(%d)",
			"CInsertHomunADBWork::query", m_GID, m_Info.job);
		return false;
	}
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbChar = SQL_NTS;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(m_Info.name), 0, m_Info.name, 0, &cbChar);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_Info.modified, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &m_Info.clevel, 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &m_Info.job, 0, &cbInt);
	Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_Info.exp, 0, &cbInt);
	Handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &m_Info.SKPoint, 0, &cbInt);
	Handler.BindParameter(8, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_Info.hp, 0, &cbInt);
	Handler.BindParameter(9, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_Info.maxhp, 0, &cbInt);
	Handler.BindParameter(10, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &m_Info.sp, 0, &cbInt);
	Handler.BindParameter(11, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &m_Info.maxsp, 0, &cbInt);
	Handler.BindParameter(12, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &m_Info.accessory, 0, &cbInt);
	Handler.BindParameter(13, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &m_Info.Str, 0, &cbInt);
	Handler.BindParameter(14, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &m_Info.Agi, 0, &cbInt);
	Handler.BindParameter(15, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &m_Info.Vit, 0, &cbInt);
	Handler.BindParameter(16, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &m_Info.Int, 0, &cbInt);
	Handler.BindParameter(17, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &m_Info.Dex, 0, &cbInt);
	Handler.BindParameter(18, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &m_Info.Luk, 0, &cbInt);
	Handler.BindParameter(19, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_Info.bodystate, 0, &cbInt);
	Handler.BindParameter(20, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_Info.healthstate, 0, &cbInt);
	Handler.BindParameter(21, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_Info.effectstate, 0, &cbInt);
	Handler.BindParameter(22, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &m_Info.property, 0, &cbInt);
	Handler.BindParameter(23, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_Info.fullness, 0, &cbInt);
	int relation = (int)m_Info.relation;  // not times 100 here, as in ASB6
	Handler.BindParameter(24, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &relation, 0, &cbInt);
	const SQLRETURN ret = Handler.ExecDirect(
		"{call usp_homun_insert_info_2(?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cinserthomunadbwork.cpp", 0xa8, NULL);
		m_Result = RESULT_FAILED;
	}
	else
		m_Result = RESULT_OK;
	return false;
}

// OFFSET: 0x006CCC1D
// FUNCTION: fn_18001
void CInsertHomunADBWork::Answer()
{
	CPC* const pc = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(m_AID, 0));
	if (pc == NULL || m_GID != pc->GetCharacterID())
		return;
	if (m_Result != RESULT_OK)
	{
		pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cinserthomunadbwork.cpp",
			0xb9, 4, timeGetTime());
		return;
	}
	pc->m_pcBattle.SetHomunDBInfo(&m_Info);
	CNpcHomun* const homun = pc->m_pcBattle.GetMyHomun();
	if (homun == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cinserthomunadbwork.cpp",
			0xc1, "%s GID(%d) Job(%d)",
			"CInsertHomunADBWork::expost", m_GID, m_Info.job);
		return;
	}
	CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CHomunLogDB"));
	CHomunLogDB* homunLogDB = static_cast<CHomunLogDB*>(logWork.get());
	if (homunLogDB != NULL)
	{
		homunLogDB->SetHomunLog(homun, &m_Info, 0);
		CAdvancedDBLogMgr::GetObj()->Request(logWork);
	}
}

// OFFSET: 0x006CE2D0
// FUNCTION: fn_18043
CUpdateHomunADBWork::~CUpdateHomunADBWork()
{
}

// --- CUpdateHomunADBWork ---
// OFFSET: 0x006CE26C
// FUNCTION: fn_18042
CUpdateHomunADBWork::CUpdateHomunADBWork() : NAsyncWork(WORKNAME::UpdateHomun)
{
	m_GID = 0;
	m_Result = RESULT_FAILED;
	SecureZeroMemory(&m_Info, sizeof(m_Info));
}

// OFFSET: 0x006CE39F
// FUNCTION: fn_18046
void CUpdateHomunADBWork::Reset()
{
	m_GID = 0;
	m_Result = RESULT_FAILED;
	SecureZeroMemory(&m_Info, sizeof(m_Info));
}

// OFFSET: 0x006CE337
// FUNCTION: fn_18045
void CUpdateHomunADBWork::Init(const unsigned long in_AID, const unsigned long in_GID, const HOMUN_DBINFO in_Info)
{
	m_Key = in_AID;
	m_GID = in_GID;
	memcpy_s(&m_Info, sizeof(m_Info), &in_Info, sizeof(in_Info));
}

// OFFSET: 0x006CE3BD
// FUNCTION: fn_18047
bool CUpdateHomunADBWork::Operate()
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbChar = SQL_NTS;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_GID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(m_Info.name), 0, m_Info.name, 0, &cbChar);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_Info.modified, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &m_Info.clevel, 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &m_Info.job, 0, &cbInt);
	Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_Info.exp, 0, &cbInt);
	Handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &m_Info.SKPoint, 0, &cbInt);
	Handler.BindParameter(8, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_Info.hp, 0, &cbInt);
	Handler.BindParameter(9, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_Info.maxhp, 0, &cbInt);
	Handler.BindParameter(10, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &m_Info.sp, 0, &cbInt);
	Handler.BindParameter(11, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &m_Info.maxsp, 0, &cbInt);
	Handler.BindParameter(12, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &m_Info.accessory, 0, &cbInt);
	Handler.BindParameter(13, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &m_Info.Str, 0, &cbInt);
	Handler.BindParameter(14, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &m_Info.Agi, 0, &cbInt);
	Handler.BindParameter(15, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &m_Info.Vit, 0, &cbInt);
	Handler.BindParameter(16, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &m_Info.Int, 0, &cbInt);
	Handler.BindParameter(17, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &m_Info.Dex, 0, &cbInt);
	Handler.BindParameter(18, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_INTEGER, 0, 0, &m_Info.Luk, 0, &cbInt);
	Handler.BindParameter(19, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_Info.bodystate, 0, &cbInt);
	Handler.BindParameter(20, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_Info.healthstate, 0, &cbInt);
	Handler.BindParameter(21, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_Info.effectstate, 0, &cbInt);
	Handler.BindParameter(22, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_INTEGER, 0, 0, &m_Info.property, 0, &cbInt);
	Handler.BindParameter(23, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_Info.fullness, 0, &cbInt);
	int relation = (int)(m_Info.relation * 100.0f);
	Handler.BindParameter(24, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &relation, 0, &cbInt);
	const SQLRETURN ret = Handler.ExecDirect(
		"{call usp_homun_update_info_2(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cupdatehomunadbwork.cpp", 0x72, NULL);
		m_Result = RESULT_FAILED;
	}
	else
		m_Result = RESULT_OK;
	return false;
}

// OFFSET: 0x006C8BC7
// FUNCTION: fn_17895
CDeleteHomunADBWork::~CDeleteHomunADBWork()
{
}

// --- CDeleteHomunADBWork ---
// OFFSET: 0x006C8B75
// FUNCTION: fn_17894
CDeleteHomunADBWork::CDeleteHomunADBWork() : NAsyncWork(WORKNAME::DeleteHomun),
	m_Result(RESULT_FAILED), m_GID(0)
{
}

// OFFSET: 0x006C8C49
// FUNCTION: fn_17898
void CDeleteHomunADBWork::Reset()
{
	m_GID = 0;
	m_Result = RESULT_FAILED;
}

// OFFSET: 0x006C8C2B
// FUNCTION: fn_17897
void CDeleteHomunADBWork::Init(const unsigned long in_AID, const unsigned long in_GID)
{
	m_Key = in_AID;
	m_Result = RESULT_FAILED;
	m_GID = in_GID;
}

// OFFSET: 0x006C8C55
// FUNCTION: fn_17899
bool CDeleteHomunADBWork::Operate()
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_GID, 0, &cbInt);
	const SQLRETURN ret = Handler.ExecDirect("{call usp_homun_delete_info(?)}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cdeletehomunadbwork.cpp",
				0x37, NULL);
		m_Result = RESULT_FAILED;
	}
	else
		m_Result = RESULT_OK;
	return false;
}

// OFFSET: 0x006CD7E4
// FUNCTION: fn_18016
CNewDeleteFamilyADBWork::~CNewDeleteFamilyADBWork()
{
}

// --- CNewDeleteFamilyADBWork ---
// OFFSET: 0x006CD789
// FUNCTION: fn_18015
CNewDeleteFamilyADBWork::CNewDeleteFamilyADBWork() : NAsyncWork(WORKNAME::DeleteFamily),
	m_Result(RESULT_FAILED), m_AID(0), m_GID(0), m_FamilyIndex(0), m_isGift(false)
{
}

// OFFSET: 0x006CD875
// FUNCTION: fn_18019
void CNewDeleteFamilyADBWork::Reset()
{
	m_Result = RESULT_FAILED;
	m_AID = 0;
	m_GID = 0;
	m_FamilyIndex = 0;
	m_isGift = false;
}

// OFFSET: 0x006CD848
// FUNCTION: fn_18018
void CNewDeleteFamilyADBWork::Init(const unsigned long in_AID, const unsigned long in_GID, const int in_FamilyIndex,
	const bool in_isGift)
{
	m_Key = in_AID;
	m_AID = in_AID;
	m_GID = in_GID;
	m_FamilyIndex = in_FamilyIndex;
	m_isGift = in_isGift;
	m_Result = RESULT_FAILED;
}

// OFFSET: 0x006CD8C6
// FUNCTION: fn_18021
bool CNewDeleteFamilyADBWork::Operate()
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_FamilyIndex, 0, &cbInt);
	const SQLRETURN ret = Handler.ExecDirect("{ call usp_delete_family2( ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		m_Result = RESULT_FAILED;
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cnewdeletefamilyadbwork.cpp",
			0x3d, NULL);
	}
	else
		m_Result = RESULT_OK;
	return false;
}

// OFFSET: 0x006CD88B
// FUNCTION: fn_18020
void CNewDeleteFamilyADBWork::Answer()
{
	if (m_Result != RESULT_OK)
		return;
	CPC* const pc = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(m_AID, 0));
	if (pc != NULL && m_GID == pc->GetCharacterID())
		pc->OnBabyIndependence(m_isGift);
}
