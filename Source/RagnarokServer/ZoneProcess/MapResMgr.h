// CMapResMgr (MapResMgr.cpp, base build PDB): the zone's maps, one global (g_mapResMgr), 0x1c bytes (another global follows it in base).
#pragma once

#include <map>
#include <string>
#include "CPollTimer.h"

class CMapRes;

class CMapResMgr
{
public:
	std::pair<bool, std::string> Init(int in_ZSID);
	CMapRes* GetMapRes(const char* mapName);
	CMapRes* GetFirstMap();
	int UpdateTileInfo(CMapRes* in_pMapRes, int in_x, int in_y, int in_Type, unsigned long in_Par);  // MapResMgr.cpp, no source
	bool UpdateWinPoint(CMapRes* mapRes, unsigned int AID, int winPoint);  // MapResMgr.cpp, no source
	bool DeleteWinPoint(CMapRes* mapRes, unsigned long AID);
	int GetTotalSectionSize();
	void Process();
	void OnDisoranizeGuild(unsigned long GDID);
	void OnChangeEmblem(unsigned long GDID, short version);
	void OnDeleteRelated(unsigned long GDID, unsigned long relatedGDID);
	bool LoadBattleFieldMapInfo();
	void OutputAll() const;  // MapResMgr.cpp, no source
	void OnChangeGDForce(unsigned long);
	bool InstantMapAdd(CMapRes* const in_pMapRes);  // the base build's parameter is const (QAV); MapResMgr.cpp
	void InstantMapRemove(CMapRes* const in_pMapRes);  // as InstantMapAdd; MapResMgr.cpp
	CMapResMgr();
	virtual ~CMapResMgr();
	static bool CreateInstance();  // ASB6 0x60fbc3
	static void DestroyInstance();  // ASB6 0x60fc2b
	static CMapResMgr* GetObj() { return m_cpSelf; }
private:
	static CMapResMgr* m_cpSelf;
	bool m_bOK; // +4, the rest 4 bytes further
	std::map<std::string, CMapRes*> m_map; // +4
	CPollTimer m_timer; // +0x14
};

// ASB6 makes the object on the heap (0x860b74), ASB7 too (0x97ee40).

// The name is in the base build's PDB and in InstantMapCtrl's log text. One call through it is enough for LTCG to pass `this`
// to CMapResMgr's functions everywhere, as the base build does.
inline CMapResMgr* InstanceCMapResMgr() { return CMapResMgr::GetObj(); }
#define g_mapResMgr (*CMapResMgr::GetObj())
