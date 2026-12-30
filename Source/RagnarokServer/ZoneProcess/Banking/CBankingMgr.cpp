// The bank (ASB7, see the header).
#include "PC.h"
#include "CBankingMgr.h"

#include "AdvancedDBLog/LogDBWorks.h"
#include "AsyncDBWork/BankingADBWorks.h"
#include "AsyncDBWork/NAsyncDBMgr.h"
#include "CharacterMgr.h"
#include "ObjectRecycleMgr.h"
#include "CMapInfoMgr.h"
#include "N3MessageMgr.h"
#include "ZoneEnums.h"
#include <new>

CBankingMgr* CBankingMgr::m_cpSelf = NULL;

// OFFSET: 0x0041D986
// FUNCTION: fn_00874
CBankingMgr::CBankingMgr()
{
	m_bOK = false;
	N3MessageMgr::GetObj()->Insert(this->GetMyID(), this);
	m_bOK = true;
}

// OFFSET: 0x0041D9FA
// FUNCTION: fn_00875
CBankingMgr::~CBankingMgr()
{
	N3MessageMgr::GetObj()->Remove(this->GetMyID(), this);
}

// OFFSET: 0x0041DABD
// FUNCTION: fn_00879
bool CBankingMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CBankingMgr;
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

void CBankingMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0041DC4A
// FUNCTION: fn_00883
std::string CBankingMgr::GetName() const
{
	return "CBankingMgr";
}

// OFFSET: 0x0041DC7D
// FUNCTION: fn_00884
void CBankingMgr::Check(const unsigned long in_AID)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_AID, PC_TYPE);
	if (pc == NULL)
		return;
	CBankingCheckADBWork* work = CObjectRecycleMgr<CBankingCheckADBWork>::Instance()->Get();
	if (work == NULL)
		return;  // (sic) the player's bank work goes on for ever
	work->Init(in_AID);
	if (!NAsyncDBMgr::GetObj()->RequestWork(work))
	{
		pc->EndAsyncMonopolyProcess(CAmpBankingPermit::TYPE);
		CObjectRecycleMgr<CBankingCheckADBWork>::Instance()->Put(work);
	}
}

// OFFSET: 0x0041DCDE
// FUNCTION: fn_00885
void CBankingMgr::Deposit(const unsigned long in_AID, const int in_Amount)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_AID, PC_TYPE);
	if (pc == NULL)
		return;
	CBankingDepositADBWork* work = CObjectRecycleMgr<CBankingDepositADBWork>::Instance()->Get();
	if (work == NULL)
		return;  // (sic) the player's bank work goes on for ever

	AEGIS_ADDBANKINGLOG(pc, in_Amount, 0, CBankingLogDB::TYPE_DEPOSIT)

	const int money = pc->m_characterInfo.money - in_Amount;
	const int key = pc->GetCharacterID() ^ money ^ 0x294029;
	work->Init(in_AID, pc->GetCharacterID(), money, key, in_Amount, 0);
	if (!NAsyncDBMgr::GetObj()->RequestWork(work))
	{
		pc->EndAsyncMonopolyProcess(CAmpBankingPermit::TYPE);
		CObjectRecycleMgr<CBankingDepositADBWork>::Instance()->Put(work);
		return;
	}
	pc->UpdateParameterValue(VAR_MONEY, -work->m_Amount);
}

// OFFSET: 0x0041DE70
// FUNCTION: fn_00886
void CBankingMgr::Withdraw(const unsigned long in_AID, const int in_Amount)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_AID, PC_TYPE);
	if (pc == NULL)
		return;
	CBankingWithdrawADBWork* work = CObjectRecycleMgr<CBankingWithdrawADBWork>::Instance()->Get();
	if (work == NULL)
		return;  // (sic) the player's bank work goes on for ever

	AEGIS_ADDBANKINGLOG(pc, in_Amount, 0, CBankingLogDB::TYPE_WITHDRAW)

	const int money = pc->m_characterInfo.money + in_Amount;
	const int key = pc->GetCharacterID() ^ money ^ 0x294029;
	work->Init(in_AID, pc->GetCharacterID(), money, key, in_Amount, 0);
	if (!NAsyncDBMgr::GetObj()->RequestWork(work))
	{
		pc->EndAsyncMonopolyProcess(CAmpBankingPermit::TYPE);
		CObjectRecycleMgr<CBankingWithdrawADBWork>::Instance()->Put(work);
	}
}

// OFFSET: 0x0041E02C
// FUNCTION: fn_00889
void CBankingMgr::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam)
{
	m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}

// OFFSET: 0x0041DFF2
// FUNCTION: fn_00887
void CBankingMgr::Process()
{
	this->MessageProcess();
}

// OFFSET: 0x0041E038
// FUNCTION: fn_00890
void CBankingMgr::MessageProcess()
{
	std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> message = m_MessageQueue.Get();
	if (std::tr1::get<0>(message) != true)
		return;
	switch (std::tr1::get<1>(message))
	{
	case N3MSGID(OBJECT_KIND, MSG_DEPOSIT): Deposit(std::tr1::get<2>(message), std::tr1::get<3>(message)); break;
	case N3MSGID(OBJECT_KIND, MSG_WITHDRAW): Withdraw(std::tr1::get<2>(message), std::tr1::get<3>(message)); break;
	case N3MSGID(OBJECT_KIND, MSG_CHECK): Check(std::tr1::get<2>(message)); break;
	}
}

CAmpBankingPermit::~CAmpBankingPermit()
{
}

// FOLDED: fn_00607
bool CAmpBankingPermit::operator()()
{
	return m_cpPC->GetErrorCount() < MAX_ERROR_TOLERANCE;
}
