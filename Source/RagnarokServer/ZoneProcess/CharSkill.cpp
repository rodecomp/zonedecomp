// CharSkill.cpp (base build: own/CharSkill.obj): the skills every character type shares.
// CCharSkill is stateless: the base build's members take no `this`.
#include "AegisBuilds.h"
#include "GameNames.h"
#include "PC.h"
#include <map>
#include <vector>
#include <math.h>
#include "CharSkill.h"
#include "Actor.h"
#include "Character.h"
#include "MSG_TYPE.h"
#include "SKILLATTACK_MSG.h"
#include "SkillTypeInfoMgr.h"
#include "SkillTypeInfo.h"
#include "CharacterMgr.h"
#include "MapRes.h"
#include "SkillTypeInfo2.h"
#include "ZoneProcessStuff.h"
#include "ZoneEnums.h"
#include "SectionMgr.h"
#include "PACKET_ZC_NOTIFY_SKILL2.h"
#include "PACKET_ZC_USESKILL.h"
#include "PACKET_ZC_SKILLMSG.h"
#include "NPC.h"
#include "ITPMgr.h"
#include "ITP.h"
#include "IVItItem.h"
#include "NPCMercenaryV2.h"
#include "ZoneSkillGroupUniqueIDGenerator.h"
#include "Skill.h"
#include "PACKET_ZC_NOTIFY_ACT2.h"
#include "PartyBookingPacket.h"
#include "Skills/SK_NPC_STONESKIN.h"
#include "Skills/SK_NPC_ANTIMAGIC.h"

extern CITPMgr g_itpMgr;

// OFFSET: 0x00474B8C
// FUNCTION: fn_03399
__declspec(noinline) CCharSkill* GetCharSkill()  // the base build keeps an out-of-line copy (gaps73)
{
	static CCharSkill g_charSkill;
	return &g_charSkill;
}

// OFFSET: 0x004755A4
// FUNCTION: fn_03407
int CCharSkill::OperSkillToChar(CCharacter* in_cpSrc, CCharacter* in_cpTarget, int in_SKID, MSG_TYPE4_FIVEDWORD* in_pData)
{
	int result = 10;
	switch (in_SKID)
	{
	case SKID_ST_FULLSTRIP: result = UseSkill_ST_FULLSTRIP(in_cpSrc, in_cpTarget, in_pData); break;
	case SKID_RG_STRIPWEAPON: result = UseSkill_RG_STRIPWEAPON(in_cpSrc, in_cpTarget, in_pData, false); break;
	case SKID_RG_STRIPSHIELD: result = UseSkill_RG_STRIPSHIELD(in_cpSrc, in_cpTarget, in_pData, false); break;
	case SKID_RG_STRIPARMOR: result = UseSkill_RG_STRIPARMOR(in_cpSrc, in_cpTarget, in_pData, false); break;
	case SKID_RG_STRIPHELM: result = UseSkill_RG_STRIPHELM(in_cpSrc, in_cpTarget, in_pData, false); break;
	case SKID_HP_ASSUMPTIO: result = UseSkill_HP_ASSUMPTIO(in_cpSrc, in_cpTarget, in_pData); break;
	case SKID_ASC_METEORASSAULT: result = UseSkill_ASC_METEORASSAULT(in_cpSrc, in_cpTarget, in_pData); break;
	case SKID_NPC_HELLPOWER: result = UseSkill_NPC_HELLPOWER(in_cpSrc, in_cpTarget, in_pData); break;
	case SKID_NPC_WIDEHELLDIGNITY: result = UseSkill_NPC_WIDEHELLDIGNITY(in_cpSrc, in_cpTarget, in_pData); break;
	case SKID_NPC_INVINCIBLE: result = UseSkill_NPC_INVINCIBLE(in_cpSrc, in_cpTarget, in_pData); break;
	case SKID_NPC_INVINCIBLEOFF: result = UseSkill_NPC_INVINCIBLEOFF(in_cpSrc, in_cpTarget, in_pData); break;
	case SKID_GM_SANDMAN: result = UseSkill_GM_SANDMAN(in_cpSrc, in_cpTarget, in_pData); break;
	case SKID_CASH_BLESSING: result = UseSkill_CASH_BLESSING(in_cpSrc, in_cpTarget, in_pData); break;
	case SKID_CASH_INCAGI: result = UseSkill_CASH_INCAGI(in_cpSrc, in_cpTarget, in_pData); break;
	case SKID_CASH_ASSUMPTIO: result = UseSkill_CASH_ASSUMPTIO(in_cpSrc, in_cpTarget, in_pData); break;
	case SKID_ALL_CATCRY:
	case SKID_ALL_DREAM_SUMMERNIGHT:
	case SKID_ALL_WEWISH: UseSkill_SOUND(in_cpSrc, in_SKID, in_pData); break;  // base drops its result
	case SKID_RG_CLOSECONFINE: result = UseSkill_RG_CLOSECONFINE(in_cpSrc, in_cpTarget, in_pData); break;
	}
	return result;
}

// OFFSET: 0x004752FC
// FUNCTION: fn_03403
int CCharSkill::OnGroundSkill(CCharacter* in_cpSrc, int in_TargetAID, int in_SKID, MSG_TYPE5_SIXDWORD* in_pData)
{
	int result = 10;
	switch (in_SKID)
	{
	case SKID_SA_LANDPROTECTOR:
		result = UseSkill_SA_LANDPROTECTOR(in_cpSrc, in_pData);
		break;
	case SKID_PF_SPIDERWEB:
	{
		CCharacter* target = CCharacterMgr::GetObj()->FastFindCharacter(in_TargetAID);
		result = UseSkill_PF_SPIDERWEB(in_cpSrc, target, in_pData);
		break;
	}
	case SKID_HW_GANBANTEIN:
		result = UseSkill_HW_GANBANTEIN(in_cpSrc, in_pData);
		break;
	default:
	{
		CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)in_SKID);
		if (info != NULL && 2 == info->GetVersion())
		{
			int type = 0x86;
			if (in_SKID == SKID_NPC_EVILLAND)
				type += 0x41;
			result = UseSkill_GROUND_SKILLTYPEINFO2(in_cpSrc, in_SKID, in_pData->data6, in_pData->data1, in_pData->data2, type);
		}
		break;
	}
	}
	return result;
}

// OFFSET: 0x0047550F
// FUNCTION: fn_03406
int CCharSkill::OnTouchedSkillObj(CCharacter* in_cpSrc, CCharacter* in_cpTarget, int in_SKID, MSG_TYPE4_FIVEDWORD* in_pData)
{
	int result = 10;
	switch (in_SKID)
	{
	case SKID_PF_SPIDERWEB:
		result = TouchedSkill_PF_SPIDERWEB(in_cpSrc, in_cpTarget, in_pData);
		break;
	default:
	{
		CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)in_SKID);
		if (info != NULL && 2 == info->GetVersion())
		{
			switch (in_SKID)
			{
			case SKID_NPC_EARTHQUAKE: result = TouchedSkill_NPC_EARTHQUAKE(in_cpSrc, in_cpTarget, in_pData); break;
			case SKID_NPC_EVILLAND: result = TouchedSkill_NPC_EVILLAND(in_cpSrc, in_cpTarget, in_pData); break;
			case SKID_NPC_EARTHQUAKE_K: result = TouchedSkill_NPC_EARTHQUAKE_K(in_cpSrc, in_cpTarget, in_pData); break;
			}
		}
		break;
	}
	}
	return result;
}

// OFFSET: 0x00474758
// FUNCTION: fn_03394
int CCharSkill::AttSkillToChar(CCharacter* in_cpSrc, CCharacter* in_cpTarget, int in_SKID, MSG_TYPE4_FIVEDWORD* in_pData,
	SKILLATTACK_MSG* in_pMsg)
{
	switch (in_SKID)
	{
	case SKID_ASC_BREAKER:
		return UseSkill_ASC_BREAKER(in_cpSrc, in_cpTarget, in_pData, in_pMsg);
	case SKID_SN_SHARPSHOOTING:
	case SKID_MA_SHARPSHOOTING:
		return UseSkill_SN_SHARPSHOOTING(in_cpSrc, in_cpTarget, in_pData, in_pMsg);
	case SKID_HW_NAPALMVULCAN:
		return UseSkill_HW_NAPALMVULCAN(in_cpSrc, in_cpTarget, in_pData, in_pMsg);
	case SKID_NPC_ALLHEAL:
		return UseSkill_NPC_ALLHEAL(in_cpSrc, in_cpTarget, in_pData);
	default:
	{
		CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)in_SKID);
		if (info != NULL && 2 == info->GetVersion())
		{
			switch (in_SKID)
			{
			case SKID_NPC_EARTHQUAKE:
				return UseSkill_NPC_EARTHQUAKE(in_cpSrc, in_pData);
			case SKID_NPC_EARTHQUAKE_K:
				return UseSkill_NPC_EARTHQUAKE_K(in_cpSrc, in_pData);
			case SKID_MER_SCAPEGOAT:
				return UseSkill_MER_SCAPEGOAT(in_cpSrc, in_cpTarget, in_pData);
			default:
				return UseSkill_SKILLTYPEINFO2(in_cpSrc, in_cpTarget, in_SKID, in_pData, in_pMsg);
			}
		}
		static_cast<CActor*>(in_cpSrc)->SkillAttack(in_pMsg, in_pData->data1, in_pData->data2, false);
		return -1;
	}
	}
}

