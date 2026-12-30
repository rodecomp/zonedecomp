// The database works of the mail system RODEX (ASB7, see the header), in the order of the target.
#define _USE_32BIT_TIME_T  // time_t as the zone has it (CDateTime(long))
#include "PC.h"  // first: winsock2.h before windows.h
#include "RodexADBWorks.h"

#include "CharacterMgr.h"
#include "CRecycleARItemMgr.h"
#include "CZoneProcessLocalConfigMgr.h"
#include "GVar.h"
#include "ITP.h"
#include "ITPMgr.h"
#include "IVItItem.h"
#include "Player/Inventory/CReadBufferAddapter.h"
#include "Rodex/CRodexMgr.h"
#include "ZoneEnums.h"
#include "CDateTime.h"
#include "NCriticalErrorLog.h"
#include "NODBCSession.h"
#include "ServerInfo.h"
#include <stdlib.h>
#include <time.h>

using RODEX_SYSTEM::CRoDexMgr;
using RODEX_SYSTEM::MAIL_ACCOUNT;
using RODEX_SYSTEM::MAIL_NORMAL;
using RODEX_SYSTEM::MAIL_RETURNED;
using RODEX_SYSTEM::PACKET_ZC_RODEX_RESULT;

namespace
{
const int WAIT_EFFECT = 0x120;  // EFST_NOACTION_WAIT
const int MONOPOLY_RODEX = 4;
const __int64 MAX_ZENY = 0x7fffffff;

// m_Result of the works; names ours. The larger ones say why there is no mail and differ from work to work.
enum { RESULT_OK = 0, RESULT_DB_ERROR = 1 };
enum { ITEM_FORMAT_MIN = 5 };  // the oldest item DB format a mail may have
}

// the sum that goes with a mail's zeny, from its title's first four letters; name ours. In place in the target
#define RODEX_ZENY_CODE(zeny, title) \
	((zeny) ^ (__int64)abs((title)[2] * (title)[0] + (title)[1] * (title)[3]) ^ 0x2948d4fabI64)

#define RODEX_IS_ERROR(ret) (SQL_SUCCESS != (ret) && SQL_SUCCESS_WITH_INFO != (ret))

// --- CCharDBBringItemFromMail ---
// 0x6c594b
// OFFSET: 0x006C594B
// FUNCTION: fn_17813
bool CCharDBBringItemFromMail::Delete()
{
	m_Result = RESULT_OK;
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &m_MailID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_GID, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_TINYINT, SQL_TINYINT, 0, 0, &m_isReturn, 0, &cbInt);
	const SQLRETURN ret = Handler.ExecDirect("{call Usp_DeleteItemFromRoDex(?,?,?)}");
	if (RODEX_IS_ERROR(ret))
	{
		m_Result = RESULT_DB_ERROR;
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cchardbbringitemfrommail.cpp", 0x89, NULL);
	}
	return false;
}

// 0x6c5a30
// OFFSET: 0x006C5A30
// FUNCTION: fn_17814
bool CCharDBBringItemFromMail::Read()
{
	enum { RESULT_NO_ITEM = 2, RESULT_OLD_FORMAT = 3, RESULT_NO_MAIL = 5 };

	m_Result = RESULT_OK;
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &m_MailID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_GID, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_TINYINT, SQL_TINYINT, 0, 0, &m_isReturn, 0, &cbInt);
	m_ItemLength = SQL_NTS;
	Handler.BindCol(1, SQL_C_BINARY, m_Items, sizeof(m_Items), &m_ItemLength);
	SQLRETURN ret = Handler.ExecDirect("{call Usp_GetItemFromRoDex(?,?,?)}");
	if (RODEX_IS_ERROR(ret))
	{
		m_Result = RESULT_DB_ERROR;
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cchardbbringitemfrommail.cpp", 0x59, NULL);
		return false;
	}
	ret = Handler.Fetch();
	if (SQL_NO_DATA == ret)
	{
		m_Result = RESULT_NO_MAIL;
		return false;
	}
	if (RODEX_IS_ERROR(ret))
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cchardbbringitemfrommail.cpp", 0x71, NULL);
		m_Result = RESULT_DB_ERROR;
		return false;
	}
	if (m_ItemLength <= 0)
		m_Result = RESULT_NO_ITEM;
	const unsigned short version = *(unsigned short*)m_Items;
	if (version < ITEM_FORMAT_MIN)
		m_Result = RESULT_OLD_FORMAT;
	return false;
}

// 0x6c5b9a
// OFFSET: 0x006C5B9A
// FUNCTION: fn_17815
void CCharDBBringItemFromMail::Init(const __int64 in_MailID, const unsigned long in_AID, const unsigned long in_GID,
	const int in_Step, const bool in_isReturn)
{
	m_Key = in_AID;
	m_WaitID = CAsyncWorkIdentityMgr::GetObj()->GetID();
	m_AID = in_AID;
	m_GID = in_GID;
	m_MailID = in_MailID;
	m_isReturn = in_isReturn;
	m_Step = in_Step;
	m_ItemLength = 0;
	m_Result = RESULT_DB_ERROR;
	SecureZeroMemory(m_Items, sizeof(m_Items));
}

// 0x6c5c02
// OFFSET: 0x006C5C02
// FUNCTION: fn_17816
void CCharDBBringItemFromMail::Reset()
{
	m_Result = RESULT_DB_ERROR;
	m_AID = 0;
	m_GID = 0;
	m_MailID = 0;
	m_isReturn = false;
	m_ItemLength = 0;
	m_Step = 0;
	m_WaitID = 0;
}

// 0x6c5c2a
// OFFSET: 0x006C5C2A
// FUNCTION: fn_17817
void CCharDBBringItemFromMail::Answer()
{
	CPC* const pc = CCharacterMgr::GetObj()->FindPCByGID(m_GID);
	if (pc == NULL)
		return;
	const int wait = pc->GetEffective(WAIT_EFFECT, 0);
	if (wait == 0)
	{
		pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cchardbbringitemfrommail.cpp", 0x99, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cchardbbringitemfrommail.cpp", 0x9a, "[EFST_NOACTION_WAIT] %d,%d,%d",
			pc->GetEffective(WAIT_EFFECT, 0), pc->GetEffective(WAIT_EFFECT, 1), pc->GetEffective(WAIT_EFFECT, 2));
		pc->EndAsyncMonopolyProcess(MONOPOLY_RODEX);
		return;
	}
	if (wait != m_WaitID)
		return;
	pc->ResetEffective(WAIT_EFFECT, wait);
	if (m_Result == RESULT_OK)
		CRoDexMgr::GetObj()->OnBringItem(pc, this);
	else
	{
		pc->m_pcitemInventoryMgr.ResetReadMail();
		PACKET_ZC_RODEX_RESULT packet;
		packet.PacketType = 0x9f4;
		packet.id = m_MailID;
		packet.type = m_isReturn > 0 ? MAIL_RETURNED : MAIL_NORMAL;
		packet.result = 1;
		pc->Send(sizeof(packet), (const char*)&packet);
		pc->EndAsyncMonopolyProcess(MONOPOLY_RODEX);
	}
}

// 0x6c5d5a
// OFFSET: 0x006C5D5A
// FUNCTION: fn_17818
bool CCharDBBringItemFromMail::Operate()
{
	if (m_Step == STEP_READ)
		return this->Read();
	if (m_Step == STEP_DELETE)
		return this->Delete();
	return false;
}

// --- CCharDBCheckReceiveCharName ---
// 0x6c5e1e
// OFFSET: 0x006C5E1E
// FUNCTION: fn_17821
void CCharDBCheckReceiveCharName::Init(const unsigned long in_AID, const char* in_Name)
{
	m_Key = in_AID;
	m_AID = in_AID;
	strcpy_s(m_Name, sizeof(m_Name), in_Name);
	m_Result = RESULT_DB_ERROR;
	m_ReceiverGID = 0;
}

// 0x6c5e52
// OFFSET: 0x006C5E52
// FUNCTION: fn_17822
void CCharDBCheckReceiveCharName::Reset()
{
	m_AID = 0;
	m_ReceiverGID = 0;
	m_Result = RESULT_DB_ERROR;
}

// 0x6c5e62
// OFFSET: 0x006C5E62
// FUNCTION: fn_17823
void CCharDBCheckReceiveCharName::Answer()
{
	if (m_Result != RESULT_OK)
		return;
	CPC* const pc = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(m_AID, 0));
	if (pc != NULL)
		CRoDexMgr::GetObj()->SendReceiver(pc, m_ReceiverGID, m_Name, m_Job, m_Level);
}

// 0x6c5e9e
// OFFSET: 0x006C5E9E
// FUNCTION: fn_17824
bool CCharDBCheckReceiveCharName::Operate()
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbStr = SQL_NTS;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(m_Name), 0, m_Name, 0, &cbStr);
	SQLRETURN ret = Handler.ExecDirect("{call Usp_CheckReceiveCharName(?)}");
	if (RODEX_IS_ERROR(ret))
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cchardbcheckreceivecharname.cpp", 0x32, NULL);
		m_Result = RESULT_DB_ERROR;
		return false;
	}
	SQLINTEGER cbInt = 0;
	Handler.BindCol(1, SQL_C_SLONG, &m_ReceiverGID, sizeof(m_ReceiverGID), &cbInt);
	Handler.BindCol(2, SQL_C_SSHORT, &m_Job, sizeof(m_Job), &cbInt);
	Handler.BindCol(3, SQL_C_SSHORT, &m_Level, sizeof(m_Level), &cbInt);
	switch (Handler.Fetch())
	{
	case SQL_SUCCESS:
	case SQL_SUCCESS_WITH_INFO:
	case SQL_NO_DATA:
		m_Result = RESULT_OK;
		break;
	default:
		m_Result = RESULT_DB_ERROR;
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cchardbcheckreceivecharname.cpp", 0x48, NULL);
		break;
	}
	return false;
}

// --- CCharDBDeleteReturnRoDex ---
// 0x6c6076
// OFFSET: 0x006C6076
// FUNCTION: fn_17827
void CCharDBDeleteReturnRoDex::Init(const __int64 in_MailID, const unsigned long in_AID, const unsigned long in_GID)
{
	m_Key = in_AID;
	m_AID = in_AID;
	m_GID = in_GID;
	m_Result = RESULT_DB_ERROR;
	m_MailID = in_MailID;
}

// 0x6c60a3
// OFFSET: 0x006C60A3
// FUNCTION: fn_17828
void CCharDBDeleteReturnRoDex::Reset()
{
	m_Result = RESULT_DB_ERROR;
	m_AID = 0;
	m_GID = 0;
	m_MailID = 0;
}

// 0x6c60b9
// OFFSET: 0x006C60B9
// FUNCTION: fn_17829
void CCharDBDeleteReturnRoDex::Answer()
{
	if (m_Result == RESULT_OK)
		CRoDexMgr::GetObj()->SendDeleted(m_AID, MAIL_RETURNED, m_MailID);
}

// 0x6c60d6
// OFFSET: 0x006C60D6
// FUNCTION: fn_17830
bool CCharDBDeleteReturnRoDex::Operate()
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	m_Result = RESULT_OK;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &m_MailID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_GID, 0, &cbInt);
	const SQLRETURN ret = Handler.ExecDirect("{call Usp_DeleteReturnRoDex(?,?)}");
	if (RODEX_IS_ERROR(ret))
	{
		m_Result = RESULT_DB_ERROR;
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cchardbdeletereturnrodex.cpp", 0x35, NULL);
	}
	return false;
}

// OFFSET: 0x006C6477
// FUNCTION: fn_17838
CGetAllRoDex::~CGetAllRoDex()
{
}

