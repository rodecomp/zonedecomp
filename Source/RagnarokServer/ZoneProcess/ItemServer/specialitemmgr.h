// CSpecialItemMgr (specialitemmgr.cpp, base build): the special items by ID and the state of the script run that
// asks one item what its effects are. Layout from the base build's offsets (g_specialItmMgr, 0x210 bytes); the names
// of the members are ours. The 2005 draft's class has another layout.
#pragma once
#include <map>
#include "DGNpcBin.h"
#include "specialitem.h"

class CSendSpecialItemInfoMsg;
class CReceiveSpecialItemInfoMsg;

class CSpecialItemMgr
{
public:
	CSpecialItemMgr();
	virtual ~CSpecialItemMgr();
	bool Init();
	bool Run(int itemID, int unused, int type, int aid, unsigned int identity);
	// in_Slot: 1 to 4 for a card, 0 for the item itself. Messages 0x13 and 0x14 are 2 and 4 when an effect starts or ends
	// again on an item that stays on.
	void SendMsg(unsigned long in_ITID, unsigned long in_Msg, unsigned long in_AID, short in_Par, int in_Slot = 0);
	bool GetItemSpecialStatus(CSendSpecialItemInfoMsg* send, CReceiveSpecialItemInfoMsg* receive, unsigned int identity);
private:
	friend class CSpecialItemScanner;
	bool GetItem(int itemID, CSpecialItem*& item);
	CSpecialItem* CreateItem(int itemID);
	bool AddEvent(int charId, int itemID, int beginPos);
	bool RunEvent(int charId, int itemID, int beginPos, unsigned int identity);

	CBinBuf m_binBuf;  // +0x4
	std::map<int, CSpecialItem*> m_items;  // +0xc
	int m_unknown14;  // 0x724d2b doesn't set it
	int m_itemID;  // +0x20
	int m_type;  // +0x24
	int m_result[10];  // +0x28, what CItemScriptEventHandler's functions fill in (Set's param)
	int m_count;  // +0x50 how many effects the run found
	int m_funcs[10];  // +0x54 the script function of each effect
	int m_params[10][10];  // +0x7c its numbers
	int m_unknown20c;
};

// the message a script run is asked with: who, which item, which message (CSpecialItemMgr::SendMsg)
class CSendSpecialItemInfoMsg
{
public:
	CSendSpecialItemInfoMsg();
	~CSendSpecialItemInfoMsg();

	unsigned long m_aid;
	unsigned long m_itemID;
	unsigned long m_type;
};

class CReceiveSpecialItemInfoMsg
{
};

extern CSpecialItemMgr g_specialItmMgr;
