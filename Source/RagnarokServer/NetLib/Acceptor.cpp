#include "../shared/AegisChanges.h"
#include	"StdAfx.h"
#include	"Acceptor.h"

#pragma warning( disable : 4996 )



unsigned __stdcall AcceptThread(void * p) 
{
	LPACCEPT_PARM ap = (LPACCEPT_PARM)p;
	DWORD ip	  = ap->ip;
	short port    = ap->port;
	int   backlog = ap->backlog;
	CAcceptHandler * handler = ap->handler;

	//	create a listening socket
	SOCKET listener = WSASocket(AF_INET, SOCK_STREAM, 0, NULL, 0, WSA_FLAG_OVERLAPPED);
	if (listener == INVALID_SOCKET)
	{
		MessageBox(NULL, "WSASocket() failed: listener", "error", MB_OK);
		ExitProcess(1);
		return 0;
	}

	SOCKADDR_IN		hostAddr;
	memset( &hostAddr, 0, sizeof(hostAddr));
	hostAddr.sin_family			= AF_INET;
	hostAddr.sin_addr.s_addr	= ip;
	hostAddr.sin_port			= htons(port);

	int result = bind(listener, (PSOCKADDR)&hostAddr, sizeof(hostAddr));
	if (result == SOCKET_ERROR)	{
		MessageBox(NULL, "bind() failed: listener", "error", MB_OK);
		ExitProcess(1);
		return 0;
	}

	result = listen(listener, backlog);
	if (result == SOCKET_ERROR)	{
		MessageBox(NULL, "listen() failed: listener", "error", MB_OK);
		ExitProcess(1);
		return 0;
	}

	//	start listening remote connection
	SOCKADDR_IN		remoteAddr;
	SOCKET			acceptedSocket;

	while (1) {
	//	::OutputDebugString( "AcceptThread" ) ;
		//	accept incoming connection
		int		sockLen = sizeof(remoteAddr);
		acceptedSocket = WSAAccept(listener,(struct sockaddr *)&remoteAddr, &sockLen, NULL, 0);
		if (acceptedSocket == SOCKET_ERROR) {
            Sleep(1) ;
			continue;
		}

		DWORD ip = remoteAddr.sin_addr.S_un.S_addr;
		if (ap->ipLog) {		
			char buf[32];
			wsprintf(buf, "%s\n", inet_ntoa(remoteAddr.sin_addr));
			OutputDebugString(buf);
		}

		
		if( FALSE == handler->OnConnect(acceptedSocket, ip)) {
			closesocket(acceptedSocket);
			continue;
		}
	}
	return	0;
}

unsigned __stdcall AcceptThread2(void * p) 
{
	LPACCEPT_PARM ap = (LPACCEPT_PARM)p;
	DWORD ip	  = ap->ip;
	short port    = ap->port;
	int   backlog = ap->backlog;
	CAcceptHandler * handler = ap->handler;

	//	create a listening socket
	SOCKET listener = WSASocket(AF_INET, SOCK_STREAM, 0, NULL, 0, WSA_FLAG_OVERLAPPED);
	if (listener == INVALID_SOCKET)
	{
		MessageBox(NULL, "WSASocket() failed: listener", "error", MB_OK);
		ExitProcess(1);
		return 0;
	}

	SOCKADDR_IN		hostAddr;
	memset( &hostAddr, 0, sizeof(hostAddr));
	hostAddr.sin_family			= AF_INET;
	hostAddr.sin_addr.s_addr	= ip;
	hostAddr.sin_port			= htons(port);

	int result = bind(listener, (PSOCKADDR)&hostAddr, sizeof(hostAddr));
	if (result == SOCKET_ERROR)	{
		MessageBox(NULL, "bind() failed: listener", "error", MB_OK);
		ExitProcess(1);
		return 0;
	}

	result = listen(listener, backlog);
	if (result == SOCKET_ERROR)	{
		MessageBox(NULL, "listen() failed: listener", "error", MB_OK);
		ExitProcess(1);
		return 0;
	}

	//	start listening remote connection
	SOCKADDR_IN		remoteAddr;
	SOCKET			acceptedSocket;

	while (1) {
	//	::OutputDebugString( "AcceptThread" ) ;
		//	accept incoming connection
		int		sockLen = sizeof(remoteAddr);
		acceptedSocket = WSAAccept(listener,(struct sockaddr *)&remoteAddr, &sockLen, NULL, 0);
		if (acceptedSocket == SOCKET_ERROR) {
            Sleep(1) ;
			continue;
		}

		DWORD ip = remoteAddr.sin_addr.S_un.S_addr;
		if (ap->ipLog) {		
			char buf[32];
			wsprintf(buf, "%s\n", inet_ntoa(remoteAddr.sin_addr));
			OutputDebugString(buf);
		}

		
		if( FALSE == handler->OnConnect(acceptedSocket, ip)) {
			closesocket(acceptedSocket);
			continue;
		}
	}
	return	0;
}

////////////////////////////////////////////////////////////////////////////////
// Checks for public (internet) IP addresses
// original source by kangho
// transformation  by nanacool 
////////////////////////////////////////////////////////////////////////////////


