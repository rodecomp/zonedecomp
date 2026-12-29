// CZGuildInfoDB: the zone's guild database, the shared CGuildDB as is (the base build's PDB gives it no members of
// its own); its one instance is g_ZGuildDB (ZoneProcess2nd.cpp).
#pragma once
#include "GuildDB.h"

class CZGuildInfoDB : public CGuildDB
{
public:
	CZGuildInfoDB();
	virtual ~CZGuildInfoDB();
};
