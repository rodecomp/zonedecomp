// CGuildMgr: the lobby server's copy (shared/GuildMgr.h): the guilds by GDID. The zone's CZGuildMgr derives from it.
#ifndef __CGUILDMGR_H__
#define __CGUILDMGR_H__

#include	"stdafx.h"
#include	"Guild.h"
#include	<map>

class	CGuildMgr {
	public:
		CGuild *		SearchGuild(DWORD GDID);
						CGuildMgr();
		virtual			~CGuildMgr();
		virtual void	Init();
		void			ClearGuildInfo();
		BOOL			AddGuild(CGuild *guild);

		DWORD				GetGuildSize(){return m_guildInfo.size();}
	protected:
		std::map<DWORD, CGuild *>	m_guildInfo;
};

#endif
