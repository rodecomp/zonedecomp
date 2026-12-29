// CPCItem (PCItem.cpp): the special-item bookkeeping of one CPC and the item-list parsers. CPC keeps one at +0xd8c (m_pcItem).
#pragma once

#include "AegisBuilds.h"  // ITEMID
#include <map>

class CPC;

class CPCItem
{
public:
	CPCItem();
	virtual ~CPCItem();
	void Init();
	void SetMyOwner(CPC*);
	int ParseItem(const char* data, short size);
	int ParseStoredItem(const char* data, short size);
	int ParseCartItem(const char* data, short size);
	void CheckStateSpecialItem();
	// in_Msg: the script event of a combination that becomes complete or ends, 2 or 4
	void OnEquipedSpecialITM(unsigned long in_ITID, int in_Msg);  // 0x4efdd7
	void OnTakeOffSpecialITM(unsigned long in_ITID, int in_Msg);  // 0x4efe37
	// the values that an item script keeps with its worn item or combination (names ours)
	void SetScriptValue(int in_ITID, int in_Index, int in_Key, int in_Value);  // 0x4f0580
	int GetScriptValue(int in_ITID, int in_Index, int in_Key);  // 0x4efd1a

private:
	int IsEquipedSPItem(unsigned long in_ITID);
	void CHK_CompleteCombination(int in_Msg);
	void CHK_ReleaseCombination(int in_Msg);

	CPC* m_owner;  // +0x4
	std::map<int, unsigned short> m_equipedSPItem;  // +0x8: how many of each are worn
	std::map<int, std::map<int, int> > m_combination;  // +0x10: the complete combinations, with their script values
};
