// CHostPathInfo (HostPathFinder.cpp, base build PDB): the path of an actor the zone server moves itself.
// MOVEINFO comes from the PDB; its header is not known yet.
#pragma once
#include "PathFinder.h"

struct MOVEINFO
{
	int xPos;
	int yPos;
	int dxPos;
	int dyPos;
	unsigned long LastTime;
	char dir;
	int state;
};

class CHostPathInfo : public CPathInfo
{
public:
	MOVEINFO m_moveInfo;

public:
	void InitPosition(int x, int y, unsigned char dir);
	int GetXPos() const { return m_moveInfo.xPos; }
	int GetYPos() const { return m_moveInfo.yPos; }
};