// --- CGetAllRoDex ---
// 0x6c64ed
// OFFSET: 0x006C64ED
// FUNCTION: fn_17840
void CGetAllRoDex::Init(const unsigned long in_AID, const unsigned long in_GID, const __int64 in_ID,
	const __int64 in_ReturnedID, const __int64 in_AccountID)
{
	m_Key = in_AID;
	m_List.clear();
	m_AID = in_AID;
	m_GID = in_GID;
	m_ID = in_ID;
	m_ReturnedID = in_ReturnedID;
	m_Result = RESULT_DB_ERROR;
	m_AccountID = in_AccountID;
}

// 0x6c6540
// OFFSET: 0x006C6540
// FUNCTION: fn_17841
void CGetAllRoDex::Reset()
{
	m_Result = RESULT_DB_ERROR;
	m_AID = 0;
	m_GID = 0;
	m_ID = 0;
	m_ReturnedID = 0;
	m_AccountID = 0;
	m_List.clear();
}

// 0x6c6639
// OFFSET: 0x006C6639
// FUNCTION: fn_17846
void CGetAllRoDex::Answer()
{
	if (m_Result == RESULT_OK)
		CRoDexMgr::GetObj()->OnMailList(m_AID, m_List);
	else
		CRoDexMgr::GetObj()->OnMailListFailed(m_AID);
}

// 0x6c6660
// OFFSET: 0x006C6660
// FUNCTION: fn_17847
bool CGetAllRoDex::ReadCharacterMail()
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbStr = SQL_NTS;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &m_ID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_GID, 0, &cbInt);
	unsigned char zeny = 0;
	unsigned char item = 0;
	__int64 id = 0;
	unsigned char isRead = 0;
	char title[0x33] = { 0 };
	char sender[0x18] = { 0 };
	int expireSecs = 0;
	Handler.BindCol(1, SQL_C_UBIGINT, &id, 0, &cbInt);
	Handler.BindCol(2, SQL_C_CHAR, title, sizeof(title), &cbStr);
	Handler.BindCol(3, SQL_C_CHAR, sender, sizeof(sender), &cbStr);
	Handler.BindCol(4, SQL_C_UTINYINT, &isRead, 0, &cbInt);
	Handler.BindCol(5, SQL_C_UTINYINT, &zeny, 0, &cbInt);
	Handler.BindCol(6, SQL_C_UTINYINT, &item, 0, &cbInt);
	int senderAID = 0;  // name inferred: 0 in a mail of the zone
	Handler.BindCol(7, SQL_C_SLONG, &senderAID, 0, &cbInt);
	Handler.BindCol(8, SQL_C_SLONG, &expireSecs, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call Usp_GetAllRoDex(?,?)}");
	if (RODEX_IS_ERROR(ret))
	{
		m_Result = RESULT_DB_ERROR;
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cgetallrodex.cpp", 0x61, "%s", Handler.GetErrorString().c_str());
		return false;
	}
	for (;;)
	{
		sender[0] = 0;
		title[0] = 0;
		ret = Handler.Fetch();
		if (SQL_NO_DATA == ret)
			break;
		if (!RODEX_IS_ERROR(ret))
		{
			title[sizeof(title) - 1] = 0;
			sender[sizeof(sender) - 1] = 0;
			MAIL mail;
			mail.type = MAIL_NORMAL;
			mail.id = id;
			mail.isRead = isRead != 0;
			mail.sender = sender;
			mail.title = title;
			mail.expireSecs = expireSecs < 0 ? 0 : expireSecs;
			mail.flags = 0;
			if (zeny > 0)
				mail.flags |= FLAG_ZENY;
			if (item > 0)
				mail.flags |= FLAG_ITEM;
			if (senderAID == 0)
				mail.flags |= FLAG_NPC;
			mail.value = 0;
			m_List.push_back(mail);
			continue;
		}
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cgetallrodex.cpp", 0x86, "%s", Handler.GetErrorString().c_str());
		m_Result = RESULT_DB_ERROR;
		return false;
	}
	m_Result = RESULT_OK;
	return false;
}

// 0x6c6a32
// OFFSET: 0x006C6A32
// FUNCTION: fn_17848
bool CGetAllRoDex::ReadReturnedMail()
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbStr = SQL_NTS;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &m_ReturnedID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_GID, 0, &cbInt);
	unsigned char zeny = 0;
	unsigned char item = 0;
	__int64 id = 0;
	unsigned char isRead = 0;
	char title[0x33] = { 0 };
	char sender[0x18] = { 0 };
	int expireSecs = 0;
	Handler.BindCol(1, SQL_C_UBIGINT, &id, 0, &cbInt);
	Handler.BindCol(2, SQL_C_CHAR, title, sizeof(title), &cbStr);
	Handler.BindCol(3, SQL_C_CHAR, sender, sizeof(sender), &cbStr);
	Handler.BindCol(4, SQL_C_UTINYINT, &isRead, 0, &cbInt);
	Handler.BindCol(5, SQL_C_UTINYINT, &zeny, 0, &cbInt);
	Handler.BindCol(6, SQL_C_UTINYINT, &item, 0, &cbInt);
	int senderAID = 0;  // name inferred: 0 in a mail of the zone
	Handler.BindCol(7, SQL_C_SLONG, &senderAID, 0, &cbInt);
	Handler.BindCol(8, SQL_C_SLONG, &expireSecs, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call Usp_GetAllReturnRodex(?,?)}");
	if (RODEX_IS_ERROR(ret))
	{
		m_Result = RESULT_DB_ERROR;
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cgetallrodex.cpp", 0xb2, "%s", Handler.GetErrorString().c_str());
		return false;
	}
	for (;;)
	{
		sender[0] = 0;
		title[0] = 0;
		ret = Handler.Fetch();
		if (SQL_NO_DATA == ret)
			break;
		if (!RODEX_IS_ERROR(ret))
		{
			title[sizeof(title) - 1] = 0;
			sender[sizeof(sender) - 1] = 0;
			MAIL mail;
			mail.type = MAIL_RETURNED;
			mail.id = id;
			mail.isRead = isRead != 0;
			mail.sender = sender;
			mail.title = title;
			mail.expireSecs = expireSecs < 0 ? 0 : expireSecs;
			mail.flags = 0;
			if (zeny > 0)
				mail.flags |= FLAG_ZENY;
			if (item > 0)
				mail.flags |= FLAG_ITEM;
			if (senderAID == 0)
				mail.flags |= FLAG_NPC;
			mail.value = 0;
			m_List.push_back(mail);
			continue;
		}
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cgetallrodex.cpp", 0xd7, "%s", Handler.GetErrorString().c_str());
		m_Result = RESULT_DB_ERROR;
		return false;
	}
	m_Result = RESULT_OK;
	return false;
}

// 0x6c6e08
// OFFSET: 0x006C6E08
// FUNCTION: fn_17849
bool CGetAllRoDex::ReadAccountMail()
{
	if (!CRoDexMgr::GetObj()->IsUseGlobalDB())
		return false;
	NODBCSessionHandler Handler(DBNAME::global);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbStr = SQL_NTS;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &m_AccountID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_AID, 0, &cbInt);
	unsigned char isRead = 0;
	unsigned char zeny = 0;
	__int64 id = 0;
	unsigned char item = 0;
	char title[0x33] = { 0 };
	char sender[0x18] = { 0 };
	int expireSecs = 0;
	int value = 0;
	Handler.BindCol(1, SQL_C_UBIGINT, &id, 0, &cbInt);
	Handler.BindCol(2, SQL_C_CHAR, title, sizeof(title), &cbStr);
	Handler.BindCol(3, SQL_C_CHAR, sender, sizeof(sender), &cbStr);
	Handler.BindCol(4, SQL_C_UTINYINT, &isRead, 0, &cbInt);
	Handler.BindCol(5, SQL_C_UTINYINT, &zeny, 0, &cbInt);
	Handler.BindCol(6, SQL_C_UTINYINT, &item, 0, &cbInt);
	Handler.BindCol(7, SQL_C_SLONG, &expireSecs, 0, &cbInt);
	Handler.BindCol(8, SQL_C_SLONG, &value, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call Usp_GetAllRoDex2(?,?)}");
	if (RODEX_IS_ERROR(ret))
	{
		m_Result = RESULT_DB_ERROR;
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cgetallrodex.cpp", 0x111, NULL);
		return false;
	}
	for (;;)
	{
		title[0] = 0;
		sender[0] = 0;
		ret = Handler.Fetch();
		if (SQL_NO_DATA == ret)
			break;
		if (!RODEX_IS_ERROR(ret))
		{
			title[sizeof(title) - 1] = 0;
			sender[sizeof(sender) - 1] = 0;
			MAIL mail;
			mail.type = MAIL_ACCOUNT;
			mail.id = id;
			mail.isRead = isRead != 0;
			mail.sender = sender;
			mail.title = title;
			mail.expireSecs = expireSecs < 0 ? 0 : expireSecs;
			mail.flags = 0;
			if (zeny > 0)
				mail.flags |= FLAG_ZENY;
			if (item > 0)
				mail.flags |= FLAG_ITEM;
			mail.value = value;
			m_List.push_back(mail);
			continue;
		}
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cgetallrodex.cpp", 0x138, NULL);
		m_Result = RESULT_DB_ERROR;
		return false;
	}
	m_Result = RESULT_OK;
	return false;
}

// 0x6c7179
// OFFSET: 0x006C7179
// FUNCTION: fn_17850
bool CGetAllRoDex::Operate()
{
	if (this->ReadCharacterMail() == true)
		return true;
	if (m_Result != RESULT_OK)
		return false;
	if (this->ReadReturnedMail() == true)
		return true;
	if (m_Result != RESULT_OK)
		return false;
	if (this->ReadAccountMail() == true)
		return true;
	return false;
}

// OFFSET: 0x006C71AF
// FUNCTION: fn_17851
CCharDBGetCntUnReadRoDex::CCharDBGetCntUnReadRoDex()
	: NAsyncWork(WORKNAME::CharDBGetCntUnReadRodex), m_Result(1), m_AID(0), m_GID(0), m_Count(0)
{
}

// 0x6c725e
// OFFSET: 0x006C725E
// FUNCTION: fn_17853
void CCharDBGetCntUnReadRoDex::Init(const unsigned long in_AID, const unsigned long in_GID)
{
	m_Key = in_AID;
	m_AID = in_AID;
	m_GID = in_GID;
	m_Count = 0;
	m_Result = RESULT_DB_ERROR;
}

// 0x6c7283
// OFFSET: 0x006C7283
// FUNCTION: fn_17854
void CCharDBGetCntUnReadRoDex::Reset()
{
	m_Result = RESULT_DB_ERROR;
	m_Count = 0;
	m_AID = 0;
	m_GID = 0;
}

// 0x6c7296
// OFFSET: 0x006C7296
// FUNCTION: fn_17855
void CCharDBGetCntUnReadRoDex::Answer()
{
	if (m_Result == RESULT_OK)
		CRoDexMgr::GetObj()->OnUnread(m_AID, m_Count);
}

// 0x6c72ae
// OFFSET: 0x006C72AE
// FUNCTION: fn_17856
bool CCharDBGetCntUnReadRoDex::Operate()
{
	int count = 0;
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_GID, sizeof(m_GID), &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call usp_GetCntUnReadRoDex(?)}");
	if (RODEX_IS_ERROR(ret))
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cchardbgetcntunreadrodex.cpp", 0x34, NULL);
		m_Result = RESULT_DB_ERROR;
		return false;
	}
	Handler.BindCol(1, SQL_C_SLONG, &count, sizeof(count), &cbInt);
	switch (Handler.Fetch())
	{
	case SQL_SUCCESS:
	case SQL_SUCCESS_WITH_INFO:
	case SQL_NO_DATA:
		m_Result = RESULT_OK;
		m_Count = count;
		break;
	default:
		m_Result = RESULT_DB_ERROR;
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cchardbgetcntunreadrodex.cpp", 0x48, NULL);
		break;
	}
	return false;
}

