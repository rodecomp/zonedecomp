// CGuild: the lobby server's copy (shared/Guild.cpp) fixed back to the base build: experience clamped to INT_MAX, the
// buffers copied with memcpy_s, members found by GID, no dismiss times.
#include "AegisChanges.h"
#include	"stdafx.h"
#include	"Guild.h"


// OFFSET: 0x0075BF54
// FUNCTION: fn_22153
CGuild :: CGuild()
{
	m_GuildMInfoMPool.Init(MAXGUILD_MINFO);
	m_GuildAllyInfoMPool.Init(MAXGUILD_ALLYINFO);
	m_GuildBanishInfoMPool.Init(MAXGUILD_BANISHINFO);
	m_GuildMPositionMPool.Init(MAXGUILD_MPOSITION);
}

// OFFSET: 0x0075C30A
// FUNCTION: fn_22162
CGuild :: ~CGuild()
{
}

// OFFSET: 0x0075D56A
// FUNCTION: fn_22223
void	CGuild :: SetGuildInfo(GUILDINFO *Info)
{
	m_GDID			= Info->GDID;
	m_level			= Info->Level;
	strcpy(m_guildName, Info->Name);
	m_masterGID		= Info->MasterGID;
	m_maxUserNum	= Info->MaxUserNum;
	m_honor			= Info->Honor;
	m_virtue		= Info->Virtue;
	m_type			= Info->Type;
	m_class			= Info->Class;
	m_money			= Info->Money;
	m_arenaWin		= Info->ArenaWin;
	m_arenaLose		= Info->ArenaLose;
	m_arenaDrawn	= Info->ArenaDrawn;
	strcpy(m_manageLand, Info->ManageLand);
	m_exp			= ( Info->Exp < 0 ) ? 0x7FFFFFFF : Info->Exp;
	m_emblemVersion	= Info->EmblemVersion;
	m_lastMasterChangeTime	= Info->LastMasterChangeTime;
	m_point			= Info->Point;
	strcpy(m_desc, Info->Desc);
}

// OFFSET: 0x0075D462
// FUNCTION: fn_22220
void	CGuild :: Init()
{
	m_guildName[0]			= '\0';
	m_masterGID				= 0;
	m_GDID					= 0;
	m_arenaDrawn			= 0;
	m_arenaLose				= 0;
	m_arenaWin				= 0;
	m_class					= 0;
	m_desc[0]				= '\0';
	m_exp					= 0;
	m_emblemVersion			= 0;
	m_honor					= 0;
	m_level					= 1;
	m_manageLand[0]			= '\0';
	m_maxUserNum			= GD_BASE_MCOUNT;
	m_userNum				= 0;
	m_money					= 0;
	m_point					= 0;
	m_type					= 0;
	m_virtue				= 0;
	m_guildNotice.Notice[0]		= '\0';
	m_guildNotice.Subject[0]	= '\0';
	m_skillDataLength		= 0;
	m_skillPoint			= 0;
	DeleteAllyInfo();
	DeleteMInfo();
	DeleteBanishInfo();
	DeleteMPosition();
}

// OFFSET: 0x0075C86E
// FUNCTION: fn_22186
void	CGuild :: ClearAll()
{
	DeleteAllyInfo();
	DeleteMInfo();
	DeleteBanishInfo();
	DeleteMPosition();
	m_GDID = 0;
}

// OFFSET: 0x0075C891
// FUNCTION: fn_22187
void	CGuild :: DeleteAllyInfo()
{
	std::vector<GUILDALLYINFO *>::iterator	iter;
	for (iter = m_guildAllyInfo.begin(); iter != m_guildAllyInfo.end();) {
		m_GuildAllyInfoMPool.Free((*iter));
		iter = m_guildAllyInfo.erase(iter);
	}

	m_GuildAllyInfoMPool.Reset();
	m_guildAllyInfo.clear();
}

// OFFSET: 0x0075CA14
// FUNCTION: fn_22192
void	CGuild :: DeleteMInfo()
{
	std::vector<GUILDMINFO *>::iterator		iter;
	for (iter = m_guildMInfo.begin(); iter != m_guildMInfo.end();) {
		m_GuildMInfoMPool.Free((*iter));
		iter = m_guildMInfo.erase(iter);
	}
	m_GuildMInfoMPool.Reset();
	m_guildMInfo.clear();
}

