// The guild storage's DB works and their completions (ASB6 only), part of NAsyncDBMgr.cpp: see GuildStorageADBWorks.h.
#include "NCriticalErrorLog.h"
#include "ZLib.h"
#include <time.h>
#include "../ActorScheduler.h"

// OFFSET: 0x006CD428
// FUNCTION: fn_18010
CLoadGuildStoreADBWork::CLoadGuildStoreADBWork()
	: NAsyncDBWork(TYPE_LOAD_GUILD_STORE), m_Result(GUILDSTORAGE_ADB_ERROR), m_AID(0), m_GDID(0), m_Length(0)
{
	SecureZeroMemory(m_Data, sizeof(m_Data));
}

CLoadGuildStoreADBWork::~CLoadGuildStoreADBWork()
{
}

// OFFSET: 0x006CD752
// FUNCTION: fn_18014
void CLoadGuildStoreADBWork::Init(const unsigned long in_AID, const int in_GDID)
{
	this->NAsyncDBWork::Init(in_AID);
	m_AID = in_AID;
	m_GDID = in_GDID;
	m_Length = 0;  // ASB6 0x640b04 leaves the pooled object's last m_Result
	SecureZeroMemory(m_Data, sizeof(m_Data));
}

// OFFSET: 0x006CD4E1
// FUNCTION: fn_18013
bool CLoadGuildStoreADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GDID, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{ call usp_getguildstore( ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("AsyncDBWork\\CLoadGuildStoreADBWork.cpp", 46, NULL);
		m_Result = GUILDSTORAGE_ADB_ERROR;
		return false;
	}

	unsigned char Buffer[ITEM_DB_BUFFER_SIZE] = { 0 };
	SQLINTEGER cbBuffer = SQL_NTS;
	Handler.BindCol(1, SQL_C_BINARY, Buffer, sizeof(Buffer), &cbBuffer);
	switch (Handler.Fetch())
	{
	case SQL_NO_DATA:
		m_Length = 0;
		m_Result = GUILDSTORAGE_ADB_SUCCESS;
		return true;
	case SQL_SUCCESS:
	case SQL_SUCCESS_WITH_INFO:
		if (cbBuffer == SQL_NULL_DATA)
		{
			*reinterpret_cast<int*>(m_Data) = ITEM_DB_VERSION;
			m_Length = 2;
			m_Result = GUILDSTORAGE_ADB_SUCCESS;
			return true;
		}
		else if (cbBuffer < 2)
		{
			m_Length = 0;
			m_Result = GUILDSTORAGE_ADB_ERROR_DATA;
			return true;
		}
		else
		{
			const unsigned short Type = *reinterpret_cast<unsigned short*>(&Buffer[0]);
			if (3 <= Type && Type <= 6 && cbBuffer > 2)
			{
				CZLib zlib;
				unsigned long DataLength = sizeof(m_Data) - 2;
				const int err = zlib.Uncompress(&m_Data[2], &DataLength, &Buffer[2], cbBuffer - 2);
				if (err != Z_OK)
				{
					// ASB6 goes on after the message, so its result 1 is overwritten below; kept
					NCriticalErrorLog::GetObj()->WriteFmt("AsyncDBWork\\CLoadGuildStoreADBWork.cpp", 92,
						"guild stored item uncompress: error %d, (GDID: %d)", err, m_GDID);
					m_Result = GUILDSTORAGE_ADB_ERROR_DATA;
				}
				*reinterpret_cast<unsigned short*>(&m_Data[0]) = Type;
				m_Length = DataLength + 2;
				m_Result = GUILDSTORAGE_ADB_SUCCESS;
				return true;
			}
			else
			{
				m_Length = (unsigned int)cbBuffer > sizeof(m_Data) ? sizeof(m_Data) : cbBuffer;
				memcpy_s(m_Data, sizeof(m_Data), Buffer, m_Length);
				m_Result = GUILDSTORAGE_ADB_SUCCESS;
				return true;
			}
		}
	default:
		break;  // m_Result stays as it was, as in the exe (0x640ca0)
	}
	return true;
}

// OFFSET: 0x006CC61B
// FUNCTION: fn_17989
CGuildStoreUpdateItemADBWork::CGuildStoreUpdateItemADBWork()
	: NAsyncDBWork(TYPE_UPDATE_ITEM_GUILD_STORE), m_AID(0), m_GDID(0), m_GID(0), m_bTimeOver(false),
	  m_bAfterCloseStore(false), m_ItemDBFmtBuffer(ITEM_DB_BUFFER_SIZE)
{
	m_ItemDBFmtBuffer.Init();  // ASB6 and ASB7 never set m_Result here: only the query does
}