// OFFSET: 0x006C73A8
// FUNCTION: fn_17857
CCharDBRemoveZenyFromRoDex::CCharDBRemoveZenyFromRoDex()
	: NAsyncWork(WORKNAME::CharDBGetRemoveZenyFromRoDex), m_Result(1), m_AID(0), m_GID(0), m_MailID(0), m_Zeny(0),
	m_isReturn(false), m_WaitID(0)
{
}

// 0x6c7466
// OFFSET: 0x006C7466
// FUNCTION: fn_17859
void CCharDBRemoveZenyFromRoDex::Init(const __int64 in_MailID, const unsigned long in_AID, const unsigned long in_GID,
	const __int64 in_Zeny, const bool in_isReturn)
{
	m_Key = in_AID;
	m_WaitID = CAsyncWorkIdentityMgr::GetObj()->GetID();
	m_AID = in_AID;
	m_GID = in_GID;
	m_MailID = in_MailID;
	m_Zeny = in_Zeny;
	m_Result = RESULT_DB_ERROR;
	m_isReturn = in_isReturn;
}

// 0x6c74b9
// OFFSET: 0x006C74B9
// FUNCTION: fn_17860
void CCharDBRemoveZenyFromRoDex::Reset()
{
	m_Result = RESULT_DB_ERROR;
	m_AID = 0;
	m_GID = 0;
	m_MailID = 0;
	m_Zeny = 0;
	m_isReturn = false;
	m_WaitID = 0;
}

// 0x6c74db
// OFFSET: 0x006C74DB
// FUNCTION: fn_17861
void CCharDBRemoveZenyFromRoDex::Answer()
{
	CPC* const pc = CCharacterMgr::GetObj()->FindPCByGID(m_GID);
	if (pc == NULL)
		return;
	pc->EndAsyncMonopolyProcess(MONOPOLY_RODEX);
	const int wait = pc->GetEffective(WAIT_EFFECT, 0);
	if (wait == 0)
	{
		pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cchardbremovezenyfromrodex.cpp", 0x5f, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cchardbremovezenyfromrodex.cpp", 0x60, "[EFST_NOACTION_WAIT] %d,%d",
			pc->GetEffective(WAIT_EFFECT, 0), pc->GetEffective(WAIT_EFFECT, 1));
		return;
	}
	if (wait != m_WaitID)
		return;
	if (m_Result == RESULT_OK)
	{
		if (m_isReturn > 0)
			CRoDexMgr::GetObj()->GiveZeny(pc, m_MailID, m_Zeny, MAIL_RETURNED);
		else
			CRoDexMgr::GetObj()->GiveZeny(pc, m_MailID, m_Zeny, MAIL_NORMAL);
	}
	else
	{
		PACKET_ZC_RODEX_RESULT packet = { 0 };
		packet.PacketType = 0x9f2;
		packet.result = 1;
		pc->Send(sizeof(packet), (const char*)&packet);
	}
	pc->ResetEffective(WAIT_EFFECT, wait);
}

// 0x6c75f1
// OFFSET: 0x006C75F1
// FUNCTION: fn_17862
bool CCharDBRemoveZenyFromRoDex::Operate()
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &m_MailID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_GID, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_TINYINT, 0, 0, &m_isReturn, 0, &cbInt);
	const SQLRETURN ret = Handler.ExecDirect("{call Usp_RemoveZenyFromRoDex(?,?,?)}");
	m_Result = RESULT_OK;
	if (RODEX_IS_ERROR(ret))
	{
		m_Result = RESULT_DB_ERROR;
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cchardbremovezenyfromrodex.cpp", 0x4b, NULL);
	}
	return false;
}

// --- CCharDBWriteRoDexNpc ---
// 0x6c79e2
// OFFSET: 0x006C79E2
// FUNCTION: fn_17871
void CCharDBWriteRoDexNpc::AddLogItem(const CRoDexLogDB::ITEM& in_Item)
{
	m_ItemList.push_back(in_Item);
}

// 0x6c79f1
// OFFSET: 0x006C79F1
// FUNCTION: fn_17872
void CCharDBWriteRoDexNpc::Init(const unsigned long in_ReceiverGID, const char* in_ReceiverName, const __int64 in_Zeny,
	const char* in_Sender, const int in_MapID, const char* in_Title, const char* in_Body)
{
	m_MailID = 0;
	m_Flags |= FLAG_NPC;
	m_SenderAID = 0;
	m_SenderGID = 0;
	m_ReceiverAID = 0;
	m_ReceiverGID = in_ReceiverGID;
	m_Zeny = in_Zeny;
	m_WaitID = 0;
	m_MapID = in_MapID;
	SecureZeroMemory(&m_SendTime, sizeof(m_SendTime));
	SecureZeroMemory(&m_ExpireTime, sizeof(m_ExpireTime));
	strncpy_s(m_ReceiverName, sizeof(m_ReceiverName), in_ReceiverName, _TRUNCATE);
	strncpy_s(m_SenderName, sizeof(m_SenderName), in_Sender, _TRUNCATE);
	strncpy_s(m_Title, sizeof(m_Title), in_Title, _TRUNCATE);
	strncpy_s(m_Body, sizeof(m_Body), in_Body, _TRUNCATE);
	m_pItemBuffer->Init();
	m_ItemList.clear();
	m_Result = RESULT_DB_ERROR;
}

// 0x6c7abd
// FOLDED: fn_17873
void CCharDBWriteRoDexNpc::Reset()
{
	m_MailID = 0;
	m_Flags = 0;
	m_SenderAID = 0;
	m_SenderGID = 0;
	m_ReceiverAID = 0;
	m_ReceiverGID = 0;
	m_Zeny = 0;
	m_WaitID = 0;
	m_pItemBuffer->Init();
	m_Result = RESULT_DB_ERROR;
	m_ItemList.clear();
	SecureZeroMemory(&m_SendTime, sizeof(m_SendTime));
	SecureZeroMemory(&m_ExpireTime, sizeof(m_ExpireTime));
}

// 0x6c7b24: tells the receiver, and logs the mail
// OFFSET: 0x006C7B24
// FUNCTION: fn_17874
void CCharDBWriteRoDexNpc::Answer()
{
	unsigned char type = 1;
	if (m_Result != RESULT_OK)
	{
		m_MailID = 0;
		type = 0;
		CDateTime now(time(NULL));
		m_SendTime = m_ExpireTime = now;
	}
	else
	{
		CCharacter* const receiver = CCharacterMgr::GetObj()->FindCharacter(m_ReceiverAID, 0);
		if (receiver != NULL)
		{
#pragma pack(push, 1)
			struct PACKET_ZC_NOTIFY_UNREADMAIL  // name ours
			{
				short PacketType;
				bool bUnread;
			} packet;
#pragma pack(pop)
			packet.PacketType = 0x9e7;
			packet.bUnread = true;
			receiver->Send(sizeof(packet), (const char*)&packet);
		}
	}
	if (m_Flags == 0)
	{
		CLogDBWorkPtr work = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CRoDexLogDB"));
		CRoDexLogDB* const log = static_cast<CRoDexLogDB*>(work.get());
		if (log != NULL)
		{
			log->Set(m_MailID, m_SenderAID, m_SenderGID, m_ReceiverAID, m_ReceiverGID, m_SenderName, m_ReceiverName, m_MapID, type,
				m_SendTime, m_ExpireTime);
			CAdvancedDBLogMgr::GetObj()->Request(work);
		}
	}
	else
	{
		if (m_Flags & FLAG_ITEM)
		{
			for (std::vector<CRoDexLogDB::ITEM>::const_iterator iter = m_ItemList.begin(); iter != m_ItemList.end(); ++iter)
			{
				CLogDBWorkPtr work = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CRoDexLogDB"));
				CRoDexLogDB* const log = static_cast<CRoDexLogDB*>(work.get());
				if (log != NULL)
				{
					log->Set(m_MailID, m_SenderAID, m_SenderGID, m_ReceiverAID, m_ReceiverGID, m_SenderName, m_ReceiverName, m_MapID, type,
						m_SendTime, m_ExpireTime, *iter);
					CAdvancedDBLogMgr::GetObj()->Request(work);
				}
			}
		}
		if (m_Flags & FLAG_ZENY)
		{
			CLogDBWorkPtr work = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CRoDexLogDB"));
			CRoDexLogDB* const log = static_cast<CRoDexLogDB*>(work.get());
			if (log != NULL)
			{
				log->Set(m_MailID, m_SenderAID, m_SenderGID, m_ReceiverAID, m_ReceiverGID, m_SenderName, m_ReceiverName, m_MapID, type,
					m_SendTime, m_ExpireTime, m_Zeny);
				CAdvancedDBLogMgr::GetObj()->Request(work);
			}
		}
	}
}

// 0x6c7deb
// OFFSET: 0x006C7DEB
// FUNCTION: fn_17875
bool CCharDBWriteRoDexNpc::Operate()
{
	m_Result = RESULT_DB_ERROR;
	NODBCSessionHandler Handler(DBNAME::character);
	__int64 zenyCode = 0;
	m_Flags = 0;
	if (m_Zeny > 0)
	{
		m_Flags = FLAG_ZENY;
		zenyCode = RODEX_ZENY_CODE(m_Zeny, m_Title);
	}
	std::string query("{call Usp_WriteRoDexNpc(?,?,?,?,?,?,?");
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbStr = SQL_NTS;
	SQLINTEGER cbItem = m_pItemBuffer->GetSize();
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(m_ReceiverName), 0, m_ReceiverName, 0, &cbStr);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(m_SenderName), 0, m_SenderName, 0, &cbStr);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_SenderAID, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_SenderGID, 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(m_Title), 0, m_Title, 0, &cbStr);
	Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(m_Body), 0, m_Body, 0, &cbStr);
	Handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &zenyCode, 0, &cbInt);
	SQLUSMALLINT number;
	if (m_Zeny > 0)
	{
		Handler.BindParameter(8, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &m_Zeny, 0, &cbInt);
		query += ",?";
		number = 9;
	}
	else
	{
		query += ",NULL";
		number = 8;
	}
	if (m_pItemBuffer->GetSize() > 0)
	{
		m_Flags |= FLAG_ITEM;
		Handler.BindParameter(number, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_VARBINARY, m_pItemBuffer->GetSize(), 0,
			(SQLPOINTER)m_pItemBuffer->GetDataPtr(), 0, &cbItem);
		query += ",?)}";
	}
	else
		query += ",NULL)}";
	SQLRETURN ret = Handler.ExecDirect(query);
	if (RODEX_IS_ERROR(ret))
	{
		m_Result = RESULT_DB_ERROR;
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cchardbwriterodexnpc.cpp", 0xa4, NULL);
		return false;
	}
	Handler.BindCol(1, SQL_C_UBIGINT, &m_MailID, 8, &cbInt);
	Handler.BindCol(2, SQL_C_LONG, &m_ReceiverAID, 4, &cbInt);
	Handler.BindCol(3, SQL_C_LONG, &m_ReceiverGID, 4, &cbInt);
	Handler.BindCol(4, SQL_C_TYPE_TIMESTAMP, &m_SendTime, 8, &cbInt);
	Handler.BindCol(5, SQL_C_TYPE_TIMESTAMP, &m_ExpireTime, 8, &cbInt);
	while (true)
	{
		ret = Handler.Fetch();
		if (SQL_NO_DATA == ret)
			break;
		if (RODEX_IS_ERROR(ret))
		{
			m_Result = RESULT_DB_ERROR;
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cchardbwriterodexnpc.cpp", 0xb9, NULL);
			return false;
		}
	}
	if (m_ReceiverAID > 0)
		m_Result = RESULT_OK;
	return false;
}

