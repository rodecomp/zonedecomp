// CSpecialItemMgr: the special items' effects (itemdata special script), asked by the item events of a character.
// Base build: specialitemmgr.obj. g_itemHandlerPool (the pool of CItemScriptEventHandler, 500 of them) and the
// globals of the last item sent (w_*) are this unit's, the card item and the index are read by the handlers.
#include "AegisChanges.h"
#include "GameNames.h"
#include "stdafx.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "specialitemmgr.h"
#include "specialitemscanner.h"
#include "ItemScriptEventHandler.h"
#include "ScriptEventMgr.h"
#include "ScriptFileName.h"
#include "CharacterMgr.h"
#include "PC.h"
#include "ITPMgr.h"
#include "ITP.h"
#include "ITZMsg.h"
#include "StlWipe.h"
#include "NCriticalErrorLog.h"
#include "ZoneEnums.h"
#include "AegisBuilds.h"
CSpecialItemMgr g_specialItmMgr;
CMemoryMgr<CItemScriptEventHandler> g_itemHandlerPool;

int w_cardItem = 0;
int w_index = 0;
unsigned long w_prevID = 0;
unsigned long w_prevItem = 0;

namespace
{
	// OFFSET: 0x0072537C
	// FUNCTION: fn_20313
	bool IsIgnoreCombiItem(ITEMID itemID, unsigned long location)
	{
		switch (itemID)
		{
		case 0x3319:
		case 0x3324:
			if (location == LOCATION_LARM)
				return true;
		}
		return false;
	}
}
#include "ScriptFunc.h"


// OFFSET: 0x00724D2B
// FUNCTION: fn_20300
CSpecialItemMgr::CSpecialItemMgr()
{
}

// OFFSET: 0x00724E11
// FUNCTION: fn_20303
CSpecialItemMgr::~CSpecialItemMgr()
{
	stlwipe_second(m_items);
}

// OFFSET: 0x00725310
// FUNCTION: fn_20312
bool CSpecialItemMgr::Init()
{
	g_itemHandlerPool.Init(500);
	if (!m_binBuf.Load(GetScriptFileName(SCRIPT_FILE_ITEM_BIN)))
		return false;
	CSpecialItemScanner scanner(this, &m_binBuf);
	return scanner.Run();
}

// OFFSET: 0x0072539C
// FUNCTION: fn_20314
bool CSpecialItemMgr::Run(int itemID, int unused, int type, int aid, unsigned int identity)
{
	CSpecialItem* item;
	if (!GetItem(itemID, item))
		return true;

	SpecialItemEvent* event;
	if (!item->GetEvent(type, event))
		return false;

	m_count = 0;
	memset(m_funcs, 0, sizeof(m_funcs));
	for (int i = 0; i < 10; ++i)
	{
		for (int j = 0; j < 10; ++j)
			m_params[i][j] = 0;
	}

	CITP* itp = g_itpMgr.GetITP((ITEMID)itemID);
	if (itp != NULL && itp->m_isUseEvent == true)
		return AddEvent(aid, itemID, event->beginPos);
	return RunEvent(aid, itemID, event->beginPos, identity);
}

// OFFSET: 0x00724F2C
// FUNCTION: fn_20307
bool CSpecialItemMgr::AddEvent(int charId, int itemID, int beginPos)
{
	CItemScriptEventHandler* handler = g_itemHandlerPool.Alloc();
	if (handler == NULL)
		return false;

	handler->Set(this, m_result, charId, itemID, 0);
	if (!handler->Run(&m_binBuf, beginPos))
	{
		g_itemHandlerPool.Free(handler);
		return false;
	}

	g_scriptEventMgr.AddEvent(handler);
	return true;
}

// OFFSET: 0x00725430
// FUNCTION: fn_20315
bool CSpecialItemMgr::RunEvent(int charId, int itemID, int beginPos, unsigned int identity)
{
	CItemScriptEventHandler handler;
	handler.Set(this, m_result, charId, itemID, identity);
	if (!handler.Run(&m_binBuf, beginPos))
		return false;
	handler.Proc(true);
	return true;
}

int w_cardSlot = 0;  // 0x97f9d0, read by the script values of items (0x6b8f12, 0x6ba67e)
// FOLDED: fn_00181
CSendSpecialItemInfoMsg::CSendSpecialItemInfoMsg()
{
}

