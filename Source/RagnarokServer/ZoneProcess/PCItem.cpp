// CCPCItem (PCItem.cpp): see PCItem.h.
#include "AegisChanges.h"
#include "PCItem.h"
#include "PC.h"
#include "ITP.h"
#include "ITPMgr.h"
#include "IVItItem.h"
#include "PCItemInventoryMgr.h"
#include "AsyncDBWork/ItemDBFormat.h"
#include "PCDisappearAmount.h"
#include "NCriticalErrorLog.h"
#include "ItemServer/specialitemmgr.h"
#include "ZoneEnums.h"
#include <string.h>
#include <vector>
#include <windows.h>
#define g_characterMgr (*CCharacterMgr::GetObj())

extern CITPMgr g_itpMgr;



// OFFSET: 0x004EF8E2
// FUNCTION: fn_05448
CPCItem::CPCItem()
{
}

// OFFSET: 0x004EF919
// FUNCTION: fn_05449
CPCItem::~CPCItem()
{
}

// OFFSET: 0x004EFD8C
// FUNCTION: fn_05455
void CPCItem::Init()
{
	m_owner = NULL;
	m_equipedSPItem.clear();
	m_combination.clear();
}

// FOLDED: fn_03625
void CPCItem::SetMyOwner(CPC* in_pOwner)
{
	m_owner = in_pOwner;
}

#pragma pack(push, 1)
struct EQUIPITEM_REC  // an apparel of the older item blob
{
	unsigned short ITID;
	unsigned short slot[4];
	unsigned short location;
	unsigned short refineLevel;
	unsigned short durability;
	short HP;
	unsigned char state;
};
struct NORMALITEM_REC  // any other item of it
{
	unsigned short ITID;
	short count;
	char unknown[16];
};
#pragma pack(pop)


// OFFSET: 0x004F00F5
// FUNCTION: fn_05460
int CPCItem::ParseItem(const char* data, short size)
{
	short offset = 0;
	unsigned short id;
	EQUIPITEM_REC equip;
	NORMALITEM_REC normal;
	memcpy_s(&id, 2, data, 2);
	// the item DB versions (1..) are not this older format's: CPCItemInventoryMgr reads them
	if (id >= 1 && id <= 6)
		return 0;
	while (offset < size)
	{
		memcpy_s(&id, 2, data + offset, 2);
		CITP* itp = g_itpMgr.GetITP(id);
		if (id == 0)
			return 1;
		if (itp == NULL)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcitem.cpp", 0x82, "Parse Item Fail");
			m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcitem.cpp", 0x83, 4, timeGetTime());
			return 0;
		}
		if (itp->IsApparel())
		{
			memcpy_s(&equip, sizeof(equip), data + offset, sizeof(equip));
			offset += sizeof(equip);
			CARItemPtr item = CRecycleARItemMgr::GetObj()->AllocInventoryItem(equip.ITID, 1);
			if (item.get() == NULL)
			{
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcitem.cpp", 0x5f, "Parse Item Fail");
				m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcitem.cpp", 0x60, 4, timeGetTime());
				return 0;
			}
			m_owner->m_pcitemInventoryMgr.m_bodyItem.Add(item, 0, 1);
		}
		else
		{
			memcpy_s(&normal, sizeof(normal), data + offset, sizeof(normal));
			offset += sizeof(normal);
			CARItemPtr item = CRecycleARItemMgr::GetObj()->AllocInventoryItem(normal.ITID, normal.count);
			if (item.get() == NULL)
			{
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcitem.cpp", 0x73, "Parse Item Fail");
				m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcitem.cpp", 0x74, 4, timeGetTime());
				return 0;
			}
			m_owner->m_pcitemInventoryMgr.m_bodyItem.Add(item, 0, 1);
		}
	}
	return 1;
}