// OFFSET: 0x0075C8ED
// FUNCTION: fn_22188
void	CGuild :: DeleteBanishInfo()
{
	std::vector<GUILDBANISHINFO *>::iterator	iter;
	for (iter = m_guildBanishInfo.begin(); iter != m_guildBanishInfo.end();) {
		m_GuildBanishInfoMPool.Free((*iter));
		iter = m_guildBanishInfo.erase(iter);
	}
}

// OFFSET: 0x0075CA70
// FUNCTION: fn_22193
void	CGuild :: DeleteMPosition()
{
	std::vector<GUILDMPOSITION *>::iterator	iter;
	for (iter = m_guildMPosition.begin(); iter != m_guildMPosition.end();) {
		m_GuildMPositionMPool.Free((*iter));
		iter = m_guildMPosition.erase(iter);
	}
}

// OFFSET: 0x0075C9CB
// FUNCTION: fn_22191
void	CGuild :: DeleteGuildMInfo(DWORD GID)
{
	std::vector<GUILDMINFO *>::iterator	iter;
	for (iter = m_guildMInfo.begin(); iter != m_guildMInfo.end(); iter++) {
		if ((*iter)->GID == GID){
			m_GuildMInfoMPool.Free((*iter));
			m_guildMInfo.erase(iter);
			return;
		}
	}
}

// OFFSET: 0x0075C975
// FUNCTION: fn_22190
void	CGuild :: DeleteGuildAllyInfo(DWORD GDID, int Type)
{
	std::vector<GUILDALLYINFO *>::iterator	iter;
	for (iter = m_guildAllyInfo.begin(); iter != m_guildAllyInfo.end(); iter++) {
		if ((*iter)->OpponentGDID==GDID && (*iter)->Relation==Type) {
			m_GuildAllyInfoMPool.Free((*iter));
			m_guildAllyInfo.erase(iter);
			return;
		}
	}
}

// OFFSET: 0x0075C68B
// FUNCTION: fn_22176
void	CGuild :: AddGuildAllyInfo(GUILDALLYINFO *Info)
{
	if (Info == NULL)
		return;

	m_guildAllyInfo.push_back(Info);
}

// OFFSET: 0x0075C6A7
// FUNCTION: fn_22177
void	CGuild :: AddGuildBanishInfo(GUILDBANISHINFO *Info)
{
	if (Info == NULL)
		return;
	m_guildBanishInfo.push_back(Info);
}

// OFFSET: 0x0075C780
// FUNCTION: fn_22180
void	CGuild :: AddGuildMPosition(GUILDMPOSITION *Info)
{
	if (Info == NULL)
		return;

	m_guildMPosition.push_back(Info);
}

// OFFSET: 0x0075C7B2
// FUNCTION: fn_22183
GUILDMINFO *	CGuild :: AllocGuildMInfo()
{
	return	m_GuildMInfoMPool.Alloc();
}

// OFFSET: 0x0075C79C
// FUNCTION: fn_22181
GUILDALLYINFO *		CGuild :: AllocGuildAllyInfo()
{
	return	m_GuildAllyInfoMPool.Alloc();
}

// OFFSET: 0x0075C7A7
// FUNCTION: fn_22182
GUILDBANISHINFO*	CGuild :: AllocGuildBanishInfo()
{
	return	m_GuildBanishInfoMPool.Alloc();
}

// OFFSET: 0x0075C7BD
// FUNCTION: fn_22184
GUILDMPOSITION	*	CGuild :: AllocGuildMPosition()
{
	return	m_GuildMPositionMPool.Alloc();
}

// OFFSET: 0x0075D4DE
// FUNCTION: fn_22221
void	CGuild :: InitGuildMInfo(GUILDMINFO *Guild, DWORD AID, DWORD GDID, DWORD GID, int Position, int Stat, int Level, int Job, int head, int headpal, int sex, int)
{
	Guild->AID			= AID;
	Guild->GDID			= GDID;
	Guild->GID			= GID;
	Guild->status		= Stat;
	Guild->PositionID	= Position;
	Guild->Level		= Level;
	Guild->head			= head;
	Guild->headPalette	= headpal;
	Guild->sex			= sex;
	Guild->MemberExp	= 0;
	Guild->job			= Job;
	Guild->Memo[0]		= '\0';
	Guild->Service		= 0;
}

// OFFSET: 0x0075CDBB
// FUNCTION: fn_22204
int		CGuild :: GetGuildMSize()
{
	return	m_guildMInfo.size();
}