// --- CCharDBWriteRoDexStoreAssistant ---
// 0x6c82bc
// OFFSET: 0x006C82BC
// FUNCTION: fn_17880
void CCharDBWriteRoDexStoreAssistant::AddLogItem(const CRoDexLogDB::ITEM& in_Item)
{
	m_ItemList.push_back(in_Item);
}

// 0x6c82cb: the last mail's m_ReceiverAID and m_Zeny stay
// OFFSET: 0x006C82CB
// FUNCTION: fn_17881
void CCharDBWriteRoDexStoreAssistant::Init(const int in_AssistantAID, const int in_ReceiverGID, const int in_MapID,
	const char* in_Title)
{
	m_MailID = 0;
	SecureZeroMemory(&m_SendTime, sizeof(m_SendTime));
	SecureZeroMemory(&m_ExpireTime, sizeof(m_ExpireTime));
	m_ReceiverName[0] = 0;
	m_pItemBuffer->Init();
	m_ItemList.clear();
	m_Key = (unsigned int)in_AssistantAID;
	m_AssistantAID = in_AssistantAID;
	m_ReceiverGID = in_ReceiverGID;
	m_MapID = in_MapID;
	strcpy_s(m_Title, sizeof(m_Title), in_Title);
	m_Result = RESULT_DB_ERROR;
}

// 0x6c834c
// OFFSET: 0x006C834C
// FUNCTION: fn_17882
void CCharDBWriteRoDexStoreAssistant::Reset()
{
	m_Zeny = 0;
	m_AssistantAID = 0;
	m_MailID = 0;
	m_ReceiverGID = 0;
	m_ReceiverName[0] = 0;
	m_pItemBuffer->Init();
	m_Result = RESULT_DB_ERROR;
	m_ItemList.clear();
	SecureZeroMemory(&m_SendTime, sizeof(m_SendTime));
	SecureZeroMemory(&m_ExpireTime, sizeof(m_ExpireTime));
}

// 0x6c83aa
// OFFSET: 0x006C83AA
// FUNCTION: fn_17883
void CCharDBWriteRoDexStoreAssistant::SetBody(const char* in_Body)
{
	strcpy_s(m_Body, sizeof(m_Body), in_Body);
}

// 0x6c83c8
// OFFSET: 0x006C83C8
// FUNCTION: fn_17884
void CCharDBWriteRoDexStoreAssistant::SetZeny(const __int64 in_Zeny)
{
	m_Zeny = in_Zeny;
}

// 0x6c83db: the receiver's effect ends, and the items and zeny are logged
// OFFSET: 0x006C83DB
// FUNCTION: fn_17885
void CCharDBWriteRoDexStoreAssistant::Answer()
{
	unsigned char type = 1;
	if (m_Result != RESULT_OK)
	{
		m_MailID = 0;
		type = 0;
		CDateTime now(time(NULL));
		m_SendTime = m_ExpireTime = now;
	}
	else
	{
		CCharacter* const receiver = CCharacterMgr::GetObj()->FindCharacter(m_ReceiverAID, 0);
		if (receiver != NULL)
			receiver->ResetEffective(EFST_GET_CNT_UNREAD_RODEX_CHARDB, 0);
	}
	for (std::vector<CRoDexLogDB::ITEM>::const_iterator iter = m_ItemList.begin(); iter != m_ItemList.end(); ++iter)
	{
		CLogDBWorkPtr work = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CRoDexLogDB"));
		CRoDexLogDB* const log = static_cast<CRoDexLogDB*>(work.get());
		if (log != NULL)
		{
			log->Set(m_MailID, m_ReceiverAID, m_ReceiverGID, m_ReceiverAID, m_ReceiverGID, "Store Arbeit", m_ReceiverName, m_MapID, type,
				m_SendTime, m_ExpireTime, *iter);
			CAdvancedDBLogMgr::GetObj()->Request(work);
		}
	}
	if (m_Zeny > 0)
	{
		CLogDBWorkPtr work = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CRoDexLogDB"));
		CRoDexLogDB* const log = static_cast<CRoDexLogDB*>(work.get());
		if (log != NULL)
		{
			log->Set(m_MailID, m_ReceiverAID, m_ReceiverGID, m_ReceiverAID, m_ReceiverGID, "Store Arbeit", m_ReceiverName, m_MapID, type,
				m_SendTime, m_ExpireTime, m_Zeny);
			CAdvancedDBLogMgr::GetObj()->Request(work);
		}
	}
}

// 0x6c85ea
// OFFSET: 0x006C85EA
// FUNCTION: fn_17886
bool CCharDBWriteRoDexStoreAssistant::Operate()
{
	m_Result = RESULT_DB_ERROR;
	NODBCSessionHandler Handler(DBNAME::character);
	std::string query("{call Usp_WriteRoDexStoreAssistant(?,?,?,");
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbStr = SQL_NTS;
	SQLINTEGER cbItem = m_pItemBuffer->GetSize();
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_ReceiverGID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(m_Title), 0, m_Title, 0, &cbStr);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(m_Body), 0, m_Body, 0, &cbStr);
	SQLUSMALLINT number;
	__int64 zenyCode = 0;
	if (m_Zeny > 0)
	{
		query += "?,?,";
		zenyCode = RODEX_ZENY_CODE(m_Zeny, m_Title);
		Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &zenyCode, 0, &cbInt);
		Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &m_Zeny, 0, &cbInt);
		number = 6;
	}
	else
	{
		query += "0,NULL,";
		number = 4;
	}
	if (m_pItemBuffer->GetSize() > 0)
	{
		query += "?)}";
		Handler.BindParameter(number, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_VARBINARY, m_pItemBuffer->GetSize(), 0,
			(SQLPOINTER)m_pItemBuffer->GetDataPtr(), 0, &cbItem);
	}
	else
		query += "NULL)}";
	SQLRETURN ret = Handler.ExecDirect(query);
	if (RODEX_IS_ERROR(ret))
	{
		m_Result = RESULT_DB_ERROR;
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cchardbwriterodexstoreassistant.cpp", 0x94, NULL);
		return false;
	}
	Handler.BindCol(1, SQL_C_UBIGINT, &m_MailID, 8, &cbInt);
	Handler.BindCol(2, SQL_C_LONG, &m_ReceiverAID, 4, &cbInt);
	Handler.BindCol(3, SQL_C_LONG, &m_ReceiverGID, 4, &cbInt);
	Handler.BindCol(4, SQL_C_CHAR, m_ReceiverName, sizeof(m_ReceiverName), &cbStr);
	Handler.BindCol(5, SQL_C_TYPE_TIMESTAMP, &m_SendTime, 8, &cbInt);
	Handler.BindCol(6, SQL_C_TYPE_TIMESTAMP, &m_ExpireTime, 8, &cbInt);
	while (true)
	{
		ret = Handler.Fetch();
		if (SQL_NO_DATA == ret)
			break;
		if (RODEX_IS_ERROR(ret))
		{
			m_Result = RESULT_DB_ERROR;
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cchardbwriterodexstoreassistant.cpp", 0xaa, NULL);
			return false;
		}
	}
	if (m_ReceiverAID > 0)
		m_Result = RESULT_OK;
	return false;
}

// --- CGlobalDBDeleteRoDex ---
// 0x6c90f2
// OFFSET: 0x006C90F2
// FUNCTION: fn_17909
void CGlobalDBDeleteRoDex::Init(const __int64 in_MailID, const unsigned long in_AID)
{
	m_Key = in_AID;
	m_AID = in_AID;
	m_Result = RESULT_DB_ERROR;
	m_MailID = in_MailID;
}

// 0x6c9119
// OFFSET: 0x006C9119
// FUNCTION: fn_17910
void CGlobalDBDeleteRoDex::Reset()
{
	m_Result = RESULT_DB_ERROR;
	m_AID = 0;
	m_MailID = 0;
}

// 0x6c912c
// OFFSET: 0x006C912C
// FUNCTION: fn_17911
void CGlobalDBDeleteRoDex::Answer()
{
	if (m_Result == RESULT_OK)
		CRoDexMgr::GetObj()->SendDeleted(m_AID, MAIL_ACCOUNT, m_MailID);
}

// 0x6c9149
// OFFSET: 0x006C9149
// FUNCTION: fn_17912
bool CGlobalDBDeleteRoDex::Operate()
{
	NODBCSessionHandler Handler(DBNAME::global);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &m_MailID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_AID, 0, &cbInt);
	const SQLRETURN ret = Handler.ExecDirect("{call Usp_DeleteRoDex(?,?)}");
	if (RODEX_IS_ERROR(ret))
	{
		m_Result = RESULT_DB_ERROR;
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cglobaldbdeleterodex.cpp", 0x3e, NULL);
	}
	else
		m_Result = RESULT_OK;
	return false;
}

// OFFSET: 0x006C9213
// FUNCTION: fn_17913
CGlobalDBGetCntUnReadRoDex::CGlobalDBGetCntUnReadRoDex() : NAsyncWork(WORKNAME::GlobalDBGetCntUnReadRodex), m_Result(1), m_AID(0), m_Count(0)
{
}

// 0x6c92c0
// OFFSET: 0x006C92C0
// FUNCTION: fn_17915
void CGlobalDBGetCntUnReadRoDex::Init(const unsigned long in_AID)
{
	m_Key = in_AID;
	m_AID = in_AID;
	m_Count = 0;
	m_Result = RESULT_DB_ERROR;
}

// 0x6c92df
// OFFSET: 0x006C92DF
// FUNCTION: fn_17916
void CGlobalDBGetCntUnReadRoDex::Reset()
{
	m_Count = 0;
	m_AID = 0;
	m_Result = RESULT_DB_ERROR;
}

// 0x6c92ef
// OFFSET: 0x006C92EF
// FUNCTION: fn_17917
void CGlobalDBGetCntUnReadRoDex::Answer()
{
	if (m_Result == RESULT_OK)
		CRoDexMgr::GetObj()->OnUnreadGlobal(m_AID, m_Count);
}

// 0x6c9307
// OFFSET: 0x006C9307
// FUNCTION: fn_17918
bool CGlobalDBGetCntUnReadRoDex::Operate()
{
	int count = 0;
	NODBCSessionHandler Handler(DBNAME::global);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_AID, sizeof(m_AID), &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call usp_GetCntUnReadRoDex(?)}");
	if (RODEX_IS_ERROR(ret))
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cglobaldbgetcntunreadrodex.cpp", 0x39, NULL);
		m_Result = RESULT_DB_ERROR;
		return false;
	}
	Handler.BindCol(1, SQL_C_SLONG, &count, sizeof(count), &cbInt);
	switch (Handler.Fetch())
	{
	case SQL_SUCCESS:
	case SQL_SUCCESS_WITH_INFO:
	case SQL_NO_DATA:
		m_Result = RESULT_OK;
		m_Count = count;
		break;
	default:
		m_Result = RESULT_DB_ERROR;
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cglobaldbgetcntunreadrodex.cpp", 0x4d, NULL);
		break;
	}
	return false;
}

// OFFSET: 0x006C9401
// FUNCTION: fn_17919
CGlobalDBGetItemFromRoDex::CGlobalDBGetItemFromRoDex()
	: NAsyncWork(WORKNAME::GlobalDBGetItemFromRoDex), m_Result(1), m_AID(0), m_GID(0), m_MailID(0), m_ITID(0), m_Count(0)
{
}

// OFFSET: 0x006C9465
// FUNCTION: fn_17920
CGlobalDBGetItemFromRoDex::~CGlobalDBGetItemFromRoDex()
{
}