// OFFSET: 0x004F0339
// FUNCTION: fn_05461
int CPCItem::ParseStoredItem(const char* data, short size)
{
	short offset = 0;
	unsigned short id;
	EQUIPITEM_REC equip;
	NORMALITEM_REC normal;
	memcpy_s(&id, 2, data, 2);
	if (id >= 1 && id <= 6)
		return 0;
	while (offset < size)
	{
		memcpy_s(&id, 2, data + offset, 2);
		CITP* itp = g_itpMgr.GetITP(id); // base: no id==0 early return here (ParseItem has one)
		if (itp == NULL)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcitem.cpp", 0xdc, "Parse Item");
			m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcitem.cpp", 0xdd, 4, timeGetTime());
			return 0;
		}
		if (itp->IsApparel())
		{
			memcpy_s(&equip, sizeof(equip), data + offset, sizeof(equip));
			offset += sizeof(equip);
			CARItemPtr item = CRecycleARItemMgr::GetObj()->AllocInventoryItem(equip.ITID, 1);
			if (item.get() == NULL)
			{
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcitem.cpp", 0xba, "Parse Item");
				m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcitem.cpp", 0xbb, 4, timeGetTime());
				return 0;
			}
			m_owner->m_pcitemInventoryMgr.Add(item, 2, 0, 0, 0);
		}
		else
		{
			memcpy_s(&normal, sizeof(normal), data + offset, sizeof(normal));
			offset += sizeof(normal);
			CARItemPtr item = CRecycleARItemMgr::GetObj()->AllocInventoryItem(normal.ITID, normal.count);
			if (item.get() == NULL)
			{
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcitem.cpp", 0xce, "Parse Item");
				m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcitem.cpp", 0xcf, 4, timeGetTime());
				return 0;
			}
			m_owner->m_pcitemInventoryMgr.Add(item, 2, 0, 0, 0);
		}
	}
	return 1;
}

// OFFSET: 0x004EFE8A
// FUNCTION: fn_05459
int CPCItem::ParseCartItem(const char* data, short size)
{
	short offset = 0;
	if (size == 0)
	{
		unsigned short buf[2];
		buf[0] = 0x123;
		buf[1] = 4;
		m_owner->Send(4, (const char*)buf);
		return 1;
	}
	unsigned short id;
	EQUIPITEM_REC equip;
	NORMALITEM_REC normal;
	memcpy_s(&id, 2, data, 2);
	if (id >= 1 && id <= 6)
		return 0;
	while (offset < size)
	{
		memcpy_s(&id, 2, data + offset, 2);
		CITP* itp = g_itpMgr.GetITP(id);
		if (itp == NULL)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcitem.cpp", 0x137, "Parse Item Fail");
			m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcitem.cpp", 0x138, 4, timeGetTime());
			return 0;
		}
		if (itp->IsApparel())
		{
			memcpy_s(&equip, sizeof(equip), data + offset, sizeof(equip));
			offset += sizeof(equip);
			CARItemPtr item = CRecycleARItemMgr::GetObj()->AllocInventoryItem(equip.ITID, 1);
			if (item.get() == NULL)
			{
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcitem.cpp", 0x117, "Parse Item Fail");
				m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcitem.cpp", 0x118, 4, timeGetTime());
				return 0;
			}
			m_owner->m_pcitemInventoryMgr.Add(item, 1, 0, 0, 0);
		}
		else
		{
			memcpy_s(&normal, sizeof(normal), data + offset, sizeof(normal));
			offset += sizeof(normal);
			CARItemPtr item = CRecycleARItemMgr::GetObj()->AllocInventoryItem(normal.ITID, normal.count);
			if (item.get() == NULL)
			{
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcitem.cpp", 0x129, "Parse Item Fail");
				m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcitem.cpp", 0x12a, 4, timeGetTime());
				return 0;
			}
			m_owner->m_pcitemInventoryMgr.Add(item, 1, 0, 0, 0);
		}
	}
	return 1;
}

// OFFSET: 0x004EFBFD
// FUNCTION: fn_05453
void CPCItem::CheckStateSpecialItem()
{
	DWORD now = timeGetTime();
	std::multiset<DisappearAmount, DisappearAmountPrority>::iterator hpIter = m_owner->m_disappearHP_ItemList.begin();
	if (m_owner->m_disappearHP_ItemList.end() != hpIter)
	{
		DisappearAmount e(*hpIter);
		if (now >= e.stampTime)
		{
			m_owner->UpdateParameterValue(VAR_HP, -e.Amount);
			e.stampTime = now + e.msTime;
			m_owner->m_disappearHP_ItemList.erase(hpIter);
			m_owner->m_disappearHP_ItemList.insert(DisappearAmount(e));
		}
	}
	std::multiset<DisappearAmount, DisappearAmountPrority>::iterator spIter = m_owner->m_disappearSP_ItemList.begin();
	if (m_owner->m_disappearSP_ItemList.end() != spIter)
	{
		DisappearAmount e(*spIter);
		if (now >= e.stampTime)
		{
			m_owner->UpdateParameterValue(VAR_SP, -e.Amount);
			e.stampTime = now + e.msTime;
			m_owner->m_disappearSP_ItemList.erase(spIter);
			m_owner->m_disappearSP_ItemList.insert(DisappearAmount(e));
		}
	}
}

