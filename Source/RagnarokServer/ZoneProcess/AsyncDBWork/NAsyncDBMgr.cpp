// LTCG passes most of the handlers' work in eax, Destory's, isOK's and RequestWork's `this` in eax and Start's in ebx.
// The handlers call CPC and its parts (no source: stubs among the stand-ins), whose conventions shape them.
#define _USE_32BIT_TIME_T  // time_t as the zone has it
#include "NAsyncDBWork.h"  // first: its stdafx.h includes winsock2.h before windows.h
#include "NAsyncDBMgr.h"
#include "CDumpAnalysisHelper.h"
#include "NAsyncDBThread.h"
#include "NAsyncDBRequestCircularQueue.h"
#include "NAsyncDBResponseCircularQueue.h"
#include "NIDAllocator.h"
#include "NInterMessageSystem.h"
#include "SaveAllADBWork.h"
#include "SaveSkillADBWork.h"
#include "SaveQuestEventDBWork.h"
#include "LogonPermitADBWork.h"
#include "DeleteFamilyADBWork.h"
#include "SaveBodyItemADBWork.h"
#include "LoadStoreADBWork.h"
#include "SaveStoreADBWork.h"
#include "GuildStorageADBWorks.h"
#include "BankingADBWorks.h"
#include "BargainSaleADBWorks.h"
#include "LoadCartADBWork.h"
#include "SaveCartADBWork.h"
#include "MercenaryCreateADBWork.h"
#include "MercenaryDeleteADBWork.h"
#include "Skill3rdUpdateADBWork.h"
#include "Skill3rdResetADBWork.h"
#include "ChangeJobADBWork.h"
#include "TranscendentJobADBWork.h"
#include "Effect3rdUpdateAllADBWork.h"
#include "LoadCharNameADBWork.h"
#include "PartyBookingInsertADBWork.h"
#include "PartyBookingDeleteADBWork.h"
#include "PartyBookingUpdateADBWork.h"
#include "ElementalCreateADBWork.h"
#include "ElementalDeleteADBWork.h"
#include "CInsertCoupleADBWork.h"
#include "CInsertFamilyADBWork.h"
#include "CDeleteCoupleADBWork.h"
#include "CLoadWarpInfoADBWork.h"
#include "InsertQuestDBWork.h"
#include "EraseQuestDBWork.h"
#include "UpdateQuestDBWork.h"
#include "ObjectRecycleMgr.h"
#include "PC.h"
#include "CharacterMgr.h"
#include "CharacterNameDictionary.h"
#include "PartyBookingSystemMgr.h"
#include "AmpLogonPermit.h"
#include "MSGpar.h"
#include "GVar.h"
#include "CZoneProcessLocalConfigMgr.h"
#include "CUnhandledExceptionZsvrLog.h"
#include "SkillID.h"
#include "ZoneEnums.h"
#include "NCriticalErrorLog.h"
#include "AegisChanges.h"
#include <new>
#include <stdio.h>
#include <stdlib.h>

NAsyncDBMgr* NAsyncDBMgr::m_cpSelf = NULL;

// OFFSET: 0x006CEBED
// FUNCTION: fn_18062
NAsyncDBMgr::NAsyncDBMgr(const std::string in_ODBCConnectionStr)
	: NObject("Thread"),
	  MAX_ASYNCDB_WORK(InstanceCZoneProcessLocalConfigMgr()->GetMaxCharacterCount() * 10),
	  MAX_TASK_NUM_PER_PROCESSLOOP(InstanceCZoneProcessLocalConfigMgr()->GetMaxCharacterCount() / 10 <= 0
			? 1 : InstanceCZoneProcessLocalConfigMgr()->GetMaxCharacterCount() / 10),
	  m_WorkThreadGroupID(0)
{
	m_bOK = false;
	m_cpRequestCircularQueue = NULL;
	m_cpReponseCircularQueue = NULL;
	NInterMessageSystem::GetObj()->Insert(GetMyID(), this);
	if (false == Create(in_ODBCConnectionStr))
		return;
	m_bOK = true;
}

// OFFSET: 0x006CED3B
// FUNCTION: fn_18064
NAsyncDBMgr::~NAsyncDBMgr()
{
	Destory();
	NInterMessageSystem::GetObj()->Remove(GetMyID(), this);
}

// OFFSET: 0x006D1C00
// FUNCTION: fn_18118
const bool NAsyncDBMgr::isOK() const
{
	return m_bOK;
}

// OFFSET: 0x006CF378
// FUNCTION: fn_18072
void NAsyncDBMgr::Destory()
{
	Stop();
	for (std::vector<NAsyncDBThread*>::iterator iter = m_WorkThreadContainer.begin();
		iter != m_WorkThreadContainer.end(); ++iter)
	{
		NAsyncDBThread* cpThread = *iter;
		if (NULL != cpThread)
			delete cpThread;
	}

	if (NULL != m_cpRequestCircularQueue)
	{
		delete m_cpRequestCircularQueue;
		m_cpRequestCircularQueue = NULL;
	}

	if (NULL != m_cpReponseCircularQueue)
	{
		delete m_cpReponseCircularQueue;
		m_cpReponseCircularQueue = NULL;
	}
}

// OFFSET: 0x006CF01D
// FUNCTION: fn_18070
bool NAsyncDBMgr::Create(const std::string in_ODBCConnectionStr)
{
	m_cpRequestCircularQueue = new NAsyncDBRequestCircularQueue(MAX_ASYNCDB_WORK);
	if (NULL == m_cpRequestCircularQueue)
		return false;
	if (false == m_cpRequestCircularQueue->isOK())
	{
		delete m_cpRequestCircularQueue;
		m_cpRequestCircularQueue = NULL;
		return false;
	}

	m_cpReponseCircularQueue = new NAsyncDBResponseCircularQueue("async db response circular queue", MAX_ASYNCDB_WORK);
	if (NULL == m_cpReponseCircularQueue)
		return false;
	if (false == m_cpReponseCircularQueue->isOK())
	{
		delete m_cpReponseCircularQueue;
		m_cpReponseCircularQueue = NULL;
		return false;
	}

	if (false == NIDAllocator::GetObj()->RegisterGroup("NAsyncDBThread", 1, 100))
		return false;
	m_WorkThreadGroupID = NIDAllocator::GetObj()->GetGroupID("NAsyncDBThread");
	if (0 == m_WorkThreadGroupID)
		return false;

	for (int ThreadNum = 1; ThreadNum <= CGVar::GetObj()->GetAsyncDBThreadNum(); ++ThreadNum)
	{
		std::string strConnection = in_ODBCConnectionStr;
		char szAppName[1024] = { 0 };
		_snprintf_s(szAppName, sizeof(szAppName), _TRUNCATE, "APP=ZSVR(%04d)-%02d;",
			InstanceCZoneProcessLocalConfigMgr()->GetZSID(), ThreadNum);
		strConnection += std::string(szAppName);

		NAsyncDBThread* cpThread = new NAsyncDBThread(GetMyID(), strConnection, m_cpRequestCircularQueue,
			m_cpReponseCircularQueue);
		if (NULL == cpThread)
			return false;
		if (false == cpThread->isOK())
		{
			delete cpThread;
			return false;
		}
		m_WorkThreadContainer.push_back(cpThread);
	}

	return true;
}

