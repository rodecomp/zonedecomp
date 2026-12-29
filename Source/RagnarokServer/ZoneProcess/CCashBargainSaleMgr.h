// CCashBargainSaleMgr (ASB6 only, 0x8607d4): the cash shop's limited sales. An item of the shop's tab 8 is sold in a limited
// number between two times. Every zone holds the list, read from the DB (usp_init_bargainsale_item) and kept equal by the
// inter server's relay (0x2abc); a timed task of CProcessMgr's scheduler looks at each item once a second.
// The class's name is Gravity's (a string of ZsvrStartup2nd); the names of its members and methods are ours.
#pragma once
#include <windows.h>
#include <utility>
#include <vector>
#include "AegisBuilds.h"

struct BARGAIN_SALE_ITEM  // 0x18 bytes, also a row of usp_init_bargainsale_item
{
	enum enumState
	{
		STATE_WAIT = 0,  // before its start
		STATE_SALE = 1,
		STATE_END = 2  // the task deletes it
	};
	ITEMID ITID;
	int price;  // +0x4
	int count;  // +0x8, what is left
	int startTime;  // +0xc
	int endTime;  // +0x10
	int state;  // +0x14

public:
	BARGAIN_SALE_ITEM();
	BARGAIN_SALE_ITEM(const ITEMID in_ITID, const int in_Price, const int in_Count, const int in_StartTime, const int in_EndTime);
	BARGAIN_SALE_ITEM(const ITEMID in_ITID, const int in_Price, const int in_Count, const int in_StartTime, const int in_EndTime,
		const int in_State)
		: ITID(in_ITID), price(in_Price), count(in_Count), startTime(in_StartTime), endTime(in_EndTime), state(in_State)
	{
	}
	~BARGAIN_SALE_ITEM();  // 0x40fca3, the shared empty function
};

class CCashBargainSaleMgr
{
public:
	static bool CreateInstance();
	static void DestroyInstance();
	static CCashBargainSaleMgr* GetObj() { return m_cpSelf; }
	 void RequestInit();

public:
	bool Add(ITEMID in_ITID, int in_Price, int in_Count, int in_StartTime, int in_EndTime);
	void Remove(ITEMID in_ITID);
	std::pair<bool, BARGAIN_SALE_ITEM> Get(const ITEMID in_ITID);  // first: found
	bool SetState(ITEMID in_ITID, int in_State);
	int DecCount(ITEMID in_ITID, int in_Count);

private:
	CCashBargainSaleMgr();
	~CCashBargainSaleMgr();

private:
	static CCashBargainSaleMgr* m_cpSelf;
	bool m_isOK;  // +0
	CRITICAL_SECTION m_CS;  // +0x4
	std::vector<BARGAIN_SALE_ITEM> m_items;  // +0x1c
};

#pragma pack(push, 1)
struct PACKET_ZC_NOTIFY_BARGAIN_SALE_SELLING  // 0x9b2
{
	short PacketType;
	ITEMID ITID;
	int remainTime;  // seconds
};
struct PACKET_ZC_NOTIFY_BARGAIN_SALE_CLOSE  // 0x9b3
{
	short PacketType;
	ITEMID ITID;
};
struct PACKET_ZI_BARGAIN_SALE_ITEM  // 0x2abd a new item, 0x2abe an item whose sale ends
{
	short PacketType;
	ITEMID ITID;
};
struct PACKET_ZI_BUY_BARGAIN_SALE_ITEM  // 0x2ac0
{
	short PacketType;
	ITEMID ITID;
	unsigned short count;
};
#pragma pack(pop)
