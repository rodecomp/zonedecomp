// PC0rd0.obj: the player's buying store and store search, and the All class' Ray of Protection (base build PDB).
// (CPC's members it reads that PC.h doesn't name yet are named there now.)
#include "PC.h"
#include "CharacterMgr.h"
#include "SkillID.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfoMgr.h"
#include "SSIMgr.h"
#include "MSG_TYPE.h"
#include "ZoneEnums.h"

// OFFSET: 0x004A3B47
// FUNCTION: fn_04448
void CPC::OnBuyingStore(int, int, PARAMVALUE in_pData, MSGpar::CVar)
{
	// CM_SKILL_BUYING_STORE carries the data in par3 (SK_ALL_BUYING_STORE::OnMsg)
	const MSG_TYPE_VENDING* data = (const MSG_TYPE_VENDING*)in_pData;
	static CSkillTypeInfo* cpSK_ALL_BUYING_STORE = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_ALL_BUYING_STORE);

	if (m_lockCounter > 0 || m_characterInfo.roomID != 0)
		return;

	const int in_SKLevel = data->data3;
	if (in_SKLevel > 1)
	{
		std::pair<bool, int> result = cpSK_ALL_BUYING_STORE->IsSpellConditionGratify2nd(this, NULL, in_SKLevel,
			data->data2);
		if (!result.first)
		{
			this->SkillUseAck(SKID_ALL_BUYING_STORE, 0, false, (unsigned char)result.second);
			return;
		}
	}

	this->ReduceSPByUseSkill(data->data2);
	if (in_SKLevel > 1)
		this->ConsumeItemByUseSkill(6377, 1, false);
	this->SetEffective(EFST_STOP, 9999, 1, 0, 0, 0);
	++m_lockCounter;

	struct
	{
		short header;
		unsigned char maxItemCnt;
	} packet;
	packet.header = 0x810;
	packet.maxItemCnt = (unsigned char)data->data1;
	m_MaxItemCnt_BuyingStore = (unsigned char)data->data1;
	this->Send(3, (char*)&packet);
}

void CPC::OnNotifyItemInfoInBuyingStore(unsigned long in_AID)
{
	m_pcitemInventoryMgr.NotifyItemInfoInBuyingStore(in_AID);
}

// OFFSET: 0x004A3C8C
// FUNCTION: fn_04450
void CPC::OnReqClickToBuyingStore(unsigned long in_AID)
{
	CCharacterMgr::GetObj()->SendMsg(this, in_AID, CM_NOTIFY_ITEMINFO_INBUYUNG_STORE, GetAccountID(), 0, 0, MSGpar::CVar());
}

// OFFSET: 0x004A3CBA
// FUNCTION: fn_04451
void CPC::OpenSearchStoreInfo(int in_OpenType, int in_LimitSearchCnt)
{
	m_SSI_OpenType = in_OpenType;
	m_SSI_LimitSearchCnt = in_LimitSearchCnt;

#pragma pack(push, 1)
	struct
	{
		short header;
		short openType;
		char limitSearchCnt;
	} packet;
#pragma pack(pop)
	packet.header = 0x83a;
	packet.openType = (short)in_OpenType;
	packet.limitSearchCnt = (char)in_LimitSearchCnt;
	this->Send(5, (char*)&packet);
}

// OFFSET: 0x004A349B
// FUNCTION: fn_04441
void CPC::ClearSearchStoreInfo()
{
	this->ResetEffective(EFST_SEARCH_STORE_INFO, 0);
	m_SSI_LimitSearchCnt = 0;
	m_SSI_OpenType = -1;
	STORE_SEARCH2::CStoreSearchMgr2::GetObj()->DeleteSearchData(GetAccountID());
}

// OFFSET: 0x004A33CD
// FUNCTION: fn_04438
CPC::SKILL_RETURN CPC::ALL_RAY_OF_PROTECTION(const MSG_TYPE_SKILLDATA& in_Data)
{
	this->SetEffective(EFST_RAY_OF_PROTECTION, 60000, 1, 0, 0, 0);
	return SKILL_RETURN_SUCCESS;
}
