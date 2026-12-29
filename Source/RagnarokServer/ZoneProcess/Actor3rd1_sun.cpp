// Actor3rd1_sun.obj: CActor's Rune Knight and Guillotine Cross skills that are not in Actor3rd1_RuneKnight.obj (base
// build PDB): Death Bound and its reflection, Dragon Howling, Giant Growth, Cloaking Exceed, Phantom Menace, the
// Electric Shocker tick and the poisoned-weapon state. Logic read from the cut. elem51.
#include "AegisChanges.h"
#include "ExpParameter.h"
#include "GameNames.h"
#include "PC.h"
#include "CharacterMgr.h"
#include "MSG_TYPE.h"
#include "NewPoisonItemInfo.h"
#include "SkillID.h"
#include "SkillTypeInfo2.h"
#include "SkillTypeInfoMgr.h"
#include "SKILLATTACK_MSG.h"
#include "ZoneEnums.h"
#include "PACKET_ZC_NOTIFY_SKILL2.h"
#include "SkillOperationAsb7.h"
#include "Skills/SkillTypeInfoAsb7.h"
#include "Skills/SK_GC_CLOAKINGEXCEED.h"
#include "Skills/SK_GC_PHANTOMMENACE.h"
#include <mmsystem.h>

namespace
{
struct NPC_WIDECRITICALWOUNDoperation : public SkillStuff::OperationCharacter_BT
{
	CActor* m_cpActor;
	int m_Level;
	int m_Percent;
	int m_Seconds;

	NPC_WIDECRITICALWOUNDoperation(CActor* in_cpActor, int in_Level, int in_Percent, int in_Seconds)
		: m_cpActor(in_cpActor), m_Level(in_Level), m_Percent(in_Percent), m_Seconds(in_Seconds)
	{
	}

	// OFFSET: 0x0056F62E
	// FUNCTION: fn_07648
	void operator()(CCharacter* in_cpTarget) const
	{
		if (m_cpActor == in_cpTarget)
			return;
		int monsterClass = 0;
		in_cpTarget->GetParameterValue(VAR_CLASS, monsterClass);
		if (monsterClass == 1)
			return;
		int isTarget;
		if (m_cpActor->GetType() == NPC_MOB_TYPE)
			isTarget = in_cpTarget->IsTarget(m_cpActor, 8);
		else
			isTarget = in_cpTarget->IsTarget(m_cpActor, 0);
		if (isTarget == 0)
			return;
		in_cpTarget->SetEffective(EFST_CRITICALWOUND, m_Seconds * 1000, m_Percent, 0, 0, 0);
	}
};
}

// OFFSET: 0x0056F8F2
// FUNCTION: fn_07651
CActor::SKILL_RETURN CActor::NPC_WIDECRITICALWOUND(int in_Level, CCharacter* in_cpTarget)
{
	// GLOBAL: gl_03578
	static SK_NPC_WIDECRITICALWOUND* cpSK_NPC_WIDECRITICALWOUND = static_cast<SK_NPC_WIDECRITICALWOUND*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_WIDECRITICALWOUND));
	const int range = cpSK_NPC_WIDECRITICALWOUND->GetVAL3(in_Level);
	int xPos = 0;
	int yPos = 0;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, xPos);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, yPos);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(m_mapRes, xPos, yPos, range),
		NPC_WIDECRITICALWOUNDoperation(this, in_Level, cpSK_NPC_WIDECRITICALWOUND->GetVAL1(in_Level), cpSK_NPC_WIDECRITICALWOUND->GetVAL2(in_Level)));
	int attackMT;
	GetParameterValue(VAR_ATTACKMT, attackMT);
	PACKET_ZC_NOTIFY_SKILL2 packet;
	packet.PacketType = HEADER_ZC_NOTIFY_SKILL2;
	packet.SKID = SKID_NPC_WIDECRITICALWOUND;
	packet.AID = GetAccountID();
	packet.targetID = in_cpTarget->GetAccountID();
	packet.startTime = timeGetTime();
	packet.attackMT = attackMT;
	packet.attackedMT = 0;
	packet.damage = -30000;
	packet.level = (short)in_Level;
	packet.count = 1;
	packet.action = ACTION_SKILL;
	CCharacterMgr::GetObj()->SendMsg(NULL, this, CM_SEND_DAMAGEPACKET, sizeof(packet), (int)&packet, 0,
		MSGpar::CVar());
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x0056FB1C
// FUNCTION: fn_07653
CActor::SKILL_RETURN CActor::RK_DEATHBOUND(MSG_TYPE_SKILLDATA* in_Data)
{
	static CSkillTypeInfo2* skillTypeInfo = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RK_DEATHBOUND);
	ReduceSPByUseSkill(in_Data->spCost);
	SetEffective(EFST_DEATHBOUND, 2000, 1, skillTypeInfo->GetATKPercent(in_Data->skLevel), 1, 0);
	return SKILL_RETURN_SUCCESS;
}

