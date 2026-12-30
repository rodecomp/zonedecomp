// CPCItemInventoryMgr's second set of equipment ("switch equip") and the bought inventory places: ASB7 only, included by
// PCItemInventoryMgr.cpp. The set holds wear positions and item indexes; the items stay in the inventory. The packet
// numbers are the exe's; packet and function names are ours.
#include "CListPacket.h"
#include "JobCodeForItem.h"
#include "TimeEventNotify.h"
#include <set>

namespace
{
#pragma pack(push, 1)
struct SWAP_PACKET  // 0xa98: an item added, 0xa9a: one gone
{
	enum { RESULT_OK = 0, RESULT_STATE = 1, RESULT_NOT_WEARABLE = 2, RESULT_NO_ITEM = 3, RESULT_NO_EQUIPMENT = 4 };
	short PacketType;
	unsigned short index;
	int location;
	short result;
};

struct SWAP_LIST_ITEM
{
	unsigned short index;
	int location;
};

struct SWAP_LIST_PACKET  // 0xa9b
{
	short PacketType;
	short PacketLength;
};
#pragma pack(pop)

typedef std::map<unsigned long, unsigned short> SWAPLIST;
typedef std::vector<std::pair<unsigned long, unsigned short> > WORNLIST;

// the answer to an item added, sent on every way out of 0x4f28ef; name ours
#pragma pack(push, 1)
class CSwapEquipAnswer
{
public:
	CSwapEquipAnswer(CPC* const in_pPC, const bool in_isNotify) : m_pPC(in_pPC), m_isNotify(in_isNotify) {}

	~CSwapEquipAnswer()
	{
		if (m_isNotify)
			m_pPC->Send(sizeof(m_packet), (char*)&m_packet);
	}

	CPC* m_pPC;
	bool m_isNotify;
	SWAP_PACKET m_packet;
};
#pragma pack(pop)

enum { SWAP_DELAY = 10000, SWAP_ITEM_DELAY = 30 };
}

// OFFSET: 0x00503905
// FUNCTION: fn_05706
bool CPCItemInventoryMgr::SetExtendBodyItemSize(short in_Size)
{
	if (0 > in_Size)
		return false;
	if (100 < in_Size)
		return false;
	m_BodyItemExtendSize = in_Size;
	return true;
}

// OFFSET: 0x00503982
// FUNCTION: fn_05710
void CPCItemInventoryMgr::ParseSwapEquipItem(const std::vector<NAsyncDBWork::tagSwapEquipItem>& in_List)
{
	for (std::vector<NAsyncDBWork::tagSwapEquipItem>::const_iterator it = in_List.begin(); it != in_List.end(); ++it)
	{
		IVItItem* item = m_bodyItem.SearchItemByUniqueIdentityNum(it->UniqueNumber);
		if (item != NULL)
			AddSwapEquip(it->Position, item->m_index, false, false);
	}
}

// OFFSET: 0x004F5A43
// FUNCTION: fn_05585
void CPCItemInventoryMgr::GetSwapEquipDBFormat(std::vector<NAsyncDBWork::tagSwapEquipItem>& out_List)
{
	for (SWAPLIST::iterator it = m_swapEquip.begin(); it != m_swapEquip.end(); ++it)
	{
		IVItItem* item = m_bodyItem.SearchItemByIndex(it->second);
		if (item == NULL || item->m_unique_identity_number == 0)
			continue;
		NAsyncDBWork::tagSwapEquipItem data;
		data.UniqueNumber = item->m_unique_identity_number;
		data.Position = it->first;
		out_List.push_back(data);
	}
}

// OFFSET: 0x00503799
// FUNCTION: fn_05702
void CPCItemInventoryMgr::SendSwapEquipList()
{
	CListPacket<SWAP_LIST_PACKET> packet;
	packet.GetHeader()->PacketType = 0xa9b;
	if (!m_swapEquip.empty())
	{
		for (SWAPLIST::iterator it = m_swapEquip.begin(); it != m_swapEquip.end(); ++it)
		{
			SWAP_LIST_ITEM item = { 0 };
			item.index = it->second;
			item.location = it->first;
			packet.Add((const char*)&item, sizeof(item));
		}
		packet.GetHeader()->PacketLength = (short)packet.size();
		m_owner->Send(packet.GetHeader()->PacketLength, (const char*)packet.GetHeader());
	}
}

// OFFSET: 0x004F62E4
// FUNCTION: fn_05606
bool CPCItemInventoryMgr::IsSwapEquipLocation(const WEARLOCATION in_location)
{
	const SWAPLIST::iterator found = m_swapEquip.find(in_location);
	return found != m_swapEquip.end();
}

