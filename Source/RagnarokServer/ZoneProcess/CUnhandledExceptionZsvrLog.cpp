#include <windows.h>
#include <stdio.h>
#include "CUnhandledExceptionZsvrLog.h"
#include "CDumpAnalysisHelper.h"

// Gravity's line has __DATE__ and __TIME__; these are their values when the base build was compiled.
#define ZSVR_BUILD_DATE "Mar 23 2020"
#define ZSVR_BUILD_TIME "16:02:03"

#define LOG_TIME_FORMAT "%02d-%02d-%02d %02d:%02d:%02d.%03d "
#define LOG_TIME(t) (t).wYear, (t).wMonth, (t).wDay, (t).wHour, (t).wMinute, (t).wSecond, (t).wMilliseconds

namespace
{
void WriteClientPacket(FILE* in_fp, const char* in_pWhen, const CDumpAnalysisHelper::CLIENT_PACKET& in_Packet)
{
	fprintf(in_fp, LOG_TIME_FORMAT "CPCPacketHandler::DispatchPacket : %s : Header(%d) AID(%d) GID(%d)\n",
		LOG_TIME(in_Packet.time), in_pWhen, in_Packet.header, in_Packet.AID, in_Packet.GID);
}

void WriteServerPacket(FILE* in_fp, const char* in_pClass, const char* in_pWhen,
	const CDumpAnalysisHelper::SERVER_PACKET& in_Packet)
{
	fprintf(in_fp, LOG_TIME_FORMAT "%s::DispatchPacket : %s : Header(%d) Size(%d)\n", LOG_TIME(in_Packet.time), in_pClass,
		in_pWhen, in_Packet.header, in_Packet.size);
}
}

// 0x69160f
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
	const CDumpAnalysisHelper* const helper = CDumpAnalysisHelper::GetObj();
	if (helper != NULL)  // ours: the target reads it before it exists or after it has gone, too
	{
		WriteClientPacket(fp, "Late", helper->m_ClientPacket);
		WriteClientPacket(fp, "JustBefore", helper->m_ClientPacketBefore);
		WriteServerPacket(fp, "C2CharacterServerClientPacketHandler", "Late", helper->m_CharacterServerPacket);
		WriteServerPacket(fp, "C2CharacterServerClientPacketHandler", "JustBefore", helper->m_CharacterServerPacketBefore);
		WriteServerPacket(fp, "C2InterServerClientPacketHandler", "Late", helper->m_InterServerPacket);
		WriteServerPacket(fp, "C2InterServerClientPacketHandler", "JustBefore", helper->m_InterServerPacketBefore);
		fprintf(fp, LOG_TIME_FORMAT "NAsyncDBMgr::Process : Late : Type(%d) AID(%d) GID(%d)\n",
			LOG_TIME(helper->m_AsyncDBWork.time), helper->m_AsyncDBWork.type, helper->m_AsyncDBWork.AID, helper->m_AsyncDBWork.GID);
		fprintf(fp, LOG_TIME_FORMAT "NAsyncMgr::Process : Late : OjbectName(%s) key(%I64d)\n",
			LOG_TIME(helper->m_AsyncWork.time), helper->m_AsyncWork.name, helper->m_AsyncWork.key);
	}
	fprintf(fp, "-- zone server user log end line\n");
	fclose(fp);
}