CGuildStoreUpdateItemADBWork::~CGuildStoreUpdateItemADBWork()
{
}

// OFFSET: 0x006CC988
// FUNCTION: fn_17993
void CGuildStoreUpdateItemADBWork::Init(const unsigned long in_AID, const int in_GDID, const unsigned long in_GID,
	const bool in_bAfterCloseStore, const bool in_bTimeOver)
{
	m_GID = in_GID;
	m_bTimeOver = in_bTimeOver;
	this->NAsyncDBWork::Init(in_AID);
	m_AID = in_AID;
	m_GDID = in_GDID;
	m_bAfterCloseStore = in_bAfterCloseStore;
	m_ItemDBFmtBuffer.Init();
}

// OFFSET: 0x006CC6F5
// FUNCTION: fn_17992
bool CGuildStoreUpdateItemADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLRETURN ret;
	if (m_ItemDBFmtBuffer.GetSize() > 0)
	{
		unsigned char Buffer[ITEM_DB_BUFFER_SIZE] = { 0 };
		unsigned long BufferSize = sizeof(Buffer) - 2;
		CZLib zlib;
		const int err = zlib.Compress(&Buffer[2], &BufferSize, m_ItemDBFmtBuffer.GetDataPtr() + 2, m_ItemDBFmtBuffer.GetSize() - 2);
		if (err != Z_OK)
		{
			NCriticalErrorLog::GetObj()->WriteFmtAlways("AsyncDBWork\\CGuildStoreUpdateItemADBWork.cpp", 68,
				"guild storage item compress: error %d", err);
			m_Result = GUILDSTORAGE_ADB_ERROR;
			return true;
		}
		const unsigned long DataLength = BufferSize + 2;
		*reinterpret_cast<short*>(&Buffer[0]) = ITEM_DB_VERSION;
		SQLINTEGER cbInt = 0;
		SQLINTEGER cbBuffer = sizeof(Buffer);  // the exe passes the whole buffer's length here (0x64098e), the real one as the column's size
		Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GDID, 0, &cbInt);
		Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_VARBINARY, DataLength, 0, Buffer, 0, &cbBuffer);
		ret = Handler.ExecDirect("{ call usp_updateguildstore( ?, ? ) }");
	}
	else
	{
		SQLINTEGER cbInt = 0;
		Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_GDID, 0, &cbInt);
		ret = Handler.ExecDirect("{ call usp_updateguildstore( ?, NULL ) }");
	}
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		NCriticalErrorLog::GetObj()->WriteFmtAlways("AsyncDBWork\\CGuildStoreUpdateItemADBWork.cpp", 0x5b, "%s", Handler.GetErrorString().c_str());
		NCriticalErrorLog::GetObj()->WriteFmtAlways("AsyncDBWork\\CGuildStoreUpdateItemADBWork.cpp", 0x5c, "guild store update fail GDID %d", m_GDID);
		m_Result = GUILDSTORAGE_ADB_ERROR;
		return false;
	}
	m_Result = GUILDSTORAGE_ADB_SUCCESS;
	return true;
}

#define GUILDSTORAGE_SQL_C_ITEMID SQL_C_SLONG
#define GUILDSTORAGE_SQL_ITEMID SQL_C_SLONG, SQL_INTEGER

// OFFSET: 0x006CC244
// FUNCTION: fn_17984
CInsertGuildStorageLogADBWork::CInsertGuildStorageLogADBWork()
	: NAsyncDBWork(TYPE_INSERTGUILDSTORAGELOG), m_Result(GUILDSTORAGE_ADB_ERROR_DATA), m_AID(0), m_GID(0),
	  m_GDID(0), m_ITID(0), m_Count(0), m_Action(0), m_RefiningLevel(0), m_UniqueID(0), m_isIdentified(0), m_ItemType(0),
	  m_Slot1(0), m_Slot2(0), m_Slot3(0), m_Slot4(0), m_Time(0)
{
	SecureZeroMemory(m_CharName, sizeof(m_CharName));
}

CInsertGuildStorageLogADBWork::~CInsertGuildStorageLogADBWork()
{
}

