// The player's side of the store assistants (ASB7; CStoreAssistant.h has the declarations): the two skills, the choice of
// the place and the goods, and the opening. The client's packets come from PCPacketHandlerAsb7.inc.
#include "AegisChanges.h"
#include "PC.h"  // first: winsock2.h before windows.h
#include "ExpParameter.h"
#include "CStoreAssistant.h"

#include "AsyncDBWork/NAsyncWork.h"
#include "AsyncDBWork/StoreAssistantADBWorks.h"
#include "CVarLenPacketPtr.h"
#include "CharacterMgr.h"
#include "ITP.h"
#include "ITPMgr.h"
#include "ItemLog.h"
#include "IVItItem.h"
#include "MapRes.h"
#include "MSG_TYPE.h"
#include "NPC.h"
#include "Rodex/CRodexMgr.h"
#include "SectionMgr.h"
#include "SkillID.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfo2.h"
#include "SkillTypeInfoMgr.h"
#include "Skills/SkillTypeInfoAsb7.h"
#include "ZoneEnums.h"
#include "NCriticalErrorLog.h"
#include <algorithm>
#include <malloc.h>
#include <new>

extern int g_MaxZenyStore;
extern CItemLog g_itemLog;
unsigned long g_MCStoreUniqueID = 0;  // 0x977f4c, name ours: numbers the players' stores and the assistants'

namespace
{
enum  // CInstantVar numbers, names ours
{
	IVAR_ASSISTANT_VENDING_COUNT = 0x6b,
	IVAR_ASSISTANT_EXPIRY = 0x7d,
	IVAR_ASSISTANT_BUYING_COUNT = 0x7e,
};
enum { NEAR_RANGE = 3 };

#define ASSISTANT_SKILL(NAME) static SK_##NAME* cpSK_##NAME = static_cast<SK_##NAME*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_##NAME))

#pragma pack(push, 1)
struct PACKET_ZC_ASSISTANT_RESULT  // 0xa81, name ours
{
	short PacketType;
	unsigned char skill;
	unsigned char result;
};
struct PACKET_ZC_ASSISTANT_BUYING_OPEN  // 0xa93, name ours
{
	short PacketType;
	unsigned char maxCount;
};
struct PACKET_ZC_DELETE_ITEM_FROM_BODY_ASB7  // 0x7fa
{
	short PacketType;
	short deleteType;
	short index;
	short count;
};
struct PACKET_ZC_FIXED_ITEM_LIST  // 0x8b1, name ours; the item numbers follow
{
	short PacketType;
	short PacketLength;
};
struct PACKET_ZC_ASSISTANT_VENDING_OPEN  // 0xa7e, name ours; the indexes that may be sold follow
{
	short PacketType;
	short PacketLength;
	unsigned char maxCount;
};
#pragma pack(pop)

// 0x502b04, name ours: the opening goes to the database; false: no work is free
// OFFSET: 0x00502B04
// FUNCTION: fn_05688
bool RequestInsertVending(CPC* in_pPC, const short in_xPos, const short in_yPos, std::string in_StoreName,
	const std::vector<std::pair<CARItemPtr, int> >& in_List)
{
	NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::INSERTASSISTANTVENDIG);
	StoreAssistantEmployment::CInsertAssistantVendigADBWork* const insert
		= static_cast<StoreAssistantEmployment::CInsertAssistantVendigADBWork*>(work.Get());
	if (insert == NULL)
		return false;
	STORE_ASSISTANT_LOOK look;
	look.accessory = in_pPC->m_characterInfo.accessory;
	look.accessory2 = in_pPC->m_characterInfo.accessory2;
	look.accessory3 = in_pPC->m_characterInfo.accessory3;
	look.bodypalette = in_pPC->m_characterInfo.bodypalette;
	look.head = in_pPC->m_characterInfo.head;
	look.headpalette = in_pPC->m_characterInfo.headpalette;
	look.job = in_pPC->m_characterInfo.job;
	look.weapon = static_cast<int>(in_pPC->m_characterInfo.weapon);
	look.shield = reinterpret_cast<const int*>(&in_pPC->m_characterInfo.weapon)[1];
	look.sex = in_pPC->m_characterInfo.sex;
	look.robe = in_pPC->m_characterInfo.robe;
	look.body = in_pPC->m_characterInfo.bodyStyle;
	{
		const std::string name = in_pPC->m_characterInfo.characterName;
		const std::string mapName = in_pPC->GetMapName();
		const int expiry = static_cast<int>(in_pPC->m_InstantVar((CInstantVar::enumVAR)IVAR_ASSISTANT_EXPIRY));
		insert->Init(in_pPC->GetAccountID(), in_pPC->GetCharacterID(), ++g_MCStoreUniqueID, mapName, name, in_StoreName, in_xPos, in_yPos,
			expiry, look);
	}
	for (std::vector<std::pair<CARItemPtr, int> >::const_iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
	{
		CARItemPtr item = iter->first;
		insert->AddItem(item, iter->second);
	}
	CAsyncWorkMgr::GetObj()->Request(work);
	return true;
}
}

