// CCollection (ASB6 only; the class name, InsertTBL and its messages are strings of the exe, the other names are ours):
// the collection boxes, read from Collection.lua's main(), which calls InsertTBL(monster, box, item1, rate1, item2, rate2,
// item3, rate3). The script command StartCollection arms a box; the player then picks a monster of the box's kind and
// gets the first n items. A singleton made by the zone's startup. ASB6 0x860830, 0x53e83f to 0x53f470.
#pragma once
#include "AegisBuilds.h"
#include <map>
#include <vector>

struct lua_State;
extern "C" int LuaGlueFunc_LoadCollection(lua_State* L);

class CCollection
{
public:
	struct Box  // 0x24 bytes
	{
		int job;  // the monster
		std::vector<ITEMID> items;  // +0x4
		std::vector<int> rates;  // +0x14: percent

		// OFFSET: 0x005933BA
		// FUNCTION: fn_08556
		Box(const int in_Job, const ITEMID in_ITID1, const int in_Rate1, const ITEMID in_ITID2, const int in_Rate2,
			const ITEMID in_ITID3, const int in_Rate3)
			: job(in_Job)
		{
			items.push_back(in_ITID1);
			items.push_back(in_ITID2);
			items.push_back(in_ITID3);
			rates.push_back(in_Rate1);
			rates.push_back(in_Rate2);
			rates.push_back(in_Rate3);
		}
		int GetItemCount() const;
	};

public:
	static bool CreateInstance();
	static void DestroyInstance();
	bool LoadLuaFile();
	bool isOK() const { return m_bOK; }
	bool InsertTBL(ITEMID in_BoxITID, int in_Job, ITEMID in_ITID1, int in_Rate1, ITEMID in_ITID2, int in_Rate2,
		ITEMID in_ITID3, int in_Rate3);
	bool IsBox(ITEMID in_ITID);
	const Box* Find(ITEMID in_ITID) const;
	int GetMaxItemCount(ITEMID in_ITID);

private:
	friend CCollection* InstanceCCollection();
	static CCollection* m_cpSelf;

	std::map<int, Box> m_boxes;
	bool m_bOK;  // +0x10

private:
	CCollection();
	~CCollection();
};

inline CCollection* InstanceCCollection() { return CCollection::m_cpSelf; }
