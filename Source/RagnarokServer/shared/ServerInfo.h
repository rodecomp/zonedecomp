// CServerInfo: the servers' table (globalinfo's ServerInfo), read at startup. The lobby server's copy
// (shared/ServerInfo.h) as the base build has it: the zone's server entries carry their addresses as text and a
// ready/overpopulated state; the local server is found by SID (or by address, SID -1). Layout from the PDB.
#ifndef __SERVERINFO
#define	__SERVERINFO

#include	"stdafx.h"
#include	"ODBC.h"
#include	<map>
#include	<list>
#include	<string>

#pragma pack(1)

enum {	// server types
	ACCOUNTSERVERTYPE = 1, CHARACTERSERVERTYPE, ZONEPROCESSSERVERTYPE, INTERPROCESSTYPE, NPCSERVERTYPE, ENGLISHCHARACTERSERVERTYPE, MONITOR_SERVER,
};

enum {	// GetDestinationSID's targets
	LOCAL_SID, TARGET_ONE_SID, TARGET_TWO_SID
};

struct	SERVER_ADDR
{
	DWORD	ip;
	short	port;
	BYTE	name[20];
	WORD	usercount;
	WORD	state;
	WORD	property;
};

#pragma pack()  // ASB6 packs neither the entry (0x74 bytes) nor the class
typedef struct	_SERVERINFO {
	int		SID;
	int		Type;
	DWORD	ip;
	std::string	IPstr;
	int		Port;
	int		DestinationOneSID;
	int		DestinationTwoSID;
	char	Name[20];
	DWORD	PrivateIP;
	std::string	PrivateIPstr;
	int		PrivatePort;
	bool	bReady;
	bool	bOverpopulation;

	// OFFSET: 0x00755DE6
	// FUNCTION: fn_21879
	_SERVERINFO() : bReady(false), bOverpopulation(false) {}
	// OFFSET: 0x00755E70
	// FUNCTION: fn_21881
	virtual ~_SERVERINFO() {}
} SERVERINFO, *LPSERVERINFO;

typedef		std::map<int, SERVERINFO*>		ServerInfoMAP;
typedef		ServerInfoMAP::iterator		ServerInfoMAPIterator;

class	CServerInfo {	// CServerInfoMgr in ASB6, without a connection of its own (pooled sessions)
	public:
		// --- logon42 additions ---
		friend class CHSvrIOPacketHandler;
		// --- end logon42 additions ---
		// --- isvr63 additions ---
		friend class CISvrIOPacketHandler;
		// --- end isvr63 additions ---
						CServerInfo();
		virtual			~CServerInfo();

		int				GetServerPort(int SID);
		void	        SetServerPort(int SID, int port);
		DWORD			GetServerIPAddr(int SID);
		int				GetDestinationSID(int target);
		DWORD			GetLocalIPAddr(int type);
		DWORD			GetServerPrivateIPAddr(int SID);
		int				GetServerPrivatePort(int SID);
		void			Set(int SID, bool bReady, bool bOverpopulation);
		bool			IsActive(int SID) const;
		int				GetLocalServerID() { return m_localServerInfo.SID; }
		int				GetLocalServerPort() { return m_localServerInfo.Port; }  // procmgr65

		const char*		GetServerName(int SID);  // ASB6 0x687460; name ours
		bool			Init2(const int in_Type, const int in_SID);  // 0x756159
		static bool		CreateInstance();  // ASB6 0x6873ae
		static void		DestroyInstance();  // ASB6 0x687419
		static CServerInfo*	GetObj() { return m_cpSelf; }

	private:
		static CServerInfo*	m_cpSelf;  // ASB6 0x860c0c
		bool			m_bOK;
		int				m_localServerType;
		ServerInfoMAP	m_serverInfoMap;
		SERVERINFO		m_localServerInfo;
};

#define g_serverInfo	(*CServerInfo::GetObj())

#pragma pack()

#endif