// 0x4f3b59
// OFFSET: 0x004F3B59
// FUNCTION: fn_05540
int CPCItemInventoryMgr::OpenAssistantBuying(const short in_xPos, const short in_yPos, std::string in_StoreName,
	const __int64 in_Zeny, const std::vector<STORE_ASSISTANT_WANTED>& in_List)
{
	int weight = 0;
	for (std::vector<STORE_ASSISTANT_WANTED>::const_iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
	{
		const int itemWeight = g_itpMgr.GetItemWeight(iter->ITID);
		if (itemWeight == -1)
			return StoreAssistant::RESULT_ERROR;
		weight += iter->count * itemWeight;
	}
	if (m_owner->GetBodyMaxItemWeight() < weight)
		return StoreAssistant::RESULT_OVERWEIGHT;
	if (!m_owner->SetAsyncMonopolyProcess(
			std::tr1::shared_ptr<CAsyncMonopolyProcess>(new (std::nothrow) AmpStoreAssistantPermint(m_owner))))
		return StoreAssistant::RESULT_ERROR;
	NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::INSERTASSISTANTBUYING);
	StoreAssistantEmployment::CInsertAssistantBuyingADBWork* const insert
		= static_cast<StoreAssistantEmployment::CInsertAssistantBuyingADBWork*>(work.Get());
	if (insert == NULL)
	{
		m_owner->EndAsyncMonopolyProcess(AmpStoreAssistantPermint::TYPE);
		return StoreAssistant::RESULT_ERROR;
	}
	STORE_ASSISTANT_LOOK look;
	look.accessory = m_owner->m_characterInfo.accessory;
	look.accessory2 = m_owner->m_characterInfo.accessory2;
	look.accessory3 = m_owner->m_characterInfo.accessory3;
	look.bodypalette = m_owner->m_characterInfo.bodypalette;
	look.head = m_owner->m_characterInfo.head;
	look.headpalette = m_owner->m_characterInfo.headpalette;
	look.job = m_owner->m_characterInfo.job;
	look.robe = m_owner->m_characterInfo.robe;
	look.weapon = static_cast<int>(m_owner->m_characterInfo.weapon);
	look.shield = reinterpret_cast<const int*>(&m_owner->m_characterInfo.weapon)[1];
	look.sex = m_owner->m_characterInfo.sex;
	look.robe = m_owner->m_characterInfo.robe;
	look.body = m_owner->m_characterInfo.bodyStyle;
	m_owner->AddMoney(-static_cast<int>(in_Zeny));
	{
		const std::string name = m_owner->m_characterInfo.characterName;
		const std::string mapName = m_owner->GetMapName();
		const int expiry = static_cast<int>(m_owner->m_InstantVar((CInstantVar::enumVAR)IVAR_ASSISTANT_EXPIRY));
		insert->Init(m_owner->GetAccountID(), m_owner->GetCharacterID(), ++g_MCStoreUniqueID, mapName, name, in_StoreName, in_xPos, in_yPos,
			expiry, in_Zeny, in_List, look);
	}
	CAsyncWorkMgr::GetObj()->Request(work);
	return StoreAssistant::RESULT_OK;
}

