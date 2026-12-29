// MAPMOVE_MSG (base build PDB): a map move a character message carries by pointer (CPC::DispatchCommand's teleport).
#pragma once

struct MAPMOVE_MSG
{
	int type;  // +0
	short xPos;  // +4
	short yPos;  // +6
	char mapName[16];  // +8
	// OFFSET: 0x0049EFEC
	// FUNCTION: fn_04311
	__declspec(noinline) void Set(const char* in_pMapName, int in_xPos, int in_yPos, int in_Type)  // 0x428899
	{
		type = 0;
		xPos = 0;
		yPos = 0;
		mapName[0] = 0;
		if (in_pMapName == NULL)
			return;
		strcpy_s(mapName, sizeof(mapName), in_pMapName);
		xPos = (short)in_xPos;
		yPos = (short)in_yPos;
		type = in_Type;
	}
};