// OFFSET: 0x0075CC59
// FUNCTION: fn_22199
int		CGuild :: GetGuildAllySize()
{
	return	m_guildAllyInfo.size();
}

// OFFSET: 0x0075CCF6
// FUNCTION: fn_22202
int		CGuild :: GetGuildMPosSize()
{
	return	m_guildMPosition.size();
}

// OFFSET: 0x0075CCE6
// FUNCTION: fn_22201
int		CGuild :: GetGuildBanishSize()
{
	return	m_guildBanishInfo.size();
}

// OFFSET: 0x0075CC69
// FUNCTION: fn_22200
void	CGuild :: GetGuildBanishInfo(char *Buf, int BufSize)
{
	GUILD_BAN_INFO	Info;
	int				Count = 0;
	std::vector<GUILDBANISHINFO *>::iterator		iter;
	for (iter = m_guildBanishInfo.begin(); iter != m_guildBanishInfo.end(); iter++) {
		Info.GID		= (*iter)->GID;
		strncpy(Info.reason, (*iter)->Reason, sizeof(Info.reason));
		memcpy_s(Buf + sizeof(GUILD_BAN_INFO)*Count, BufSize - sizeof(GUILD_BAN_INFO)*Count, &Info, sizeof(GUILD_BAN_INFO));
		Count++;
	}
}

// OFFSET: 0x0075CBD4
// FUNCTION: fn_22198
void	CGuild :: GetGuildAllyInfo(char *Buf, int BufSize)
{
	RELATED_GUILD_INFO	Info;
	int		Count = 0;
	std::vector<GUILDALLYINFO *>::iterator	iter;
	for (iter = m_guildAllyInfo.begin(); iter != m_guildAllyInfo.end(); iter++) {
		strncpy(Info.guildname, (*iter)->GuildName, NAME_LENGTH);
		Info.GDID		= (*iter)->OpponentGDID;
		Info.relation	= (*iter)->Relation;
		memcpy_s(Buf + sizeof(RELATED_GUILD_INFO)*Count, BufSize - sizeof(RELATED_GUILD_INFO)*Count, &Info, sizeof(RELATED_GUILD_INFO));
		Count++;
	}
}

// OFFSET: 0x0075CD06
// FUNCTION: fn_22203
void	CGuild :: GetGuildMPosition(char *Buf, int BufSize)
{
	GUILD_POSITION_INFO		Info;
	int		Count = 0;
	std::vector<GUILDMPOSITION *>::iterator	iter;
	for (iter = m_guildMPosition.begin(); iter != m_guildMPosition.end(); iter++) {
		Info.payRate	= (*iter)->Service;
		Info.positionID	= (*iter)->PositionID;
		Info.ranking	= (*iter)->Grade;
		Info.right		= 0;
		if ((*iter)->JoinRight)
			Info.right |= GUILD_RIGHT_JOIN;
		if ((*iter)->PenaltyRight)
			Info.right |= GUILD_RIGHT_PUNISHMENT;
		if ((*iter)->StorageRight)
			Info.right |= GUILD_RIGHT_STORAGE;

		memcpy_s(Buf + sizeof(GUILD_POSITION_INFO)*Count, BufSize - sizeof(GUILD_POSITION_INFO)*Count, &Info, sizeof(GUILD_POSITION_INFO));
		Count++;
	}
}

// OFFSET: 0x0075D055
// FUNCTION: fn_22215
int		CGuild :: GetServiceRate(DWORD PositionID)
{
	std::vector<GUILDMPOSITION *>::iterator	iter;
	for (iter = m_guildMPosition.begin(); iter != m_guildMPosition.end(); iter++) {
		if ((*iter)->PositionID == PositionID)
			return	(*iter)->Service;
	}
	return	0;
}

// OFFSET: 0x0075CF01
// FUNCTION: fn_22209
int		CGuild :: GetMemberExp(DWORD GID)
{
	for (std::vector<GUILDMINFO*>::iterator iter = m_guildMInfo.begin(); iter != m_guildMInfo.end(); iter++) {
		if ((*iter)->GID == GID)
			return	(*iter)->MemberExp;
	}
	return	0;
}