// OFFSET: 0x006CF2DE
// FUNCTION: fn_18071
bool NAsyncDBMgr::CreateInstance(const std::string in_ODBCConnectionStr)
{
	if (NULL != m_cpSelf)
		return false;
	m_cpSelf = new NAsyncDBMgr(in_ODBCConnectionStr);
	if (NULL == m_cpSelf)
		return false;
	if (false == m_cpSelf->isOK())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x006CF3C1
// FUNCTION: fn_18073
void NAsyncDBMgr::DestoryInstance()
{
	if (NULL != m_cpSelf)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x006CF417
// FUNCTION: fn_18076
void NAsyncDBMgr::PostInterMessage(const unsigned int in_FromInter, const unsigned long in_ExecTimeMS,
	const int in_Message, const int in_wParam, const int in_lParam)
{
	if (NULL == this)
		return;
	m_MessageQueue.Post(in_FromInter, in_ExecTimeMS, in_Message, in_wParam, in_lParam);
}

// OFFSET: 0x006CF40B
// FUNCTION: fn_18075
bool NAsyncDBMgr::PeekInterMessage(const unsigned long in_ExecTimeMS, unsigned int& out_FromInter, int& out_Message,
	int& out_wParam, int& out_lParam, const bool in_bRemove)
{
	return m_MessageQueue.Peek(in_ExecTimeMS, out_FromInter, out_Message, out_wParam, out_lParam, in_bRemove);
}

// OFFSET: 0x006D1B77
// FUNCTION: fn_18115
bool NAsyncDBMgr::Start()
{
	for (std::vector<NAsyncDBThread*>::iterator iter = m_WorkThreadContainer.begin();
		iter != m_WorkThreadContainer.end(); ++iter)
	{
		if (false == (*iter)->Start())
			return false;
	}
	return true;
}

// OFFSET: 0x006D1B9C
// FUNCTION: fn_18116
void NAsyncDBMgr::Stop()
{
	if (NULL == this)
		return;
	for (std::vector<NAsyncDBThread*>::iterator iter = m_WorkThreadContainer.begin();
		iter != m_WorkThreadContainer.end(); ++iter)
		(*iter)->Stop();
}

// OFFSET: 0x006D1B6B
// FUNCTION: fn_18114
bool NAsyncDBMgr::RequestWork(NAsyncDBWork* in_cpWork)
{
	return m_cpRequestCircularQueue->Write3(in_cpWork);
}

// OFFSET: 0x006D1A1F
// FUNCTION: fn_18113
void NAsyncDBMgr::ProcessMessage()
{
	unsigned int FromInter = 0;
	int Message = 0;
	int wParam = 0;
	int lParam = 0;
	if (true != PeekInterMessage(GetTickCount(), FromInter, Message, wParam, lParam, true))
		return;
	if (m_WorkThreadGroupID != NIDAllocator::GetObj()->GetGroupID(FromInter))
		return;

	switch (Message)
	{
	case 2:
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 323,
			"AsyncDBWorkThread(0x%X) database connect fail", FromInter);
		NInterMessageSystem::GetObj()->PostInterMessage(FromInter, GetMyID(), GetTickCount() + rand() % 10 * 1000, 1,
			0, 0);
		break;
	case 4:
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 337,
			"AsyncDBWorkThread(0x%X) found database disconnect", FromInter);
		NInterMessageSystem::GetObj()->PostInterMessage(FromInter, GetMyID(), GetTickCount() + rand() % 10 * 1000, 1,
			0, 0);
		break;
	case 3:
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 351,
			"AsyncDBWorkThread(0x%X) database connect success", FromInter);
		break;
	case 5:
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 361,
			"AsyncDBWorkThread(0x%X) response queue error", FromInter);
		MessageBoxA(NULL, "d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", "NAsyncDBMgr", MB_OK);
		{
			NAsyncDBWork* cpWork = (NAsyncDBWork*)wParam;
			if (NULL != cpWork)
				delete cpWork;
		}
		break;
	}
}

// OFFSET: 0x006CF42D
// FUNCTION: fn_18077
void NAsyncDBMgr::Process()
{
	ProcessMessage();

	for (int Cnt = 1; Cnt <= MAX_TASK_NUM_PER_PROCESSLOOP; ++Cnt)
	{
		NAsyncDBWork* cpCompleteWork = NULL;
		if (false == m_cpReponseCircularQueue->Read(cpCompleteWork))
			break;
		if (NULL == cpCompleteWork)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 705,
				"notify program team!!!! (NULL == pCompleteWork)");
			break;
		}

		const NAsyncDBWork::enumType Type = cpCompleteWork->GetType();
		CDumpAnalysisHelper::GetObj()->SetAsyncDBWork(cpCompleteWork->GetID(), 0, Type);
		ProcessDBWork(cpCompleteWork);

		switch (Type)
		{
		case NAsyncDBWork::TYPE_LOGON_PERMIT:
			break;
		case NAsyncDBWork::TYPE_SAVE_ALL:
			CObjectRecycleMgr<CSaveAllADBWork>::Instance()->Put((CSaveAllADBWork*)cpCompleteWork);
			break;
		case NAsyncDBWork::TYPE_SAVE_BODYITEM:
			CObjectRecycleMgr<CSaveBodyItemADBWork>::Instance()->Put((CSaveBodyItemADBWork*)cpCompleteWork);
			break;
		case NAsyncDBWork::TYPE_LOAD_STORE:
			CObjectRecycleMgr<CLoadStoreADBWork>::Instance()->Put((CLoadStoreADBWork*)cpCompleteWork);
			break;
		case NAsyncDBWork::TYPE_SAVE_STORE:
			CObjectRecycleMgr<CSaveStoreADBWork>::Instance()->Put((CSaveStoreADBWork*)cpCompleteWork);
			break;
		case NAsyncDBWork::TYPE_LOAD_CART:
			CObjectRecycleMgr<CLoadCartADBWork>::Instance()->Put((CLoadCartADBWork*)cpCompleteWork);
			break;
		case NAsyncDBWork::TYPE_SAVE_CART:
			CObjectRecycleMgr<CSaveCartADBWork>::Instance()->Put((CSaveCartADBWork*)cpCompleteWork);
			break;
		case NAsyncDBWork::TYPE_SAVE_QUESTEVENT:
			CObjectRecycleMgr<CSaveQuestEventDBWork>::Instance()->Put((CSaveQuestEventDBWork*)cpCompleteWork);
			break;
		case NAsyncDBWork::TYPE_PARTY_BOOKING_INSERT:
			CObjectRecycleMgr<CPartyBookingInsertADBWork>::Instance()->Put(
				(CPartyBookingInsertADBWork*)cpCompleteWork);
			break;
		case NAsyncDBWork::TYPE_PARTY_BOOKING_DELETE:
			CObjectRecycleMgr<CPartyBookingDeleteADBWork>::Instance()->Put(
				(CPartyBookingDeleteADBWork*)cpCompleteWork);
			break;
		case NAsyncDBWork::TYPE_PARTY_BOOKING_UPDATE:
			CObjectRecycleMgr<CPartyBookingUpdateADBWork>::Instance()->Put(
				(CPartyBookingUpdateADBWork*)cpCompleteWork);
			break;
		case NAsyncDBWork::TYPE_INSERT_QUEST:
			CObjectRecycleMgr<CInsertQuestDBWork>::Instance()->Put((CInsertQuestDBWork*)cpCompleteWork);
			break;
		case NAsyncDBWork::TYPE_ERASE_QUEST:
			CObjectRecycleMgr<CEraseQuestDBWork>::Instance()->Put((CEraseQuestDBWork*)cpCompleteWork);
			break;
		case NAsyncDBWork::TYPE_UPDATE_QUEST:
			CObjectRecycleMgr<CUpdateQuestDBWork>::Instance()->Put((CUpdateQuestDBWork*)cpCompleteWork);
			break;
		case NAsyncDBWork::TYPE_BANKING_DEPOSIT:
			CObjectRecycleMgr<CBankingDepositADBWork>::Instance()->Put((CBankingDepositADBWork*)cpCompleteWork);
			break;
		case NAsyncDBWork::TYPE_INIT_BARGAIN_SALE:
			CObjectRecycleMgr<CBargainSaleItemInitADBWork>::Instance()->Put((CBargainSaleItemInitADBWork*)cpCompleteWork);
			break;
		case NAsyncDBWork::TYPE_INSERT_BARGAIN_SALE:
			CObjectRecycleMgr<CBargainSaleItemInsertADBWork>::Instance()->Put((CBargainSaleItemInsertADBWork*)cpCompleteWork);
			break;
		case NAsyncDBWork::TYPE_SELECT_BARGAIN_SALE:
			CObjectRecycleMgr<CBargainSaleItemSelectADBWork>::Instance()->Put((CBargainSaleItemSelectADBWork*)cpCompleteWork);
			break;
		case NAsyncDBWork::TYPE_DELETE_BARGAIN_SALE:
			CObjectRecycleMgr<CBargainSaleItemDeleteADBWork>::Instance()->Put((CBargainSaleItemDeleteADBWork*)cpCompleteWork);
			break;
		case NAsyncDBWork::TYPE_UPDATE_BARGAIN_SALE:
			CObjectRecycleMgr<CBargainSaleItemUpdateADBWork>::Instance()->Put((CBargainSaleItemUpdateADBWork*)cpCompleteWork);
			break;
		case NAsyncDBWork::TYPE_BANKING_WITHDRAW:
			CObjectRecycleMgr<CBankingWithdrawADBWork>::Instance()->Put((CBankingWithdrawADBWork*)cpCompleteWork);
			break;
		case NAsyncDBWork::TYPE_BANKING_CHECK:
			CObjectRecycleMgr<CBankingCheckADBWork>::Instance()->Put((CBankingCheckADBWork*)cpCompleteWork);
			break;
		case NAsyncDBWork::TYPE_INSERT_QUEST_EX:
			CObjectRecycleMgr<CInsertQuestDBWorkEX>::Instance()->Put((CInsertQuestDBWorkEX*)cpCompleteWork);
			break;
		case NAsyncDBWork::TYPE_ERASE_QUEST_EX:
			CObjectRecycleMgr<CEraseQuestDBWorkEX>::Instance()->Put((CEraseQuestDBWorkEX*)cpCompleteWork);
			break;
		case NAsyncDBWork::TYPE_UPDATE_QUEST_EX:
			CObjectRecycleMgr<CUpdateQuestDBWorkEX>::Instance()->Put((CUpdateQuestDBWorkEX*)cpCompleteWork);
			break;
		case NAsyncDBWork::TYPE_LOAD_GUILD_STORE:
			CObjectRecycleMgr<CLoadGuildStoreADBWork>::Instance()->Put((CLoadGuildStoreADBWork*)cpCompleteWork);
			break;
		case NAsyncDBWork::TYPE_UPDATE_ITEM_GUILD_STORE:
			CObjectRecycleMgr<CGuildStoreUpdateItemADBWork>::Instance()->Put((CGuildStoreUpdateItemADBWork*)cpCompleteWork);
			break;
		case NAsyncDBWork::TYPE_INSERTGUILDSTORAGELOG:
			CObjectRecycleMgr<CInsertGuildStorageLogADBWork>::Instance()->Put((CInsertGuildStorageLogADBWork*)cpCompleteWork);
			break;
		case NAsyncDBWork::TYPE_SELECTGUILDSTORAGELOG:
			CObjectRecycleMgr<CSelectGuildStorageLogADBWork>::Instance()->Put((CSelectGuildStorageLogADBWork*)cpCompleteWork);
			break;
		default:
			if (NULL != cpCompleteWork)
				delete cpCompleteWork;
			break;
		}
	}
}

