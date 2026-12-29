// ActorThirdJob.obj: CActor's third job skill dispatch, knock back and the skill notice (base build PDB).
#include "../shared/AegisChanges.h"
#include "../../common/packet.h"
#include "GameNames.h"
#include "PC.h"
#include "CharacterMgr.h"
#include "MSG_TYPE.h"
#include "SkillID.h"
#include "ZoneEnums.h"
#include "PACKET_ZC_NOTIFY_SKILL2.h"
#include <mmsystem.h>
#include <string.h>
#include "SKILLATTACK_MSG.h"
#include "SkillTypeInfo2.h"
#include "SkillTypeInfoMgr.h"
#include <vector>

namespace SkillStuff
{
const std::vector<CActor*> GetNeighborActorList(CMapRes* in_cpMapRes, int in_xPos, int in_yPos, int in_Range);
}

#include "SkillOperationAsb7.h"
#include "Skills/SkillTypeInfoAsb7.h"
namespace
{
// 0x56f62e, the name is ours: Critical Wound for everybody around the target but the bosses
struct NPC_WIDECRITICALWOUNDoperation : public SkillStuff::OperationCharacter_BT
{
	CActor* m_cpActor;
	int m_Level;
	int m_Percent;
	int m_Seconds;

	void operator()(CCharacter* in_cpTarget) const
	{
		if (m_cpActor == in_cpTarget)
			return;
		int monsterClass = 0;
		in_cpTarget->GetParameterValue(VAR_CLASS, monsterClass);
		if (monsterClass == 1)
			return;
		if (in_cpTarget->IsTarget(m_cpActor, m_cpActor->GetType() == NPC_MOB_TYPE ? 8 : 0) == 0)
			return;
		in_cpTarget->SetEffective(EFST_CRITICALWOUND, m_Seconds * 1000, m_Percent, 0, 0, 0);
	}
};
}

// 0x56f8f2
CActor::SKILL_RETURN CActor::NPC_WIDECRITICALWOUND(int in_Level, CCharacter* in_cpTarget)
{
	static SK_NPC_WIDECRITICALWOUND* cpSK_NPC_WIDECRITICALWOUND = static_cast<SK_NPC_WIDECRITICALWOUND*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_WIDECRITICALWOUND));
	const int range = cpSK_NPC_WIDECRITICALWOUND->GetVAL3(in_Level);
	int xPos = 0;
	int yPos = 0;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, xPos);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, yPos);
	{
		const std::vector<CCharacter*> targets = SkillStuff::GetNeighborCharacterList(m_mapRes, xPos, yPos, range);
		NPC_WIDECRITICALWOUNDoperation op;
		op.m_Seconds = cpSK_NPC_WIDECRITICALWOUND->GetVAL2(in_Level);
		op.m_Percent = cpSK_NPC_WIDECRITICALWOUND->GetVAL1(in_Level);
		op.m_cpActor = this;
		op.m_Level = in_Level;
		SkillStuff::ForEachActor(targets, op);
	}
	Broadcast_ZC_NOTIFY_SKILL2(in_cpTarget->GetAccountID(), SKID_NPC_WIDECRITICALWOUND, in_Level);
	return SKILL_RETURN_SUCCESS;
}

CActor::SKILL_RETURN CActor::Actor_ThirdJobSkillAttackToCharacter(unsigned short in_SKID, CCharacter* in_Target,
	MSG_TYPE_SKILLDATA* in_Data, SKILLATTACK_MSG* in_Msg)
{
	SKILL_RETURN result = SKILL_RETURN_UNKNOWN;
	if (in_SKID == SKID_RK_SONICWAVE)
		result = RK_SONICWAVE(in_Target, in_Data, in_Msg);
	else if (in_SKID == SKID_NPC_WIDECRITICALWOUND)
		result = NPC_WIDECRITICALWOUND(in_Msg->skLevel, in_Target);
	return result;
}

