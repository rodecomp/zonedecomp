// BATTLEFIELDINFO (base build PDB, 10 bytes): a player's battlefield camp and its area (CPC::m_battleFieldInfo)
#pragma once

struct BATTLEFIELDINFO
{
	char campID;
	short xPos1;
	short yPos1;
	short xPos2;
	short yPos2;
};