// Applies the skill table's side effects one entry at a time (the map's key says which, its value is a table by
// level). in_bCheckTarget makes the hostile ones need a valid target. False only for the 0x2720 entry.
// OFFSET: 0x0047576F
// FUNCTION: fn_03408
bool CCharSkill::ParseSkillInfo(CCharacter* in_cpSrc, std::map<unsigned long, STRUCT_SK*>& in_info, CCharacter* in_cpTarget,
	SKILLATTACK_MSG* in_pMsg , bool in_bCheckTarget)
{
	bool result = true;
	CSkillTypeInfo* skillInfo = g_skillTypeInfoMgr.SearchSkillTypeInfo(in_pMsg->SKID);
	for (std::map<unsigned long, STRUCT_SK*>::iterator it = in_info.begin(); it != in_info.end(); ++it)
	{
		switch (it->first)
		{
		case 0x271e:  // a handicap state: table[0] the state, then the rate and the time by level
		{
			if (in_bCheckTarget && !in_cpTarget->IsTarget(in_cpSrc, 8))
				break;
			int attackMT;
			in_cpSrc->GetParameterValue(VAR_ATTACKMT, attackMT);
			// Gravity's: the time is read behind the levels of the percents (0x475aca), where ASB6's table goes on with the
			// times; ASB7 keeps those apart (+0x68, 0x71aab3), so the time is always 0
			const STRUCT_SK_HANDICAP* const handicap = (STRUCT_SK_HANDICAP*)it->second;
			int rate = handicap->percent.GetValue(in_pMsg->skLevel - 1);
			int time = handicap->percent.GetValue(skillInfo->GetMaxLevel() + in_pMsg->skLevel - 1);
			static_cast<CActor*>(in_cpSrc)->SetHandicapState(handicap->handicapType, in_cpTarget, rate, attackMT, time * 1000,
				skillInfo->GetPattern() == 2, 0);
			break;
		}
		case 0x271f:  // a push back by the level's cells
		{
			if (in_bCheckTarget && !in_cpTarget->IsTarget(in_cpSrc, 8))
				break;
			int distance = ((STRUCT_SK_INTVALUE*)it->second)->value.GetValue(in_pMsg->skLevel - 1);
			if (distance <= 0)
				break;
			PosInfo from;
			PosInfo to;
			PosInfo pushed;
			in_cpSrc->GetParameterValue(VAR_CURXPOS, from.x);
			in_cpSrc->GetParameterValue(VAR_CURYPOS, from.y);
			in_cpTarget->GetParameterValue(VAR_CURXPOS, to.x);
			in_cpTarget->GetParameterValue(VAR_CURYPOS, to.y);
			static_cast<CActor*>(in_cpSrc)->GetPushedPosition(from, to, distance, pushed);
			CCharacterMgr::GetObj()->SendMsg(NULL, in_cpTarget, CM_KNOCKBACK, pushed.x, pushed.y, 1, MSGpar::CVar());
			break;
		}
		case 0x2720:
			result = false;
			break;
		case 0x2724:  // up to ten cures: 1-5 clear a matching state (1 also clears 6), 6-12 a body state bit
		{
			int state;
			int bodyState;
			in_cpTarget->GetParameterValue(VAR_BODYSTATE, state);
			in_cpTarget->GetParameterValue(VAR_HEALTHSTATE, bodyState);
			if (state == 0 && bodyState == BODYSTATE_NORMAL)
				break;
			STRUCT_SK_INTVALUE* const cures = (STRUCT_SK_INTVALUE*)it->second;
			for (int i = 0; i < 10; ++i)
			{
				const int cure = cures->value.GetValue(i);
				if (cure == 0)
					break;
				int cureState = 0;
				int cureBody = 0;
				switch (cure)
				{
				case 1: cureState = 1; break;
				case 2: cureState = 2; break;
				case 3: cureState = 3; break;
				case 4: cureState = 4; break;
				case 5: cureState = 5; break;
				case 6: cureBody = 1; break;
				case 7: cureBody = 2; break;
				case 8: cureBody = 4; break;
				case 9:
					cureBody = 8;
					in_cpTarget->ResetEffective(EFST_ILLUSION, 0);
					break;
				case 10: cureBody = 0x10; break;
				case 11: cureBody = 0x80; break;
				case 12: cureBody = 0x40; break;
				}
				if (state != 0 && (state == cureState || (cureState == 1 && state == 6)))
					CCharacterMgr::GetObj()->SendMsg(NULL, in_cpTarget, CM_TIME_BODYSTATE, 0, 0, 0, MSGpar::CVar());
				if (bodyState != BODYSTATE_NORMAL && (cureBody & bodyState) != 0)
					in_cpTarget->UpdateParameterValue(VAR_RESETHEALTHSTATE, cureBody);
			}
			break;
		}
		case 0x2725:  // the caster drains HP: the level's percent of the damage done
		{
			if (in_pMsg->finalDamage == 0)
				break;
			int percent = ((STRUCT_SK_INTVALUE*)it->second)->value.GetValue(in_pMsg->skLevel - 1);
			int heal = percent * in_pMsg->finalDamage / 100;
			in_cpSrc->UpdateParameterValue(VAR_HP, heal);
			BroadcastSkillEffect(in_cpSrc, SKID_AL_HEAL, in_cpSrc->GetAccountID(), 0, (AEGIS_USESKILL_LEVEL)heal, true);
			break;
		}
		case 0x2726:  // the target loses the level's percent of its max SP
		{
			if (in_bCheckTarget && !in_cpTarget->IsTarget(in_cpSrc, 8))
				break;
			int percent = ((STRUCT_SK_INTVALUE*)it->second)->value.GetValue(in_pMsg->skLevel - 1);
			int maxSp;
			in_cpTarget->GetParameterValue(VAR_MAXSP, maxSp);
			in_cpTarget->UpdateParameterValue(VAR_SP, maxSp * percent / -100);
			break;
		}
		}
	}
	return result;
}

// OFFSET: 0x00475CCF
// FUNCTION: fn_03413
bool CCharSkill::PreApplySkill(CCharacter* in_cpSrc, CCharacter* in_cpTarget, SKILLATTACK_MSG* in_pMsg, __int64 in_pInfo)
{
	switch (in_pMsg->SKID)
	{
	case SKID_HW_NAPALMVULCAN:
		return PreApply_HW_NAPALMVULCAN(in_cpSrc, in_cpTarget, in_pMsg, (int)in_pInfo);
	}
	switch (in_pMsg->SKID)
	{
	case SKID_NPC_EARTHQUAKE:
		if (!PreApply_NPC_EARTHQUAKE(in_cpSrc, in_cpTarget, in_pMsg, (int)in_pInfo))
			return false;
		break;
	case SKID_NPC_DRAGONFEAR:
		if (!PreApply_NPC_DRAGONFEAR(in_cpSrc, in_cpTarget, in_pMsg ))
			return false;
		break;
	case SKID_NPC_WIDESIGHT:
		if (!PreApply_NPC_WIDESIGHT(in_cpSrc, in_cpTarget, in_pMsg ))
			return false;
		break;
	case SKID_NPC_SLOWCAST:
		if (!PreApply_NPC_SLOWCAST(in_cpSrc, in_cpTarget, in_pMsg ))
			return false;
		break;
	case SKID_NPC_EXPULSION:
		if (!PreApply_NPC_EXPULSION(in_cpSrc, in_cpTarget, in_pMsg ))
			return false;
		break;
	case SKID_NPC_MAGICMIRROR:
		SetEffective_SKILLTYPEINFO2(in_cpTarget, in_pMsg->SKID, 0x11b, in_pMsg->skLevel);
		return false;
	case SKID_NPC_STONESKIN:
		PreApply_NPC_STONESKIN(in_cpTarget, in_pMsg->skLevel);  // 0x47545d
		return false;
	case SKID_NPC_ANTIMAGIC:
		PreApply_NPC_ANTIMAGIC(in_cpTarget, in_pMsg->skLevel);  // 0x4753ab
		return false;
	}
	CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo(in_pMsg->SKID);
	if (info != NULL && info->GetVersion() == 2)
		return PreApply_SKILLTYPEINFO2(in_cpSrc, in_cpTarget, in_pMsg );
	return true;
}

// OFFSET: 0x00475B3B
// FUNCTION: fn_03409
bool CCharSkill::PostApplySkill(CCharacter* in_cpSrc, CCharacter* in_cpTarget, SKILLATTACK_MSG* in_pMsg, __int64 in_pInfo)
{
	switch (in_pMsg->SKID)
	{
	case SKID_HW_NAPALMVULCAN:
		return PostApply_HW_NAPALMVULCAN(in_cpSrc, in_cpTarget, in_pMsg );
	case SKID_ASC_METEORASSAULT:
		return PostApply_ASC_METEORASSAULT(in_cpSrc, in_cpTarget, in_pMsg, (int)in_pInfo);
	case SKID_NPC_CRITICALWOUND:
		SetEffective_SKILLTYPEINFO2(in_cpTarget, 673, 0x11e, in_pMsg->skLevel);
		return true;
	}
	CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo(in_pMsg->SKID);
	if (info != NULL && info->GetVersion() == 2)
		return PostApply_SKILLTYPEINFO2(in_cpSrc, in_cpTarget, in_pMsg );
	return true;
}

// the level's time (token 0x271a, seconds) and value (token 0x2719) of a SKILLTYPEINFO2 skill as an effective state
// OFFSET: 0x0047610E
// FUNCTION: fn_03422
bool CCharSkill::SetEffective_SKILLTYPEINFO2(CCharacter* in_cpTarget, int in_SKID, int in_Effective, int in_Level)
{
	CSkillTypeInfo2* info = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)in_SKID);
	if (in_Level <= 0 || in_Level > info->GetMaxLevel())
		return false;
	STRUCT_SK_INTVALUE* value = (STRUCT_SK_INTVALUE*)info->GetInfo(0x2719);
	STRUCT_SK_INTVALUE* time = (STRUCT_SK_INTVALUE*)info->GetInfo(0x271a);
	if (value == NULL || time == NULL)
		return false;
	--in_Level;
	in_cpTarget->SetEffective(in_Effective, (time)->value.GetValue(in_Level) * 1000, (value)->value.GetValue(in_Level), 0, 0, 0);
	return true;
}

// name ours (0x47545d and 0x4753ab, one for each skill): the level's value counts for both kinds of damage. The table's
// time is passed without the factor 1000 that the other states get: Gravity's.
// OFFSET: 0x0047545D
// FUNCTION: fn_03405
void CCharSkill::PreApply_NPC_STONESKIN(CCharacter* in_cpTarget, const int in_Level)
{
	static SK_NPC_STONESKIN* cpSK = (SK_NPC_STONESKIN*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_STONESKIN);
	in_cpTarget->SetEffective(EFST_STONESKIN, cpSK->GetLifeTime(in_Level), cpSK->GetValue(in_Level), cpSK->GetValue2(in_Level), 0, 0);
}

// OFFSET: 0x004753AB
// FUNCTION: fn_03404
void CCharSkill::PreApply_NPC_ANTIMAGIC(CCharacter* in_cpTarget, const int in_Level)
{
	static SK_NPC_ANTIMAGIC* cpSK = (SK_NPC_ANTIMAGIC*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_ANTIMAGIC);
	in_cpTarget->SetEffective(EFST_ANTIMAGIC, cpSK->GetLifeTime(in_Level), cpSK->GetValue(in_Level), cpSK->GetValue2(in_Level), 0, 0);
}

// OFFSET: 0x00475DF2
// FUNCTION: fn_03414
bool CCharSkill::PreApply_HW_NAPALMVULCAN(CCharacter* in_cpSrc, CCharacter* in_cpTarget, SKILLATTACK_MSG* in_pMsg,
	const int in_pInfo)
{
	if (!in_cpTarget->IsTarget(in_cpSrc, 2))
		return false;
	int def = static_cast<CActor*>(in_cpSrc)->GetModifiedTargetTotalDEF(in_cpTarget);
	in_pMsg->par1 = in_pInfo - def;
	in_pMsg->par1 = max(1, in_pMsg->par1);
	in_pMsg->m_HitCount = in_pMsg->skLevel;
	in_pMsg->msgtype = 1;
	return true;
}

