#include "AegisChanges.h"
#include "ExpParameter.h"
#include "stdafx.h"
#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include "Item.h"
#include "CharacterMgr.h"
#include "PC.h"
#include "ITEM_INFO.h"
#include "ITP.h"
#include "MapRes.h"
#include "SectionMgr.h"
#include "ZoneEnums.h"
#include "ZoneProcessStuff.h"
#include "Actor.h"
#include "NPC.h"

int g_extensionDropTime;

#pragma pack(push, 1)
struct AegisItemNotify  // PACKET_ZC_ITEM_ENTRY (0x84b)
{
	short PacketType;
	unsigned long ITAID;
	unsigned short ITID;
	unsigned short type;
	unsigned char IsIdentified;
	short xPos;
	short yPos;
	unsigned char subX;
	unsigned char subY;
	short count;
};
struct PACKET_ZC_ITEM_ENTRY7  // 0x9d: an item that lies there already
{
	short PacketType;
	unsigned long ITAID;
	unsigned long ITID;
	unsigned char IsIdentified;
	short xPos;
	short yPos;
	short count;
	unsigned char subX;
	unsigned char subY;
};
struct PACKET_ZC_ITEM_FALL_ENTRY7  // 0x9e: an item that falls
{
	short PacketType;
	unsigned long ITAID;
	unsigned long ITID;
	unsigned char IsIdentified;
	short xPos;
	short yPos;
	unsigned char subX;
	unsigned char subY;
	short count;
};
struct AegisItemDisappear  // PACKET_ZC_ITEM_DISAPPEAR (0xa1)
{
	short PacketType;
	unsigned long ITAID;
};
#pragma pack(pop)


// OFFSET: 0x00568EFB
// FUNCTION: fn_07487
CItem::CItem()
{
	m_type = 2;
	m_mapRes = NULL;
}

// OFFSET: 0x00568F59
// FUNCTION: fn_07488
CItem::~CItem()
{
}

// OFFSET: 0x0056909B
// FUNCTION: fn_07493
unsigned long CItem::GetAccountID() { return m_AID; }
// OFFSET: 0x005690A2
// FUNCTION: fn_07494
ITEMID CItem::GetITID() { return m_itemInfo.ITID; }
// OFFSET: 0x00569634
// FUNCTION: fn_07503
void CItem::SetAccountID(unsigned long AID) { m_AID = AID; }

// OFFSET: 0x0056919C
// FUNCTION: fn_07496
void CItem::Init(CITP* itp, ITEM_INFO* itemInfo)
{
	CCharacter::Init();
	m_mapRes = itemInfo->mapRes;
	m_itemInfo.MoveReqLastTime = timeGetTime();
	m_itemInfo.state = 3;
	m_itemInfo.xPos = itemInfo->xPos;
	m_itemInfo.yPos = itemInfo->yPos;
	m_itemInfo.subX = (unsigned char)((GetServerRandom(0, 20000) % 4 + 1) * 3);
	m_itemInfo.subY = (unsigned char)((GetServerRandom(0, 20000) % 4 + 1) * 3);
	m_itemInfo.ITID = itp->m_ITID;
	m_itemInfo.type = (unsigned short)itp->GetType();
	m_itemInfo.IsIdentified = itemInfo->IsIdentified;
	m_itemInfo.unique_identity_numberV2 = itemInfo->unique_identity_numberV2;
	m_itemInfo.hire_expire_date = itemInfo->hire_expire_date;
	m_itemInfo.IsDamaged = itemInfo->IsDamaged;
	m_itemInfo.RefiningLevel = itemInfo->RefiningLevel;
	memcpy_s(m_itemInfo.slot.info, sizeof(m_itemInfo.slot.info), &itemInfo->slot, sizeof(m_itemInfo.slot.info));
	m_pickableType = 0;
	m_pickablePARTYID = 0;
	m_itemInfo.count = itemInfo->count;
	m_itemInfo.mapRes = m_mapRes;
	memcpy_s(m_itemInfo.name, 24, itp->m_name, 24);
	memcpy_s(m_itemInfo.DropMonsterName, 24, itemInfo->DropMonsterName, 24);
	m_itemInfo.hasOption = itemInfo->hasOption;
	*(ITEM_RANDOM_OPTIONS*)m_itemInfo.option = *(const ITEM_RANDOM_OPTIONS*)itemInfo->option;
	m_neighborCache.Init();
	m_pickupList.erase(m_pickupList.begin(), m_pickupList.end());

	NEIGHBORHOOD_SECTION result = { NULL, NULL, NULL, NULL };
	m_mapRes->m_sectionMgr.GetNeighborhoodSections(m_itemInfo.xPos, m_itemInfo.yPos, 18, &result);
	for (int i = 0; i < 4; ++i)
	{
		if (result.section[i] != NULL)
			UpdateItem(result.section[i]);
	}

	if (m_itemInfo.state == 3)
		m_itemInfo.state = 1;
	m_itemInfo.dropMonsterJob = itemInfo->dropMonsterJob;
}

