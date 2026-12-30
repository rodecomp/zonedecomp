// The bank's answers (ASB7), part of NAsyncDBMgr.cpp: see BankingADBWorks.h and Banking/CBankingMgr.h. ASB7 only.
#include "../Banking/CBankingMgr.h"
#include "../AdvancedDBLog/LogDBWorks.h"
#include "../CUserBlockMgr.h"
#include "../../shared/CMapInfoMgr.h"

// ours: a wrong checksum closes the account for a day (0x6cfa6c, 0x6cfc89, 0x6cffca)
static __forceinline void Banking_BlockUser(CPC* const in_cpPC, const char* in_pText, const int in_Line)
{
	in_cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", in_Line, 4, timeGetTime());
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", in_Line + 1,
		in_pText, in_cpPC->GetAccountID(), in_cpPC->GetCharacterID());
	g_UserBlockMgr.AddR2(CUserBlock::TYPE_BLOCK, CUserBlock::REASON_BANKING_ERROR, in_cpPC->GetAccountID(), 86400);
}

// OFFSET: 0x006CF9E1
// FUNCTION: fn_18079
void NAsyncDBMgr::ProcessDBWork_BANKING_CHECK(CBankingCheckADBWork* const in_cpWork)
{
	CPC* const cpPC = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_cpWork->m_AID, PC_TYPE);
	if (NULL == cpPC)
		return;
	cpPC->ResetEffective(EFST_NOACTION_WAIT, cpPC->GetAccountID());
	PACKET_ZC_BANKING_CHECK packet = { 0 };
	packet.PacketType = HEADER_ZC_BANKING_CHECK;
	packet.result = 0;
	switch (in_cpWork->m_Result)
	{
	case CBankingCheckADBWork::RESULT_SUCCESS:
		packet.balance = in_cpWork->m_Balance;
		break;
	case CBankingCheckADBWork::RESULT_CHECKSUM:
		Banking_BlockUser(cpPC, "[Banking] check : checksum fail AID(%d) GID(%d)", 0x929);
		packet.result = 1;
		break;
	default:
		packet.result = 1;
		break;
	}
	cpPC->ForceSend(sizeof(packet), (char*)&packet);
	cpPC->EndAsyncMonopolyProcess(CAmpBankingPermit::TYPE);
}

// OFFSET: 0x006CFAE5
// FUNCTION: fn_18080
void NAsyncDBMgr::ProcessDBWork_BANKING_DEPOSIT(CBankingDepositADBWork* const in_cpWork)
{
	CPC* const cpPC = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_cpWork->m_AID, PC_TYPE);
	if (NULL == cpPC)
		return;
	PACKET_ZC_ACK_BANKING packet = { 0 };
	packet.PacketType = HEADER_ZC_ACK_BANKING_DEPOSIT;
	packet.result = 0;
	if (in_cpWork->m_Result == CBankingDepositADBWork::RESULT_SUCCESS)
	{
		AEGIS_ADDBANKINGLOG(cpPC, in_cpWork->m_Amount, in_cpWork->m_Balance, CBankingLogDB::TYPE_DEPOSIT_DONE)
		int money = 0;
		cpPC->GetParameterValue(VAR_MONEY, money);
		packet.money = money;
		packet.balance = in_cpWork->m_Balance;
		cpPC->ForceSend(sizeof(packet), (char*)&packet);
		cpPC->EndAsyncMonopolyProcess(CAmpBankingPermit::TYPE);
		return;
	}
	if (in_cpWork->m_Result == CBankingDepositADBWork::RESULT_OVER)
		packet.result = 3;
	else
	{
		packet.result = 1;
		if (in_cpWork->m_Result == CBankingDepositADBWork::RESULT_CHECKSUM)
			Banking_BlockUser(cpPC, "[Banking] Deposit : checksum fail AID(%d) GID(%d)", 0x760);
	}
	cpPC->UpdateParameterValue(VAR_MONEY, in_cpWork->m_Amount);  // CBankingMgr took it
	cpPC->ForceSend(sizeof(packet), (char*)&packet);
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 0x789,
		"[Banking_Deposit error] repair to zeny. [AID: %d] [repair money: %d] [chr total money: %d]", in_cpWork->m_AID,
		in_cpWork->m_Amount, cpPC->m_characterInfo.money);
	AEGIS_ADDBANKINGLOG(cpPC, in_cpWork->m_Amount, 0, CBankingLogDB::TYPE_DEPOSIT_FAIL)
	cpPC->EndAsyncMonopolyProcess(CAmpBankingPermit::TYPE);
}

// OFFSET: 0x006CFE09
// FUNCTION: fn_18081
void NAsyncDBMgr::ProcessDBWork_BANKING_WITHDRAW(CBankingWithdrawADBWork* const in_cpWork)
{
	CPC* const cpPC = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_cpWork->m_AID, PC_TYPE);
	if (NULL == cpPC)
		return;
	PACKET_ZC_ACK_BANKING packet = { 0 };
	packet.PacketType = HEADER_ZC_ACK_BANKING_WITHDRAW;
	packet.result = 2;
	if (in_cpWork->m_Result == CBankingWithdrawADBWork::RESULT_SUCCESS)
	{
		cpPC->UpdateParameterValue(VAR_MONEY, in_cpWork->m_Amount);
		AEGIS_ADDBANKINGLOG(cpPC, in_cpWork->m_Amount, in_cpWork->m_Balance, CBankingLogDB::TYPE_WITHDRAW_DONE)
		int money = 0;
		cpPC->GetParameterValue(VAR_MONEY, money);
		packet.money = money;
		packet.balance = in_cpWork->m_Balance;
		packet.result = 0;
		cpPC->ForceSend(sizeof(packet), (char*)&packet);
		cpPC->EndAsyncMonopolyProcess(CAmpBankingPermit::TYPE);
		return;
	}
	if (in_cpWork->m_Result == CBankingWithdrawADBWork::RESULT_NOT_ENOUGH)
		packet.result = 1;
	else if (in_cpWork->m_Result == CBankingWithdrawADBWork::RESULT_CHECKSUM)
	{
		packet.result = 2;
		Banking_BlockUser(cpPC, "[Banking] withdraw : checksum fail AID(%d) GID(%d)", 0x86a);
	}
	cpPC->ForceSend(sizeof(packet), (char*)&packet);
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 0x88f,  // the target's text: nothing is repaired
		"[Banking_Withdraw error] repair to zeny. [AID: %d] [repair money: %d] [chr total money: %d]", in_cpWork->m_AID,
		in_cpWork->m_Amount, cpPC->m_characterInfo.money);
	AEGIS_ADDBANKINGLOG(cpPC, in_cpWork->m_Amount, 0, CBankingLogDB::TYPE_WITHDRAW_FAIL)
	cpPC->EndAsyncMonopolyProcess(CAmpBankingPermit::TYPE);
}