// OFFSET: 0x00475C42
// FUNCTION: fn_03411
bool CCharSkill::PostApply_HW_NAPALMVULCAN(CCharacter* in_cpSrc, CCharacter* in_cpTarget, SKILLATTACK_MSG* in_pMsg 
	)
{
	if (GetServerRandom(0, 20000) % 100 < in_pMsg->skLevel * 5)
		static_cast<CActor*>(in_cpSrc)->SetHandicapState(HEALTH_CURSE, in_cpTarget, 1000, 0, 0, 0, 0);
	return true;
}

// OFFSET: 0x00475BCE
// FUNCTION: fn_03410
bool CCharSkill::PostApply_ASC_METEORASSAULT(CCharacter* in_cpSrc, CCharacter* in_cpTarget, SKILLATTACK_MSG* in_pMsg,
	const int in_pInfo)
{
	int attackMT;
	in_cpSrc->GetParameterValue(VAR_ATTACKMT, attackMT);
	int states[3] = { 3, 10, 12 };
	static_cast<CActor*>(in_cpSrc)->SetHandicapState(states[GetServerRandom(0, 20000) % 3], in_cpTarget,
		in_pInfo, attackMT, 0, 0, 0);
	return true;
}

// OFFSET: 0x00475EB3
// FUNCTION: fn_03416
bool CCharSkill::PreApply_NPC_EARTHQUAKE(CCharacter* in_cpSrc, CCharacter* in_cpTarget, SKILLATTACK_MSG* in_pMsg,
	const int in_pInfo)
{
	in_pMsg->par1 = in_pInfo;
	in_pMsg->msgtype = 1;
	in_pMsg->m_Kind = 0;
	return true;
}

static int s_dragonFearStates[4] = { 3, 9, 8, 12 };

// OFFSET: 0x00475E50
// FUNCTION: fn_03415
bool CCharSkill::PreApply_NPC_DRAGONFEAR(CCharacter* in_cpSrc, CCharacter* in_cpTarget, SKILLATTACK_MSG* in_pMsg 
	)
{
	int attackMT;
	in_cpSrc->GetParameterValue(VAR_ATTACKMT, attackMT);
	if (in_cpTarget->IsTarget(in_cpSrc, 8))
		static_cast<CActor*>(in_cpSrc)->SetHandicapState(s_dragonFearStates[GetServerRandom(0, 20000) % 4], in_cpTarget,
			1000, attackMT, 0, 0, 0);
	return false;
}

// OFFSET: 0x00475FE3
// FUNCTION: fn_03419
bool CCharSkill::PreApply_NPC_WIDESIGHT(CCharacter* in_cpSrc, CCharacter* in_cpTarget, SKILLATTACK_MSG* in_pMsg 
	)
{
	if (in_cpTarget->GetType() == NPC_EVT_TYPE)
		return false;
	int effectState;
	in_cpTarget->GetParameterValue(VAR_EFFECTSTATE, effectState);
	if (effectState & EFFECTSTATE_BURROW)
		CCharacterMgr::GetObj()->SendMsg(NULL, in_cpTarget, CM_RESET_EFFECTSTATE, 2, 0, 0, MSGpar::CVar());
	if (effectState & EFFECTSTATE_HIDING)
		CCharacterMgr::GetObj()->SendMsg(NULL, in_cpTarget, CM_RESET_EFFECTSTATE, 4, 0, 0, MSGpar::CVar());
	return false;
}

// OFFSET: 0x00475FA7
// FUNCTION: fn_03418
bool CCharSkill::PreApply_NPC_SLOWCAST(CCharacter* in_cpSrc, CCharacter* in_cpTarget, SKILLATTACK_MSG* in_pMsg 
	)
{
	if (in_cpTarget->IsTarget(in_cpSrc, 8))
		SetEffective_SKILLTYPEINFO2(in_cpTarget, 672, 0x11a, in_pMsg->skLevel);
	return false;
}

// OFFSET: 0x00475ED1
// FUNCTION: fn_03417
bool CCharSkill::PreApply_NPC_EXPULSION(CCharacter* in_cpSrc, CCharacter* in_cpTarget, SKILLATTACK_MSG* in_pMsg 
	)
{
	if (!in_cpTarget->IsTarget(in_cpSrc, 0))
		return false;
	int x;
	int y;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, x);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, y);
	CMapRes* mapRes = in_cpSrc->GetMapRes();
	if (mapRes != NULL)
	{
		mapRes->GetRandomPosExceptWarp(x, y);
		int attackMT;
		in_cpSrc->GetParameterValue(VAR_ATTACKMT, attackMT);
		unsigned long executionTime = timeGetTime() + attackMT + 500;
		COMMAND_QUEUE command;
		command.commandID = TELEPORT_IN;
		command.executionTime = executionTime;
		command.sender = in_cpSrc->GetAccountID();
		command.par1 = (unsigned long)mapRes->m_mapName;
		command.par2 = x;
		command.par3 = y;
		command.par4 = 0;
		in_cpTarget->InsertCommand(&command);
	}
	return true;
}

// OFFSET: 0x00476049
// FUNCTION: fn_03420
bool CCharSkill::PreApply_SKILLTYPEINFO2(CCharacter* in_cpSrc, CCharacter* in_cpTarget, SKILLATTACK_MSG* in_pMsg 
	)
{
	CSkillTypeInfo2* info = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(in_pMsg->SKID);
	STRUCT_SK_EVENT* event = (STRUCT_SK_EVENT*)info->GetInfo(0x2711);
	if (event != NULL)
	{
		if (!ParseSkillInfo(in_cpSrc, event->infoMap, in_cpTarget, in_pMsg, true))
			return false;
	}
	return true;
}

// OFFSET: 0x00475C86
// FUNCTION: fn_03412
bool CCharSkill::PostApply_SKILLTYPEINFO2(CCharacter* in_cpSrc, CCharacter* in_cpTarget, SKILLATTACK_MSG* in_pMsg 
	)
{
	CSkillTypeInfo2* info = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(in_pMsg->SKID);
	STRUCT_SK_EVENT* event = (STRUCT_SK_EVENT*)info->GetInfo(0x2712);
	if (event != NULL)
	{
		if (!ParseSkillInfo(in_cpSrc, event->infoMap, in_cpTarget, in_pMsg, false))
			return false;
	}
	return true;
}

// ZC_USE_SKILL to the source's neighbourhood
// OFFSET: 0x00474911
// FUNCTION: fn_03396
void CCharSkill::BroadcastSkillEffect(CCharacter* in_cpSrc, unsigned short in_SKID, unsigned long in_targetAID,
	unsigned long in_srcAID, AEGIS_USESKILL_LEVEL in_level, bool in_bResult)
{
	PACKET_ZC_USESKILL packet;
	packet.PacketType = 0x9cb;
	packet.SKID = in_SKID;
	packet.targetAID = in_targetAID;
	packet.srcAID = in_srcAID;
	packet.result = in_bResult;
	packet.level = in_level;
	CCharacterMgr::GetObj()->SendMsg(NULL, in_cpSrc, CM_SEND_DAMAGEPACKET, sizeof(packet), (int)&packet, 0,
		MSGpar::CVar());
}

// ZC_NOTIFY_SKILL2 without damage to the source's neighbourhood
// OFFSET: 0x00474878
// FUNCTION: fn_03395
void CCharSkill::BroadcastSkillEffect(CCharacter* in_cpSrc, unsigned short in_SKID, unsigned long in_targetAID,
	int in_level)
{
	int attackMT;
	in_cpSrc->GetParameterValue(VAR_ATTACKMT, attackMT);
	PACKET_ZC_NOTIFY_SKILL2 packet;
	packet.PacketType = HEADER_ZC_NOTIFY_SKILL2;
	packet.SKID = in_SKID;
	packet.AID = in_cpSrc->GetAccountID();
	packet.targetID = in_targetAID;
	packet.startTime = timeGetTime();
	packet.attackMT = attackMT;
	packet.attackedMT = 0;
	packet.damage = -30000;
	packet.level = in_level;
	packet.count = 1;
	packet.action = ACTION_SKILL;
	CCharacterMgr::GetObj()->SendMsg(NULL, in_cpSrc, CM_SEND_DAMAGEPACKET, sizeof(packet), (int)&packet, 0,
		MSGpar::CVar());
}

// OFFSET: 0x00477400
// FUNCTION: fn_03442
int CCharSkill::UseSkill_NPC_INVINCIBLE(CCharacter* in_cpSrc, CCharacter* in_cpTarget, MSG_TYPE4_FIVEDWORD* in_pData)
{
	in_cpSrc->SetEffective(EFST_INVINCIBLE, 300000, 1, 0, 0, 0);
	return -1;
}

// OFFSET: 0x0047742B
// FUNCTION: fn_03443
int CCharSkill::UseSkill_NPC_INVINCIBLEOFF(CCharacter* in_cpSrc, CCharacter* in_cpTarget, MSG_TYPE4_FIVEDWORD* in_pData)
{
	in_cpSrc->ResetEffective(EFST_INVINCIBLE, 0);
	return -1;
}

// OFFSET: 0x004773B8
// FUNCTION: fn_03441
int CCharSkill::UseSkill_NPC_HELLPOWER(CCharacter* in_cpSrc, CCharacter* in_cpTarget, MSG_TYPE4_FIVEDWORD* in_pData)
{
	if (in_cpTarget != in_cpSrc && !in_cpTarget->IsTarget(in_cpSrc, 0))
		return 10;
	in_cpTarget->SetEffective(EFST_HELLPOWER, 180000, 1, 0, 0, 0);
	return -1;
}

// OFFSET: 0x00477447
// FUNCTION: fn_03444
int CCharSkill::UseSkill_NPC_WIDEHELLDIGNITY(CCharacter* in_cpSrc, CCharacter* in_cpTarget,
	MSG_TYPE4_FIVEDWORD* in_pData)
{
	CMapRes* mapRes = in_cpSrc->GetMapRes();
	if (mapRes == NULL)
		return 10;
	int xPos;
	int yPos;
	in_cpSrc->GetParameterValue(VAR_CURXPOS, xPos);
	in_cpSrc->GetParameterValue(VAR_CURYPOS, yPos);
	NEIGHBORHOOD_SECTION result;
	result.section[0] = NULL;
	result.section[1] = NULL;
	result.section[2] = NULL;
	result.section[3] = NULL;
	mapRes->m_sectionMgr.GetNeighborhoodSections(xPos, yPos, 14, &result);
	for (int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* characters = result.section[i];
		if (characters == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator iter = characters->begin(); iter != characters->end();)
		{
			CCharacter* ch = *iter++;
			if (ch == NULL)
				continue;
			const int type = ch->GetType();
			if (type == NPC_PET_TYPE || type == NPC_EVT_TYPE)
				continue;
			const unsigned long aid = in_cpSrc->GetAccountID();
			if (ch->GetAccountID() != aid && type != ITEM_TYPE && ch->IsTarget(in_cpSrc, 0)
				&& in_cpSrc->IsMyArea(ch, 14))
				ch->SetEffective(EFST_HELLPOWER, 180000, 1, 0, 0, 0);
		}
	}
	return -1;
}

