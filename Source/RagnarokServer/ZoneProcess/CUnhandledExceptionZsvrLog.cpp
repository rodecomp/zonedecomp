#include <windows.h>
#include <stdio.h>
#include "CUnhandledExceptionZsvrLog.h"
#include "CDumpAnalysisHelper.h"

// Gravity's line has __DATE__ and __TIME__; these are their values when the base build was compiled.
#define ZSVR_BUILD_DATE "Mar 23 2020"
#define ZSVR_BUILD_TIME "16:02:03"

#define LOG_TIME(t) (t).wYear, (t).wMonth, (t).wDay, (t).wHour, (t).wMinute, (t).wSecond, (t).wMilliseconds

// OFFSET: 0x0069160F
// FUNCTION: fn_16469
void UnhandledExceptionZsvrLogOutput()
{
	FILE* fp = fopen("StackDump.txt", "a");
	if (fp == NULL)
		return;

	SYSTEMTIME now;
	GetLocalTime(&now);
	fprintf(fp, "-- zone server user log start line(%02d-%02d-%02d %02d:%02d:%02d.%03d)\n", LOG_TIME(now));
	fprintf(fp, "Build : %s %s\n", ZSVR_BUILD_DATE, ZSVR_BUILD_TIME);
	fprintf(fp, "%02d-%02d-%02d %02d:%02d:%02d.%03d CPCPacketHandler::DispatchPacket : Late : Header(%d) AID(%d) GID(%d)\n",
		LOG_TIME(CDumpAnalysisHelper::GetObj()->m_ClientPacket.time), CDumpAnalysisHelper::GetObj()->m_ClientPacket.header,
		CDumpAnalysisHelper::GetObj()->m_ClientPacket.AID, CDumpAnalysisHelper::GetObj()->m_ClientPacket.GID);
	fprintf(fp, "%02d-%02d-%02d %02d:%02d:%02d.%03d CPCPacketHandler::DispatchPacket : JustBefore : Header(%d) AID(%d) GID(%d)\n",
		LOG_TIME(CDumpAnalysisHelper::GetObj()->m_ClientPacketBefore.time), CDumpAnalysisHelper::GetObj()->m_ClientPacketBefore.header,
		CDumpAnalysisHelper::GetObj()->m_ClientPacketBefore.AID, CDumpAnalysisHelper::GetObj()->m_ClientPacketBefore.GID);
	fprintf(fp, "%02d-%02d-%02d %02d:%02d:%02d.%03d C2CharacterServerClientPacketHandler::DispatchPacket : Late : Header(%d) Size(%d)\n",
		LOG_TIME(CDumpAnalysisHelper::GetObj()->m_CharacterServerPacket.time), CDumpAnalysisHelper::GetObj()->m_CharacterServerPacket.header,
		CDumpAnalysisHelper::GetObj()->m_CharacterServerPacket.size);
	fprintf(fp, "%02d-%02d-%02d %02d:%02d:%02d.%03d C2CharacterServerClientPacketHandler::DispatchPacket : JustBefore : Header(%d) Size(%d)\n",
		LOG_TIME(CDumpAnalysisHelper::GetObj()->m_CharacterServerPacketBefore.time), CDumpAnalysisHelper::GetObj()->m_CharacterServerPacketBefore.header,
		CDumpAnalysisHelper::GetObj()->m_CharacterServerPacketBefore.size);
	fprintf(fp, "%02d-%02d-%02d %02d:%02d:%02d.%03d C2InterServerClientPacketHandler::DispatchPacket : Late : Header(%d) Size(%d)\n",
		LOG_TIME(CDumpAnalysisHelper::GetObj()->m_InterServerPacket.time), CDumpAnalysisHelper::GetObj()->m_InterServerPacket.header,
		CDumpAnalysisHelper::GetObj()->m_InterServerPacket.size);
	fprintf(fp, "%02d-%02d-%02d %02d:%02d:%02d.%03d C2InterServerClientPacketHandler::DispatchPacket : JustBefore : Header(%d) Size(%d)\n",
		LOG_TIME(CDumpAnalysisHelper::GetObj()->m_InterServerPacketBefore.time), CDumpAnalysisHelper::GetObj()->m_InterServerPacketBefore.header,
		CDumpAnalysisHelper::GetObj()->m_InterServerPacketBefore.size);
	fprintf(fp, "%02d-%02d-%02d %02d:%02d:%02d.%03d NAsyncDBMgr::Process : Late : Type(%d) AID(%d) GID(%d)\n",
		LOG_TIME(CDumpAnalysisHelper::GetObj()->m_AsyncDBWork.time), CDumpAnalysisHelper::GetObj()->m_AsyncDBWork.type,
		CDumpAnalysisHelper::GetObj()->m_AsyncDBWork.AID, CDumpAnalysisHelper::GetObj()->m_AsyncDBWork.GID);
	fprintf(fp, "%02d-%02d-%02d %02d:%02d:%02d.%03d NAsyncMgr::Process : Late : OjbectName(%s) key(%I64d)\n",
		LOG_TIME(CDumpAnalysisHelper::GetObj()->m_AsyncWork.time), CDumpAnalysisHelper::GetObj()->m_AsyncWork.name,
		CDumpAnalysisHelper::GetObj()->m_AsyncWork.key);
	fprintf(fp, "-- zone server user log end line\n");
	fclose(fp);
}
