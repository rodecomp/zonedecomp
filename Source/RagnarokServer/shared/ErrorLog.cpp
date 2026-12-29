#include "AegisChanges.h"
#include	"stdafx.h"
#include	"ErrorLog.h"
#include	<stdio.h>

class	CErrorLog	g_errorLogs;
extern	BOOL	g_isPacketLog;


CErrorLog :: CErrorLog()
{
	::InitializeCriticalSection(&m_csCriticalError);
}

// OFFSET: 0x0075DAC4
// FUNCTION: fn_22240
CErrorLog :: ~CErrorLog()
{
	::DeleteCriticalSection(&m_csCriticalError);
}

// OFFSET: 0x0075DB25
// FUNCTION: fn_22242
void	CErrorLog :: CmtLog(unsigned long in_AID, std::string in_CharName, std::string in_MapName, int in_x, int in_y, int in_type)
{
	::EnterCriticalSection(&m_csCriticalError);
	FILE *	fp;
	if ((fp=fopen("Cmt.log", "a")) != NULL) {
		SYSTEMTIME	st;
		GetLocalTime(&st);
		fprintf(fp, "%u-%u-%u %u:%u:%u AID %u Chr %s Map %s x %d y %d type %d\n", st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond, in_AID, in_CharName.c_str(), in_MapName.c_str(), in_x, in_y, in_type);
		fclose(fp);
	}
	::LeaveCriticalSection(&m_csCriticalError);
}

// OFFSET: 0x0075DBE0
// FUNCTION: fn_22243
void	CErrorLog :: MoveLog(char *buf)
{
	if (buf == NULL)
		return;

	::EnterCriticalSection(&m_csCriticalError);
	FILE *	fp;
	if ((fp=fopen("RemoveLog.log", "a")) != NULL) {
		SYSTEMTIME	st;
		GetLocalTime(&st);
		fprintf(fp, "Log : %s %u-%u-%u %u:%u \n", buf, st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute);
		fclose(fp);
	}
	::LeaveCriticalSection(&m_csCriticalError);
}

// OFFSET: 0x0075DC6B
// FUNCTION: fn_22244
void CErrorLog::MoveLogFmt(const char* in_pFmt,...)
{
	const int MaxBytes = 2048;
	char Buffer[MaxBytes+1]={0};

	va_list args;
	va_start(args, in_pFmt);
	_vsnprintf(Buffer,MaxBytes,in_pFmt,args);
	va_end(args);

	MoveLog(Buffer);
}

void	CErrorLog :: CreateLog(char *buf)
{
	if (buf == NULL)
		return;

	::EnterCriticalSection(&m_csCriticalError);
	FILE *	fp;
	if ((fp=fopen("CreateLog.log", "a")) != NULL) {
		SYSTEMTIME	st;
		GetLocalTime(&st);
		fprintf(fp, "Log : %s %u-%u-%u %u:%u \n", buf, st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute);
		fclose(fp);
	}
	::LeaveCriticalSection(&m_csCriticalError);
}

// OFFSET: 0x0075DCCD
// FUNCTION: fn_22245
void	CErrorLog :: PacketErrorLog(char *buf, DWORD IP)
{
	if (buf == NULL)
		return;
	if(IP == 0 )
		return;

	if (!g_isPacketLog)
		return;
	char	stIP[256];
	BYTE Ip[4];
	memcpy_s(Ip, sizeof(Ip), &IP, 4);
	sprintf_s(stIP, sizeof(stIP), "%d.%d.%d.%d", Ip[0], Ip[1], Ip[2], Ip[3]);

	::EnterCriticalSection(&m_csCriticalError);
	FILE *	fp;
	if ((fp=fopen("PacketErrorLog.Log", "a")) != NULL) {
		SYSTEMTIME	st;
		GetLocalTime(&st);
		fprintf(fp, "Log : %s IP: %s %u-%u-%u %u:%u \n", buf, stIP, st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute);
		fclose(fp);
	}
	::LeaveCriticalSection(&m_csCriticalError);
}