// OFFSET: 0x00476CE3
// FUNCTION: fn_03432
int CCharSkill::UseSkill_GM_SANDMAN(CCharacter* in_cpSrc, CCharacter* in_cpTarget, MSG_TYPE4_FIVEDWORD* in_pData)
{
	static_cast<CActor*>(in_cpSrc)->SetHandicapState(BODY_SLEEP, in_cpTarget, 1000, 0, 120000, 0, 1);
	return -1;
}

// OFFSET: 0x00477F38
// FUNCTION: fn_03454
int CCharSkill::UseSkill_SOUND(CCharacter* in_cpSrc, int in_SKID, MSG_TYPE4_FIVEDWORD* in_pData)
{
	static_cast<CActor*>(in_cpSrc)->ReduceSPByUseSkill(in_pData->data4);
	return -1;
}

// OFFSET: 0x004771C1
// FUNCTION: fn_03438
int CCharSkill::UseSkill_NPC_ALLHEAL(CCharacter* in_cpSrc, CCharacter* in_cpTarget, MSG_TYPE4_FIVEDWORD* in_pData)
{
	int hp;
	int maxHP;
	in_cpTarget->GetParameterValue(VAR_HP, hp);
	in_cpTarget->GetParameterValue(VAR_MAXHP, maxHP);
	int heal = maxHP - hp;
	CCharacterMgr::GetObj()->SendMsg(NULL, in_cpTarget, CM_HEAL_HP, heal, 0, 0, MSGpar::CVar());
	BroadcastSkillEffect(in_cpSrc, SKID_AL_HEAL, in_cpTarget->GetAccountID(), in_cpSrc->GetAccountID(), heal, true);
	return -1;
}

// OFFSET: 0x00476AD5
// FUNCTION: fn_03430
int CCharSkill::UseSkill_CASH_BLESSING(CCharacter* in_cpSrc, CCharacter* in_cpTarget, MSG_TYPE4_FIVEDWORD* in_pData)
{
	if (in_cpSrc->GetType() != PC_TYPE)
		return 10;
	CPC* pc = (CPC*)in_cpSrc;
	for (std::list<unsigned long>::iterator iter = pc->m_groupMember.begin(); iter != pc->m_groupMember.end(); ++iter)
	{
		CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(*iter, PC_TYPE);
		if (ch == NULL)
			continue;
		int isDead;
		ch->GetParameterValue(VAR_ISMAGICIMMUNE, isDead);
		if (isDead != 0)
			continue;
		if (!in_cpSrc->IsMyArea(ch, 18))
			continue;
		CCharacterMgr::GetObj()->SendMsg(in_cpSrc, ch, CM_BLESSING_FROM_ACOLYTE, in_pData->data1, in_pData->data2,
			in_pData->data5, MSGpar::CVar());
		BroadcastSkillEffect(in_cpSrc, SKID_AL_BLESSING, ch->GetAccountID(), ch->GetAccountID(), in_pData->data5, true);
	}
	return -1;
}

// OFFSET: 0x00476B99
// FUNCTION: fn_03431
int CCharSkill::UseSkill_CASH_INCAGI(CCharacter* in_cpSrc, CCharacter* in_cpTarget, MSG_TYPE4_FIVEDWORD* in_pData)
{
	if (in_cpSrc->GetType() != PC_TYPE)
		return 10;
	int hp = 0;
	in_cpSrc->GetParameterValue(VAR_HP, hp);
	if (hp < in_pData->data2)
	{
		static_cast<CPC*>(in_cpSrc)->SkillUseAck(SKID_CASH_INCAGI, 0, false, USESKILL_FAIL_HP_INSUFFICIENT);
		return 10;
	}
	in_cpSrc->UpdateParameterValue(VAR_HP, -in_pData->data2);
	CPC* pc = (CPC*)in_cpSrc;
	for (std::list<unsigned long>::iterator iter = pc->m_groupMember.begin(); iter != pc->m_groupMember.end(); ++iter)
	{
		CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(*iter, PC_TYPE);
		if (ch == NULL)
			continue;
		int isDead;
		ch->GetParameterValue(VAR_ISMAGICIMMUNE, isDead);
		if (isDead != 0)
			continue;
		if (!in_cpSrc->IsMyArea(ch, 18) || ch->GetEffective(EFST_PROPERTYUNDEAD, 0))
			continue;
		CCharacterMgr::GetObj()->SendMsg(in_cpSrc, ch, CM_AGI_CHANGE, in_pData->data5 + 2, in_pData->data1, 29,
			MSGpar::CVar());
		CCharacterMgr::GetObj()->SendMsg(in_cpSrc, ch, CM_SETEFFECTIVE, 12, in_pData->data1, in_pData->data5, MSGpar::CVar());
		BroadcastSkillEffect(in_cpSrc, SKID_AL_INCAGI, ch->GetAccountID(), ch->GetAccountID(), in_pData->data5, true);
	}
	return -1;
}

// OFFSET: 0x004769FD
// FUNCTION: fn_03429
int CCharSkill::UseSkill_CASH_ASSUMPTIO(CCharacter* in_cpSrc, CCharacter* in_cpTarget, MSG_TYPE4_FIVEDWORD* in_pData)
{
	if (in_cpSrc->GetType() != PC_TYPE)
		return 10;
	CPC* pc = (CPC*)in_cpSrc;
	for (std::list<unsigned long>::iterator iter = pc->m_groupMember.begin(); iter != pc->m_groupMember.end(); ++iter)
	{
		CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(*iter, PC_TYPE);
		if (ch == NULL)
			continue;
		int isDead;
		ch->GetParameterValue(VAR_ISMAGICIMMUNE, isDead);
		if (isDead != 0)
			continue;
		if (!in_cpSrc->IsMyArea(ch, 18))
			continue;
		ch->ResetEffective(EFST_KAITE, 0);
		ch->SetEffective(EFST_ASSUMPTIO_BUFF, in_pData->data1, in_pData->data5, 0, 0, 0);
		BroadcastSkillEffect(in_cpSrc, SKID_HP_ASSUMPTIO, ch->GetAccountID(), ch->GetAccountID(), in_pData->data5, true);
	}
	return -1;
}

// OFFSET: 0x004751D3
// FUNCTION: fn_03402
bool CCharSkill::IsEnableStrip(CCharacter* in_cpSrc, CCharacter* in_cpTarget, int in_SKID, int& io_SP)
{
	int sp = io_SP;
	io_SP = 0;
	int efst;
	int resist;
	unsigned long location;
	switch (in_SKID)
	{
	case SKID_RG_STRIPWEAPON:
		efst = EFST_NOEQUIPWEAPON;
		resist = EFST_PROTECTWEAPON;
		location = LOCATION_RARM;
		break;
	case SKID_RG_STRIPSHIELD:
		efst = EFST_NOEQUIPSHIELD;
		resist = EFST_PROTECTSHIELD;
		location = LOCATION_LARM;
		break;
	case SKID_RG_STRIPARMOR:
		efst = EFST_NOEQUIPARMOR;
		resist = EFST_PROTECTARMOR;
		location = LOCATION_BODY;
		break;
	case SKID_RG_STRIPHELM:
		efst = EFST_NOEQUIPHELM;
		resist = EFST_PROTECTHELM;
		location = LOCATION_HEAD2;
		break;
	default:
		return false;
	}
	int targetType = in_cpTarget->GetType();
	if (in_cpSrc->GetType() == PC_TYPE)
	{
		if (targetType == SKILL_TYPE)
			return false;
	}
	else if (targetType != PC_TYPE)
		return false;
	if (!in_cpTarget->IsTarget(in_cpSrc, 0))
		return false;
	if (in_cpTarget->GetEffective(efst, 0))
		return false;
	if (in_cpTarget->GetEffectState() & EFFECTSTATE_MADOGEAR)
		return false;
	io_SP = sp;
	if (targetType == PC_TYPE)
	{
		if (in_cpTarget->GetEffective(resist, 0))
			return false;
		IVItEquipItem* item = static_cast<CPC*>(in_cpTarget)->GetEquipItem(location);
		if (item == NULL)
			return false;
		if (in_SKID == SKID_RG_STRIPSHIELD)
		{
			// a weapon in the shield slot (dual wield) cannot be stripped as a shield
			CITP* itp = g_itpMgr.GetITP(item->m_ID);
			if (itp == NULL || itp->IsWeapon())
				return false;
		}
	}
	return true;
}

// OFFSET: 0x00477B33
// FUNCTION: fn_03450
int CCharSkill::UseSkill_RG_STRIPWEAPON(CCharacter* in_cpSrc, CCharacter* in_cpTarget, MSG_TYPE4_FIVEDWORD* in_pData,
	bool in_bForce)
{
	int result = 10;
	int sp = in_pData->data4;
	bool enable = IsEnableStrip(in_cpSrc, in_cpTarget, SKID_RG_STRIPWEAPON, sp);
	if (!in_bForce && sp)
	{
		static_cast<CActor*>(in_cpSrc)->ReduceSPByUseSkill(sp);
		static_cast<CActor*>(in_cpSrc)->BeginSkillPostDelay(SKID_RG_STRIPWEAPON, in_pData->data5);
	}
	if (!enable)
		return 10;
	int srcDex = 0;
	int targetDex = 0;
	in_cpSrc->GetParameterValue(VAR_DEX, srcDex);
	in_cpTarget->GetParameterValue(VAR_DEX, targetDex);
	int rate;
	if (!in_bForce)
		rate = in_pData->data1 + 2 * (srcDex - targetDex);
	else
		rate = 1000;
	if (rate > GetServerRandom(0, 20000) % 1000)
	{
		int time;
		if (in_cpTarget->GetType() == PC_TYPE)
		{
			time = ((in_pData->data5 + 4) * 30 - targetDex + srcDex) * 500;
			static_cast<CPC*>(in_cpTarget)->TakeOffEquip(LOCATION_RARM);
			static_cast<CPC*>(in_cpTarget)->CheckWeaponState();
		}
		else
		{
			time = ((in_pData->data5 + 2) * 30 - targetDex + srcDex) * 1000;
			static_cast<CNPC*>(in_cpTarget)->SetATKPercentInfo(215, time, -25);
		}
		CCharacterMgr::GetObj()->SendMsg(NULL, in_cpTarget, CM_SETEFFECTIVE, 0x32, time, 1, MSGpar::CVar());
		result = -1;
	}
	return result;
}