// a dead, stunned, casting or trading player can't change the set
// OFFSET: 0x004F28EF
// FUNCTION: fn_05518
std::map<unsigned long, unsigned short> CPCItemInventoryMgr::AddSwapEquip(const WEARLOCATION in_location, const unsigned short in_index,
	const bool in_isChanged, const bool in_isNotify)
{
	m_isSwapEquipChanged = in_isChanged;
	CSwapEquipAnswer answer(m_owner, in_isNotify);
	answer.m_packet.PacketType = 0xa98;
	answer.m_packet.index = in_index;
	answer.m_packet.location = in_location;
	answer.m_packet.result = SWAP_PACKET::RESULT_OK;
	if (m_owner->GetState() == CHARACTER_STATE_DEAD || 0 != m_owner->GetBodyState() || m_owner->m_pcSkill.GetSpellCastingSKID() != 0
		|| m_owner->m_fvarb_WearTakeOff_Forbid() || m_owner->GetOpenWindows(0x3fffff0) != 0)
	{
		answer.m_packet.result = SWAP_PACKET::RESULT_STATE;
		return SWAPLIST();
	}
	WEARLOCATION location = in_location;
	IVItItem* const item = m_bodyItem.SearchItemByIndex(in_index);
	if (item == NULL)
	{
		answer.m_packet.result = SWAP_PACKET::RESULT_NO_ITEM;
		return SWAPLIST();
	}
	CITP* const itp = g_itpMgr.GetITP(item->m_ID);
	if (itp == NULL)
	{
		answer.m_packet.result = SWAP_PACKET::RESULT_NO_ITEM;
		return SWAPLIST();
	}
	if (item->GetType() != INVENTORYITEMTYPE_EQUIPITEM)
	{
		answer.m_packet.result = SWAP_PACKET::RESULT_NO_EQUIPMENT;
		return SWAPLIST();
	}
	const unsigned short type = itp->GetType();
	if (type == TYPE_ARMORTB && !g_itpMgr.IsCostumeItem(location))
		location = LOCATION_HEAD_TB;
	if (!IsSwapEquipable(location, item, itp))
	{
		answer.m_packet.result = SWAP_PACKET::RESULT_NOT_WEARABLE;
		return SWAPLIST();
	}
	if (type == TYPE_BOTHHAND || type == TYPE_BOW || type == TYPE_GUN)
		location = (LOCATION_RARM | LOCATION_LARM);
	else if (location == (LOCATION_RARM | LOCATION_LARM))  // one hand: the free one, the right one first
	{
		if (!IsSwapEquipLocation(2) || (IsSwapEquipLocation(2) && IsSwapEquipLocation(0x20)))
			location = LOCATION_RARM;
		else
			location = LOCATION_LARM;
	}
	else if (location == (LOCATION_ACCESSORY1 | LOCATION_ACCESSORY2))  // the same with the two accessories
	{
		if (!IsSwapEquipLocation(8) || (IsSwapEquipLocation(8) && IsSwapEquipLocation(0x80)))
			location = LOCATION_ACCESSORY1;
		else
			location = LOCATION_ACCESSORY2;
	}

	SWAPLIST removed;
	for (SWAPLIST::iterator it = m_swapEquip.begin(); it != m_swapEquip.end();)
	{
		if (it->first & location)
		{
			SWAP_PACKET gone = { 0 };
			gone.PacketType = 0xa9a;
			gone.index = it->second;
			gone.location = it->first;
			gone.result = SWAP_PACKET::RESULT_OK;
			m_owner->Send(sizeof(gone), (char*)&gone);  // also when in_isNotify is false
			removed[it->first] = it->second;
			it = m_swapEquip.erase(it);
		}
		else
			++it;
	}
	m_swapEquip[location] = in_index;
	answer.m_packet.location = location;
	return removed;
}

