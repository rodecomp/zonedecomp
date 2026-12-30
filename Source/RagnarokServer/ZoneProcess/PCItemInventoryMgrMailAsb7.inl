// CPCItemInventoryMgr's part of the mail system RODEX (ASB7; PCItemInventoryMgr.cpp includes this).

// 0x4ff642: a mail's items, as the database has them, into m_readMail. A binary with a mistake breaks the connection.
// OFFSET: 0x004FF642
// FUNCTION: fn_05664
bool CPCItemInventoryMgr::LoadMailItem(int in_Length, const unsigned char* in_pData)
{
	if (in_Length > 2)
	{
		Request request;
		request.par1 = (int)in_pData;
		request.par2 = in_Length;
		request.SetID(0x16);
		if (Parse(&request, false, false, false) != PASERRET::ERROR_NONE)
		{
			m_owner->m_isValid = 0;
			m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x79e, 4, timeGetTime());
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x79f, "Load mail Item");
			return false;
		}
	}
	return true;
}

// OFFSET: 0x004F43A5
// FUNCTION: fn_05546
void CPCItemInventoryMgr::ResetReadMail()
{
	m_readMail.Reset();
}

// OFFSET: 0x004F5D80
// FUNCTION: fn_05592
CPCTemporaryReadMail::enumCHECK CPCItemInventoryMgr::CheckReadMail() const
{
	return m_readMail.Check();
}

// OFFSET: 0x004F2C39
// FUNCTION: fn_05519
void CPCItemInventoryMgr::MoveReadMailToBody(const __int64 in_mailID)
{
	m_readMail.MoveToBody(in_mailID);
	RefreshItemWeight();
}

// OFFSET: 0x004F2C5C
// FUNCTION: fn_05520
int CPCItemInventoryMgr::AddWriteMail(const unsigned short in_index, const unsigned short in_count, const short in_has,
	const int in_weight)
{
	if (m_writeMail.GetWeight() + in_weight > CPCTemporaryWriteMail::MAX_WEIGHT)
		return CPCTemporaryWriteMail::ADD_WEIGHT;
	if ((unsigned short)in_has < m_writeMail.GetCount(in_index) + in_count)
		return CPCTemporaryWriteMail::ADD_COUNT;
	m_writeMail.AddWeight(in_weight);
	m_writeMail.Add(in_index, in_count);
	return CPCTemporaryWriteMail::ADD_OK;
}

// OFFSET: 0x005019BD
// FUNCTION: fn_05681
bool CPCItemInventoryMgr::RemoveWriteMail(const unsigned short in_index, const unsigned short in_count, const int in_weight)
{
	if (!m_writeMail.Remove(in_index, in_count))
		return false;
	m_writeMail.AddWeight(-in_weight);
	return true;
}

// OFFSET: 0x004F2CB8
// FUNCTION: fn_05521
std::vector<CARItemPtr> CPCItemInventoryMgr::TakeWriteMail()
{
	return m_writeMail.Take();
}

bool CPCItemInventoryMgr::IsValidWriteMail() const
{
	return m_writeMail.IsValid();
}

// OFFSET: 0x004F3008
// FUNCTION: fn_05527
void CPCItemInventoryMgr::ClearWriteMail()
{
	m_writeMail.Clear();
}

// OFFSET: 0x004F3A3F
// FUNCTION: fn_05535
void CPCItemInventoryMgr::OnWriteMailSent()
{
	m_writeMail.Clear();
	RefreshItemWeight();
}

// 0x4f2737: cash point items one by one, each with a number of its own
// OFFSET: 0x004F2737
// FUNCTION: fn_05517
void CPCItemInventoryMgr::AddCashPointItems(const ITEMID in_ITID, const int in_count, const char* in_senderName,
	const int in_logType)
{
	if (g_itpMgr.GetITP(in_ITID) == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x35dd, "BuyCashPointItem => itp = NULL AID(%d)",
			m_owner->GetAccountID());
		return;
	}
	for (int i = 0; i < in_count; ++i)
	{
		CARItemPtr item = CRecycleARItemMgr::GetObj()->AllocInventoryItem(in_ITID, 1);
		if (item == NULL)
			return;
		item->SetUniqueIdentityNumV2(CUIDGenerator::GetObj()->Get());
		item->m_isIdentified = true;
		IVItItem* added = Add(item, 0, 0, 1, 0);
		if (added == NULL)
			return;
		CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
		CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
		if (itemLogDB != NULL)
		{
			if (itemLogDB->SetItemLog(in_logType, m_owner, NULL, added, 0, added->GetCount(), in_senderName, 0, "", 0))
				CAdvancedDBLogMgr::GetObj()->Request(logWork);
		}
	}
	RefreshItemWeight();
}