// OFFSET: 0x004779E7
// FUNCTION: fn_03449
int CCharSkill::UseSkill_RG_STRIPSHIELD(CCharacter* in_cpSrc, CCharacter* in_cpTarget, MSG_TYPE4_FIVEDWORD* in_pData,
	bool in_bForce)
{
	int result = 10;
	int sp = in_pData->data4;
	bool enable = IsEnableStrip(in_cpSrc, in_cpTarget, SKID_RG_STRIPSHIELD, sp);
	if (!in_bForce && sp)
	{
		static_cast<CActor*>(in_cpSrc)->ReduceSPByUseSkill(sp);
		static_cast<CActor*>(in_cpSrc)->BeginSkillPostDelay(SKID_RG_STRIPSHIELD, in_pData->data5);
	}
	if (!enable)
		return 10;
	int srcDex = 0;
	int targetDex = 0;
	in_cpSrc->GetParameterValue(VAR_DEX, srcDex);
	in_cpTarget->GetParameterValue(VAR_DEX, targetDex);
	int rate;
	if (!in_bForce)
		rate = in_pData->data1 + 2 * (srcDex - targetDex);
	else
		rate = 1000;
	if (rate > GetServerRandom(0, 20000) % 1000)
	{
		int time;
		if (in_cpTarget->GetType() == PC_TYPE)
		{
			time = ((in_pData->data5 + 4) * 30 - targetDex + srcDex) * 500;
			static_cast<CPC*>(in_cpTarget)->TakeOffEquip(LOCATION_LARM);
			static_cast<CPC*>(in_cpTarget)->CheckWeaponState();
			in_cpTarget->SetEffective(EFST_NOEQUIPSHIELD, time, 1, 0, 0, 0);
			result = -1;
		}
		else
		{
			time = ((in_pData->data5 + 2) * 30 - targetDex + srcDex) * 1000;
			static_cast<CNPC*>(in_cpTarget)->SetDEFPercentInfo(216, time, -15);
			CCharacterMgr::GetObj()->SendMsg(NULL, in_cpTarget, CM_SETEFFECTIVE, 0x33, time, 1, MSGpar::CVar());
			result = -1;
		}
	}
	return result;
}

// OFFSET: 0x0047771A
// FUNCTION: fn_03447
int CCharSkill::UseSkill_RG_STRIPARMOR(CCharacter* in_cpSrc, CCharacter* in_cpTarget, MSG_TYPE4_FIVEDWORD* in_pData,
	bool in_bForce)
{
	int result = 10;
	int sp = in_pData->data4;
	bool enable = IsEnableStrip(in_cpSrc, in_cpTarget, SKID_RG_STRIPARMOR, sp);
	if (!in_bForce && sp)
	{
		static_cast<CActor*>(in_cpSrc)->ReduceSPByUseSkill(sp);
		static_cast<CActor*>(in_cpSrc)->BeginSkillPostDelay(SKID_RG_STRIPARMOR, in_pData->data5);
	}
	if (!enable)
		return 10;
	int srcDex = 0;
	int targetDex = 0;
	in_cpSrc->GetParameterValue(VAR_DEX, srcDex);
	in_cpTarget->GetParameterValue(VAR_DEX, targetDex);
	int rate;
	if (!in_bForce)
		rate = in_pData->data1 + 2 * (srcDex - targetDex);
	else
		rate = 1000;
	if (rate > GetServerRandom(0, 20000) % 1000)
	{
		int time;
		if (in_cpTarget->GetType() == PC_TYPE)
		{
			time = ((in_pData->data5 + 4) * 30 - targetDex + srcDex) * 500;
			static_cast<CPC*>(in_cpTarget)->TakeOffEquip(LOCATION_BODY);
			static_cast<CPC*>(in_cpTarget)->CheckWeaponState();
		}
		else
		{
			int amount;  // the target's VIT, then 40 % of it
			in_cpTarget->GetParameterValue(VAR_VIT, amount);
			amount = amount * 40 / 100;
			time = ((in_pData->data5 + 2) * 30 - targetDex + srcDex) * 1000;
			CCharacterMgr::GetObj()->SendMsg(NULL, in_cpTarget, CM_VIT_CHANGE, -amount, time, 217, MSGpar::CVar());
		}
		CCharacterMgr::GetObj()->SendMsg(NULL, in_cpTarget, CM_SETEFFECTIVE, 0x34, time, 1, MSGpar::CVar());
		result = -1;
	}
	return result;
}

// OFFSET: 0x0047787F
// FUNCTION: fn_03448
int CCharSkill::UseSkill_RG_STRIPHELM(CCharacter* in_cpSrc, CCharacter* in_cpTarget, MSG_TYPE4_FIVEDWORD* in_pData,
	bool in_bForce)
{
	int result = 10;
	int sp = in_pData->data4;
	bool enable = IsEnableStrip(in_cpSrc, in_cpTarget, SKID_RG_STRIPHELM, sp);
	if (!in_bForce && sp)
	{
		static_cast<CActor*>(in_cpSrc)->ReduceSPByUseSkill(sp);
		static_cast<CActor*>(in_cpSrc)->BeginSkillPostDelay(SKID_RG_STRIPHELM, in_pData->data5);
	}
	if (!enable)
		return 10;
	int srcDex = 0;
	int targetDex = 0;
	in_cpSrc->GetParameterValue(VAR_DEX, srcDex);
	in_cpTarget->GetParameterValue(VAR_DEX, targetDex);
	int rate;
	if (!in_bForce)
		rate = in_pData->data1 + 2 * (srcDex - targetDex);
	else
		rate = 1000;
	if (rate > GetServerRandom(0, 20000) % 1000)
	{
		int time;
		if (in_cpTarget->GetType() == PC_TYPE)
		{
			time = ((in_pData->data5 + 4) * 30 - targetDex + srcDex) * 500;
			static_cast<CPC*>(in_cpTarget)->TakeOffEquip(LOCATION_HEAD2);
			static_cast<CPC*>(in_cpTarget)->CheckWeaponState();
		}
		else
		{
			int amount;  // the target's INT, then 40 % of it
			in_cpTarget->GetParameterValue(VAR_INT, amount);
			amount = amount * 40 / 100;
			time = ((in_pData->data5 + 2) * 30 - targetDex + srcDex) * 1000;
			CCharacterMgr::GetObj()->SendMsg(NULL, in_cpTarget, CM_INT_CHANGE, -amount, time, 218, MSGpar::CVar());
		}
		CCharacterMgr::GetObj()->SendMsg(NULL, in_cpTarget, CM_SETEFFECTIVE, 0x35, time, 1, MSGpar::CVar());
		result = -1;
	}
	return result;
}

// OFFSET: 0x00477F53
// FUNCTION: fn_03455
int CCharSkill::UseSkill_ST_FULLSTRIP(CCharacter* in_cpSrc, CCharacter* in_cpTarget, MSG_TYPE4_FIVEDWORD* in_pData)
{
	if (in_cpTarget->GetEffectState() & EFFECTSTATE_MADOGEAR)
		return 10;
	static_cast<CActor*>(in_cpSrc)->ReduceSPByUseSkill(in_pData->data4);
	static_cast<CActor*>(in_cpSrc)->BeginSkillPostDelay(SKID_ST_FULLSTRIP, in_pData->data5);
	const int targetType = in_cpTarget->GetType();
	if (PC_TYPE == targetType && in_cpTarget->GetEffective(EFST_PROTECTWEAPON, 0) && in_cpTarget->GetEffective(EFST_PROTECTSHIELD, 0)
		&& in_cpTarget->GetEffective(EFST_PROTECTARMOR, 0) && in_cpTarget->GetEffective(EFST_PROTECTHELM, 0))
	{
		// every piece is chemical-protected
		PACKET_ZC_SKILLMSG packet;
		packet.PacketType = HEADER_ZC_SKILLMSG;
		packet.MsgNo = 40;
		CCharacterMgr::GetObj()->SendMsg(NULL, in_cpSrc, CM_SEND_PACKET, sizeof(packet), (int)&packet, 0, MSGpar::CVar());
		return 10;
	}
	int srcDex = 0;
	int targetDex = 0;
	in_cpSrc->GetParameterValue(VAR_DEX, srcDex);
	in_cpTarget->GetParameterValue(VAR_DEX, targetDex);
	int rate = in_pData->data1 + 2 * (srcDex - targetDex);
	if (rate < in_pData->data1)
		rate = in_pData->data1;
	bool stripped = false;
	if (GetServerRandom(0, 20000) % 1000 < rate)
	{
		if (UseSkill_RG_STRIPWEAPON(in_cpSrc, in_cpTarget, in_pData, true) == -1)
			stripped = true;
		if (UseSkill_RG_STRIPSHIELD(in_cpSrc, in_cpTarget, in_pData, true) == -1)
			stripped = true;
		if (UseSkill_RG_STRIPARMOR(in_cpSrc, in_cpTarget, in_pData, true) == -1)
			stripped = true;
		if (UseSkill_RG_STRIPHELM(in_cpSrc, in_cpTarget, in_pData, true) == -1)
			stripped = true;
		if (stripped)
			return -1;
	}
	return 10;
}

// in_Idx counts the splash cells column by column, in_Dist cells to a column; the cells past the
// (2 * in_Range + 1) full columns come in columns one cell shorter.
// The cells a splash covers. Kind 173 is a cross around in_From; any other kind is a band in_Dist cells to each side
// of the line from in_From toward in_To, in_Range cells long. The band is straight within a slope of 1/3 of an axis,
// else diagonal (with a second, offset set of cells to fill the gaps). Only the middle line's cells are checked.
// OFFSET: 0x00474C60
// FUNCTION: fn_03401
std::vector<CSplashCellPosInfo> CCharSkill::GetSplashCells(unsigned long in_Kind, PosInfo in_From, PosInfo in_To,
	int in_Dist, int in_Range) const
{
	std::vector<CSplashCellPosInfo> cells;
	if (in_Kind == 173)
	{
		for (int i = -in_Dist; i <= in_Dist; ++i)
			for (int j = -in_Range; j <= in_Range; ++j)
				cells.push_back(CSplashCellPosInfo(in_From.x + i, in_From.y + j, false));
		for (int i = -in_Range; i <= in_Range; ++i)
			for (int j = -in_Dist; j <= in_Dist; ++j)
				if (j < -in_Range || j > in_Range)
					cells.push_back(CSplashCellPosInfo(in_From.x + i, in_From.y + j, false));
	}
	else
	{
		float dx = (float)(in_To.x - in_From.x);
		float dy = (float)(in_To.y - in_From.y);
		int sx = (in_To.x - in_From.x > 0) ? 1 : -1;
		int sy = (in_To.y - in_From.y > 0) ? 1 : -1;
		float slope = dy / dx;
		if (fabs(slope) <= 1.0 / 3)
		{
			for (int i = -in_Dist; i <= in_Dist; ++i)
				for (int k = 0; k <= in_Range; ++k)
					cells.push_back(CSplashCellPosInfo(in_From.x + k * sx, in_From.y + i * sy, i == 0));
		}
		else if (fabs(slope) >= 3.0f)
		{
			for (int i = -in_Dist; i <= in_Dist; ++i)
				for (int k = 0; k <= in_Range; ++k)
					cells.push_back(CSplashCellPosInfo(in_From.x + i * sx, in_From.y + k * sy, i == 0));
		}
		else if (slope < 0)
		{
			for (int i = -in_Dist; i <= in_Dist; ++i)
				for (int k = 0; k <= in_Range; ++k)
					cells.push_back(CSplashCellPosInfo(in_From.x + (i + k * sx), in_From.y + (i + k * sy), i == 0));
			if (sy > 0)
			{
				for (int i = -in_Dist; i < in_Dist; ++i)
					for (int k = 0; k <= in_Range - 1; ++k)
						cells.push_back(CSplashCellPosInfo(in_From.x + (i + k * sx), in_From.y + (i + sy + k * sy), false));
			}
			else
			{
				for (int i = 1 - in_Dist; i <= in_Dist; ++i)
					for (int k = 0; k <= in_Range - 1; ++k)
						cells.push_back(CSplashCellPosInfo(in_From.x + (i + k * sx), in_From.y + (i + sy + k * sy), false));
			}
		}
		else
		{
			for (int i = -in_Dist; i <= in_Dist; ++i)
				for (int k = 0; k <= in_Range; ++k)
					cells.push_back(CSplashCellPosInfo(in_From.x + (i + k * sx), in_From.y + (k * sy - i), i == 0));
			if (sy < 0)
			{
				for (int i = -in_Dist; i < in_Dist; ++i)
					for (int k = 0; k <= in_Range - 1; ++k)
						cells.push_back(CSplashCellPosInfo(in_From.x + (i + k * sx), in_From.y + (sy - i + k * sy), false));
			}
			else
			{
				for (int i = 1 - in_Dist; i <= in_Dist; ++i)
					for (int k = 0; k <= in_Range - 1; ++k)
						cells.push_back(CSplashCellPosInfo(in_From.x + (i + k * sx), in_From.y + (sy - i + k * sy), false));
			}
		}
	}
	return cells;
}

