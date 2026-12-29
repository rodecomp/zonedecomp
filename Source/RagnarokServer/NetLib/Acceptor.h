// Gravity's CAcceptHandler and accept helpers (lobby server, NetLib/Acceptor.h).
#ifndef	__ACCEPTOR
#define	__ACCEPTOR

class	CAcceptHandler;

typedef struct _ACCEPT_PARM	// used by AcceptThread
{
	DWORD ip;	// network byte order
	short port;
	int	  backlog;
	UINT  ipLog;
	CAcceptHandler *handler;
} ACCEPT_PARM, *LPACCEPT_PARM;

class	CAcceptHandler {
	public:
		CAcceptHandler();
		~CAcceptHandler();
		virtual BOOL OnConnect(SOCKET s, DWORD ip) = 0;  // the zone's revision has no flag
};

extern	unsigned __stdcall	AcceptThread(void * p);
extern	unsigned __stdcall	AcceptThread2(void * p);
extern	bool				IsPrivateIPAddr(DWORD dwIP);
enum { PUBLIC_OR_PRIVATE_IP_ADDRESS = 0, PUBLIC_IP_ADDRESS, PRIVATE_IP_ADDRESS};
extern  DWORD				GetLocalIPAddr( int type = PUBLIC_OR_PRIVATE_IP_ADDRESS);

#endif
