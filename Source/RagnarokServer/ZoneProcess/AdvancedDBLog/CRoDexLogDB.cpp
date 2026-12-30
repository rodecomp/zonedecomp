#define _USE_32BIT_TIME_T
#include "AegisChanges.h"
#include "ItemLog.h"
#include "AdvancedDBLog/LogDBWorks.h"
#include "CMapInfoMgr.h"
#include "ITPMgr.h"
#include "NCriticalErrorLog.h"
#include <time.h>

// OFFSET: 0x0040FF22
// FUNCTION: fn_00596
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
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\adl(advanced database log)\\crodexlogdb.cpp", 0xaf,
			"call usp_add_RoDex_log(%I64d ,%d, %d, %d, %s, %d, %d, %s, %s, %s, %d, %I64d, %I64d, date,date, %u  )",
			m_MailID, m_Type, m_SenderAID, m_SenderGID, m_SenderName, m_ReceiverAID, m_ReceiverGID, m_ReceiverName,
			mapInfo.second.Name, itemName, (unsigned short)m_Item.Count, m_Item.UniqueID, m_Zeny, key);
		handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\adl(advanced database log)\\crodexlogdb.cpp", 0xc1, NULL);
		return RESULT_OK;
	}
	return RESULT_OK;
}