// FOLDED: fn_00591
CSendSpecialItemInfoMsg::~CSendSpecialItemInfoMsg()
{
}

// OFFSET: 0x007254A8
// FUNCTION: fn_20316
void CSpecialItemMgr::SendMsg(unsigned long in_ITID, unsigned long in_Msg, unsigned long in_AID, short in_Par, int in_Slot)
{
	CSendSpecialItemInfoMsg send;
	CReceiveSpecialItemInfoMsg receive;
	CITZMsg msg;
	send.m_aid = in_AID;
	send.m_itemID = in_ITID;
	send.m_type = in_Msg;

	if (in_ITID < 2000000000 && (in_Msg == 2 || in_Msg == 4 || in_Msg == 0x13 || in_Msg == 0x14))  // 0x7254e3
	{
		CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_AID, 0);
		if (!IsIgnoreCombiItem((ITEMID)in_ITID, pc->m_pcitemInventoryMgr.GetEquipLocationbyIndex(in_Par)))
			CCharacterMgr::GetObj()->SendMsg(NULL, in_AID, CM_MOVED_SPITEM, in_Msg, in_ITID, 0, MSGpar::CVar());
	}

	// the item that holds the card comes from the index, no longer from the message before (0x655a9c)
	w_cardItem = 0;
	w_cardSlot = 0;
	w_index = in_Par;
	CITP* itp = g_itpMgr.GetITP((ITEMID)in_ITID);
	if (itp != NULL && itp->GetType() == TYPE_CARD)
	{
		CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_AID, 0);
		w_cardItem = pc->m_pcitemInventoryMgr.GetEquipITIDbyIndex(in_Par);
		w_cardSlot = in_Slot;
	}

	if (GetItemSpecialStatus(&send, &receive, (in_ITID & 0xffffff) + 0x1000000))
	{
		msg.m_ITID = in_ITID;
		for (int i = 0; i < 10; ++i)
		{
			if (m_funcs[i] > 0)
			{
				msg.m_command = m_funcs[i];
				msg.m_pad0 = m_params[i][0];
				msg.m_statusID = m_params[i][1];
				msg.m_amount = m_params[i][2];
				msg.m_pad3 = m_params[i][3];
				CCharacterMgr::GetObj()->SendCommand(in_AID, &msg);
			}
		}
	}
}

// OFFSET: 0x007251C8
// FUNCTION: fn_20310
bool CSpecialItemMgr::GetItemSpecialStatus(CSendSpecialItemInfoMsg* send, CReceiveSpecialItemInfoMsg* receive,
	unsigned int identity)
{
	m_itemID = send->m_itemID;
	m_type = send->m_type;
	m_count = 0;
	Run(m_itemID, 0, m_type, send->m_aid, identity);
	if (m_count > 0)
		return true;
	return false;
}

// OFFSET: 0x00725191
// FUNCTION: fn_20309
bool CSpecialItemMgr::GetItem(int itemID, CSpecialItem*& item)
{
	std::map<int, CSpecialItem*>::iterator iter = m_items.find(itemID);
	if (iter == m_items.end())
		return false;

	item = iter->second;
	return true;
}

// OFFSET: 0x00724F8D
// FUNCTION: fn_20308
CSpecialItem* CSpecialItemMgr::CreateItem(int itemID)
{
	std::map<int, CSpecialItem*>::iterator iter;
	iter = m_items.find(itemID);
	if (iter != m_items.end())
	{
		char log[260] = {0};
		std::string itemName;
		if (itemID < 2000000000)
			itemName = g_itpMgr.GetItemName((ITEMID)itemID) ? g_itpMgr.GetItemName((ITEMID)itemID) : "UNKNOWN";
		else
			itemName = g_itpMgr.GetCombiItemName((ITEMID)itemID);
		_snprintf_s(log, sizeof(log), _TRUNCATE, "[special.sc] duplicate, %s (%d)", itemName.c_str(), itemID);
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\itemserver\\specialitemmgr.cpp", 435, "%s", log);

		char text[520] = {0};
		_snprintf_s(text, sizeof(text), _TRUNCATE, "found duplicate special.sc continue ?\n%s", log);
		if (MessageBoxA(NULL, text, "special.sc error", MB_YESNO) != IDYES)
			ExitProcess(1);

		delete iter->second;
		m_items.erase(iter);
	}

	CSpecialItem* item = new(std::nothrow) CSpecialItem;
	m_items[itemID] = item;
	return item;
}

