// NAsyncDBMgr: the asynchronous DB work manager (AsyncDBWork/NAsyncDBMgr.cpp, base build PDB): its DB threads take
// the works from the request queue and hand them back through the response queue; Process runs each finished work's
// result into the character it belongs to (CPC and its parts, no source) and recycles it.
#pragma once
#include "AegisBuilds.h"
#include "NObject.h"
#include "NInter.h"
#include "NInterMessageQueue.h"
#include <string>
#include <vector>

class NAsyncDBWork;
class NAsyncDBThread;
class NAsyncDBRequestCircularQueue;
class NAsyncDBResponseCircularQueue;
class CSaveAllADBWork;
class CLogonPermitADBWork;
class CSaveSkillADBWork;
class CLoadStoreADBWork;
class CSaveStoreADBWork;
class CLoadCartADBWork;
class CSaveCartADBWork;
class CMercenaryCreateADBWork;
class CMercenaryDeleteADBWork;
class CSkill3rdUpdateADBWork;
class CSkill3rdResetADBWork;
class CChangeJobADBWork;
class CTranscendentJobADBWork;
class CEffect3rdUpdateAllADBWork;
class CLoadCharNameADBWork;
class CPartyBookingInsertADBWork;
class CPartyBookingDeleteADBWork;
class CPartyBookingUpdateADBWork;
class CElementalCreateADBWork;
class CElementalDeleteADBWork;
class CInsertCoupleADBWork;
class CInsertFamilyADBWork;
class CDeleteFamilyADBWork;
class CDeleteCoupleADBWork;
class CLoadWarpInfoADBWork;
class CLoadGuildStoreADBWork;
class CGuildStoreUpdateItemADBWork;
class CInsertGuildStorageLogADBWork;
class CSelectGuildStorageLogADBWork;
class CBargainSaleItemInsertADBWork;
class CBargainSaleItemInitADBWork;
class CBargainSaleItemSelectADBWork;
class CBankingCheckADBWork;
class CBankingDepositADBWork;
class CBankingWithdrawADBWork;

