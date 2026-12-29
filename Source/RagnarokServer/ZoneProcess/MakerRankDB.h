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

	int GetMakerRank(unsigned long GID, int& rank, int type);
};