// OFFSET: 0x00569070
// FUNCTION: fn_07492
void CItem::CheckStateChange()
{
	if (m_pickableType == 1 && m_pickupTime + m_itemInfo.MoveReqLastTime < timeGetTime())
		m_pickableType = 0;
}

// OFFSET: 0x00569611
// FUNCTION: fn_07502
int CItem::OnProcess()
{
	CheckStateChange();
	if (m_itemInfo.MoveReqLastTime + 60000 < timeGetTime())
		return 0;

	return -1;
}

// OFFSET: 0x00569644
// FUNCTION: fn_07504
void CItem::UpdateItem(std::vector<CCharacter*>* section)
{
	if (section == NULL)
		return;
	for (std::vector<CCharacter*>::iterator iter = section->begin(); iter != section->end(); ++iter)
	{
		CCharacter* ch = *iter;
		if (ch == NULL)
			continue;
		if (ch->GetType() != PC_TYPE)
			continue;
		if (!((CPC*)ch)->IsSendable())
			continue;

		if (IsMyArea(ch, 18))
			NotifyUpdateInfo((CPC*)ch);
	}
}

// OFFSET: 0x00569389
// FUNCTION: fn_07497
int CItem::IsMyArea(CCharacter* ch, int range)
{
	int mapA;
	int mapB;
	int x;
	int y;
	GetParameterValue(VAR_MAPID, mapA);
	ch->GetParameterValue(VAR_MAPID, mapB);
	if (ch->GetType() != PC_TYPE)
		return 0;

	if (!ch->GetParameterValue(VAR_CURXPOS, x))
		return 0;

	if (!ch->GetParameterValue(VAR_CURYPOS, y))
		return 0;

	return abs(m_itemInfo.xPos - x) <= range && abs(m_itemInfo.yPos - y) <= range && mapA == mapB;
}

// OFFSET: 0x00569493
// FUNCTION: fn_07499
void CItem::NotifyUpdateInfo(CPC* pc)
{
	int r = m_neighborCache.GetUpdateInfo(this, pc);
	// 0x569493
	switch (r)
	{
	case 1:
	{
		PACKET_ZC_ITEM_ENTRY7 packet;
		packet.PacketType = HEADER_ZC_ITEM_ENTRY;
		packet.ITAID = m_AID;
		packet.IsIdentified = m_itemInfo.IsIdentified;
		packet.xPos = (short)m_itemInfo.xPos;
		packet.yPos = (short)m_itemInfo.yPos;
		packet.subX = m_itemInfo.subX;
		packet.subY = m_itemInfo.subY;
		packet.count = m_itemInfo.count;
		packet.ITID = m_itemInfo.ITID;
		pc->Send(sizeof(packet), (char*)&packet);
		break;
	}
	case 3:
	{
		PACKET_ZC_ITEM_FALL_ENTRY7 packet;
		packet.PacketType = HEADER_ZC_ITEM_FALL_ENTRY;
		packet.ITAID = m_AID;
		packet.IsIdentified = m_itemInfo.IsIdentified;
		packet.xPos = (short)m_itemInfo.xPos;
		packet.yPos = (short)m_itemInfo.yPos;
		packet.subX = m_itemInfo.subX;
		packet.subY = m_itemInfo.subY;
		packet.count = m_itemInfo.count;
		packet.ITID = m_itemInfo.ITID;
		pc->Send(sizeof(packet), (char*)&packet);
		break;
	}
	case 4:
	{
		AegisItemDisappear packet;
		packet.PacketType = HEADER_ZC_ITEM_DISAPPEAR;
		packet.ITAID = m_AID;
		pc->Send(sizeof(packet), (char*)&packet);
		break;
	}
	}
}

// OFFSET: 0x005695AC
// FUNCTION: fn_07500
void CItem::OnDisappear()
{
	AegisItemDisappear packet;
	packet.PacketType = HEADER_ZC_ITEM_DISAPPEAR;
	packet.ITAID = m_AID;
	MultiCast((char*)&packet, sizeof(packet));
}

