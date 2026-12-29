// CGMWhisperLog (decompiled). AddPacketLog has no caller in the base build, which keeps only its literal: the record
// it makes is a guess. ConnectToDatabase is folded (ICF) into another unit's empty function.
#include "GMWhisperLog.h"
#include "PC.h"

void CGMWhisperLog::AddPacketLog(CPC* pPC, unsigned long dwType, unsigned long dwIP)
{
	SPACKETLOG* pLog = new SPACKETLOG;
	if (pLog == NULL)
		return;
	memset(pLog, 0, sizeof(SPACKETLOG));

	if (pPC != NULL)
	{
		pLog->m_dwAccountID = pPC->m_characterInfo.accountID;
		pLog->m_dwCharacterID = pPC->m_characterInfo.characterID;
		strcpy(pLog->m_szAccountName, pPC->m_characterInfo.accountName);
		strcpy(pLog->m_szCharacterName, pPC->m_characterInfo.characterName);
		strcpy(pLog->m_szMapName, pPC->m_characterInfo.mapName);
	}
	strcpy(pLog->m_szIpAddr, "0.0.0.0");  // dwIP unused: a guess
	pLog->m_dwType = dwType;
	AddLog(pLog);
}

void CGMWhisperLog::ConnectToDatabase(const char* Log)
{
}

int CGMWhisperLog::SaveToDatabase(void* hStmt, SPACKETLOG* pLog)
{
	return TRUE;
}