// 0x6c94c9
// OFFSET: 0x006C94C9
// FUNCTION: fn_17922
void CGlobalDBGetItemFromRoDex::Init(const __int64 in_MailID, const unsigned long in_AID, const unsigned long in_GID)
{
	m_Key = in_AID;
	m_WaitID = CAsyncWorkIdentityMgr::GetObj()->GetID();
	m_AID = in_AID;
	m_GID = in_GID;
	m_MailID = in_MailID;
	m_ITID = 0;
	m_Result = RESULT_DB_ERROR;
	m_Count = 0;
}

// 0x6c9514
// OFFSET: 0x006C9514
// FUNCTION: fn_17923
void CGlobalDBGetItemFromRoDex::Reset()
{
	m_Result = RESULT_DB_ERROR;
	m_AID = 0;
	m_GID = 0;
	m_MailID = 0;
	m_ITID = 0;
	m_Count = 0;
}

// 0x6c9531
// OFFSET: 0x006C9531
// FUNCTION: fn_17924
void CGlobalDBGetItemFromRoDex::Answer()
{
	CPC* const pc = CCharacterMgr::GetObj()->FindPCByGID(m_GID);
	if (pc == NULL)
		return;
	const int wait = pc->GetEffective(WAIT_EFFECT, 0);
	if (wait == 0)
	{
		pc->EndAsyncMonopolyProcess(MONOPOLY_RODEX);
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cglobaldbgetitemfromrodex.cpp", 0x81, "[EFST_NOACTION_WAIT] %d,%d,%d",
			pc->GetEffective(WAIT_EFFECT, 0), pc->GetEffective(WAIT_EFFECT, 1), pc->GetEffective(WAIT_EFFECT, 2));
		return;
	}
	if (wait != m_WaitID)
		return;
	pc->ResetEffective(WAIT_EFFECT, wait);
	if (m_Result == RESULT_OK)
	{
		if (m_ITID > 0 && 0 < m_Count)
		{
			CRoDexMgr::GetObj()->OnAccountItemRead(pc, m_MailID, m_ITID, m_Count);
			return;
		}
	}
	else
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cglobaldbgetitemfromrodex.cpp", 0x98,
			"BringItemFromMail -> DB Error Reason(%d)", m_Result);
		PACKET_ZC_RODEX_RESULT packet = { 0 };
		packet.PacketType = 0x9f4;
		packet.result = 1;
		pc->Send(sizeof(packet), (const char*)&packet);
	}
	pc->EndAsyncMonopolyProcess(MONOPOLY_RODEX);
}

// 0x6c966a
// OFFSET: 0x006C966A
// FUNCTION: fn_17925
bool CGlobalDBGetItemFromRoDex::Operate()
{
	enum { RESULT_NO_MAIL = 5 };

	NODBCSessionHandler Handler(DBNAME::global);
	SQLINTEGER cbInt = 0;
	int worldSID = CGVar::GetObj()->GetHSID();
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &m_MailID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_AID, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &worldSID, 0, &cbInt);
	Handler.BindCol(1, SQL_C_SLONG, &m_ITID, sizeof(m_ITID), &cbInt);
	Handler.BindCol(2, SQL_C_USHORT, &m_Count, sizeof(m_Count), &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call Usp_GetItemFromRoDex2(?,?,?)}");
	if (RODEX_IS_ERROR(ret))
	{
		m_Result = RESULT_DB_ERROR;
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cglobaldbgetitemfromrodex.cpp", 0x5d, NULL);
		return false;
	}
	ret = Handler.Fetch();
	m_Result = RESULT_OK;
	if (SQL_NO_DATA == ret)
		m_Result = RESULT_NO_MAIL;
	else if (RODEX_IS_ERROR(ret))
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cglobaldbgetitemfromrodex.cpp", 0x6f, NULL);
		m_Result = RESULT_DB_ERROR;
	}
	return false;
}

// OFFSET: 0x006C97BF
// FUNCTION: fn_17926
CCharDBGetZenyFromRoDex::CCharDBGetZenyFromRoDex()
	: NAsyncWork(WORKNAME::CharDBGetZenyFromRoDex), m_Result(1), m_AID(0), m_GID(0), m_MailID(0), m_Zeny(0), m_WaitID(0),
	m_isReturn(false)
{
}

// 0x6c987d
// OFFSET: 0x006C987D
// FUNCTION: fn_17928
void CCharDBGetZenyFromRoDex::Init(const __int64 in_MailID, const unsigned long in_AID, const unsigned long in_GID,
	const bool in_isReturn)
{
	m_Key = in_AID;
	m_WaitID = CAsyncWorkIdentityMgr::GetObj()->GetID();
	m_AID = in_AID;
	m_GID = in_GID;
	m_MailID = in_MailID;
	m_Zeny = 0;
	m_Result = RESULT_DB_ERROR;
	m_isReturn = in_isReturn;
}

// 0x6c98cc
// OFFSET: 0x006C98CC
// FUNCTION: fn_17929
void CCharDBGetZenyFromRoDex::Reset()
{
	m_Result = RESULT_DB_ERROR;
	m_AID = 0;
	m_GID = 0;
	m_MailID = 0;
	m_Zeny = 0;
	m_WaitID = 0;
	m_isReturn = false;
}

// 0x6c98ee: the zeny leaves the mail before the player gets it
// OFFSET: 0x006C98EE
// FUNCTION: fn_17930
void CCharDBGetZenyFromRoDex::Answer()
{
	CPC* const pc = CCharacterMgr::GetObj()->FindPCByGID(m_GID);
	if (pc == NULL)
		return;
	const int wait = pc->GetEffective(WAIT_EFFECT, 0);
	if (wait == 0)
	{
		pc->EndAsyncMonopolyProcess(MONOPOLY_RODEX);
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cchardbgetzenyfromrodex.cpp", 0x76, "[EFST_NOACTION_WAIT] %d,%d",
			pc->GetEffective(WAIT_EFFECT, 0), pc->GetEffective(WAIT_EFFECT, 1));
		return;
	}
	if (wait != m_WaitID)
		return;
	pc->ResetEffective(WAIT_EFFECT, wait);
	if (m_Result == RESULT_OK)
	{
		if (m_Zeny <= 0)
		{
			PACKET_ZC_RODEX_RESULT packet = { 0 };
			packet.PacketType = 0x9f2;
			packet.result = 1;
			pc->Send(sizeof(packet), (const char*)&packet);
			pc->EndAsyncMonopolyProcess(MONOPOLY_RODEX);
		}
		else if (pc->m_characterInfo.money + m_Zeny <= MAX_ZENY)
		{
			if (m_isReturn > 0)
				CRoDexMgr::GetObj()->RemoveZeny(pc, MAIL_RETURNED, m_MailID, m_Zeny);
			else
				CRoDexMgr::GetObj()->RemoveZeny(pc, MAIL_NORMAL, m_MailID, m_Zeny);
		}
		else
		{
			PACKET_ZC_RODEX_RESULT packet = { 0 };
			packet.PacketType = 0x9f2;
			packet.result = 2;
			pc->Send(sizeof(packet), (const char*)&packet);
			pc->EndAsyncMonopolyProcess(MONOPOLY_RODEX);
		}
	}
	else
	{
		PACKET_ZC_RODEX_RESULT packet = { 0 };
		packet.PacketType = 0x9f2;
		packet.result = 1;
		pc->Send(sizeof(packet), (const char*)&packet);
		pc->EndAsyncMonopolyProcess(MONOPOLY_RODEX);
	}
}

// 0x6c9a2f
// OFFSET: 0x006C9A2F
// FUNCTION: fn_17931
bool CCharDBGetZenyFromRoDex::Operate()
{
	enum { RESULT_WRONG_CODE = 2, RESULT_NO_MAIL = 3 };

	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &m_MailID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_GID, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_TINYINT, SQL_TINYINT, 0, 0, &m_isReturn, 0, &cbInt);
	union
	{
		/* 0000 */ char str[0x33];
		struct
		{
			/* 0000 */ char c0;
			/* 0001 */ char c1;
			/* 0002 */ char c2;
			/* 0003 */ char c3;
		};
	} title = { 0 };
	__int64 zenyCode = 0;
	Handler.BindCol(1, SQL_C_UBIGINT, &m_Zeny, sizeof(m_Zeny), &cbInt);
	Handler.BindCol(2, SQL_C_UBIGINT, &zenyCode, sizeof(zenyCode), &cbInt);
	Handler.BindCol(3, SQL_C_CHAR, title.str, sizeof(title.str), &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call Usp_GetZenyFromRoDex(?,?,?)}");
	if (RODEX_IS_ERROR(ret))
	{
		m_Result = RESULT_DB_ERROR;
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cchardbgetzenyfromrodex.cpp", 0x49, NULL);
		return false;
	}
	ret = Handler.Fetch();
	m_Result = RESULT_OK;
	if (SQL_NO_DATA == ret)
	{
		m_Result = RESULT_NO_MAIL;
		return false;
	}
	if (RODEX_IS_ERROR(ret))
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cchardbgetzenyfromrodex.cpp", 0x63, NULL);
		m_Result = RESULT_DB_ERROR;
		return false;
	}
	if (m_Zeny != (zenyCode ^ (__int64)abs(title.c3 * title.c1 + title.c2 * title.c0) ^ 0x2948d4fabI64))
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cchardbgetzenyfromrodex.cpp", 0x5b,
			"mail checksum error !! zeny (%d) checksum( %d ), AID:%d,GID:%d, mailID%d\n", m_Zeny, zenyCode, m_AID, m_GID,
			m_MailID);
		m_Result = RESULT_WRONG_CODE;
	}
	return false;
}

// --- CCharDBDeleteRoDex ---
// 0x6c6076
// FOLDED: fn_17827
void CCharDBDeleteRoDex::Init(const __int64 in_MailID, const unsigned long in_AID, const unsigned long in_GID)
{
	m_Key = in_AID;
	m_AID = in_AID;
	m_GID = in_GID;
	m_Result = RESULT_DB_ERROR;
	m_MailID = in_MailID;
}

// 0x6c60a3
// FOLDED: fn_17828
void CCharDBDeleteRoDex::Reset()
{
	m_Result = RESULT_DB_ERROR;
	m_AID = 0;
	m_GID = 0;
	m_MailID = 0;
}

// 0x6c9cde
// OFFSET: 0x006C9CDE
// FUNCTION: fn_17934
void CCharDBDeleteRoDex::Answer()
{
	if (m_Result == RESULT_OK)
		CRoDexMgr::GetObj()->SendDeleted(m_AID, MAIL_NORMAL, m_MailID);
}

// 0x6c9cfb
// OFFSET: 0x006C9CFB
// FUNCTION: fn_17935
bool CCharDBDeleteRoDex::Operate()
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	m_Result = RESULT_OK;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &m_MailID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_GID, 0, &cbInt);
	const SQLRETURN ret = Handler.ExecDirect("{call Usp_DeleteRoDex(?,?)}");
	if (RODEX_IS_ERROR(ret))
	{
		m_Result = RESULT_DB_ERROR;
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cchardbdeleterodex.cpp", 0x35, NULL);
	}
	return false;
}

// OFFSET: 0x006C9DC3
// FUNCTION: fn_17936
CGlobalDBGetZenyFromRoDex::CGlobalDBGetZenyFromRoDex()
	: NAsyncWork(WORKNAME::GlobalDBGetZenyFromRoDex), m_Result(1), m_AID(0), m_GID(0), m_MailID(0), m_Zeny(0), m_WaitID(0)
{
}