// OFFSET: 0x005003FA
// FUNCTION: fn_05672
bool CPCItemInventoryMgr::IsSwapEquipable(WEARLOCATION in_location, IVItItem* in_item, CITP* in_itp)
{
	if (!in_item->m_isIdentified || ((IVItEquipItem*)in_item)->m_isDamaged)
		return false;
	if (CPC::GetCategorySecondJob(m_owner->m_characterInfo.job) == JT_SUPERNOVICE)
	{
		const short itemClass = in_itp->GetClass();
		if (m_owner->GetEffective(EFST_SOULLINK, 0) != 0 && m_owner->m_characterInfo.clevel >= 90
			&& (in_location == 1 || in_location - 0x100 <= 0x7eff))
			return true;
		if (m_owner->GetEffective(EFST_SOULLINK, 0) != 0 && m_owner->m_characterInfo.clevel >= 96
			&& in_itp->GetItemLevel() == 4
			&& (itemClass == 1 || itemClass == 2 || itemClass == 6 || itemClass == 7 || itemClass == 8 || itemClass == 10
				|| itemClass == 0x17))
			return true;
	}
	const short job = (short)m_owner->GetParameterValue64(VAR_JOB);
	if (!g_jobCodeForItem.IsJobForEquip(job, in_itp->GetAvailableJobCode()))
		return false;
	const WEARLOCATION location = in_itp->GetLocation(job);
	if (location == 0 || (in_location & location) == 0)  // the level is not checked then
		return true;
	if (in_itp->IsUsableLevel((int)m_owner->GetParameterValue64(VAR_CLEVEL)))
		return true;
	m_owner->SendZCMsg(MSI_CANNOT_EQUIP_ITEM_LEVEL);
	return false;
}

// OFFSET: 0x0050191E
// FUNCTION: fn_05680
void CPCItemInventoryMgr::RemoveSwapEquip(const int in_index)
{
	for (SWAPLIST::iterator it = m_swapEquip.begin(); it != m_swapEquip.end(); ++it)
	{
		if (in_index != it->second)
			continue;
		SWAP_PACKET packet = { 0 };
		packet.PacketType = 0xa9a;
		packet.index = in_index;
		packet.location = it->first;
		packet.result = SWAP_PACKET::RESULT_OK;
		m_owner->Send(sizeof(packet), (char*)&packet);
		m_swapEquip.erase(it);
		m_isSwapEquipChanged = true;
		return;
	}
}

// OFFSET: 0x0050179A
// FUNCTION: fn_05678
void CPCItemInventoryMgr::ResetSwapEquip()
{
	m_swapEquip.clear();
	struct { short PacketType; } packet;
	packet.PacketType = 0xac8;
	m_owner->Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x004F6290
// FUNCTION: fn_05605
bool CPCItemInventoryMgr::IsSwapEquipItem(unsigned short in_index, bool in_isNotify)
{
	for (SWAPLIST::iterator it = m_swapEquip.begin(); it != m_swapEquip.end(); ++it)
	{
		if (in_index != it->second)
			continue;
		if (in_isNotify)
			m_owner->SendZCMsg(0xbc7);
		return true;
	}
	return false;
}

// empty, but SetPosAvailable (0x531840) calls it
// FOLDED: fn_01372
void CPCEquipedItemIV::SetItemPointerNull(IVItItem* item)
{
}

// 0x53163e: the worn items of these positions
// OFFSET: 0x0053163E
// FUNCTION: fn_06420
std::vector<std::pair<unsigned long, unsigned short> > CPCEquipedItemIV::GetEquipedItems(const WEARLOCATION in_location)
{
	std::vector<std::pair<unsigned long, unsigned short> > list;
	for (std::vector<CARItemPtr>::iterator it = m_itemData.begin(); it != m_itemData.end(); ++it)
	{
		IVItItem* const item = *it;
		if (item != NULL && (in_location & item->GetWearState()) != 0)
			list.push_back(std::make_pair(item->GetWearState(), (unsigned short)item->m_index));
	}
	return list;
}

// 0x722246
// OFFSET: 0x00722246
// FUNCTION: fn_20145
std::vector<std::pair<unsigned long, unsigned short> > CPCItemInventoryMgr::GetEquipedItems(const WEARLOCATION in_location)
{
	return m_equipedItem.GetEquipedItems(in_location);
}

// 0x4f5aac: the set's items on these positions
// OFFSET: 0x004F5AAC
// FUNCTION: fn_05586
std::map<unsigned long, unsigned short> CPCItemInventoryMgr::GetSwapEquips(const WEARLOCATION in_location)
{
	SWAPLIST list;
	std::for_each(m_swapEquip.begin(), m_swapEquip.end(), [&](const SWAPLIST::value_type& in_item)
	{
		if (in_item.first & in_location)
			list.insert(in_item);
	});
	return list;
}

// packet 0xa9c: the whole set, an item every 30 ms (OnSwapEquipTime puts it on). The packet 0xa9d's result
// OFFSET: 0x004F456D
// FUNCTION: fn_05548
int CPCItemInventoryMgr::SwapAllEquip()
{
	enum { RESULT_OK = 0, RESULT_EMPTY = 1, RESULT_STATE = 2, RESULT_TIME = 3 };
	if (m_swapEquip.empty())
		return RESULT_EMPTY;
	if (m_swapEquipTime + SWAP_DELAY > timeGetTime())
	{
		m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x4d06, 4, timeGetTime());
		return RESULT_TIME;
	}
	// 0x25f: the status that also keeps weapons from being put on
	if (m_owner->GetState() == CHARACTER_STATE_DEAD || 0 != m_owner->GetBodyState() || m_owner->m_pcSkill.GetSpellCastingSKID() != 0
		|| m_owner->m_fvarb_WearTakeOff_Forbid() || m_owner->IsItemMovable() == 0
		|| m_owner->GetOpenWindows(0x3fffff0) != 0 || m_owner->GetEffective(EFST_PYROCLASTIC, 0) != 0)
		return RESULT_STATE;
	int count = 1;
	for (SWAPLIST::iterator it = m_swapEquip.begin(); it != m_swapEquip.end(); ++it, ++count)
		TIME_EVENT_NOTIFY::CTimeEventNotifyMgr::GetObj()->AddEvent(count * SWAP_ITEM_DELAY, TIME_EVENT_NOTIFY::EVENT_SWAP_EQUIP,
			m_owner->GetAccountID(), it->first, it->second);
	m_swapEquipTime = timeGetTime();
	return RESULT_OK;
}

