// A character's player-kill record (field names guessed from the columns of PKInfoMgr's procedures and from CPC's
// use of them; the last 16 bytes are never bound).
#pragma once
#include <windows.h>

struct PKInfo
{
	int WinPoint;
	int LosePoint;
	char KillName[24];
	char KilledName[24];
	FILETIME KilledTime;
	unsigned long noPointTime;
	unsigned long expireTimeCheck;
	unsigned long lastCheckTime;
	int isCrazyKiller;
	int isKingCrazyKiller;
};
