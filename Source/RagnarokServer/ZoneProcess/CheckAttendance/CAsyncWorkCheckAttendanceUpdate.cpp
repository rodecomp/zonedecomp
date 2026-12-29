// CAsyncWorkCheckAttendanceUpdate (ASB7, see the header).
#include "PC.h"  // first: winsock2.h before windows.h
#include "CAsyncWorkCheckAttendanceUpdate.h"

#include "CCheckAttendanceMgr.h"
#include "PACKET_ZC_CHECK_ATTENDANCE.h"
#include "CharacterMgr.h"
#include "ZoneEnums.h"
#include "ZoneProcessStuff.h"
#include "Rodex/CRodexMgr.h"
#include "NCriticalErrorLog.h"
#include "NODBCSession.h"
#include <stdio.h>

// OFFSET: 0x006E5CE8
// FUNCTION: fn_18723
CAsyncWorkCheckAttendanceUpdate::~CAsyncWorkCheckAttendanceUpdate()
{
}

// OFFSET: 0x006E5C8A
// FUNCTION: fn_18722
CAsyncWorkCheckAttendanceUpdate::CAsyncWorkCheckAttendanceUpdate() : NAsyncWork(WORKNAME::CheckAttendanceUpdate),
	m_AID(0), m_Date(0), m_Count(0), m_WaitID(0), m_isReward(false), m_Result(1)
{
}

// OFFSET: 0x006E5D8B
// FUNCTION: fn_18726
void CAsyncWorkCheckAttendanceUpdate::Reset()
{
	m_Result = 1;
	m_AID = 0;
	m_Date = 0;
	m_Count = 0;
	m_isReward = false;
	m_WaitID = 0;
}

// OFFSET: 0x006E5D4C
// FUNCTION: fn_18725
void CAsyncWorkCheckAttendanceUpdate::Init(int in_AID, int in_Date, int in_Count, bool in_isReward)
{
	m_Key = (unsigned long)in_AID;
	m_AID = in_AID;
	m_Date = in_Date;
	m_Count = in_Count;
	m_isReward = in_isReward;
	m_Result = 1;
	m_WaitID = CAsyncWorkIdentityMgr::GetObj()->GetID();
}

// OFFSET: 0x006E122F
// FUNCTION: fn_18567
unsigned int CAsyncWorkMgr::RequestCheckAttendanceUpdate(int in_AID, int in_Date, int in_Count, bool in_isReward)
{
	NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::CheckAttendanceUpdate);
	CAsyncWorkCheckAttendanceUpdate* const update = static_cast<CAsyncWorkCheckAttendanceUpdate*>(work.Get());
	if (update == NULL)
		return 0;
	update->Init(in_AID, in_Date, in_Count, in_isReward);
	CAsyncWorkMgr::GetObj()->Request(work);
	return update->GetWaitID();  // read once it is queued, as in the exe: the pool never frees a work
}

// OFFSET: 0x006E5F2D
// FUNCTION: fn_18728
bool CAsyncWorkCheckAttendanceUpdate::Operate()
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_AID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_Date, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_Count, 0, &cbInt);
	const SQLRETURN ret = Handler.ExecDirect(" { call usp_check_attendance_update( ?, ?, ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\checkattendance\\casyncworkcheckattendanceupdate.cpp", 0x47, "%s", Handler.GetErrorString().c_str());
			Handler.Disconnect();
		}
		m_Result = 1;
		return false;
	}
	m_Result = 0;
	return false;
}

// OFFSET: 0x006E5DA4
// FUNCTION: fn_18727
void CAsyncWorkCheckAttendanceUpdate::Answer()
{
	CPC* const pc = (CPC*)InstanceCCharacterMgr()->FindCharacter(m_AID, PC_TYPE);
	if (pc == NULL)
		return;
	const int waitID = pc->GetEffective(EFST_NOACTION_WAIT, 0);
	if (waitID == 0)
	{
		pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\checkattendance\\casyncworkcheckattendanceupdate.cpp", 0x5b, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\checkattendance\\casyncworkcheckattendanceupdate.cpp", 0x5c, "[EFST_NOACTION_WAIT] %d,%d,%d",
			pc->GetEffective(EFST_NOACTION_WAIT, 0), pc->GetEffective(EFST_NOACTION_WAIT, 1), pc->GetEffective(EFST_NOACTION_WAIT, 2));
		return;
	}
	if (waitID != (int)m_WaitID)
		return;
	pc->ResetEffective(EFST_NOACTION_WAIT, waitID);
	if (m_isReward != true)
		return;

	if (m_Result == 0)
	{
		const std::pair<int, int> reward = CCheckAttendanceMgr::GetObj()->GetReward(m_Count);
		if (reward.first == 0 || reward.second == 0)
			return;
		char title[0x33];
		char body[0x33];
		_snprintf(title, sizeof(title), "<NR><MSG>3456,%d</MSG>", m_Count);
		_snprintf(body, sizeof(body), "<MSG>3456,%d</MSG>", m_Count);
		RODEX_SYSTEM::CRoDexMgr::GetObj()->SendSystemMail(pc, "<MSG>3455</MSG>", title, body, reward.first, reward.second);

		PACKET_ZC_CHECK_ATTENDANCE packet;
		packet.PacketType = 0xaf0;
		packet.result = 0;
		packet.count = m_Count;
		pc->Send(sizeof(packet), (const char*)&packet);
	}
	else
	{
		PACKET_ZC_CHECK_ATTENDANCE packet;
		packet.PacketType = 0xaf0;
		packet.result = 1;
		packet.count = pc->m_attendanceCount;
		pc->Send(sizeof(packet), (const char*)&packet);
	}
}
