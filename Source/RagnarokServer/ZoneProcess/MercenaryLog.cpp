// CMercenaryLog (base build: MercenaryLog.obj). The one object, g_MercenaryLog, is defined here (its dynamic
// initializer is in this unit); LTCG folds it into Add and AddLog. The base build's ConnectToDatabase of this unit is
// the one the other logs' (CStatusLog's, ...) are folded into (ICF).
#include "MercenaryLog.h"
#include "AegisBuilds.h"
#include "PC.h"
#include "NPCMercenaryV2.h"
#include "NCriticalErrorLog.h"
#include <stdio.h>
#include <string.h>

extern char g_dbPWD[];

// g_MercenaryLog: ZoneProcess2nd.cpp (its dynamic initializer is there in the base build)

// strncpy that always ends the string; inlined in the base build (name from CCashItemShopLogRecord's)
static inline void AlwaysDestIncNULLstrncpy(char* out_pDest, const char* in_pSrc, int in_DestSize)
{
	strncpy(out_pDest, in_pSrc, in_DestSize);
	out_pDest[in_DestSize - 1] = '\0';
}

CMercenaryLogRecord::CMercenaryLogRecord(enumType in_Type, CNpcMercenary* const in_cpMercenary, CPC* const in_cpPC)
{
	m_Type = in_Type;
	if (in_cpPC != NULL)
	{
		m_AID = in_cpPC->GetAccountID();
		AlwaysDestIncNULLstrncpy(m_AccountName, in_cpPC->m_characterInfo.accountName, 0x18);
		m_GID = in_cpPC->GetCharacterID();
		AlwaysDestIncNULLstrncpy(m_CharacterName, in_cpPC->m_characterInfo.characterName, 0x18);
	}
	else
	{
		m_AID = 0;
		sprintf_s(m_AccountName, 0x19, "unknown");
		m_GID = 0;
		sprintf_s(m_CharacterName, 0x19, "unknown");
	}
	if (in_cpMercenary != NULL)
	{
		m_Job = in_cpMercenary->GetJob();
		m_RemainLife = in_cpMercenary->GetRemainLifeSECOND();
		m_Value = in_cpMercenary->GetApprovalMonsterKillCounter();
	}
	else
	{
		m_Job = 0;
		m_RemainLife = 0;
		m_Value = 0;
	}
}

