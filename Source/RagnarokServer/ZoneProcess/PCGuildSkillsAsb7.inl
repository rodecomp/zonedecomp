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

// 0x4a367d: the member goes to the guild's flag
CActor::SKILL_RETURN GD_CHARGESHOUT_BEATING(CPC* pc, const MSG_TYPE_SKILLDATA& in_Data)
{
	if (pc->m_mapRes == NULL || !pc->m_mapRes->IsAgit())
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

// 0x4a373b: a flag where the player stands, for five minutes; the skill takes away the one that stands already
CActor::SKILL_RETURN GD_CHARGESHOUT_FLAG(CPC* pc, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_GD_CHARGESHOUT_FLAG* cpSK_GD_CHARGESHOUT_FLAG = static_cast<SK_GD_CHARGESHOUT_FLAG*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GD_CHARGESHOUT_FLAG));
	if (pc->m_mapRes == NULL || !pc->m_mapRes->IsAgit())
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
	int x = 0;
	int y = 0;
	pc->GetParameterValue(VAR_CURXPOS, x);
	pc->GetParameterValue(VAR_CURYPOS, y);
	packet.xPos = (short)x;
	packet.yPos = (short)y;
	packet.spriteType = GUILD_FLAG_JOB;
	packet.RegenMinTime = 1;
	packet.RegenMaxTime = 1;
	packet.npcType = (unsigned char)type;
	packet.xSize = 1;
	packet.ySize = 1;
	packet.force = true;
	strncpy_s(packet.mapName, 16, pc->m_mapRes->GetName(), _TRUNCATE);
	const char* guildName = pc->GetGuildName();
	strncpy_s(packet.NPCName, 24, guildName != NULL ? guildName : "unknown", _TRUNCATE);
	CNPC* npc = CCharacterMgr::GetObj()->AddNPC(&packet, GUILD_FLAG_JOB, 0);
	if (npc == NULL)
		return CActor::SKILL_RETURN_FAIL;
	npc->SetMyCreatorPCAID(0, 300000);
	npc->UpdateParameterValue(VAR_GDID, pc->GetGDID());
	int GDID = 0;
	npc->GetParameterValue(VAR_GDID, GDID);
	npc->GetParameterValue(VAR_CURXPOS, x);
	npc->GetParameterValue(VAR_CURYPOS, y);
	agit->AddGuildFlag(GDID, npc->GetAccountID(), x, y);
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

// 0x4a39a9: the guild and its allies around the player walk faster
CActor::SKILL_RETURN GD_EMERGENCY_MOVE(CPC* pc, const MSG_TYPE_SKILLDATA& in_Data)
{
	if (pc->m_mapRes == NULL)
		return CActor::SKILL_RETURN_FAIL;
	static SK_GD_EMERGENCY_MOVE* cpSK_GD_EMERGENCY_MOVE = (SK_GD_EMERGENCY_MOVE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GD_EMERGENCY_MOVE);
	int x = 0;
	int y = 0;
	pc->GetParameterValue(VAR_CURXPOS, x);
	pc->GetParameterValue(VAR_CURYPOS, y);
	GD_EMERGENCY_MOVE_Operation operation(pc);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(pc->m_mapRes, x, y, cpSK_GD_EMERGENCY_MOVE->GetRange(in_Data.skLevel)),
		operation);
	const int lifeTM = cpSK_GD_EMERGENCY_MOVE->GetLifeTM(in_Data.skLevel);
	const int speed = cpSK_GD_EMERGENCY_MOVE->GetSpeed(in_Data.skLevel);
	for (std::vector<CCharacter*>::const_iterator it = operation.m_List.begin(); it != operation.m_List.end(); ++it)
	{
		(*it)->SetEffective(EFST_MOVHASTE_POTION, lifeTM, speed, 0, 0, 0);
		(*it)->OnShowEffect(0x207);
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
