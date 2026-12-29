// CMemorialDungeonFileLog: the memorial dungeons' own log, logs\MemorialDungeon(yyyymmdd).txt (ASB7, object 0x97fdac,
// 0x76ac5f-0x76ae12; class name from RTTI, the rest ours). ASB6 has the calls but never makes the object. ASB7 only.
#pragma once
#include "../AegisBuilds.h"

#include "../../shared/NFileLog.h"

class CMemorialDungeonFileLog : public NFileLog
{
public:
	static bool CreateInstance();  // 0x76ad05
	static void DestroyInstance();  // 0x76ad75
	static CMemorialDungeonFileLog* GetObj() { return m_cpSelf; }

private:
	CMemorialDungeonFileLog();
	virtual ~CMemorialDungeonFileLog();

	static CMemorialDungeonFileLog* m_cpSelf;

	bool m_bInit;  // +0x834
};

namespace MemorialDungeon
{
// 0x76ad8d: "[request] [party] text"; nothing without the log
void WriteLog(CMemorialDungeonFileLog* in_cpLog, const char* in_pFile, const int in_Line, const int in_Request,
	const int in_PartyID, const char* in_pFormat, ...);
}