// OFFSET: 0x004FC12A
// FUNCTION: fn_05649
void CPCItemInventoryMgr::EndItemEffectAt(const WEARLOCATION& in_location)
{
	IVItItem* const item = m_equipedItem.GetEquipedItem(in_location);
	if (item != NULL)
		m_equipedItem.EndItemEffect(item, true);
}

// OFFSET: 0x004FC101
// FUNCTION: fn_05648
void CPCItemInventoryMgr::StartItemEffectAt(const WEARLOCATION& in_location)
{
	IVItItem* const item = m_equipedItem.GetEquipedItem(in_location);
	if (item != NULL)
		m_equipedItem.StartItemEffect(item, true);
}

// 0x5039e3, packet 0xace: one item, worn or in the set, with everything on its positions
// OFFSET: 0x005039E3
// FUNCTION: fn_05711
void CPCItemInventoryMgr::SwapEquip(const unsigned short in_index)
{
	if (m_swapEquipTime + SWAP_DELAY > timeGetTime())
	{
		m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x4d48, 4, timeGetTime());
		return;
	}
	if (m_owner->GetState() == CHARACTER_STATE_DEAD || 0 != m_owner->GetBodyState() || m_owner->m_pcSkill.GetSpellCastingSKID() != 0
		|| m_owner->m_fvarb_WearTakeOff_Forbid() || m_owner->IsItemMovable() == 0 || m_owner->GetOpenWindows(0x3fffff0) != 0)
		return;

	IVItItem* const worn = SearchItem(4, in_index);
	if (worn != NULL)
	{
		SWAPLIST wear = GetSwapEquips(worn->GetWearState());  // what goes on the player
		std::set<std::pair<unsigned long, unsigned short> > takeOff;
		std::for_each(wear.begin(), wear.end(), [this, &takeOff](const std::pair<const unsigned long, unsigned short>& in_item)
		{
			const WORNLIST list = m_equipedItem.GetEquipedItems(in_item.first);
			takeOff.insert(list.begin(), list.end());
		});
		std::for_each(takeOff.begin(), takeOff.end(), [this](const std::pair<unsigned long, unsigned short>& in_item)
		{
			TakeOffEquip(in_item.first);
			AddSwapEquip(in_item.first, in_item.second, true, true);
		});
		for (const auto& item : wear)
			m_owner->WearEquip(item.second, item.first);
	}
	else
	{
		if (m_swapEquip.empty())
		{
			m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x4d75, 4, timeGetTime());
			return;
		}
		for (SWAPLIST::iterator found = m_swapEquip.begin(); found != m_swapEquip.end(); ++found)
		{
			if (in_index != found->second)
				continue;
			SWAPLIST wear;
			const WORNLIST list = m_equipedItem.GetEquipedItems(found->first);
			const int count = (int)list.size();
			if (count != 0)
			{
				std::for_each(list.begin(), list.end(), [this, &wear](const std::pair<unsigned long, unsigned short>& in_item)
				{
					TakeOffEquip(in_item.first);
					const SWAPLIST removed = AddSwapEquip(in_item.first, in_item.second, true, true);
					wear.insert(removed.begin(), removed.end());
				});
			}
			else
				wear.insert(SWAPLIST::value_type(found->first, found->second));
			for (const auto& item : wear)
				m_owner->WearEquip(item.second, item.first);
			break;
		}
	}
}