// OFFSET: 0x005695D2
// FUNCTION: fn_07501
int CItem::OnMsg(CCharacter* sender, CCharacter* receiver, unsigned long msgID, int par1, int par2, int par3 , MSGpar::CVar par4)
{
	switch (msgID)
	{
	case CM_PICKUP:
		break;
	case CM_THROW:
		break;
	case CM_INIT_CACHEINFO_THEPC:
		InitThePCCacheInfo(par1);
		break;
	default:
		CCharacter::OnMsg(sender, receiver, msgID, par1, par2, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005690A9
// FUNCTION: fn_07495
int CItem::GetParameterValue(unsigned short id, int& value)
{
	int v;
	switch (id)
	{
	case VAR_CURXPOS: v = m_itemInfo.xPos; break;
	case VAR_CURYPOS: v = m_itemInfo.yPos; break;
	case VAR_MAPID: v = m_mapRes->m_mapID; break;
	case VAR_ITEM_COUNT: v = m_itemInfo.count; break;
	case VAR_ITEM_ITID: v = m_itemInfo.ITID; break;
	case VAR_ITEM_SLOT1: v = m_itemInfo.slot.info[0]; break;
	case VAR_ITEM_SLOT2: v = m_itemInfo.slot.info[1]; break;
	case VAR_ITEM_SLOT3: v = m_itemInfo.slot.info[2]; break;
	case VAR_ITEM_SLOT4: v = m_itemInfo.slot.info[3]; break;
	case VAR_STATE: v = m_itemInfo.state; break;
	case VAR_MOVEREQTIME: v = (int)m_itemInfo.MoveReqLastTime; break;
	case VAR_IDENTIFYNUMBER: v = (int)m_itemInfo.unique_identity_numberV2; break;
	case VAR_ISDAMAGED: v = m_itemInfo.IsDamaged; break;
	case VAR_ISIDENTIFIED: v = m_itemInfo.IsIdentified; break;
	case VAR_REFININGLEVEL: v = m_itemInfo.RefiningLevel; break;
	default:
		value = 0;
		return 0;
	}
	value = v;
	return 1;
}

// folded into other no-op functions by the base build (the cut has no bodies)
int CItem::UpdateParameterValue(unsigned short id, PARAMVALUE value) { return 0; }
// FOLDED: fn_01347
int CItem::IsTarget(CCharacter* ch, unsigned long flag) { return 0; }

// one body with CSkill's (and CPC's, CNPC's) in the base: vtable slots 0x38 and 0x40
// FOLDED: fn_01359
void CItem::InsertCommand(COMMAND_QUEUE* command)
{
	m_commandQueue.push_back(*command);
}

// FOLDED: fn_01339
void CItem::DisableCommand(unsigned long commandID)
{
	// an original bug: a match doesn't advance, so the loop never ends
	std::list<COMMAND_QUEUE>::iterator it = m_commandQueue.begin();
	while (it != m_commandQueue.end())
	{
		if (it->commandID == commandID)
			it->executionTime = 0;
		else
			++it;
	}
}

// OFFSET: 0x00568FFB
// FUNCTION: fn_07491
void CItem::CheckCommandQueue()
{
	std::list<COMMAND_QUEUE>::iterator it = m_commandQueue.begin();
	while (it != m_commandQueue.end())
	{
		if (it->executionTime == 0)
		{
			std::list<COMMAND_QUEUE>::iterator next = m_commandQueue.erase(it);
			it = next;
		}
		else if (it->executionTime <= timeGetTime())
		{
			if (InstanceCCharacterMgr()->FindCharacter(it->sender, 0) != NULL)
			{
				std::list<COMMAND_QUEUE>::iterator next = m_commandQueue.erase(it);
				it = next;
			}
			else
			{
				std::list<COMMAND_QUEUE>::iterator next = m_commandQueue.erase(it);
				it = next;
			}
		}
		else
		{
			++it;
		}
	}
}

// OFFSET: 0x0042A07D
// FUNCTION: fn_01358
void CItem::InitThePCCacheInfo(int id) { m_neighborCache.InitThePCCacheInfo(id); }

// OFFSET: 0x00568FD5
// FUNCTION: fn_07490
void CItem::AddPickupablePC(unsigned long AID, unsigned long time)
{
	PICKUPABLE_PCLIST entry;
	entry.AID = AID;
	entry.time = (unsigned short)time;
	m_pickupList.push_back(entry);
}

#define EXTENSION_DROP_TIME g_extensionDropTime

// OFFSET: 0x0056941C
// FUNCTION: fn_07498
int CItem::IsPickUpable(unsigned long AID)
{
	if (m_pickableType == 0)
	{
		unsigned long elapsed = timeGetTime() - m_itemInfo.MoveReqLastTime;
		if (m_pickupList.size() == 0)
		{
			return 1;
		}

		if (elapsed > m_pickupTime + EXTENSION_DROP_TIME)
		{
			return 1;
		}

		for (std::vector<PICKUPABLE_PCLIST>::iterator it = m_pickupList.begin(); it != m_pickupList.end(); ++it)
		{
			if (it->AID == AID && elapsed > (unsigned long)(it->time + EXTENSION_DROP_TIME))
			{
				return 1;
			}
		}
	}

	return 0;
}

// folded in the base build, bytes read from its twin
// FOLDED: fn_01349
__declspec(noinline) void CActor::ApplyExtraDEF(int&, CCharacter*)
{
}

// FOLDED: fn_01349
__declspec(noinline) void CActor::NotifyStatusAmount(unsigned short, int)
{
}

// FOLDED: fn_01349
__declspec(noinline) void CActor::SetSkillSinglePostDelay(unsigned short, unsigned long)
{
}

// FOLDED: fn_00632
__declspec(noinline) void CNPC::NotifyParameter(unsigned short, PARAMVALUE)
{
}

// folded in the base build with ESTATE::Process (its twin's bytes: ret 8)
// FOLDED: fn_01349
__declspec(noinline) void CActor::ResetEffective(int, int)
{
}