// OFFSET: 0x006CC564
// FUNCTION: fn_17988
void CInsertGuildStorageLogADBWork::Init(const unsigned long in_AID, const unsigned long in_GID,
	const std::string in_CharName, const int in_GDID, const ITEMID in_ITID, const int in_Count, const int in_Action,
	const int in_RefiningLevel, const __int64 in_UniqueID, const int in_isIdentified, const int in_ItemType,
	const ITEMID in_Slot1, const ITEMID in_Slot2, const ITEMID in_Slot3,
	const ITEMID in_Slot4, const __int64)
{
	this->NAsyncDBWork::Init(in_AID);
	m_GID = in_GID;
	m_GDID = in_GDID;
	m_ITID = in_ITID;
	m_Count = in_Count;
	m_Action = (short)in_Action;
	m_RefiningLevel = in_RefiningLevel;
	m_UniqueID = in_UniqueID;
	m_isIdentified = (short)in_isIdentified;
	m_ItemType = (short)in_ItemType;
	m_Slot1 = in_Slot1;
	m_Slot2 = in_Slot2;
	m_Slot3 = in_Slot3;
	m_AID = in_AID;
	m_Slot4 = in_Slot4;
	m_Time = (int)time(NULL);
	_snprintf_s(m_CharName, sizeof(m_CharName), _TRUNCATE, "%s", in_CharName.c_str());
}

// OFFSET: 0x006CC31C
// FUNCTION: fn_17987
bool CInsertGuildStorageLogADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbName = SQL_NTS;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_AID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, strlen(m_CharName), 0, m_CharName, 0, &cbName);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_GDID, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, GUILDSTORAGE_SQL_ITEMID, 0, 0, &m_ITID, 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_Count, 0, &cbInt);
	Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SHORT, SQL_BIT, 0, 0, &m_Action, 0, &cbInt);
	Handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_RefiningLevel, 0, &cbInt);
	Handler.BindParameter(8, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT, 0, 0, &m_UniqueID, 0, &cbInt);
	Handler.BindParameter(9, SQL_PARAM_INPUT, SQL_C_SHORT, SQL_BIT, 0, 0, &m_isIdentified, 0, &cbInt);
	Handler.BindParameter(10, SQL_PARAM_INPUT, SQL_C_SHORT, SQL_SMALLINT, 0, 0, &m_ItemType, 0, &cbInt);
	Handler.BindParameter(11, SQL_PARAM_INPUT, GUILDSTORAGE_SQL_ITEMID, 0, 0, &m_Slot1, 0, &cbInt);
	Handler.BindParameter(12, SQL_PARAM_INPUT, GUILDSTORAGE_SQL_ITEMID, 0, 0, &m_Slot2, 0, &cbInt);
	Handler.BindParameter(13, SQL_PARAM_INPUT, GUILDSTORAGE_SQL_ITEMID, 0, 0, &m_Slot3, 0, &cbInt);
	Handler.BindParameter(14, SQL_PARAM_INPUT, GUILDSTORAGE_SQL_ITEMID, 0, 0, &m_Slot4, 0, &cbInt);
	Handler.BindParameter(15, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_Time, 0, &cbInt);
	const SQLRETURN ret = Handler.ExecDirect(
		"{ call usp_insertGuildStorageLog2( ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("AsyncDBWork\\CInsertGuildStorageLogADBWork.cpp", 225, NULL);
		m_Result = GUILDSTORAGE_ADB_ERROR;
		return false;
	}
	m_Result = GUILDSTORAGE_ADB_SUCCESS;
	return true;
}

// OFFSET: 0x006CDDBD
// FUNCTION: fn_18031
CSelectGuildStorageLogADBWork::CSelectGuildStorageLogADBWork()
	: NAsyncDBWork(TYPE_SELECTGUILDSTORAGELOG), m_Result(GUILDSTORAGE_ADB_ERROR), m_AID(0), m_GDID(0), m_Param2(0)
{
}

CSelectGuildStorageLogADBWork::~CSelectGuildStorageLogADBWork()
{
}

// OFFSET: 0x006CE176
// FUNCTION: fn_18036
void CSelectGuildStorageLogADBWork::Init(const unsigned long in_AID, const int in_GDID, const int in_Param2)
{
	this->NAsyncDBWork::Init(in_AID);
	m_Param2 = in_Param2;
	m_AID = in_AID;
	m_GDID = in_GDID;
	m_List.clear();
}

