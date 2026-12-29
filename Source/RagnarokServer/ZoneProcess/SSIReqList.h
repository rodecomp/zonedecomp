// CSSIReqList: the queue of store searches (search store info) the characters ask for, run by CSSIMgr::Proc. Members
// as the base build's PDB declares them.
#pragma once
#include "AegisBuilds.h"  // ITEMID
#include <queue>
#include <vector>

struct SSIRequest
{
	SSIRequest() { Clear(); }
	// --- pkt36 additions ---
	SSIRequest(unsigned int, unsigned int, unsigned int, unsigned char, unsigned int, const ITEMID*, unsigned char,
		const ITEMID*, unsigned char);  // PCPacketHandler.cpp
	// --- end pkt36 additions ---
	void Clear();

	std::vector<ITEMID> ITIDList;
	std::vector<ITEMID> CardInItemList;
	unsigned int MaxPrice;
	unsigned int MinPrice;
	int SearchType;
	unsigned int ReqAID;
	unsigned char StoreType;
	unsigned int MapID;
};

class CSSIReqList
{
public:
	CSSIReqList();
	~CSSIReqList();

public:
	void InsertData(SSIRequest& in_Request);
	void GetRequestData(SSIRequest& out_Request);
	bool IsEmptyRequestData() { return m_Queue.empty(); }

private:
	std::queue<SSIRequest> m_Queue;
};
