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
	const unsigned char itemLevel = itp->GetItemLevel();
	const unsigned char oldLevel = item->GetRefiningLevel();
	if (oldLevel >= MAX_REFINING_LEVEL)
		return;

	const CRefiningUIMgr::lcRefiningInfo info = CRefiningMgr::GetObj()->GetUIMgr().GetRefiningInfo(
		itp->GetLocation(m_owner->m_characterInfo.job), itemLevel, oldLevel, in_materialITID);
	// as in the exe: for an item that is no material every member is -1 and it goes on, with that percent and price
	const int percent = m_owner->GetPlusRefinerySuccessPercent() + info.m_Percent;
	const int price = info.m_Price;
	const int downLevel = info.m_DownLevel;
	if (m_owner->m_characterInfo.money < price)
	{
		m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x4b5e, 4, timeGetTime());
		return;
	}
	m_owner->AddMoney(-price);
	{
		CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
		CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
		if (itemLogDB != NULL)
		{
			itemLogDB->SetMoneyLog(0x12, m_owner, NULL, price, 0, 0, 0);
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
	AEGIS_ADDITEMLOG(0x11, m_owner, NULL, material, 0, 1, 0, "", 0);
	const unsigned short materialIndex = material->m_index;
	DeleteItem(0, materialIndex, 1);
	m_owner->NotifyDeleteItemFromBody(materialIndex, 1, 0);

	packet.PacketType = HEADER_ZC_ACK_ITEMREFINING;
	unsigned char newLevel = oldLevel;
	if (GetServerRandom(0, 20000) % 100 >= percent)
	{
		if (in_isUseBlessing)
			packet.result = RESULT_BLESSED;
		else if (downLevel > 0)
		{
			newLevel = oldLevel - downLevel;
			packet.result = RESULT_LEVEL_DOWN;
		}
		else
			packet.result = RESULT_BROKEN;
		m_owner->MulticastEffect(2);
	}
	else
	{
		newLevel = oldLevel + 1;
		m_owner->MulticastEffect(3);
		packet.result = RESULT_SUCCESS;
	}
	packet.index = item->m_index;
	packet.refiningLevel = newLevel;
	m_owner->Send(sizeof(packet), (char*)&packet);

	if (RESULT_BROKEN == packet.result)
	{
		const unsigned short index = item->m_index;
		const int ITID = item->m_ID;
		const int isDeleted = DeleteItem(0, index, 1);
		const __int64 uniqueID = item->m_unique_identity_number;
		m_owner->NotifyDeleteItemFromBody(index, 1, 2);
		CAdvancedDBLogMgr::GetObj()->SetRefiningLog(m_owner, 0, ITID, isDeleted == 0 ? 1000 : oldLevel, uniqueID, 0);
		UpdateAchievement(m_owner, ACHEVENT_FAIL_REFINING, 1);
	}
	else
	{
		static_cast<IVItEquipItem*>(item)->m_refiningLevel = newLevel;
		CRefiningMgr::GetObj()->GetUIMgr().SendMaterialList(m_owner, itp->GetLocation(m_owner->m_characterInfo.job), in_index, itemLevel,
			newLevel);
		CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CRefiningLogDB"));
		CRefiningLogDB* refiningLogDB = static_cast<CRefiningLogDB*>(logWork.get());
		if (refiningLogDB != NULL)
		{
			refiningLogDB->SetRefiningLog(m_owner, 1, item->m_ID, newLevel, item->m_unique_identity_number, 0);
			CAdvancedDBLogMgr::GetObj()->Request(logWork);
		}
		if (RESULT_SUCCESS == packet.result)
		{
			if (CPC::GetCategorySecondJob(m_owner->m_characterInfo.job) == JOB_BLACKSMITH && item->GetRefiningLevel() >= 10
				&& itp->IsWeapon() && itemLevel != 4 && item->GetMakerGID() == m_owner->GetCharacterID())
				(*CMakerRankMgr::GetObj()).UpdateMakerRank(m_owner, 0, itemLevel, m_owner->m_makerRankPoint);
			if (itp->IsWeapon())
				UpdateAchievement(m_owner, ACHEVENT_REFINING_WEAPON, 1, itemLevel, newLevel);
			else if (TYPE_ARMOR == itp->GetType())
				UpdateAchievement(m_owner, ACHEVENT_REFINING_ARMOR, 1, newLevel);
		}
	}

	{
		const CRefiningUIMgr::lcBroadcast broadcast = CRefiningMgr::GetObj()->GetUIMgr().GetBroadcast(oldLevel);
		if ((broadcast.m_bSuccess && RESULT_SUCCESS == packet.result) || (broadcast.m_bFail && RESULT_SUCCESS != packet.result))
		{
			int isSuccess = 0;
			int level = oldLevel;
			if (RESULT_SUCCESS == packet.result)
			{
				isSuccess = 1;
				level = newLevel;
			}
			TIME_EVENT_NOTIFY::CTimeEventNotifyMgr::GetObj()->AddEvent(BROADCAST_DELAY, TIME_EVENT_NOTIFY::EVENT_REFINING,
				m_owner->GetAccountID(), item->m_ID, isSuccess, level);
		}
	}
}