class NAsyncDBMgr : public NObject, public NInter
{
private:
	static NAsyncDBMgr* m_cpSelf;
	const int MAX_ASYNCDB_WORK;
	const int MAX_TASK_NUM_PER_PROCESSLOOP;
	bool m_bOK;
	NAsyncDBRequestCircularQueue* m_cpRequestCircularQueue;
	NAsyncDBResponseCircularQueue* m_cpReponseCircularQueue;
	NInterMessageQueue m_MessageQueue;
	std::vector<NAsyncDBThread*> m_WorkThreadContainer;
	int m_WorkThreadGroupID;

private:
	bool Create(const std::string in_ODBCConnectionStr);
	void Destory();
	void ProcessMessage();
	void ProcessDBWork(NAsyncDBWork* const in_cpWork);
	void ProcessDBWork_SAVE_ALL(CSaveAllADBWork* const in_cpWork);
	void ProcessDBWork_LogonPermit(CLogonPermitADBWork* const in_cpWork);
	void ProcessDBWork_SAVE_SKILL(CSaveSkillADBWork* const in_cpWork);
	void ProcessDBWork_LOAD_STORE(CLoadStoreADBWork* const in_cpWork);
	void ProcessDBWork_SAVE_STORE(CSaveStoreADBWork* const in_cpWork);
	void ProcessDBWork_LOAD_CART(CLoadCartADBWork* const in_cpWork);
	void ProcessDBWork_SAVE_CART(CSaveCartADBWork* const in_cpWork);
	void ProcessDBWork_MERCENARY_CREATE(CMercenaryCreateADBWork* const in_cpWork);
	void ProcessDBWork_MERCENARY_DELETE(CMercenaryDeleteADBWork* const in_cpWork);
	void ProcessDBWork_SAVE_EFFECTIVEINFO(NAsyncDBWork* const in_cpWork) {}  // named in the base build's PDB: nothing to do
	void ProcessDBWork_Skill3rdUpdate(CSkill3rdUpdateADBWork* const in_cpWork);
	void ProcessDBWork_Skill3rdReset(CSkill3rdResetADBWork* const in_cpWork);
	void ProcessDBWork_ChangeJob(CChangeJobADBWork* const in_cpWork);
	void ProcessDBWork_TranscendentJob(CTranscendentJobADBWork* const in_cpWork);
	void ProcessDBWork_Effect3rdUpdateAll(CEffect3rdUpdateAllADBWork* const in_cpWork);
	void ProcessDBWork_LoadCharName(CLoadCharNameADBWork* const in_cpWork);
	void ProcessDBWork_PartyBookingInsert(CPartyBookingInsertADBWork* const in_cpWork);
	void ProcessDBWork_PartyBookingDelete(CPartyBookingDeleteADBWork* const in_cpWork);
	void ProcessDBWork_PartyBookingUpdate(CPartyBookingUpdateADBWork* const in_cpWork);
	void ProcessDBWork_Elemenal_Create(CElementalCreateADBWork* const in_cpWork);
	void ProcessDBWork_Elemenal_Delete(CElementalDeleteADBWork* const in_cpWork);
	void ProcessDBWork_InsertCouple(CInsertCoupleADBWork* const in_cpWork);
	void ProcessDBWork_InsertFamilyADBWork(CInsertFamilyADBWork* const in_cpWork);
	void ProcessDBWork_DeleteFamilyADBWork(CDeleteFamilyADBWork* const in_cpWork);
	void ProcessDBWork_DeleteCoupleDBWork(CDeleteCoupleADBWork* const in_cpWork);
	void ProcessDBWork_LoadWaprInfoDBWork(CLoadWarpInfoADBWork* const in_cpWork);
	void ProcessDBWork_LOAD_GUILDSTORE(CLoadGuildStoreADBWork* const in_cpWork);
	void ProcessDBWork_SAVE_GUILDSTORE(CGuildStoreUpdateItemADBWork* const in_cpWork);
	void ProcessDBWork_INSERT_GUILDSTORAGE_LOG(CInsertGuildStorageLogADBWork* const in_cpWork);
	void ProcessDBWork_SELECT_GUILDSTORAGE_LOG(CSelectGuildStorageLogADBWork* const in_cpWork);
	void ProcessDBWork_INSERT_BARGAINSALE_ITEM(CBargainSaleItemInsertADBWork* const in_cpWork);
	void ProcessDBWork_INIT_BARGAINSALE_ITEM(CBargainSaleItemInitADBWork* const in_cpWork);
	void ProcessDBWork_SELECT_BARGAINSALE_ITEM(CBargainSaleItemSelectADBWork* const in_cpWork);
	void ProcessDBWork_UPDATE_BARGAINSALE_ITEM(NAsyncDBWork* const in_cpWork) {}  // nothing to do after these two
	void ProcessDBWork_DELETE_BARGAINSALE_ITEM(NAsyncDBWork* const in_cpWork) {}
	void AddBargainSaleItems(CBargainSaleItemInitADBWork* const in_cpWork);
	void ProcessDBWork_BANKING_CHECK(CBankingCheckADBWork* const in_cpWork);  // 0x6cf9e1
	void ProcessDBWork_BANKING_DEPOSIT(CBankingDepositADBWork* const in_cpWork);  // 0x6cfae5
	void ProcessDBWork_BANKING_WITHDRAW(CBankingWithdrawADBWork* const in_cpWork);  // 0x6cfe09

public:
	const bool isOK() const;
	bool Start();
	void Stop();
	void Process();
	bool RequestWork(NAsyncDBWork* in_cpWork);
	virtual void PostInterMessage(const unsigned int in_FromInter, const unsigned long in_ExecTimeMS,
		const int in_Message, const int in_wParam, const int in_lParam);
	virtual bool PeekInterMessage(const unsigned long in_ExecTimeMS, unsigned int& out_FromInter, int& out_Message,
		int& out_wParam, int& out_lParam, const bool in_bRemove);

public:
	static NAsyncDBMgr* GetObj() { return m_cpSelf; }
	static bool CreateInstance(const std::string in_ODBCConnectionStr);
	static void DestoryInstance();

private:
	NAsyncDBMgr(const std::string in_ODBCConnectionStr);
	virtual ~NAsyncDBMgr();
};
