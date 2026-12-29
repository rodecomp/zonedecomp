// CPCItemInventoryMgr's part of the refining window (packet 0xaa3). ASB7 only; included by PCItemInventoryMgr.cpp. Read
// from the ASB7 exe; names ours. CRefiningUIMgr has the materials and percents.
#include "Achievement/CAchievementMgr.h"
#include "MakerRankMgr.h"
#include "Refining/CRefiningMgr.h"
#include "TimeEventNotify.h"

// ASB7 0x4fb415: refines the item with this material; the blessing (6635) saves the item of a failure
// OFFSET: 0x004FB415
// FUNCTION: fn_05646
void CPCItemInventoryMgr::RefineItem(const unsigned short in_index, const int in_materialITID, const bool in_isUseBlessing)
{
	enum { BLACKSMITH_BLESSING = 6635, MAX_REFINING_LEVEL = 20, JOB_BLACKSMITH = 10, BROADCAST_DELAY = 2000 };
	enum { RESULT_SUCCESS = 0, RESULT_BROKEN = 1, RESULT_LEVEL_DOWN = 2, RESULT_BLESSED = 3 };
#pragma pack(push, 1)
	struct
	{
		short PacketType;
		short result;
		short index;
		short refiningLevel;
	} packet;
#pragma pack(pop)

	IVItItem* const item = SearchItem(0, in_index);
	if (item == NULL || item->GetType() != INVENTORYITEMTYPE_EQUIPITEM)
		return;
	CITP* const itp = g_itpMgr.GetITP(item->m_ID);
	if (itp == NULL || !itp->IsRefinable())
		return;
	IVItItem* const material = SearchItemByID(0, in_materialITID);
	if (material == NULL)
		return;
	const int itemLevel = itp->GetItemLevel();
	const int oldLevel = item->GetRefiningLevel();
	if (oldLevel >= MAX_REFINING_LEVEL)
		return;

	CRefiningUIMgr& refining = CRefiningMgr::GetObj()->GetUIMgr();
	const CRefiningUIMgr::lcRefiningInfo info = refining.GetRefiningInfo(itp->GetLocation(m_owner->m_characterInfo.job),
		(unsigned char)itemLevel, (unsigned char)oldLevel, in_materialITID);
	// as in the exe: for an item that is no material every member is -1 and it goes on, with that percent and price
	const int percent = m_owner->GetPlusRefinerySuccessPercent() + info.m_Percent;
	if (m_owner->m_characterInfo.money < info.m_Price)
	{
		m_owner->AddErrorCnt("PCItemInventoryMgr.cpp", 0x4b5e, 4, timeGetTime());
		return;
	}
	m_owner->AddMoney(-info.m_Price);
	{
		CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
		CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
		if (itemLogDB != NULL)
		{
			itemLogDB->SetMoneyLog(0x12, m_owner, NULL, info.m_Price, 0, 0, 0);
			CAdvancedDBLogMgr::GetObj()->Request(logWork);
		}
	}

	if (in_isUseBlessing)
	{
		IVItItem* const blessing = SearchItemByID(0, BLACKSMITH_BLESSING);
		if (blessing == NULL)
			return;
		const int need = CRefiningMgr::GetObj()->GetUIMgr().GetBlacksmithBlessingCount(oldLevel, itp->GetLocation(m_owner->m_characterInfo.job));
		if (need == 0 || blessing->GetCount() < need)
			return;
		const unsigned short blessingIndex = blessing->m_index;
		AEGIS_ADDITEMLOG(0x11, m_owner, NULL, blessing, 0, need, 0, "", 0);
		DeleteItem(0, blessingIndex, (short)need);
		m_owner->NotifyDeleteItemFromBody(blessingIndex, (short)need, 0);
	}
	const unsigned short materialIndex = material->m_index;
	AEGIS_ADDITEMLOG(0x11, m_owner, NULL, material, 0, 1, 0, "", 0);
	DeleteItem(0, materialIndex, 1);
	m_owner->NotifyDeleteItemFromBody(materialIndex, 1, 0);

	unsigned char newLevel = (unsigned char)oldLevel;
	packet.PacketType = HEADER_ZC_ACK_ITEMREFINING;
	if (GetServerRandom(0, 20000) % 100 < percent)
	{
		++newLevel;
		m_owner->MulticastEffect(3);
		packet.result = RESULT_SUCCESS;
	}
	else
	{
		if (in_isUseBlessing)
			packet.result = RESULT_BLESSED;
		else if (info.m_DownLevel > 0)
		{
			newLevel = (unsigned char)(oldLevel - info.m_DownLevel);
			packet.result = RESULT_LEVEL_DOWN;
		}
		else
			packet.result = RESULT_BROKEN;
		m_owner->MulticastEffect(2);
	}
	packet.index = item->m_index;
	packet.refiningLevel = newLevel;
	m_owner->Send(sizeof(packet), (char*)&packet);

	const int ITID = item->m_ID;
	if (packet.result == RESULT_BROKEN)
	{
		const __int64 uniqueID = item->m_unique_identity_number;  // the exe reads it after the delete
		const unsigned short index = item->m_index;
		const int isDeleted = DeleteItem(0, index, 1);
		m_owner->NotifyDeleteItemFromBody(index, 1, 2);
		CAdvancedDBLogMgr::GetObj()->SetRefiningLog(m_owner, 0, ITID, isDeleted == 0 ? 1000 : oldLevel, uniqueID, 0);
		UpdateAchievement(m_owner, ACHEVENT_FAIL_REFINING, 1);
	}
	else
	{
		static_cast<IVItEquipItem*>(item)->m_refiningLevel = newLevel;
		refining.SendMaterialList(m_owner, itp->GetLocation(m_owner->m_characterInfo.job), in_index, (unsigned char)itemLevel,
			newLevel);
		{
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CRefiningLogDB"));
			CRefiningLogDB* refiningLogDB = static_cast<CRefiningLogDB*>(logWork.get());
			if (refiningLogDB != NULL)
			{
				refiningLogDB->SetRefiningLog(m_owner, 1, ITID, newLevel, item->m_unique_identity_number, 0);
				CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
		}
		if (packet.result == RESULT_SUCCESS)
		{
			if (CPC::GetCategorySecondJob(m_owner->m_characterInfo.job) == JOB_BLACKSMITH && item->GetRefiningLevel() >= 10
				&& itp->IsWeapon() && itemLevel != 4 && item->GetMakerGID() == m_owner->GetCharacterID())
				(*CMakerRankMgr::GetObj()).UpdateMakerRank(m_owner, 0, itemLevel, m_owner->m_makerRankPoint);
			if (itp->IsWeapon())
				UpdateAchievement(m_owner, ACHEVENT_REFINING_WEAPON, 1, itemLevel, newLevel);
			else if (itp->GetType() == TYPE_ARMOR)
				UpdateAchievement(m_owner, ACHEVENT_REFINING_ARMOR, 1, newLevel);
		}
	}

	const bool isSuccess = packet.result == RESULT_SUCCESS;
	const CRefiningUIMgr::lcBroadcast broadcast = refining.GetBroadcast((unsigned char)oldLevel);
	if (isSuccess ? broadcast.m_bSuccess : broadcast.m_bFail)
		TIME_EVENT_NOTIFY::CTimeEventNotifyMgr::GetObj()->AddEvent(BROADCAST_DELAY, TIME_EVENT_NOTIFY::EVENT_REFINING,
			m_owner->GetAccountID(), ITID, isSuccess, isSuccess ? newLevel : oldLevel);
}
