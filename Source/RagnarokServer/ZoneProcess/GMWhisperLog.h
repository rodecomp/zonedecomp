// CGMWhisperLog: the GMs' whispers, meant to be logged to the database (types and names from the base build's PDB).
// The base build saves nothing: SaveToDatabase only reports success, ConnectToDatabase is empty and nothing calls
// AddPacketLog (its body is not in the build; only its "0.0.0.0" literal is).
#pragma once
#include "DatabaseLog.h"

class CPC;

struct SPACKETLOG
{
	unsigned long m_dwAccountID;
	char m_szAccountName[26];
	unsigned long m_dwCharacterID;
	char m_szCharacterName[26];
	char m_szMapName[25];
	char m_szIpAddr[25];
	unsigned long m_dwType;
};

class CGMWhisperLog : public CDatabaseLog<SPACKETLOG*>
{
public:
	void AddPacketLog(CPC* pPC, unsigned long dwType, unsigned long dwIP);
	virtual void ConnectToDatabase(const char* Log);
private:
	virtual int SaveToDatabase(void* hStmt, SPACKETLOG* pLog);
public:
	CGMWhisperLog() {}
	virtual ~CGMWhisperLog() {}
};