// OFFSET: 0x00474BE1
// FUNCTION: fn_03400
int CCharSkill::GetPlusATTPower_KN_BRANDISHSPEAR(int in_Level, int in_Range, int in_Dist, int in_Idx)
{
	int fullCells = (2 * in_Range + 1) * in_Dist;
	int row;
	if (in_Idx < fullCells)
		row = in_Idx % in_Dist;
	else
		row = (in_Idx - fullCells) % (in_Dist - 1) + 1;
	if (in_Level >= 10)
	{
		if (row < 2)
			return 262;
		if (row == 2)
			return 225;
		if (row == 3)
			return 150;
	}
	else if (in_Level >= 7)
	{
		if (row < 2)
			return (in_Level + 5) * 15;
		if (row == 2)
			return (in_Level + 5) * 10;
	}
	else if (in_Level >= 4)
	{
		if (row < 2)
			return (in_Level + 5) * 10;
	}
	return 0;
}

// OFFSET: 0x00476E77
// FUNCTION: fn_03434
int CCharSkill::UseSkill_HP_ASSUMPTIO(CCharacter* in_cpSrc, CCharacter* in_cpTarget, MSG_TYPE4_FIVEDWORD* in_pData)
{
	if (in_cpTarget->GetType() != in_cpSrc->GetType())
		return 10;
	static_cast<CActor*>(in_cpSrc)->ReduceSPByUseSkill(in_pData->data4);
	in_cpTarget->SetEffective(EFST_ASSUMPTIO, in_pData->data1, 1, 0, 0, 0);
	static_cast<CActor*>(in_cpSrc)->BeginSkillPostDelay(SKID_HP_ASSUMPTIO, in_pData->data5);
	return -1;
}

// One target from the skill table: Pre/PostApply around a plain skill attack. A failed PreApply still shows the effect.
// OFFSET: 0x00474AE2
// FUNCTION: fn_03398
int CCharSkill::ExecuteTargetSkill(CCharacter* in_cpSrc, CCharacter* in_cpTarget, int in_SKID, MSG_TYPE4_FIVEDWORD* in_pData,
	SKILLATTACK_MSG* in_pMsg)
{
	CSkillTypeInfo2* info = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)in_SKID);
	if (!PreApplySkill(in_cpSrc, in_cpTarget, in_pMsg, 0))
	{
		BroadcastSkillEffect(in_cpSrc, (unsigned short)in_SKID, in_cpTarget->GetAccountID(), in_pMsg->skLevel);
		return -1;
	}
	int atkPercent = info->GetATKPercent(in_pData->data5);
	int hitPercent = info->GetHitPercent(in_pData->data5);
	if (static_cast<CActor*>(in_cpSrc)->SkillAttack(in_pMsg, atkPercent, hitPercent, false) == 1
		&& PostApplySkill(in_cpSrc, in_cpTarget, in_pMsg, 0) == true)
		return -1;
	return 10;
}

// OFFSET: 0x00474977
// FUNCTION: fn_03397
int CCharSkill::ExecuteSplashSkill(CCharacter* in_cpSrc, CCharacter* in_cpTarget, STRUCT_SK_SPLASH* in_pSplash, const int in_SKID,
	MSG_TYPE4_FIVEDWORD* in_pData, SKILLATTACK_MSG* in_pMsg)
{
	CSkillTypeInfo2* info = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(LOWORD(in_SKID));
	BroadcastSkillEffect(in_cpSrc, LOWORD(in_SKID), in_cpTarget->GetAccountID(), in_pData->data5);
	MSG_TYPE1_TWODWORD msg;
	msg.data1 = in_SKID;
	msg.data2 = in_pData->data5;
	const int atkPercent = info->GetATKPercent(in_pData->data5);
	const int hitPercent = info->GetHitPercent(in_pData->data5);
	int x;
	int y;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, x);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, y);
	CActor* actor = static_cast<CActor*>(in_cpSrc);
	if (in_pSplash->shape == 1)
	{
		const int range = info->GetSplashRange(in_pData->data5);
		MSG_TYPE2_THREEDWORD splash(in_SKID, (int)in_pData->data5, 0);
		actor->SplashAttack(atkPercent, (short)x, (short)y, 0, range, range, in_cpSrc->GetAccountID(), &splash, atkPercent, 1);
	}
	else if (in_pSplash->shape == 2)
	{
		PosInfo pos;
		pos.x = x;
		pos.y = y;
		int rangeX;
		int rangeY;
		info->GetSplashRange(in_pData->data5, rangeX, rangeY);
		actor->SplashAttack2(atkPercent, pos, 0, rangeX, rangeY, &msg, 1, hitPercent, NULL);
	}
	return -1;
}

// OFFSET: 0x00477E02
// FUNCTION: fn_03452
int CCharSkill::UseSkill_SKILLTYPEINFO2(CCharacter* in_cpSrc, CCharacter* in_cpTarget, int in_SKID,
	MSG_TYPE4_FIVEDWORD* in_pData, SKILLATTACK_MSG* in_pMsg)
{
	CSkillTypeInfo2* info = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)in_SKID);
	STRUCT_SK_SPLASH* splash = (STRUCT_SK_SPLASH*)info->GetInfo(0x2716);
	if (splash == NULL)
		return ExecuteTargetSkill(in_cpSrc, in_cpTarget, in_SKID, in_pData, in_pMsg);
	return ExecuteSplashSkill(in_cpSrc, in_cpTarget, splash, in_SKID, in_pData, in_pMsg);
}

// OFFSET: 0x0047712B
// FUNCTION: fn_03437
int CCharSkill::UseSkill_MER_SCAPEGOAT(CCharacter* in_cpSrc, CCharacter* in_cpTarget, MSG_TYPE4_FIVEDWORD* in_pData)
{
	if (in_cpSrc->GetType() != NPC_MERSOL_TYPE)
		return 10;
	CNpcMercenary* mercenary = static_cast<CNpcMercenary*>(in_cpSrc);
	CPC* owner = (CPC*)CCharacterMgr::GetObj()->FindCharacter(mercenary->m_myParentAID, PC_TYPE);
	if (owner == NULL || owner->IsDeadState())
		return 10;
	int hp;
	in_cpSrc->GetParameterValue(VAR_HP, hp);
	CCharacterMgr::GetObj()->SendMsg(NULL, owner, CM_HEAL_HP, hp, 0, 0, MSGpar::CVar());
	BroadcastSkillEffect(in_cpSrc, SKID_AL_HEAL, owner->GetAccountID(), 0, hp, true);
	mercenary->OnDead(0);
	return -1;
}

// OFFSET: 0x0047765C
// FUNCTION: fn_03446
int CCharSkill::UseSkill_RG_CLOSECONFINE(CCharacter* in_cpSrc, CCharacter* in_cpTarget, MSG_TYPE4_FIVEDWORD* in_pData)
{
	if (in_cpSrc->GetEffective(EFST_RG_CCONFINE_M, 0))
	{
		// release the one already confined
		int prevAID = in_cpSrc->GetEffective(EFST_RG_CCONFINE_M, 1);
		in_cpSrc->ResetEffective(EFST_RG_CCONFINE_M, 0);
		CCharacterMgr::GetObj()->SendMsg(in_cpSrc, prevAID, CM_RESETEFFECTIVE, 201, 0, 0, MSGpar::CVar());
	}
	static_cast<CActor*>(in_cpSrc)->ReduceSPByUseSkill(in_pData->data4);
	in_cpTarget->SetEffective(EFST_RG_CCONFINE_S, in_pData->data3, in_cpSrc->GetAccountID(), 0, 0, 0);
	in_cpSrc->SetEffective(EFST_RG_CCONFINE_M, in_pData->data3, in_pData->data1, in_cpTarget->GetAccountID(), 0, 1);
	return -1;
}

// OFFSET: 0x0047694D
// FUNCTION: fn_03428
int CCharSkill::UseSkill_ASC_METEORASSAULT(CCharacter* in_cpSrc, CCharacter* in_cpTarget, MSG_TYPE4_FIVEDWORD* in_pData)
{
	static_cast<CActor*>(in_cpSrc)->ReduceSPByUseSkill(in_pData->data4);
	int x = 0;
	int y = 0;
	in_cpSrc->GetParameterValue(VAR_CURXPOS, x);
	in_cpSrc->GetParameterValue(VAR_CURYPOS, y);
	int damage = in_pData->data1;
	if (in_cpSrc->GetType() != PC_TYPE)
		damage = in_pData->data5 * 88;
	MSG_TYPE2_THREEDWORD msg;
	msg.data1 = 406;
	msg.data2 = in_pData->data5;
	msg.data3 = in_pData->data2;
	static_cast<CActor*>(in_cpSrc)->SplashAttack(damage, (short)x, (short)y, 0, 2, 2, in_cpSrc->GetAccountID(), &msg,
		in_pData->data2, 1);
	static_cast<CActor*>(in_cpSrc)->BeginSkillPostDelay(SKID_ASC_METEORASSAULT, in_pData->data5);
	return -1;
}

