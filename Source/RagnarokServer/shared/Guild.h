// CGuild: the lobby server's copy (shared/Guild.h) as the base build has it (PDB): no dismiss times or member map
// names; the guild structs from the PDB.
#ifndef __CGUILD_H__
#define	__CGUILD_H__

#include	"stdafx.h"
#include	"../ZoneProcess/AegisBuilds.h"
#include	"../NetLib/MemoryMgr.h"
#include	<vector>

#define		NAME_LENGTH			24
#define		MAX_GUILD_BUFFER	3072
#define		GUILDSKILL_BUFSIZE	300

#define		MAXGUILD_MINFO		76  // 0x75c006
#define		MAXGUILD_ALLYINFO	6
#define		MAXGUILD_BANISHINFO	2
#define		MAXGUILD_MPOSITION	20

#define		GD_BASE_MCOUNT		16
#define		MASTER				0
#define		GM_ONLINE			1
#define		GUILD_DEFAULT_POSITION	19

#define		RELATED_GUILD_TYPE_ALLY		0
#define		RELATED_GUILD_TYPE_ENEMY	1
#define		GUILD_RIGHT_JOIN			0x01
#define		GUILD_RIGHT_PUNISHMENT		0x10
#define		GUILD_RIGHT_STORAGE			0x100

#pragma pack(push, 1)
struct GUILDINFO
{
	int GDID;
	int Level;
	char Name[24];
	int MasterGID;  // +0x20: instead of the master's name (0x75d56a)
	int MaxUserNum;
	int UserNum;
	int Honor;
	int Virtue;
	int Type;
	int Class;
	int Money;
	int ArenaWin;
	int ArenaLose;
	int ArenaDrawn;
	char ManageLand[24];
	int Exp;
	int EmblemVersion;
	int Point;
	char Desc[80];
	int LastMasterChangeTime;  // +0xc0, name ours: a new master can't be named within a day of it
};

struct GUILDMINFO
{
	int GID;
	char CharName[24];
	int Level;
	char Memo[50];
	int Service;
	int MemberExp;
	int GDID;
	int AID;
	int PositionID;
	short head;
	short headPalette;
	short sex;
	int job;
	int status;
};

struct GUILDALLYINFO
{
	int GDID;
	int OpponentGDID;
	char GuildName[24];
	int Relation;
};

struct GUILDBANISHINFO
{
	int GDID;
	char Reason[50];
	int GID;
	int AID;
};

struct GUILDMPOSITION
{
	int GDID;
	int Grade;
	char PosName[24];
	int JoinRight;
	int PenaltyRight;
	int StorageRight;  // +0x28
	int PositionID;
	int Service;
};

struct GUILDNOTICE
{
	int GDID;
	char Subject[60];
	char Notice[120];
};

// the client packets' parts (packet.h)
struct GUILD_BAN_INFO
{
	int GID;
	char reason[40];
};

struct RELATED_GUILD_INFO
{
	int relation;
	int GDID;
	char guildname[24];
};

struct GUILD_POSITION_INFO
{
	int positionID;
	int right;
	int ranking;
	int payRate;
};

struct MEMBER_POSITION_ID_NAME_INFO
{
	int positionID;
	char posName[24];
};
#pragma pack(pop)


class	CZGuildInfoPacketDispatcher;
class	CZGuildMgr;
struct	PACKET_IZ_GET_GUILD_EMBLEM_IMG;
namespace GuildStuff { void OnIZ_GET_GUILD_EMBLEM_IMG(const PACKET_IZ_GET_GUILD_EMBLEM_IMG* in_pPacket); }

