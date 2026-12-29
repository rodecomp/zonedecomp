// WARP_POSITION (base build PDB): a remembered warp portal destination (CPCSkill::m_warpInfo)
#pragma once
#ifndef _WINDOWS_
#include <winsock2.h>  // before windows.h: some units include it after this header
#include <windows.h>
#endif
#include <string.h>

struct WARP_POSITION
{
	short xPos;
	short yPos;
	char mapName[16];

	WARP_POSITION()
	{
		xPos = 0;
		yPos = 0;
		SecureZeroMemory(mapName, sizeof(mapName));
	}

	// OFFSET: 0x006DDC95
	// FUNCTION: fn_18460
	WARP_POSITION(const WARP_POSITION& in_other)
	{
		xPos = in_other.xPos;
		yPos = in_other.yPos;
		strcpy_s(mapName, sizeof(mapName), in_other.mapName);
	}
};
