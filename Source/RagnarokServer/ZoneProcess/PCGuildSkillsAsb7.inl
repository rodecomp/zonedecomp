// ASB7's guild skills from the skill script, included by PC.cpp. ASB7 has them as functions with the player and the
// skill's data; the names of the helpers are ours.
#include "AgitMapRes.h"
#include "MAPMOVE_MSG.h"
#include "SkillOperationAsb7.h"
#include "Skills/SK_GD_CHARGESHOUT_FLAG.h"
#include "Skills/SK_GD_EMERGENCY_MOVE.h"

namespace
{
const int GUILD_FLAG_JOB = 20269;

// OFFSET: 0x004A367D
// FUNCTION: fn_04445
CActor::SKILL_RETURN GD_CHARGESHOUT_BEATING(CPC* pc, const MSG_TYPE_SKILLDATA& in_Data)
{
	if (pc->m_mapRes == NULL)
		return CActor::SKILL_RETURN_FAIL;
	if (!pc->m_mapRes->IsAgit())
		return CActor::SKILL_RETURN_FAIL;
	const CAgitMapRes::GUILD_FLAG flag = static_cast<CAgitMapRes*>(pc->m_mapRes)->GetGuildFlag(pc->GetGDID());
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
	const CAgitMapRes::GUILD_FLAG old = agit->GetGuildFlag(pc->GetGDID());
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

// 0x4a30a8
struct GD_EMERGENCY_MOVE_Operation : public SkillStuff::OperationCharacter_BT
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;

	explicit GD_EMERGENCY_MOVE_Operation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CCharacter* in_cpCharacter) const
	{
		if (in_cpCharacter->GetType() == PC_TYPE && m_cpPC->IsMyGuildMember(in_cpCharacter, 1))
			m_List.push_back(in_cpCharacter);
	}
};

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
	for (std::vector<CCharacter*>::const_iterator it = operation.m_List.begin(); it != operation.m_List.end(); ++it)
	{
		CCharacter* const character = *it;
		character->SetEffective(EFST_MOVHASTE_POTION, lifeTM, speed, 0, 0, 0);
		character->OnShowEffect(0x207);
	}
	pc->NotifyUseSkill(SKID_GD_EMERGENCY_MOVE, pc->GetAccountID(), pc->GetAccountID(), in_Data.skLevel, true);
	pc->BeginSkillPostDelay(SKID_GD_EMERGENCY_MOVE, in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}
}

// OFFSET: 0x0049BDB4
// FUNCTION: fn_04225
void CPC::OPSkillToGuild2(int SKID, int target, int par, MSGpar::CVar)
{
	if (m_mapRes == NULL)
		return;
	CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)SKID);
	if (info == NULL)
	{
		SkillUseAck((unsigned short)SKID, 0, false, USESKILL_FAIL);
		return;
	}
	CCharacter* targetActor = CCharacterMgr::GetObj()->FastFindCharacter(target);
	const MSG_TYPE_SKILLDATA& data = *(MSG_TYPE_SKILLDATA*)par;
	const std::pair<bool, int> condition = info->IsSpellConditionGratify2nd(this, targetActor,
		data.skLevel, data.spCost);
	if (!condition.first)
	{
		SkillUseAck((unsigned short)data.SKID, 0, false, condition.second);
		return;
	}
	switch (SKID)
	{
	case SKID_GD_CHARGESHOUT_FLAG:
		GD_CHARGESHOUT_FLAG(this, data);
		break;
	case SKID_GD_CHARGESHOUT_BEATING:
		GD_CHARGESHOUT_BEATING(this, data);
		break;
	case SKID_GD_EMERGENCY_MOVE:
		GD_EMERGENCY_MOVE(this, data);
		break;
	}
}
