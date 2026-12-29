// ASB7 only: what the skills of PCRebellionAsb6.inc and the four files after it have in common; names ours. Included by
// PCThirdJob.cpp.
#include "Skills/SkillTypeInfoAsb7.h"
#include "Skills/SkillTypeInfoScriptAsb7.h"
#include "SkillOperationAsb7.h"

namespace
{
// one of the skill database's per level values: 0x2719 VAL1, 0x271a VAL2, 0x272c VAL3, 0x272d VAL4
int SkillValue(int in_SKID, int in_Key, int in_Level)
{
	CSkillTypeInfo2* info = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)in_SKID);
	return info->GetData(in_Key, in_Level);  // 0x71b85d: 0 for a level outside 1 to 10
}

__forceinline int PCPosX(CPC* in_cpPC) { return in_cpPC->m_pathInfo.m_moveInfo.xPos; }

__forceinline int PCPosY(CPC* in_cpPC) { return in_cpPC->m_pathInfo.m_moveInfo.yPos; }

__forceinline int RLLevelOf(CPC* in_cpPC) { return in_cpPC->m_characterInfo.clevel; }

__forceinline PosInfo RLPositionOf(CCharacter* in_cpCharacter)
{
	PosInfo pos;
	pos.x = 0;
	pos.y = 0;
	in_cpCharacter->GetParameterValue(VAR_CURXPOS, pos.x);
	in_cpCharacter->GetParameterValue(VAR_CURYPOS, pos.y);
	return pos;
}

// ASB6 0x42851c: the actors around a cell that the player may attack
std::vector<CActor*> RLTargets(CPC* in_cpPC, int in_xPos, int in_yPos, int in_Range)
{
	std::vector<CActor*> targets;
	const std::vector<CActor*> actors = SkillStuff::GetNeighborActorList(in_cpPC->GetMapRes(), in_xPos, in_yPos, in_Range);
	for (std::vector<CActor*>::const_iterator it = actors.begin(); it != actors.end(); ++it)
	{
		if ((*it)->IsTarget(in_cpPC, 0) != 0 && *it != in_cpPC)
			targets.push_back(*it);
	}
	return targets;
}

// the message of nearly all of these skills: the player's own cell
__forceinline void FillRLMsg(SKILLATTACK_MSG& out_Msg, CPC* in_cpPC, CCharacter* in_cpTarget, int in_SKID, int in_Level)
{
	out_Msg.SKID = (unsigned short)in_SKID;
	out_Msg.srcAID = in_cpPC->GetAccountID();
	out_Msg.targetAID = in_cpTarget->GetAccountID();
	out_Msg.m_SKLevel = (short)in_Level;
	out_Msg.skLevel = (short)in_Level;
	out_Msg.m_HitCount = 1;
	out_Msg.m_Cell1 = (short)PCPosX(in_cpPC);
	out_Msg.m_Cell2 = (short)PCPosY(in_cpPC);
	out_Msg.actionType = ACTION_SPLASH;
}

__forceinline int RLAttack(CPC* in_cpPC, SKILLATTACK_MSG& in_Msg, int in_Percent, int in_HitPercent = 100)
{
	return static_cast<CActor*>(in_cpPC)->SkillAttack(&in_Msg, in_Percent, in_HitPercent, false);
}

__forceinline void RLNotify(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel,
		true);
}

__forceinline void RLNotify(CPC* in_cpPC, CCharacter* in_cpTarget, int in_SKID, int in_Level)
{
	in_cpPC->NotifyUseSkill((unsigned short)in_SKID, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Level, true);
}

__forceinline void RLFollowUp(CPC* in_cpPC, unsigned long in_Time, int in_SKID, unsigned long in_TargetAID, int in_Level)
{
	COMMAND_QUEUE command;
	command.commandID = USE_AUTOSPELL_IN;
	command.executionTime = in_Time;
	command.sender = in_cpPC->GetAccountID();
	command.par1 = in_SKID;
	command.par2 = in_TargetAID;
	command.par3 = in_Level;
	command.par4 = 0;
	static_cast<CActor*>(in_cpPC)->InsertCommand(&command);
}

__forceinline void RLShoot(CPC* in_cpPC, int in_Count)
{
	in_cpPC->m_pcBattle.CheckConsumedArrow(in_cpPC->ConsumeEquipedArrow((short)in_Count));
}

__forceinline void RLKnockback(CPC* in_cpPC, CCharacter* in_cpTarget, const PosInfo& in_Pos)
{
	CCharacterMgr::GetObj()->SendMsg(in_cpPC, in_cpTarget, CM_KNOCKBACK, in_Pos.x, in_Pos.y, 1, MSGpar::CVar());
}
}