class	CGuild {
public:
		friend void GuildStuff::OnIZ_GET_GUILD_EMBLEM_IMG(const PACKET_IZ_GET_GUILD_EMBLEM_IMG* in_pPacket);  // the emblem download fills the guild's emblem
		friend class CZGuildMgr;  // MakeGuild sets m_GDID
		// --- pkt33 additions ---
		friend class CPCPacketHandler;  // the guild menu handlers read the guild's data directly
		// --- end pkt33 additions ---
		friend class CZGuildInfoPacketDispatcher;  // the zone's dispatcher sets m_maxUserNum and reads m_guildName
		void	UpdateMemberStatus(int Stat, int GID, short job, int Level, short sex, short head, short headpal, int unused);  // 0x75d6a4
		void	UpdateMemberChangePos(DWORD GID, DWORD PosID);
		void	UpdateMemberPosition(DWORD PositionID, char* Name, int Service, int Storage, int Join, int Penalty);
		BOOL	FindAllyGuild(DWORD GDID);
		BOOL	FindHostileGuild(DWORD GDID);
		BOOL	IsMaster(DWORD GID);
		int		GetPosJoinRight(DWORD PosID);
		int		GetPosPenaltyRight(DWORD PosID);
		int		GetPosStorageRight(DWORD PosID);
		int		GetAllyCount();
		int		GetHostileCount();
						CGuild();
		virtual			~CGuild();
		virtual void	Init();
		void			DeleteMPosition();
		void			DeleteBanishInfo();
		void			DeleteMInfo();
		void			DeleteAllyInfo();
		int				DeleteFirstBanishInfo();
		void	ClearAll();
		void	SetGuildInfo(GUILDINFO *Info);
		int		GetGuildMemberOnline();
		char *	GetPosName(DWORD PosID);
		int		GetGuildPosID(DWORD GID);
		std::string	GetPositionName(DWORD PosID);  // 0x75cf62: empty when there is none; the name is ours
		void	GetGuildPosID(char *Buf, int BufSize);
		BOOL	isJoinRight(DWORD GID);
		bool	isStorageRight(DWORD GID);  // name ours
		BOOL	isPenaltyRight(DWORD GID);
		void	AddGuildMInfo(GUILDMINFO *Info);
		void	AddGuildAllyInfo(GUILDALLYINFO *Info);
		void	AddGuildBanishInfo(GUILDBANISHINFO *Info);
		void	AddGuildMPosition(GUILDMPOSITION *Info);
		int		GetAverageLevel();
		int		GetGuildMSize();
		int		GetGuildAllySize();
		int		GetGuildBanishSize();
		int		GetGuildMPosSize();
		GUILDMINFO *		AllocGuildMInfo();
		GUILDALLYINFO *		AllocGuildAllyInfo();
		GUILDBANISHINFO *	AllocGuildBanishInfo();
		GUILDMPOSITION *	AllocGuildMPosition();
		void	DeleteGuildAllyInfo(DWORD GDID, int Type);
		void			DeleteGuildBanishInfo(unsigned long GID);  // dead
		void	DeleteGuildMInfo(DWORD GID);
		int		AddGuildExp(DWORD GID, int Exp);
		int		GetServiceRate(DWORD PositionID);
		__int64	GetServiceExp(DWORD GID, __int64 Exp);	// 0x75c7c8, name ours: the guild's part of a member's experience
		int		GetMemberExp(DWORD GID);	// 0x75cf01, name ours: 0 for somebody else

		void	GetGuildBanishInfo(char *Buf, int BufSize);
		void	GetGuildAllyInfo(char *Buf, int BufSize);
		void	GetGuildMPosition(char *Buf, int BufSize);
		void	InitGuildMInfo(GUILDMINFO *Guild, DWORD AID, DWORD GDID, DWORD GID, int Position, int Stat, int Level, int Job, int head, int headpal, int sex, int unused);
		int		GetGDID() { return m_GDID; }
		int		GetLevel() { return m_level; }
		char *	GetGuildName() { return m_guildName; }
		int		GetMasterGID() { return m_masterGID; }  // name ours
		int		GetLastMasterChangeTime() { return m_lastMasterChangeTime; }  // name ours
		int		GetMaxUserNum() { return m_maxUserNum; }
		int		GetExp() { return m_exp; }
		int		GetEmblemVersion() { return m_emblemVersion; }
protected:
		int		m_GDID;
		int		m_level;
		char	m_guildName[NAME_LENGTH];
		int		m_masterGID;  // +0x24
		int		m_maxUserNum;
		int		m_userNum;
		int		m_honor;
		int		m_virtue;
		int		m_type;
		int		m_class;
		int		m_money;
		int		m_arenaWin;
		int		m_arenaLose;
		int		m_arenaDrawn;
		char	m_manageLand[NAME_LENGTH];
		int		m_exp;
		int		m_point;
		char	m_desc[80];

		GUILDNOTICE					m_guildNotice;
		int							m_emblemVersion;
		std::vector<GUILDMINFO *>		m_guildMInfo;
		std::vector<GUILDALLYINFO *>	m_guildAllyInfo;
		std::vector<GUILDBANISHINFO *>	m_guildBanishInfo;
		std::vector<GUILDMPOSITION *>	m_guildMPosition;

		CMemoryMgr<GUILDMINFO>		m_GuildMInfoMPool;
		CMemoryMgr<GUILDALLYINFO>	m_GuildAllyInfoMPool;
		CMemoryMgr<GUILDBANISHINFO>	m_GuildBanishInfoMPool;
		CMemoryMgr<GUILDMPOSITION>	m_GuildMPositionMPool;

		int		m_skillDataLength;
		BYTE	m_skillData[GUILDSKILL_BUFSIZE];  // +0x240
		int		m_skillPoint;  // +0x36c
		int		m_lastMasterChangeTime;  // +0x370
};

#endif