// OFFSET: 0x0047722C
// FUNCTION: fn_03439
int CCharSkill::UseSkill_NPC_EARTHQUAKE(CCharacter* in_cpSrc, MSG_TYPE4_FIVEDWORD* in_pData)
{
	BroadcastSkillEffect(in_cpSrc, SKID_NPC_EARTHQUAKE, in_cpSrc->GetAccountID(), -1);
	int x = 0;
	int y = 0;
	in_cpSrc->GetParameterValue(VAR_CURXPOS, x);
	in_cpSrc->GetParameterValue(VAR_CURYPOS, y);
	CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), x, y,
		in_cpSrc->GetMapRes(), 0xc6, in_cpSrc->GetAccountID(), timeGetTime() + 1200, (unsigned short)in_pData->data5, SKID_NPC_EARTHQUAKE,
		3, 0, 1, -1);
	return -1;
}

// 0x4772f2
// OFFSET: 0x004772F2
// FUNCTION: fn_03440
int CCharSkill::UseSkill_NPC_EARTHQUAKE_K(CCharacter* in_cpSrc, MSG_TYPE4_FIVEDWORD* in_pData)
{
	BroadcastSkillEffect(in_cpSrc, SKID_NPC_EARTHQUAKE_K, in_cpSrc->GetAccountID(), -1);
	int x = 0;
	int y = 0;
	in_cpSrc->GetParameterValue(VAR_CURXPOS, x);
	in_cpSrc->GetParameterValue(VAR_CURYPOS, y);
	CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), x, y,
		in_cpSrc->GetMapRes(), 0xc6, in_cpSrc->GetAccountID(), timeGetTime() + 1200, (unsigned short)in_pData->data5,
		SKID_NPC_EARTHQUAKE_K, 3, 0, 1, -1);
	return -1;
}

// OFFSET: 0x0047703B
// FUNCTION: fn_03436
int CCharSkill::UseSkill_HW_NAPALMVULCAN(CCharacter* in_cpSrc, CCharacter* in_cpTarget, MSG_TYPE4_FIVEDWORD* in_pData,
	SKILLATTACK_MSG* in_pMsg)
{
	int x = 0;
	int y = 0;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, x);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, y);
	int damage = (int)in_cpSrc->GetParameterValue64(188);
	damage = in_pData->data1 * damage / 100;
	CActor* actor = static_cast<CActor*>(in_cpSrc);
	// the damage splits over everyone in the cross
	damage = damage / max(actor->GetCountInArea(x, y, 1, 0, 0, 1), 1);
	MSG_TYPE2_THREEDWORD msg;
	msg.data1 = in_pMsg->SKID;
	msg.data2 = in_pMsg->m_SKLevel;
	msg.data3 = damage;
	actor->SplashAttack(damage, (short)x, (short)y, 0, 1, 1, in_cpSrc->GetAccountID(), &msg, 0, 1);
	actor->BeginSkillPostDelay(SKID_HW_NAPALMVULCAN, in_pData->data5);
	return -1;
}

// OFFSET: 0x00477E4E
// FUNCTION: fn_03453
int CCharSkill::UseSkill_SN_SHARPSHOOTING(CCharacter* in_cpSrc, CCharacter* in_cpTarget, MSG_TYPE4_FIVEDWORD* in_pData,
	SKILLATTACK_MSG* in_pMsg)
{
	if (!in_cpSrc->IsActor())
		return 10;
	MSG_TYPE1_TWODWORD msg;
	msg.data1 = 382;
	msg.data2 = in_pData->data5;
	PosInfo pos;
	pos.x = in_pMsg->m_Cell1;
	pos.y = in_pMsg->m_Cell2;
	int percent = in_pData->data1;
	if (in_cpSrc->GetType() == NPC_MOB_TYPE)
		percent = in_pData->data5 * 140;
	CActor* actor = static_cast<CActor*>(in_cpSrc);
	if (actor->SplashAttack2(percent, pos, 0, 1, in_pData->data2, &msg, 1, 100, NULL) == 0)
	{
		// nothing in the line: the shot still hits the target
		in_pMsg->actionType = ACTION_SPLASH;
		in_pMsg->msgtype = 0;
		in_pMsg->par1 = 0;
		actor->SkillAttack(in_pMsg, in_pData->data1, 100, false);
	}
	actor->BeginSkillPostDelay(SKID_SN_SHARPSHOOTING, in_pData->data5);
	return -1;
}

// OFFSET: 0x0047682B
// FUNCTION: fn_03427
int CCharSkill::UseSkill_ASC_BREAKER(CCharacter* in_cpSrc, CCharacter* in_cpTarget, MSG_TYPE4_FIVEDWORD* in_pData,
	SKILLATTACK_MSG* in_pMsg)
{
	int percent = (in_pData->data5 + 6) * 50;
	int physical;
	int magic;
	if (in_cpSrc->GetType() == PC_TYPE)
	{
		CPC* pc = static_cast<CPC*>(in_cpSrc);
		physical = pc->GetNormalAttackPower(in_cpTarget, 2, 1, SKID_ASC_BREAKER, in_pMsg->skLevel,
			g_skillTypeInfoMgr.GetProperty(SKID_ASC_BREAKER), true) * percent / 100;
		magic = pc->GetMagicAttackModifiedPower(in_cpTarget, 100, 100, SKID_ASC_BREAKER, 0) * percent / 100;
	}
	else
	{
		CNPC* npc = static_cast<CNPC*>(in_cpSrc);
		physical = npc->GetAttackPoint(in_cpTarget, SKID_ASC_BREAKER, 0, true) * percent / 100;
		magic = npc->GetMagicAttackModifiedPower(in_cpTarget, 100, 100, SKID_ASC_BREAKER, 0) * percent / 100;
	}
	CActor* actor = static_cast<CActor*>(in_cpSrc);
	int def = actor->GetModifiedTargetTotalDEF(in_cpTarget);
	int mdef = actor->GetModifiedTargetTotalMDEF(in_cpTarget);
	in_pMsg->par1 = magic - def + physical - mdef;
	in_pMsg->par1 = in_pMsg->par1 < 0 ? 1 : in_pMsg->par1;
	in_pMsg->msgtype = 1;
	actor->SkillAttack(in_pMsg, 100, 100, false);
	actor->BeginSkillPostDelay(SKID_ASC_BREAKER, in_pData->data5);
	return -1;
}

// Ganbantein clears every ground skill in a square around the cell; it costs a Blue and a Yellow Gemstone.
// OFFSET: 0x00476EDD
// FUNCTION: fn_03435
int CCharSkill::UseSkill_HW_GANBANTEIN(CCharacter* in_cpSrc, MSG_TYPE5_SIXDWORD* in_pData)
{
	CActor* actor = static_cast<CActor*>(in_cpSrc);
	if (!actor->IsExistItem(717, 1, false) || !actor->IsExistItem(715, 1, false))
		return 10;
	if (!actor->ConsumeItemByUseSkill(717, 1, false) || !actor->ConsumeItemByUseSkill(715, 1, false))
		return 10;
	if (GetServerRandom(0, 20000) % 100 < 20)
		return 10;
	int range = (in_cpSrc->GetType() != PC_TYPE) ? 4 : 1;
	for (int i = -range; i <= range; ++i)
	{
		for (int j = -range; j <= range; ++j)
		{
			std::vector<CSkill*> skillList;
			CMapRes* mapRes = in_cpSrc->m_mapRes;
			CCharacterMgr::GetObj()->GetSkillList(in_pData->data1 + i, in_pData->data2 + j, skillList, in_cpSrc,
				mapRes);
			for (std::vector<CSkill*>::iterator it = skillList.begin(); it != skillList.end(); ++it)
				CCharacterMgr::GetObj()->SendMsg(NULL, *it, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
		}
	}
	actor->ReduceSPByUseSkill(in_pData->data5);
	actor->BeginSkillPostDelay(SKID_HW_GANBANTEIN, in_pData->data6);
	return -1;
}

// Land Protector lays a square of 7, 9 or 11 cells; the gemstones go only if a cell was made.
// OFFSET: 0x00477C62
// FUNCTION: fn_03451
int CCharSkill::UseSkill_SA_LANDPROTECTOR(CCharacter* in_cpSrc, MSG_TYPE5_SIXDWORD* in_pData)
{
	CActor* actor = static_cast<CActor*>(in_cpSrc);
	if (!actor->IsExistItem(715, 1, true) || !actor->IsExistItem(717, 1, true))
		return 10;
	actor->ReduceSPByUseSkill(in_pData->data5);
	in_cpSrc->ResetEffective(EFST_GROUNDMAGIC, 0);
	CCharacterMgr::GetObj()->SendMsg(NULL, in_cpSrc, CM_DEL_SPECIALZONELIST, 0, 0, 0, MSGpar::CVar());
	unsigned long AID = in_cpSrc->GetAccountID();
	int size = ((int)in_pData->data6 == 5) ? 11 : (((int)in_pData->data6 >= 3) ? 9 : 7);
	const int half = size / 2;
	const int start = -half;
	int created = 0;
	int xPos = in_pData->data1;
	int yPos = in_pData->data2;
	unsigned int groupID = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	for (int i = start; i <= half; ++i)
	{
		for (int j = start; j <= half; ++j)
		{
			if (CCharacterMgr::GetObj()->CreateSkill2(groupID, xPos + i, yPos + j,
					in_cpSrc->GetMapRes(), 0x9d, AID, timeGetTime() + in_pData->data4, (unsigned short)in_pData->data6,
					SKID_SA_LANDPROTECTOR, 1, 0, 0, -1) != NULL)
				++created;
		}
	}
	if (created != 0)
	{
		actor->ConsumeItemByUseSkill(715, 1, true);
		actor->ConsumeItemByUseSkill(717, 1, true);
	}
	return -1;
}

// A ground skill from the skill table: a block of cells sized by the splash info (type 1 square, type 2 x by y),
// each lasting the table's time for the level.
// OFFSET: 0x00476D0A
// FUNCTION: fn_03433
int CCharSkill::UseSkill_GROUND_SKILLTYPEINFO2(CCharacter* in_cpSrc, int in_SKID, int in_SKLevel, int in_X, int in_Y,
	int in_JobID)
{
	CSkillTypeInfo2* info = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)in_SKID);
	// the splash info starts with its shape byte
	if (info == NULL)
		return 10;
	const STRUCT_SK_SPLASH* splash = (const STRUCT_SK_SPLASH*)info->GetInfo(0x2716);
	if (splash == NULL)
		return 10;
	int rangeX = 0;
	int rangeY = 0;
	if (splash->shape == 1)
	{
		rangeY = info->GetSplashRange(in_SKLevel);
		rangeX = rangeY;
	}
	else if (splash->shape == 2)
		info->GetSplashRange(in_SKLevel, rangeX, rangeY);
	STRUCT_SK_INTVALUE* time = (STRUCT_SK_INTVALUE*)info->GetInfo(0x271a);
	if (time == NULL)
		return 10;
	unsigned int groupID = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	for (int i = -rangeX; i <= rangeX; ++i)
	{
		for (int j = -rangeY; j <= rangeY; ++j)
		{
			CCharacterMgr::GetObj()->CreateSkill2(groupID, in_X + i, in_Y + j, in_cpSrc->GetMapRes(), in_JobID,
				in_cpSrc->GetAccountID(), timeGetTime() + (time)->value.GetValue(in_SKLevel - 1) * 1000,
				(unsigned short)in_SKLevel, in_SKID, 1, 0, 0, -1);
		}
	}
	return -1;
}

