// CMapInfoMgr: the maps (globalinfo's MapInfo: ID, name, type, zone server) by ID and by name, and which of them a
// player may enter; a singleton, with the instant maps added and removed at run time. Decompiled (no lobby copy);
// names and layout from the base build's PDB.
#pragma once
#include "../ZoneProcess/AegisBuilds.h"
#include "stdafx.h"
#include "../ZoneProcess/AegisBuilds.h"
#include <string>
#include <map>
#include <vector>

class CMapInfo
{
public:
	int MapID;
	char Name[24];
	int type;
	bool bPlayerEnter;
	int ZSID;

public:
	CMapInfo() : MapID(0), type(0), bPlayerEnter(true), ZSID(0) {}
	virtual ~CMapInfo() {}
};

class CMapInfoMgr
{
	static CMapInfoMgr* m_cpSelf;
	bool m_bOK;
	std::map<unsigned int, CMapInfo> m_MapInfoTbl;
	std::map<std::string, unsigned int> m_MappingTbl;
public:
	int GetServerID(std::string in_MapName) const;
	int GetMapID(std::string in_MapName) const;  // ASB6 0x689f5a; -1: unknown; name ours
	int GetMapType(std::string in_MapName) const;  // 0x68998c, name ours; -1 for a map that isn't in mapinfo
	bool IsSiege(std::string in_MapName) const;
	bool InstantMapAdd2(const CMapInfo& in_MapInfo);
	void InstantMapRemove(std::string in_MapName);
	bool GetPlayerEnter(std::string in_MapName) const;
	void SetPlayerEnter(unsigned int in_MapID, bool in_bPlayerEnter);
	void SetPlayerEnter(std::string in_MapName, bool in_bPlayerEnter);
	std::pair<int, bool> GetZSVRandPlayerEnter(std::string in_MapName);
	std::vector<int> GetMapIDList() const;
	std::pair<bool, CMapInfo> GetMapInfo(int in_MapID) const;
private:
	std::pair<bool, std::string> LoadMapInfo();
	bool Create();
public:
	static bool CreateInstance();
	static void DestroyInstance();
	static CMapInfoMgr* GetObj() { return m_cpSelf; }
	CMapInfoMgr();
	virtual ~CMapInfoMgr();
};