// 0x6c9e7e
// OFFSET: 0x006C9E7E
// FUNCTION: fn_17938
void CGlobalDBGetZenyFromRoDex::Init(const __int64 in_MailID, const unsigned long in_AID, const unsigned long in_GID)
{
	m_Key = in_AID;
	m_WaitID = CAsyncWorkIdentityMgr::GetObj()->GetID();
	m_AID = in_AID;
	m_GID = in_GID;
	m_Result = RESULT_DB_ERROR;
	m_MailID = in_MailID;
	m_Zeny = 0;
}

// 0x6c9ec7
// OFFSET: 0x006C9EC7
// FUNCTION: fn_17939
void CGlobalDBGetZenyFromRoDex::Reset()
{
	m_Result = RESULT_DB_ERROR;
	m_AID = 0;
	m_GID = 0;
	m_MailID = 0;
	m_Zeny = 0;
	m_WaitID = 0;
}

// 0x6c9ee6
// OFFSET: 0x006C9EE6
// FUNCTION: fn_17940
void CGlobalDBGetZenyFromRoDex::Answer()
{
	CPC* const pc = CCharacterMgr::GetObj()->FindPCByGID(m_GID);
	if (pc == NULL)
		return;
	const int wait = pc->GetEffective(WAIT_EFFECT, 0);
	if (wait == 0)
	{
		pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cglobaldbgetzenyfromrodex.cpp", 0x78, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cglobaldbgetzenyfromrodex.cpp", 0x79, "[EFST_NOACTION_WAIT] %d,%d",
			pc->GetEffective(WAIT_EFFECT, 0), pc->GetEffective(WAIT_EFFECT, 1));
		pc->EndAsyncMonopolyProcess(MONOPOLY_RODEX);
		return;
	}
	if (wait != m_WaitID)
		return;
	pc->ResetEffective(WAIT_EFFECT, wait);
	if (m_Result == RESULT_OK)
	{
		if (m_Zeny <= 0)
		{
			PACKET_ZC_RODEX_RESULT packet = { 0 };
			packet.PacketType = 0x9f2;
			packet.result = 1;
			pc->Send(sizeof(packet), (const char*)&packet);
			pc->EndAsyncMonopolyProcess(MONOPOLY_RODEX);
		}
		else if (pc->m_characterInfo.money + m_Zeny <= MAX_ZENY)
		{
			CRoDexMgr::GetObj()->RemoveZeny(pc, MAIL_ACCOUNT, m_MailID, m_Zeny);
		}
		else
		{
			PACKET_ZC_RODEX_RESULT packet = { 0 };
			packet.PacketType = 0x9f2;
			packet.result = 2;
			pc->Send(sizeof(packet), (const char*)&packet);
			pc->EndAsyncMonopolyProcess(MONOPOLY_RODEX);
		}
	}
	else
	{
		PACKET_ZC_RODEX_RESULT packet = { 0 };
		packet.PacketType = 0x9f2;
		packet.result = 1;
		pc->Send(sizeof(packet), (const char*)&packet);
		pc->EndAsyncMonopolyProcess(MONOPOLY_RODEX);
	}
}

// 0x6ca026
// OFFSET: 0x006CA026
// FUNCTION: fn_17941
bool CGlobalDBGetZenyFromRoDex::Operate()
{
	enum { RESULT_NO_MAIL = 3 };

	NODBCSessionHandler Handler(DBNAME::global);
	int worldSID = CGVar::GetObj()->GetHSID();
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &m_MailID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_AID, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &worldSID, 0, &cbInt);
	char title[0x33] = { 0 };
	char sender[0x18] = { 0 };
	Handler.BindCol(1, SQL_C_UBIGINT, &m_Zeny, sizeof(m_Zeny), &cbInt);
	Handler.BindCol(2, SQL_C_CHAR, sender, sizeof(sender), &cbInt);
	Handler.BindCol(3, SQL_C_CHAR, title, sizeof(title), &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call Usp_GetZenyFromRoDex2(?,?,?)}");
	if (RODEX_IS_ERROR(ret))
	{
		m_Result = RESULT_DB_ERROR;
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cglobaldbgetzenyfromrodex.cpp", 0x5a, NULL);
		return false;
	}
	ret = Handler.Fetch();
	m_Result = RESULT_OK;
	if (SQL_NO_DATA == ret)
		m_Result = RESULT_NO_MAIL;
	else if (RODEX_IS_ERROR(ret))
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cglobaldbgetzenyfromrodex.cpp", 0x68, NULL);
		m_Result = RESULT_DB_ERROR;
	}
	return false;
}

// OFFSET: 0x006CA35C
// FUNCTION: fn_17946
CGlobalDBReadRoDex::~CGlobalDBReadRoDex()
{
}

// --- CGlobalDBReadRoDex ---
// 0x6ca3d8
// OFFSET: 0x006CA3D8
// FUNCTION: fn_17948
void CGlobalDBReadRoDex::Init(const __int64 in_MailID, const unsigned long in_AID, const unsigned long in_GID)
{
	m_Key = in_AID;
	m_AID = in_AID;
	m_GID = in_GID;
	m_Result = RESULT_DB_ERROR;
	m_MailID = in_MailID;
	m_Zeny = 0;
	m_Body[0] = 0;
	m_Items.clear();
}

// 0x6ca41b
// OFFSET: 0x006CA41B
// FUNCTION: fn_17949
void CGlobalDBReadRoDex::Reset()
{
	m_AID = 0;
	m_GID = 0;
	m_MailID = 0;
	m_Zeny = 0;
	m_Body[0] = 0;
	m_Items.clear();
	m_Result = RESULT_DB_ERROR;
}

// 0x6ca511
// OFFSET: 0x006CA511
// FUNCTION: fn_17955
void CGlobalDBReadRoDex::Answer()
{
	CPC* const pc = CCharacterMgr::GetObj()->FindPCByGID(m_GID);
	if (pc != NULL && m_Result == RESULT_OK)
		CRoDexMgr::GetObj()->SendMail(pc, MAIL_ACCOUNT, m_MailID, m_Body, m_Zeny, m_Items);
}

// 0x6ca555
// OFFSET: 0x006CA555
// FUNCTION: fn_17956
bool CGlobalDBReadRoDex::Operate()
{
	enum { RESULT_NO_MAIL = 3 };

	NODBCSessionHandler Handler(DBNAME::global);
	int worldSID = CGVar::GetObj()->GetHSID();
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &m_MailID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_AID, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &worldSID, 0, &cbInt);
	char title[0x33] = { 0 };
	char sender[0x18] = { 0 };
	unsigned long ITID = 0;
	int count = 0;  // the database writes its low half
	Handler.BindCol(1, SQL_C_CHAR, title, sizeof(title), &cbInt);
	Handler.BindCol(2, SQL_C_CHAR, sender, sizeof(sender), &cbInt);
	Handler.BindCol(3, SQL_C_CHAR, m_Body, sizeof(m_Body), &cbInt);
	Handler.BindCol(4, SQL_C_UBIGINT, &m_Zeny, sizeof(m_Zeny), &cbInt);
	Handler.BindCol(5, SQL_C_ULONG, &ITID, sizeof(ITID), &cbInt);
	Handler.BindCol(6, SQL_C_USHORT, &count, sizeof(unsigned short), &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{call Usp_ReadRoDex2(?,?,?)}");
	if (RODEX_IS_ERROR(ret))
	{
		m_Result = RESULT_DB_ERROR;
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cglobaldbreadrodex.cpp", 0x5d, NULL);
		return false;
	}
	ret = Handler.Fetch();
	m_Body[sizeof(m_Body) - 1] = 0;
	m_Result = RESULT_OK;
	if (SQL_NO_DATA == ret)
	{
		m_Result = RESULT_NO_MAIL;
		return false;
	}
	if (RODEX_IS_ERROR(ret))
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cglobaldbreadrodex.cpp", 0x81, NULL);
		m_Result = RESULT_DB_ERROR;
		return false;
	}
	if (ITID != 0)
	{
		CITP* const itp = g_itpMgr.GetITP(ITID);
		if (itp != NULL)
		{
			RODEX_SYSTEM::READ_MAIL_ITEM entry = { 0 };
			entry.ITID = ITID;
			entry.count = (short)count;
			entry.type = (unsigned char)itp->GetType();
			m_Items.push_back(entry);
		}
	}
	return false;
}

// --- CCharDBReadRoDex ---
// 0x6ca862
// OFFSET: 0x006CA862
// FUNCTION: fn_17959
void CCharDBReadRoDex::Init(const __int64 in_MailID, const unsigned long in_AID, const unsigned long in_GID,
	const bool in_isReturn)
{
	m_Key = in_AID;
	m_AID = in_AID;
	m_GID = in_GID;
	m_Result = RESULT_DB_ERROR;
	m_MailID = in_MailID;
	m_Zeny = 0;
	m_isReturn = in_isReturn;
	m_Body[0] = 0;
}

// 0x6ca89f
// OFFSET: 0x006CA89F
// FUNCTION: fn_17960
void CCharDBReadRoDex::Reset()
{
	m_Result = RESULT_DB_ERROR;
	m_AID = 0;
	m_GID = 0;
	m_MailID = 0;
	m_Zeny = 0;
	m_isReturn = false;
	m_Body[0] = 0;
}

// 0x6ca8bf
// OFFSET: 0x006CA8BF
// FUNCTION: fn_17961
void CCharDBReadRoDex::GetItems(const unsigned char* in_pItems, const unsigned short in_Length,
	std::vector<RODEX_SYSTEM::READ_MAIL_ITEM>* out_pItems, const int in_Version)
{
	CReadBufferAddapter reader(in_pItems, in_Length);
	while (reader.GetReadBytes() < reader.GetDataBytes())
	{
		const ITEMID ITID = CItemDBViewITID()(reader, in_Version);
		const int type = g_itpMgr.GetInventoryItemType(ITID);
		CARItemPtr item = CRecycleARItemMgr::GetObj()->AllocBlankInventoryItem(type);
		if (item.get() == NULL)
			return;
		switch (type)
		{
		case INVENTORYITEMTYPE_NORMALITEM:
		case INVENTORYITEMTYPE_NORMALARROWITEM:
		case INVENTORYITEMTYPE_EQUIPITEM:
		case INVENTORYITEMTYPE_CASHPOINTITEM:
			item->LoadItem(reader, in_Version);
			break;
		default:
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cchardbreadrodex.cpp", 0x166, "Error unknown Inventory Item Type  ITID=%d",
				ITID);
			return;
		}
		RODEX_SYSTEM::READ_MAIL_ITEM entry = { 0 };
		entry.count = item->m_count;
		entry.ITID = item->m_ID;
		entry.isIdentified = item->m_isIdentified;
		if (type == INVENTORYITEMTYPE_EQUIPITEM)
		{
			CITP* const itp = g_itpMgr.GetITP(ITID);
			if (itp == NULL)
				return;
			IVItEquipItem* const equip = static_cast<IVItEquipItem*>(item.get());
			entry.count = 1;
			entry.refiningLevel = equip->GetRefiningLevel();
			entry.type = (unsigned char)itp->GetType();
			entry.slot = equip->m_slotInfo;
			if (!itp->IsBindOnEquip())
				entry.bindOnEquip = 0;
			else
			{
				const bool bBind = equip->m_isBind;
				entry.bindOnEquip = bBind ? 2 : 1;
			}
			entry.isDamaged = equip->m_isDamaged;
			entry.randomOption = *reinterpret_cast<const ITEM_RANDOM_OPTIONS*>(equip->m_randomOption);
			entry.viewID = itp->GetClass();
		}
		out_pItems->push_back(entry);
	}
}

