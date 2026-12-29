// CMakerRankMgr (MakerRankMgr.cpp, base build PDB): the crafters' (blacksmiths', alchemists', taekwons', assassins')
// top ten per ranking type, as the inter server sends them. Its one object, g_makerRankMgr, is ZoneProcess2nd.cpp's.
#pragma once
#include <map>
#include "AegisBuilds.h"

class CPC;

struct MAKERINFO
{
	int rank;
	char charname[24];
	int point;
};

#include <string>
#include <vector>

struct PACKET_IZ_NOTIFY_MAKERRANK;

// ASB6's Ranking\CRankingMgr.cpp: four rankings (0 to 3), each a list of ten places, in one map; a player has points in every
// ranking. The object is a local of the accessor, made at its first use. The names of the members are ours; the class is
// CRankingMgr in ASB6's texts.
struct MAKER_RANKING
{
	unsigned long GID;
	std::string name;
	int point;

	MAKER_RANKING(unsigned long in_GID, std::string in_Name, int in_Point);  // 0x67c981
	bool operator==(unsigned long in_GID) const { return GID == in_GID; }
};

// one ranking's ten places
struct MAKER_RANKING_LIST
{
	MAKER_RANKING_LIST();  // 0x67c9c9

	std::vector<MAKER_RANKING> list;
};

class CMakerRankMgr
{
public:
	static __forceinline CMakerRankMgr* GetObj()  // ASB6: written out at all 18 places
	{
		static CMakerRankMgr s_mgr;  // 0x8661d8
		return &s_mgr;
	}
	CMakerRankMgr();  // both in the .cpp: folded with the map's own there
	~CMakerRankMgr();
	static bool CreateInstance();  // 0x67cce4
	bool Init();  // 0x67caed
	void UpdateMakerRank(CPC* pc, int type, int point);  // 0x67ce63
	// the shared calls also pass what the base build's functions need
	void UpdateMakerRank(CPC* pc, int type, int point, std::map<int, int>&) { UpdateMakerRank(pc, type, point); }
	void GetMakerRank(unsigned long GID, std::map<int, int>& out_points);  // 0x67d1a0: all rankings at once
	void GetMakerRank(unsigned long GID, std::map<int, int>& out_points, int) { GetMakerRank(GID, out_points); }
	int GetMakerPower(unsigned long GID, int type);  // 0x67d33f
	void SendRanking(CPC* pc, int type);  // 0x67d39c: the answer to CZ_REQ_RANKING
	void SetMakerRankList(const PACKET_IZ_NOTIFY_MAKERRANK& in_packet);  // 0x67cd28
	int GetRankFromTop10(unsigned long GID, int type);  // 0x67d2c8
private:
	bool UpdateMakerRank(unsigned long GID, char* charName, int type, int point);

	std::map<int, MAKER_RANKING_LIST> m_rankings;
};

