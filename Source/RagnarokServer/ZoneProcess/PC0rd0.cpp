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
#include "AgitMapRes.h"
#include "MAPMOVE_MSG.h"
#include "MonParameterMgr.h"
#include "PACKET_NZ_NEWNPC.h"
#include "NPC.h"
#include "PCGuildSkills.h"
#include "SkillOperationAsb7.h"
#include "Skills/SK_GD_CHARGESHOUT_FLAG.h"
#include "Skills/SK_GD_EMERGENCY_MOVE.h"
#include "Skills/SkillTypeInfoAsb7.h"
#include "CPCFriendClass.h"
#include "CMyPoint.h"
#include "PCStuff.h"
#include "ZoneProcessStuff.h"

namespace
{
const int GUILD_FLAG_JOB = 20269;

struct GD_EMERGENCY_MOVE_Operation : public SkillStuff::Operation_BT_V2
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;

	// INLINED
	explicit GD_EMERGENCY_MOVE_Operation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// OFFSET: 0x004A30A8
	// FUNCTION: fn_04433
	virtual void operator()(CCharacter* in_cpCharacter) const
	{
		if (in_cpCharacter->GetType() == PC_TYPE && m_cpPC->IsMyGuildMember(in_cpCharacter, 1))
			m_List.push_back(in_cpCharacter);
	}
};
}

// OFFSET: 0x004A3B47
// FUNCTION: fn_04448
void CPC::OnBuyingStore(int, int, PARAMVALUE in_pData)
{
	// CM_SKILL_BUYING_STORE carries the data in par3 (SK_ALL_BUYING_STORE::OnMsg)
	static CSkillTypeInfo* cpSK_ALL_BUYING_STORE = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_ALL_BUYING_STORE);

	if (m_lockCounter > 0 || m_characterInfo.roomID != 0)
		return;

	const MSG_TYPE_VENDING* data = (const MSG_TYPE_VENDING*)in_pData;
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
	CStoreSearchMgr2::GetObj()->DeleteSearchData(GetAccountID());
}