// Nothing for a guild of the highest level, for a member who has given the most, or at a rate that can't be
// OFFSET: 0x0075C7C8
// FUNCTION: fn_22185
__int64	CGuild :: GetServiceExp(DWORD GID, __int64 Exp)
{
	if (m_level >= 50 || GetMemberExp(GID) >= 0x7FFFFFFF)
		return	0;
	int rate = GetServiceRate(GetGuildPosID(GID));
	if (rate < 0 || rate > 50)
		return	0;
	__int64 guildExp = (int)((float)(rate * Exp) / 100.0f);
	__int64 memberExp = GetMemberExp(GID);
	return	memberExp + guildExp > 0x7FFFFFFF ? 0x7FFFFFFF - memberExp : guildExp;
}

// OFFSET: 0x0075CE40
// FUNCTION: fn_22207
void	CGuild :: GetGuildPosID(char *Buf, int BufSize)
{
	MEMBER_POSITION_ID_NAME_INFO	Info;
	int		Count = 0;
	std::vector<GUILDMPOSITION *>::iterator	iter;
	for (iter = m_guildMPosition.begin(); iter != m_guildMPosition.end(); iter++) {
		Info.positionID	= (*iter)->PositionID;
		strncpy(Info.posName, (*iter)->PosName, NAME_LENGTH);

		memcpy_s(Buf + sizeof(MEMBER_POSITION_ID_NAME_INFO)*Count, BufSize - sizeof(MEMBER_POSITION_ID_NAME_INFO)*Count, &Info, sizeof(MEMBER_POSITION_ID_NAME_INFO));
		Count++;
	}
}

// OFFSET: 0x0075CDCB
// FUNCTION: fn_22205
int		CGuild :: GetGuildMemberOnline()
{
	int		Count = 0;
	std::vector<GUILDMINFO*>::iterator	iter;
	for (iter = m_guildMInfo.begin(); iter != m_guildMInfo.end(); iter++) {
		if ((*iter)->status == GM_ONLINE) {
			Count++;
		}
	}
	return	Count;
}

// OFFSET: 0x0075CB27
// FUNCTION: fn_22196
int		CGuild :: GetAllyCount()
{
	int		Count = 0;
	std::vector<GUILDALLYINFO*>::iterator	iter;
	for (iter = m_guildAllyInfo.begin(); iter != m_guildAllyInfo.end(); iter++) {
		if ((*iter)->Relation == RELATED_GUILD_TYPE_ALLY) {
			Count++;
		}
	}
	return	Count;
}

// OFFSET: 0x0075CEBD
// FUNCTION: fn_22208
int		CGuild :: GetHostileCount()
{
	int		Count = 0;
	std::vector<GUILDALLYINFO*>::iterator	iter;
	for (iter = m_guildAllyInfo.begin(); iter != m_guildAllyInfo.end(); iter++) {
		if ((*iter)->Relation == RELATED_GUILD_TYPE_ENEMY) {
			Count++;
		}
	}
	return	Count;
}

// OFFSET: 0x0075CAB9
// FUNCTION: fn_22194
BOOL	CGuild :: FindAllyGuild(DWORD GDID)
{
	std::vector<GUILDALLYINFO*>::iterator	iter;
	for (iter = m_guildAllyInfo.begin(); iter != m_guildAllyInfo.end(); iter++) {
		if ((*iter)->Relation==RELATED_GUILD_TYPE_ALLY && (*iter)->OpponentGDID==GDID)
			return	TRUE;
	}
	return	FALSE;
}

// OFFSET: 0x0075CAF0
// FUNCTION: fn_22195
BOOL	CGuild :: FindHostileGuild(DWORD GDID)
{
	std::vector<GUILDALLYINFO*>::iterator	iter;
	for (iter = m_guildAllyInfo.begin(); iter != m_guildAllyInfo.end(); iter++) {
		if ((*iter)->Relation==RELATED_GUILD_TYPE_ENEMY && (*iter)->OpponentGDID==GDID)
			return	TRUE;
	}
	return	FALSE;
}

// OFFSET: 0x0075D6A4
// FUNCTION: fn_22226
void	CGuild :: UpdateMemberStatus(int Stat, int GID, short job, int Level, short sex, short head, short headpal, int)
{
	std::vector<GUILDMINFO*>::iterator	iter;
	for (iter = m_guildMInfo.begin(); iter != m_guildMInfo.end(); iter++) {
		if ((*iter)->GID == GID) {
			(*iter)->status			= Stat;
			(*iter)->sex			= sex;
			(*iter)->head			= head;
			(*iter)->headPalette	= headpal;
			(*iter)->job			= job;
			(*iter)->Level			= Level;
			return;
		}
	}
}

