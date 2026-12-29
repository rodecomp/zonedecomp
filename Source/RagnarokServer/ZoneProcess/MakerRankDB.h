// MakerRankDB: the crafters' (blacksmiths' and alchemists') ranking in the database, through stored procedures.
#pragma once
#include "AegisChanges.h"
#include <map>
#include "AegisBuilds.h"
#include "ODBC.h"

class CMakerRankDB  // no connection of its own (pooled sessions)
{
public:
	CMakerRankDB();
	// Not declared `virtual` (it is, through the base class): LTCG then passes `this` on the stack, as in the base build.
	~CMakerRankDB();

	bool UpdateMakerRank(unsigned long GID, char* charName, int type, int point);
	void GetRankings(unsigned long GID, std::map<int, int>& out_points);  // 0x67d1a0, name ours
	int GetMakerRank(unsigned long GID, int& rank, int type);
};
