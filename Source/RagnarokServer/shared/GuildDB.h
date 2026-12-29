// CGuildDB: the lobby server's copy (shared/GuildDB.h) as the base build has it: the stored procedures' table and
// Init through a file DSN; the zone's CZGuildInfoDB derives from it.
#ifndef __CGUILDDB_H
#define	__CGUILDDB_H

#include	"AegisChanges.h"
#include	"ODBC.h"
#include	<map>

enum DWORDPROCTABLE {
	//GuildInfoDB
	SP_Level,
	SP_Name,
	SP_MName,
	SP_MaxUserNum,
	SP_Honor,
	SP_Virtue,
	SP_Type,
	SP_Class,
	SP_Money,
	SP_ArenaWin,
	SP_ArenaLose,
	SP_ArenaDrawn,
	SP_ManageLand,
	SP_Exp,
	SP_Emblem,
	SP_Point,
	SP_Desc,

	//GuildMInfo
	SP_MCharName,
	SP_MClass,
	SP_MLevel,
	SP_MMemo,
	SP_MService,
	SP_MExp,
	SP_MAID,
	SP_MPositionID,
	SP_MGDID,
	SP_MGID,

	//GuildAllyInfo
	SP_OpponentGDID,
	SP_Relation,

	//GuildNotice
	SP_Notice,

	//GuildBanishInfo
	SP_BMemberName,
	SP_BMemberAccount,
	SP_BReason,
	SP_BGID,
	SP_BAID,

	//GuildMPosition
	SP_MPGrade,
	SP_MPPos,
	SP_MPJoinRight,
	SP_MPPenaltyRight,
	SP_MPPositionID
};

class	CGuildDB : public CODBC {
	public:
					CGuildDB();
		virtual		~CGuildDB();
		BOOL		Init(const char *FileDSN, const char *PWD);

	private:
		void		InitStoredProcTable();

	private:
		std::map<int, char *>	m_getProcTable;
};

#endif