// the 2013 zone's PDB still declares this one; nothing calls it any more, so the linker drops it
void CGuild::DeleteGuildBanishInfo(unsigned long GID)
{
	for (std::vector<GUILDBANISHINFO *>::iterator it = m_guildBanishInfo.begin(); it != m_guildBanishInfo.end(); ++it)
	{
		if ((*it)->GID == GID)
		{
			m_GuildBanishInfoMPool.Free(*it);
			m_guildBanishInfo.erase(it);
			return;
		}
	}
}



// OFFSET: 0x0075D647
// FUNCTION: fn_22225
void	CGuild :: UpdateMemberPosition(DWORD PositionID, char *Name, int Service, int Storage, int Join, int Penalty)
{
	std::vector<GUILDMPOSITION*>::iterator	iter;
	for (iter = m_guildMPosition.begin(); iter != m_guildMPosition.end(); iter++) {
		if (PositionID == (*iter)->PositionID) {
			(*iter)->Service		= Service;
			(*iter)->StorageRight	= Storage;
			(*iter)->JoinRight		= Join;
			(*iter)->PenaltyRight	= Penalty;
			strncpy((*iter)->PosName, Name, NAME_LENGTH);
			return;
		}
	}
}

// OFFSET: 0x0075CE0F
// FUNCTION: fn_22206
int		CGuild :: GetGuildPosID(DWORD GID)
{
	std::vector<GUILDMINFO*>::iterator	iter;
	for (iter = m_guildMInfo.begin(); iter != m_guildMInfo.end(); iter++) {
		if ((*iter)->GID == GID) {
			return	(*iter)->PositionID;
		}
	}
	return	GUILD_DEFAULT_POSITION;
}

// OFFSET: 0x0075D616
// FUNCTION: fn_22224
void	CGuild :: UpdateMemberChangePos(DWORD GID, DWORD PosID)
{
	std::vector<GUILDMINFO*>::iterator	iter;
	for (iter = m_guildMInfo.begin(); iter != m_guildMInfo.end(); iter++) {
		if ((*iter)->GID == GID) {
			(*iter)->PositionID = PosID;
			return;
		}
	}
}

// OFFSET: 0x0075D534
// FUNCTION: fn_22222
BOOL	CGuild :: IsMaster(DWORD GID)
{
	std::vector<GUILDMINFO*>::iterator	iter;
	for (iter = m_guildMInfo.begin(); iter != m_guildMInfo.end(); iter++) {
		if ((*iter)->GID == GID) {
			if ((*iter)->PositionID==MASTER)
				return	TRUE;
			else
				return	FALSE;
		}
	}
	return	FALSE;
}

// OFFSET: 0x0075CF31
// FUNCTION: fn_22210
int		CGuild :: GetPosJoinRight(DWORD PosID)
{
	std::vector<GUILDMPOSITION*>::iterator	iter;
	for (iter = m_guildMPosition.begin(); iter != m_guildMPosition.end(); iter++) {
		if ((*iter)->PositionID == PosID) {
			return	(*iter)->JoinRight;
		}
	}
	return	0;
}

// OFFSET: 0x0075CFC2
// FUNCTION: fn_22212
char *	CGuild :: GetPosName(DWORD PosID)
{
	std::vector<GUILDMPOSITION*>::iterator	iter;
	for (iter = m_guildMPosition.begin(); iter != m_guildMPosition.end(); iter++) {
		if ((*iter)->PositionID == PosID) {
			return	(*iter)->PosName;
		}
	}
	return	0;
}

// OFFSET: 0x0075CF62
// FUNCTION: fn_22211
std::string	CGuild :: GetPositionName(DWORD PosID)
{
	const std::vector<GUILDMPOSITION*>::iterator iter = std::find_if(m_guildMPosition.begin(), m_guildMPosition.end(),
		[PosID](const GUILDMPOSITION* in_Position) { return in_Position->PositionID == PosID; });
	return iter != m_guildMPosition.end() ? (*iter)->PosName : "";
}

// OFFSET: 0x0075CFF3
// FUNCTION: fn_22213
int		CGuild :: GetPosPenaltyRight(DWORD PosID)
{
	std::vector<GUILDMPOSITION*>::iterator	iter;
	for (iter = m_guildMPosition.begin(); iter != m_guildMPosition.end(); iter++) {
		if ((*iter)->PositionID == PosID) {
			return	(*iter)->PenaltyRight;
		}
	}
	return	0;
}

