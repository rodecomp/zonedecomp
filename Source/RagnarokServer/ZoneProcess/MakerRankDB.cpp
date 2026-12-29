// LTCG builds the constructor for its one object, g_makerRankDB (ZoneProcess2nd.cpp), and the queries too: every
// caller (CMakerRankMgr) passes g_makerRankDB, so they use the global and take charName in ecx.
#include "MakerRankDB.h"
#include "MakerRankMgr.h"
#include "AegisChanges.h"


CMakerRankDB::CMakerRankDB()
{
}

CMakerRankDB::~CMakerRankDB()
{
}

#include "MakerRankDBAsb6.inl"
