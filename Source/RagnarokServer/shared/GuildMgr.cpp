// CGuildMgr: the lobby server's copy (shared/GuildMgr.cpp).
#include	"stdafx.h"
#include	"GuildMgr.h"


CGuildMgr :: CGuildMgr()
{
}

CGuildMgr :: ~CGuildMgr()
{
	ClearGuildInfo();
}

void	CGuildMgr :: Init()
{
}

// OFFSET: 0x0075D92B
// FUNCTION: fn_22235
void	CGuildMgr :: ClearGuildInfo()
{
	std::map<DWORD, CGuild *>::iterator	iter;
	for (iter = m_guildInfo.begin(); iter != m_guildInfo.end();) {
		CGuild *	pInfo = iter->second;
		iter = m_guildInfo.erase(iter);
		delete	pInfo;
	}

}

// OFFSET: 0x0075D8D3
// FUNCTION: fn_22234
BOOL	CGuildMgr :: AddGuild(CGuild *guild)
{
	if (guild == NULL)
		return FALSE;

	std::map<DWORD, CGuild *>::iterator	iter;
	if ((iter=m_guildInfo.find(guild->GetGDID())) != m_guildInfo.end())
		return FALSE;

	m_guildInfo[guild->GetGDID()] = guild;

	return TRUE;
}

// OFFSET: 0x0044DBED
// FUNCTION: fn_02473
CGuild *	CGuildMgr :: SearchGuild(DWORD GDID)
{
	std::map<DWORD, CGuild*>::iterator	iter;
	if ((iter=m_guildInfo.find(GDID)) != m_guildInfo.end()) {
		return	iter->second;
	}
	return	NULL;
}
