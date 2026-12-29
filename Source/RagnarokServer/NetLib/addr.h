// Addr: an IPv4 address and port (the lobby server's NetLib/addr.h).
#ifndef	__ADDR
#define	__ADDR

#include	"stdafx.h"

struct	Addr {
	public:
		DWORD	ip;
		int		port;
		void	GetIp(char *buffer) const;
		void	SetIp(const char *buffer);
};

class	addrCompare {
	public:
		bool	operator()(const Addr &first, const Addr &second) const;
};

inline	void	Addr :: GetIp(char *buffer) const
{
	in_addr		temp;

	temp.S_un.S_addr = ip;
	strcpy(buffer, inet_ntoa(temp));
}

inline	void	Addr :: SetIp(const char *buffer)
{
	ip = inet_addr(buffer);
}

inline	bool	addrCompare :: operator()(const Addr &first, const Addr &second) const
{
		return	first.ip < second.ip;	// ip compare, ignore port compare
}

#endif