// 0x4f3dd3. As in the target the items taken so far are lost when a later one can't be taken or no work is free.
// OFFSET: 0x004F3DD3
// FUNCTION: fn_05541
int CPCItemInventoryMgr::OpenAssistantVending(const short in_xPos, const short in_yPos, std::string in_StoreName,
	const std::vector<STORE_ASSISTANT_OFFER>& in_List)
{
	int result = StoreAssistant::RESULT_ERROR;
	std::vector<int> fixedList;  // items that may not leave the player: told, and left out
	std::vector<STORE_ASSISTANT_OFFER> offerList;
	for (std::vector<STORE_ASSISTANT_OFFER>::const_iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
	{
		IVItItem* const item = m_bodyItem.SearchItemByIndex(iter->index);
		if (item == NULL)
			return result;
		if (item->IsMovable() & 2)
		{
			if (std::find(fixedList.begin(), fixedList.end(), item->GetID()) == fixedList.end())
				fixedList.push_back(item->GetID());
			continue;
		}
		STORE_ASSISTANT_OFFER offer = *iter;
		if (offer.price > g_MaxZenyStore || offer.price < 0)
			offer.price = g_MaxZenyStore;
		offerList.push_back(offer);
	}
	if (fixedList.size() != 0)
	{
		const int length = static_cast<int>(sizeof(PACKET_ZC_FIXED_ITEM_LIST) + fixedList.size() * sizeof(int));
		PACKET_ZC_FIXED_ITEM_LIST* const packet = static_cast<PACKET_ZC_FIXED_ITEM_LIST*>(_malloca(length));
		if (packet != NULL)
		{
			packet->PacketType = HEADER_ZC_MCSTORE_NOTMOVEITEM_LIST;
			packet->PacketLength = static_cast<short>(length);
			memcpy_s(packet + 1, length - sizeof(PACKET_ZC_FIXED_ITEM_LIST), &fixedList[0], fixedList.size() * sizeof(int));
			m_owner->Send(packet->PacketLength, reinterpret_cast<const char*>(packet));
			_freea(packet);
		}
	}
	if (offerList.empty())
	{
		result = StoreAssistant::RESULT_NO_ITEM;
		return result;
	}

	std::vector<std::pair<CARItemPtr, int> > itemList;
	short index = 1;
	for (std::vector<STORE_ASSISTANT_OFFER>::const_iterator iter = offerList.begin(); iter != offerList.end(); ++iter)
	{
		const CARItemPtr item = m_bodyItem.Remove(iter->index, iter->count);
		if (item.get() == NULL)
		{
			m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x228d, 4, timeGetTime());
			return StoreAssistant::RESULT_ERROR;
		}
		PACKET_ZC_DELETE_ITEM_FROM_BODY_ASB7 packet;
		packet.PacketType = HEADER_ZC_DELETE_ITEM_FROM_BODY;
		packet.deleteType = 9;
		packet.index = iter->index;
		packet.count = iter->count;
		m_owner->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
		item->SetIndex(index++);
		CAdvancedDBLogMgr::GetObj()->AddItemLog(ITEMLOG_ASSISTANT_TAKE, m_owner, NULL, item.get(), 0, item->GetCount(), 0, 0, "", 0);
		itemList.push_back(std::make_pair(item, iter->price));
	}
	if (m_owner->SetAsyncMonopolyProcess(
			std::tr1::shared_ptr<CAsyncMonopolyProcess>(new (std::nothrow) AmpStoreAssistantPermint(m_owner))))
	{
		if (!RequestInsertVending(m_owner, in_xPos, in_yPos, in_StoreName, itemList))
		{
			m_owner->EndAsyncMonopolyProcess(AmpStoreAssistantPermint::TYPE);
			return StoreAssistant::RESULT_ERROR;
		}
		RefreshItemWeight();
		Request request;
		request.SetID(3);
		Save(&request);
		return StoreAssistant::RESULT_OK;
	}
	return StoreAssistant::RESULT_ERROR;
}

