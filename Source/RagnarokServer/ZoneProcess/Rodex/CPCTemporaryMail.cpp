// The item lists of a player's mails (ASB7, see the header).
#include "PC.h"
#include "CPCTemporaryMail.h"

#include "ITP.h"
#include "ITPMgr.h"
#include "IVItItem.h"
#include "ItemLog.h"
#include "PCItemInventoryMgr.h"
#include "CImitationInventory.h"

extern CItemLog g_itemLog;  // ItemLog.cpp

// INLINED
static inline CPC* GetItemOwner(const CPCItemInventoryMgr* in_pMgr)
{
	return in_pMgr->m_owner;
}

// OFFSET: 0x0043713B
// FUNCTION: fn_01712
int CPCTemporaryWriteMail::GetSize() const
{
	return m_items.size();
}

// FOLDED: fn_01715
void CPCTemporaryWriteMail::AddWeight(const int in_weight)
{
	m_weight += in_weight;
}

// OFFSET: 0x00437110
// FUNCTION: fn_01711
int CPCTemporaryWriteMail::GetCount(const unsigned short in_index) const
{
	std::map<unsigned short, unsigned short>::const_iterator iter = m_items.find(in_index);
	return iter != m_items.end() ? iter->second : 0;
}

// OFFSET: 0x00436F6B
// FUNCTION: fn_01709
void CPCTemporaryWriteMail::Add(const unsigned short in_index, const unsigned short in_count)
{
	std::map<unsigned short, unsigned short>::iterator iter = m_items.find(in_index);
	if (iter != m_items.end())
		iter->second += in_count;
	else
		m_items[in_index] = in_count;
}

// OFFSET: 0x004371AE
// FUNCTION: fn_01716
bool CPCTemporaryWriteMail::Remove(const unsigned short in_index, const unsigned short in_count)
{
	const unsigned short key = in_index;
	std::map<unsigned short, unsigned short>::iterator iter = m_items.find(key);
	if (iter != m_items.end())
	{
		iter->second -= in_count;
		if (0 >= iter->second)
			m_items.erase(iter);
		return true;
	}
	return false;
}

// OFFSET: 0x00437154
// FUNCTION: fn_01714
bool CPCTemporaryWriteMail::IsValid() const
{
	for (std::map<unsigned short, unsigned short>::const_iterator iter = m_items.begin(); iter != m_items.end(); ++iter)
	{
		IVItItem* item = m_owner->SearchItem(0, (short)iter->first);
		if (item == NULL || item->m_count < iter->second)
			return false;
	}
	return true;
}

// OFFSET: 0x00436FB3
// FUNCTION: fn_01710
std::vector<CARItemPtr> CPCTemporaryWriteMail::Take()
{
	std::vector<CARItemPtr> items;
	for (std::map<unsigned short, unsigned short>::const_iterator iter = m_items.begin(); iter != m_items.end(); ++iter)
	{
		CARItemPtr item = m_owner->Remove(0, (short)iter->first, (short)iter->second);
		if (item.get() == NULL)
			continue;
		CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
		CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
		if (itemLogDB != NULL && itemLogDB->SetItemLog(ITEMLOG_MAIL_SEND, GetItemOwner(m_owner), NULL, item, 0, item->GetCount(),
			0, 0, "", 0))
			CAdvancedDBLogMgr::GetObj()->Request(logWork);
		items.push_back(item);
	}
	return items;
}

// OFFSET: 0x0043713F
// FUNCTION: fn_01713
void CPCTemporaryWriteMail::Init()
{
	m_owner = NULL;
	m_items.clear();
	m_weight = 0;
}

// FOLDED: fn_01718
void CPCTemporaryWriteMail::SetOwner(CPCItemInventoryMgr* in_owner)
{
	m_owner = in_owner;
}

// OFFSET: 0x004371FA
// FUNCTION: fn_01717
void CPCTemporaryWriteMail::Clear()
{
	m_items.clear();
	m_weight = 0;
}

// FOLDED: fn_01694
void CPCTemporaryReadMail::Reset()
{
	CPCItemInventory::Clear();
}

// OFFSET: 0x0043679B
// FUNCTION: fn_01696
CPCTemporaryReadMail::~CPCTemporaryReadMail()
{
	CPCTemporaryReadMail::Reset();
}

// OFFSET: 0x00436931
// FUNCTION: fn_01699
CPCTemporaryReadMail::enumCHECK CPCTemporaryReadMail::Check() const
{
	std::vector<CImitationInventory::lcItem> items;
	for (std::vector<CARItemPtr>::const_iterator iter = m_itemData.begin(); iter != m_itemData.end(); ++iter)
	{
		IVItItem* const item = iter->get();
		if (item == NULL)
			return CHECK_ARROW;
		const int ITID = item->m_ID;
		CITP* const itp = g_itpMgr.GetITP(ITID);
		if (itp != NULL && (TYPE_ARROW == itp->GetType() || TYPE_AMMO == itp->GetType()
			|| TYPE_THROWWEAPON == itp->GetType() || TYPE_CANNONBALL == itp->GetType()))
		{
			IVItItem* const arrow = m_owner->GetEquipedArrow();
			if (arrow != NULL && ITID == arrow->m_ID)
			{
				if (m_owner->m_owner != NULL)
					m_owner->m_owner->SendZCMsg(0xaee);
				items.clear();
				return CHECK_ARROW;
			}
		}
		const CImitationInventory::lcItem entry = { item->m_ID, item->GetCount(), item->m_unique_identity_number,
			item->m_hire_expire_date, item->GetMakerGID() };
		items.push_back(entry);
	}
	CPC* const pc = m_owner->m_owner;
	const int maxCount = pc->m_pcitemInventoryMgr.m_BodyItemExtendSize + 100;
	if (CImitationInventory(*m_owner, pc->GetBodyMaxItemWeight(), maxCount, items).GetResult() != CImitationInventory::RESULT_OK)
		return CHECK_FULL;
	return CHECK_OK;
}

// OFFSET: 0x0043680E
// FUNCTION: fn_01698
void CPCTemporaryReadMail::MoveToBody(const __int64 in_mailID)
{
	for (std::vector<CARItemPtr>::const_iterator iter = m_itemData.begin(); iter != m_itemData.end(); ++iter)
	{
		if (m_owner->Add(*iter, 0, 0, 1, 0) != NULL)
			AEGIS_ADDITEMLOG(ITEMLOG_MAIL_RECEIVE, GetItemOwner(m_owner), NULL, *iter, 0, (*iter)->GetCount(), in_mailID, "", 0);
	}
	CPCItemInventory::Clear();
}