// OFFSET: 0x00570278
// FUNCTION: fn_07664
CActor::SKILL_RETURN CActor::Actor_ThirdJobSkillOperateToCharacter(unsigned short in_SKID, CCharacter* in_Target,
	MSG_TYPE_SKILLDATA* in_Data)
{
	SKILL_RETURN result = SKILL_RETURN_UNKNOWN;
	switch (in_SKID)
	{
	case SKID_RK_DEATHBOUND:
		result = RK_DEATHBOUND(in_Data);
		break;
	case SKID_RK_IGNITIONBREAK:
		result = RK_IGNITIONBREAK(*in_Data);
		break;
	case SKID_RK_DRAGONHOWLING:
		result = RK_DRAGONHOWLING(in_Data);
		break;
	case SKID_RK_GIANTGROWTH:
		result = RK_GIANTGROWTH(in_Data);
		break;
	case SKID_GC_CLOAKINGEXCEED:
		result = GC_CLOAKINGEXCEED(*in_Data);
		break;
	case SKID_GC_PHANTOMMENACE:
		result = GC_PHANTOMMENACE(*in_Data);
		break;
	case SKID_GC_HALLUCINATIONWALK:
		result = GC_HALLUCINATIONWALK(*in_Data);
		break;
	}
	return result;
}

// OFFSET: 0x005702F2
// FUNCTION: fn_07665
CActor::SKILL_RETURN CActor::Actor_ThirdJobSkillToGround(unsigned short in_SKID, MSG_TYPE_SKILLDATA* in_Data)
{
	SKILL_RETURN result = SKILL_RETURN_UNKNOWN;
	if (in_SKID == SKID_RK_WINDCUTTER)
		result = RK_WINDCUTTER(*in_Data);
	return result;
}

// OFFSET: 0x00570450
// FUNCTION: fn_07668
void CActor::KnockBack(CCharacter* in_Target, int in_Distance)
{
	PosInfo myPos;
	PosInfo targetPos;
	PosInfo pushed;
	GetParameterValue(VAR_CURXPOS, myPos.x);
	GetParameterValue(VAR_CURYPOS, myPos.y);
	in_Target->GetParameterValue(VAR_CURXPOS, targetPos.x);
	in_Target->GetParameterValue(VAR_CURYPOS, targetPos.y);
	GetPushedPosition(myPos, targetPos, in_Distance, pushed);  // pushes the target away from me
	CCharacterMgr::GetObj()->SendMsg(this, in_Target, CM_KNOCKBACK, pushed.x, pushed.y, 1, MSGpar::CVar());
}

// OFFSET: 0x0057030E
// FUNCTION: fn_07666
void CActor::Broadcast_ZC_NOTIFY_SKILL2(int in_TargetID, unsigned short in_SKID, int in_Level)
{
	int attackMT;
	GetParameterValue(VAR_ATTACKMT, attackMT);
	PACKET_ZC_NOTIFY_SKILL2 packet;
	packet.PacketType = HEADER_ZC_NOTIFY_SKILL2;
	packet.SKID = in_SKID;
	packet.AID = GetAccountID();
	packet.targetID = in_TargetID;
	packet.startTime = timeGetTime();
	packet.attackMT = attackMT;
	packet.level = (short)in_Level;
	packet.count = 1;
	packet.attackedMT = 0;
	packet.damage = -30000;
	packet.action = ACTION_SKILL;
	CCharacterMgr::GetObj()->SendMsg(NULL, this, CM_SEND_DAMAGEPACKET, sizeof(packet), (int)&packet, 0,
		MSGpar::CVar());
}

// ASB6 0x51c691 (name ours): Broadcast_ZC_NOTIFY_SKILL2's packet, sent directly and not through CM_SEND_DAMAGEPACKET, so a
// map that hides damage does not change the -30000. Only 3031 uses it.
// OFFSET: 0x005703A6
// FUNCTION: fn_07667
void CActor::SendDirect_ZC_NOTIFY_SKILL2(int in_TargetID, int in_SKID, int in_Level)
{
	int attackMT = 0;
	this->GetParameterValue(VAR_ATTACKMT, attackMT);
	PACKET_ZC_NOTIFY_SKILL2 packet = { 0 };
	packet.PacketType = HEADER_ZC_NOTIFY_SKILL2;
	packet.SKID = (unsigned short)in_SKID;
	packet.AID = this->GetAccountID();
	packet.targetID = in_TargetID;
	packet.startTime = timeGetTime();
	packet.attackMT = attackMT;
	packet.attackedMT = 0;
	packet.damage = -30000;
	packet.level = (short)in_Level;
	packet.count = 1;
	packet.action = ACTION_SKILL;
	this->Send(sizeof(packet), (char*)&packet);
	this->MultiCast((char*)&packet, sizeof(packet));
}