// the target (this) turns part of the damage back on an attacker that faces it (not from behind) and pushes it back
// OFFSET: 0x0056FBCB
// FUNCTION: fn_07654
void CActor::RK_DEATHBOUND_REFLECT(CCharacter* attacker, int& damage, LEFTDAMAGE& leftDamage)
{
	if (GetEffective(EFST_DEATHBOUND, 0) == 0 || damage == 0)
		return;

	int attackerClass;
	attacker->GetParameterValue(VAR_CLASS, attackerClass);
	if (attackerClass == 1)
		return;

	int attackerDir;
	attacker->GetParameterValue(VAR_CURDIR, attackerDir);
	int myDir[3];  // its own direction and the ones beside it
	GetParameterValue(VAR_CURDIR, myDir[0]);
	myDir[1] = myDir[0] - 1 < 0 ? 7 : myDir[0] - 1;
	myDir[2] = (myDir[0] + 1) % 8;

	if (attackerDir != myDir[0] && attackerDir != myDir[1] && attackerDir != myDir[2])
	{
		const int percent = GetEffective(EFST_DEATHBOUND, 1);
		const int reflectDamage = damage * percent / 100;
		const int reflectLeftDamage = leftDamage * percent / 100;
		int attackerDamage = reflectDamage * 70 / 100;
		if (attackerDamage <= 1)
			attackerDamage = 1;
		int attackerLeftDamage = reflectLeftDamage * 70 / 100;

		int attackMT = 0;
		int attackedMT = 0;
		GetParameterValue(VAR_ATTACKMT, attackMT);
		attacker->GetParameterValue(VAR_ATTACKEDMT, attackedMT);

		PACKET_ZC_NOTIFY_SKILL2 packet;
		packet.PacketType = HEADER_ZC_NOTIFY_SKILL2;
		packet.SKID = SKID_RK_DEATHBOUND;
		packet.AID = GetAccountID();
		packet.targetID = attacker->GetAccountID();
		packet.startTime = timeGetTime();
		packet.attackMT = attackMT;
		packet.attackedMT = attackedMT;
		packet.damage = attackerDamage + attackerLeftDamage;
		packet.level = 1;
		packet.count = 1;
		packet.action = ACTION_SKILL;
		CCharacterMgr::GetObj()->SendMsg(NULL, this, CM_SEND_DAMAGEPACKET, sizeof(packet), (int)&packet, 0,
			MSGpar::CVar());

		KnockBack(attacker, 3);

		COMMAND_QUEUE command;
		command.commandID = ATTACKED_IN;  // the attack's damage
		command.executionTime = timeGetTime() + attackMT;
		command.sender = GetAccountID();
		command.par1 = attackerDamage + attackerLeftDamage;
		command.par2 = 1;
		attacker->InsertCommand(&command);

		damage = reflectDamage * 30 / 100;
		if (damage <= 1)
			damage = 1;
		leftDamage = (LEFTDAMAGE)(reflectLeftDamage * 30 / 100);
	}

	ResetEffective(EFST_DEATHBOUND, 0);
}

// OFFSET: 0x0056FE09
// FUNCTION: fn_07655
CActor::SKILL_RETURN CActor::RK_DRAGONHOWLING(MSG_TYPE_SKILLDATA* in_Data)
{
	static CSkillTypeInfo2* skillTypeInfo =
		(CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RK_DRAGONHOWLING);
	ReduceSPByUseSkill(in_Data->spCost);
	int xPos;
	GetParameterValue(VAR_CURXPOS, xPos);
	int yPos;
	GetParameterValue(VAR_CURYPOS, yPos);
	const int rangeTbl[5] = { 3, 4, 5, 6, 7 };
	int range = rangeTbl[in_Data->skLevel - 1];
	const STRUCT_SK_INTVALUE* timeTbl = (const STRUCT_SK_INTVALUE*)skillTypeInfo->GetInfo(10009);
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), SKID_RK_DRAGONHOWLING, in_Data->skLevel);
	MSG_TYPE2_THREEDWORD msg(SKID_RK_DRAGONHOWLING, in_Data->skLevel, 0);
	SplashAttack((timeTbl)->value.GetValue(in_Data->skLevel - 1), (short)xPos, (short)yPos, 0, range, range, GetAccountID(), &msg, 0, 1);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x0056FF49
// FUNCTION: fn_07656
CActor::SKILL_RETURN CActor::RK_GIANTGROWTH(MSG_TYPE_SKILLDATA* in_Data)
{
	static CSkillTypeInfo2* skillTypeInfo = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RK_GIANTGROWTH);
	const STRUCT_SK_INTVALUE* timeTbl = (const STRUCT_SK_INTVALUE*)skillTypeInfo->GetInfo(10009);
	const int time = timeTbl->value.GetValue(in_Data->skLevel - 1);
	SetEffective(EFST_GIANTGROWTH, time, 1, 0, 0, 0);
	return SKILL_RETURN_SUCCESS;
}