// OFFSET: 0x006CDEAF
// FUNCTION: fn_18035
bool CSelectGuildStorageLogADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbName = SQL_NTS;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_GDID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_Param2, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{ call usp_getGuildStorageLog2( ?, ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("AsyncDBWork\\CSelectGuildStorageLogADBWork.cpp", 57, NULL);
		m_Result = GUILDSTORAGE_ADB_ERROR;
		return false;
	}

	GUILDSTORAGE_LOG_INFO info;
	SecureZeroMemory(&info, sizeof(info));
	int lastColumn = 0;
	Handler.BindCol(1, SQL_C_SLONG, &info.ID, 0, &cbInt);
	Handler.BindCol(2, SQL_C_CHAR, info.CharName, 24, &cbName);
	Handler.BindCol(3, GUILDSTORAGE_SQL_C_ITEMID, &info.ITID, 0, &cbInt);
	Handler.BindCol(4, SQL_C_SLONG, &info.Count, 0, &cbInt);
	Handler.BindCol(5, SQL_C_BIT, &info.Action, 0, &cbInt);
	Handler.BindCol(6, SQL_C_SLONG, &info.RefiningLevel, 0, &cbInt);
	Handler.BindCol(7, SQL_C_BIT, &info.isIdentified, 0, &cbInt);
	Handler.BindCol(8, SQL_C_SHORT, &info.ItemType, 0, &cbInt);
	Handler.BindCol(9, GUILDSTORAGE_SQL_C_ITEMID, &info.Slot[0], 0, &cbInt);
	Handler.BindCol(10, GUILDSTORAGE_SQL_C_ITEMID, &info.Slot[1], 0, &cbInt);
	Handler.BindCol(11, GUILDSTORAGE_SQL_C_ITEMID, &info.Slot[2], 0, &cbInt);
	Handler.BindCol(12, GUILDSTORAGE_SQL_C_ITEMID, &info.Slot[3], 0, &cbInt);
	Handler.BindCol(13, SQL_C_CHAR, info.Time, 24, &cbName);
	Handler.BindCol(14, SQL_C_SLONG, &lastColumn, 0, &cbInt);
	for (;;)
	{
		ret = Handler.Fetch();
		if (SQL_NO_DATA == ret)
			break;
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString("AsyncDBWork\\CSelectGuildStorageLogADBWork.cpp", 142, NULL);
			m_Result = GUILDSTORAGE_ADB_ERROR_DATA;
			return false;
		}
		info.isLastColumnZero = lastColumn == 0;
		m_List.push_back(info);
	}
	m_Result = GUILDSTORAGE_ADB_SUCCESS;
	return true;
}

namespace
{
#pragma pack(push, 1)
struct PACKET_ZC_ACK_GUILDSTORAGE_LOG  // 0x9da
{
	short PacketType;
	short PacketLength;
	short result;  // 0 more follow, 1 the last part, 2 no log, 3 failed
	short count;
};
#pragma pack(pop)

// ASB6 0x64370a: the log goes out from its end 30 lines at a time, one packet every 100 ms
class CTask_SendSchedulerGuildStorageLog : public ActorScheduler::CTask
{
private:
	int m_Unknown;  // +0xc: 0, not read
	std::vector<GUILDSTORAGE_LOG_INFO> m_List;  // +0x10

public:
	CTask_SendSchedulerGuildStorageLog(const std::vector<GUILDSTORAGE_LOG_INFO> in_List)
		: CTask(115, timeGetTime()), m_Unknown(0), m_List(in_List)
	{
	}
	virtual ~CTask_SendSchedulerGuildStorageLog() {}

	virtual bool operator()(CActor* in_cpActor)
	{
		PACKET_ZC_ACK_GUILDSTORAGE_LOG header = { 0 };
		header.PacketType = 0x9da;
		if (m_List.empty())
		{
			header.PacketLength = sizeof(header);
			header.result = 2;
			in_cpActor->Send(sizeof(header), (char*)&header);
		}
		else
		{
			std::vector<char> buf;
			buf.insert(buf.end(), (char*)&header, (char*)&header + sizeof(header));
			if (m_List.size() >= 30)
			{
				for (int i = 0; i < 30; ++i)
				{
					const GUILDSTORAGE_LOG_INFO info = m_List.back();
					buf.insert(buf.end(), (char*)&info, (char*)&info + sizeof(info));
					m_List.pop_back();
				}
				PACKET_ZC_ACK_GUILDSTORAGE_LOG* packet = (PACKET_ZC_ACK_GUILDSTORAGE_LOG*)&buf[0];
				packet->count = 30;
				packet->PacketLength = (short)buf.size();
				if (m_List.size() == 0)
				{
					packet->result = 1;
					in_cpActor->Send(packet->PacketLength, (char*)packet);
				}
				else
				{
					packet->result = 0;
					in_cpActor->Send(packet->PacketLength, (char*)packet);
					m_Time = timeGetTime() + 100;
					return false;
				}
			}
			else
			{
				// the rest goes out in the list's order, not from its end
				for (std::vector<GUILDSTORAGE_LOG_INFO>::iterator it = m_List.begin(); it != m_List.end(); ++it)
				{
					const GUILDSTORAGE_LOG_INFO info = *it;
					buf.insert(buf.end(), (char*)&info, (char*)&info + sizeof(info));
				}
				PACKET_ZC_ACK_GUILDSTORAGE_LOG* packet = (PACKET_ZC_ACK_GUILDSTORAGE_LOG*)&buf[0];
				packet->result = 1;
				packet->count = (short)m_List.size();
				packet->PacketLength = (short)buf.size();
				in_cpActor->Send(packet->PacketLength, (char*)packet);
				m_List.clear();
			}
		}
		return true;
	}
};
}

