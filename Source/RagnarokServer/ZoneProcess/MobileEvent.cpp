// CMobileEvent: a player's mobile event rewards (MobileEvent.cpp, base build PDB). RO.inf's event type
// (g_isMobileEventOn) decides which query loads them: 1 and 2 by account, 3 to 5 by the character and its map too.
#include "stdafx.h"
#include "MobileEvent.h"
#include "CharacterMgr.h"
#include "PC.h"
#include "MapRes.h"
#include "AegisChanges.h"
#include "ITP.h"
#include "ITPMgr.h"
#include <stdio.h>
#include <string.h>

extern int g_isMobileEventOn;
extern int g_freeServer;


// OFFSET: 0x0053355D
// FUNCTION: fn_06483
CMobileEvent::CMobileEvent()
{
}

// OFFSET: 0x005335A2
// FUNCTION: fn_06484
CMobileEvent::~CMobileEvent()
{
}

// OFFSET: 0x00533BA1
// FUNCTION: fn_06494
void CMobileEvent::Init(const int in_AID, const int in_GID)
{
	m_zenyList.clear();
	m_itemList.clear();
	m_couponList.clear();
	m_isLoaded = false;
	m_GID = in_GID;
	m_AID = in_AID;
}

// OFFSET: 0x00533BCA
// FUNCTION: fn_06495
bool CMobileEvent::Load(const int in_AID)
{
	if (m_isLoaded == true)
		return true;

	m_zenyList.clear();
	m_itemList.clear();
	m_couponList.clear();
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_AID, 0);
	if (pc == NULL)
		return false;

	bool result = false;
	switch (g_isMobileEventOn)
	{
	case 1:
	case 2:
		result = InstanceCMEventDB()->LoadV2(in_AID, m_zenyList, m_itemList, m_couponList);
		break;
	case 3:
		result = InstanceCMEventDB()->LoadV2_Type3(in_AID, pc->GetCharacterID(), pc->GetMapRes()->GetID(),
			pc->GetMapRes()->GetName(), m_zenyList, m_itemList, m_couponList);
		break;
	case 4:
		result = InstanceCMEventDB()->LoadV2_Type4(in_AID, pc->GetCharacterID(), pc->GetMapRes()->GetID(),
			pc->GetMapRes()->GetName(), m_zenyList, m_itemList);
		break;
	case 5:
		result = InstanceCMEventDB()->LoadV2_Type5(in_AID, pc->GetCharacterID(), pc->GetMapRes()->GetID(),
			pc->GetMapRes()->GetName(), m_zenyList, m_itemList, g_freeServer);
		break;
	}
	if (!result)
	{
		m_zenyList.clear();
		m_itemList.clear();
		m_couponList.clear();
		return false;
	}

	m_isLoaded = true;
	return true;
}

// OFFSET: 0x00533D0C
// FUNCTION: fn_06496
bool CMobileEvent::ReLoad(const int in_AID)
{
	m_zenyList.clear();
	m_itemList.clear();
	m_couponList.clear();
	bool result = false;
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_AID, 0);
	if (pc == NULL)
		return false;

	switch (g_isMobileEventOn)
	{
	case 1:
	case 2:
		result = InstanceCMEventDB()->LoadV2(in_AID, m_zenyList, m_itemList, m_couponList);
		break;
	case 3:
		result = InstanceCMEventDB()->LoadV2_Type3(in_AID, pc->GetCharacterID(), pc->GetMapRes()->GetID(),
			pc->GetMapRes()->GetName(), m_zenyList, m_itemList, m_couponList);
		break;
	case 4:
		result = InstanceCMEventDB()->LoadV2_Type4(in_AID, pc->GetCharacterID(), pc->GetMapRes()->GetID(),
			pc->GetMapRes()->GetName(), m_zenyList, m_itemList);
		break;
	case 5:
		result = InstanceCMEventDB()->LoadV2_Type5(in_AID, pc->GetCharacterID(), pc->GetMapRes()->GetID(),
			pc->GetMapRes()->GetName(), m_zenyList, m_itemList, g_freeServer);
		break;
	}
	if (!result)
	{
		m_zenyList.clear();
		m_itemList.clear();
		m_couponList.clear();
	}
	m_isLoaded = result;
	return result;
}

// OFFSET: 0x0053372C
// FUNCTION: fn_06488
bool CMobileEvent::DeleteMEventZeny(int in_Index)
{
	--in_Index;
	if (in_Index < 0 || (unsigned int)in_Index >= m_zenyList.size())
		return false;

	if (g_isMobileEventOn < 3)
	{
		if (!InstanceCMEventDB()->DeleteV2(m_zenyList[in_Index].MNum, m_GID, 0, NULL, 1))
			return false;
	}
	else
	{
		CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_AID, 0);
		if (pc == NULL)
			return false;
		if (!InstanceCMEventDB()->DeleteV2(m_zenyList[in_Index].MNum, m_GID, pc->GetMapRes()->GetID(),
			pc->GetMapRes()->GetName(), 1))
			return false;
	}

	m_zenyList.erase(m_zenyList.begin() + in_Index);
	return true;
}

