// CGuildDB: the lobby server's copy (shared/GuildDB.cpp) as the base build has it (the stored procedures' readers are
// gone; Init connects through a file DSN).
#include	"AegisChanges.h"
#include	"stdafx.h"
#include	"GuildDB.h"

CGuildDB :: CGuildDB()
{
	InitStoredProcTable();
}

CGuildDB :: ~CGuildDB()
{
	CODBC::Reset();
}


void	CGuildDB :: InitStoredProcTable()
{
	//----------------------------Getting Stored Procedure Table-------------------------//
	//GuildInfoDB
	m_getProcTable[SP_Level]		= "{call GetGuildLevel(?)}";
	m_getProcTable[SP_Name]			= "{call GetGuildName(?)}";
	m_getProcTable[SP_MName]		= "{call GetGuildMName(?)}";
	m_getProcTable[SP_MaxUserNum]	= "{call GetGuildMaxUserNum(?)}";
	m_getProcTable[SP_Honor]		= "{call GetGuildHonor(?)}";
	m_getProcTable[SP_Virtue]		= "{call GetGuildVirtue(?)}";
	m_getProcTable[SP_Type]			= "{call GetGuildType(?)}";
	m_getProcTable[SP_Class]		= "{call GetGuildClass(?)}";
	m_getProcTable[SP_Money]		= "{call GetGuildMoney(?)}";
	m_getProcTable[SP_ArenaWin]		= "{call GetGuildArenaWin(?)}";
	m_getProcTable[SP_ArenaLose]	= "{call GetGuildArenaLose(?)}";
	m_getProcTable[SP_ArenaDrawn]	= "{call GetGuildArenaDrawn(?)}";
	m_getProcTable[SP_ManageLand]	= "{call GetGuildManageLand(?)}";
	m_getProcTable[SP_Exp]			= "{call GetGuildExp(?)}";
	m_getProcTable[SP_Emblem]		= "{call GetGuildEmblem(?)}";
	m_getProcTable[SP_Point]		= "{call GetGuildPoint(?)}";
	m_getProcTable[SP_Desc]			= "{call GetGuildDesc(?)}";

	//GuildMInfo
	m_getProcTable[SP_MCharName]	= "{call GetGuildMemberCharName(?)}";
	m_getProcTable[SP_MClass]		= "{call GetGuildMemberClass(?)}";
	m_getProcTable[SP_MLevel]		= "{call GetGuildMemberLevel(?)}";
	m_getProcTable[SP_MMemo]		= "{call GetGuildMemberMemo(?)}";
	m_getProcTable[SP_MService]		= "{call GetGuildMemberService(?)}";
	m_getProcTable[SP_MExp]			= "{call GetGuildMemberExp(?)}";
	m_getProcTable[SP_MAID]			= "{call GetGuildMemberAID(?)}";
	m_getProcTable[SP_MPositionID]	= "{call GetGuildMemberPositionID(?)}";

	//GuildAllyInfo
	m_getProcTable[SP_OpponentGDID]	= "{call GetGuildOpponentGDID(?)}";
	m_getProcTable[SP_Relation]		= "{call GetGuildRelation(?)}";

	//GuildNotice
	m_getProcTable[SP_Notice]		= "{call GetGuildNotice(?)}";

	//GuildBanishInfo
	m_getProcTable[SP_BMemberName]		= "{call GetGuildBMemberName(?)}";
	m_getProcTable[SP_BMemberAccount]	= "{call GetGuildBMemberAccount(?)}";
	m_getProcTable[SP_BReason]			= "{call GetGuildBReason(?)}";
	m_getProcTable[SP_BGID]				= "{call GetGuildBGID(?)}";
	m_getProcTable[SP_BAID]				= "{call GetGuildBAID(?)}";

	//GuildMPosition
	m_getProcTable[SP_MPGrade]			= "{call GetGuildMPGrade(?)}";
	m_getProcTable[SP_MPPos]			= "{call GetGuildMPPos(?)}";
	m_getProcTable[SP_MPJoinRight]		= "{call GetGuildMPJoinRight(?)}";
	m_getProcTable[SP_MPPenaltyRight]	= "{call GetGuildMPPenaltyRight(?)}";
	m_getProcTable[SP_MPPositionID]		= "{call GetGuildMPPositionID(?)}";
}


BOOL	CGuildDB :: Init(const char *FileDSN, const char *PWD)
{
	CODBC::Init(FileDSN, PWD);
	return	TRUE;
}

