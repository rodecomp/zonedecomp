// CCashItemShopLogRecord (decompiled from the base build).
#include "stdafx.h"
#include <winsock2.h>
#include "ZoneEnums.h"
#include "CashItemShopLogRecord.h"
#include "PC.h"
#include "NPC.h"
#include "IVItItem.h"
#include "ITP.h"
#include "ITPMgr.h"
#include "ServerInfo.h"
#include <stdio.h>
#include <string.h>


CCashItemShopLogRecord::CCashItemShopLogRecord()
	: m_Action(ACTION_NONE), m_ServerID(0)
{
	AlwaysDestIncNULLstrncpy(m_MapName, "UNKNOWN", sizeof(m_MapName));
	m_AccountID = 0;
	AlwaysDestIncNULLstrncpy(m_AccountName, "UNKNOWN", sizeof(m_AccountName));
	m_CharacterID = 0;
	AlwaysDestIncNULLstrncpy(m_CharacterName, "UNKNOWN", sizeof(m_CharacterName));
	AlwaysDestIncNULLstrncpy(m_AcceptIPaddr, "0.0.0.0", sizeof(m_AcceptIPaddr));
	m_PosX = 0;
	m_PosY = 0;
	m_ItemID = 0;
	AlwaysDestIncNULLstrncpy(m_ItemName, "UNKNOWN", sizeof(m_ItemName));
	m_ItemCount = 0;
	m_ItemSerial = 0;
	memset(&m_ItemSlotInfo, 0, sizeof(m_ItemSlotInfo));
	m_RefingLevel = 0;
	AlwaysDestIncNULLstrncpy(m_NPCName, "UNKNOWN", sizeof(m_NPCName));
	m_ItemCashPrice = 0;
	m_ViewCash = 0;
	m_BeforeCash = 0;
	m_AfterCash = 0;
}

CCashItemShopLogRecord::~CCashItemShopLogRecord()
{
}

void CCashItemShopLogRecord::AlwaysDestIncNULLstrncpy(char* out_pDest, const char* in_pSrc, int in_DestSize)
{
	strncpy(out_pDest, in_pSrc, in_DestSize);
	out_pDest[in_DestSize - 1] = '\0';
}

void CCashItemShopLogRecord::SetPlayerIdentity(CPC* in_cpPlayer)
{
	m_ServerID = g_serverInfo.GetLocalServerID();
	if (in_cpPlayer == NULL)
		return;

	AlwaysDestIncNULLstrncpy(m_MapName, in_cpPlayer->m_characterInfo.mapName, sizeof(m_MapName));
	m_AccountID = in_cpPlayer->m_characterInfo.accountID;
	AlwaysDestIncNULLstrncpy(m_AccountName, in_cpPlayer->m_characterInfo.accountName, sizeof(m_AccountName));
	m_CharacterID = in_cpPlayer->m_characterInfo.characterID;
	AlwaysDestIncNULLstrncpy(m_CharacterName, in_cpPlayer->m_characterInfo.characterName, sizeof(m_CharacterName));
	in_addr addr;
	addr.s_addr = in_cpPlayer->m_ip;
	AlwaysDestIncNULLstrncpy(m_AcceptIPaddr, inet_ntoa(addr), sizeof(m_AcceptIPaddr));
	in_cpPlayer->GetParameterValue(VAR_CURXPOS, m_PosX);
	in_cpPlayer->GetParameterValue(VAR_CURYPOS, m_PosY);
}

void CCashItemShopLogRecord::SetShopIdentity(CNPC* in_cpShopNPC)
{
	if (in_cpShopNPC == NULL)
		return;

	AlwaysDestIncNULLstrncpy(m_NPCName, in_cpShopNPC->m_characterInfo.accountName, sizeof(m_NPCName));
}

void CCashItemShopLogRecord::SetItemIdentity(IVItItem* in_cpItem)
{
	if (in_cpItem == NULL)
		return;

	m_ItemID = in_cpItem->m_ID;
	m_ItemCount = 1;  // 0x61a189
	m_ItemSerial = in_cpItem->m_unique_identity_number;
	m_ItemSlotInfo = in_cpItem->m_slotInfo;
	if (in_cpItem->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
		m_RefingLevel = static_cast<IVItEquipItem*>(in_cpItem)->GetRefiningLevel();

	CITP* itp = g_itpMgr.GetITP(in_cpItem->m_ID);
	if (itp != NULL)
		AlwaysDestIncNULLstrncpy(m_ItemName, itp->m_name, sizeof(m_ItemName));
}

void CCashItemShopLogRecord::SetCashIdentity(int in_ItemCashPrice, int in_ViewCash, int in_BeforeCash, int in_AfterCash)
{
	m_ItemCashPrice = in_ItemCashPrice;
	m_ViewCash = in_ViewCash;
	m_BeforeCash = in_BeforeCash;
	m_AfterCash = in_AfterCash;
}

std::string CCashItemShopLogRecord::GetStringFromat()
{
	char buffer[1024 + 1];
	memset(buffer, 0, sizeof(buffer));
	_snprintf(buffer, 1024,
		"SvrID:%d MapName:%s AID:%d AName:%s CID:%d CName:%s IP:%s X:%d Y:%d ITID:%d ITName:%s ITCnt:%d "
		"ITserial:%I64d ITSlot:%d,%d,%d,%d ITRlv:%d NPCName:%s CashPrice:%d CashView:%d CashBefore:%d CashAfter:%d ",
		m_ServerID, m_MapName, m_AccountID, m_AccountName, m_CharacterID, m_CharacterName, m_AcceptIPaddr, m_PosX,
		m_PosY, m_ItemID, m_ItemName, m_ItemCount, m_ItemSerial, m_ItemSlotInfo.info[0], m_ItemSlotInfo.info[1],
		m_ItemSlotInfo.info[2], m_ItemSlotInfo.info[3], m_RefingLevel, m_NPCName, m_ItemCashPrice, m_ViewCash,
		m_BeforeCash, m_AfterCash);
	return buffer;
}