// 0x6caabd: a mail that can't be read gives no answer
// OFFSET: 0x006CAABD
// FUNCTION: fn_17962
void CCharDBReadRoDex::Answer()
{
	CPC* const pc = CCharacterMgr::GetObj()->FindPCByGID(m_GID);
	if (pc == NULL || m_Result != RESULT_OK)
		return;
	std::vector<RODEX_SYSTEM::READ_MAIL_ITEM> items;
	const unsigned short version = *(unsigned short*)m_Items;
	const unsigned char* pItems = m_Items + sizeof(unsigned short);
	const unsigned short length = (unsigned short)m_ItemLength - sizeof(unsigned short);
	GetItems(pItems, length, &items, version);
	CRoDexMgr::GetObj()->SendMail(pc, m_isReturn > 0 ? MAIL_RETURNED : MAIL_NORMAL, m_MailID, m_Body, m_Zeny, items);
}

// 0x6cab5b
// OFFSET: 0x006CAB5B
// FUNCTION: fn_17963
bool CCharDBReadRoDex::Operate()
{
	enum { RESULT_WRONG_CODE = 2, RESULT_OLD_FORMAT = 3, RESULT_NO_MAIL = 4 };

	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &m_MailID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_GID, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_TINYINT, SQL_TINYINT, 0, 0, &m_isReturn, 0, &cbInt);
	union
	{
		/* 0000 */ char str[0x33];
		struct
		{
			/* 0000 */ char c0;
			/* 0001 */ char c1;
			/* 0002 */ char c2;
			/* 0003 */ char c3;
		};
	} title = { 0 };
	struct
	{
		/* 0000 */ char str[0x18];
	} sender = { 0 };
	__int64 zenyCode = 0;
	SecureZeroMemory(m_Items, sizeof(m_Items));
	m_ItemLength = 0;
	SQLINTEGER cbItem = SQL_NTS;
	SQLINTEGER cbStr = SQL_NTS;
	Handler.BindCol(1, SQL_C_CHAR, sender.str, sizeof(sender.str), &cbStr);
	Handler.BindCol(2, SQL_C_CHAR, title.str, sizeof(title.str), &cbStr);
	Handler.BindCol(3, SQL_C_CHAR, m_Body, sizeof(m_Body), &cbStr);
	Handler.BindCol(4, SQL_C_UBIGINT, &m_Zeny, sizeof(m_Zeny), &cbInt);
	Handler.BindCol(5, SQL_C_UBIGINT, &zenyCode, sizeof(zenyCode), &cbInt);
	Handler.BindCol(6, SQL_C_BINARY, m_Items, sizeof(m_Items), &cbItem);
	SQLRETURN ret = Handler.ExecDirect("{call Usp_ReadRoDex(?,?,?)}");
	if (RODEX_IS_ERROR(ret))
	{
		m_Result = RESULT_DB_ERROR;
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cchardbreadrodex.cpp", 0xdc, NULL);
		return false;
	}
	ret = Handler.Fetch();
	m_Body[sizeof(m_Body) - 1] = 0;
	m_Result = RESULT_OK;
	if (SQL_NO_DATA == ret)
	{
		m_Result = RESULT_NO_MAIL;
		return false;
	}
	if (RODEX_IS_ERROR(ret))
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cchardbreadrodex.cpp", 0x114, NULL);
		m_Result = RESULT_DB_ERROR;
		return false;
	}
	if (m_Zeny > 0)
	{
		if (m_Zeny != (zenyCode ^ (__int64)abs(title.c3 * title.c1 + title.c2 * title.c0) ^ 0x2948d4fabI64))
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cchardbreadrodex.cpp", 0xf2,
				"mail checksum error !! zeny (%d) checksum(:%d  AID:%d,GID:%d, mailID%d\n", m_Zeny, zenyCode, m_AID, m_GID,
				m_MailID);
			m_Result = RESULT_WRONG_CODE;
			return false;
		}
	}
	if (cbItem > 0)
	{
		const unsigned short version = *(unsigned short*)m_Items;
		if (version < ITEM_FORMAT_MIN)
		{
			m_Result = RESULT_OLD_FORMAT;
			return false;
		}
		m_ItemLength = cbItem;
	}
	return false;
}

// --- CCharDBWriteRoDex ---
// 0x6caf65
// OFFSET: 0x006CAF65
// FUNCTION: fn_17967
void CCharDBWriteRoDex::Init(const unsigned long in_AID, const unsigned long in_GID, const unsigned long in_ReceiverGID,
	const char* in_ReceiverName, const char* in_Sender, const __int64 in_Zeny, const int in_MapID, const char* in_Title,
	const char* in_Body)
{
	m_MailID = 0;
	SecureZeroMemory(&m_SendTime, sizeof(m_SendTime));
	SecureZeroMemory(&m_ExpireTime, sizeof(m_ExpireTime));
	m_Key = in_AID;
	m_WaitID = CAsyncWorkIdentityMgr::GetObj()->GetID();
	m_Flags = 0;
	m_AID = in_AID;
	m_GID = in_GID;
	m_ReceiverGID = in_ReceiverGID;
	m_MapID = in_MapID;
	m_Zeny = in_Zeny;
	strcpy_s(m_ReceiverName, sizeof(m_ReceiverName), "");
	strcpy_s(m_TypedName, sizeof(m_TypedName), in_ReceiverName);
	strcpy_s(m_SenderName, sizeof(m_SenderName), in_Sender);
	strcpy_s(m_Title, sizeof(m_Title), in_Title);
	strcpy_s(m_Body, sizeof(m_Body), in_Body);
	m_pItemBuffer->Init();
	m_ItemList.clear();
	m_Result = RESULT_DB_ERROR;
}

// 0x6c7abd: the same as CCharDBWriteRoDexNpc's
// OFFSET: 0x006C7ABD
// FUNCTION: fn_17873
void CCharDBWriteRoDex::Reset()
{
	m_MailID = 0;
	m_Flags = 0;
	m_AID = 0;
	m_GID = 0;
	m_ReceiverAID = 0;
	m_ReceiverGID = 0;
	m_Zeny = 0;
	m_WaitID = 0;
	m_pItemBuffer->Init();
	m_Result = RESULT_DB_ERROR;
	m_ItemList.clear();
	SecureZeroMemory(&m_SendTime, sizeof(m_SendTime));
	SecureZeroMemory(&m_ExpireTime, sizeof(m_ExpireTime));
}

// 0x6c79e2: the same as CCharDBWriteRoDexNpc's
void CCharDBWriteRoDex::AddLogItem(const CRoDexLogDB::ITEM& in_Item)
{
	m_ItemList.push_back(in_Item);
}

// 0x6cb04e: the log, then the sender's answer
// OFFSET: 0x006CB04E
// FUNCTION: fn_17968
void CCharDBWriteRoDex::Answer()
{
	unsigned char type = 1;
	if (m_Result != RESULT_OK)
	{
		m_MailID = 0;
		type = 0;
		CDateTime now(time(NULL));
		m_SendTime = m_ExpireTime = now;
	}
	if (m_Flags == 0)
	{
		CLogDBWorkPtr work = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CRoDexLogDB"));
		CRoDexLogDB* const log = static_cast<CRoDexLogDB*>(work.get());
		if (log != NULL)
		{
			log->Set(m_MailID, m_AID, m_GID, m_ReceiverAID, m_ReceiverGID, m_SenderName, m_TypedName, m_MapID, type,
				m_SendTime, m_ExpireTime);
			CAdvancedDBLogMgr::GetObj()->Request(work);
		}
	}
	else
	{
		if (m_Flags & FLAG_ITEM)
		{
			for (std::vector<CRoDexLogDB::ITEM>::const_iterator iter = m_ItemList.begin(); iter != m_ItemList.end(); ++iter)
			{
				CLogDBWorkPtr work = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CRoDexLogDB"));
				CRoDexLogDB* const log = static_cast<CRoDexLogDB*>(work.get());
				if (log != NULL)
				{
					log->Set(m_MailID, m_AID, m_GID, m_ReceiverAID, m_ReceiverGID, m_SenderName, m_TypedName, m_MapID, type,
						m_SendTime, m_ExpireTime, *iter);
					CAdvancedDBLogMgr::GetObj()->Request(work);
				}
			}
		}
		if (m_Flags & FLAG_ZENY)
		{
			CLogDBWorkPtr work = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CRoDexLogDB"));
			CRoDexLogDB* const log = static_cast<CRoDexLogDB*>(work.get());
			if (log != NULL)
			{
				log->Set(m_MailID, m_AID, m_GID, m_ReceiverAID, m_ReceiverGID, m_SenderName, m_TypedName, m_MapID, type,
					m_SendTime, m_ExpireTime, m_Zeny);
				CAdvancedDBLogMgr::GetObj()->Request(work);
			}
		}
	}

	CPC* const pc = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(m_AID, 0));
	if (pc == NULL || pc->GetCharacterID() != m_GID)
		return;
	pc->EndAsyncMonopolyProcess(MONOPOLY_RODEX);
	const int wait = pc->GetEffective(WAIT_EFFECT, 0);
	if (wait == 0)
	{
		pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cchardbwriterodex.cpp", 0x13c, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cchardbwriterodex.cpp", 0x13d, "[EFST_NOACTION_WAIT] %d,%d",
			pc->GetEffective(WAIT_EFFECT, 0), pc->GetEffective(WAIT_EFFECT, 1));
		return;
	}
	if (wait != m_WaitID)
		return;
	if (m_Result == RESULT_OK)
	{
		pc->OnMailSent();
		RODEX_SYSTEM::PACKET_ZC_RODEX_WRITE_RESULT packet;
		packet.PacketType = 0x9ed;
		packet.result = 0;
		pc->Send(sizeof(packet), (const char*)&packet);
		if (strcmp(m_TypedName, m_ReceiverName) != 0)
			SendZCMsgText(pc, 0xb4f, 0xff, m_ReceiverName);
		CCharacter* const receiver = CCharacterMgr::GetObj()->FindCharacter(m_ReceiverAID, 0);
		if (receiver != NULL)
			receiver->ResetEffective(EFST_GET_CNT_UNREAD_RODEX_CHARDB, 0);  // its end counts the mails
	}
	else
	{
		pc->ClearMail();
		RODEX_SYSTEM::PACKET_ZC_RODEX_WRITE_RESULT packet;
		packet.PacketType = 0x9ed;
		packet.result = 1;
		pc->Send(sizeof(packet), (const char*)&packet);
	}
	pc->ResetEffective(WAIT_EFFECT, wait);
}

