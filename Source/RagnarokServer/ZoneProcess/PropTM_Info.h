// PropTM_Info (base build PDB, 20 bytes): CPCBattle's timed damage percents by property.
#pragma once
#include <map>

struct PropTM_Info
{
	std::map<unsigned short, short> propAmount;
	unsigned long time;  // +0x10
};