// 0x4f5977: what an assistant may sell
// OFFSET: 0x004F5977
// FUNCTION: fn_05582
void CPCItemInventoryMgr::GetAssistantVendingItems(std::vector<unsigned short>& out_List)
{
	for (std::vector<CARItemPtr>::iterator iter = m_bodyItem.GetDataBeginIterator(); iter != m_bodyItem.GetDataEndIterator(); ++iter)
	{
		IVItItem* const item = iter->get();
		CITP* const itp = g_itpMgr.GetITP(item->m_ID);
		if (itp == NULL || TYPE_QUEST == itp->GetType() || (item->IsMovable() & 2))
			continue;
		if (item->GetType() == INVENTORYITEMTYPE_EQUIPITEM && !item->m_isIdentified)
			continue;
		if (IsSwapEquipItem(item->GetIndex(), false))
			continue;
		out_List.push_back(item->GetIndex());
	}
}

void StoreAssistant::SendResult(CPC* in_pPC, const int in_Skill, const int in_Result)
{
	PACKET_ZC_ASSISTANT_RESULT packet = { 0xa81, static_cast<unsigned char>(in_Skill), static_cast<unsigned char>(in_Result) };
	in_pPC->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
}

// OFFSET: 0x0075B295
// FUNCTION: fn_22114
int GetStoreTaxRate(const __int64 in_Price)
{
	if (in_Price < 10000001)
		return 0;
	return 5;
}

template __declspec(noinline) CVarLenPacketPtr<PACKET_ZC_ASSISTANT_VENDING_OPEN, 5>::CVarLenPacketPtr();