// OFFSET: 0x0047754B
// FUNCTION: fn_03445
int CCharSkill::UseSkill_PF_SPIDERWEB(CCharacter* in_cpSrc, CCharacter* in_cpTarget, MSG_TYPE5_SIXDWORD* in_pData)
{
	if (in_cpTarget == NULL)
		return 10;
	if (!in_cpTarget->IsTarget(in_cpSrc, 0))
		return 11;
	CActor* actor = static_cast<CActor*>(in_cpSrc);
	if (!actor->ConsumeItemByUseSkill(0x401, 1, true))  // a Cobweb
		return 10;
	actor->ReduceSPByUseSkill(in_pData->data5);
	int x;
	int y;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, x);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, y);
	if (CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), x, y,
			in_cpSrc->GetMapRes(), 0xb7, in_cpSrc->GetAccountID(), timeGetTime() + 8000, (unsigned short)in_pData->data6,
			SKID_PF_SPIDERWEB, 1, 0, 0, -1) != NULL)
		CCharacterMgr::GetObj()->SendMsg(NULL, in_cpSrc, CM_UPDATE_SKILL_LIMIT_CNT, 405, 1, 0, MSGpar::CVar());
	return -1;
}

// Shows an action to everyone around in_cpCharacter. The base build has it in CharSkill.obj; its callers pass
// count 1 and left damage 0.
// OFFSET: 0x00476092
// FUNCTION: fn_03421
void SendPacket_ZC_NOTIFY_ACT(CCharacter* in_cpCharacter, unsigned long in_Src, unsigned long in_Dst,
	unsigned long in_Tick, int in_A, int in_B, int in_C, short in_D, unsigned char in_E, int in_F)
{
	PACKET_ZC_NOTIFY_ACT2 packet;
	packet.PacketType = HEADER_ZC_NOTIFY_ACT2;
	packet.GID = in_Src;
	packet.targetGID = in_Dst;
	packet.action = in_E;
	packet.damage = in_C;
	packet.leftDamage = in_F;
	packet.count = in_D;
	packet.attackMT = in_A;
	packet.attackedMT = in_B;
	packet.startTime = in_Tick;
	CCharacterMgr::GetObj()->SendMsg(NULL, in_cpCharacter, CM_SEND_DAMAGEPACKET, sizeof(packet), (int)&packet, 0,
		MSGpar::CVar());
}

// Evil Land heals the undead and demons (race 1 and 6) standing in it and hurts the angels (race 7).
// OFFSET: 0x004764A0
// FUNCTION: fn_03425
int CCharSkill::TouchedSkill_NPC_EVILLAND(CCharacter* in_cpSrc, CCharacter* in_cpTarget, MSG_TYPE4_FIVEDWORD* in_pData)
{
	static CSkillTypeInfo2* tempInfo = static_cast<CSkillTypeInfo2*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_EVILLAND));
	if (tempInfo == NULL)
		return 10;
	int race;
	in_cpTarget->GetParameterValue(VAR_RACE, race);
	if (race == RACETYPE_UNDEAD || race == RACETYPE_DEVIL)
	{
		int hp;
		int maxHp;
		in_cpTarget->GetParameterValue(VAR_HP, hp);
		in_cpTarget->GetParameterValue(VAR_MAXHP, maxHp);
		if (hp < maxHp && !in_cpTarget->GetEffective(EFST_BERSERK, 0))
		{
			__int64 heal = tempInfo->GetATKPercent(in_pData->data2);
			in_cpTarget->GetModifiedHealAmount(heal);
			CCharacterMgr::GetObj()->SendMsg(NULL, in_cpTarget, CM_HEAL_HP, heal, 0, 0, MSGpar::CVar());
			BroadcastSkillEffect(in_cpSrc, SKID_AL_HEAL, in_cpTarget->GetAccountID(), in_pData->data1, (AEGIS_USESKILL_LEVEL)heal, true);
		}
	}
	else if (in_cpSrc != in_cpTarget && in_cpTarget->IsTarget(in_cpSrc, 0) && in_cpTarget->GetType() == PC_TYPE)  // any player, whatever the race
	{
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_NPC_EVILLAND;
		msg.srcAID = in_pData->data1;
		msg.targetAID = in_cpTarget->GetAccountID();
		msg.m_HitCount = 1;
		msg.actionType = ACTION_SKILL;
		msg.m_SKLevel = (short)in_pData->data2;
		msg.skLevel = (short)in_pData->data2;
		msg.par1 = tempInfo->GetATKPercent(msg.m_SKLevel);
		const int damage = (int)msg.par1;
		int attackMT = 0;
		int attackedMT = 0;
		in_cpTarget->GetParameterValue(VAR_ATTACKMT, attackMT);
		in_cpTarget->GetParameterValue(VAR_ATTACKEDMT, attackedMT);
		SendPacket_ZC_NOTIFY_ACT(in_cpSrc, in_cpTarget->GetAccountID(), in_cpTarget->GetAccountID(), timeGetTime(),
			attackMT, attackedMT, damage, 1, 0, 0);
		if (damage > 0)
		{
			COMMAND_QUEUE command;
			command.commandID = ATTACKED_IN;
			command.executionTime = timeGetTime() + attackMT;
			command.sender = in_cpSrc->GetAccountID();
			command.par1 = damage;
			command.par2 = 1;
			in_cpTarget->InsertCommand(&command);
			PostApplySkill(in_cpSrc, in_cpTarget, &msg, 0);
		}
	}
	CCharacterMgr::GetObj()->SendMsg(in_cpSrc, in_cpTarget, CM_SETINVINCIBLE, 1000, 670, 0, MSGpar::CVar());
	return -1;
}

// Earthquake ground: in_cpSrc is the caster, in_cpTarget the one who stepped in; the damage splits over the area.
// OFFSET: 0x004761A6
// FUNCTION: fn_03423
int CCharSkill::TouchedSkill_NPC_EARTHQUAKE(CCharacter* in_cpSrc, CCharacter* in_cpTarget, MSG_TYPE4_FIVEDWORD* in_pData 
	)
{
	static CSkillTypeInfo2* tempInfo = static_cast<CSkillTypeInfo2*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_EARTHQUAKE));
	if (tempInfo == NULL)
		return 10;
	int hitPercent = tempInfo->GetHitPercent(in_pData->data2);
	int range = tempInfo->GetSplashRange(in_pData->data2);
	int x = in_pData->data4;
	int y = in_pData->data5;
	CActor* actor = static_cast<CActor*>(in_cpSrc);
	int count = actor->GetCountInArea(x, y, range, 0, 0, 1);
	int atkPercent = tempInfo->GetATKPercent(in_pData->data2);
	int power;
	if (in_cpSrc->GetType() == PC_TYPE)
		power = static_cast<CPC*>(in_cpSrc)->GetNormalAttackPower(in_cpTarget, 4, 0, 0, 0, 0);
	else
		power = static_cast<CNPC*>(in_cpSrc)->GetAttackPoint(in_cpTarget, 653, 0);
	if (count < 1)
		count = 1;
	int damage = power * atkPercent / 100 / count;
	MSG_TYPE2_THREEDWORD msg;
	msg.data1 = 653;
	msg.data2 = in_pData->data2;
	msg.data3 = damage;
	actor->SplashAttack(damage, (short)x, (short)y, 0, range, range, in_cpSrc->GetAccountID(), &msg, hitPercent, 1);
	return -1;
}

// 0x476313: a player who casts it gives the number of targets; CPC::SplashAttack makes the damage from it
// OFFSET: 0x00476313
// FUNCTION: fn_03424
int CCharSkill::TouchedSkill_NPC_EARTHQUAKE_K(CCharacter* in_cpSrc, CCharacter* in_cpTarget, MSG_TYPE4_FIVEDWORD* in_pData)
{
	// GLOBAL: gl_03903
	static CSkillTypeInfo2* const info = static_cast<CSkillTypeInfo2*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_EARTHQUAKE_K));
	if (info == NULL)
		return 10;
	struct
	{
		int x;
		int y;
		__int64 level;
		int range;
		int hitPercent;
	} splash;
	splash.hitPercent = info->GetHitPercent(in_pData->data2);
	splash.range = info->GetSplashRange(in_pData->data2);
	splash.x = in_pData->data4;
	splash.y = in_pData->data5;
	CActor* const actor = static_cast<CActor*>(in_cpSrc);
	int count = actor->GetCountInArea(splash.x, splash.y, splash.range, 0, 0, 1);
	int damage = 0;
	splash.level = in_pData->data2;
	if (in_cpSrc->GetType() == PC_TYPE)
	{
		count = count < 1 ? 1 : count;
	}
	else
	{
		const int attack = static_cast<CNPC*>(in_cpSrc)->GetAttackPoint(in_cpTarget, SKID_NPC_EARTHQUAKE_K, 0);
		damage = info->GetATKPercent(in_pData->data2) * attack;
		if (count < 1)
			count = 1;
		damage = (int)(damage / 100.0 / count);
		count = damage;
	}
	{
		MSG_TYPE2_THREEDWORD msg(SKID_NPC_EARTHQUAKE_K, (int)splash.level, count);
		actor->SplashAttack(damage, (short)splash.x, (short)splash.y, 0, splash.range, splash.range, in_cpSrc->GetAccountID(), &msg, splash.hitPercent, 1);
	}
	return -1;
}

// The web holds whoever steps on it: in_cpTarget is the one touched, in_cpSrc the web's owner side.
// OFFSET: 0x00476742
// FUNCTION: fn_03426
int CCharSkill::TouchedSkill_PF_SPIDERWEB(CCharacter* in_cpSrc, CCharacter* in_cpTarget, MSG_TYPE4_FIVEDWORD* in_pData
	)
{
	if (!in_cpTarget->IsTarget(in_cpSrc, 0))
		return 10;
	if (in_cpTarget->GetEffective(EFST_SPIDERWEB, 0))
		return 10;
	int x;
	int y;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, x);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, y);
	CCharacterMgr::GetObj()->SendMsg(NULL, in_cpTarget, CM_MOVE_STOP, x, y, 0, MSGpar::CVar());
	int time = 8000;
	if (in_cpSrc->m_mapRes != NULL && in_cpSrc->IsItPossible(0))
		time = 4000;
	if (in_cpSrc->IsActor())
		static_cast<CActor*>(in_cpSrc)->InsertAddEffectTarget(EFST_SPIDERWEB, in_cpTarget->GetAccountID());
	CCharacterMgr::GetObj()->SendMsg(NULL, in_cpTarget, CM_SETEFFECTIVE, 0x81, time, in_pData->data1, MSGpar::CVar());
	CCharacterMgr::GetObj()->SendMsg(NULL, (unsigned long)in_pData->data1, CM_SKILL_EXPIRETIME, time, 0, 0, MSGpar::CVar());
	return -1;
}

