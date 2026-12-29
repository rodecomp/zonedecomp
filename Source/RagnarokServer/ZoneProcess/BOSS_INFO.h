// BOSS_INFO (base build PDB, 56 bytes): what a boss monster (CNpcMob) tells the players who watch it.
#pragma once
#include <list>
#include <string.h>
#include <windows.h>

struct BOSS_INFO
{
	bool isBossInMap;  // +0
	int lastNotifyPositionX;  // +0x4
	int lastNotifyPositionY;
	unsigned long lastNotifyTime;
	bool isDead;  // +0x10
	SYSTEMTIME regenSystemTime;  // +0x12
	unsigned long regenTime;  // +0x24
	unsigned long regenTerm;
	std::list<int> pcList;  // +0x2c

	// OFFSET: 0x00567FAA
	// FUNCTION: fn_07450
	void Reset(int in_X, int in_Y)
	{
		isBossInMap = false;
		isDead = false;
		lastNotifyPositionX = in_X;
		lastNotifyPositionY = in_Y;
		lastNotifyTime = 0;
		regenTime = 0;
		memset(&regenSystemTime, 0, sizeof(regenSystemTime));
		pcList.clear();
	}
};
