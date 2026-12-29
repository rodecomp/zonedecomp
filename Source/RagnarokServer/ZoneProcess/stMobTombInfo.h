// stMobTombInfo (base build PDB, 0x3c bytes): where a monster died and who found its tomb; CMapRes keeps them by monster AID.
#pragma once
#include <string>

struct stMobTombInfo
{
	short Dead_hour;
	short Dead_min;
	std::string MPV_Name;  // +0x4
	std::string Mob_Name;  // +0x20

	// OFFSET: 0x00698D24
	// FUNCTION: fn_16724
	stMobTombInfo()
	{
		Dead_hour = 0;
		Dead_min = 0;
	}
	// OFFSET: 0x00567433
	// FUNCTION: fn_07423
	stMobTombInfo(short in_Hour, short in_Min, const std::string& in_PCName, const std::string& in_MobName)
		: Dead_hour(in_Hour), Dead_min(in_Min), MPV_Name(in_PCName), Mob_Name(in_MobName)
	{
	}
};
