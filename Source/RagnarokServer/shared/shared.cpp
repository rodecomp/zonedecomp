// shared.cpp: the shared library's global functions (the lobby server's shared/shared.cpp, with the zone build's key
// and the zone's versions of TraceO, TraceF, InitializeSharedLib; GetThirdJobGroup decompiled).
#include "AegisChanges.h"
#include	"stdafx.h"
#include    "DES.h"
#include    "NTraceLog.h"
#include    "../../common/packet.h"
#include	<stdio.h>
#include	<stdarg.h>

typedef void (*PFNPTR_TRACE)(const char* str, ...);

void	TraceN(const char *str, ...);
void	TraceO(const char *str, ...);
void	TraceF(const char *str, ...);

PFNPTR_TRACE                Trace = TraceO;




void   Decrypt(const char * encBuf, unsigned char * decBuf)
{
    unsigned char   key[7] = { 0x78, 0x11, 0x23, 0x2a, 0xf1, 0xed, 0x07 };
    DES             des(key);

    char            szString[3] = {0, };
    int n = strlen(encBuf) / 2;
    int i ;
    for (i=0; i<n; i++) {
        szString[0] = encBuf[i*2  ];
        szString[1] = encBuf[i*2+1];

        sscanf(szString, "%02X", &decBuf[i]);
    }
    unsigned char * pBuf = decBuf;

    for (i=0; i < n; i+=8)
        des.decrypt((pBuf + i), 8);
}


// FOLDED: fn_00591
void	TraceN(const char *str, ...)
{
}

// OFFSET: 0x0075B6A0
// FUNCTION: fn_22128
void	TraceO(const char *str, ...)
{
	char	szBuffer[1024+1] = {0};

    va_list args;
	va_start(args, str);
	_vsnprintf(szBuffer, 1024, str, args);
	va_end(args);

	OutputDebugString(szBuffer);
}

// the zone's TraceF writes to the trace log, not to TraceLog.log
// OFFSET: 0x0075B81E
// FUNCTION: fn_22131
void	TraceF(const char *str, ...)
{
	char	szBuffer[1024];

    va_list		args;
	va_start(args, str);
	_vsnprintf_s(szBuffer, sizeof(szBuffer), _TRUNCATE, str, args);
	va_end(args);

	NTraceLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\shared\\shared.cpp", 212, szBuffer);
}

// the zone's: no exception filter (MyMiniDumpUnhandledExceptionHandler has it) and no InitPacketLen
// OFFSET: 0x0075B7EF
// FUNCTION: fn_22130
void InitializeSharedLib(BOOL isInstallFilter, int logOption)
{
    switch (logOption) {
    case 0: Trace = TraceN;
        break;
    case 1: Trace = TraceF;
        break;
    case 2: Trace = TraceO;
        break;
    default: Trace = TraceN;
        break;
    }
}


// the job group of a third job: its transcendent (_H) and baby (_B) jobs map to the plain one
// OFFSET: 0x0075B6FC
// FUNCTION: fn_22129
short GetThirdJobGroup(short job)
{
	switch (job)
	{
	case JT_RUNE_KNIGHT:
	case JT_RUNE_KNIGHT_H:
	case JT_RUNE_KNIGHT_B:
		return JT_RUNE_KNIGHT;
	case JT_ARCHBISHOP:
	case JT_ARCHBISHOP_H:
	case JT_ARCHBISHOP_B:
		return JT_ARCHBISHOP;
	case JT_WARLOCK:
	case JT_WARLOCK_H:
	case JT_WARLOCK_B:
		return JT_WARLOCK;
	case JT_MECHANIC:
	case JT_MECHANIC_H:
	case JT_MECHANIC_B:
		return JT_MECHANIC;
	case JT_RANGER:
	case JT_RANGER_H:
	case JT_RANGER_B:
		return JT_RANGER;
	case JT_GUILLOTINE_CROSS:
	case JT_GUILLOTINE_CROSS_H:
	case JT_GUILLOTINE_CROSS_B:
		return JT_GUILLOTINE_CROSS;
	case JT_ROYAL_GUARD:
	case JT_ROYAL_GUARD_H:
	case JT_ROYAL_GUARD_B:
		return JT_ROYAL_GUARD;
	case JT_SURA:
	case JT_SURA_H:
	case JT_SURA_B:
		return JT_SURA;
	case JT_SORCERER:
	case JT_SORCERER_H:
	case JT_SORCERER_B:
		return JT_SORCERER;
	case JT_SHADOW_CHASER:
	case JT_SHADOW_CHASER_H:
	case JT_SHADOW_CHASER_B:
		return JT_SHADOW_CHASER;
	case JT_GENETIC:
	case JT_GENETIC_H:
	case JT_GENETIC_B:
		return JT_GENETIC;
	case JT_MINSTREL:
	case JT_MINSTREL_H:
	case JT_MINSTREL_B:
		return JT_MINSTREL;
	case JT_WANDERER:
	case JT_WANDERER_H:
	case JT_WANDERER_B:
		return JT_WANDERER;
	}
	return job;
}