// OFFSET: 0x004A33CD
// FUNCTION: fn_04438
CPC::SKILL_RETURN CPC::ALL_RAY_OF_PROTECTION(const MSG_TYPE_SKILLDATA& in_Data)
{
	this->SetEffective(EFST_RAY_OF_PROTECTION, 60000, 1, 0, 0, 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004A367D
// FUNCTION: fn_04445
CActor::SKILL_RETURN GD_CHARGESHOUT_BEATING(CPC* pc, const MSG_TYPE_SKILLDATA& in_Data)
{
	if (pc->m_mapRes == NULL)
		return CActor::SKILL_RETURN_FAIL;
	if (!pc->m_mapRes->IsAgit())
		return CActor::SKILL_RETURN_FAIL;
	CAgitMapRes* agit = static_cast<CAgitMapRes*>(pc->m_mapRes);
	const CAgitMapRes::lcChargeShoutFlagInfo flag = agit->GetGuildFlag(pc->GetGDID());
	if (flag.AID == 0)
		return CActor::SKILL_RETURN_FAIL;
	pc->BeginSkillPostDelay(SKID_GD_CHARGESHOUT_BEATING, in_Data.skLevel);
	MAPMOVE_MSG move;
	strncpy_s(move.mapName, 16, pc->m_mapRes->GetName(), _TRUNCATE);
	move.type = 0;
	move.xPos = (short)flag.xPos;
	move.yPos = (short)flag.yPos;
	CCharacterMgr::GetObj()->SendMsg(NULL, pc, CM_MAPMOVE, (int)&move, 3, 0, MSGpar::CVar());
	return CActor::SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004A373B
// FUNCTION: fn_04446
CActor::SKILL_RETURN GD_CHARGESHOUT_FLAG(CPC* pc, const MSG_TYPE_SKILLDATA& in_Data)
{
	// GLOBAL: gl_03870
	static SK_GD_CHARGESHOUT_FLAG* cpSK_GD_CHARGESHOUT_FLAG = static_cast<SK_GD_CHARGESHOUT_FLAG*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GD_CHARGESHOUT_FLAG));
	if (pc->m_mapRes == NULL)
		return CActor::SKILL_RETURN_FAIL;
	if (!pc->m_mapRes->IsAgit())
		return CActor::SKILL_RETURN_FAIL;
	CAgitMapRes* agit = static_cast<CAgitMapRes*>(pc->m_mapRes);
	const CAgitMapRes::lcChargeShoutFlagInfo old = agit->GetGuildFlag(pc->GetGDID());
	if (old.AID != 0)
	{
		CCharacter* npc = CCharacterMgr::GetObj()->FindCharacter(old.AID, 1);
		if (npc != NULL)
			CCharacterMgr::GetObj()->SendMsg(NULL, npc, CM_DISAPPEAR, 2, 0, 0, MSGpar::CVar());
		return CActor::SKILL_RETURN_FAIL;
	}
	if (g_monParameter.GetMonsterName(GUILD_FLAG_JOB) == NULL)
		return CActor::SKILL_RETURN_FAIL;
	const int type = g_monParameter.GetMonsterType(GUILD_FLAG_JOB);
	if (type == -1)
		return CActor::SKILL_RETURN_FAIL;
	PACKET_NZ_NEWNPC packet = {0};
	packet.xPos = (short)pc->GetParameterValue64(VAR_CURXPOS);
	packet.yPos = (short)pc->GetParameterValue64(VAR_CURYPOS);
	packet.xSize = 1;
	packet.ySize = 1;
	packet.force = true;
	packet.spriteType = GUILD_FLAG_JOB;
	packet.direction = 0;
	packet.npcType = (unsigned char)type;
	packet.RegenMinTime = 1;
	packet.RegenMaxTime = 1;
	packet.RegenType = 0;
	strncpy_s(packet.mapName, 16, pc->GetMapName(), _TRUNCATE);
	strncpy_s(packet.NPCName, 24, pc->GetGuildName() == NULL ? "unknown" : pc->GetGuildName(), _TRUNCATE);
	CNPC* npc = CCharacterMgr::GetObj()->AddNPC(&packet, GUILD_FLAG_JOB, 0);
	if (npc == NULL)
		return CActor::SKILL_RETURN_FAIL;
	npc->SetMyCreatorPCAID(0, 300000);
	npc->UpdateParameterValue(VAR_GDID, pc->GetGDID());
	agit->AddGuildFlag((int)npc->GetParameterValue64(VAR_GDID), npc->GetAccountID(),
		(int)npc->GetParameterValue64(VAR_CURXPOS), (int)npc->GetParameterValue64(VAR_CURYPOS));
	pc->NotifyUseSkill(SKID_GD_CHARGESHOUT_FLAG, pc->GetAccountID(), pc->GetAccountID(), in_Data.skLevel, true);
	pc->BeginSkillPostDelay(SKID_GD_CHARGESHOUT_FLAG, in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004A39A9
// FUNCTION: fn_04447
CActor::SKILL_RETURN GD_EMERGENCY_MOVE(CPC* pc, const MSG_TYPE_SKILLDATA& in_Data)
{
	if (pc->GetMapRes() == NULL)
		return CActor::SKILL_RETURN_FAIL;
	// GLOBAL: gl_03871
	static SK_GD_EMERGENCY_MOVE* cpSK_GD_EMERGENCY_MOVE = (SK_GD_EMERGENCY_MOVE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GD_EMERGENCY_MOVE);
	GD_EMERGENCY_MOVE_Operation operation(pc);
	CMapRes* const mapRes = pc->m_mapRes;
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(mapRes, (int)pc->GetParameterValue64(VAR_CURXPOS),
		(int)pc->GetParameterValue64(VAR_CURYPOS), cpSK_GD_EMERGENCY_MOVE->GetRange(in_Data.skLevel)), operation);
	const int lifeTM = cpSK_GD_EMERGENCY_MOVE->GetLifeTM(in_Data.skLevel);
	const int speed = cpSK_GD_EMERGENCY_MOVE->GetSpeed(in_Data.skLevel);
	if (!operation.m_List.empty())
	{
		for (std::vector<CCharacter*>::const_iterator it = operation.m_List.begin(); it != operation.m_List.end(); ++it)
		{
			CCharacter* const character = *it;
			character->SetEffective(EFST_MOVHASTE_POTION, lifeTM, speed, 0, 0, 0);
			character->OnShowEffect(0x207);
		}
	}
	pc->NotifyUseSkill(SKID_GD_EMERGENCY_MOVE, pc->GetAccountID(), pc->GetAccountID(), in_Data.skLevel, true);
	pc->BeginSkillPostDelay(SKID_GD_EMERGENCY_MOVE, in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004A3D1E
// FUNCTION: fn_04453
CActor::SKILL_RETURN CPCFriendClass::WE_CALLALLFAMILY(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	// GLOBAL: gl_04110
	static SK_WE_CALLALLFAMILY* cpSK_WE_CALLALLFAMILY = static_cast<SK_WE_CALLALLFAMILY*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WE_CALLALLFAMILY));
	if (in_cpPC->m_marriageInfo.partnerGID == 0)
		return CActor::SKILL_RETURN_FAIL;
	if (in_cpPC->GetMapRes() == NULL)
		return CActor::SKILL_RETURN_FAIL;
	if (in_cpPC->m_characterInfo.GroupID == 0)
		return CActor::SKILL_RETURN_FAIL;
	int x = 0;
	int y = 0;
	in_cpPC->GetParameterValue(VAR_CURXPOS, x);
	in_cpPC->GetParameterValue(VAR_CURYPOS, y);
	const std::pair<bool, CMyPoint> freePos = FindFreeCallPos(x, y, 0, in_cpPC->GetMapRes(), true);
	if (freePos.first == false)
	{
		SendPacket_ZC_MSG_SKILL(in_cpPC, SKID_WE_CALLALLFAMILY, 0xb89);
		return CActor::SKILL_RETURN_FAIL;
	}
	x = freePos.second.x();
	y = freePos.second.y();
	std::vector<unsigned long> family;
	family.push_back(in_cpPC->m_marriageInfo.partnerGID);
	if (in_cpPC->m_familyInfo.familyIndex > 0)
	{
		if (in_cpPC->m_familyInfo.baby == in_cpPC->GetCharacterID())
			return CActor::SKILL_RETURN_FAIL;
		family.push_back(in_cpPC->m_familyInfo.baby);
	}
	for (std::vector<unsigned long>::const_iterator it = family.begin(), end = family.end(); it != end; ++it)
	{
		CPC* member = CCharacterMgr::GetObj()->FindPCByGID(*it);
		if (member == NULL)
			continue;
		if (member->GetMapID() != in_cpPC->GetMapID())
			continue;
		if (member->m_characterInfo.GroupID != in_cpPC->m_characterInfo.GroupID)
			continue;
		MAPMOVE_MSG msg;
		memcpy_s(msg.mapName, sizeof(msg.mapName), in_cpPC->GetMapRes()->m_mapName, sizeof(msg.mapName));
		msg.type = 0;
		msg.xPos = (short)x;
		msg.yPos = (short)y;
		if (member->GetState() == CHARACTER_STATE_DEAD)
			continue;
		CCharacterMgr::GetObj()->SendMsg(NULL, member, CM_MAPMOVE, (int)&msg, 3, 0, MSGpar::CVar());
	}
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	return CActor::SKILL_RETURN_SUCCESS;
}