// the handlers the base build has only inside ProcessDBWork: inline. ASB7 has them on their own
 // OFFSET: 0x006D1427
 // FUNCTION: fn_18107
 void NAsyncDBMgr::ProcessDBWork_SAVE_SKILL(CSaveSkillADBWork* const in_cpWork)
{
	if (CSaveSkillADBWork::RESULT_SUCCESS == in_cpWork->GetResult())
		return;

	CPC* cpPC = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_cpWork->GetAID(), PC_TYPE);
	if (NULL == cpPC)
		return;
	if (cpPC->GetCharacterID() != in_cpWork->GetGID())
		return;
	cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 1301, 4, timeGetTime());
}

 // OFFSET: 0x006D13D3
 // FUNCTION: fn_18106
 void NAsyncDBMgr::ProcessDBWork_SAVE_CART(CSaveCartADBWork* const in_cpWork)
{
	CPC* cpPC = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_cpWork->GetAID(), PC_TYPE);
	if (NULL == cpPC)
		return;
	if (cpPC->GetCharacterID() != in_cpWork->GetGID())
		return;
	if (CSaveCartADBWork::RESULT_SUCCESS == in_cpWork->GetResult())
		return;
	cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 0x57c, 4, timeGetTime());
}

 // OFFSET: 0x006D0CB2
 // FUNCTION: fn_18096
 void NAsyncDBMgr::ProcessDBWork_LoadCharName(CLoadCharNameADBWork* const in_cpWork)
{
	if (in_cpWork == NULL)
		return;
	CCharacterNameDictionary::GetObj()->LoadingComplete(in_cpWork->GetGID(), in_cpWork->GetCharacterName(),
		in_cpWork->GetResult());
}

 // OFFSET: 0x006D12B9
 // FUNCTION: fn_18103
 void NAsyncDBMgr::ProcessDBWork_PartyBookingInsert(CPartyBookingInsertADBWork* const in_cpWork)
{
	CPartyBookingSystemMgr::GetObj()->ReportInsertADBWork(in_cpWork->m_Result, in_cpWork->m_AID, in_cpWork->m_GID,
		in_cpWork->m_PartyBookingInfo);
}

 // OFFSET: 0x006D1299
 // FUNCTION: fn_18102
 void NAsyncDBMgr::ProcessDBWork_PartyBookingDelete(CPartyBookingDeleteADBWork* const in_cpWork)
{
	CPartyBookingSystemMgr::GetObj()->ReportDeleteADBWork(in_cpWork->m_Result, in_cpWork->m_AID, in_cpWork->m_Index);
}

 // OFFSET: 0x006D12DD
 // FUNCTION: fn_18104
 void NAsyncDBMgr::ProcessDBWork_PartyBookingUpdate(CPartyBookingUpdateADBWork* const in_cpWork)
{
	CPartyBookingSystemMgr::GetObj()->ReportUpdateADBWork(in_cpWork->m_Result, in_cpWork->m_AID, in_cpWork->m_Index,
		in_cpWork->m_Job);
}

 // OFFSET: 0x006D0544
 // FUNCTION: fn_18088
 void NAsyncDBMgr::ProcessDBWork_Elemenal_Create(CElementalCreateADBWork* const in_cpWork)
{
	CPC* cpPC = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_cpWork->GetID(), PC_TYPE);
	if (NULL == cpPC)
		return;
	const unsigned long GID = in_cpWork->m_GID;
	if (cpPC->GetCharacterID() != GID)
		return;
	cpPC->m_Elemental.Create_After(cpPC, in_cpWork);
}

// OFFSET: 0x006CF3D9
// FUNCTION: fn_18074
const std::vector<BARGAIN_SALE_DBITEM> CBargainSaleItemInitADBWork::GetItemList() const
{
	return m_List;
}

 // OFFSET: 0x006D013B
 // FUNCTION: fn_18082
 void NAsyncDBMgr::ProcessDBWork_INIT_BARGAINSALE_ITEM(CBargainSaleItemInitADBWork* const in_cpWork)
{
	if (BARGAINSALE_ADB_SUCCESS != in_cpWork->m_Result)
		return;
	const std::vector<BARGAIN_SALE_DBITEM> List = in_cpWork->GetItemList();
	for (std::vector<BARGAIN_SALE_DBITEM>::const_iterator it = List.begin(); it != List.end(); ++it)
		CCashBargainSaleMgr::GetObj()->Add(it->ITID, it->price, it->count, it->startTime, it->endTime);
}

 // OFFSET: 0x006D0228
 // FUNCTION: fn_18084
 void NAsyncDBMgr::ProcessDBWork_SELECT_BARGAINSALE_ITEM(CBargainSaleItemSelectADBWork* const in_cpWork)
{
	if (BARGAINSALE_ADB_SUCCESS == in_cpWork->m_Result)
	{
		if (!CCashBargainSaleMgr::GetObj()->Add(in_cpWork->GetITID(), in_cpWork->GetPrice(), in_cpWork->GetCount(),
			in_cpWork->GetStartTime(), in_cpWork->GetEndTime()))
		{
			// "[bargain sale] the item was not registered properly.", in CP949; the original gives no value for ItemID, so
			// every value stands one place too early
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 0x9ca,
				"[\xc7\xd1\xc1\xa4\xc6\xc7\xb8\xc5] \xbe\xc6\xc0\xcc\xc5\xdb \xb5\xee\xb7\xcf\xc0\xcc \xc1\xa6\xb4\xeb\xb7\xce "
				"\xb5\xc7\xc1\xf6 \xbe\xca\xbe\xd2\xb4\xd9. [ItemID: %d] [Price: %d] [Count: %d] [StartDate: %d] [EndDate: %d]",
				in_cpWork->GetPrice(), in_cpWork->GetCount(), in_cpWork->GetStartTime(), in_cpWork->GetEndTime());
		}
	}
}

