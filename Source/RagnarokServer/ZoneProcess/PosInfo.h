// PosInfo: a cell position (base build PDB, 12 bytes), as CActor::GetDirection and GetForwardPosition use it.
#pragma once

struct PosInfo
{
	int x;
	int y;
	int isCheckPos;
};