// OFFSET: 0x006D0CF8
// FUNCTION: fn_18097
void NAsyncDBMgr::ProcessDBWork_LOAD_GUILDSTORE(CLoadGuildStoreADBWork* const in_cpWork)
{
	CPC* cpPC = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_cpWork->m_AID, PC_TYPE);
	if (NULL == cpPC)
		return;
	const int EFST_NOACTION_WAIT_Identity = cpPC->GetEffective(EFST_NOACTION_WAIT, 0);
	if (0 == EFST_NOACTION_WAIT_Identity)
	{
		cpPC->AddErrorCnt("AsyncDBWork\\NAsyncDBMgr.cpp", 0x9fb, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt("AsyncDBWork\\NAsyncDBMgr.cpp", 0x9fc, "[EFST_NOACTION_WAIT] %d,%d,%d",
			cpPC->GetEffective(EFST_NOACTION_WAIT, 0), cpPC->GetEffective(EFST_NOACTION_WAIT, 1),
			cpPC->GetEffective(EFST_NOACTION_WAIT, 2));
		return;
	}
	if (EFST_NOACTION_WAIT_Identity == in_cpWork->GetIdentity())
		cpPC->ResetEffective(EFST_NOACTION_WAIT, EFST_NOACTION_WAIT_Identity);
	if (GUILDSTORAGE_ADB_SUCCESS != in_cpWork->m_Result)
	{
		cpPC->AddErrorCnt("AsyncDBWork\\NAsyncDBMgr.cpp", 0xa07, 4, timeGetTime());
		return;
	}
	cpPC->m_pcitemInventoryMgr.ParseDBFmtGuildStoreItemData(in_cpWork->m_Length, in_cpWork->m_Data);
}