// OFFSET: 0x004A3265
// FUNCTION: fn_04437
CActor::SKILL_RETURN StoreAssistant::UseVendingSkill(CPC* in_pPC, const MSG_TYPE_SKILLDATA& in_SkillData)
{
	ASSISTANT_SKILL(ALL_ASSISTANT_VENDING);
	in_pPC->NotifyUseSkill(in_SkillData.SKID, in_pPC->GetAccountID(), in_pPC->GetAccountID(), in_SkillData.skLevel, true);
	in_pPC->m_fvarb_MoveBlock.Set(SKID_ALL_ASSISTANT_VENDING);
	++in_pPC->m_lockCounter;
	std::vector<unsigned short> indexList;
	in_pPC->m_pcitemInventoryMgr.GetAssistantVendingItems(indexList);
	CVarLenPacketPtr<PACKET_ZC_ASSISTANT_VENDING_OPEN, 5> packet;
	packet->PacketType = 0xa7e;
	packet->maxCount = static_cast<unsigned char>(cpSK_ALL_ASSISTANT_VENDING->GetVAL1(in_SkillData.skLevel));
	if (indexList.size() != 0)
		packet.add(reinterpret_cast<unsigned char*>(&indexList[0]), static_cast<int>(indexList.size() * sizeof(unsigned short)));
	packet->PacketLength = static_cast<short>(packet.size());
	in_pPC->Send(packet->PacketLength, packet);
	in_pPC->m_InstantVar((CInstantVar::enumVAR)IVAR_ASSISTANT_VENDING_COUNT, static_cast<__int64>(packet->maxCount));
	return CActor::SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004A317F
// FUNCTION: fn_04436
CActor::SKILL_RETURN StoreAssistant::UseBuyingSkill(CPC* in_pPC, const MSG_TYPE_SKILLDATA& in_SkillData)
{
	ASSISTANT_SKILL(ALL_ASSISTANT_BUYING);
	in_pPC->NotifyUseSkill(in_SkillData.SKID, in_pPC->GetAccountID(), in_pPC->GetAccountID(), in_SkillData.skLevel, true);
	in_pPC->m_fvarb_MoveBlock.Set(SKID_ALL_ASSISTANT_BUYING);
	++in_pPC->m_lockCounter;
	PACKET_ZC_ASSISTANT_BUYING_OPEN packet;
	packet.PacketType = 0xa93;
	packet.maxCount = static_cast<unsigned char>(cpSK_ALL_ASSISTANT_BUYING->GetVAL1(in_SkillData.skLevel));
	in_pPC->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
	in_pPC->m_InstantVar((CInstantVar::enumVAR)IVAR_ASSISTANT_BUYING_COUNT, static_cast<__int64>(packet.maxCount));
	return CActor::SKILL_RETURN_SUCCESS;
}

// an item gives the skill: its own end is the assistant's
bool StoreAssistant::OnItemSkill(CPC* in_pPC, const int in_SKID, const int in_Index)
{
	if (in_SKID != SKID_ALL_ASSISTANT_VENDING && in_SKID != SKID_ALL_ASSISTANT_BUYING)
		return true;
	IVItItem* const item = in_pPC->m_pcitemInventoryMgr.SearchItem(0, in_Index);
	if (item == NULL)
		return false;
	in_pPC->SetInstantVar((CInstantVar::enumVAR)IVAR_ASSISTANT_EXPIRY, item->GetHireExpireDate());
	return true;
}

// OFFSET: 0x004A3445
// FUNCTION: fn_04440
void StoreAssistant::CancelVending(CPC* in_pPC)
{
	in_pPC->m_InstantVar((CInstantVar::enumVAR)IVAR_ASSISTANT_VENDING_COUNT, static_cast<__int64>(0));
	in_pPC->m_InstantVar((CInstantVar::enumVAR)IVAR_ASSISTANT_EXPIRY, static_cast<__int64>(0));
	in_pPC->m_fvarb_MoveBlock.Reset(SKID_ALL_ASSISTANT_VENDING);
	--in_pPC->m_lockCounter;
	PACKET_ZC_ASSISTANT_RESULT packet = { 0xa81, RESULT_SKILL_VENDING, RESULT_CANCEL };
	in_pPC->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
}

// OFFSET: 0x004A33EF
// FUNCTION: fn_04439
void StoreAssistant::CancelBuying(CPC* in_pPC)
{
	in_pPC->m_InstantVar((CInstantVar::enumVAR)IVAR_ASSISTANT_BUYING_COUNT, static_cast<__int64>(0));
	in_pPC->m_InstantVar((CInstantVar::enumVAR)IVAR_ASSISTANT_EXPIRY, static_cast<__int64>(0));
	in_pPC->m_fvarb_MoveBlock.Reset(SKID_ALL_ASSISTANT_BUYING);
	--in_pPC->m_lockCounter;
	PACKET_ZC_ASSISTANT_RESULT packet = { 0xa81, RESULT_SKILL_BUYING, RESULT_CANCEL };
	in_pPC->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
}

// OFFSET: 0x004A3650
// FUNCTION: fn_04444
void StoreAssistant::ReqDismiss(CPC* in_pPC, const unsigned long in_AID)
{
	CCharacterMgr::GetObj()->SendMsg(NULL, in_AID, CM_DISMISS_ASSISTANT, in_pPC->GetAccountID(), 0, 0, MSGpar::CVar());
}

// a player or an assistant on the very cell, or an NPC within three cells
// OFFSET: 0x00511CB8
// FUNCTION: fn_05885
bool StoreAssistant::IsNearOther(const int in_xPos, const int in_yPos, CMapRes* in_pMapRes)
{
	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	in_pMapRes->m_sectionMgr.GetNeighborhoodSections(in_xPos, in_yPos, NEAR_RANGE, &sections);
	for (int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* const section = sections.section[i];
		if (section == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator iter = section->begin(); iter != section->end(); ++iter)
		{
			CCharacter* const character = *iter;
			if (character == NULL)
				continue;
			if (character->GetType() == STORE_ASSISTANT_TYPE || character->GetType() == PC_TYPE)
			{
				int x = 0;
				int y = 0;
				character->GetParameterValue(VAR_CURXPOS, x);
				character->GetParameterValue(VAR_CURYPOS, y);
				if (in_xPos == x && in_yPos == y)
					return true;
			}
			if (character->GetType() == NPC_EVT_TYPE || character->GetType() == NPC_TYPE)
			{
				int x = 0;
				int y = 0;
				character->GetParameterValue(VAR_CURXPOS, x);
				character->GetParameterValue(VAR_CURYPOS, y);
				if (abs(in_xPos - x) <= NEAR_RANGE && abs(in_yPos - y) <= NEAR_RANGE
					&& !static_cast<CNPC*>(character)->m_isDynamic)
					return true;
			}
		}
	}
	return false;
}

// OFFSET: 0x004A3595
// FUNCTION: fn_04443
void StoreAssistant::ReqOpenVending(CPC* in_pPC, const short in_xPos, const short in_yPos, std::string in_StoreName,
	const std::vector<STORE_ASSISTANT_OFFER>& in_List)
{
	const int result = in_pPC->m_pcitemInventoryMgr.OpenAssistantVending(in_xPos, in_yPos, in_StoreName, in_List);
	if (result == RESULT_OK || result == RESULT_ERROR)
	{
		in_pPC->m_InstantVar((CInstantVar::enumVAR)IVAR_ASSISTANT_VENDING_COUNT, static_cast<__int64>(0));
		in_pPC->m_InstantVar((CInstantVar::enumVAR)IVAR_ASSISTANT_EXPIRY, static_cast<__int64>(0));
		in_pPC->m_fvarb_MoveBlock.Reset(SKID_ALL_ASSISTANT_VENDING);
		--in_pPC->m_lockCounter;
		if (result == RESULT_OK)
			return;
	}
	{
		PACKET_ZC_ASSISTANT_RESULT packet;
		packet.PacketType = 0xa81;
		packet.skill = RESULT_SKILL_VENDING;
		packet.result = static_cast<unsigned char>(result);
		in_pPC->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
	}
}

// OFFSET: 0x004A34D4
// FUNCTION: fn_04442
void StoreAssistant::ReqOpenBuying(CPC* in_pPC, const short in_xPos, const short in_yPos, std::string in_StoreName,
	const __int64 in_Zeny, const std::vector<STORE_ASSISTANT_WANTED>& in_List)
{
	const int result = in_pPC->m_pcitemInventoryMgr.OpenAssistantBuying(in_xPos, in_yPos, in_StoreName, in_Zeny, in_List);
	if (result == RESULT_OK || result == RESULT_ERROR)
	{
		in_pPC->m_InstantVar((CInstantVar::enumVAR)IVAR_ASSISTANT_BUYING_COUNT, static_cast<__int64>(0));
		in_pPC->m_InstantVar((CInstantVar::enumVAR)IVAR_ASSISTANT_EXPIRY, static_cast<__int64>(0));
		in_pPC->m_fvarb_MoveBlock.Reset(SKID_ALL_ASSISTANT_BUYING);
		--in_pPC->m_lockCounter;
		if (result == RESULT_OK)
			return;
	}
	{
		PACKET_ZC_ASSISTANT_RESULT packet;
		packet.PacketType = 0xa81;
		packet.skill = RESULT_SKILL_BUYING;
		packet.result = static_cast<unsigned char>(result);
		in_pPC->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
	}
}