// 0x6cb433
// OFFSET: 0x006CB433
// FUNCTION: fn_17969
bool CCharDBWriteRoDex::Operate()
{
	m_Result = RESULT_DB_ERROR;
	NODBCSessionHandler Handler(DBNAME::character);
	__int64 zenyCode = 0;
	m_Flags = 0;
	if (m_Zeny > 0)
	{
		m_Flags = FLAG_ZENY;
		zenyCode = RODEX_ZENY_CODE(m_Zeny, m_Title);
	}
	std::string query("{call Usp_WriteRoDex(?,?,?,?,?,?,?");
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbStr = SQL_NTS;
	SQLINTEGER cbItem = m_pItemBuffer->GetSize();
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_ReceiverGID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(m_SenderName), 0, m_SenderName, 0, &cbStr);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_AID, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_GID, 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(m_Title), 0, m_Title, 0, &cbStr);
	Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(m_Body), 0, m_Body, 0, &cbStr);
	Handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &zenyCode, 0, &cbInt);
	SQLUSMALLINT number;
	if (m_Zeny > 0)
	{
		Handler.BindParameter(8, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &m_Zeny, 0, &cbInt);
		query += ",?";
		number = 9;
	}
	else
	{
		query += ",NULL";
		number = 8;
	}
	if (m_pItemBuffer->GetSize() > 0)
	{
		m_Flags |= FLAG_ITEM;
		Handler.BindParameter(number, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_VARBINARY, m_pItemBuffer->GetSize(), 0,
			(SQLPOINTER)m_pItemBuffer->GetDataPtr(), 0, &cbItem);
		query += ",?)}";
	}
	else
		query += ",NULL)}";
	SQLRETURN ret = Handler.ExecDirect(query);
	if (RODEX_IS_ERROR(ret))
	{
		m_Result = RESULT_DB_ERROR;
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cchardbwriterodex.cpp", 0xb5, "%s", query.c_str());
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cchardbwriterodex.cpp", 0xb6, "%s", Handler.GetErrorString().c_str());
		return false;
	}
	Handler.BindCol(1, SQL_C_UBIGINT, &m_MailID, 8, &cbInt);
	Handler.BindCol(2, SQL_C_LONG, &m_ReceiverAID, 4, &cbInt);
	Handler.BindCol(3, SQL_C_LONG, &m_ReceiverGID, 4, &cbInt);
	Handler.BindCol(4, SQL_C_CHAR, m_ReceiverName, sizeof(m_ReceiverName), &cbStr);
	Handler.BindCol(5, SQL_C_TYPE_TIMESTAMP, &m_SendTime, 8, &cbInt);
	Handler.BindCol(6, SQL_C_TYPE_TIMESTAMP, &m_ExpireTime, 8, &cbInt);
	while (true)
	{
		ret = Handler.Fetch();
		if (SQL_NO_DATA == ret)
			break;
		if (RODEX_IS_ERROR(ret))
		{
			m_Result = RESULT_DB_ERROR;
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cchardbwriterodex.cpp", 0xcc, "%s", Handler.GetErrorString().c_str());
			return false;
		}
	}
	if (m_ReceiverAID > 0)
		m_Result = RESULT_OK;
	return false;
}

// OFFSET: 0x006CB834
// FUNCTION: fn_17970
CGlobalDBRemoveItemFromRoDex::CGlobalDBRemoveItemFromRoDex()
	: NAsyncWork(WORKNAME::GlobalDBRemoveItemFromRoDex), m_Result(1), m_AID(0), m_GID(0), m_MailID(0), m_ITID(0), m_Count(0)
{
}

// OFFSET: 0x006CB8A5
// FUNCTION: fn_17971
CGlobalDBRemoveItemFromRoDex::~CGlobalDBRemoveItemFromRoDex()
{
}

// 0x6cb91e
// OFFSET: 0x006CB91E
// FUNCTION: fn_17973
void CGlobalDBRemoveItemFromRoDex::Init(const __int64 in_MailID, const unsigned long in_AID, const unsigned long in_GID,
	const int in_MapID, const char* in_MapName)
{
	m_Key = in_AID;
	m_AID = in_AID;
	m_GID = in_GID;
	m_MailID = in_MailID;
	m_ITID = 0;
	m_Count = 0;
	m_Result = RESULT_DB_ERROR;
	m_MapID = in_MapID;
	if (strlen(in_MapName) == 0)
		m_MapName = " ";
	else
		m_MapName = in_MapName;
	SecureZeroMemory(m_SenderName, sizeof(m_SenderName));
	m_WaitID = CAsyncWorkIdentityMgr::GetObj()->GetID();
}

// 0x6cb9a5
// OFFSET: 0x006CB9A5
// FUNCTION: fn_17974
void CGlobalDBRemoveItemFromRoDex::Reset()
{
	m_AID = 0;
	m_GID = 0;
	m_Result = RESULT_DB_ERROR;
	m_MailID = 0;
	m_ITID = 0;
	m_Count = 0;
	m_MapID = 0;
	m_MapName = " ";
	SecureZeroMemory(m_SenderName, sizeof(m_SenderName));
	m_WaitID = 0;
}

// 0x6cb9f6
// OFFSET: 0x006CB9F6
// FUNCTION: fn_17975
void CGlobalDBRemoveItemFromRoDex::Answer()
{
	CPC* const pc = CCharacterMgr::GetObj()->FindPCByGID(m_GID);
	if (pc == NULL)
		return;
	pc->EndAsyncMonopolyProcess(MONOPOLY_RODEX);
	const int wait = pc->GetEffective(WAIT_EFFECT, 0);
	if (wait == 0)
	{
		pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cglobaldbremoveitemfromrodex.cpp", 0x97, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cglobaldbremoveitemfromrodex.cpp", 0x98, "[EFST_NOACTION_WAIT] %d,%d,%d",
			pc->GetEffective(WAIT_EFFECT, 0), pc->GetEffective(WAIT_EFFECT, 1), pc->GetEffective(WAIT_EFFECT, 2));
		return;
	}
	if (wait != m_WaitID)
		return;
	if (m_Result == RESULT_OK)
	{
		if (m_ITID != 0)
			CRoDexMgr::GetObj()->GiveAccountItem(pc, m_MailID, m_ITID, m_Count, m_SenderName);
		else
		{
			PACKET_ZC_RODEX_RESULT packet = { 0 };
			packet.PacketType = 0x9f4;
			packet.result = 1;
			pc->Send(sizeof(packet), (const char*)&packet);
		}
	}
	else
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cglobaldbremoveitemfromrodex.cpp", 0xb0,
			"BringItemFromMail -> DB Error Reason(%d)", m_Result);
		PACKET_ZC_RODEX_RESULT packet = { 0 };
		packet.PacketType = 0x9f4;
		packet.result = 1;
		pc->Send(sizeof(packet), (const char*)&packet);
	}
	pc->ResetEffective(WAIT_EFFECT, wait);
}

// 0x6cbb4c
// OFFSET: 0x006CBB4C
// FUNCTION: fn_17976
bool CGlobalDBRemoveItemFromRoDex::Operate()
{
	enum { RESULT_NO_MAIL = 5 };

	static int ZSID = g_serverInfo.GetLocalServerID();
	int worldSID = CGVar::GetObj()->GetHSID();
	NODBCSessionHandler Handler(DBNAME::global);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbStr = SQL_NTS;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &m_MailID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_AID, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_GID, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &ZSID, 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_MapID, 0, &cbInt);
	Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, m_MapName.size(), 0, (SQLPOINTER)m_MapName.c_str(), 0,
		&cbStr);
	Handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &worldSID, 0, &cbInt);
	Handler.BindCol(1, SQL_C_SLONG, &m_ITID, sizeof(m_ITID), &cbInt);
	Handler.BindCol(2, SQL_C_USHORT, &m_Count, sizeof(m_Count), &cbInt);
	Handler.BindCol(3, SQL_C_CHAR, m_SenderName, sizeof(m_SenderName), &cbStr);
	SQLRETURN ret = Handler.ExecDirect("{call Usp_RemoveItemFromRoDex3(?,?,?,?,?,?,?)}");
	if (RODEX_IS_ERROR(ret))
	{
		m_Result = RESULT_DB_ERROR;
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cglobaldbremoveitemfromrodex.cpp", 0x73, NULL);
		return false;
	}
	ret = Handler.Fetch();
	m_Result = RESULT_OK;
	if (SQL_NO_DATA == ret)
		m_Result = RESULT_NO_MAIL;
	else if (RODEX_IS_ERROR(ret))
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cglobaldbremoveitemfromrodex.cpp", 0x85, NULL);
		m_Result = RESULT_DB_ERROR;
	}
	return false;
}

// OFFSET: 0x006CBD90
// FUNCTION: fn_17977
CGlobalDBRemoveZenyFromRoDex::CGlobalDBRemoveZenyFromRoDex()
	: NAsyncWork(WORKNAME::GlobalDBRemoveZenyFromRoDex), m_Result(1), m_AID(0), m_GID(0), m_MailID(0), m_Zeny(0),
	m_WaitID(0)
{
}

// OFFSET: 0x006CBE05
// FUNCTION: fn_17978
CGlobalDBRemoveZenyFromRoDex::~CGlobalDBRemoveZenyFromRoDex()
{
}

// 0x6cbe7b
// OFFSET: 0x006CBE7B
// FUNCTION: fn_17980
void CGlobalDBRemoveZenyFromRoDex::Init(const __int64 in_MailID, const unsigned long in_AID, const unsigned long in_GID,
	const __int64 in_Zeny, const int in_MapID, const char* in_MapName)
{
	m_Key = in_AID;
	m_WaitID = CAsyncWorkIdentityMgr::GetObj()->GetID();
	m_AID = in_AID;
	m_GID = in_GID;
	m_MailID = in_MailID;
	m_Zeny = in_Zeny;
	m_Result = RESULT_DB_ERROR;
	m_MapID = in_MapID;
	if (strlen(in_MapName) == 0)
		m_MapName = " ";
	else
		m_MapName = in_MapName;
}

// 0x6cbef3
// OFFSET: 0x006CBEF3
// FUNCTION: fn_17981
void CGlobalDBRemoveZenyFromRoDex::Reset()
{
	m_AID = 0;
	m_GID = 0;
	m_Result = RESULT_DB_ERROR;
	m_MailID = 0;
	m_Zeny = 0;
	m_WaitID = 0;
	m_MapID = 0;
	m_MapName = " ";
}

// 0x6cbf31
// OFFSET: 0x006CBF31
// FUNCTION: fn_17982
void CGlobalDBRemoveZenyFromRoDex::Answer()
{
	CPC* const pc = CCharacterMgr::GetObj()->FindPCByGID(m_GID);
	if (pc == NULL)
		return;
	pc->EndAsyncMonopolyProcess(MONOPOLY_RODEX);
	const int wait = pc->GetEffective(WAIT_EFFECT, 0);
	if (wait == 0)
	{
		pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cglobaldbremovezenyfromrodex.cpp", 0x8b, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cglobaldbremovezenyfromrodex.cpp", 0x8c, "[EFST_NOACTION_WAIT] %d,%d",
			pc->GetEffective(WAIT_EFFECT, 0), pc->GetEffective(WAIT_EFFECT, 1));
		return;
	}
	if (wait != m_WaitID)
		return;
	if (m_Result == RESULT_OK)
		CRoDexMgr::GetObj()->GiveZeny(pc, m_MailID, m_Zeny, MAIL_ACCOUNT);
	else
	{
		PACKET_ZC_RODEX_RESULT packet = { 0 };
		packet.PacketType = 0x9f2;
		packet.result = 1;
		pc->Send(sizeof(packet), (const char*)&packet);
	}
	pc->ResetEffective(WAIT_EFFECT, wait);
}

// 0x6cc044
// OFFSET: 0x006CC044
// FUNCTION: fn_17983
bool CGlobalDBRemoveZenyFromRoDex::Operate()
{
	enum { RESULT_NOT_REMOVED = 2 };

	static int ZSID = g_serverInfo.GetLocalServerID();
	NODBCSessionHandler Handler(DBNAME::global);
	int worldSID = CGVar::GetObj()->GetHSID();
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbStr = SQL_NTS;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_UBIGINT, SQL_BIGINT, 0, 0, &m_MailID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_AID, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_GID, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &ZSID, 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_MapID, 0, &cbInt);
	Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, m_MapName.size(), 0, (SQLPOINTER)m_MapName.c_str(), 0,
		&cbStr);
	Handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &worldSID, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{ call Usp_RemoveZenyFromRoDex3( ?,?,?,?,?,?,? ) }");
	unsigned long removed = 0;
	Handler.BindCol(1, SQL_C_ULONG, &removed, sizeof(removed), &cbInt);
	if (RODEX_IS_ERROR(ret))
	{
		m_Result = RESULT_DB_ERROR;
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cglobaldbremovezenyfromrodex.cpp", 0x69, NULL);
		return false;
	}
	ret = Handler.Fetch();
	m_Result = RESULT_OK;
	if (SQL_NO_DATA == ret || removed == 0)
		m_Result = RESULT_NOT_REMOVED;
	return false;
}
