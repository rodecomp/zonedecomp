#pragma once

// the three packed bytes of a position and a direction; called from the players' and the monsters' StartPath (0x50cd17), name ours
// OFFSET: 0x0050CD17
// FUNCTION: fn_05871
inline void DecodePosDir(const unsigned char* in_pData, int& out_xPos, int& out_yPos, int& out_dir)
{
	out_xPos = in_pData[0];
	out_xPos = (out_xPos << 2) | (in_pData[1] >> 6);
	out_yPos = in_pData[1] & 0x3f;
	out_yPos = (out_yPos << 4) | (in_pData[2] >> 4);
	out_dir = in_pData[2] & 0xf;
}