// OFFSET: 0x0053368E
// FUNCTION: fn_06487
bool CMobileEvent::DeleteMEventItem(int in_Index)
{
	--in_Index;
	if (in_Index < 0 || (unsigned int)in_Index >= m_itemList.size())
		return false;

	if (g_isMobileEventOn < 3)
	{
		if (!InstanceCMEventDB()->DeleteV2(m_itemList[in_Index].MNum, m_GID, 0, NULL, 1))
			return false;
	}
	else
	{
		CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_AID, 0);
		if (pc == NULL)
			return false;
		if (!InstanceCMEventDB()->DeleteV2(m_itemList[in_Index].MNum, m_GID, pc->GetMapRes()->GetID(),
			pc->GetMapRes()->GetName(), 1))
			return false;
	}

	m_itemList.erase(m_itemList.begin() + in_Index);
	return true;
}

// OFFSET: 0x00533A2B
// FUNCTION: fn_06492
bool CMobileEvent::GetMEventZeny(int in_Index, int& out_Money)
{
	SYSTEMTIME now;
	--in_Index;
	GetLocalTime(&now);
	if (in_Index < 0 || (unsigned int)in_Index >= m_zenyList.size())
		return false;

	out_Money = m_zenyList[in_Index].money;
	return true;
}

// OFFSET: 0x005337CA
// FUNCTION: fn_06489
bool CMobileEvent::GetMEventItem(const int in_Index, int& out_ItemID, short& out_Count)
{
	int index = in_Index - 1;
	if (index < 0 || (unsigned int)index >= m_itemList.size())
		return false;

	out_ItemID = m_itemList[index].ItemID;
	out_Count = m_itemList[index].ItemCount;
	return true;
}

// OFFSET: 0x00533A87
// FUNCTION: fn_06493
void CMobileEvent::GetMEventZenyName(const int in_Index, std::string& out_Name)
{
	int index = in_Index - 1;
	if (index < 0 || (unsigned int)index >= m_zenyList.size())
	{
		out_Name = "";
		return;
	}

	char buffer[128] = { 0 };
	_MEventItemInfo info = m_zenyList[index];
	if (g_isMobileEventOn < 3)
	{
		sprintf_s(buffer, sizeof(buffer), "%d", info.money);
	}
	else
	{
		const int expireState = this->CheckExpireTime(info.expireTime.wYear, info.expireTime.wMonth, info.expireTime.wDay);
		if (expireState == 1)
			sprintf_s(buffer, sizeof(buffer), "%d", info.money);
		else if (expireState == 2)
			sprintf_s(buffer, sizeof(buffer), "%d   %04d.%02d.%02d (END)", info.money, info.expireTime.wYear,
				info.expireTime.wMonth, info.expireTime.wDay);
	}
	out_Name = buffer;
}

// OFFSET: 0x00533861
// FUNCTION: fn_06491
void CMobileEvent::GetMEventItemName(int in_Index, std::string& out_Name)
{
	--in_Index;
	if (in_Index < 0 || (unsigned int)in_Index >= m_itemList.size())
	{
		out_Name = "";
		return;
	}

	char name[25];
	if (g_isMobileEventOn < 3)
	{
		char itemName[64];
		CITP* itp = g_itpMgr.GetITP((ITEMID)m_itemList[in_Index].ItemID);
		if (itp == NULL)
		{
			out_Name = "";
			return;
		}
		memcpy_s(name, sizeof(name), itp->m_name, 24);
		name[24] = '\0';
		sprintf_s(itemName, sizeof(itemName), "%-24s  %5d", name, m_itemList[in_Index].ItemCount);
		out_Name = itemName;
	}
	else
	{
		char itemName[64];
		_MEventItemInfo info = m_itemList[in_Index];
		CITP* itp = g_itpMgr.GetITP((ITEMID)info.ItemID);
		if (itp == NULL)
		{
			out_Name = "";
			return;
		}
		char buffer[125] = { 0 };
		memcpy_s(name, sizeof(name), itp->m_name, 24);
		name[24] = '\0';
		sprintf_s(itemName, sizeof(itemName), "%-24s  %5d", name, m_itemList[in_Index].ItemCount);
		int expire = this->CheckExpireTime(info.expireTime.wYear, info.expireTime.wMonth, info.expireTime.wDay);
		if (expire == 1)
			strcpy(buffer, itemName);
		else if (expire == 2)
			sprintf_s(buffer, sizeof(buffer), "%s   %04d.%02d.%02d (END)", itemName, info.expireTime.wYear,
				info.expireTime.wMonth, info.expireTime.wDay);
		out_Name = buffer;
	}
}

// OFFSET: 0x00533813
// FUNCTION: fn_06490
void CMobileEvent::GetMEventItemID(const int in_Index, int& out_ItemID)
{
	int index = in_Index - 1;
	if (index >= 0 && (unsigned int)index < m_itemList.size())
	{
		if (g_itpMgr.GetITP((ITEMID)m_itemList[index].ItemID) != NULL)
		{
			out_ItemID = m_itemList[index].ItemID;
			return;
		}
	}
	out_ItemID = 0;
}

// OFFSET: 0x00533628
// FUNCTION: fn_06486
int CMobileEvent::CheckExpireTime(const unsigned short in_Year, const unsigned short in_Month,
	const unsigned short in_Day)
{
	SYSTEMTIME now;
	GetLocalTime(&now);
	if (in_Year == 2000 && in_Month == 1 && in_Day == 1)
		return 1;
	if (in_Year < now.wYear && in_Month < now.wMonth && in_Day < now.wDay)
		return 0;
	return 2;
}