// Returns a private or public IP address of this host, 0 if none.
// PUBLIC_OR_PRIVATE_IP_ADDRESS returns the first public one, else the first private one.
// network byte order
// OFFSET: 0x0074D1AA
// FUNCTION: fn_21548
DWORD GetLocalIPAddr( int type)
{
	char szName[255];
	if(SOCKET_ERROR == gethostname(szName, 255)) {
		char buf[256];
		sprintf_s(buf, sizeof(buf), "gethostname() fail! : %d", WSAGetLastError());
		OutputDebugString(buf);
		return 0;
	}

	PHOSTENT pHostinfo = gethostbyname(szName);
	if(NULL == pHostinfo) {
		char buf[256];
		sprintf_s(buf, sizeof(buf), "gethostbyname() fail! : %d", WSAGetLastError());
		OutputDebugString(buf);
		return 0;
	}

	DWORD ip, public_ip=0, private_ip=0;
	for(int i = 0; pHostinfo->h_addr_list[i]; i++) {
		ip = ((struct in_addr far *)(pHostinfo->h_addr_list[i]))->s_addr;
		if ( false == IsPrivateIPAddr(ip)) {
			if (ip && !public_ip) {
				public_ip = ip;
			}
		}
		else {
			if ( !private_ip) {
				private_ip = ip;
			}
		}
	}

	if ( PUBLIC_OR_PRIVATE_IP_ADDRESS == type) {
		if (public_ip) {
			OutputDebugString("GetLocalIPAddr(PUBLIC_OR_PRIVATE_IP_ADDRESS)  public ip addr!!\n");
			return public_ip;
		}
		else if(private_ip) {
			OutputDebugString("GetLocalIPAddr(PUBLIC_OR_PRIVATE_IP_ADDRESS)  private ip addr!!\n");
			return private_ip;
		}
		else
		{
			OutputDebugString("GetLocalIPAddr(PUBLIC_OR_PRIVATE_IP_ADDRESS)  there is not public or private ip addr\n");
			return 0;
		}
	} 
	else if ( PUBLIC_IP_ADDRESS == type) {
		if(public_ip)
			OutputDebugString("GetLocalIPAddr(PUBLIC_IP_ADDRESS)  public ip addr!!\n");
		else
			OutputDebugString("GetLocalIPAddr(PUBLIC_IP_ADDRESS)  there is not public ip addr\n");
		return public_ip;
	}
	else if ( PRIVATE_IP_ADDRESS == type) {
		if(private_ip)
			OutputDebugString("GetLocalIPAddr(PRIVATE_IP_ADDRESS)  private ip addr!!\n");
		else
			OutputDebugString("GetLocalIPAddr(PRIVATE_IP_ADDRESS)  there is not private ip addr\n");
		return private_ip;
	}
	else {
		OutputDebugString("GetLocalIPAddr type invalid\n");
		return 0;
	}
}

// OFFSET: 0x0074D15B
// FUNCTION: fn_21547
static DWORD GetDWORDIP2(LPSTR lpszIP)
{
	int a1,a2,a3,a4;
	sscanf(lpszIP, "%d.%d.%d.%d", &a1, &a2, &a3, &a4);
	//                      Low     l   h      High    l   h
	return (DWORD)MAKELONG(MAKEWORD(a4, a3), MAKEWORD(a2, a1));
}

static void GetTextIP2(DWORD dwIP, LPSTR lpszIP)
{
	WORD wLo = LOWORD(dwIP);
	WORD wHi  = HIWORD(dwIP);
	sprintf(lpszIP, "%d.%d.%d.%d", HIBYTE(wHi), LOBYTE(wHi), HIBYTE(wLo), LOBYTE(wLo));
}

// dwIP must be in network byte order!
// OFFSET: 0x0074D303
// FUNCTION: fn_21549
bool IsPrivateIPAddr(DWORD dwIP)
{
    WORD wLo = LOWORD(dwIP);
	WORD wHi  = HIWORD(dwIP);
	BYTE a, b, c, d;
	a = LOBYTE(wLo);
	b = HIBYTE(wLo);
	c = LOBYTE(wHi);
	d = HIBYTE(wHi);
	DWORD dwNewIP = MAKELONG(MAKEWORD(d, c), MAKEWORD(b, a));

	DWORD dwIP_1 = GetDWORDIP2("10.0.0.0");
	DWORD dwIP_2 = GetDWORDIP2("10.255.255.255");
	if(dwNewIP >= dwIP_1 && dwNewIP <= dwIP_2) return true;

	dwIP_1 = GetDWORDIP2("172.16.0.0");
	dwIP_2 = GetDWORDIP2("172.31.255.255");
	if(dwNewIP >= dwIP_1 && dwNewIP <= dwIP_2) return true;

	dwIP_1 = GetDWORDIP2("192.168.0.0");
	dwIP_2 = GetDWORDIP2("192.168.255.255");
	if(dwNewIP >= dwIP_1 && dwNewIP <= dwIP_2) return true;

	return false;
}



////////////////////////////////////////////////////////////////////////////////
// CAcceptHandler
////////////////////////////////////////////////////////////////////////////////

// OFFSET: 0x0074D14B
// FUNCTION: fn_21545
CAcceptHandler :: CAcceptHandler() 
{
}

CAcceptHandler :: ~CAcceptHandler() 
{
}