// one tick a second: drains val[0] percent of the max SP; val[1] is the next tick's time. The effective list is a
// member of CActor (+0x46c) that only PC.h declares, so it is reached through CPC.
// OFFSET: 0x0056FA89
// FUNCTION: fn_07652
void CActor::ProcessEffective_ELECTRICSHOCKER()
{
	const unsigned long now = timeGetTime();
	const unsigned long nextTime = GetEffective(EFST_ELECTRICSHOCKER, 1);
	if (nextTime >= now)
		return;

	if (nextTime != 0)
	{
		int percent = GetEffective(EFST_ELECTRICSHOCKER, 0);
		int maxSP;
		GetParameterValue(VAR_MAXSP, maxSP);
		UpdateParameterValue(VAR_SP, maxSP * percent / -100);
	}

	m_effectiveList[EFST_ELECTRICSHOCKER].val[1] = now + 1000;
}

// OFFSET: 0x0056FFF1
// FUNCTION: fn_07657
void CActor::SetEffective_POISONINGWEAPON(int in_EfstID, CCharacter* in_cpSource, int in_Time)
{
	if (CNewPoisonItemInfo::GetObj()->IsApplyPosion(this))
		return;

	if (in_Time == 0)
	{
		in_Time = CNewPoisonItemInfo::GetObj()->GetDealyTime(in_EfstID);
		if (in_Time <= 0)
			return;
	}

	int vit = 0;
	int luk = 0;
	GetParameterValue(VAR_VIT, vit);
	GetParameterValue(VAR_LUK, luk);
	in_Time += -((vit + luk) / 2) * 1000;
	if (in_Time < 100)
		in_Time = 100;

	int researchLevel = 0;
	if (in_cpSource->GetType() == PC_TYPE)
		researchLevel = ((CPC*)in_cpSource)->m_pcSkill.GetSkillLevel(SKID_GC_RESEARCHNEWPOISON, 0);
	SetEffective(in_EfstID, in_Time, 1, researchLevel, 0, 0);
}

// OFFSET: 0x0056F69F
// FUNCTION: fn_07649
CActor::SKILL_RETURN CActor::GC_CLOAKINGEXCEED(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_GC_CLOAKINGEXCEED* cpSK_GC_CLOAKINGEXCEED = (SK_GC_CLOAKINGEXCEED*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GC_CLOAKINGEXCEED);
	if (GetEffective(EFST_KG_KAGEHUMI, 0))
		return SKILL_RETURN_FAIL;

	if (GetEffectState() & EFFECTSTATE_BURROW)
		ResetEffectState(EFFECTSTATE_BURROW);

	ReduceSPByUseSkill(in_Data.spCost);
	if (GetEffective(EFST_CLOAKINGEXCEED, 0))
	{
		ResetEffective(EFST_CLOAKINGEXCEED, 0);
	}
	else
	{
		SetEffective(EFST_CLOAKINGEXCEED, 9999, cpSK_GC_CLOAKINGEXCEED->GetDEFCnt(in_Data.skLevel) + 1,
			cpSK_GC_CLOAKINGEXCEED->GetAddReduceSPamount(in_Data.skLevel),
			cpSK_GC_CLOAKINGEXCEED->GetMoveHastPercent(in_Data.skLevel), 1);
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x0056F7CD
// FUNCTION: fn_07650
CActor::SKILL_RETURN CActor::GC_PHANTOMMENACE(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_GC_PHANTOMMENACE* cpSK_GC_PHANTOMMENACE =
		(SK_GC_PHANTOMMENACE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GC_PHANTOMMENACE);
	ReduceSPByUseSkill(in_Data.spCost);
	int xPos = 0;
	int yPos = 0;
	GetParameterValue(VAR_CURXPOS, xPos);
	GetParameterValue(VAR_CURYPOS, yPos);
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_GC_PHANTOMMENACE;
	msg.m_SKLevel = (short)in_Data.skLevel;
	msg.skLevel = (short)in_Data.skLevel;
	msg.m_HitCount = 1;
	msg.actionType = ACTION_SKILL;
	msg.srcAID = GetAccountID();
	msg.m_Cell1 = (short)xPos;
	msg.m_Cell2 = (short)yPos;
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), SKID_GC_PHANTOMMENACE, in_Data.skLevel);
	DetectHidingCharacter(3, &msg, cpSK_GC_PHANTOMMENACE->GetATKPercent(in_Data.skLevel), 0, 0);
	return SKILL_RETURN_SUCCESS;
}