// ASB6 0x68d354, no name in the PDB (ours): may the position use the guild's storage
// OFFSET: 0x0075D024
// FUNCTION: fn_22214
int		CGuild :: GetPosStorageRight(DWORD PosID)
{
	std::vector<GUILDMPOSITION*>::iterator	iter;
	for (iter = m_guildMPosition.begin(); iter != m_guildMPosition.end(); iter++) {
		if (PosID == (*iter)->PositionID) {
			return	(*iter)->StorageRight;
		}
	}
	return	0;
}
// OFFSET: 0x0075CB6B
// FUNCTION: fn_22197
int		CGuild :: GetAverageLevel()
{
	int		Level=0;
	std::vector<GUILDMINFO*>::iterator	iter;
	for (iter = m_guildMInfo.begin(); iter != m_guildMInfo.end(); iter++) {
		Level+=(*iter)->Level;
	}

	int		AverageLevel = 0;

	if(0 != m_guildMInfo.size())
	{
		AverageLevel = Level / m_guildMInfo.size();
	}
	return	AverageLevel;
}

// OFFSET: 0x0075C936
// FUNCTION: fn_22189
int		CGuild :: DeleteFirstBanishInfo()
{
	std::vector<GUILDBANISHINFO *>::iterator iter = m_guildBanishInfo.begin();
	if (iter == m_guildBanishInfo.end())
		return 0;

	int GID = (*iter)->GID;
	m_GuildBanishInfoMPool.Free((*iter));
	m_guildBanishInfo.erase(iter);
	return GID;
}

// ASB6 0x68d3f5: unlike the others it doesn't let the master in by itself
// OFFSET: 0x0075D78C
// FUNCTION: fn_22229
bool CGuild :: isStorageRight(DWORD GID)
{
	std::vector<GUILDMINFO*>::iterator	iter;
	for (iter = m_guildMInfo.begin(); iter != m_guildMInfo.end(); iter++) {
		const GUILDMINFO* member = *iter;
		if (member->GID == GID)
			return	0 != GetPosStorageRight(member->PositionID);
	}
	return	false;
}

// OFFSET: 0x0075D704
// FUNCTION: fn_22227
BOOL CGuild :: isJoinRight(DWORD GID)
{
	std::vector<GUILDMINFO*>::iterator	iter;
	for (iter = m_guildMInfo.begin(); iter != m_guildMInfo.end(); iter++) {
		if ((*iter)->GID == GID) {
			if ((*iter)->PositionID==MASTER) return TRUE;
			if(0 != GetPosJoinRight((*iter)->PositionID)) return TRUE;
			return FALSE;
		}
	}

	return FALSE;
}

// OFFSET: 0x0075D748
// FUNCTION: fn_22228
BOOL CGuild :: isPenaltyRight(DWORD GID)
{
	std::vector<GUILDMINFO*>::iterator	iter;
	for (iter = m_guildMInfo.begin(); iter != m_guildMInfo.end(); iter++) {
		if ((*iter)->GID == GID) {
			if ((*iter)->PositionID==MASTER) return TRUE;
			if(0 != GetPosPenaltyRight((*iter)->PositionID)) return TRUE;
			return FALSE;
		}
	}
	return FALSE;
}

// OFFSET: 0x0075C6C3
// FUNCTION: fn_22178
int		CGuild :: AddGuildExp(DWORD GID, int Exp)
{
	m_exp = (int)min((__int64)0x7FFFFFFF, (__int64)m_exp + Exp);
	for (std::vector<GUILDMINFO*>::iterator iter = m_guildMInfo.begin(); iter != m_guildMInfo.end(); ++iter)
	{
		GUILDMINFO* info = *iter;
		if (info->GID == GID)
		{
			info->MemberExp = (int)min((__int64)0x7FFFFFFF, (__int64)info->MemberExp + Exp);
			break;
		}
	}
	return m_exp;
}

// OFFSET: 0x0075C74B
// FUNCTION: fn_22179
void	CGuild :: AddGuildMInfo(GUILDMINFO *Info)
{
	if (Info == NULL)
		return;

	if (Info->MemberExp < 0)
		Info->MemberExp = 0x7FFFFFFF;

	DeleteGuildMInfo(Info->GID);
	m_guildMInfo.push_back(Info);
}