// OFFSET: 0x006CF78D
// FUNCTION: fn_18078
void NAsyncDBMgr::ProcessDBWork(NAsyncDBWork* const in_cpWork)
{
	switch (in_cpWork->GetType())
	{
	case NAsyncDBWork::TYPE_MERCENARY_DELETE:
		ProcessDBWork_MERCENARY_DELETE((CMercenaryDeleteADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_MERCENARY_CREATE:
		ProcessDBWork_MERCENARY_CREATE((CMercenaryCreateADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_SAVE_CART:
		ProcessDBWork_SAVE_CART((CSaveCartADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_LOAD_CART:
		ProcessDBWork_LOAD_CART((CLoadCartADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_SAVE_STORE:
		ProcessDBWork_SAVE_STORE((CSaveStoreADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_LOAD_STORE:
		ProcessDBWork_LOAD_STORE((CLoadStoreADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_SAVE_SKILL:
		ProcessDBWork_SAVE_SKILL((CSaveSkillADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_SAVE_ALL:
		ProcessDBWork_SAVE_ALL((CSaveAllADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_LOGON_PERMIT:
		ProcessDBWork_LogonPermit((CLogonPermitADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_SAVE_EFFECTIVEINFO:
		ProcessDBWork_SAVE_EFFECTIVEINFO(in_cpWork);
		break;
	case NAsyncDBWork::TYPE_LOAD_GUILD_STORE:
		ProcessDBWork_LOAD_GUILDSTORE((CLoadGuildStoreADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_UPDATE_ITEM_GUILD_STORE:
		ProcessDBWork_SAVE_GUILDSTORE((CGuildStoreUpdateItemADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_INSERT_BARGAIN_SALE:
		ProcessDBWork_INSERT_BARGAINSALE_ITEM((CBargainSaleItemInsertADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_INIT_BARGAIN_SALE:
		ProcessDBWork_INIT_BARGAINSALE_ITEM((CBargainSaleItemInitADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_SELECT_BARGAIN_SALE:
		ProcessDBWork_SELECT_BARGAINSALE_ITEM((CBargainSaleItemSelectADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_UPDATE_BARGAIN_SALE:
		ProcessDBWork_UPDATE_BARGAINSALE_ITEM(in_cpWork);
		break;
	case NAsyncDBWork::TYPE_DELETE_BARGAIN_SALE:
		ProcessDBWork_DELETE_BARGAINSALE_ITEM(in_cpWork);
		break;
	case NAsyncDBWork::TYPE_INSERTGUILDSTORAGELOG:
		ProcessDBWork_INSERT_GUILDSTORAGE_LOG((CInsertGuildStorageLogADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_SELECTGUILDSTORAGELOG:
		ProcessDBWork_SELECT_GUILDSTORAGE_LOG((CSelectGuildStorageLogADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_SKILL3RD_UPDATE:
		ProcessDBWork_Skill3rdUpdate((CSkill3rdUpdateADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_SKILL3RD_RESET:
		ProcessDBWork_Skill3rdReset((CSkill3rdResetADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_JOB_CHANGE:
		ProcessDBWork_ChangeJob((CChangeJobADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_JOB_TRANSCENDENT:
		ProcessDBWork_TranscendentJob((CTranscendentJobADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_EFFECT3RD_UPDATEALL:
		ProcessDBWork_Effect3rdUpdateAll((CEffect3rdUpdateAllADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_LOAD_CHARNAME:
		ProcessDBWork_LoadCharName((CLoadCharNameADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_PARTY_BOOKING_INSERT:
		ProcessDBWork_PartyBookingInsert((CPartyBookingInsertADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_PARTY_BOOKING_DELETE:
		ProcessDBWork_PartyBookingDelete((CPartyBookingDeleteADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_PARTY_BOOKING_UPDATE:
		ProcessDBWork_PartyBookingUpdate((CPartyBookingUpdateADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_ELEMENTAL_CREATE:
		ProcessDBWork_Elemenal_Create((CElementalCreateADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_ELEMENTAL_DELETE:
		ProcessDBWork_Elemenal_Delete((CElementalDeleteADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_INSERT_COUPLE:
		ProcessDBWork_InsertCouple((CInsertCoupleADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_DELETE_COUPLE:
		ProcessDBWork_DeleteCoupleDBWork((CDeleteCoupleADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_INSERT_FAMILY:
		ProcessDBWork_InsertFamilyADBWork((CInsertFamilyADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_LOAD_WARPINFO:
		ProcessDBWork_LoadWaprInfoDBWork((CLoadWarpInfoADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_BANKING_CHECK:
		ProcessDBWork_BANKING_CHECK((CBankingCheckADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_BANKING_DEPOSIT:
		ProcessDBWork_BANKING_DEPOSIT((CBankingDepositADBWork*)in_cpWork);
		break;
	case NAsyncDBWork::TYPE_BANKING_WITHDRAW:
		ProcessDBWork_BANKING_WITHDRAW((CBankingWithdrawADBWork*)in_cpWork);
		break;
	}
}

// OFFSET: 0x006D0479
// FUNCTION: fn_18087
void NAsyncDBMgr::ProcessDBWork_Effect3rdUpdateAll(CEffect3rdUpdateAllADBWork* const in_cpWork)
{
	CPC* cpPC = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_cpWork->GetAID(), PC_TYPE);
	if (NULL == cpPC)
		return;
	if (cpPC->GetCharacterID() != in_cpWork->GetGID())
		return;

	const int EFST_NOACTION_WAIT_Identity = cpPC->GetEffective(EFST_NOACTION_WAIT, 0);
	if (0 == EFST_NOACTION_WAIT_Identity)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 897, "[EFST_NOACTION_WAIT] %d,%d,%d",
			cpPC->GetEffective(EFST_NOACTION_WAIT, 0), cpPC->GetEffective(EFST_NOACTION_WAIT, 1),
			cpPC->GetEffective(EFST_NOACTION_WAIT, 2));
		cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 903, 4, timeGetTime());
		return;
	}
	if (in_cpWork->GetIdentity() == EFST_NOACTION_WAIT_Identity)
		cpPC->ResetEffective(EFST_NOACTION_WAIT, EFST_NOACTION_WAIT_Identity);
}

// OFFSET: 0x006D18FA
// FUNCTION: fn_18112
void NAsyncDBMgr::ProcessDBWork_TranscendentJob(CTranscendentJobADBWork* const in_cpWork)
{
	CPC* cpPC = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_cpWork->GetAID(), PC_TYPE);
	if (NULL == cpPC)
		return;
	if (cpPC->GetCharacterID() != in_cpWork->GetGID())
		return;

	const int EFST_NOACTION_WAIT_Identity = cpPC->GetEffective(EFST_NOACTION_WAIT, 0);
	if (0 == EFST_NOACTION_WAIT_Identity)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 921, "[EFST_NOACTION_WAIT] %d,%d,%d",
			cpPC->GetEffective(EFST_NOACTION_WAIT, 0), cpPC->GetEffective(EFST_NOACTION_WAIT, 1),
			cpPC->GetEffective(EFST_NOACTION_WAIT, 2));
		cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 927, 4, timeGetTime());
		return;
	}
	if (EFST_NOACTION_WAIT_Identity == in_cpWork->GetIdentity())
		cpPC->ResetEffective(EFST_NOACTION_WAIT, EFST_NOACTION_WAIT_Identity);

	if (CTranscendentJobADBWork::RESULT_SUCCESS == in_cpWork->GetResult())
	{
		cpPC->ChangeJobAfter(JT_NOVICE_H, -1, 0);  // JT_NOVICE_H
	}
	else
	{
		cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 937, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 939, "AID=%d GID=%d Result(%d)",
			in_cpWork->GetAID(), in_cpWork->GetGID(), in_cpWork->GetResult());
	}
}

// OFFSET: 0x006D0281
// FUNCTION: fn_18085
void NAsyncDBMgr::ProcessDBWork_ChangeJob(CChangeJobADBWork* const in_cpWork)
{
	CPC* cpPC = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_cpWork->GetAID(), PC_TYPE);
	if (NULL == cpPC)
		return;
	if (cpPC->GetCharacterID() != in_cpWork->GetGID())
		return;

	const int EFST_NOACTION_WAIT_Identity = cpPC->GetEffective(EFST_NOACTION_WAIT, 0);
	if (0 == EFST_NOACTION_WAIT_Identity)
	{
		cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 958, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 959, "[EFST_NOACTION_WAIT] %d,%d,%d",
			cpPC->GetEffective(EFST_NOACTION_WAIT, 0), cpPC->GetEffective(EFST_NOACTION_WAIT, 1),
			cpPC->GetEffective(EFST_NOACTION_WAIT, 2));
		return;
	}
	if (EFST_NOACTION_WAIT_Identity == in_cpWork->GetIdentity())
		cpPC->ResetEffective(EFST_NOACTION_WAIT, EFST_NOACTION_WAIT_Identity);

	if (CChangeJobADBWork::RESULT_SUCCESS == in_cpWork->GetResult())
	{
		cpPC->ChangeJobAfter(in_cpWork->GetChanageJob(), in_cpWork->GetADD_SYS_SK_ID(),
			in_cpWork->GetADD_SYS_SK_DATA());
	}
	else
	{
		cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 975, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 977, "AID=%d GID=%d Result(%d)",
			in_cpWork->GetAID(), in_cpWork->GetGID(), in_cpWork->GetResult());
	}
}

// OFFSET: 0x006D16EF
// FUNCTION: fn_18110
void NAsyncDBMgr::ProcessDBWork_Skill3rdReset(CSkill3rdResetADBWork* const in_cpWork)
{
	CPC* cpPC = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_cpWork->GetAID(), PC_TYPE);
	if (NULL == cpPC)
		return;
	if (cpPC->GetCharacterID() != in_cpWork->GetGID())
		return;

	const int EFST_NOACTION_WAIT_Identity = cpPC->GetEffective(EFST_NOACTION_WAIT, 0);
	if (0 == EFST_NOACTION_WAIT_Identity)
	{
		cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 997, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 998, "[EFST_NOACTION_WAIT] %d,%d,%d",
			cpPC->GetEffective(EFST_NOACTION_WAIT, 0), cpPC->GetEffective(EFST_NOACTION_WAIT, 1),
			cpPC->GetEffective(EFST_NOACTION_WAIT, 2));
		return;
	}
	if (EFST_NOACTION_WAIT_Identity == in_cpWork->GetIdentity())
		cpPC->ResetEffective(EFST_NOACTION_WAIT, EFST_NOACTION_WAIT_Identity);

	switch (in_cpWork->GetAfterAction())
	{
	case CSkill3rdResetADBWork::AFTER_ACTION_RESET:
		if (CSkill3rdResetADBWork::RESULT_SUCCESS == in_cpWork->GetResult())
			cpPC->OnResetSkill3rdAfter();
		else
			cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 1013, 4, timeGetTime());
		break;
	}
}

// OFFSET: 0x006D17F1
// FUNCTION: fn_18111
void NAsyncDBMgr::ProcessDBWork_Skill3rdUpdate(CSkill3rdUpdateADBWork* const in_cpWork)
{
	CPC* cpPC = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_cpWork->GetAID(), PC_TYPE);
	if (NULL == cpPC)
		return;
	if (cpPC->GetCharacterID() != in_cpWork->GetGID())
		return;

	const int EFST_NOACTION_WAIT_Identity = cpPC->GetEffective(EFST_NOACTION_WAIT, 0);
	if (0 == EFST_NOACTION_WAIT_Identity)
	{
		cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 1030, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 1031, "[EFST_NOACTION_WAIT] %d,%d,%d",
			cpPC->GetEffective(EFST_NOACTION_WAIT, 0), cpPC->GetEffective(EFST_NOACTION_WAIT, 1),
			cpPC->GetEffective(EFST_NOACTION_WAIT, 2));
		return;
	}
	if (EFST_NOACTION_WAIT_Identity == in_cpWork->GetIdentity())
		cpPC->ResetEffective(EFST_NOACTION_WAIT, EFST_NOACTION_WAIT_Identity);

	switch (in_cpWork->GetAfterAction())
	{
	case CSkill3rdUpdateADBWork::AFTER_ACTION_LEVELUP:
		if (CSkill3rdUpdateADBWork::RESULT_SUCCESS == in_cpWork->GetResult())
			cpPC->m_pcSkill.UpgradSkill3rdLevelAfter(in_cpWork->GetSkillID());
		else
			cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 1046, 4, timeGetTime());
		break;
	}
}

// OFFSET: 0x006D1301
// FUNCTION: fn_18105
void NAsyncDBMgr::ProcessDBWork_SAVE_ALL(CSaveAllADBWork* const in_cpWork)
{
	CPC* cpPC = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_cpWork->GetAID(), PC_TYPE);
	if (NULL == cpPC)
		return;
	if (cpPC->GetCharacterID() != in_cpWork->GetGID())
		return;

	const int EFST_NOACTION_WAIT_Identity = cpPC->GetEffective(EFST_NOACTION_WAIT, 0);
	if (EFST_NOACTION_WAIT_Identity == in_cpWork->GetIdentity())
		cpPC->ResetEffective(EFST_NOACTION_WAIT, EFST_NOACTION_WAIT_Identity);

	switch (in_cpWork->GetAfterAction())
	{
	case CSaveAllADBWork::AFTER_ACTION_DISCONNECT:
		cpPC->m_DisconnectStep = (CPC::enumDisconnectStep)4;
		break;
	case CSaveAllADBWork::AFTER_ACTION_RESTART_QUIT_EXIT:
		{
			CPCPacketHandler* cpPacketHandler = (CPCPacketHandler*)cpPC->GetPacketHandler();  // a CPacketHandler (PCPacketHandler.h is partial)
			if (NULL != cpPacketHandler)
				cpPacketHandler->OnRestart_QUIT_EXIT_Part2();
		}
		break;
	case CSaveAllADBWork::AFTER_ACTION_MAPMOVE_OTHERSVR:
		cpPC->m_pcClientUpdater.MapMove_OtherServer_Part2(in_cpWork->m_MapMoveOtherSvr.m_NID,
			in_cpWork->m_MapMoveOtherSvr.m_TargetSvrID);
		break;
	case CSaveAllADBWork::AFTER_ACTION_NONE:
		cpPC->AsyncSaveALL_AFTER_ACTION_NONE();
		break;
	case CSaveAllADBWork::AFTER_ACTION_ANYTIME:
		cpPC->AsyncSaveALL_AFTER_ACTION_ANYTIME();
		break;
	case CSaveAllADBWork::AFTER_ACTION_XXX:
		cpPC->AsyncSaveALL_AFTER_ACTION_XXX();
		break;
	}
}

namespace
{
	// gives the work back to its recycle pool unless it is handed on
	class lcLogonPermitADBWorkPtr
	{
	public:
		CLogonPermitADBWork* m_cpWork;

	public:
		lcLogonPermitADBWorkPtr(CLogonPermitADBWork* in_cpWork) : m_cpWork(in_cpWork) {}
		// OFFSET: 0x006CEDCD
		// FUNCTION: fn_18065
		~lcLogonPermitADBWorkPtr()
		{
			if (NULL != m_cpWork)
				CObjectRecycleMgr<CLogonPermitADBWork>::Instance()->Put(m_cpWork);
		}
	};
}

// OFFSET: 0x006D0E80
// FUNCTION: fn_18099
void NAsyncDBMgr::ProcessDBWork_LogonPermit(CLogonPermitADBWork* const in_cpWork)
{
	lcLogonPermitADBWorkPtr WorkPtr(in_cpWork);

	CPC* cpPC = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_cpWork->GetAID(), PC_TYPE);
	if (NULL == cpPC)
		return;
	if (cpPC->GetCharacterID() != in_cpWork->GetGID())
		return;

	const int EFST_NOACTION_WAIT_Identity = cpPC->GetEffective(EFST_NOACTION_WAIT, 0);
	if (0 == EFST_NOACTION_WAIT_Identity)
	{
		cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 1214, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 1215, "[EFST_NOACTION_WAIT] %d,%d,%d",
			cpPC->GetEffective(EFST_NOACTION_WAIT, 0), cpPC->GetEffective(EFST_NOACTION_WAIT, 1),
			cpPC->GetEffective(EFST_NOACTION_WAIT, 2));
		return;
	}
	if (EFST_NOACTION_WAIT_Identity == in_cpWork->GetIdentity())
		cpPC->ResetEffective(EFST_NOACTION_WAIT, EFST_NOACTION_WAIT_Identity);

	if (cpPC->GetErrorCount() >= MAX_ERROR_TOLERANCE)
		return;

	if (AsyncMonopolyProcess::TYPE_NONE != cpPC->GetAsyncMonopolyProcessType())
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 1231,
			"0000 ************* AID(%d) GID(%d) IsValid(%d) ErrorCnt(%d) DisconnectStep(%d) "
			"AsyncMonopolyProcessType(%d)",
			cpPC->GetAccountID(), cpPC->GetCharacterID(), cpPC->IsValid(), cpPC->GetErrorCount(),
			cpPC->GetDisconnectStep(), cpPC->GetAsyncMonopolyProcessType());
		cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 1240, 4, timeGetTime());
		return;
	}

	if (CLogonPermitADBWork::RESULT_SUCCESS != in_cpWork->GetResult())
	{
		cpPC->m_isValid = FALSE;
		cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 1282, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 1284,
			"NAsyncDBMgr::ProcessDBWork_LogonPermit(): AID=%d GID=%d Result(%d)", in_cpWork->GetAID(),
			in_cpWork->GetGID(), in_cpWork->GetResult());
	}
	else
	{
		{
			cpPC->SetAsyncMonopolyProcess(std::tr1::shared_ptr<CAsyncMonopolyProcess>(
				new (std::nothrow) CAmpLogonPermit(cpPC, in_cpWork)));
		}
		WorkPtr.m_cpWork = NULL;
	}
}

// OFFSET: 0x006D0B8A
// FUNCTION: fn_18095
void NAsyncDBMgr::ProcessDBWork_LOAD_STORE(CLoadStoreADBWork* const in_cpWork)
{
	CPC* cpPC = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_cpWork->m_AID, PC_TYPE);
	if (NULL == cpPC)
		return;
	const unsigned long GID = in_cpWork->m_GID;
	if (cpPC->GetCharacterID() != GID)
		return;

	const int EFST_NOACTION_WAIT_Identity = cpPC->GetEffective(EFST_NOACTION_WAIT, 0);
	if (0 == EFST_NOACTION_WAIT_Identity)
	{
		cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 0x524, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 0x525, "[EFST_NOACTION_WAIT] %d,%d,%d",
			cpPC->GetEffective(EFST_NOACTION_WAIT, 0), cpPC->GetEffective(EFST_NOACTION_WAIT, 1),
			cpPC->GetEffective(EFST_NOACTION_WAIT, 2));
		return;
	}
	if (EFST_NOACTION_WAIT_Identity == in_cpWork->GetIdentity())
		cpPC->ResetEffective(EFST_NOACTION_WAIT, EFST_NOACTION_WAIT_Identity);

	const CLoadStoreADBWork::enumResult Result = in_cpWork->m_Result;
	if (CLoadStoreADBWork::RESULT_SUCCESS != Result)
	{
		cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 0x530, 4, timeGetTime());
		return;
	}
	cpPC->ParseDBFmtStoreItemData(in_cpWork->m_Length, in_cpWork->m_Data, in_cpWork->GetStoreNumber(),
		in_cpWork->GetStoreName());
}

// OFFSET: 0x006D1479
// FUNCTION: fn_18108
void NAsyncDBMgr::ProcessDBWork_SAVE_STORE(CSaveStoreADBWork* const in_cpWork)
{
	CPC* cpPC = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_cpWork->GetAID(), PC_TYPE);
	if (NULL == cpPC)
		return;
	if (cpPC->GetCharacterID() != in_cpWork->GetGID())
		return;

	const int EFST_NOACTION_WAIT_Identity = cpPC->GetEffective(EFST_NOACTION_WAIT, 0);
	if (0 == EFST_NOACTION_WAIT_Identity)
	{
		cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 1347, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 1348, "[EFST_NOACTION_WAIT] %d,%d,%d",
			cpPC->GetEffective(EFST_NOACTION_WAIT, 0), cpPC->GetEffective(EFST_NOACTION_WAIT, 1),
			cpPC->GetEffective(EFST_NOACTION_WAIT, 2));
		return;
	}
	if (EFST_NOACTION_WAIT_Identity == in_cpWork->GetIdentity())
		cpPC->ResetEffective(EFST_NOACTION_WAIT, EFST_NOACTION_WAIT_Identity);

	if (CSaveStoreADBWork::RESULT_SUCCESS != in_cpWork->GetResult())
	{
		cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 1359, 4, timeGetTime());
		return;
	}
	if (in_cpWork->IsCloseStore())
		cpPC->m_pcitemInventoryMgr.m_storeItem.Reset();
}

#include "ServerInfo.h"
#include "CDumpAnalysisHelper.h"
#include "GuildStorageADBWorks.inl"
#include "BargainSaleADBWorks.inl"
#include "BankingAnswers.inl"

// OFFSET: 0x006CC564
// FUNCTION: fn_17988
void CInsertGuildStorageLogADBWork::Init(const unsigned long in_AID, const unsigned long in_GID,
	const std::string in_CharName, const int in_GDID, const ITEMID in_ITID, const int in_Count, const int in_Action,
	const int in_RefiningLevel, const __int64 in_UniqueID, const short in_isIdentified, const int in_ItemType,
	const ITEMID in_Slot1, const ITEMID in_Slot2, const ITEMID in_Slot3,
	const ITEMID in_Slot4, const __int64)
{
	this->NAsyncDBWork::Init(in_AID);
	m_GID = in_GID;
	m_GDID = in_GDID;
	m_ITID = in_ITID;
	m_Count = in_Count;
	m_Action = (short)in_Action;
	m_RefiningLevel = in_RefiningLevel;
	m_UniqueID = in_UniqueID;
	m_isIdentified = in_isIdentified;
	m_ItemType = (short)in_ItemType;
	m_Slot1 = in_Slot1;
	m_Slot2 = in_Slot2;
	m_Slot3 = in_Slot3;
	m_AID = in_AID;
	m_Slot4 = in_Slot4;
	m_Time = (int)time(NULL);
	_snprintf_s(m_CharName, sizeof(m_CharName), _TRUNCATE, "%s", in_CharName.c_str());
}

// OFFSET: 0x006D0A7F
// FUNCTION: fn_18094
void NAsyncDBMgr::ProcessDBWork_LOAD_CART(CLoadCartADBWork* const in_cpWork)
{
	CPC* cpPC = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_cpWork->m_AID, PC_TYPE);
	if (NULL == cpPC)
		return;
	const unsigned long GID = in_cpWork->m_GID;
	if (cpPC->GetCharacterID() != GID)
		return;

	const int EFST_NOACTION_WAIT_Identity = cpPC->GetEffective(EFST_NOACTION_WAIT, 0);
	if (0 == EFST_NOACTION_WAIT_Identity)
	{
		cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 0x55f, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 1376, "[EFST_NOACTION_WAIT] %d,%d,%d",
			cpPC->GetEffective(EFST_NOACTION_WAIT, 0), cpPC->GetEffective(EFST_NOACTION_WAIT, 1),
			cpPC->GetEffective(EFST_NOACTION_WAIT, 2));
		return;
	}
	if (EFST_NOACTION_WAIT_Identity == in_cpWork->GetIdentity())
		cpPC->ResetEffective(EFST_NOACTION_WAIT, EFST_NOACTION_WAIT_Identity);

	if (CLoadCartADBWork::RESULT_SUCCESS != in_cpWork->m_Result)
	{
		cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 1387, 4, timeGetTime());
		return;
	}
	cpPC->AsyncDBComplete_LoadCart(in_cpWork->m_SKLevel, in_cpWork->m_Data, in_cpWork->m_Length);
}

// OFFSET: 0x006D10A2
// FUNCTION: fn_18100
void NAsyncDBMgr::ProcessDBWork_MERCENARY_CREATE(CMercenaryCreateADBWork* const in_cpWork)
{
	CPC* cpPC = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_cpWork->GetAID(), PC_TYPE);
	if (NULL == cpPC)
		return;
	if (cpPC->GetCharacterID() != in_cpWork->GetGID())
		return;

	const int EFST_NOACTION_WAIT_Identity = cpPC->GetEffective(EFST_NOACTION_WAIT, 0);
	if (0 == EFST_NOACTION_WAIT_Identity)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 1418, "[EFST_NOACTION_WAIT] %d,%d,%d",
			cpPC->GetEffective(EFST_NOACTION_WAIT, 0), cpPC->GetEffective(EFST_NOACTION_WAIT, 1),
			cpPC->GetEffective(EFST_NOACTION_WAIT, 2));
		cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 1424, 4, timeGetTime());
		return;
	}
	if (EFST_NOACTION_WAIT_Identity == in_cpWork->GetIdentity())
		cpPC->ResetEffective(EFST_NOACTION_WAIT, EFST_NOACTION_WAIT_Identity);

	if (CMercenaryCreateADBWork::RESULT_SUCCESS != in_cpWork->GetResult())
	{
		cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 1431, 4, timeGetTime());
		return;
	}
	cpPC->m_pcBattle.MercenaryCall_Create_After(in_cpWork->GetJob());
}

// OFFSET: 0x006D1198
// FUNCTION: fn_18101
void NAsyncDBMgr::ProcessDBWork_MERCENARY_DELETE(CMercenaryDeleteADBWork* const in_cpWork)
{
	CPC* cpPC = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_cpWork->GetAID(), PC_TYPE);
	if (NULL == cpPC)
		return;
	if (cpPC->GetCharacterID() != in_cpWork->GetGID())
		return;

	const int EFST_NOACTION_WAIT_Identity = cpPC->GetEffective(EFST_NOACTION_WAIT, 0);
	if (0 == EFST_NOACTION_WAIT_Identity)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 1467, "[EFST_NOACTION_WAIT] %d,%d,%d",
			cpPC->GetEffective(EFST_NOACTION_WAIT, 0), cpPC->GetEffective(EFST_NOACTION_WAIT, 1),
			cpPC->GetEffective(EFST_NOACTION_WAIT, 2));
		cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 1473, 4, timeGetTime());
		return;
	}
	if (EFST_NOACTION_WAIT_Identity == in_cpWork->GetIdentity())
		cpPC->ResetEffective(EFST_NOACTION_WAIT, EFST_NOACTION_WAIT_Identity);

	if (CMercenaryDeleteADBWork::RESULT_SUCCESS != in_cpWork->GetResult())
	{
		cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 1480, 4, timeGetTime());
		return;
	}
	cpPC->m_pcBattle.MercenaryCall_Delete_After(in_cpWork->GetReason());
	cpPC->m_pcClientUpdater.RestartAfterDeath();  // 0x6d1287
}

// OFFSET: 0x006D07C5
// FUNCTION: fn_18091
void NAsyncDBMgr::ProcessDBWork_InsertCouple(CInsertCoupleADBWork* const in_cpWork)
{
	CPC* cpPC = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_cpWork->GetAID(), PC_TYPE);
	if (NULL == cpPC)
		return;

	const int EFST_NOACTION_WAIT_Identity = cpPC->GetEffective(EFST_NOACTION_WAIT, 0);
	if (0 == EFST_NOACTION_WAIT_Identity)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 1508, "[EFST_NOACTION_WAIT] %d,%d,%d",
			cpPC->GetEffective(EFST_NOACTION_WAIT, 0), cpPC->GetEffective(EFST_NOACTION_WAIT, 1),
			cpPC->GetEffective(EFST_NOACTION_WAIT, 2));
		cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 1514, 4, timeGetTime());
		return;
	}
	if (EFST_NOACTION_WAIT_Identity == in_cpWork->GetIdentity())
		cpPC->ResetEffective(EFST_NOACTION_WAIT, EFST_NOACTION_WAIT_Identity);

	if (CInsertCoupleADBWork::RESULT_SUCCESS != in_cpWork->GetResult())
	{
		cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 1524, 4, timeGetTime());
		return;
	}

	if (cpPC->GetCharacterID() == in_cpWork->GetMale_GID())
		cpPC->OnMakeCoupleAfter(in_cpWork->GetFemale_GID(), *in_cpWork->GetWeddingTime());
	else
		cpPC->OnMakeCoupleAfter(in_cpWork->GetMale_GID(), *in_cpWork->GetWeddingTime());
}

// OFFSET: 0x006D08BE
// FUNCTION: fn_18092
void NAsyncDBMgr::ProcessDBWork_InsertFamilyADBWork(CInsertFamilyADBWork* const in_cpWork)
{
	CPC* cpPC = CCharacterMgr::GetObj()->FindPCByGID(in_cpWork->GetBabyGID());
	if (NULL == cpPC)
		return;

	const int EFST_NOACTION_WAIT_Identity = cpPC->GetEffective(EFST_NOACTION_WAIT, 0);
	if (0 == EFST_NOACTION_WAIT_Identity)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 1546, "[EFST_NOACTION_WAIT] %d,%d,%d",
			cpPC->GetEffective(EFST_NOACTION_WAIT, 0), cpPC->GetEffective(EFST_NOACTION_WAIT, 1),
			cpPC->GetEffective(EFST_NOACTION_WAIT, 2));
		cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 1552, 4, timeGetTime());
		return;
	}
	if (EFST_NOACTION_WAIT_Identity == in_cpWork->GetIdentity())
		cpPC->ResetEffective(EFST_NOACTION_WAIT, EFST_NOACTION_WAIT_Identity);

	if (CInsertFamilyADBWork::RESULT_SUCCESS != in_cpWork->GetResult())
	{
		cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 1562, 4, timeGetTime());
		return;
	}
	cpPC->OnMakeFamilyAfter(in_cpWork->GetIndex(), in_cpWork->GetFatherGID(), in_cpWork->GetMotherGID());
}

void NAsyncDBMgr::ProcessDBWork_DeleteFamilyADBWork(CDeleteFamilyADBWork* const in_cpWork)
{
	CPC* cpPC = CCharacterMgr::GetObj()->FindPCByGID(in_cpWork->GetBabyGID());
	if (NULL == cpPC)
		return;

	const int EFST_NOACTION_WAIT_Identity = cpPC->GetEffective(EFST_NOACTION_WAIT, 0);
	if (0 == EFST_NOACTION_WAIT_Identity)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("AsyncDBWork\\NAsyncDBMgr.cpp", 1310, "[EFST_NOACTION_WAIT] %d,%d,%d",
			cpPC->GetEffective(EFST_NOACTION_WAIT, 0), cpPC->GetEffective(EFST_NOACTION_WAIT, 1),
			cpPC->GetEffective(EFST_NOACTION_WAIT, 2));
		cpPC->AddErrorCnt("AsyncDBWork\\NAsyncDBMgr.cpp", 1316, 4, timeGetTime());
		return;
	}
	if (EFST_NOACTION_WAIT_Identity == in_cpWork->GetIdentity())
		cpPC->ResetEffective(EFST_NOACTION_WAIT, EFST_NOACTION_WAIT_Identity);

	if (CDeleteFamilyADBWork::RESULT_SUCCESS != in_cpWork->GetResult())
	{
		cpPC->AddErrorCnt("AsyncDBWork\\NAsyncDBMgr.cpp", 1326, 4, timeGetTime());
		return;
	}
	cpPC->OnDeleteFamilyAfter();
}

// OFFSET: 0x006D03A3
// FUNCTION: fn_18086
void NAsyncDBMgr::ProcessDBWork_DeleteCoupleDBWork(CDeleteCoupleADBWork* const in_cpWork)
{
	CPC* cpPC = CCharacterMgr::GetObj()->FindPCByGID(in_cpWork->GetGID());
	if (NULL == cpPC)
		return;

	const int EFST_NOACTION_WAIT_Identity = cpPC->GetEffective(EFST_NOACTION_WAIT, 0);
	if (0 == EFST_NOACTION_WAIT_Identity)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 0x650, "[EFST_NOACTION_WAIT] %d,%d,%d",
			cpPC->GetEffective(EFST_NOACTION_WAIT, 0), cpPC->GetEffective(EFST_NOACTION_WAIT, 1),
			cpPC->GetEffective(EFST_NOACTION_WAIT, 2));
		cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 0x656, 4, timeGetTime());
		return;
	}
	if (EFST_NOACTION_WAIT_Identity == in_cpWork->GetIdentity())
		cpPC->ResetEffective(EFST_NOACTION_WAIT, EFST_NOACTION_WAIT_Identity);

	if (CDeleteCoupleADBWork::RESULT_SUCCESS != in_cpWork->GetResult())
	{
		cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 0x660, 4, timeGetTime());
		return;
	}
	cpPC->OnDeleteCoupleAfter();
}

// OFFSET: 0x006D0585
// FUNCTION: fn_18089
void NAsyncDBMgr::ProcessDBWork_Elemenal_Delete(CElementalDeleteADBWork* const in_cpWork)
{
	CPC* cpPC = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_cpWork->GetID(), PC_TYPE);
	if (NULL == cpPC)
		return;
	if (cpPC->GetCharacterID() != in_cpWork->GetGID())
		return;

	const int EFST_NOACTION_WAIT_Identity = cpPC->GetEffective(EFST_NOACTION_WAIT, 0);
	if (0 == EFST_NOACTION_WAIT_Identity)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 1705, "[EFST_NOACTION_WAIT] %d,%d,%d",
			cpPC->GetEffective(EFST_NOACTION_WAIT, 0), cpPC->GetEffective(EFST_NOACTION_WAIT, 1),
			cpPC->GetEffective(EFST_NOACTION_WAIT, 2));
		cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 1710, 4, timeGetTime());
		return;
	}
	if (EFST_NOACTION_WAIT_Identity == in_cpWork->GetIdentity())
		cpPC->ResetEffective(EFST_NOACTION_WAIT, EFST_NOACTION_WAIT_Identity);
}

// OFFSET: 0x006D0DED
// FUNCTION: fn_18098
void NAsyncDBMgr::ProcessDBWork_LoadWaprInfoDBWork(CLoadWarpInfoADBWork* const in_cpWork)
{
	CPC* cpPC = CCharacterMgr::GetObj()->FindPCByGID(in_cpWork->GetGID());
	if (NULL == cpPC)
		return;

	if (CLoadWarpInfoADBWork::RESULT_SUCCESS != in_cpWork->GetResult())
	{
		cpPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\nasyncdbmgr.cpp", 0x6c9, 4, timeGetTime());
		return;
	}

	if (0 == in_cpWork->GetLoadType())
	{
		cpPC->m_pcSkill.SetWarpInfo(*in_cpWork->GetWarpInfo());
		return;
	}

	cpPC->m_pcSkill.SetStarPlaceInfo(*in_cpWork->GetWarpInfo());
	const int SkillLevel = cpPC->m_pcSkill.GetSkillLevel(SKID_SG_KNOWLEDGE, TRUE);
	if (SkillLevel > 0)
		CCharacterMgr::GetObj()->SendMsg(NULL, cpPC, CM_SKILL_SG_KNOWLEDGE, SKID_SG_KNOWLEDGE, 0, SkillLevel,
			MSGpar::CVar());
}

namespace
{
// OFFSET: 0x006CEB92
// FUNCTION: fn_18061
CTask_SendSchedulerGuildStorageLog::CTask_SendSchedulerGuildStorageLog(const std::vector<GUILDSTORAGE_LOG_INFO> in_List)
	: CTask(115, timeGetTime()), m_Unknown(0), m_List(in_List)
{
}

// OFFSET: 0x006CECE8
// FUNCTION: fn_18063
CTask_SendSchedulerGuildStorageLog::~CTask_SendSchedulerGuildStorageLog()
{
}

// OFFSET: 0x006CEE0E
// FUNCTION: fn_18066
bool CTask_SendSchedulerGuildStorageLog::operator()(CActor* in_cpActor)
{
	PACKET_ZC_ACK_GUILDSTORAGE_LOG header = { 0 };
	header.PacketType = 0x9da;
	if (m_List.empty())
	{
		header.PacketLength = sizeof(header);
		header.result = 2;
		in_cpActor->Send(sizeof(header), (char*)&header);
		return true;
	}
	else
	{
		std::vector<unsigned char> buf;
		buf.insert(buf.end(), (unsigned char*)&header, (unsigned char*)&header + sizeof(header));
		if (m_List.size() >= 30)
		{
			for (int i = 0; i < 30; ++i)
			{
				const GUILDSTORAGE_LOG_INFO info = m_List.back();
				buf.insert(buf.end(), (unsigned char*)&info, (unsigned char*)&info + sizeof(info));
				m_List.pop_back();
			}
			PACKET_ZC_ACK_GUILDSTORAGE_LOG* packet = (PACKET_ZC_ACK_GUILDSTORAGE_LOG*)&buf[0];
			packet->count = 30;
			packet->PacketLength = (short)buf.size();
			if (m_List.size() == 0)
			{
				packet->result = 1;
				in_cpActor->Send(packet->PacketLength, (char*)packet);
			}
			else
			{
				packet->result = 0;
				in_cpActor->Send(packet->PacketLength, (char*)packet);
				m_Time = timeGetTime() + 100;
				return false;
			}
		}
		else
		{
			for (std::vector<GUILDSTORAGE_LOG_INFO>::iterator it = m_List.begin(); it != m_List.end(); ++it)
			{
				const GUILDSTORAGE_LOG_INFO info = *it;
				buf.insert(buf.end(), (unsigned char*)&info, (unsigned char*)&info + sizeof(info));
			}
			PACKET_ZC_ACK_GUILDSTORAGE_LOG* packet = (PACKET_ZC_ACK_GUILDSTORAGE_LOG*)&buf[0];
			packet->result = 1;
			packet->count = (short)m_List.size();
			packet->PacketLength = (short)buf.size();
			in_cpActor->Send(packet->PacketLength, (char*)packet);
			m_List.clear();
		}
		return true;
	}
}
}