// OFFSET: 0x006D0650
// FUNCTION: fn_18090
void NAsyncDBMgr::ProcessDBWork_SAVE_GUILDSTORE(CGuildStoreUpdateItemADBWork* const in_cpWork)
{
	if (in_cpWork->m_bAfterCloseStore == true)
	{
#pragma pack(push, 1)
		struct PACKET_ZI_REQ_CLOSE_GUILD_STORAGE  // 0x2ac8, field names ours
		{
			short PacketType;
			unsigned char isTimeOver;
			int GDID;
			unsigned long GID;
			int serverID;

			PACKET_ZI_REQ_CLOSE_GUILD_STORAGE() : serverID(0) {}
		} packet;
#pragma pack(pop)
		packet.PacketType = 0x2ac8;
		packet.isTimeOver = in_cpWork->m_bTimeOver;
		packet.GDID = in_cpWork->m_GDID;
		packet.GID = in_cpWork->m_GID;
		packet.serverID = g_serverInfo.GetLocalServerID();
		CCharacterMgr::GetObj()->SendToIServer(sizeof(packet), (char*)&packet);
	}
	CPC* cpPC = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_cpWork->m_AID, PC_TYPE);
	if (NULL == cpPC)
		return;
	const int EFST_NOACTION_WAIT_Identity = cpPC->GetEffective(EFST_NOACTION_WAIT, 0);
	if (0 == EFST_NOACTION_WAIT_Identity)
	{
		cpPC->AddErrorCnt("AsyncDBWork\\NAsyncDBMgr.cpp", 2596, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt("AsyncDBWork\\NAsyncDBMgr.cpp", 2597, "[EFST_NOACTION_WAIT] %d,%d,%d",
			cpPC->GetEffective(EFST_NOACTION_WAIT, 0), cpPC->GetEffective(EFST_NOACTION_WAIT, 1),
			cpPC->GetEffective(EFST_NOACTION_WAIT, 2));
		return;
	}
	if (EFST_NOACTION_WAIT_Identity == in_cpWork->GetIdentity())
		cpPC->ResetEffective(EFST_NOACTION_WAIT, EFST_NOACTION_WAIT_Identity);
	if (GUILDSTORAGE_ADB_SUCCESS != in_cpWork->m_Result)
	{
		cpPC->AddErrorCnt("AsyncDBWork\\NAsyncDBMgr.cpp", 2611, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmtAlways("AsyncDBWork\\NAsyncDBMgr.cpp", 0xa34,
			"guild storage update fail GDID(%d) AID(%d)", in_cpWork->m_GDID, in_cpWork->m_AID);
		return;
	}
	if (in_cpWork->m_bAfterCloseStore == true)
	{
		cpPC->m_isGuildStoreOpen = false;
		CPCItemInventoryMgr& inventoryMgr = cpPC->m_pcitemInventoryMgr;
		inventoryMgr.m_storeItem.Reset();
	}
}

// OFFSET: 0x006D099D
// FUNCTION: fn_18093
void NAsyncDBMgr::ProcessDBWork_INSERT_GUILDSTORAGE_LOG(CInsertGuildStorageLogADBWork* const in_cpWork)
{
	CPC* cpPC = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_cpWork->m_AID, PC_TYPE);
	if (NULL == cpPC)
		return;
	const int EFST_NOACTION_WAIT_Identity = cpPC->GetEffective(EFST_NOACTION_WAIT, 0);
	if (0 == EFST_NOACTION_WAIT_Identity)
	{
		cpPC->AddErrorCnt("AsyncDBWork\\NAsyncDBMgr.cpp", 0xa48, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt("AsyncDBWork\\NAsyncDBMgr.cpp", 0xa49, "[EFST_NOACTION_WAIT] %d,%d,%d",
			cpPC->GetEffective(EFST_NOACTION_WAIT, 0), cpPC->GetEffective(EFST_NOACTION_WAIT, 1),
			cpPC->GetEffective(EFST_NOACTION_WAIT, 2));
		return;
	}
	if (EFST_NOACTION_WAIT_Identity == in_cpWork->GetIdentity())
		cpPC->ResetEffective(EFST_NOACTION_WAIT, EFST_NOACTION_WAIT_Identity);
	if (GUILDSTORAGE_ADB_SUCCESS != in_cpWork->m_Result)
		cpPC->AddErrorCnt("AsyncDBWork\\NAsyncDBMgr.cpp", 0xa54, 4, timeGetTime());
}

// OFFSET: 0x006D157E
// FUNCTION: fn_18109
void NAsyncDBMgr::ProcessDBWork_SELECT_GUILDSTORAGE_LOG(CSelectGuildStorageLogADBWork* const in_cpWork)
{
	CPC* cpPC = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_cpWork->m_AID, PC_TYPE);
	if (NULL == cpPC)
		return;
	const int EFST_NOACTION_WAIT_Identity = cpPC->GetEffective(EFST_NOACTION_WAIT, 0);
	if (0 == EFST_NOACTION_WAIT_Identity)
	{
		cpPC->AddErrorCnt("AsyncDBWork\\NAsyncDBMgr.cpp", 2852, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt("AsyncDBWork\\NAsyncDBMgr.cpp", 2853, "[EFST_NOACTION_WAIT] %d,%d,%d",
			cpPC->GetEffective(EFST_NOACTION_WAIT, 0), cpPC->GetEffective(EFST_NOACTION_WAIT, 1),
			cpPC->GetEffective(EFST_NOACTION_WAIT, 2));
		return;
	}
	if (EFST_NOACTION_WAIT_Identity == in_cpWork->GetIdentity())
		cpPC->ResetEffective(EFST_NOACTION_WAIT, EFST_NOACTION_WAIT_Identity);
	if (GUILDSTORAGE_ADB_SUCCESS != in_cpWork->m_Result)
	{
		cpPC->AddErrorCnt("AsyncDBWork\\NAsyncDBMgr.cpp", 2867, 4, timeGetTime());
		return;
	}
	std::vector<GUILDSTORAGE_LOG_INFO> List = in_cpWork->m_List;
	cpPC->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(
		new (std::nothrow) CTask_SendSchedulerGuildStorageLog(List)));
}
