// MannerPointInfo (base build PDB, 0x14 bytes): the manner points a player gave; the list is kept in the database.
// CPC's member m_mannerPoint. Init, Reset and LoadMPInfo are in PC.cpp.
#pragma once
#include <list>
#include "CharInfoDB.h"

class CPC;

class MannerPointInfo
{
public:
	void Init(CPC* owner);
	void Reset();
	int LoadMPInfo();

private:
	int m_lastDay;  // +0x0: the day of the month of the last given point
	std::list<MannerPointData> m_list;  // +0x4
	CPC* m_owner;  // +0x10
};
