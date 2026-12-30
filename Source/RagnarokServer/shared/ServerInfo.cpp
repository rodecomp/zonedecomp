// CServerInfo: the lobby server's copy (shared/ServerInfo.cpp) fixed back to the base build: the table is read with
// plain SELECTs (FOREIGN_LANGUAGE), each entry keeps its addresses as text, and the local server is the zone entry
// with the given SID (or, for SID -1, the zone entry on this machine's address).
#include	"stdafx.h"
#include	"ServerInfo.h"
#include "AegisChanges.h"
#include	"NIPAddr.h"
#include	<new>

// ASB6 has these getters const

#include	"ThreadTextAsb6.inl"

enum { PUBLIC_OR_PRIVATE_IP_ADDRESS };
extern DWORD GetLocalIPAddr(int type);
extern char g_GlobaldbPWD[];
static const char GLOBALINFO_DSN_FILE[] = "globalinfo.dsn";

// OFFSET: 0x0075A00F
// FUNCTION: fn_22065
CThreadText::CThreadText()
{
	::InitializeCriticalSection(&m_CS);
}

// OFFSET: 0x0075A13D
// FUNCTION: fn_22069
CThreadText::~CThreadText()
{
	::DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x0075A216
// FUNCTION: fn_22072
char* CThreadText::Get()
{
	NSYSTEM::NSyncObject sync(m_CS);
	int threadID = (int)::GetCurrentThread();
	if (m_Buffers.find(threadID) == m_Buffers.end())
		m_Buffers[threadID] = TEXT_BUFFER();
	return m_Buffers[threadID].text;
}

// OFFSET: 0x00756047
// FUNCTION: fn_21888
DWORD	CServerInfo::GetLocalIPAddr(int Type)
{
	return ::GetLocalIPAddr(Type);
}


// OFFSET: 0x0075608D
// FUNCTION: fn_21890
DWORD	CServerInfo::GetServerIPAddr(int SID)
{
	ServerInfoMAP::const_iterator	iterator = m_serverInfoMap.find(SID);
	if (iterator != m_serverInfoMap.end())
	{
		return	iterator->second->ip;
	}
	return	NULL;
}

// OFFSET: 0x007560C0
// FUNCTION: fn_21891
int		CServerInfo::GetServerPort(int SID)
{
	ServerInfoMAP::const_iterator	iterator = m_serverInfoMap.find(SID);
	if (iterator != m_serverInfoMap.end())
	{
		return	iterator->second->Port;
	}
	return	NULL;
}

// OFFSET: 0x0075662F
// FUNCTION: fn_21897
void	CServerInfo::SetServerPort(int SID, int port)
{
	ServerInfoMAPIterator	iterator = m_serverInfoMap.find(SID);
	if (iterator != m_serverInfoMap.end())
		iterator->second->Port = port;
}

// OFFSET: 0x00756027
// FUNCTION: fn_21887
int		CServerInfo::GetDestinationSID(int target)
{
	if (target == TARGET_ONE_SID)
		return	m_localServerInfo.DestinationOneSID;
	else if (target == TARGET_TWO_SID)
		return	m_localServerInfo.DestinationTwoSID;
	else
		return	m_localServerInfo.SID;
}

// OFFSET: 0x007560F3
// FUNCTION: fn_21892
DWORD	CServerInfo::GetServerPrivateIPAddr(int SID)
{
	ServerInfoMAP::const_iterator	iterator = m_serverInfoMap.find(SID);
	if (iterator != m_serverInfoMap.end())
	{
		struct	_SERVERINFO* pServerInfo = iterator->second;
		return	pServerInfo->PrivateIP;
	}
	return	0;
}

// OFFSET: 0x007565F2
// FUNCTION: fn_21896
void	CServerInfo::Set(int SID, bool bReady, bool bOverpopulation)
{
	ServerInfoMAPIterator	iterator;

	if ((iterator = m_serverInfoMap.find(SID)) != m_serverInfoMap.end()) {
		iterator->second->bReady = bReady;
		iterator->second->bOverpopulation = bOverpopulation;
	}
}

// OFFSET: 0x007565B4
// FUNCTION: fn_21895
bool	CServerInfo::IsActive(int SID) const
{
	ServerInfoMAP::const_iterator	iterator = m_serverInfoMap.find(SID);
	if (iterator == m_serverInfoMap.end())
		return false;
	return iterator->second->bReady && !iterator->second->bOverpopulation;
}

// OFFSET: 0x00756126
// FUNCTION: fn_21893
int		CServerInfo::GetServerPrivatePort(int SID)
{
	ServerInfoMAPIterator	iterator;

	if ((iterator = m_serverInfoMap.find(SID)) != m_serverInfoMap.end()) {
		struct	_SERVERINFO* pServerInfo = iterator->second;
		return	pServerInfo->PrivatePort;
	}
	return	0;
}


CServerInfo* CServerInfo::m_cpSelf = NULL;

// OFFSET: 0x00755E29
// FUNCTION: fn_21880
CServerInfo::CServerInfo()
{
	m_localServerInfo.ip = 0;
	m_localServerInfo.SID = -1;
	m_bOK = true;
}

// OFFSET: 0x00755EC5
// FUNCTION: fn_21882
CServerInfo::~CServerInfo()
{
	ServerInfoMAP& infos = m_serverInfoMap;
	for (ServerInfoMAPIterator it = infos.begin(); it != infos.end(); ++it)
		delete it->second;
	infos.clear();
}

// OFFSET: 0x00755FA2
// FUNCTION: fn_21885
bool CServerInfo::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new(std::nothrow) CServerInfo();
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

// OFFSET: 0x0075600F
// FUNCTION: fn_21886
void CServerInfo::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// 0x6875df: the servers from globalinfo's GetServerInfo2. The local one is the zone server entry on this machine's
// address with the given SID (any with SID -1). False if the database fails.
// OFFSET: 0x00756159
// FUNCTION: fn_21894
bool CServerInfo::Init2(const int in_Type, const int in_SID)
{
	m_localServerInfo.ip = GetLocalIPAddr(PUBLIC_OR_PRIVATE_IP_ADDRESS);
	m_localServerInfo.IPstr = NIPAddapter(NIPAddr(m_localServerInfo.ip));

	NODBCSessionHandler Handler(DBNAME::global);
	SQLRETURN ret = Handler.ExecDirect("{call GetServerInfo2}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\shared\\cserverinfomgr.cpp", 367, NULL);
			Handler.Disconnect();
		}
		return false;
	}

	struct
	{
		int SID;
		int Type;
		int DestinationOneSID;
		int DestinationTwoSID;
		int Port;
		int PrivatePort;
		char IP[16];
		char Name[24];
		char PrivateIP[16];
	} row;
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbChar = SQL_NTS;
	SQLINTEGER cbOneSID = SQL_NULL_DATA;
	SQLINTEGER cbTwoSID = SQL_NULL_DATA;
	Handler.BindCol(1, SQL_C_SLONG, &row.SID, 0, &cbInt);
	Handler.BindCol(2, SQL_C_SLONG, &row.Type, 0, &cbInt);
	Handler.BindCol(3, SQL_C_CHAR, row.IP, sizeof(row.IP), &cbChar);
	Handler.BindCol(4, SQL_C_SLONG, &row.Port, 0, &cbInt);
	Handler.BindCol(5, SQL_C_SLONG, &row.DestinationOneSID, 0, &cbOneSID);
	Handler.BindCol(6, SQL_C_SLONG, &row.DestinationTwoSID, 0, &cbTwoSID);
	Handler.BindCol(7, SQL_C_CHAR, row.Name, 20, &cbChar);
	Handler.BindCol(8, SQL_C_CHAR, row.PrivateIP, sizeof(row.PrivateIP), &cbChar);
	Handler.BindCol(9, SQL_C_SLONG, &row.PrivatePort, 0, &cbInt);

	for (;;)
	{
		SecureZeroMemory(&row, sizeof(row));  // a NULL column stays 0
		ret = Handler.Fetch();
		if (SQL_NO_DATA == ret)
			break;

		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\shared\\cserverinfomgr.cpp", 411, NULL);
			Handler.Disconnect();
			return false;
		}

		SERVERINFO* pServerInfo = new(std::nothrow) SERVERINFO;
		if (pServerInfo == NULL)
			return false;

		pServerInfo->SID = row.SID;
		pServerInfo->Type = row.Type;
		pServerInfo->ip = NIPAddr(row.IP);
		pServerInfo->IPstr = NIPAddapter(NIPAddr(row.IP));
		pServerInfo->Port = row.Port;
		pServerInfo->DestinationOneSID = row.DestinationOneSID;
		pServerInfo->DestinationTwoSID = row.DestinationTwoSID;
		_snprintf_s(pServerInfo->Name, sizeof(pServerInfo->Name), _TRUNCATE, "%s", row.Name);
		pServerInfo->PrivateIP = NIPAddr(row.PrivateIP);
		pServerInfo->PrivateIPstr = NIPAddapter(NIPAddr(row.PrivateIP));
		pServerInfo->PrivatePort = row.PrivatePort;
		m_serverInfoMap[row.SID] = pServerInfo;

		if (in_SID != -1)
		{
			if (in_SID == row.SID && in_Type == row.Type &&
				(m_localServerInfo.ip == pServerInfo->ip || m_localServerInfo.ip == pServerInfo->PrivateIP))
			{
				m_localServerInfo.SID = row.SID;
				m_localServerInfo.Type = row.Type;
				m_localServerInfo.Port = row.Port;
				m_localServerInfo.DestinationOneSID = row.DestinationOneSID;
				m_localServerInfo.DestinationTwoSID = row.DestinationTwoSID;
				_snprintf_s(m_localServerInfo.Name, sizeof(m_localServerInfo.Name), _TRUNCATE, "%s", row.Name);
			}
		}
		else
		{
			if (in_Type == row.Type &&
				(m_localServerInfo.ip == pServerInfo->ip || m_localServerInfo.ip == pServerInfo->PrivateIP))
			{
				m_localServerInfo.SID = row.SID;
				m_localServerInfo.Type = row.Type;
				m_localServerInfo.Port = row.Port;
				m_localServerInfo.DestinationOneSID = row.DestinationOneSID;
				m_localServerInfo.DestinationTwoSID = row.DestinationTwoSID;
				_snprintf_s(m_localServerInfo.Name, sizeof(m_localServerInfo.Name), _TRUNCATE, "%s", row.Name);
			}
		}
	}
	return true;
}

// OFFSET: 0x00756057
// FUNCTION: fn_21889
const char* CServerInfo::GetServerName(int SID)
{
	ServerInfoMAPIterator iter = m_serverInfoMap.find(SID);
	if (iter != m_serverInfoMap.end())
		return iter->second->Name;
	return "unknown";
}