// OFFSET: 0x004EFDA4
// FUNCTION: fn_05456
int CPCItem::IsEquipedSPItem(unsigned long in_ITID)
{
	std::map<int, unsigned short>::iterator iter = m_equipedSPItem.find(in_ITID);
	return iter != m_equipedSPItem.end();
}

// OFFSET: 0x004EFDD7
// FUNCTION: fn_05457
void CPCItem::OnEquipedSpecialITM(unsigned long in_ITID, int in_Msg)
{
	std::map<int, unsigned short>::iterator it = m_equipedSPItem.find(in_ITID);
	if (it != m_equipedSPItem.end())
		++it->second;
	else
		m_equipedSPItem[in_ITID] = 1;
	CHK_CompleteCombination(in_Msg);
}

// OFFSET: 0x004EFE37
// FUNCTION: fn_05458
void CPCItem::OnTakeOffSpecialITM(unsigned long in_ITID, int in_Msg)
{
	std::map<int, unsigned short>::iterator it = m_equipedSPItem.find(in_ITID);
	if (it != m_equipedSPItem.end() && --it->second == 0)
		m_equipedSPItem.erase(it);
	CHK_ReleaseCombination(in_Msg);
}

// OFFSET: 0x004EF99F
// FUNCTION: fn_05451
void CPCItem::CHK_CompleteCombination(int in_Msg)
{
	std::map<int, std::vector<ITEMID> > combi = g_itpMgr.m_combiItem;
	for (std::map<int, std::vector<ITEMID> >::iterator it = combi.begin(); it != combi.end(); ++it)
	{
		const int& key = it->first;
		std::map<int, std::map<int, int> >::iterator found = m_combination.find(key);
		if (found != m_combination.end())
			continue;
		std::vector<ITEMID>& items = it->second;
		bool complete = true;
		for (std::vector<ITEMID>::iterator e = items.begin(); e != items.end(); ++e)
		{
			if (!IsEquipedSPItem(*e))
			{
				complete = false;
				break;
			}
		}
		if (!complete)
			continue;
		if (m_combination.insert(std::make_pair(key, std::map<int, int>())).second)
			g_specialItmMgr.SendMsg(key, in_Msg, m_owner->GetAccountID(), 0);
	}
}

// OFFSET: 0x004EFACC
// FUNCTION: fn_05452
void CPCItem::CHK_ReleaseCombination(int in_Msg)
{
	static std::map<int, std::vector<ITEMID> > combi = g_itpMgr.m_combiItem;  // 0x977f40: copied once
	for (std::map<int, std::map<int, int> >::iterator it = m_combination.begin(); it != m_combination.end();)
	{
		std::map<int, std::vector<ITEMID> >::iterator found = combi.find(it->first);
		if (found != combi.end())
		{
			bool complete = true;
			std::vector<ITEMID>& items = found->second;
			for (std::vector<ITEMID>::iterator e = items.begin(); e != items.end(); ++e)
			{
				if (!IsEquipedSPItem(*e))
				{
					complete = false;
					break;
				}
			}
			if (!complete)
			{
				g_specialItmMgr.SendMsg(it->first, in_Msg, m_owner->GetAccountID(), 0);
				it = m_combination.erase(it);
				continue;
			}
		}
		++it;
	}
}

// a combination's first value for a key stays: the exe inserts, it does not assign
// OFFSET: 0x004F0580
// FUNCTION: fn_05462
void CPCItem::SetScriptValue(int in_ITID, int in_Index, int in_Key, int in_Value)
{
	if (in_ITID < 2000000000)
	{
		IVItItem* item = m_owner->m_pcitemInventoryMgr.SearchItem(4, in_Index);
		if (item != NULL)
			item->SetScriptValue(in_Key, in_Value);
		return;
	}
	std::map<int, std::map<int, int> >::iterator it = m_combination.find(in_ITID);
	if (m_combination.end() != it)
		it->second.insert(std::make_pair(in_Key, in_Value));
}

// OFFSET: 0x004EFD1A
// FUNCTION: fn_05454
int CPCItem::GetScriptValue(int in_ITID, int in_Index, int in_Key)
{
	if (in_ITID < 2000000000)
	{
		IVItItem* item = m_owner->m_pcitemInventoryMgr.SearchItem(4, in_Index);
		return item != NULL ? item->GetScriptValue(in_Key) : 0;
	}
	std::map<int, std::map<int, int> >::iterator it = m_combination.find(in_ITID);
	return m_combination.end() != it ? it->second[in_Key] : 0;
}
