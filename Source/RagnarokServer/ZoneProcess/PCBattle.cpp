// CPCBattle (PCBattle.obj): a player's battle state. Decompiled from the base build (tw20130424, its PDB names and
// types), starting from the 2002-2005 draft (references/zone-2005-decomp) where it still fits; battle40, #215.
#include "AegisChanges.h"
#include "GameNames.h"
#include "PC.h"
#include "TestTrace.h"
#include "ThreadText.h"
#include "ActorFormula_CommonSupport.h"
#include "CharacterMgr.h"
#include "PartyBookingPacket.h"
#include "ZoneEnums.h"
#include "SkillID.h"
#include "SKILLATTACK_MSG.h"
#include "MSG_TYPE.h"
#include "GVar.h"
#include "NpcHomun.h"
#undef GetJob  // winspool.h (through windows.h) would rename CNpcMercenary::GetJob to GetJobA
#include "NPCMercenaryV2.h"
#include <math.h>
#include "CharSkill.h"
#include "SkillTypeInfoMgr.h"
#include "ZoneSkillGroupUniqueIDGenerator.h"
#include "MonParameterMgr.h"
#include "MapRes.h"
#include "ZoneProcessStuff.h"
#include "EFFECTIVE_INFO.h"
#include "NPC.h"
#include "EStateTypeInfoUpperExtended_Kagerou_Oboro.h"
#include "Skill.h"
#include "PACKET_ZC_STARSKILL.h"
#include "PACKET_ZC_MONSTER_INFO.h"
#include "ZoneScript.h"
#include "ITP.h"
#include "ITPMgr.h"
#include "NpcPet.h"
#include "Skills/SK_AB_ORATIO.h"
#include "Skills/SK_ALL_ODINS_POWER.h"
#include "SectionMgr.h"
#include "NpcMob.h"
#include "MAPMOVE_MSG.h"
#include <string.h>
#include "Skills/SK_ALL_MAPMOVE.h"
#include "SkillTypeInfo.h"
#include "ExpParameter.h"
#include "PosInfo.h"
#include <vector>
#include "CRACE_INFO.h"
#include "EStateTypeInfoMgr.h"
#include "EStateTypeInfo3rd2_blreo.h"
#include "PACKET_NZ_NEWNPC.h"
#include "Skills/SK_NC_FAW.h"
#include "MercenaryLog.h"
#include "MercenarySkillMgr.h"
#include "NCriticalErrorLog.h"
#include "AsyncDBWork/NAsyncDBMgr.h"
#include "AsyncDBWork/MercenaryCreateADBWork.h"
#include "AsyncDBWork/MercenaryDeleteADBWork.h"
#include "IVItItem.h"
#include "ItemServer/specialitemmgr.h"
#include <algorithm>
#include <vector>
#include "CEnumConditionStateMgr.h"

void TraceN(const char* str, ...);
  // shared/shared.cpp (ICF-folded with CGuildMgr::Init in the base build)

// Skill-info pointers this unit defines and assigns (globals in the base build).

#define g_characterMgr (*CCharacterMgr::GetObj())
#define g_characterMgr (*CCharacterMgr::GetObj())
#define g_characterMgr (*CCharacterMgr::GetObj())
#define g_characterMgr (*CCharacterMgr::GetObj())
#pragma pack(push, 1)
struct PACKET_ZC_WARPLIST
{
	short PacketType;
	unsigned short SKID;
	char mapName[4][16];
};
#pragma pack(pop)


// INLINED
__forceinline int GetPlusPower(int in_TargetProperty, int in_Property)
{
	if (g_zoneScript.m_attackPlusPowerInfo == NULL)
		return 0;
	return g_zoneScript.m_attackPlusPowerInfo->GetAttackPlusPowerByProperty(in_TargetProperty, in_Property);
}

// OFFSET: 0x004DB585
// FUNCTION: fn_05101
CPCBattle::CPCBattle()
{
}

// FOLDED: fn_01508
CPCBattle::REDUCE_SPCOST_PERCENT::~REDUCE_SPCOST_PERCENT()
{
	m_List.clear();
}

// OFFSET: 0x004DF19F
// FUNCTION: fn_05158
void CPCBattle::Init()
{
	m_pc = NULL;
	Reset();
}

// OFFSET: 0x004E5690
// FUNCTION: fn_05207
void CPCBattle::Reset()
{
	m_myHomunID = 0;
	m_mercenaryID = 0;
	SetHomunDBInfo(NULL);
	SetMerceDBInfo(NULL);
	m_Homun.Reset();
	m_enemyAID = 0;
	m_DoubleCastingSKID = 0;
	m_isReflectedMAGIC = 0;
	m_faith = 0;
	m_summonCount[0] = 0;
	m_summonCount[1] = 0;
	m_summonCount[2] = 0;
	memset(&m_optionInfo, 0, sizeof(m_optionInfo));
	m_ATKPercentList.clear();
	m_DEFPercentList.clear();
	m_MATKPercentList.clear();
	m_MDEFPercentList.clear();
	m_pushSkillList.clear();
	m_healPercent_ITEM.clear();
	m_skillCastTimePercent.clear();
	m_HPhealRegularlyAmountInfo.clear();
	m_SPhealRegularlyAmountInfo.clear();
	m_HPhealRegularlyPercentInfo.clear();
	m_SPhealRegularlyPercentInfo.clear();

	for (int i = 0; i < 2; ++i)
	{
		m_damagePercent_SKID[i].clear();
		m_damagePercent_MON[i].clear();
		m_magicDamagePercent_MON[i].clear();
		m_damageTM_PROP[i].clear();
		m_AutoSpell[i].clear();
		m_AutoSpell_MLEATKED[i].clear();
		m_AutoSpell_MAGATKED[i].clear();
		m_AutoSpell_MLEATK[i].clear();
		m_AutoSpell_RANGEATK[i].clear();
		m_AutoSpell_MLEATKED_Short[i].clear();
		m_AutoSpell_MLEATKED_Long[i].clear();
		m_badState_MLEAttacked[i].clear();
		m_badState_MLEATK[i].clear();
		m_badState_ArrowATK[i].clear();
		m_badState_MATK[i].clear();
		m_badState_MAttacked[i].clear();
	}

	for (int race = 0; race < CRACE_INFO::RACE_COUNT; ++race)
		m_dropItemOfRace_KILL[race].clear();

	m_Mercenary.Clear();

	for (std::map<unsigned char, std::list<AUTO_ACT_ITEMINFO> >::iterator iter = m_autoActItemInfo.begin(); iter != m_autoActItemInfo.end(); ++iter)
		iter->second.clear();
	m_autoActItemInfo.clear();
	m_autoActItemScriptList.clear();
	m_targetAttackedBuff.clear();

	for (std::map<unsigned long, std::list<SKILL_AUTOSPELL> >::iterator iter = m_skillAutoSpellInfo.begin(); iter != m_skillAutoSpellInfo.end(); ++iter)
		iter->second.clear();
	m_skillAutoSpellInfo.clear();

	for (std::map<unsigned long, std::list<SKILL_ACTIVE> >::iterator iter = m_skillActiveInfo.skillActiveList.begin(); iter != m_skillActiveInfo.skillActiveList.end(); ++iter)
		iter->second.clear();
	m_skillActiveInfo.skillActiveList.clear();
	m_skillActiveInfo.skillDeactiveList.clear();
	m_skillActiveInfo.lastActivatedSkill = 0;
	m_skillActiveInfo.lastDeactivatedSkill = 0;

	for (std::map<unsigned long, std::list<SKILL_HANDICAP> >::iterator iter = m_skillHandicapInfo.begin(); iter != m_skillHandicapInfo.end(); ++iter)
		iter->second.clear();
	m_skillHandicapInfo.clear();
	m_autoSpellMagicList.clear();
	m_dropItemOfMonster_KILL.clear();

	for (std::map<unsigned short, std::map<unsigned short, unionSkillStdOption> >::iterator iter = m_SkillSTD.begin(); iter != m_SkillSTD.end(); ++iter)
		iter->second.clear();
	m_SkillSTD.clear();

	ResetBadState_EFSTATK();
	m_AttackInfoForRace.m_RaceAtkInfo.clear();
	m_reduceSPcostPercent.clear();
}

// OFFSET: 0x004DE1E4
// FUNCTION: fn_05129
void CPCBattle::CheckStateChange()
{
	unsigned long curTime = timeGetTime();

	for (std::map<int, AMOUNT_INFO>::iterator iter = m_ATKPercentList.begin(); iter != m_ATKPercentList.end(); )
	{
		if (iter->second.time == 0)
		{
			iter = m_ATKPercentList.erase(iter);
			continue;
		}
		if (iter->second.time != 9999 && curTime > iter->second.time)
			ResetATKPercentInfo(iter->first);
		++iter;
	}

	for (std::map<int, AMOUNT_INFO>::iterator iter = m_DEFPercentList.begin(); iter != m_DEFPercentList.end(); )
	{
		if (iter->second.time == 0)
		{
			iter = m_DEFPercentList.erase(iter);
			continue;
		}
		if (iter->second.time != 9999 && curTime > iter->second.time)
			ResetDEFPercentInfo(iter->first);
		++iter;
	}

	for (std::map<int, AMOUNT_INFO>::iterator iter = m_MATKPercentList.begin(); iter != m_MATKPercentList.end(); )
	{
		if (iter->second.time == 0)
		{
			iter = m_MATKPercentList.erase(iter);
			continue;
		}
		if (iter->second.time != 9999 && curTime > iter->second.time)
			ResetMATKPercentInfo(iter->first);
		++iter;
	}

	for (std::map<int, AMOUNT_INFO>::iterator iter = m_MDEFPercentList.begin(); iter != m_MDEFPercentList.end(); )
	{
		if (iter->second.time == 0)
		{
			iter = m_MDEFPercentList.erase(iter);
			continue;
		}
		if (iter->second.time != 9999 && curTime > iter->second.time)
			ResetMDEFPercentInfo(iter->first);
		++iter;
	}

	for (std::map<BATTLEITEMKEY, PropTM_Info>::iterator iter = m_damageTM_PROP[0].begin(); iter != m_damageTM_PROP[0].end(); )
	{
		PropTM_Info& info = iter->second;
		if (curTime >= info.time)
		{
			for (std::map<unsigned short, short>::iterator prop = info.propAmount.begin(); prop != info.propAmount.end(); ++prop)
				m_pc->m_resistByProperty.Set(prop->first, -(prop->second));
			info.propAmount.clear();
			iter = m_damageTM_PROP[0].erase(iter);
		}
		else
		{
			++iter;
		}
	}

	ProcessAutoActItemScript();
	ProcessSkillActivate();
}

// OFFSET: 0x004DDE58
// FUNCTION: fn_05123
void CPCBattle::CheckConsumedArrow(int in_ITID)
{
	if (in_ITID != 0 && m_pc->m_pcitemInventoryMgr.GetEquipedArrow() == NULL)
		g_specialItmMgr.SendMsg(in_ITID, 4, m_pc->GetAccountID(), 0);
}

namespace
{
// OFFSET: 0x004DE8C3
// FUNCTION: fn_05144
std::vector<int> GetKUNAITbl()
{
	std::vector<int> tbl;
	tbl.push_back(13255);
	tbl.push_back(13256);
	tbl.push_back(13257);
	tbl.push_back(13258);
	tbl.push_back(13259);
	tbl.push_back(13292);
	tbl.push_back(13293);
	tbl.push_back(1220000);  // 0x4de995
	return tbl;
}

// OFFSET: 0x004DEF6F
// FUNCTION: fn_05153
std::vector<int> GetSYURIKENTbl()
{
	std::vector<int> tbl;
	tbl.push_back(13250);
	tbl.push_back(13251);
	tbl.push_back(13252);
	tbl.push_back(13253);
	tbl.push_back(13254);
	tbl.push_back(13291);
	tbl.push_back(13295);
	tbl.push_back(1220000);  // 0x4df019
	return tbl;
}

// OFFSET: 0x004DF364
// FUNCTION: fn_05165
bool IsSYURIKEN(int in_ITID)
{
	static std::vector<int> tbl = GetSYURIKENTbl();
	return tbl.end() != std::find(tbl.begin(), tbl.end(), in_ITID);
}
}


// OFFSET: 0x004DF2D7
// FUNCTION: fn_05164
bool IsKUNAI(int in_ITID)
{
	static std::vector<int> tbl = GetKUNAITbl();
	return tbl.end() != std::find(tbl.begin(), tbl.end(), in_ITID);
}

// OFFSET: 0x004DBB2E
// FUNCTION: fn_05111
void CPCBattle::ActSkillToChar_ATK(int SKID, int targetAID, int par)
{
	MSG_TYPE4_FIVEDWORD* data = (MSG_TYPE4_FIVEDWORD*)par;
	if (m_pc->GetMapRes() == NULL)
		return;

	CCharacter* target = CCharacterMgr::GetObj()->FastFindCharacter(targetAID);
	if (target == NULL)
	{
		m_pc->SkillUseAck(SKID, 0, false, USESKILL_FAIL);
		return;
	}

	int targetType = target->GetType();
	if (!target->IsTarget(m_pc, 0))
		return;

	unsigned short arrowCount = 0;
	IVItItem* arrow = m_pc->m_pcitemInventoryMgr.GetEquipedArrow();
	switch (SKID)
	{
	case SKID_GS_TRIPLEACTION:
		if (arrow == NULL || m_pc->m_pcSkill.GetNumOfSpirits() < 1)
			goto ARROW_FAIL;
		arrowCount = 1;
		m_pc->m_pcSkill.MinusSpirits(1);
		break;
	case SKID_GS_BULLSEYE:
		if (arrow == NULL || m_pc->m_pcSkill.GetNumOfSpirits() < 1)
			goto ARROW_FAIL;
		arrowCount = 1;
		m_pc->m_pcSkill.MinusSpirits(1);
		break;
	case SKID_AC_DOUBLE:
	case SKID_AC_SHOWER:
	case SKID_AC_CHARGEARROW:
	case SKID_HT_POWER:
		if (arrow == NULL)
			goto ARROW_FAIL;
		arrowCount = 1;
		break;
	case SKID_GS_TRACKING:
	case SKID_GS_PIERCINGSHOT:
	case SKID_GS_DUST:
		arrowCount = 1;
		break;
	case SKID_GS_RAPIDSHOWER:
		arrowCount = 5;
		break;
	case SKID_NJ_KUNAI:
		if (arrow == NULL || !IsKUNAI(arrow->GetID()))
			goto ARROW_FAIL;
		arrowCount = 1;
		break;
	case SKID_NJ_SYURIKEN:
		if (arrow == NULL || !IsSYURIKEN(arrow->GetID()))
			goto ARROW_FAIL;
		arrowCount = 1;
		break;
	case SKID_NJ_KOUENKA:
		data->data1 += ((m_pc->m_pcSkill.GetSpiritsType() == 3) ? (int)m_pc->m_pcSkill.m_charmsTime.size() : 0) * 20;
		break;
	case SKID_AS_VENOMKNIFE:
		if (arrow != NULL && arrow->GetID() == 1771)
		{
			arrowCount = 1;
			break;
		}
ARROW_FAIL:
		m_pc->SkillUseAck(SKID, 0, false, USESKILL_FAIL);
		return;
	}

	CPC* pc = m_pc;
	const short& consumeCount = arrowCount;
	CMapRes* mapRes = pc->m_mapRes;
	PosInfo pos;
	target->GetParameterValue(VAR_CURXPOS, pos.x);
	target->GetParameterValue(VAR_CURYPOS, pos.y);

	if (SKID == SKID_AL_HOLYLIGHT)
	{
		if (m_pc->GetEffective(EFST_SOULLINK, 0) == 8)
			m_pc->UpdateParameterValue(VAR_SP, data->data4 * -5);
		else
			m_pc->UpdateParameterValue(VAR_SP, -data->data4);
	}
	else if (SKID >= SKID_SL_STIN && SKID <= SKID_SL_SMA)
	{
		int kainaLevel = m_pc->m_pcSkill.GetSkillLevel(SKID_SL_KAINA, 0);
		int clevel;
		m_pc->GetParameterValue(VAR_CLEVEL, clevel);
		if (clevel >= 90)
		{
			const float percent = (100 - kainaLevel * 7) / 100.0f;
			m_pc->UpdateParameterValue(VAR_SP, (__int64)-(data->data4 * percent));
		}
		else if (clevel >= 80)
		{
			const float percent = (100 - kainaLevel * 5) / 100.0f;
			m_pc->UpdateParameterValue(VAR_SP, (__int64)-(data->data4 * percent));
		}
		else if (clevel >= 70)
		{
			const float percent = (100 - kainaLevel * 3) / 100.0f;
			m_pc->UpdateParameterValue(VAR_SP, (__int64)-(data->data4 * percent));
		}
		else
			m_pc->UpdateParameterValue(VAR_SP, -data->data4);
	}
	else
	{
		m_pc->UpdateParameterValue(VAR_SP, -data->data4);
	}

	int result = 0;
	SKILLATTACK_MSG msg;
	msg.SKID = (unsigned short)SKID;
	msg.targetAID = targetAID;
	msg.m_HitCount = (short)data->data3;
	const short skLevel = (short)data->data5;
	msg.m_SKLevel = skLevel;
	msg.skLevel = skLevel;
	msg.actionType = ACTION_SKILL;
	msg.m_Cell1 = (short)m_pc->m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)m_pc->m_pathInfo.m_moveInfo.yPos;
	bool isPostDelay = true;

	switch (SKID)
	{
	case SKID_MG_NAPALMBEAT:
	{
		int damage = m_pc->GetMagicAttackModifiedPower(target, 100, 100, SKID_MG_NAPALMBEAT, GetMagicATKPower(target, true) * data->data1 / 100);
		damage = CActorFormula_CommonSupport::ApplySkillDamagePercent(m_pc, target, SKID_MG_NAPALMBEAT, damage);
		int count = (m_pc->GetCountInArea(pos.x, pos.y, 1, 0, 0, 1) > 1) ? m_pc->GetCountInArea(pos.x, pos.y, 1, 0, 0, 1) : 1;
		MSG_TYPE2_THREEDWORD splashInfo(msg.SKID, msg.m_SKLevel, 0);
		if (m_pc->SplashAttack(damage / count, pos.x, pos.y, 0, 1, 1, pc->m_characterInfo.accountID, &splashInfo, 0, 1))
			result = 1;
		break;
	}
	case SKID_SM_BASH:
		result = SK_SM_Bash(data, &msg, target);
		break;
	case SKID_MG_FIREBALL:
	{
		int percent = data->data1 + ((m_pc->GetEffective(EFST_FIRE_INSIGNIA, 0) == 3) ? 25 : 0);
		result = m_pc->SkillAttack(&msg, percent, 100, false);
		MSG_TYPE2_THREEDWORD splashInfo(msg.SKID, msg.m_SKLevel, 0);
		if (m_pc->SplashAttack(percent, pos.x, pos.y, 0, 2, 1, targetAID, &splashInfo, data->data2, 1))
			result = 1;
		if (result != 0 && target->GetType() == PC_TYPE && BODYSTATE_STONECURSE == ((CPC*)target)->GetBodyState())
			UpdateAchievement((CPC*)target, ACHEVENT_SKILL_ATTACK_CHECK_STATE, 1, 1, SKID_MG_FIREBALL);
		break;
	}
	case SKID_MG_COLDBOLT:
	{
		const int percent = (m_pc->GetEffective(EFST_WATER_INSIGNIA, 0) == 3) ? 125 : 100;
		result = m_pc->SkillAttack(&msg, percent, 100, false);
		break;
	}
	case SKID_MG_FIREBOLT:
	{
		const int percent = (m_pc->GetEffective(EFST_FIRE_INSIGNIA, 0) == 3) ? 125 : 100;
		result = m_pc->SkillAttack(&msg, percent, 100, false);
		break;
	}
	case SKID_MG_LIGHTNINGBOLT:
	{
		const int percent = (m_pc->GetEffective(EFST_WIND_INSIGNIA, 0) == 3) ? 125 : 100;
		result = m_pc->SkillAttack(&msg, percent, 100, false);
		break;
	}
	case SKID_MG_SOULSTRIKE:
		if (target->IsRightProperty(PROPERTY_UNDEAD))
			result = m_pc->SkillAttack(&msg, (msg.m_SKLevel + 20) * 5, 100, false);
		else
			result = m_pc->SkillAttack(&msg, 100, 100, false);
		break;
	case SKID_MG_FROSTDIVER:
	{
		int percent = (m_pc->GetEffective(EFST_WATER_INSIGNIA, 0) == 3) ? 125 : 100;
		percent += msg.m_SKLevel * 10;
		if (m_pc->SkillAttack(&msg, percent, 100, false))
		{
			result = 1;
			if (!m_pc->SetHandicapState(BODYSTATE_FREEZING, target, data->data1, m_pc->GetAttackMotionTime() + 100, data->data2, 1, 0))
				m_pc->SkillUseAck(SKID, 0, false, 0);
		}
		break;
	}
	case SKID_MC_MAMMONITE:
	{
		int money = (int)data->data2;
		const short trickLevel = m_pc->m_pcSkill.GetSkillLevel(SKID_BS_UNFAIRLYTRICK, 1);
		if (trickLevel >= 1)
			money -= g_skillTypeInfoMgr.SendMsg(NULL, SKID_BS_UNFAIRLYTRICK, SM_GETINFO_SKILL, trickLevel, 0, 0, MSGpar::CVar()) * money / 100;
		if (pc->m_characterInfo.money >= money)
		{
			m_pc->UpdateParameterValue(VAR_MONEY, -money);
			result = m_pc->SkillAttack(&msg, data->data1, 100, false);
		}
		else
		{
			m_pc->SkillUseAck(SKID, 0, false, USESKILL_FAIL_MONEY);
		}
		break;
	}
	case SKID_AC_DOUBLE:
		result = m_pc->SkillAttack(&msg, data->data1, data->data2, false);
		m_pc->SetEffective(EFST_SWOO, 2000, 1, 0, 0, 0);
		break;
	case SKID_TF_POISON:
		if (!m_pc->SetHandicapState(HEALTH_POISON, target, data->data1, m_pc->GetAttackMotionTime() + 10, 0, 0, 0))
			m_pc->SkillUseAck(SKID, 0, false, 0);
		result = m_pc->SkillAttack(&msg, 100, 100, false);
		break;
	case SKID_KN_PIERCE:
		msg.m_HitCount = target->GetScale() + 1;
		result = m_pc->SkillAttack(&msg, data->data1, data->data2, false);
		break;
	case SKID_AS_SONICBLOW:
	{
		int power = (int)data->data1;
		int percent = 100;
		int hp;
		int maxHP;
		target->GetParameterValue(VAR_HP, hp);
		target->GetParameterValue(VAR_MAXHP, maxHP);
		if (hp < maxHP / 2)
			power = (int)(power * 1.5f);
		int delay = 300;
		msg.m_Flag = 1;
		short accelLevel = m_pc->m_pcSkill.GetSkillLevel(SKID_AS_SONICACCEL, 0);
		if (accelLevel >= 1)
		{
			percent = g_skillTypeInfoMgr.SendMsg(NULL, SKID_AS_SONICACCEL, SM_GETINFO_SKILL, accelLevel, 0, 0, MSGpar::CVar()) + 100;
			power += g_skillTypeInfoMgr.SendMsg(NULL, SKID_AS_SONICACCEL, SM_GETINFO_SKILL1, accelLevel, 0, 0, MSGpar::CVar()) * power / 100;
		}
		if (m_pc->GetEffective(EFST_SOULLINK, 0) == 12)
		{
			if (m_pc->IsSiegeMode() || m_pc->IsBattleFieldMode())
			{
				power = (int)(power * 1.25f);
			}
			else
			{
				power <<= 1;
				data->data2 <<= 1;
				delay = 150;
			}
		}
		if (m_pc->SkillAttack(&msg, power, percent, false))
		{
			result = 1;
			m_pc->SetHandicapState(BODYSTATE_STUN, target, data->data2, 1000, 0, 0, 0);
			m_pc->SetEffective(EFST_POSTDELAY, delay, 1, 0, 0, 0);
		}
		break;
	}
	case SKID_PR_TURNUNDEAD:
	{
		int isBoss;
		target->GetParameterValue(VAR_CLASS, isBoss);
		if (target->IsRightProperty(PROPERTY_UNDEAD))
		{
			int hp;
			int maxHP;
			int damage;
			target->GetParameterValue(VAR_HP, hp);
			target->GetParameterValue(VAR_MAXHP, maxHP);
			target->GetParameterValue(VAR_HP, damage);
			const int matk = GetMagicATKPower(target, true);
			const __int64 bonus = m_pc->GetLukValue() + (__int64)pc->m_characterInfo.clevel + data->data2;
			int percent = (int)((1.0f - (float)hp / maxHP) * 200.0f + bonus + matk / 1000);
			if (isBoss != 1 && percent > GetServerRandom(0, 20000) % 1000)
			{
				msg.par1 = damage;
				msg.msgtype = 1;
			}
			result = m_pc->SkillAttack(&msg, data->data1, data->data2, false);
		}
		else
		{
			isPostDelay = false;
		}
		break;
	}
	case SKID_WZ_JUPITEL:
	{
		const int percent = (m_pc->GetEffective(EFST_WIND_INSIGNIA, 0) == 3) ? 125 : 100;
		if (m_pc->SkillAttack(&msg, percent, 100, false))
		{
			result = 1;
			m_pc->KnuckBack(target, (unsigned short)data->data2, 250, 1);
			if (target->GetType() == PC_TYPE && BODYSTATE_FREEZING == ((CPC*)target)->GetBodyState())
				UpdateAchievement((CPC*)target, ACHEVENT_SKILL_ATTACK_CHECK_STATE, 1, 2, SKID_WZ_JUPITEL);
		}
		break;
	}
	case SKID_WZ_WATERBALL:
	{
		int range = 0;
		int count = 0;
		if (skLevel >= 4)
			range = 2;
		else if (skLevel >= 2)
			range = 1;
		unsigned int groupID = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
		int ignoreWater = m_pc->GetInstantVar(CInstantVar::WZ_WATERBALL_IGNORE_WATER_CNT);
		for (int i = -range; i <= range; ++i)
		{
			for (int j = -range; j <= range; ++j)
			{
				if (ignoreWater > 0 || m_pc->IsUsableCellforWaterSkill(msg.m_Cell1 + j, msg.m_Cell2 + i))
				{
					CSkill* deluge = CCharacterMgr::GetObj()->GetSkill(SKID_SA_DELUGE, msg.m_Cell1 + j, msg.m_Cell2 + i, mapRes);
					if (deluge != NULL)
						CCharacterMgr::GetObj()->SendMsg(m_pc, (CCharacter*)deluge, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
					CSkill* suiton = CCharacterMgr::GetObj()->GetSkill(SKID_NJ_SUITON, msg.m_Cell1 + j, msg.m_Cell2 + i, mapRes);
					if (suiton != NULL)
						CCharacterMgr::GetObj()->SendMsg(m_pc, (CCharacter*)suiton, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
					++count;
					CCharacterMgr::GetObj()->CreateSkill2(groupID, msg.m_Cell1 + j, msg.m_Cell2 + i, mapRes, 134, pc->m_characterInfo.accountID,
						timeGetTime() + 10000, msg.m_SKLevel, SKID_WZ_WATERBALL, targetAID, count, 0, -1);
				}
			}
		}
		m_pc->SetInstantVar(CInstantVar::WZ_WATERBALL_IGNORE_WATER_CNT, ignoreWater - 1);
		break;
	}
	case SKID_WZ_EARTHSPIKE:
	{
		const int percent = (int)data->data1 + ((m_pc->GetEffective(EFST_EARTH_INSIGNIA, 0) == 3) ? 25 : 0);
		result = m_pc->SkillAttack(&msg, percent, data->data2, false);
		break;
	}
	case SKID_HT_BLITZBEAT:
	{
		int crowLevel = m_pc->OnMsg(NULL, NULL, CM_GET_SKILLLEVEL, SKID_HT_STEELCROW, 0, 0, MSGpar::CVar());
		int plusPower = g_skillTypeInfoMgr.SendMsg(m_pc, SKID_HT_STEELCROW, SM_GET_PLUSATTPOWER, crowLevel, 0, 0, MSGpar::CVar());
		int damage = plusPower + (msg.m_SKLevel * 10 + m_pc->GetAgiValue() / 2 + m_pc->GetDexValue() / 10) * 2;
		MSG_TYPE2_THREEDWORD splashInfo(msg.SKID, msg.m_SKLevel, 0);
		if (m_pc->SplashAttack(damage, pos.x, pos.y, 0, 1, 1, pc->m_characterInfo.accountID, &splashInfo, data->data4, msg.m_HitCount))
			result = 1;
		break;
	}
	case SKID_AC_CHARGEARROW:
		if (m_pc->SkillAttack(&msg, data->data1, 100, false))
		{
			result = 1;
			m_pc->KnuckBack(target, (unsigned short)data->data2, 200, 1);
		}
		break;
	case SKID_TF_SPRINKLESAND:
		result = SK_TF_SprinkleSand(data, &msg, target);
		break;
	case SKID_TF_THROWSTONE:
		result = SK_TF_ThrowStone(data, &msg, target);
		break;
	case SKID_AL_HOLYLIGHT:
		if (m_pc->GetEffective(EFST_SOULLINK, 0) == 8)
			result = m_pc->SkillAttack(&msg, data->data1 * 5, data->data2, false);
		else
			result = m_pc->SkillAttack(&msg, data->data1, data->data2, false);
		break;
	case SKID_SL_STIN:
		if (targetType == NPC_MOB_TYPE)
		{
			int size;
			target->GetParameterValue(VAR_SCALE, size);
			if (size == 0)
				result = m_pc->SkillAttack(&msg, data->data1, data->data2, false);
			else
				result = m_pc->SkillAttack(&msg, 1, data->data2, false);
			if (result != 0)
				m_pc->KnuckBack(target, 2, 0, 1);
			if (data->data5 >= 7)
				m_pc->SetEffective(EFST_SMA_READY, 3000, 1, 0, 0, 1);
		}
		else
		{
			m_pc->SetHandicapState(BODYSTATE_STUN, m_pc, 1000, 0, 1000, 0, 0);
			isPostDelay = false;
		}
		break;
	case SKID_SL_STUN:
		if (targetType == NPC_MOB_TYPE)
		{
			msg.m_HitCount = 1;
			int size;
			target->GetParameterValue(VAR_SCALE, size);
			result = m_pc->SkillAttack(&msg, data->data1, data->data2, false);
			if (size == 1)
				m_pc->SetHandicapState(BODYSTATE_STUN, target, 1000, 300, 2000, 0, 0);
			if (data->data5 >= 7)
				m_pc->SetEffective(EFST_SMA_READY, 3000, 1, 0, 0, 1);
		}
		else
		{
			m_pc->SetHandicapState(BODYSTATE_STUN, m_pc, 1000, 0, 1000, 0, 0);
			isPostDelay = false;
		}
		break;
	case 5074:
		result = ALL_SKILL_5074(target, skLevel);
		break;
	case SKID_SL_SMA:
	{
		m_pc->ResetEffective(EFST_SMA_READY, 0);
		m_pc->ResetEffective(EFST_USE_SKILL_SP_SHA, 0);
		m_pc->ResetEffective(EFST_SP_KAUTE, 0);
		if (targetType == NPC_MOB_TYPE)
		{
			int clevel;
			m_pc->GetParameterValue(VAR_CLEVEL, clevel);
			msg.m_HitCount = (short)data->data3;
			result = m_pc->SkillAttack(&msg, data->data1 + clevel, data->data2, false);
		}
		else
		{
			m_pc->SetHandicapState(BODYSTATE_STUN, m_pc, 1000, 0, 1000, 0, 0);
			isPostDelay = false;
		}
		break;
	}
	case SKID_HT_POWER:
		isPostDelay = false;
		if (m_pc->GetEffective(EFST_SWOO, 0) && m_pc->GetEffective(EFST_SOULLINK, 0) == 11)
		{
			int race;
			target->GetParameterValue(VAR_RACE, race);
			if (race == RACETYPE_ANIMAL || race == RACETYPE_INSECT)
			{
				int str;
				m_pc->GetParameterValue(VAR_STR, str);
				result = m_pc->SkillAttack(&msg, data->data1 + str * 8, data->data2, false);
				m_pc->ResetEffective(EFST_SWOO, 0);
				isPostDelay = true;
			}
		}
		break;
	case SKID_GS_BULLSEYE:
		result = SK_GS_BullsEye(data, &msg, target);
		break;
	case SKID_NJ_SYURIKEN:
		result = SK_NJ_Syuriken(data, &msg, target);
		break;
	case SKID_NJ_KUNAI:
		msg.m_Flag = 1;
		result = SK_NJ_Kunai(data, &msg, target);
		break;
	case SKID_NJ_ZENYNAGE:
		result = SK_NJ_ZenyNage(data, &msg, target);
		break;
	case SKID_NJ_KASUMIKIRI:
		result = SK_NJ_KasumiKiri(data, &msg, target);
		break;
	case SKID_NJ_KIRIKAGE:
		result = SK_NJ_KiriKage(data, &msg, target);
		break;
	case SKID_NJ_HYOUSENSOU:
		result = SK_NJ_HyousenSou(data, &msg);
		break;
	case SKID_NJ_HUUJIN:
		data->data1 += ((m_pc->m_pcSkill.GetSpiritsType() == 4) ? (int)m_pc->m_pcSkill.m_charmsTime.size() : 0) * 20;
		if (GetCharSkill()->AttSkillToChar(m_pc, target, SKID_NJ_HUUJIN, data, &msg) == -1)
			result = 1;
		break;
	case SKID_NJ_ISSEN:
		result = SK_NJ_Issen(data, &msg, target);
		break;
	case SKID_MB_MUNAKBALL:
		if (m_pc->GetEffective(EFST_PERFORMANCE, 0))
		{
			EFFECTIVE_INFO* info = m_pc->GetEffectiveInfo(EFST_PERFORMANCE);
			if (info->time - timeGetTime() <= 2000)
			{
				if (m_pc->GetEffectState() & EFFECTSTATE_BIRD)
				{
					m_pc->SkillAttack(&msg, data->data1 * 5, 100, false);
					MSG_TYPE2_THREEDWORD splashInfo(msg.SKID, msg.m_SKLevel, 0);
					m_pc->SplashAttack(data->data1 * 5, pos.x, pos.y, 0, 2, 1, targetAID, &splashInfo, data->data2 * 5, 1);
					m_pc->ResetEffectState(EFFECTSTATE_BIRD);
				}
				else
				{
					m_pc->SkillAttack(&msg, data->data1, 100, false);
					MSG_TYPE2_THREEDWORD splashInfo(msg.SKID, msg.m_SKLevel, 0);
					m_pc->SplashAttack(data->data1, pos.x, pos.y, 0, 2, 1, targetAID, &splashInfo, data->data2, 1);
				}
			}
			m_pc->ResetEffective(EFST_PERFORMANCE, 0);
		}
		break;
	case SKID_DA_WALL:
	{
		if (m_pc->GetEffective(EFST_DA_ENERGY, 0) < 3)
			break;
		int isMovable;
		if (targetType == NPC_MOB_TYPE)
			isMovable = ((CNPC*)target)->IsMovableAround(2);
		else if (targetType == PC_TYPE)
			isMovable = ((CPC*)target)->IsMovableAround(2);
		else
			break;
		if (isMovable)
			break;
		int sp;
		m_pc->GetParameterValue(VAR_SP, sp);
		int isBoss;
		target->GetParameterValue(VAR_CLASS, isBoss);
		if (data->data4 + sp == m_pc->GetMaxSP() && targetType == NPC_MOB_TYPE && isBoss != 1)
		{
			m_pc->UpdateParameterValue(VAR_SP, -sp);
			int job;
			target->GetParameterValue(VAR_JOB, job);
			for (int i = 0; i < 3; ++i)
			{
				int x;
				int y;
				target->GetParameterValue(VAR_CURXPOS, x);
				target->GetParameterValue(VAR_CURYPOS, y);
				m_pc->m_mapRes->GetRandomPos(x, y, 4, 8, m_pc->GetAccountID());
				CNPC* npc = m_pc->CallMonster(job, x, y, m_pc->m_characterInfo.mapName, g_monParameter.GetMonsterName(job), 0, 0, g_monParameter.GetMonsterType(job));
				if (i == 0)
					npc->SetEffective(EFST_SWOO, 60000, -300, 0, 0, 0);
				else if (i == 1)
					npc->SetEffective(EFST_SKE, 60000, 1, 0, 0, 0);
				else
					npc->SetEffective(EFST_STEELBODY, 60000, 1, 0, 0, 0);
			}
		}
		else
		{
			m_pc->SkillAttack(&msg, data->data1, 100, false);
			if (GetServerRandom(0, 20000) % 10 == 0)
				m_pc->SetHandicapState(BODYSTATE_STONECURSE, target, 9999, 5000, 0, 1, 0);
		}
		break;
	}
	case SKID_KN_CHARGEATK:
		SK_KN_ChargeATK(data, &msg, target);
		break;
	case SKID_AS_VENOMKNIFE:
		if (m_pc->SkillAttack(&msg, 100, 100, false))
		{
			result = 1;
			m_pc->SetHandicapState(HEALTH_POISON, target, 1000, 0, 0, 0, 0);
		}
		break;
	case SKID_HT_PHANTASMIC:
		if (m_pc->SkillAttack(&msg, data->data1, 100, false))
		{
			result = 1;
			m_pc->KnuckBack(target, 5, 500, 1);
		}
		break;
	default:
		if (GetCharSkill()->AttSkillToChar(m_pc, target, SKID, data, &msg) == -1)
			result = 1;
		break;
	}

	if (consumeCount >= 1)
		CheckConsumedArrow(m_pc->ConsumeEquipedArrow(consumeCount));
	if (isPostDelay)
		m_pc->BeginSkillPostDelay(SKID, msg.skLevel);
	if (result != 0)
	{
		CheckPushingSkill(SKID, target);
		CheckSkillSpecialOption(SKID, target, 0, 0);
	}
}

// OFFSET: 0x004E1E83
// FUNCTION: fn_05178
void CPCBattle::OPSkillToCharacter_AL_HEAL(int in_SKID, int in_SKLevel, int in_SPCost, const MSG_TYPE4_FIVEDWORD* in_pData, int in_targetAID, int in_job, int in_targetType, CCharacter* in_cpTarget)
{
	unsigned long myAID = m_pc->m_characterInfo.accountID;
	unsigned char sex = m_pc->m_characterInfo.sex;
	m_pc->UpdateParameterValue(VAR_SP, -in_SPCost);
	__int64 healAmount = m_pc->GetHealAmount(in_cpTarget, in_SKLevel, in_SKID);
	in_cpTarget->ResetEffective(EFST_DARKCROW, 0);  // EFST_DARKCROW: healing ends it
	in_cpTarget->ResetEffective(EFST_BITESCAR, 0);

	if (in_cpTarget->IsRightProperty(PROPERTY_UNDEAD) || in_cpTarget->GetEffective(EFST_PROPERTYUNDEAD, 0))
	{
		if (in_cpTarget->IsTarget(m_pc, 0))
		{
			SKILLATTACK_MSG msg;
			msg.SKID = in_SKID;
			msg.targetAID = in_targetAID;
			msg.m_HitCount = 1;
			msg.m_SKLevel = in_SKLevel;
			msg.skLevel = in_SKLevel;
			msg.actionType = ACTION_SKILL;
			msg.m_Cell1 = (short)m_pc->m_pathInfo.m_moveInfo.xPos;
			msg.m_Cell2 = (short)m_pc->m_pathInfo.m_moveInfo.yPos;
			msg.par1 = healAmount / 2;
			msg.msgtype = 1;
			m_pc->SkillAttack(&msg, 50, 100, false);
		}
	}
	else
	{
		if (in_cpTarget->GetType() == PC_TYPE)
		{
			if (CPC::GetCategorySecondJob(m_pc->m_characterInfo.job) == JT_SUPERNOVICE && m_pc->m_marriageInfo.bMarried != 0 && sex == 0
				&& ((CPC*)in_cpTarget)->GetCharacterID() == m_pc->m_marriageInfo.partnerGID)
				healAmount *= 2;
			if (in_cpTarget->GetEffective(EFST_BERSERK, 0) > 0)
				healAmount = 0;
		}
		else if (in_targetType == NPC_MERSOL_TYPE)
		{
			healAmount /= 2;
		}
		in_cpTarget->GetModifiedHealAmount(healAmount);

		if (in_cpTarget->GetEffective(EFST_AKAITSUKI, 0))
		{
			AKAITSUKIOperation(in_cpTarget, healAmount, in_SKID, in_SKLevel);
		}
		else if (in_cpTarget->GetEffective(EFST_KAITE, 0) && GetServerRandom(0, 20000) % 2 == 0)
		{
			in_cpTarget->OnShowEffect(438);
			if (myAID != in_targetAID)
			{
				CCharacterMgr::GetObj()->SendMsg(m_pc, m_pc, CM_HEAL_HP, healAmount, 0, 0, MSGpar::CVar());
				m_pc->NotifyUseSkill(in_SKID, myAID, myAID, healAmount, true);
			}
			else
			{
				m_pc->NotifyUseSkill(in_SKID, myAID, myAID, 0, true);
			}
			if (in_cpTarget->GetEffective(EFST_KAITE, 0) <= 1)
				in_cpTarget->ResetEffective(EFST_KAITE, 0);
			else
				in_cpTarget->UpdateEffective(EFST_KAITE, -1, 0);
		}
		else
		{
			CCharacterMgr::GetObj()->SendMsg(m_pc, in_cpTarget, CM_HEAL_HP, healAmount, 0, 0, MSGpar::CVar());
			m_pc->NotifyUseSkill(in_SKID, in_targetAID, myAID, healAmount, true);
		}
	}

	m_pc->BeginSkillPostDelay(in_SKID, in_SKLevel);
	CheckSkillSpecialOption(in_SKID, in_cpTarget, 0, 0);
}

// 2005's skills set their own delay after use; the later zones do it for all of them (BeginSkillPostDelay)
#define OWN_POSTDELAY(time)

// OFFSET: 0x004DFE82
// FUNCTION: fn_05177
void CPCBattle::OPSkillToCharacter(int in_SKID, int targetAID, int par)
{
	MSG_TYPE4_FIVEDWORD* data = (MSG_TYPE4_FIVEDWORD*)par;
	if (m_pc->GetMapRes() == NULL)
		return;

	CCharacter* target = g_characterMgr.FastFindCharacter(targetAID);
	if (target == NULL)
	{
		m_pc->SkillUseAck(in_SKID, 0, false, USESKILL_FAIL);
		return;
	}
	int SKID = in_SKID;
	if (IsImmuneMagic(target, in_SKID))
		return;

	int targetType = target->GetType();
	if (targetType == NPC_PET_TYPE || targetType == NPC_EVT_TYPE)
		return;
	if (targetType == PC_TYPE && target->GetEffective(EFST_BASILICA, 0) != 0)
		return;
	int job;
	target->GetParameterValue(VAR_JOB, job);
	if (job == JT_EMPELIUM)
		return;
	int monsterClass;
	target->GetParameterValue(VAR_CLASS, monsterClass);
	if (monsterClass == 4)
		return;

	CPC* pc = m_pc;
	int result = 0;
	unsigned char err = USESKILL_FAIL;
	const int msgSP = (int)data->data4;
	bool isPostDelay = true;
	const int msgLevel = (int)data->data5;
	switch (in_SKID)
	{
	case SKID_MG_STONECURSE:
	{
		if (!target->IsTarget(pc, 0))
			break;
		int useGem = (msgSP != 0);
		if (m_pc->GetEffective(EFST_AUTOSPELL, 0) == SKID_MG_STONECURSE && msgSP < g_skillTypeInfoMgr.GetSkillSPCost(SKID_MG_STONECURSE, msgLevel))
			useGem = 0;
		if (useGem && !m_pc->IsExistItem(716, 1, true))
		{
			err = USESKILL_FAIL_REDJAMSTONE;
			break;
		}
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		int percent = data->data1;
		if (m_pc->GetEffective(EFST_PETROLOGY_OPTION, 0))
			percent += 250;
		if (m_pc->SetHandicapState(BODYSTATE_STONECURSE, target, percent, 5000, 0, 1, 0))
			result = 1;
		if (useGem)
		{
			if (!result && msgLevel >= 6)
				break;
			m_pc->ConsumeJamstone(716, 1, msgSP);
		}
		break;
	}
	case SKID_AL_HEAL:
	case SKID_AB_HIGHNESSHEAL:
		OPSkillToCharacter_AL_HEAL(in_SKID, msgLevel, msgSP, data, targetAID, job, targetType, target);
		return;
	case SKID_TF_STEAL:
	{
		if (targetType != NPC_MOB_TYPE)
			return;
		int monsterType;
		target->GetParameterValue(VAR_BODYSTATE, monsterType);
		int isBoss;
		target->GetParameterValue(VAR_CLASS, isBoss);
		if (monsterType == BODYSTATE_STONECURSE || monsterType == BODYSTATE_FREEZING || isBoss == 1)
			break;
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		int dex;
		target->GetParameterValue(VAR_DEX, dex);
		const int percent = data->data1 + (m_pc->GetDexValue() - dex) / 2;
		ITEMID itemID = ((CNPC*)target)->GetLostItem(percent, m_pc);
		if (itemID == 0)
			break;
		if (m_pc->OnAddItem(itemID, 6, 1, 0, false, 2) != NULL)
			result = 1;
		break;
	}
	case SKID_WZ_ESTIMATION:
	{
		if (targetType != NPC_MOB_TYPE)
			break;
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		int level;
		target->GetParameterValue(VAR_CLEVEL, level);
		int size;
		target->GetParameterValue(VAR_SCALE, size);
		int hp;
		target->GetParameterValue(VAR_HP, hp);
		CNPC* npc = (CNPC*)target;
		const short def = npc->m_characterInfo.def;
		const int mdef = npc->m_characterInfo.mdef;
		int race;
		target->GetParameterValue(VAR_RACE, race);
		int property;
		target->GetParameterValue(VAR_PROPERTY, property);
		int monsterJob;
		target->GetParameterValue(VAR_JOB, monsterJob);
		PACKET_ZC_MONSTER_INFO packet;
		packet.def = def;
		packet.PacketType = HEADER_ZC_MONSTER_INFO;
		packet.level = (short)level;
		packet.job = (short)monsterJob;
		packet.hp = hp;
		packet.property = (short)property;
		packet.mdefPower = (short)mdef;
		packet.raceType = (short)race;
		packet.size = (short)size;
		if (GetPlusPower(property, 1) < 0)
			packet.propertyTable[0] = 0;
		else if (g_zoneScript.m_attackPlusPowerInfo == NULL)
			packet.propertyTable[0] = 0;
		else
			packet.propertyTable[0] = (unsigned char)GetPlusPower(property, 1);
		if (GetPlusPower(property, 2) < 0)
			packet.propertyTable[1] = 0;
		else if (g_zoneScript.m_attackPlusPowerInfo == NULL)
			packet.propertyTable[1] = 0;
		else
			packet.propertyTable[1] = (unsigned char)GetPlusPower(property, 2);
		if (GetPlusPower(property, 3) < 0)
			packet.propertyTable[2] = 0;
		else if (g_zoneScript.m_attackPlusPowerInfo == NULL)
			packet.propertyTable[2] = 0;
		else
			packet.propertyTable[2] = (unsigned char)GetPlusPower(property, 3);
		if (GetPlusPower(property, 4) < 0)
			packet.propertyTable[3] = 0;
		else if (g_zoneScript.m_attackPlusPowerInfo == NULL)
			packet.propertyTable[3] = 0;
		else
			packet.propertyTable[3] = (unsigned char)GetPlusPower(property, 4);
		if (GetPlusPower(property, 5) < 0)
			packet.propertyTable[4] = 0;
		else if (g_zoneScript.m_attackPlusPowerInfo == NULL)
			packet.propertyTable[4] = 0;
		else
			packet.propertyTable[4] = (unsigned char)GetPlusPower(property, 5);
		if (GetPlusPower(property, 6) < 0)
			packet.propertyTable[5] = 0;
		else if (g_zoneScript.m_attackPlusPowerInfo == NULL)
			packet.propertyTable[5] = 0;
		else
			packet.propertyTable[5] = (unsigned char)GetPlusPower(property, 6);
		if (GetPlusPower(property, 7) < 0)
			packet.propertyTable[6] = 0;
		else if (g_zoneScript.m_attackPlusPowerInfo == NULL)
			packet.propertyTable[6] = 0;
		else
			packet.propertyTable[6] = (unsigned char)GetPlusPower(property, 7);
		if (GetPlusPower(property, 8) < 0)
			packet.propertyTable[7] = 0;
		else if (g_zoneScript.m_attackPlusPowerInfo == NULL)
			packet.propertyTable[7] = 0;
		else
			packet.propertyTable[7] = (unsigned char)GetPlusPower(property, 8);
		if (GetPlusPower(property, 9) < 0)
			packet.propertyTable[8] = 0;
		else if (g_zoneScript.m_attackPlusPowerInfo == NULL)
			packet.propertyTable[8] = 0;
		else
			packet.propertyTable[8] = (unsigned char)GetPlusPower(property, 9);
		for (std::list<unsigned long>::iterator it = m_pc->m_groupMember.begin(); it != m_pc->m_groupMember.end(); ++it)
		{
			CCharacter* member = CCharacterMgr::GetObj()->FindCharacter(*it, 0);
			if (member == NULL || member->GetAccountID() == pc->m_characterInfo.accountID)
				continue;
			int mapID;
			member->GetParameterValue(VAR_MAPID, mapID);
			if (pc->m_characterInfo.mapID == mapID)
				member->Send(sizeof(packet), (const char*)&packet);
		}
		m_pc->Send(sizeof(packet), (const char*)&packet);
		const int atkPoint = npc->GetAttackPoint(NULL, 0, 0);
		const int matkPoint = (int)target->GetParameterValue64(188);
		const int def2 = (int)target->GetParameterValue64(VAR_STATUSDEFPOWER);
		const int def1 = (int)target->GetParameterValue64(VAR_ITEMDEFPOWER);
		const int defSum = def1 + def2;
		const int mdef2 = (int)target->GetParameterValue64(VAR_MAGICSTATUSDEFPOWER);
		const int mdefSum = (int)target->GetParameterValue64(VAR_MAGICITEMDEFPOWER) + mdef2;
		TestTrace(m_pc, "NAME = %s, ATK = %s, MATK = %s, DEF = %s, MDEF = %s", npc->m_characterInfo.accountName,
			Int64Text(atkPoint).c_str(), Int64Text(matkPoint).c_str(),
			Int64Text(defSum).c_str(), Int64Text(mdefSum).c_str());
		result = 1;
		break;
	}
	case SKID_AS_POISONREACT:
		if (targetType != PC_TYPE)
			break;
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		target->SetEffective(EFST_POISONREACT, data->data3, 1, 1, 0, 0);
		result = 1;
		break;
	case SKID_SG_HATE:
	{
		bool isEnable = false;
		if (target->GetType() != NPC_MOB_TYPE && target->GetType() != PC_TYPE)
			break;
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		int size;
		target->GetParameterValue(VAR_SCALE, size);
		int maxHP;
		target->GetParameterValue(VAR_MAXHP, maxHP);
		int targetJob;
		target->GetParameterValue(VAR_JOB, targetJob);
		PACKET_ZC_STARSKILL packet;
		packet.PacketType = HEADER_ZC_STARSKILL;
		packet.star = (unsigned char)(msgLevel - 1);
		std::deque<WARP_POSITION>& hateList = m_pc->m_pcSkill.m_warpInfo;
		if (hateList[msgLevel - 1].xPos == 0)
		{
			if (msgLevel == 1)
			{
				if (size == 0)
					isEnable = true;
			}
			else if (msgLevel == 2)
			{
				if (size == 1 && maxHP >= 6000)
					isEnable = true;
			}
			else if (msgLevel == 3)
			{
				if (size == 2 && maxHP >= 20000)
					isEnable = true;
			}
			if (target->GetType() == PC_TYPE)
			{
				if (targetJob == JT_NOVICE)
					break;
				hateList[msgLevel - 1].xPos = (short)targetJob;
				packet.monsterID = targetJob;
				packet.mapName[0] = 0;
				packet.result = 10;
				m_pc->Send(sizeof(packet), (const char*)&packet);
				result = 1;
				break;
			}
			else
			{
				if (isEnable != true)
					break;
				hateList[msgLevel - 1].xPos = (short)targetJob;
				packet.monsterID = targetJob;
				const char* monsterName = g_monParameter.GetMonsterName(targetJob);
				if (monsterName == NULL)
				{
					NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcbattle.cpp", 1808, "[SG_HATE] cannot find monster name by job ( %d )", targetJob);
					break;
				}
				memcpy_s(packet.mapName, 24, monsterName, 16);
				packet.mapName[15] = 0;
			}
			packet.result = 10;
			m_pc->Send(sizeof(packet), (const char*)&packet);
			result = 1;
			break;
		}
		packet.monsterID = hateList[msgLevel - 1].xPos;
		if (packet.monsterID >= 31 && packet.monsterID <= 4000)
		{
			const char* monsterName = g_monParameter.GetMonsterName(packet.monsterID);
			if (monsterName == NULL)
			{
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcbattle.cpp", 1840, "[SG_HATE] cannot find monster name by monsterID ( %d )", packet.monsterID);
				break;
			}
			memcpy_s(packet.mapName, 24, monsterName, 16);
			packet.mapName[15] = 0;
		}
		else
		{
			packet.mapName[0] = 0;
		}
		packet.result = 11;
		m_pc->Send(sizeof(packet), (const char*)&packet);
		m_pc->NotifyUseSkill(SKID_SG_HATE, targetAID, pc->m_characterInfo.accountID, msgLevel, false);
		return;
	}
	case SKID_SM_PROVOKE:
	case SKID_SM_SELFPROVOKE:
	{
		if (targetType != PC_TYPE && targetType != NPC_MOB_TYPE)
			break;
		if (target->IsRightProperty(PROPERTY_UNDEAD))
			break;
		if (in_SKID == SKID_SM_SELFPROVOKE)
			SKID = SKID_SM_PROVOKE;
		else if (!target->IsTarget(m_pc, 1))
			break;
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		int targetLevel = 1;
		target->GetParameterValue(VAR_CLEVEL, targetLevel);
		int percent = pc->m_characterInfo.clevel + msgLevel * 3 - targetLevel + 70;
		if (percent <= GetServerRandom(0, 20000) % 100)
			break;
		COMMAND_QUEUE command;
		command.commandID = ATTACKED_IN;
		command.executionTime = timeGetTime();
		command.par1 = 0;
		command.sender = pc->m_characterInfo.accountID;
		command.par2 = 1;
		command.par5 = SKID;
		target->InsertCommand(&command);
		if (targetType != PC_TYPE && targetType == NPC_MOB_TYPE)
		{
			((CNPC*)target)->SetATKPercentInfo(SKID, data->data3, data->data1 - 100);
			((CNPC*)target)->SetDEFPercentInfo(SKID, data->data3, data->data2 - 100);
		}
		g_characterMgr.SendMsg(m_pc, target, CM_SETEFFECTIVE, EFST_PROVOKE, data->data3, msgLevel , MSGpar::CVar());
		result = 1;
		break;
	}
	case SKID_SL_SWOO:
	{
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		if (target->GetType() != NPC_MOB_TYPE)
		{
			m_pc->SetHandicapState(BODYSTATE_STUN, m_pc, 1000, 0, 1000, 0, 0);
			break;
		}
		if (target->GetEffective(EFST_SWOO, 0) < 0)
		{
			((CNPC*)target)->SetEffective(EFST_SWOO, 1, data->data3, 0, 0, 0);
			m_pc->SetHandicapState(BODYSTATE_STUN, m_pc, 1000, 0, 10000, 0, 0);
			break;
		}
		int isBoss;
		target->GetParameterValue(VAR_CLASS, isBoss);
		if (isBoss == 1)
			((CNPC*)target)->SetEffective(EFST_SWOO, (int)(data->data2 / 5.0f), data->data3, 0, 0, 0);
		else
			((CNPC*)target)->SetEffective(EFST_SWOO, data->data2, data->data3, 0, 0, 0);
		result = 1;
		break;
	}
	case SKID_SL_SKE:
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		if (target->GetType() != NPC_MOB_TYPE)
		{
			m_pc->SetHandicapState(BODYSTATE_STUN, m_pc, 1000, 0, 1000, 0, 0);
			break;
		}
		((CNPC*)target)->SetEffective(EFST_SKE, data->data2, 1, 0, 0, 0);
		((CNPC*)target)->SetATKPercentInfo(SKID_SL_SKE, data->data2, 300);
		((CNPC*)target)->SetDEFPercentInfo(SKID_SL_SKE, data->data2, -50);
		m_pc->SetEffective(EFST_SMA_READY, 3000, 1, 0, 0, 1);
		result = 1;
		break;
	case SKID_SL_SKA:
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		if (target->GetType() != NPC_MOB_TYPE)
		{
			m_pc->SetHandicapState(BODYSTATE_STUN, m_pc, 1000, 0, 1000, 0, 0);
			break;
		}
		((CNPC*)target)->SetEffective(EFST_STEELBODY, data->data2, 1, 0, 0, 0);
		result = 1;
		break;
	case SKID_GS_FLING:
		result = SK_GS_Fling(data, target);
		break;
	case SKID_GS_CRACKER:
		result = SK_GS_Cracker(data, target);
		break;
	case SKID_GS_DISARM:
		result = SK_GS_Disarm(data, target);
		break;
	case SKID_NJ_BAKUENRYU:
		result = SK_NJ_BakuenRyu(data, target);
		break;
	case SKID_ALL_ANGEL_PROTECT:
		result = SK_ALL_ANGEL_PROTECT(data, target);
		break;
	case SKID_ALL_SONKRAN:
		result = ALL_SONKRAN(*data, target);
		break;
	case SKID_ALL_ODINS_POWER:
		result = ALL_ODINS_POWER(target, msgLevel, msgSP);
		break;
	default:
		if (GetCharSkill()->OperSkillToChar(m_pc, target, in_SKID, data) == -1)
			result = 1;
		break;
	case SKID_AL_INCAGI:
		isPostDelay = false;
		if (pc->m_HPAmount < data->data2)
		{
			err = USESKILL_FAIL_HP_INSUFFICIENT;
			break;
		}
		m_pc->UpdateParameterValue(VAR_HP, -data->data2);
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		if (target->GetType() == PC_TYPE)
		{
			if (target->GetEffective(EFST_PROPERTYUNDEAD, 0))
			{
				if (((CPC*)target)->m_HPAmount == 1)
				{
					result = 1;
					break;
				}
				((CNPC*)m_pc)->NotifySkillAction(m_pc, m_pc, target, 1, 1, 1, SKID_SM_BASH);
				result = 1;
				break;
			}
			target->SetEffective(EFST_INC_AGI, data->data1, msgLevel, 0, 0, 0);
		}
		else if (target->GetType() == NPC_MERSOL_TYPE)
		{
			g_characterMgr.SendMsg(m_pc, target, CM_SETEFFECTIVE, EFST_INC_AGI, data->data1, msgLevel , MSGpar::CVar());
		}
		else
		{
			if (target->GetEffective(EFST_PROPERTYUNDEAD, 0))
			{
				((CNPC*)m_pc)->NotifySkillAction(m_pc, m_pc, target, 1, 1, 1, SKID_SM_BASH);
				result = 1;
				break;
			}
			g_characterMgr.SendMsg(m_pc, target, CM_AGI_CHANGE, msgLevel + 2, data->data1, SKID_AL_INCAGI , MSGpar::CVar());
			g_characterMgr.SendMsg(m_pc, target, CM_SETEFFECTIVE, EFST_INC_AGI, data->data1, msgLevel , MSGpar::CVar());
		}
		isPostDelay = true;
		result = 1;
		break;
	case SKID_AL_DECAGI:
	{
		if (!target->IsTarget(pc, 1))
			break;
		if (target->GetEffectState() & EFFECTSTATE_MADOGEAR)
			break;
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		int percent = m_pc->GetIntValue() / 5 + pc->m_characterInfo.clevel / 5 + msgLevel * 3 + 50;
		percent -= (int)target->GetParameterValue64(VAR_MAGICITEMDEFPOWER);
		unsigned long time = data->data2;
		if (target->GetType() == PC_TYPE)
			time /= 2;
		int intValue;
		target->GetParameterValue(VAR_INT, intValue);
		int agiValue;
		target->GetParameterValue(VAR_AGI, agiValue);
		time += -(intValue + agiValue) * 22 / 100;
		if (time < 1000)
			time = 1000;
		if (GetServerRandom(0, 20000) % 100 >= percent)
			break;
		if (target->GetType() == PC_TYPE)
		{
			if (target->SetEffective(EFST_DEC_AGI, time, msgLevel, 0, 0, 0))
				g_characterMgr.SendMsg(m_pc, target, CM_AGI_CHANGE, data->data1, time, SKID_AL_DECAGI , MSGpar::CVar());
		}
		else
		{
			g_characterMgr.SendMsg(m_pc, target, CM_AGI_CHANGE, data->data1, time, SKID_AL_DECAGI , MSGpar::CVar());
			g_characterMgr.SendMsg(m_pc, target, CM_SETEFFECTIVE, EFST_DEC_AGI, time, msgLevel , MSGpar::CVar());
		}
		result = 1;
		break;
	}
	case SKID_AL_BLESSING:
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		if (target->GetType() == NPC_MOB_TYPE && target->GetEffective(EFST_PROPERTYUNDEAD, 0))
			((CNPC*)m_pc)->NotifySkillAction(m_pc, m_pc, target, 1, 1, 1, SKID_SM_BASH);
		else
			g_characterMgr.SendMsg(m_pc, target, CM_BLESSING_FROM_ACOLYTE, msgLevel, data->data2, msgLevel * 2, MSGpar::CVar());
		result = 1;
		break;
	case SKID_AL_CURE:
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		g_characterMgr.SendMsg(m_pc, target, CM_CURE_FROM_ACOLYTE, 0, 0, 0 , MSGpar::CVar());
		result = 1;
		break;
	case SKID_ALL_RESURRECTION:
	{
		if (pc == target)
			break;
		int skillType = pc->m_pcSkill.GetSkillType(SKID_ALL_RESURRECTION);
		if (skillType == -1)
			return;
		if (skillType == 0 || skillType == 4)
		{
			m_pc->UpdateParameterValue(VAR_SP, -msgSP);
			if (!m_pc->ConsumeItemForSkill(717, 1))
			{
				err = USESKILL_FAIL_BLUEJAMSTONE;
				break;
			}
		}
		int state;
		target->GetParameterValue(VAR_STATE, state);
		int isBoss;
		target->GetParameterValue(VAR_CLASS, isBoss);
		if (target->IsRightProperty(PROPERTY_UNDEAD))
		{
			SKILLATTACK_MSG msg;
			msg.SKID = SKID_ALL_RESURRECTION;
			msg.targetAID = targetAID;
			msg.m_HitCount = 1;
			msg.m_SKLevel = (short)msgLevel;
			msg.skLevel = (short)msgLevel;
			msg.actionType = ACTION_SKILL;
			msg.m_Cell1 = (short)m_pc->m_pathInfo.m_moveInfo.xPos;
			msg.m_Cell2 = (short)m_pc->m_pathInfo.m_moveInfo.yPos;
			int hp;
			target->GetParameterValue(VAR_HP, hp);
			int maxHP;
			target->GetParameterValue(VAR_MAXHP, maxHP);
			int percent = (int)((1.0f - (float)hp / maxHP) * 200.0f + (m_pc->GetLukValue() + m_pc->GetIntValue() + msg.m_SKLevel * 20 + pc->m_characterInfo.clevel));
			if (percent > GetServerRandom(0, 20000) % 1000 && isBoss != 1)
			{
				int damage;
				target->GetParameterValue(VAR_HP, damage);
				msg.par1 = damage;
			}
			else
			{
				msg.par1 = m_pc->GetIntValue() + msg.m_SKLevel * 10 + pc->m_characterInfo.clevel;
			}
			msg.msgtype = 1;
			if (m_pc->SkillAttack(&msg, 100, 100, false))
				CheckSkillSpecialOption(SKID_ALL_RESURRECTION, target, 0, 0);
			m_pc->BeginSkillPostDelay(SKID_ALL_RESURRECTION, msgLevel);
			return;
		}
		if (state != CHARACTER_STATE_DEAD)
			break;
		if (targetType == NPC_MOB_TYPE)
		{
			if (isBoss == 1)
				break;
			data->data1 = 100;
		}
		g_characterMgr.SendMsg(m_pc, target, CM_RESURRECTION, data->data1, 0, 0 , MSGpar::CVar());
		result = 1;
		break;
	}
	case SKID_TF_DETOXIFY:
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		g_characterMgr.SendMsg(m_pc, target, CM_TIME_HEALTHSTATE, 0, 0, 1 , MSGpar::CVar());
		result = 1;
		break;
	case SKID_PR_SLOWPOISON:
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		g_characterMgr.SendMsg(m_pc, target, CM_SETEFFECTIVE, EFST_SLOWPOISON, data->data1, 1 , MSGpar::CVar());
		result = 1;
		break;
	case SKID_PR_ASPERSIO:
	{
		if (!m_pc->ConsumeItemForSkill(523, 1))
			break;
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		int race;
		target->GetParameterValue(VAR_RACE, race);
		if (!target->IsRightProperty(PROPERTY_UNDEAD) && race != RACETYPE_DEVIL)
		{
			if (targetType == PC_TYPE)
			{
				target->SetEffective(EFST_ASPERSIO, data->data2, 1, 0, 0, 0);
				result = 1;
				break;
			}
			else if (targetType == NPC_MERSOL_TYPE)
			{
				target->SetEffective(EFST_ASPERSIO, data->data2, 1, 0, 0, 0);
				result = 1;
				break;
			}
			m_pc->BeginSkillPostDelay(SKID_PR_ASPERSIO, msgLevel);
			return;
		}
		m_pc->BeginSkillPostDelay(SKID_PR_ASPERSIO, msgLevel);
		if (!target->IsTarget(m_pc, 0))
			break;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_PR_ASPERSIO;
		msg.targetAID = targetAID;
		msg.m_HitCount = 1;
		msg.m_SKLevel = (short)msgLevel;
		msg.skLevel = (short)msgLevel;
		msg.actionType = ACTION_SKILL;
		msg.m_Cell1 = (short)m_pc->m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_pc->m_pathInfo.m_moveInfo.yPos;
		msg.par1 = data->data1;
		msg.msgtype = 1;
		if (!m_pc->SkillAttack(&msg, 100, 100, false))
			return;
		CheckSkillSpecialOption(SKID_PR_ASPERSIO, target, 0, 0);
		return;
	}
	case SKID_PR_LEXDIVINA:
	{
		int bodyState;
		target->GetParameterValue(VAR_HEALTHSTATE, bodyState);
		if (bodyState & 4)
		{
			g_characterMgr.SendMsg(m_pc, target, CM_TIME_HEALTHSTATE, 0, 0, 4 , MSGpar::CVar());
		}
		else
		{
			if (!target->IsTarget(m_pc, 1))
				break;
			m_pc->SetHandicapState(HEALTH_SILENCE, target, 1000, 1000, data->data2, 0, 0);
		}
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		result = 1;
		break;
	}
	case SKID_PR_LEXAETERNA:
	{
		if (!target->IsTarget(pc, 0))
			break;
		int monsterType;
		target->GetParameterValue(VAR_BODYSTATE, monsterType);
		if (monsterType == BODYSTATE_STONECURSE || monsterType == BODYSTATE_FREEZING)
			break;
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		g_characterMgr.SendMsg(m_pc, target, CM_SETEFFECTIVE, EFST_LEXAETERNA, 9999, 1 , MSGpar::CVar());
		result = 1;
		break;
	}
	case SKID_HT_REMOVETRAP:
	case SKID_HT_SPRINGTRAP:
	{
		if (target->GetType() != SKILL_TYPE)
			break;
		CSkill* trap = (CSkill*)target;
		if (!(trap->m_property & 1))
			break;
		CCharacter* master = trap->GetMasterCharacter();
		if (master == NULL || master->GetType() != PC_TYPE)
			break;
		if (CPC::GetCategorySecondJob(((CPC*)master)->m_characterInfo.job) != 11)
			break;
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		CCharacter* trapped = CCharacterMgr::GetObj()->FastFindCharacter(trap->m_targetAID);
		if (trapped != NULL)
			trapped->ResetEffective(EFST_ANKLESNARE, 0);
		if (in_SKID == SKID_HT_REMOVETRAP)
		{
			if (trap->m_trapState == TRAP_DESTROY)
				break;
			trap->SetExpireTime(0);
			int itemID = trap->GetInstantVar(CInstantVar::USED_TRAP_ITEMID);
			if (itemID == 0)
				itemID = 1065;
			const int count = trap->GetInstantVar(CInstantVar::USED_TRAP_ITEMCOUNT);
			if (count > 0)
				m_pc->OnAddItem(itemID, 0, count, 0, false, 2);
			else
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcbattle.cpp", 2363, "[HT_REMOVETRAP] trapItemID(%d) needTrapCount(%d)", itemID, count);
		}
		else
		{
			trap->UpdateParameterValue(VAR_JOB, 140);
			trap->SetExpireTime(1500);
		}
		result = 1;
		break;
	}
	case SKID_PR_STRECOVERY:
		if (target->IsRightProperty(PROPERTY_UNDEAD))
		{
			if (target->IsTarget(m_pc, 0))
				m_pc->SetHandicapState(HEALTH_BLIND, target, 1000, 1000, 0, 0, 0);
		}
		else
		{
			g_characterMgr.SendMsg(m_pc, target, CM_TIME_BODYSTATE, 0, 0, 0 , MSGpar::CVar());
		}
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		target->ResetEffective(EFST_NETHERWORLD, 0);
		if (target->IsActor())
			m_pc->ResetHandicapState((CActor*)target, HANDICAPSTATE_NORECOVER);
		result = 1;
		break;
	case SKID_PR_KYRIE:
	{
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		m_pc->NotifyUseSkill(SKID_PR_KYRIE, targetAID, targetAID, -1, true);
		int isAssumptio;
		target->GetParameterValue(VAR_ISMAGICIMMUNE, isAssumptio);
		if (isAssumptio == 0)
		{
			g_characterMgr.SendMsg(m_pc, target, CM_SETEFFECTIVE, EFST_KYRIE, data->data3, data->data1 , MSGpar::CVar());
			int maxHP;
			target->GetParameterValue(VAR_MAXHP, maxHP);
			g_characterMgr.SendMsg(m_pc, target, CM_SETEFFECTIVE, EFST_BARRIER, data->data3, (int)((__int64)data->data2 * maxHP / 100), MSGpar::CVar());
		}
		m_pc->BeginSkillPostDelay(SKID_PR_KYRIE, msgLevel);
		CheckSkillSpecialOption(SKID_PR_KYRIE, target, 0, 0);
		return;
	}
	case SKID_AS_SPLASHER:
	{
		if (!pc->m_pcSkill.IsEndPostdelaySkill(SKID_AS_SPLASHER))
			break;
		int hp;
		target->GetParameterValue(VAR_HP, hp);
		int maxHP;
		target->GetParameterValue(VAR_MAXHP, maxHP);
		int bodyState;
		target->GetParameterValue(VAR_HEALTHSTATE, bodyState);
		if (!target->IsTarget(m_pc, 1))
			break;
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		g_characterMgr.SendMsg(m_pc, target, CM_SETEFFECTIVE, EFST_SPLASHER, data->data3, pc->m_characterInfo.accountID , MSGpar::CVar());
		if (targetType == PC_TYPE)
		{
			(static_cast<CActor*>(target)->m_effectiveList)[EFST_SPLASHER].val[1] = msgLevel;
		}
		else if (targetType == NPC_MOB_TYPE)
		{
			int value = target->GetEffective(EFST_SPLASHER, 1);
			target->UpdateEffective(EFST_SPLASHER, -value, 1);
			target->UpdateEffective(EFST_SPLASHER, msgLevel, 1);
		}
		result = 1;
		break;
	}
	case SKID_AS_ENCHANTPOISON:
		if (targetAID == pc->m_characterInfo.accountID)
		{
			result = 1;
		}
		else
		{
			for (std::list<unsigned long>::iterator it = pc->m_groupMember.begin(); it != pc->m_groupMember.end(); ++it)
			{
				if (*it == (unsigned long)targetAID)
					result = 1;
			}
			if (!result)
				break;
		}
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		target->SetEffective(EFST_ENCHANTPOISON, data->data3, data->data1, 0, 0, 0);
		break;
	}

	if (result)
	{
		m_pc->NotifyUseSkill(SKID, targetAID, pc->m_characterInfo.accountID, msgLevel, true);
		if (isPostDelay)
			m_pc->BeginSkillPostDelay(SKID, msgLevel);
		CheckSkillSpecialOption(SKID, target, 0, 0);
	}
	else
	{
		m_pc->SkillUseAck(SKID, 0, false, err);
	}
}

// The items SK_BS_Greed picks up: ProcessRegionSkill fills it (PCBattle.obj's `greedItem`).
std::vector<ITEMID> greedItem;

// The base build's case list (decoded from its compare tree) and bodies from its cut; the 2005 draft gave the shape.
// The postdelays of 2005 are BeginSkillPostDelay in the common tail now.
namespace
{
// ASB6 0x43a835; its own name is unknown. Moves the character to the recall skill's map position.
int UseEclageRecall(CPC* const in_cpPC)
{
	SK_ALL_MAPMOVE* info = (SK_ALL_MAPMOVE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_ECLAGE_RECALL);
	MAPMOVE_MSG msg = { 0 };
	_snprintf_s(msg.mapName, sizeof(msg.mapName), _TRUNCATE, "%s", info->GetMapName(1).c_str());
	info->GetPos(msg.xPos, msg.yPos, 1);
	msg.type = 0;
	in_cpPC->NotifyUseSkill(SKID_ECLAGE_RECALL, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), 1, true);
	in_cpPC->BeginSkillPostDelay(SKID_ECLAGE_RECALL, 1);
	CCharacterMgr::GetObj()->SendMsg(NULL, in_cpPC, CM_MAPMOVE, (int)&msg, 0, 0, MSGpar::CVar());
	return 3;
}
}  // namespace


// OFFSET: 0x004E21B9
// FUNCTION: fn_05179
void CPCBattle::OPSkillToSelf(int in_SKID, int in_targetAID, int in_par)
{
	MSG_TYPE4_FIVEDWORD* data = (MSG_TYPE4_FIVEDWORD*)in_par;
	CPC* pc = m_pc;
	if (pc->m_mapRes == NULL)
		return;
	CMapRes* mapRes = pc->m_mapRes;

	const int msgSP = (int)data->data4;
	const int msgLevel = (int)data->data5;

	int result = 1;
	switch (in_SKID)
	{
	case SKID_SM_ENDURE:
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		m_pc->SetEffective(EFST_ENDURE, data->data1, data->data2, 0, 0, 0);
		m_pc->SetEffective(EFST_ENDURE_MDEF, data->data1, data->data2, 0, 0, 0);
		break;
	case SKID_MG_SIGHT:
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		pc->m_characterTimeInfo.SightRange = data->data2;
		m_pc->SetEffectStateTimeInfo(data->data1, 1);
		break;
	case SKID_AL_RUWACH:
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		m_pc->UpdateParameterValue(VAR_SIGHTRANGE, data->data2);
		m_pc->UpdateParameterValue(VAR_SIGHTPLUSATTPOWER, data->data1);
		m_pc->SetEffectStateTimeInfo(data->data3, 0x2000);
		break;
	case SKID_AL_TELEPORT:
		if (m_pc->GetEffective(EFST_KG_KAGEHUMI, 0) != 0)
			return;
		if (m_pc->GetAsyncMonopolyProcessType() == 3 || m_pc->GetAsyncMonopolyProcessType() == 4)
			return;
		if (msgSP == 0)
		{
			if (data->data1 >= 2)
			{
				if (m_pc->IsItPossible(14))
					return;
				m_pc->OnTeleportCharacter((int)m_pc->GetRestartMapName(), 0, 0);
			}
			else
			{
				if (!m_pc->IsItPossible(1))
					return;
				m_pc->OnTeleportCharacter((int)"Random", 0, 0);
			}
			return;
		}
		else
		{
			if (g_characterMgr.GetSkill(SKID_SA_LANDPROTECTOR, pc->m_pathInfo.m_moveInfo.xPos,
				pc->m_pathInfo.m_moveInfo.yPos, m_pc->m_mapRes) != NULL)
				return;
			m_pc->ResetEffective(EFST_BASILICA, 0);
			m_pc->UpdateParameterValue(VAR_SP, -msgSP);
			PACKET_ZC_WARPLIST packet;
			memset(&packet, 0, sizeof(packet));
			packet.PacketType = 0x11c;
			packet.SKID = SKID_AL_TELEPORT;
			if (data->data1 >= 1)
				strncpy(packet.mapName[0], "Random", sizeof(packet.mapName[0]));
			if (data->data1 >= 2)
			{
				strncpy(packet.mapName[1], m_pc->GetRestartMapName(), sizeof(packet.mapName[1]));
				strncpy(packet.mapName[2], "", sizeof(packet.mapName[2]));
			}
			++m_pc->m_lockCounter;
			m_pc->Send(sizeof(packet), (char*)&packet);
		}
		break;
	case SKID_AL_HOLYWATER:
	{
		if (!m_pc->m_pcSkill.IsMakableItemByItem(523) || mapRes == NULL)
		{
			m_pc->SkillUseAck(SKID_AL_HOLYWATER, 0, false, USESKILL_FAIL);
			return;
		}
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		m_pc->m_pcSkill.ManufactureItem(523, 0, NULL);
		CSkill* skill = g_characterMgr.GetSkill(SKID_NJ_SUITON, pc->m_pathInfo.m_moveInfo.xPos,
			pc->m_pathInfo.m_moveInfo.yPos, mapRes);
		if (skill != NULL)
			g_characterMgr.SendMsg(m_pc, skill, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
		break;
	}
	case SKID_AL_CRUCIS:
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		ProcessRegionSkill(SKID_AL_CRUCIS, 15, m_pc, data->data1, data->data2);
		break;
	case SKID_AL_ANGELUS:
	{
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		m_pc->SetEffective(EFST_ANGELUS, data->data2, data->data1 - 100, data->data3, 0, 0);
		int isMagicImmune = 0;
		for (std::list<unsigned long>::iterator it = m_pc->m_groupMember.begin(); it != m_pc->m_groupMember.end(); ++it)
		{
			CCharacter* member = g_characterMgr.FindCharacter(*it, PC_TYPE);
			if (member == NULL || member == m_pc)
				continue;
			member->GetParameterValue(VAR_ISMAGICIMMUNE, isMagicImmune);
			if (member->GetEffective(EFST_BASILICA, 0) == 0 && isMagicImmune == 0 && m_pc->IsMyArea(member, 18))
			{
				m_pc->NotifyUseSkill(SKID_AL_ANGELUS, member->GetAccountID(), member->GetAccountID(), m_pc == member ? 1 : -1, true);
				member->SetEffective(EFST_ANGELUS, data->data2, data->data1 - 100, data->data3, 0, 0);
			}
		}
		break;
	}
	case SKID_AC_CONCENTRATION:
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		m_pc->DetectHidingCharacter(data->data3, NULL, 0, 0, 0);
		if (m_pc->SetEffective(EFST_CONCENTRATION, data->data2, msgLevel, 0, 0, 0))
		{
			g_characterMgr.SendMsg(m_pc, m_pc, CM_DEX_CHANGE,
				(int)((m_pc->GetDexValue() - pc->m_characterInfo.DexAmount) * data->data1 / 100.0), data->data2,
				SKID_AC_CONCENTRATION, MSGpar::CVar());
			g_characterMgr.SendMsg(m_pc, m_pc, CM_AGI_CHANGE,
				(int)((m_pc->GetAgiValue() - pc->m_characterInfo.AgiAmount) * data->data1 / 100.0), data->data2,
				SKID_AC_CONCENTRATION, MSGpar::CVar());
		}
		break;
	case SKID_PR_MAGNIFICAT:
	case SKID_PR_GLORIA:
	case SKID_PR_IMPOSITIO:
	case SKID_PR_SUFFRAGIUM:
	{
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		m_pc->SetEffective(data->data3, data->data2, data->data1, 0, 0, 0);
		for (std::list<unsigned long>::iterator it = m_pc->m_groupMember.begin(); it != m_pc->m_groupMember.end(); ++it)
		{
			CCharacter* member = g_characterMgr.FindCharacter(*it, PC_TYPE);
			if (member == NULL || !m_pc->IsMyArea(member, 18))
				continue;
			int isMagicImmune;
			member->GetParameterValue(VAR_ISMAGICIMMUNE, isMagicImmune);
			if (member->GetEffective(EFST_BASILICA, 0) != 0 || *it == (unsigned long)pc->m_characterInfo.accountID || isMagicImmune != 0)
				continue;
			g_characterMgr.SendMsg(NULL, member, CM_SETEFFECTIVE, data->data3, data->data2, data->data1, MSGpar::CVar());
			m_pc->NotifyUseSkill((unsigned short)in_SKID, *it, *it, msgLevel, true);
		}
		break;
	}
	case SKID_WZ_SIGHTRASHER:
	{
		if (m_pc->GetEffectState() & EFFECTSTATE_SIGHT)
		{
			m_pc->SetEffectStateTimeInfo(0, 1);
			m_pc->UpdateParameterValue(VAR_SP, -msgSP);
			MSG_TYPE2_THREEDWORD msg(SKID_WZ_SIGHTRASHER, msgLevel, 0);
			m_pc->SplashAttack(data->data1, (short)pc->m_pathInfo.m_moveInfo.xPos, (short)pc->m_pathInfo.m_moveInfo.yPos,
				1, 7, 2, pc->m_characterInfo.accountID, &msg, data->data1, 1);
			break;
		}
		m_pc->SkillUseAck(SKID_WZ_SIGHTRASHER, 0, false, USESKILL_FAIL);
		return;
	}
	case SKID_TF_PICKSTONE:
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		m_pc->OnAddItem(7049, 0, 1, 0, false, 2);
		break;
	case SKID_WZ_FROSTNOVA:
	{
		m_pc->UpdateParameterValue(VAR_SP, -data->data4);
		unsigned int groupID = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
		for (int x = -3; x <= 3; ++x)
		{
			for (int y = -3; y <= 3; ++y)
			{
				if (x == 0 && y == 0)
					continue;
				g_characterMgr.CreateSkill2(groupID, pc->m_pathInfo.m_moveInfo.xPos + x,
					pc->m_pathInfo.m_moveInfo.yPos + y, m_pc->m_mapRes, 134, pc->m_characterInfo.accountID,
					timeGetTime() + 200, msgLevel, SKID_WZ_FROSTNOVA, 1, 0, 0, -1);
			}
		}
		break;
	}
	case SKID_BS_HILTBINDING:
		if (msgLevel == 0)
		{
			int level = m_pc->m_pcSkill.GetSkillLevel(SKID_BS_HILTBINDING, 0);
			if (level == 0)
				return;
			m_pc->UpdateParameterValue(VAR_STRAMOUNT, -level);
		}
		else if (m_pc->m_pcSkill.m_isSkillLoaded != 0)
		{
			m_pc->UpdateParameterValue(VAR_STRAMOUNT, 1);
		}
		else
		{
			m_pc->UpdateParameterValue(VAR_STRAMOUNT, msgLevel);
		}
		m_pc->NotifyParameter(VAR_STR, 0);
		return;
	case SKID_BS_SKINTEMPER:
		if (msgLevel == 0)
		{
			int level = m_pc->m_pcSkill.GetSkillLevel(SKID_BS_SKINTEMPER, 0);
			if (level == 0)
				return;
			m_pc->m_resistByProperty.Set(3, -4 * level);
			m_pc->m_resistByProperty.Set(0, -(level));
			return;
		}
		if (m_pc->m_pcSkill.m_isSkillLoaded == 0)
		{
			m_pc->m_resistByProperty.Set(3, data->data1);
			m_pc->m_resistByProperty.Set(0, data->data2);
		}
		else
		{
			m_pc->m_resistByProperty.Set(3, 4);
			m_pc->m_resistByProperty.Set(0, 1);
		}
		return;
	case SKID_TF_HIDING:
		if (m_pc->GetEffective(EFST_KG_KAGEHUMI, 0) != 0)
		{
			m_pc->SkillUseAck(SKID_TF_HIDING, 0, false, USESKILL_FAIL);
			return;
		}
		m_pc->ResetEffectState(EFFECTSTATE_HIDING);
		m_pc->ResetEffective(EFST_HALLUCINATIONWALK, 0);
		if (m_pc->GetEffectState() & EFFECTSTATE_BURROW)
		{
			m_pc->ResetEffectState(EFFECTSTATE_BURROW);
		}
		else
		{
			m_pc->UpdateParameterValue(VAR_SP, -msgSP);
			m_pc->SetEffectStateTimeInfo(data->data1, 2);
			m_pc->SetEffective(EFST_HIDING, data->data1, 1, 0, 0, 0);
			EFFECTIVE_INFO* info = m_pc->GetEffectiveInfo(EFST_RG_CCONFINE_S);
			if (info != NULL)
			{
				g_characterMgr.SendMsg(NULL, (unsigned long)info->val[0], CM_RESETEFFECTIVE, EFST_RG_CCONFINE_M,
					0, 0, MSGpar::CVar());
				m_pc->ResetEffective(EFST_RG_CCONFINE_S, 0);
			}
			else
			{
				info = m_pc->GetEffectiveInfo(EFST_RG_CCONFINE_M);
				if (info != NULL)
				{
					g_characterMgr.SendMsg(NULL, (unsigned long)info->val[1], CM_RESETEFFECTIVE, EFST_RG_CCONFINE_S,
						0, 0, MSGpar::CVar());
					m_pc->ResetEffective(EFST_RG_CCONFINE_M, 0);
				}
			}
		}
		break;
	case SKID_KN_TWOHANDQUICKEN:
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		m_pc->SetEffective(EFST_TWOHANDQUICKEN, data->data2, data->data1, msgLevel, 0, 0);
		break;
	case SKID_KN_AUTOCOUNTER:
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		m_pc->SetEffective(EFST_AUTOCOUNTER, data->data1, 1, 0, 0, 0);
		break;
	case SKID_KN_RIDING:
		if (m_pc->GetEffectState() & EFFECTSTATE_CHICKEN)
			m_pc->OnIncCarry(10000);
		return;
	case SKID_BS_WEAPONPERFECT:
	{
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		int time = data->data1;
		if (m_pc->m_pcSkill.GetSkillLevel(SKID_BS_HILTBINDING, 1))
			time = data->data1 * 110 / 100;
		m_pc->SetEffective(EFST_WEAPONPERFECT, time, 1, 0, 0, 0);
		for (std::list<unsigned long>::iterator it = m_pc->m_groupMember.begin(); it != m_pc->m_groupMember.end(); ++it)
		{
			if (*it == (unsigned long)pc->m_characterInfo.accountID)
				continue;
			CCharacter* member = g_characterMgr.FastFindCharacter(*it);
			if (member == NULL || !m_pc->IsMyArea(member, 18))
				continue;
			if (member->GetEffective(EFST_BASILICA, 0) != 0)
				return;
			g_characterMgr.SendMsg(m_pc, member, CM_SETEFFECTIVE, EFST_WEAPONPERFECT, time, 1, MSGpar::CVar());
			m_pc->NotifyUseSkill(SKID_BS_WEAPONPERFECT, *it, *it, 1, true);
		}
		break;
	}
	case SKID_BS_ADRENALINE:
	{
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		int time = data->data2;
		if (m_pc->m_pcSkill.GetSkillLevel(SKID_BS_HILTBINDING, 1))
			time = data->data2 * 110 / 100;
		m_pc->SetEffective(EFST_ADRENALINE, time, data->data1, data->data3, 0, 0);
		m_pc->NotifyUseSkill(SKID_BS_ADRENALINE, in_targetAID, pc->m_characterInfo.accountID, msgLevel, true);
		for (std::list<unsigned long>::iterator it = m_pc->m_groupMember.begin(); it != m_pc->m_groupMember.end(); ++it)
		{
			if (*it == (unsigned long)pc->m_characterInfo.accountID)
				continue;
			CPC* member = (CPC*)g_characterMgr.FastFindCharacter(*it);
			if (member == NULL || !m_pc->IsMyArea(member, 18) || !member->IsSkillEnable(SKID_BS_ADRENALINE, msgLevel, member))
				continue;
			if (member->GetEffective(EFST_BASILICA, 0) != 0)
				continue;
			const int value = CPC::GetCategorySecondJob(member->m_characterInfo.job) == JT_BLACKSMITH ? data->data1 : data->data1 - 10;
			member->InsertSetEffective(EFST_ADRENALINE, 0, time, value, data->data3, 0);
			m_pc->NotifyUseSkill(SKID_BS_ADRENALINE, *it, *it, 1, true);
		}
		break;
	}
	case SKID_BS_ADRENALINE2:
	{
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		if (m_pc->GetEffective(EFST_SOULLINK, 0) != 10)
			break;
		int time = data->data2;
		if (m_pc->m_pcSkill.GetSkillLevel(SKID_BS_HILTBINDING, 1))
			time = data->data2 * 110 / 100;
		m_pc->SetEffective(EFST_ADRENALINE2, time, data->data1, 0, 0, 1);
		m_pc->NotifyUseSkill(SKID_BS_ADRENALINE2, in_targetAID, pc->m_characterInfo.accountID, msgLevel, true);
		for (std::list<unsigned long>::iterator it = m_pc->m_groupMember.begin(); it != m_pc->m_groupMember.end(); ++it)
		{
			if (*it == (unsigned long)pc->m_characterInfo.accountID)
				continue;
			CPC* member = (CPC*)g_characterMgr.FastFindCharacter(*it);
			if (member == NULL || !m_pc->IsMyArea(member, 18)
				|| !member->IsSkillEnable(SKID_BS_ADRENALINE2, msgLevel, member))
				continue;
			if (member->GetEffective(EFST_BASILICA, 0) != 0)
				continue;
			CITP* weapon = member->GetITPEquipedWeapon();
			if (weapon != NULL)
			{
				const unsigned short weaponType = weapon->GetType();
				if (weaponType == 8 || weaponType == 15)
					continue;
			}
			g_characterMgr.SendMsg(m_pc, member, CM_SETEFFECTIVE, EFST_ADRENALINE2, time,
				CPC::GetCategorySecondJob(member->m_characterInfo.job) == JT_BLACKSMITH ? data->data1 : data->data1 - 10,
				MSGpar::CVar());
			m_pc->NotifyUseSkill(SKID_BS_ADRENALINE2, *it, *it, 1, true);
		}
		break;
	}
	case SKID_KN_ONEHAND:
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		m_pc->SetEffective(EFST_ONEHANDQUICKEN, data->data2, data->data1, 0, 0, 1);
		m_pc->ResetEffective(EFST_ATTHASTE_POTION1, 0);
		m_pc->ResetEffective(EFST_ATTHASTE_POTION2, 0);
		m_pc->ResetEffective(EFST_ATTHASTE_POTION3, 0);
		break;
	case SKID_ITEM_ENCHANTARMS:
		m_pc->SetEffective(EFST_WEAPONPROPERTY, data->data1, data->data2, 0, 0, 1);
		break;
	case SKID_GS_GLITTERING:
		result = SK_GS_Glittering(data);
		break;
	case SKID_GS_ADJUSTMENT:
		result = SK_GS_Adjustment(data);
		break;
	case SKID_GS_INCREASING:
		result = SK_GS_Increasing(data);
		break;
	case SKID_GS_SINGLEACTION:
		SK_GS_SingleAction(data);
		return;
	case SKID_GS_SNAKEEYE:
		SK_GS_SnakeEye(data);
		return;
	case SKID_GS_DESPERADO:
		result = SK_GS_Desperado(data);
		break;
	case SKID_GS_GATLINGFEVER:
		SK_GS_GatlingFever(data);
		break;
	case SKID_NJ_TOBIDOUGU:
		SK_NJ_TobidoUgu(data);
		return;
	case SKID_NJ_TATAMIGAESHI:
		SK_NJ_TatamiGaeshi(data);
		break;
	case SKID_NJ_UTSUSEMI:
		result = SK_NJ_Utsusemi(data);
		break;
	case SKID_NJ_BUNSINJYUTSU:
		result = SK_NJ_BunsinJyutsu(data);
		break;
	case SKID_NJ_NINPOU:
		SK_NJ_NinPou(data);
		return;
	case SKID_NJ_KAENSIN:
		result = SK_NJ_KaenSin(data);
		break;
	case SKID_NJ_HYOUSYOURAKU:
		result = SK_NJ_HyouSyouRaku(data);
		break;
	case SKID_NJ_NEN:
		result = SK_NJ_Nen(data);
		break;
	case SKID_ALL_PARTYFLEE:
		result = SK_ALL_PARTYFLEE(data);
		break;
	case SKID_WZ_SIGHTBLASTER:
		SK_WZ_SightBlaster(data);
		break;
	case SKID_BS_GREED:
		SK_BS_Greed(data);
		break;
	case SKID_PR_REDEMPTIO:
		SK_PR_Redemtio(msgSP);
		break;
	case SKID_ALL_ODINS_RECALL:
		if (m_pc->IsItPossible(14))
		{
			result = 0;
			break;
		}
		m_pc->NotifyUseSkill(SKID_ALL_ODINS_RECALL, in_targetAID, pc->m_characterInfo.accountID, msgLevel, true);
		m_pc->BeginSkillPostDelay(SKID_ALL_ODINS_RECALL, msgLevel);
		m_pc->OnTeleportCharacter((int)m_pc->GetRestartMapName(), 0, 0);
		return;
	case SKID_BS_OVERTHRUST:
	{
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		int time = data->data1;
		if (m_pc->m_pcSkill.GetSkillLevel(SKID_BS_HILTBINDING, 1))
			time = data->data1 * 110 / 100;
		m_pc->SetEffective(EFST_OVERTHRUST, time, msgLevel, 0, 0, 0);
		for (std::list<unsigned long>::iterator it = m_pc->m_groupMember.begin(); it != m_pc->m_groupMember.end(); ++it)
		{
			if (*it == (unsigned long)pc->m_characterInfo.accountID)
				continue;
			CPC* member = (CPC*)g_characterMgr.FastFindCharacter(*it);
			if (member == NULL || !m_pc->IsMyArea(member, 18))
				continue;
			if (member->GetType() == PC_TYPE)
			{
				if (member->GetITPEquipedWeapon() == NULL)
					continue;
				if (member->GetEffective(EFST_BASILICA, 0) != 0)
					continue;
			}
			int memberLevel = 1;
			if (msgLevel > 0)
				memberLevel = (msgLevel + 1) / 2;
			if (member->GetType() == PC_TYPE && CPC::GetCategorySecondJob(member->m_characterInfo.job) == JT_BLACKSMITH)
			{
				if (member->GetEffective(EFST_OVERTHRUST, 0) == 0)
					CCharacterMgr::GetObj()->SendMsg(m_pc, member, CM_SETEFFECTIVE, EFST_OVERTHRUST, time, memberLevel, MSGpar::CVar());
			}
			else
			{
				CCharacterMgr::GetObj()->SendMsg(m_pc, member, CM_SETEFFECTIVE, EFST_OVERTHRUST, time, memberLevel, MSGpar::CVar());
			}
			if (member->GetEffective(EFST_OVERTHRUST, 0) != 0)
				m_pc->NotifyUseSkill(SKID_BS_OVERTHRUST, *it, *it, memberLevel, true);
		}
		break;
	}
	case SKID_BS_MAXIMIZE:
		if (m_pc->GetEffective(EFST_MAXIMIZE, 0) == 0)
		{
			m_pc->UpdateParameterValue(VAR_SP, -msgSP);
			m_pc->SetEffective(EFST_MAXIMIZE, 9999, msgLevel, 0, 0, 0);
		}
		else
		{
			m_pc->ResetEffective(EFST_MAXIMIZE, 0);
		}
		break;
	case SKID_AS_CLOAKING:
		if (m_pc->GetEffective(EFST_KG_KAGEHUMI, 0) != 0)
		{
			m_pc->SkillUseAck(SKID_AS_CLOAKING, 0, false, USESKILL_FAIL);
			return;
		}
		if (m_pc->GetEffective(EFST_CLOAKINGEXCEED, 0))
			m_pc->ResetEffectState(EFFECTSTATE_HIDING);
		if (m_pc->GetEffectState() & EFFECTSTATE_BURROW)
			m_pc->ResetEffectState(EFFECTSTATE_BURROW);
		m_pc->ResetEffective(EFST_HALLUCINATIONWALK, 0);
		if (m_pc->GetEffectState() & EFFECTSTATE_HIDING)
		{
			m_pc->ResetEffectState(EFFECTSTATE_HIDING);
		}
		else
		{
			if (m_pc->m_pcSkill.GetSkillLevel(SKID_AS_CLOAKING, 0) <= 2 && m_pc->IsMovableAround(1))
			{
				m_pc->SkillUseAck(SKID_AS_CLOAKING, 0, false, USESKILL_FAIL);
				return;
			}
			m_pc->UpdateParameterValue(VAR_SP, -msgSP);
			m_pc->SetEffectState(EFFECTSTATE_HIDING);
			m_pc->SetEffective(EFST_CLOAKING, 9999, data->data1, data->data2, 0, 0);
		}
		break;
	case SKID_AS_POISONREACT:
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		m_pc->SetEffective(EFST_POISONREACT, data->data3, data->data1, 1, 0, 0);
		break;
	case SKID_NV_FIRSTAID:
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		m_pc->UpdateParameterValue(VAR_HP, data->data1);
		break;
	case SKID_NV_TRICKDEAD:
		m_pc->NotifyUseSkill(SKID_NV_TRICKDEAD, in_targetAID, pc->m_characterInfo.accountID, msgLevel, true);
		if (m_pc->GetEffective(EFST_TRICKDEAD, 0) == 0)
		{
			m_pc->UpdateParameterValue(VAR_SP, -msgSP);
			m_pc->SetState(CHARACTER_STATE_DEAD);
			m_pc->SetEffective(EFST_TRICKDEAD, 9999, 1, 0, 0, 0);
		}
		else
		{
			m_pc->SetState(CHARACTER_STATE_STAND);
			m_pc->ResetEffective(EFST_TRICKDEAD, 0);
		}
		return;
	case SKID_SM_AUTOBERSERK:
		if (m_pc->GetEffective(EFST_AUTOBERSERK, 0))
			m_pc->ResetEffective(EFST_AUTOBERSERK, 0);
		else
			m_pc->SetEffective(EFST_AUTOBERSERK, 9999, 1, 0, 0, 1);
		break;
	case SKID_AC_MAKINGARROW:
		if (m_pc->m_lockCounter > 0)
			return;
		if (!m_pc->m_pcitemInventoryMgr.OnNotifyMakingArrowList())
			return;
		++m_pc->m_lockCounter;
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		break;
	case SKID_TF_BACKSLIDING:
	{
		m_pc->NotifyUseSkill(SKID_TF_BACKSLIDING, in_targetAID, pc->m_characterInfo.accountID, msgLevel, true);
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		if (pc->m_characterTimeInfo.DamageNoMotionTime == 0)
			pc->m_characterTimeInfo.DamageNoMotionTime = timeGetTime() + 200;
		PosInfo pos;
		m_pc->GetPushedPosition2(pc->m_pathInfo.m_moveInfo.xPos, pc->m_pathInfo.m_moveInfo.yPos,
			pc->m_pathInfo.m_moveInfo.dir, 5, pos);
		m_pc->OnMoveStop(pos.x, pos.y, 3, false);
		CheckSkillSpecialOption(SKID_TF_BACKSLIDING, m_pc, 0, 0);
		return;
	}
	case SKID_MC_CHANGECART:
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		break;
	case SKID_MG_ENERGYCOAT:
		m_pc->UpdateParameterValue(VAR_SP, -msgSP);
		m_pc->SetEffective(EFST_ENERGYCOAT, 300000, 1, 0, 0, 0);
		break;
	case SKID_RETURN_TO_ELDICASTES:
	case SKID_ALL_GUARDIAN_RECALL:
	case SKID_ALL_NIFLHEIM_RECALL:
	case SKID_ALL_PRONTERA_RECALL:
	case SKID_ALL_GLASTHEIM_RECALL:
	case SKID_ALL_THANATOS_RECALL:
	case SKID_ALL_LIGHTHALZEN_RECALL:
	{
		SK_ALL_MAPMOVE* info = (SK_ALL_MAPMOVE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(LOWORD(in_SKID));
		m_pc->NotifyUseSkill((unsigned short)in_SKID, in_targetAID, pc->m_characterInfo.accountID, msgLevel, true);
		m_pc->BeginSkillPostDelay((unsigned short)in_SKID, msgLevel);
		MAPMOVE_MSG msg;
		msg.type = 0;
		_snprintf_s(msg.mapName, sizeof(msg.mapName), _TRUNCATE, "%s", info->GetMapName(msgLevel).c_str());
		info->GetPos(msg.xPos, msg.yPos, msgLevel);
		CCharacterMgr::GetObj()->SendMsg(m_pc, m_pc, CM_MAPMOVE, (int)&msg, 0, 0, MSGpar::CVar());
		return;
	}
	case SKID_ECLAGE_RECALL:
		result = UseEclageRecall(m_pc);
		break;
	default:
		GetCharSkill()->OperSkillToChar(m_pc, m_pc, in_SKID, data);
		break;
	}

	if (result)
	{
		if (in_SKID == SKID_TF_HIDING || in_SKID == SKID_AS_CLOAKING)
			m_pc->NotifyUseSkill((unsigned short)in_SKID, in_targetAID, pc->m_characterInfo.accountID, -1, true);
		else
			m_pc->NotifyUseSkill((unsigned short)in_SKID, in_targetAID, pc->m_characterInfo.accountID, msgLevel, true);
		m_pc->BeginSkillPostDelay((unsigned short)in_SKID, msgLevel);
		CheckSkillSpecialOption(in_SKID, m_pc, 0, 0);
	}
	else
	{
		m_pc->SkillUseAck((unsigned short)in_SKID, 0, false, USESKILL_FAIL);
	}
}

// OFFSET: 0x004E8B97
// FUNCTION: fn_05300
int CPCBattle::SetEffectiveByTarotCard(CCharacter* in_target)
{
	int result = 0;
	int card = GetServerRandom(0, 20000) % 100;
	int type = in_target->GetType();
	if (card < 10)
	{
		int sp;
		in_target->GetParameterValue(VAR_SP, sp);
		in_target->UpdateParameterValue(VAR_SP, -sp);
		result = 1;
	}
	else if (card < 20)
	{
		if (type == PC_TYPE)
			static_cast<CPC*>(in_target)->m_pcBattle.SetMATKPercentInfo(SKID_CG_TAROTCARD, 30000, -50);
		else if (type == NPC_MOB_TYPE)
			static_cast<CNPC*>(in_target)->SetMATKPercentInfo(SKID_CG_TAROTCARD, 30000, -50);
		result = 2;
	}
	else if (card < 30)
	{
		if (type == PC_TYPE)
			static_cast<CPC*>(in_target)->ResetAllEffective(3);
		else if (type == NPC_MOB_TYPE)
			static_cast<CNpcMob*>(in_target)->ResetEffectiveByDispel();
		result = 3;
	}
	else if (card < 37)
	{
		ReflectDamage(in_target, 1000);
		if (type == PC_TYPE)
		{
			int item = GetServerRandom(0, 20000) % 3;
			if (item == 0)
				static_cast<CPC*>(in_target)->OnDamagedArmor();
			else if (item == 1)
				static_cast<CPC*>(in_target)->OnDamageEquipment(0x100);
			else
				static_cast<CPC*>(in_target)->OnDamageEquipment(0x20);
		}
		result = 4;
	}
	else if (card < 47)
	{
		if (type == PC_TYPE)
			static_cast<CPC*>(in_target)->m_pcBattle.SetATKPercentInfo(SKID_CG_TAROTCARD, 30000, -50);
		else if (type == NPC_MOB_TYPE)
			static_cast<CNPC*>(in_target)->SetATKPercentInfo(SKID_CG_TAROTCARD, 30000, -50);
		result = 5;
	}
	else if (card < 62)
	{
		in_target->UpdateParameterValue(VAR_HP, 2000);
		if (m_pc->IsItPossible(1))
		{
			if (type == PC_TYPE)
			{
				static_cast<CPC*>(in_target)->OnTeleportCharacter((int)"Random", 0, 0);
			}
			else if (type == NPC_MOB_TYPE)
			{
				int xPos;
				int yPos;
				m_pc->m_mapRes->GetRandomPos(xPos, yPos);
				MAPMOVE_MSG msg;
				strncpy(msg.mapName, m_pc->m_characterInfo.mapName, 16);
				msg.xPos = (short)xPos;
				msg.yPos = (short)yPos;
				msg.type = 0;
				CCharacterMgr::GetObj()->SendMsg(NULL, in_target, CM_MAPMOVE, (int)&msg, 3, 0, MSGpar::CVar());
			}
		}
		result = 6;
	}
	else if (card < 63)
	{
		SetEffectiveByTarotCard(in_target);
		SetEffectiveByTarotCard(in_target);
		result = 7;
	}
	else if (card < 69)
	{
		int effect = GetServerRandom(0, 20000) % 3;
		if (effect == 0)
		{
			int xPos;
			int yPos;
			in_target->GetParameterValue(VAR_CURXPOS, xPos);
			in_target->GetParameterValue(VAR_CURYPOS, yPos);
			CCharacterMgr::GetObj()->SendMsg(NULL, in_target, CM_MOVE_STOP, xPos, yPos, 1, MSGpar::CVar());
			CCharacterMgr::GetObj()->SendMsg(NULL, in_target, CM_SETEFFECTIVE, EFST_ANKLESNARE, 30000, 1, MSGpar::CVar());
		}
		else if (effect == 1)
			m_pc->SetHandicapState(BODY_FREEZING, in_target, 1000, 0, 0, 0, 0);
		else
			m_pc->SetHandicapState(BODY_STONECURSE, in_target, 1000, 0, 0, 0, 0);
		result = 8;
	}
	else if (card < 74)
	{
		m_pc->SetHandicapState(HEALTH_CURSE, in_target, 1000, 0, 0, 0, 0);
		m_pc->SetHandicapState(HEALTH_POISON, in_target, 1000, 0, 0, 0, 0);
		int _class;
		in_target->GetParameterValue(VAR_CLASS, _class);
		if (_class != 1)
		{
			int hp;
			int sp;
			in_target->GetParameterValue(VAR_HP, hp);
			in_target->GetParameterValue(VAR_SP, sp);
			in_target->UpdateParameterValue(VAR_HP, 1 - hp);
			in_target->UpdateParameterValue(VAR_SP, 1 - sp);
		}
		result = 9;
	}
	else if (card < 82)
	{
		m_pc->SetHandicapState(HEALTH_CONFUSION, in_target, 1000, 0, 30000, 0, 0);
		result = 10;
	}
	else if (card < 83)
	{
		ReflectDamage(in_target, 6666);
		if (type == PC_TYPE)
		{
			static_cast<CPC*>(in_target)->m_pcBattle.SetATKPercentInfo(SKID_CG_TAROTCARD, 30000, -50);
			static_cast<CPC*>(in_target)->m_pcBattle.SetMATKPercentInfo(SKID_CG_TAROTCARD, 30000, -50);
		}
		else if (type == NPC_MOB_TYPE)
		{
			static_cast<CNPC*>(in_target)->SetATKPercentInfo(SKID_CG_TAROTCARD, 30000, -50);
			static_cast<CNPC*>(in_target)->SetMATKPercentInfo(SKID_CG_TAROTCARD, 30000, -50);
		}
		m_pc->SetHandicapState(HEALTH_CURSE, in_target, 1000, 0, 0, 0, 0);
		result = 11;
	}
	else if (card < 85)
	{
		ReflectDamage(in_target, 4444);
		result = 12;
	}
	else if (card < 90)
	{
		m_pc->SetHandicapState(BODY_STUN, in_target, 1000, 0, 5000, 0, 0);
		result = 13;
	}
	else
	{
		if (type == PC_TYPE)
		{
			static_cast<CPC*>(in_target)->m_pcBattle.SetATKPercentInfo(SKID_CG_TAROTCARD, 30000, -20);
			static_cast<CPC*>(in_target)->m_pcBattle.SetMATKPercentInfo(SKID_CG_TAROTCARD, 30000, -20);
			static_cast<CPC*>(in_target)->m_pcBattle.SetDEFPercentInfo(SKID_CG_TAROTCARD, 30000, -20);
		}
		else if (type == NPC_MOB_TYPE)
		{
			static_cast<CNPC*>(in_target)->SetATKPercentInfo(SKID_CG_TAROTCARD, 30000, -20);
			static_cast<CNPC*>(in_target)->SetMATKPercentInfo(SKID_CG_TAROTCARD, 30000, -20);
			static_cast<CNPC*>(in_target)->SetDEFPercentInfo(SKID_CG_TAROTCARD, 30000, -20);
		}
		CCharacterMgr::GetObj()->SendMsg(NULL, in_target, CM_SETEFFECTIVE, EFST_TAROTCARD, 30000, 20, MSGpar::CVar());
		result = 14;
	}
	return result;
}

// OFFSET: 0x004E7F0F
// FUNCTION: fn_05273
int CPCBattle::SK_SM_Bash(MSG_TYPE4_FIVEDWORD* in_msg, SKILLATTACK_MSG* in_attack, CCharacter* in_target)
{
	const int SKLevel = (int)in_msg->data5;
	if (m_pc->SkillAttack(in_attack, in_msg->data1, in_msg->data2, false))
	{
		if (SKLevel > 5 && m_pc->m_pcSkill.GetSkillLevel(SKID_SM_FATALBLOW, 0) >= 1)
		{
			const float rate = m_pc->m_characterInfo.clevel / 50.0f
				* g_skillTypeInfoMgr.SendMsg(NULL, SKID_SM_FATALBLOW, SM_GETINFO_SKILL, SKLevel, 0, 0, MSGpar::CVar());
			m_pc->SetHandicapState(BODY_STUN, in_target, (int)rate, m_pc->GetAttackMotionTime(), 0, 0, 0);
		}
		return 1;
	}
	return 0;
}

// OFFSET: 0x004E7FD8
// FUNCTION: fn_05274
int CPCBattle::SK_TF_SprinkleSand(MSG_TYPE4_FIVEDWORD* in_msg, SKILLATTACK_MSG* in_attack, CCharacter* in_target)
{
	if (m_pc->SkillAttack(in_attack, in_msg->data1, in_msg->data2, false))
	{
		m_pc->SetHandicapState(HEALTH_BLIND, in_target, 200, m_pc->GetAttackMotionTime(), 0, 0, 0);
		return 1;
	}
	return 0;
}

// OFFSET: 0x004E8030
// FUNCTION: fn_05275
int CPCBattle::SK_TF_ThrowStone(MSG_TYPE4_FIVEDWORD* in_msg, SKILLATTACK_MSG* in_attack, CCharacter* in_target)
{
	m_pc->ConsumeItem(7049, 1, NULL, 0);
	in_attack->par1 = in_msg->data1;
	in_attack->msgtype = 1;
	if (m_pc->SkillAttack(in_attack, 100, 100, false))
	{
		if (in_target->GetType() == NPC_MOB_TYPE)
		{
			int _class;
			in_target->GetParameterValue(VAR_CLASS, _class);
			if (_class == 1 || _class == 2)
				return 1;
		}

		if (m_pc->SetHandicapState(BODY_STUN, in_target, 30, m_pc->GetAttackMotionTime(), 0, 0, 0) == 0)
			m_pc->SetHandicapState(HEALTH_BLIND, in_target, 30, m_pc->GetAttackMotionTime(), 0, 0, 0);

		return 1;
	}
	return 0;
}

// OFFSET: 0x004E6B35
// FUNCTION: fn_05249
void CPCBattle::SK_KN_ChargeATK(MSG_TYPE4_FIVEDWORD* in_msg, SKILLATTACK_MSG* in_attack, CCharacter* in_target)
{
	PosInfo targetPos;
	in_target->GetParameterValue(VAR_CURXPOS, targetPos.x);
	in_target->GetParameterValue(VAR_CURYPOS, targetPos.y);

	const MOVEINFO& moveInfo = m_pc->m_pathInfo.m_moveInfo;
	float square = (float)((moveInfo.xPos - targetPos.x) * (moveInfo.xPos - targetPos.x)
		+ (moveInfo.yPos - targetPos.y) * (moveInfo.yPos - targetPos.y));
	int distance = (int)sqrt(square);

	int percent;
	if (distance <= 3)
		percent = 100;
	else if (distance <= 6)
		percent = 200;
	else if (distance <= 9)
		percent = 300;
	else
		percent = (distance <= 12) ? 400 : 500;

	PosInfo pos;
	pos.x = moveInfo.xPos;
	pos.y = moveInfo.yPos;
	PosInfo movePos;
	int dir = m_pc->GetDirection(targetPos, pos);
	m_pc->GetForwardPosition(targetPos.x, targetPos.y, dir, 1, movePos);
	m_pc->OnMoveStop(movePos.x, movePos.y, 1, false);

	if (m_pc->SkillAttack(in_attack, percent, 100, false))
		m_pc->KnuckBack(in_target, (short)distance, 200, 1);
}

// OFFSET: 0x004E80F4
// FUNCTION: fn_05276
void CPCBattle::SK_WZ_SightBlaster(MSG_TYPE4_FIVEDWORD* in_msg)
{
	m_pc->UpdateParameterValue(VAR_SP, -in_msg->data4);
	m_pc->SetEffective(EFST_WZ_SIGHTBLASTER, in_msg->data2, in_msg->data1, in_msg->data3, 0, 1);
}

int CPCBattle::SK_BA_PangVoice(MSG_TYPE4_FIVEDWORD* in_msg, CCharacter* in_target)
{
	m_pc->UpdateParameterValue(VAR_SP, -in_msg->data4);
	m_pc->SetHandicapState(HEALTH_CONFUSION, in_target, in_msg->data1, 0, 0, 0, 0);
	m_pc->BeginSkillPostDelay(SKID_BA_PANGVOICE, in_msg->data5);
	return 1;
}

int CPCBattle::SK_DC_WinkCharm(MSG_TYPE4_FIVEDWORD* in_msg, CCharacter* in_target)
{
	int race;
	in_target->GetParameterValue(VAR_RACE, race);
	if (race != RACETYPE_HUMAN && race != RACETYPE_DEVIL && race != RACETYPE_ANGEL)
		return 0;

	m_pc->UpdateParameterValue(VAR_SP, -in_msg->data4);

	int level;
	in_target->GetParameterValue(VAR_CLEVEL, level);
	switch (in_target->GetType())
	{
	case PC_TYPE:
		if (m_pc->SetHandicapState(HEALTH_CONFUSION, in_target, in_msg->data2, 0, 0, 0, 0))
			in_target->SetEffective(EFST_DC_WINKCHARM, in_msg->data3, 1, 0, 0, 0);
		break;
	case NPC_MOB_TYPE:
	{
		int chance = m_pc->m_characterInfo.clevel - level + in_msg->data1;
		if (GetServerRandom(0, 20000) % 100 < chance)
		{
			COMMAND_QUEUE command;
			command.commandID = ATTACKED_IN;
			command.executionTime = timeGetTime();
			command.sender = m_pc->m_characterInfo.accountID;
			command.par1 = 0;
			command.par2 = 1;
			in_target->InsertCommand(&command);
			in_target->SetEffective(EFST_DC_WINKCHARM, in_msg->data3, command.sender, 0, 0, 0);
		}
		break;
	}
	}

	m_pc->BeginSkillPostDelay(SKID_DC_WINKCHARM, in_msg->data5);
	return 1;
}

// OFFSET: 0x004E60EF
// FUNCTION: fn_05237
int CPCBattle::SK_BS_Greed(MSG_TYPE4_FIVEDWORD* in_msg)
{
	greedItem.clear();
	m_pc->UpdateParameterValue(VAR_SP, -in_msg->data4);
	ProcessRegionSkill(SKID_BS_GREED, 2, NULL, 0, 0);
	for (std::vector<ITEMID>::iterator it = greedItem.begin(); it != greedItem.end(); ++it)
		m_pc->m_pcitemInventoryMgr.OnPickUpItem(*it);
	return 1;
}

// OFFSET: 0x004E3ECA
// FUNCTION: fn_05181
void CPCBattle::SK_PR_Redemtio(int in_SP)
{
	__int64 nextExp = g_expParameter.GetNextExp(m_pc->m_characterInfo.clevel, m_pc->m_characterInfo.job);
	if (m_pc->m_characterInfo.exp < nextExp / 100)
		return;

	m_pc->UpdateParameterValue(VAR_SP, in_SP);  // 0x4e3f1c: the cost is added, not taken (the original has it so)
	const int count = PartySkill(SKID_PR_REDEMPTIO, 14);
	if (count > 0)
	{
		m_pc->UpdateParameterValue(VAR_HP, 1 - m_pc->m_HPAmount);
		m_pc->UpdateParameterValue(VAR_SP, 1 - m_pc->m_SPAmount);
		if (count < 5)
		{
			float rate = 1.0f - count * 0.2f;
			// 0x4e3fd6: at most a million
			int loss = (int)(rate * (float)m_pc->m_characterInfo.exp / 100.0f);
			if (loss > 1000000)
				loss = 1000000;
			m_pc->UpdateParameterValue(VAR_EXP, -loss);
		}
	}
}

// OFFSET: 0x004E6CCC
// FUNCTION: fn_05251
int CPCBattle::SK_MO_KITranslation(MSG_TYPE4_FIVEDWORD* in_msg, CCharacter* in_target)
{
	if (in_target->GetType() != PC_TYPE)
		return 0;

	CPC* other = static_cast<CPC*>(in_target);
	if (CPC::GetCategoryThirdJob(other->m_characterInfo.job) == JT_SOUL_REAPER)  // the soul reapers
		return 0;
	int maxSpirits = other->GetEnableMaxNumSpirits(0);
	if (maxSpirits < 5)
		maxSpirits = 5;

	if (CPC::GetCategoryThirdJob(other->m_characterInfo.job) == 24)  // and the gunslingers
		return 0;
	if (!m_pc->IsMyPartyMember(other->GetAccountID()) || other->m_pcSkill.GetNumOfSpirits() >= maxSpirits)
		return 0;

	m_pc->UpdateParameterValue(VAR_SP, -in_msg->data4);
	m_pc->m_pcSkill.MinusSpirits(1);
	other->m_pcSkill.AddSpirits(1, 5);
	return 1;
}

// OFFSET: 0x004E6C76
// FUNCTION: fn_05250
int CPCBattle::SK_MO_Balkyoung(MSG_TYPE4_FIVEDWORD* in_msg, SKILLATTACK_MSG* in_attack, CCharacter* in_target)
{
	m_pc->UpdateParameterValue(VAR_HP, -10);
	if (m_pc->SkillAttack(in_attack, in_msg->data1, 100, false))
	{
		ProcessRegionSkill(SKID_MO_BALKYOUNG, 2, in_target, 0, 0);
		return 1;
	}
	return 0;
}

// OFFSET: 0x004E7CCE
// FUNCTION: fn_05270
int CPCBattle::SK_RG_CloseConfine(MSG_TYPE4_FIVEDWORD* in_msg, CCharacter* in_target)
{
	if (m_pc->GetEffective(EFST_RG_CCONFINE_M, 0))
	{
		int targetAID = m_pc->GetEffective(EFST_RG_CCONFINE_M, 1);
		m_pc->ResetEffective(EFST_RG_CCONFINE_M, 0);
		CCharacterMgr::GetObj()->SendMsg(m_pc, (unsigned long)targetAID, CM_RESETEFFECTIVE, EFST_RG_CCONFINE_S, 0, 0, MSGpar::CVar());
	}

	m_pc->UpdateParameterValue(VAR_SP, -in_msg->data4);
	CCharacterMgr::GetObj()->SendMsg(m_pc, in_target, CM_SETEFFECTIVE, EFST_RG_CCONFINE_S, in_msg->data3,
		m_pc->GetAccountID(), MSGpar::CVar());
	m_pc->SetEffective(EFST_RG_CCONFINE_M, in_msg->data3, in_msg->data1, in_target->GetAccountID(), 0, 1);
	return 1;
}

// OFFSET: 0x004E7DC7
// FUNCTION: fn_05271
void CPCBattle::SK_SA_CreateConverter(MSG_TYPE4_FIVEDWORD* in_msg)
{
	if (m_pc->m_lockCounter > 0)
		return;

	if (m_pc->m_pcitemInventoryMgr.OnNotifyMakingElementalList())
	{
		++m_pc->m_lockCounter;
		m_pc->UpdateParameterValue(VAR_SP, -in_msg->data4);
	}
}

// OFFSET: 0x004E7E1B
// FUNCTION: fn_05272
int CPCBattle::SK_SA_ElementalCHG(MSG_TYPE4_FIVEDWORD* in_msg, CCharacter* in_target)
{
	if (in_target->GetType() != NPC_MOB_TYPE)
		return 0;
	int _class;
	in_target->GetParameterValue(VAR_CLASS, _class);
	if (_class == 1)
		return 0;
	if (m_pc->ConsumeItem((ITEMID)in_msg->data3, 1, NULL, 0))
	{
		m_pc->UpdateParameterValue(VAR_SP, -in_msg->data4);
		int chance = m_pc->GetIntValue() / 2 + m_pc->GetDexValue() + in_msg->data2;
		if (GetServerRandom(0, 20000) % 1000 < chance)
		{
			int property;
			in_target->GetParameterValue(VAR_CURRENTSTATE, property);
			property = property / 20 * 20 + in_msg->data1;
			in_target->UpdateParameterValue(VAR_CURRENTSTATE, property);
			return 1;
		}
	}
	return 0;
}

// OFFSET: 0x004E6869
// FUNCTION: fn_05245
int CPCBattle::SK_GS_Glittering(MSG_TYPE4_FIVEDWORD* in_msg)
{
	short spirits = m_pc->m_pcSkill.GetNumOfSpirits();
	if (spirits >= 10 || m_pc->m_characterInfo.money < in_msg->data2)
		return 0;

	m_pc->UpdateParameterValue(VAR_MONEY, -in_msg->data2);
	if (m_pc->GetEffective(EFST_SOULLINK, 0) == 24)
	{
		m_pc->UpdateParameterValue(VAR_SP, -10);
		m_pc->m_pcSkill.AddSpirits(10 - spirits, 5);
	}
	else
	{
		m_pc->UpdateParameterValue(VAR_SP, -in_msg->data4);
		if (GetServerRandom(0, 20000) % 100 < in_msg->data1)
			m_pc->m_pcSkill.AddSpirits(1, 5);
		else if (0 >= m_pc->m_pcSkill.GetSkillLevel(SKID_RL_RICHS_COIN, 0) && spirits >= 1)  // a rebellion keeps its coins
			m_pc->m_pcSkill.MinusSpirits(1);
	}

	return 1;
}

// OFFSET: 0x004E66D2
// FUNCTION: fn_05243
int CPCBattle::SK_GS_Fling(MSG_TYPE4_FIVEDWORD* in_msg, CCharacter* in_target)
{
	int _class;
	in_target->GetParameterValue(VAR_CLASS, _class);
	if (_class != 1)
	{
		short spirits = m_pc->m_pcSkill.GetNumOfSpirits();
		if (spirits >= 1)
		{
			unsigned short count = (spirits > 5) ? 5 : spirits;
			m_pc->UpdateParameterValue(VAR_SP, -in_msg->data4);
			m_pc->m_pcSkill.MinusSpirits(count);
			in_target->OnMsg(m_pc, in_target, CM_SET_DEFPERCENT, SKID_GS_FLING, in_msg->data1, -5 * (short)count, MSGpar::CVar());

			SKILLATTACK_MSG attack;
			attack.SKID = SKID_GS_FLING;
			attack.targetAID = in_target->GetAccountID();
			attack.m_HitCount = 1;
			attack.m_SKLevel = (short)in_msg->data5;
			attack.skLevel = (short)in_msg->data5;
			attack.actionType = ACTION_SKILL;
			attack.m_Cell1 = (short)m_pc->m_pathInfo.m_moveInfo.xPos;
			attack.m_Cell2 = (short)m_pc->m_pathInfo.m_moveInfo.yPos;
			attack.par1 = m_pc->m_characterInfo.joblevel;
			attack.msgtype = 1;
			m_pc->SkillAttack(&attack, 100, 100, false);
			return 1;
		}
	}
	return 0;
}

// OFFSET: 0x004E61D9
// FUNCTION: fn_05239
int CPCBattle::SK_GS_BullsEye(MSG_TYPE4_FIVEDWORD* in_msg, SKILLATTACK_MSG* in_attack, CCharacter* in_target)
{
	int race;
	in_target->GetParameterValue(VAR_RACE, race);
	if (race != RACETYPE_ANIMAL && race != RACETYPE_HUMAN && in_target->GetType() != PC_TYPE)
		return m_pc->SkillAttack(in_attack, 100, 100, false);

	if (m_pc->SkillAttack(in_attack, in_msg->data1, 100, false))
	{
		int _class;
		in_target->GetParameterValue(VAR_CLASS, _class);
		if (GetServerRandom(0, 20000) % 1000 < 1 && _class != 1)
		{
			int hp;
			int sp;
			in_target->GetParameterValue(VAR_HP, hp);
			in_target->GetParameterValue(VAR_SP, sp);
			in_target->UpdateParameterValue(VAR_HP, 1 - hp);
			in_target->UpdateParameterValue(VAR_SP, 1 - sp);
		}

		return 1;
	}
	return 0;
}

int CPCBattle::SK_GS_MadnessCancel(MSG_TYPE4_FIVEDWORD* in_msg)
{
	if (m_pc->GetEffective(EFST_HEAT_BARREL, 0) != 0 || m_pc->GetEffective(EFST_P_ALTER, 0) != 0 ||
		m_pc->GetEffective(EFST_GS_ADJUSTMENT, 0) != 0 || m_pc->m_pcSkill.GetNumOfSpirits() < 4)
		return 0;

	m_pc->m_pcSkill.MinusSpirits(4);
	m_pc->UpdateParameterValue(VAR_SP, -in_msg->data4);
	m_pc->SetEffective(EFST_GS_MADNESSCANCEL, in_msg->data3, in_msg->data2, in_msg->data1, 0, 1);
	return 1;
}

// OFFSET: 0x004E6163
// FUNCTION: fn_05238
int CPCBattle::SK_GS_Adjustment(MSG_TYPE4_FIVEDWORD* in_msg)
{
	if (m_pc->m_pcSkill.GetNumOfSpirits() >= 2)  // Madness Canceler is the skill type's condition
	{
		m_pc->m_pcSkill.MinusSpirits(2);
		m_pc->UpdateParameterValue(VAR_SP, -in_msg->data4);
		m_pc->SetEffective(EFST_GS_ADJUSTMENT, in_msg->data3, 20, in_msg->data1, in_msg->data2, 1);
		return 1;
	}
	return 0;
}

// OFFSET: 0x004E69AC
// FUNCTION: fn_05246
int CPCBattle::SK_GS_Increasing(MSG_TYPE4_FIVEDWORD* in_msg)
{
	int count = g_skillTypeInfoMgr.SendMsg(NULL, SKID_GS_INCREASING, SM_GETINFO_SKILL, in_msg->data5, 0, 0, MSGpar::CVar());
	m_pc->m_pcSkill.MinusSpirits(count);
	m_pc->UpdateParameterValue(VAR_SP, -in_msg->data4);
	m_pc->SetEffective(EFST_GS_ACCURACY, in_msg->data3, in_msg->data1, in_msg->data2, 0, 1);
	return 1;
}


// OFFSET: 0x004E62BE
// FUNCTION: fn_05240
int CPCBattle::SK_GS_Cracker(MSG_TYPE4_FIVEDWORD* in_msg, CCharacter* in_target)
{
	if (in_target->IsTarget(m_pc, 0))
	{
		m_pc->UpdateParameterValue(VAR_SP, -in_msg->data4);
		m_pc->m_pcSkill.MinusSpirits(1);
		

		short distance = CCharacterMgr::GetObj()->GetDistance(m_pc, in_target);
		int percent = 200;
		if (distance <= 2)
			percent = 500;
		else if (distance <= 5)
			percent = 400;
		else if (distance <= 8)
			percent = 300;

		m_pc->SetHandicapState(BODY_STUN, in_target, percent, 0, 0, 0, 0);
		m_pc->ConsumeEquipedArrow(1);  // 0x4e636f: after the stun
		return 1;
	}
	return 0;
}

int CPCBattle::SK_GS_FullBuster(MSG_TYPE4_FIVEDWORD* in_msg, SKILLATTACK_MSG* in_attack)
{
	int result = m_pc->SkillAttack(in_attack, in_msg->data1, 100, false);
	int time = g_skillTypeInfoMgr.SendMsg(NULL, in_attack->SKID, SM_GETINFO_SKILL, in_msg->data5, 0, 0, MSGpar::CVar());
	m_pc->SetHandicapState(HEALTH_BLIND, m_pc, time, 0, 0, 0, 0);
	return result;
}

// OFFSET: 0x004E6A2C
// FUNCTION: fn_05247
void CPCBattle::SK_GS_SingleAction(MSG_TYPE4_FIVEDWORD* in_msg)
{
	switch ((int)in_msg->data4)
	{
	case 9:
		if ((int)in_msg->data5 >= 1)
			m_pc->m_characterInfo.hitPercent -= (int)in_msg->data1;
		break;
	case 13:
		m_pc->UpdateParameterValue(VAR_HITSUCCESSVALUE, -in_msg->data1);
		m_pc->UpdateParameterValue(VAR_ASPD, 0);
		break;
	default:
		m_pc->UpdateParameterValue(VAR_HITSUCCESSVALUE, in_msg->data1);
		m_pc->UpdateParameterValue(VAR_ASPD, 0);
		break;
	}
}

// OFFSET: 0x004E6A9D
// FUNCTION: fn_05248
void CPCBattle::SK_GS_SnakeEye(MSG_TYPE4_FIVEDWORD* in_msg)
{
	if ((int) in_msg->data4 != 9)
	{
		if ((int) in_msg->data4 != 13)
		{
			m_pc->UpdateParameterValue(VAR_HITSUCCESSVALUE, in_msg->data1);
			m_pc->UpdateParameterValue(VAR_PLUSATTRANGE, in_msg->data1);
		}
		else
		{
			m_pc->UpdateParameterValue(VAR_HITSUCCESSVALUE, -in_msg->data1);
			m_pc->UpdateParameterValue(VAR_PLUSATTRANGE, -in_msg->data1);
		}
	}
	else if ((int) in_msg->data5 >= 1)
	{
		m_pc->m_characterInfo.hitPercent -= in_msg->data1;
		m_pc->m_characterInfo.plusAttRange -= in_msg->data1;
	}
}

// OFFSET: 0x004E6557
// FUNCTION: fn_05242
int CPCBattle::SK_GS_Disarm(MSG_TYPE4_FIVEDWORD* in_msg, CCharacter* in_target)
{
	m_pc->UpdateParameterValue(VAR_SP, -in_msg->data4);

	SKILLATTACK_MSG attack;
	attack.SKID = SKID_GS_DISARM;
	attack.targetAID = in_target->GetAccountID();
	attack.actionType = ACTION_SKILL;
	attack.m_HitCount = 1;
	attack.m_SKLevel = (short)in_msg->data5;
	attack.skLevel = (short)in_msg->data5;
	attack.m_Cell1 = (short)m_pc->m_pathInfo.m_moveInfo.xPos;
	attack.m_Cell2 = (short)m_pc->m_pathInfo.m_moveInfo.yPos;
	if (m_pc->SkillAttack(&attack, 100, 100, false))
	{
		m_pc->ConsumeEquipedArrow(1);  // 0x4e65f8, 0x4e66c3: a miss takes the arrow too
		int percent = (int)in_msg->data1;
		int level;
		int agi;
		int luk;
		in_target->GetParameterValue(VAR_CLEVEL, level);
		in_target->GetParameterValue(VAR_AGI, agi);
		in_target->GetParameterValue(VAR_LUK, luk);
		percent += m_pc->m_characterInfo.clevel - percent * agi / 100 - luk - level;
		if (GetServerRandom(0, 20000) % 100 < percent)
		{
			int type = in_target->GetType();
			if (type == PC_TYPE)
			{
				CPC* other = static_cast<CPC*>(in_target);
				if (other->GetEquipItem(LOCATION_RARM))
				{
					other->m_pcitemInventoryMgr.TakeOffEquip(LOCATION_RARM);
					other->CheckWeaponState();
					CCharacterMgr::GetObj()->SendMsg(NULL, other, CM_SETEFFECTIVE, EFST_NOEQUIPWEAPON, 30000, 1, MSGpar::CVar());
				}
			}
			else if (type == NPC_MOB_TYPE)
			{
				static_cast<CNPC*>(in_target)->SetATKPercentInfo(SKID_GS_DISARM, 30000, -25);
			}
		}
	}
	else
		m_pc->ConsumeEquipedArrow(1);
	return 1;
}

int CPCBattle::SK_GS_PiercingShot(MSG_TYPE4_FIVEDWORD* in_msg, SKILLATTACK_MSG* in_attack, CCharacter* in_target)
{
	int percent = in_msg->data1;
	CITP* weapon = m_pc->GetITPEquipedWeapon();
	if (weapon != NULL && weapon->GetClass() == WPCLASS_GUN_RIFLE)
		percent = (in_attack->skLevel + 5) * 30;

	in_attack->par1 = m_pc->GetNormalAttackPower(in_target, 1, SKID_GS_PIERCINGSHOT, 0, 0, 1) * percent / 100;  // ASB7 0x45c1f3
	in_attack->msgtype = 1;
	if (m_pc->SkillAttack(in_attack, in_msg->data1, 100, false))
	{
		m_pc->SetHandicapState(HEALTH_BLOODING, in_target, in_msg->data2, 0, 0, 0, 0);
		return 1;
	}
	return 0;
}

// OFFSET: 0x004E6382
// FUNCTION: fn_05241
int CPCBattle::SK_GS_Desperado(MSG_TYPE4_FIVEDWORD* in_msg)
{
	CMapRes* mapRes = m_pc->m_mapRes;
	if (mapRes == NULL)
		return 0;

	if (!m_pc->IsSkillEnable(SKID_GS_DESPERADO, in_msg->data5, m_pc))
		return 0;

	const int msgRange = (int)in_msg->data1;
	const int msgSP = (int)in_msg->data4;
	const int msgLevel = (int)in_msg->data5;
	m_pc->UpdateParameterValue(VAR_SP, -msgSP);
	m_pc->ConsumeEquipedArrow((unsigned short)in_msg->data3);
	unsigned int groupID = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	for (int i = 0; i < in_msg->data3; ++i)
	{
		CSkill* skill =
		CCharacterMgr::GetObj()->CreateSkill2(groupID,
			GetServerRandom(0, 20000) % msgRange - msgRange / 2 + m_pc->m_pathInfo.m_moveInfo.xPos,
			GetServerRandom(0, 20000) % msgRange - msgRange / 2 + m_pc->m_pathInfo.m_moveInfo.yPos,
			mapRes, 134, m_pc->m_characterInfo.accountID, timeGetTime() + 10000, (short)msgLevel,
			SKID_GS_DESPERADO, i + 1, 0, 0, -1);
		if (skill != NULL)
		{
			const int bonus = m_pc->GetEffective(EFST_FALLEN_ANGEL, 0);
			if (bonus > 0)
				skill->SetInstantVar(CInstantVar::GS_DESPERADO_BONUS, bonus);
		}
	}

	m_pc->ResetEffective(EFST_FALLEN_ANGEL, 0);
	m_pc->SetEffective(EFST_NOEQUIPWEAPON, 2000, 1, 0, 0, 0);
	return 1;
}

// OFFSET: 0x004E67F7
// FUNCTION: fn_05244
void CPCBattle::SK_GS_GatlingFever(MSG_TYPE4_FIVEDWORD* in_msg)
{
	m_pc->UpdateParameterValue(VAR_SP, -(int)in_msg->data4);
	if (m_pc->GetEffective(EFST_GS_GATLINGFEVER, 0) == 0)
		m_pc->SetEffective(EFST_GS_GATLINGFEVER, in_msg->data3, in_msg->data2, in_msg->data1, in_msg->data5, 1);
	else
		m_pc->ResetEffective(EFST_GS_GATLINGFEVER, 0);
}

// OFFSET: 0x004E7B97
// FUNCTION: fn_05267
void CPCBattle::SK_NJ_TobidoUgu(MSG_TYPE4_FIVEDWORD* in_msg)
{
	switch ((int)in_msg->data4)
	{
	case 9:
		m_pc->m_characterInfo.plusAttRange -= in_msg->data1;
		break;
	case 13:
		m_pc->m_characterInfo.plusAttRange -= in_msg->data1;
		break;
	default:
		m_pc->m_characterInfo.plusAttRange += in_msg->data1;
		break;
	}
}

// OFFSET: 0x004E7722
// FUNCTION: fn_05262
void CPCBattle::SK_NJ_NinPou(MSG_TYPE4_FIVEDWORD* in_msg)
{
	m_pc->m_fvarPassiveSKSPRecovery.Set(SKID_NJ_NINPOU, in_msg->data1, in_msg->data2);
}

// OFFSET: 0x004E793D
// FUNCTION: fn_05265
int CPCBattle::SK_NJ_Syuriken(MSG_TYPE4_FIVEDWORD* in_msg, SKILLATTACK_MSG* in_attack, CCharacter* in_target)
{
	short arrowATK = 0;
	IVItItem* arrow = m_pc->m_pcitemInventoryMgr.GetEquipedArrow();
	if (arrow != NULL)
	{
		CITP* itp = g_itpMgr.GetITP(arrow->GetID());
		if (itp != NULL)
			itp->GetAttackValue(arrowATK);
	}

	arrowATK += g_skillTypeInfoMgr.SendMsg(NULL, SKID_NJ_TOBIDOUGU, SM_GETINFO_SKILL,
		m_pc->m_pcSkill.GetSkillLevel(SKID_NJ_TOBIDOUGU, 0), 0, 0, MSGpar::CVar());
	const __int64 atk = m_pc->GetNormalAttackPower(in_target, 1, SKID_NJ_SYURIKEN, 0, 0, 1) + arrowATK;
	const __int64 damage = atk - m_pc->GetModifiedTargetTotalDEF(in_target);
	in_attack->par1 = damage + in_msg->data1;
	in_attack->msgtype = 1;
	return m_pc->SkillAttack(in_attack, 100, 100, false);
}

// OFFSET: 0x004E75C2
// FUNCTION: fn_05260
int CPCBattle::SK_NJ_Kunai(MSG_TYPE4_FIVEDWORD* in_msg, SKILLATTACK_MSG* in_attack, CCharacter* in_target)
{
	short arrowATK = 0;
	int property = PROPERTY_NOTHING;
	IVItItem* arrow = m_pc->m_pcitemInventoryMgr.GetEquipedArrow();
	if (arrow != NULL)
	{
		CITP* itp = g_itpMgr.GetITP(arrow->GetID());
		if (itp != NULL)
		{
			itp->GetAttackValue(arrowATK);
			property = itp->GetProperty();
		}
	}

	__int64 damage = (m_pc->GetNormalAttackPower(in_target, 2, 1, SKID_NJ_KUNAI, in_attack->skLevel, 0, true) + arrowATK) * in_msg->data1 / 100;
	damage -= m_pc->GetModifiedTargetTotalDEF(in_target);
	in_attack->par1 = damage;
	in_attack->msgtype = 1;
	in_attack->Property = (char)property;
	return m_pc->SkillAttack_Manual(in_attack, 100, 100);
}

// OFFSET: 0x004E7C28
// FUNCTION: fn_05269
int CPCBattle::SK_NJ_ZenyNage(MSG_TYPE4_FIVEDWORD* in_msg, SKILLATTACK_MSG* in_attack, CCharacter* in_target)
{
	int zeny = GetServerRandom(in_msg->data1, in_msg->data2);
	m_pc->UpdateParameterValue(VAR_MONEY, -zeny);
	in_attack->msgtype = 1;
	in_attack->par1 = zeny;
	if (m_pc->IsItPossible(0))
		in_attack->par1 /= 3;

	int _class;
	in_target->GetParameterValue(VAR_CLASS, _class);
	if (_class == 1)
		in_attack->par1 /= 2;

	return m_pc->SkillAttack(in_attack, 100, 100, false);
}

// OFFSET: 0x004E7A1B
// FUNCTION: fn_05266
void CPCBattle::SK_NJ_TatamiGaeshi(MSG_TYPE4_FIVEDWORD* in_msg)
{
	CMapRes* mapRes = m_pc->m_mapRes;
	if (mapRes == NULL)
		return;

	const int spCost = (int)in_msg->data4;
	const int level = (int)in_msg->data5;
	m_pc->UpdateParameterValue(VAR_SP, -spCost);
	const int range = (int)in_msg->data2;
	unsigned int groupID = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	for (int x = -range; x <= range; ++x)
	{
		for (int y = -range; y <= range; ++y)
		{
			if (x == 0 && y == 0)
				continue;
			if (x != 0 && y != 0)
				continue;
			CCharacterMgr::GetObj()->CreateSkill2(groupID, m_pc->m_pathInfo.m_moveInfo.xPos + x,
					m_pc->m_pathInfo.m_moveInfo.yPos + y, mapRes, 188, m_pc->m_characterInfo.accountID,
					timeGetTime() + 500, level, SKID_NJ_TATAMIGAESHI, 1, 0, 0, -1);
		}
	}

	CCharacterMgr::GetObj()->CreateSkill2(groupID, m_pc->m_pathInfo.m_moveInfo.xPos, m_pc->m_pathInfo.m_moveInfo.yPos,
		mapRes, 133, m_pc->m_characterInfo.accountID, timeGetTime() + 3000, 1, SKID_AL_PNEUMA, 1, 0, 0, -1);  // 0x4e7b79
}

// OFFSET: 0x004E74A8
// FUNCTION: fn_05258
int CPCBattle::SK_NJ_KasumiKiri(MSG_TYPE4_FIVEDWORD* in_msg, SKILLATTACK_MSG* in_attack, CCharacter* in_target)
{
	if (m_pc->SkillAttack(in_attack, in_msg->data1, 100, false))
	{
		m_pc->SetEffective(EFST_HIDING, in_msg->data2, 1, 0, 0, 0);
		m_pc->SetEffectStateTimeInfo(in_msg->data2, 2);
		return 1;
	}
	return 0;
}

// OFFSET: 0x004E7747
// FUNCTION: fn_05263
void CPCBattle::SK_NJ_ShadowJump(MSG_TYPE5_SIXDWORD* in_msg)
{
	const int xPos = (int)in_msg->data1;
	const int yPos = (int)in_msg->data2;
	m_pc->UpdateParameterValue(VAR_SP, -(int)in_msg->data5);
	if (m_pc->m_mapRes->IsMovableCell(xPos, yPos)
		&& m_pc->m_mapRes->IsEmptyPos(m_pc->GetAccountID(), xPos, yPos))
	{
		m_pc->OnMoveStop(xPos, yPos, 1, false);
		m_pc->SetEffectStateTimeInfo(0, 2);
	}
}

// OFFSET: 0x004E750B
// FUNCTION: fn_05259
int CPCBattle::SK_NJ_KiriKage(MSG_TYPE4_FIVEDWORD* in_msg, SKILLATTACK_MSG* in_attack, CCharacter* in_target)
{
	CMapRes* mapRes = m_pc->m_mapRes;
	if (mapRes == NULL)
		return 0;

	PosInfo pos;
	in_target->GetParameterValue(VAR_CURXPOS, pos.x);
	in_target->GetParameterValue(VAR_CURYPOS, pos.y);
	mapRes->GetRandomPosByRange(pos.x, pos.y, 2, 2, 0);
	m_pc->OnMoveStop(pos.x, pos.y, 1, false);
	m_pc->SetEffectStateTimeInfo(0, 2);
	return m_pc->SkillAttack(in_attack, in_msg->data1, 100, false);
}

// OFFSET: 0x004E7BD4
// FUNCTION: fn_05268
int CPCBattle::SK_NJ_Utsusemi(MSG_TYPE4_FIVEDWORD* in_msg)
{
	m_pc->UpdateParameterValue(VAR_SP, -in_msg->data4);
	m_pc->SetEffective(EFST_NJ_UTSUSEMI, in_msg->data2, in_msg->data1 + 1, 0, 0, 1);
	return 1;
}

// OFFSET: 0x004E6EBF
// FUNCTION: fn_05253
int CPCBattle::SK_NJ_BunsinJyutsu(MSG_TYPE4_FIVEDWORD* in_msg)
{
	m_pc->UpdateParameterValue(VAR_SP, -in_msg->data4);
	if (m_pc->ConsumeItem(7524, 1, NULL, 0))
	{
		m_pc->SetEffective(EFST_NJ_BUNSINJYUTSU, in_msg->data2, in_msg->data1 + 1, 0, 0, 1);
		m_pc->ResetEffective(EFST_NJ_NEN, 0);
		return 1;
	}
	return 0;
}

// OFFSET: 0x004E735C
// FUNCTION: fn_05257
int CPCBattle::SK_NJ_KaenSin(MSG_TYPE4_FIVEDWORD* in_msg)
{
	CMapRes* mapRes = m_pc->m_mapRes;
	if (mapRes == NULL)
		return 0;

	m_pc->UpdateParameterValue(VAR_SP, -in_msg->data4);
	m_pc->ConsumeItem(7521, 1, NULL, 0);
	m_pc->m_pcSkill.DestroyPlayingSkill();
	const int level = (int)in_msg->data5;
	const MOVEINFO& moveInfo = m_pc->m_pathInfo.m_moveInfo;
	unsigned int groupID = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	for (int x = -2; x <= 2; ++x)
	{
		for (int y = -2; y <= 2; ++y)
		{
			if (x == 0 && y == 0)
				continue;

			CSkill* skill = CCharacterMgr::GetObj()->CreateSkill2(groupID, moveInfo.xPos + x,
				moveInfo.yPos + y, mapRes, 189, m_pc->m_characterInfo.accountID,
				timeGetTime() + in_msg->data1, level, SKID_NJ_KAENSIN, in_msg->data2, 0, 0, -1);
			if (skill != NULL)
				m_pc->m_pcSkill.AddPlayingSkill(skill->GetAccountID(), x, y);
		}
	}

	return 1;
}

// OFFSET: 0x004E6D96
// FUNCTION: fn_05252
int CPCBattle::SK_NJ_BakuenRyu(MSG_TYPE4_FIVEDWORD* in_msg, CCharacter* in_target)
{
	CMapRes* mapRes = m_pc->m_mapRes;
	if (mapRes != NULL)
	{
		m_pc->UpdateParameterValue(VAR_SP, -in_msg->data4);
		if (m_pc->ConsumeItem(7521, 1, NULL, 0))
		{
			int xPos;
			int yPos;
			in_target->GetParameterValue(VAR_CURXPOS, xPos);
			in_target->GetParameterValue(VAR_CURYPOS, yPos);
			const int level = (int)in_msg->data5;
			const int range = (int)in_msg->data1;
			unsigned int groupID = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
			for (int x = -range; x <= range; ++x)
			{
				for (int y = -range; y <= range; ++y)
				{
					CCharacterMgr::GetObj()->CreateSkill2(groupID, xPos + x, yPos + y, mapRes, 134,
						m_pc->m_characterInfo.accountID, timeGetTime() + 250, level, SKID_NJ_BAKUENRYU, 1, 0,
						0, -1);
				}
			}

			return 1;
		}
	}
	return 0;
}

// OFFSET: 0x004E7085
// FUNCTION: fn_05255
int CPCBattle::SK_NJ_HyousenSou(MSG_TYPE4_FIVEDWORD* in_msg, SKILLATTACK_MSG* in_attack)
{
	int percent = 70;
	CCharacter* target = CCharacterMgr::GetObj()->FindCharacter(in_attack->targetAID, UNKNOWN_TYPE);
	if (target != NULL && target->IsActor() == true && target->GetEffective(EFST_NJ_SUITON, 0))
		percent = g_skillTypeInfoMgr.SendMsg(NULL, SKID_NJ_HYOUSENSOU, SM_GETINFO_SKILL, in_msg->data5, 0, 0, MSGpar::CVar()) + 70;

	int spirits = (m_pc->m_pcSkill.GetSpiritsType() == 1) ? m_pc->m_pcSkill.m_charmsTime.size() : 0;
	m_pc->SkillAttack(in_attack, percent + spirits * 5, 100, false);
	return 1;
}

// OFFSET: 0x004E77DC
// FUNCTION: fn_05264
void CPCBattle::SK_NJ_SuiTon(MSG_TYPE5_SIXDWORD* in_msg)
{
	const int msgX = (int)in_msg->data1;
	const int msgY = (int)in_msg->data2;
	const int msgRange = (int)in_msg->data3;
	const int msgTime = (int)in_msg->data4;
	const int msgSP = (int)in_msg->data5;
	const int msgLevel = (int)in_msg->data6;
	if (!m_pc->ConsumeItem(7522, 1, NULL, 0))
		return;

	m_pc->UpdateParameterValue(VAR_SP, -msgSP);
	m_pc->m_pcSkill.DestroyPlayingSkill();
	unsigned int groupID = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	for (int x = -msgRange; x <= msgRange; ++x)
	{
		for (int y = -msgRange; y <= msgRange; ++y)
		{
			CSkill* skill = CCharacterMgr::GetObj()->CreateSkill2(groupID, msgX + x, msgY + y,
				m_pc->m_mapRes, 187, m_pc->GetAccountID(), timeGetTime() + msgTime, (short)msgLevel,
				SKID_NJ_SUITON, 1, 0, 0, -1);
			if (skill != NULL)
				m_pc->m_pcSkill.AddPlayingSkill(skill->GetAccountID(), x, y);
		}
	}
}

// OFFSET: 0x004E6F45
// FUNCTION: fn_05254
int CPCBattle::SK_NJ_HyouSyouRaku(MSG_TYPE4_FIVEDWORD* in_msg)
{
	CMapRes* mapRes = m_pc->GetMapRes();
	if (mapRes != NULL)
	{
		const MOVEINFO& moveInfo = m_pc->m_pathInfo.m_moveInfo;
	const int msgRange = (int)in_msg->data3;
	const int msgSP = (int)in_msg->data4;
	const int msgLevel = (int)in_msg->data5;
		if (m_pc->ConsumeItem(7522, 1, NULL, 0))
		{
			m_pc->UpdateParameterValue(VAR_SP, -msgSP);
			unsigned int groupID = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
			for (int x = -msgRange; x <= msgRange; ++x)
			{
				for (int y = -msgRange; y <= msgRange; ++y)
				{
					if (x == 0 && y == 0)
						continue;

					CCharacterMgr::GetObj()->CreateSkill2(groupID, moveInfo.xPos + x,
						moveInfo.yPos + y, mapRes, 134, m_pc->GetAccountID(), timeGetTime() + 200,
						(short)msgLevel, SKID_NJ_HYOUSYOURAKU, 1, 0, 0, -1);
				}
			}

			return 1;
		}
	}
	return 0;
}

// OFFSET: 0x004E769F
// FUNCTION: fn_05261
int CPCBattle::SK_NJ_Nen(MSG_TYPE4_FIVEDWORD* in_msg)
{
	const int spCost = (int)in_msg->data4;
	int cost = m_pc->GetMaxHP() * 5 / 100;
	if (m_pc->m_HPAmount >= cost)
	{
		m_pc->UpdateParameterValue(VAR_HP, -cost);
		m_pc->UpdateParameterValue(VAR_SP, -spCost);
		m_pc->SetEffective(EFST_NJ_NEN, in_msg->data1, in_msg->data2, 0, 0, 1);
		return 1;
	}
	return 0;
}

// OFFSET: 0x004E7122
// FUNCTION: fn_05256
int CPCBattle::SK_NJ_Issen(MSG_TYPE4_FIVEDWORD* in_msg, SKILLATTACK_MSG* in_attack, CCharacter* in_target)
{
	const int level = (int)in_msg->data5;
	PosInfo targetPos;
	in_target->GetParameterValue(VAR_CURXPOS, targetPos.x);
	in_target->GetParameterValue(VAR_CURYPOS, targetPos.y);

	PosInfo pos;
	pos.x = m_pc->m_pathInfo.m_moveInfo.xPos;
	pos.y = m_pc->m_pathInfo.m_moveInfo.yPos;
	PosInfo newPos;
	m_pc->GetPushedPosition(pos, targetPos, 2, newPos);

	int bunsin = m_pc->GetEffective(EFST_NJ_BUNSINJYUTSU, 0);
	// 0x4e71ca: the product is a 32-bit one and can overflow; the sums after it are in 64 bits
	int attack = m_pc->GetNormalAttackPower(in_target, 1, SKID_NJ_ISSEN, 0, 0, 1);
	int hp = m_pc->m_HPAmount;
	__int64 damage = hp * attack * level / m_pc->GetMaxHP() + hp;
	in_attack->par1 = bunsin * damage / 5 + damage;
	const int skillPercent = GetDamagePercent_SKID(SKID_NJ_ISSEN, 1);
	if (skillPercent > 0)
		in_attack->par1 = (__int64)(in_attack->par1 * skillPercent / 100.0 + in_attack->par1);
	in_attack->par1 -= m_pc->GetModifiedTargetTotalDEF(in_target);
	in_attack->m_HitCount = (short)(bunsin + 1);
	in_attack->m_Flag = 1;
	in_attack->msgtype = 1;

	int _class;
	in_target->GetParameterValue(VAR_CLASS, _class);
	if (_class == 1)
		in_attack->par1 /= 2;

	m_pc->SkillAttack(in_attack, 100, 100, false);
	m_pc->OnMoveStop(newPos.x, newPos.y, 1, false);

	int maxHP;
	m_pc->GetParameterValue(VAR_MAXHP, maxHP);
	m_pc->m_HPAmount = maxHP / 100;
	m_pc->UpdateParameterValue(VAR_HP, 0);
	m_pc->ResetEffective(EFST_NJ_NEN, 0);
	return 1;
}

// OFFSET: 0x004E4E6D
// FUNCTION: fn_05201
void CPCBattle::ProcessRegionSkill(int in_SKID, short in_range, CCharacter* in_except, int in_par1, int in_par2)
{
	CPC* pc = m_pc;
	PosInfo pos;
	if (pc->m_mapRes == NULL)
		return;

	NEIGHBORHOOD_SECTION sections = { NULL, NULL, NULL, NULL };
	int range = in_range;
	pc->m_mapRes->GetNeighborhoodSections(pc->m_pathInfo.m_moveInfo.xPos, pc->m_pathInfo.m_moveInfo.yPos,
		range, &sections);

	short count = 0;
	for (int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter *> *charList = sections.section[i];
		if (!charList)
			continue;

		for (std::vector<CCharacter *>::iterator it = charList->begin(); it != charList->end(); )
		{
			std::vector<CCharacter *>::iterator cur = it++;
			CCharacter* ch = *cur;
			if (ch == NULL || ch == in_except || ch == m_pc)
				continue;

			int type = ch->GetType();
			if (type != PC_TYPE && type != NPC_MOB_TYPE && type != ITEM_TYPE)
				continue;

			ch->GetParameterValue(VAR_CURXPOS, pos.x);
			ch->GetParameterValue(VAR_CURYPOS, pos.y);
			if (abs(pc->m_pathInfo.m_moveInfo.xPos - pos.x) > range || abs(pc->m_pathInfo.m_moveInfo.yPos - pos.y) > range)
				continue;

			switch (in_SKID)
			{
			case SKID_AL_CRUCIS:
				if (type == NPC_MOB_TYPE)
				{
					int race;
					ch->GetParameterValue(VAR_RACE, race);
					if (ch->IsRightProperty(PROPERTY_UNDEAD) || race == RACETYPE_DEVIL)
					{
						int level;
						ch->GetParameterValue(VAR_CLEVEL, level);
						const int chance = m_pc->m_characterInfo.clevel - level + in_par2;
						if (GetServerRandom(0, 20000) % 100 < chance)
							CCharacterMgr::GetObj()->SendMsg(m_pc, ch, CM_DECDEF_NPC, in_par1, 0, 0, MSGpar::CVar());
					}
				}
				break;
			case SKID_MB_PETPITCHER:
				if (type == ITEM_TYPE)
				{
					CNpcPet* pet = m_pc->GetMyPetObject();
					if (pet == NULL)
						return;

					pet->ModifyLocation(pos.x, pos.y);
					m_pc->m_pcitemInventoryMgr.OnPickUpItem(ch->GetAccountID());
					return;
				}
				break;
			case SKID_MB_B_GATHERING:
				if (type == PC_TYPE)
				{
					int hp;
					ch->GetParameterValue(VAR_HP, hp);
					if (hp >= 10)
					{
						ch->UpdateParameterValue(VAR_HP, -1);
						ch->OnShowEffect(653);
						++count;
					}
				}
				break;
			case SKID_MB_M_GATHERING:
				if (type == PC_TYPE)
				{
					int sp;
					ch->GetParameterValue(VAR_SP, sp);
					if (sp >= 10)
					{
						ch->UpdateParameterValue(VAR_SP, -1);
						ch->OnShowEffect(654);
						++count;
					}
				}
				break;
			case SKID_DE_PSP:
				if (type == PC_TYPE)
				{
					CPC* other = static_cast<CPC*>(ch);
					other->NotifyRecoveryValue2(VAR_SP, in_par1, other->GetMaxSP());
					return;
				}
				break;
			case SKID_BS_GREED:
				if (type == ITEM_TYPE)
					greedItem.push_back((ITEMID)ch->GetAccountID());
				break;
			case SKID_MO_BALKYOUNG:
				if (ch->IsTarget(m_pc, 0) != 0)
				{
					m_pc->KnuckBack(ch, 5, 550, 1);
					m_pc->SetHandicapState(BODY_STUN, ch, 700, 550, 0, 0, 0);
				}
				break;
			case SKID_AB_ORATIO:
			{
				int isMagicImmune;
				if (ch->IsTarget(m_pc, 0))
				{
					isMagicImmune = 0;
					ch->GetParameterValue(VAR_ISMAGICIMMUNE, isMagicImmune);
					if (isMagicImmune == 0 && ch->GetEffective(EFST_ORATIO, 0) <= 0)
					{
						static SK_AB_ORATIO* cpSK_AB_ORATIO =
							(SK_AB_ORATIO*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_AB_ORATIO);
						if (GetServerRandom(0, 20000) % 100 < cpSK_AB_ORATIO->GetApplyRatio(in_par1) && ch->GetEffective(EFST_ONAIR, 0) == 0)
							ch->SetEffective(EFST_ORATIO, cpSK_AB_ORATIO->GetLifeTime(in_par1), in_par1, 0, 0, 0);
					}
				}
				break;
			}
			}
		}
	}

	if (count > 0)
	{
		switch (in_SKID)
		{
		case SKID_MB_B_GATHERING:
			{
				const int amount = m_pc->GetMaxHP() * in_par1 / 1000 * count;
				m_pc->NotifyRecoveryValue2(VAR_HP, amount, m_pc->GetMaxHP());
			}
			break;
		case SKID_MB_M_GATHERING:
			{
				const int amount = m_pc->GetMaxSP() * in_par1 / 1000 * count;
				m_pc->NotifyRecoveryValue2(VAR_SP, amount, m_pc->GetMaxSP());
			}
			break;
		}
	}
}

// OFFSET: 0x004E41A2
// FUNCTION: fn_05186
int CPCBattle::PartySkill(int in_SKID, short in_range)
{
	int count = 0;
	for (std::list<unsigned long>::iterator it = m_pc->m_groupMember.begin(); it != m_pc->m_groupMember.end(); ++it)
	{
		CCharacter* member = CCharacterMgr::GetObj()->FastFindCharacter(*it);
		if (member == NULL || member == m_pc || member->GetType() != PC_TYPE)
			continue;

		if (!m_pc->IsMyArea(member, in_range))
			continue;

		if (in_SKID == SKID_PR_REDEMPTIO && member->GetState() == CHARACTER_STATE_DEAD)
		{
			static_cast<CPC*>(member)->OnResurrection(50, 0);
			member->OnShowEffect(140);
			member->OnShowEffect(77);
			++count;
		}
	}

	return count;
}

// OFFSET: 0x004E6020
// FUNCTION: fn_05236
int CPCBattle::SK_ALL_PARTYFLEE(MSG_TYPE4_FIVEDWORD* in_msg)
{
	const int level = (int)in_msg->data5;
	for (std::list<unsigned long>::iterator it = m_pc->m_groupMember.begin(); it != m_pc->m_groupMember.end(); ++it)
	{
		CCharacter* member = CCharacterMgr::GetObj()->FindCharacter(*it, PC_TYPE);
		if (member == NULL || !m_pc->IsMyArea(member, 18))
			continue;

		int isMagicImmune;
		member->GetParameterValue(VAR_ISMAGICIMMUNE, isMagicImmune);
		if (isMagicImmune == 0)
		{
			int basilica = EFST_BASILICA;
			basilica = member->GetEffective(basilica, 0);
			if (basilica == 0)
			{
				member->SetEffective(EFST_PARTYFLEE, 300000, 10, 0, 0, 0);
				m_pc->NotifyUseSkill(SKID_ALL_PARTYFLEE, *it, *it, level, true);
			}
		}
	}

	return 1;
}

// OFFSET: 0x004E5FDE
// FUNCTION: fn_05235
int CPCBattle::SK_ALL_ANGEL_PROTECT(MSG_TYPE4_FIVEDWORD* in_msg, CCharacter* in_target)
{
	if (in_target == m_pc)
		return 0;
	if (in_target->GetType() != PC_TYPE)
		return 0;

	in_target->SetEffective(EFST_ANGEL_PROTECT, 600000, 1, 0, 0, 0);
	return 1;
}

// OFFSET: 0x004DBAC1
// FUNCTION: fn_05110
int CPCBattle::ALL_SONKRAN(const MSG_TYPE4_FIVEDWORD& in_msg, CCharacter* in_target)
{
	int amount = GetServerRandom(0, 20000) % 1000 + 1;
	m_pc->UpdateParameterValue(VAR_SP, -in_msg.data4);
	CCharacterMgr::GetObj()->SendMsg(m_pc, in_target, CM_HEAL_HP, amount, 0, 0, MSGpar::CVar());
	return 1;
}

// FOLDED: fn_05108
int CPCBattle::ALL_SKILL_5074(CCharacter* in_target, int in_level)
{
	return 1;
}

// OFFSET: 0x004DBA16
// FUNCTION: fn_05109
int CPCBattle::ALL_ODINS_POWER(CCharacter* in_target, int in_level, int in_SPCost)
{
	static SK_ALL_ODINS_POWER* cpSK_ALL_ODINS_POWER = (SK_ALL_ODINS_POWER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_ALL_ODINS_POWER);
	m_pc->ReduceSPByUseSkill(in_SPCost);
	in_target->SetEffective(EFST_ODINS_POWER, cpSK_ALL_ODINS_POWER->GetDelayTime(in_level), in_level, 0, 0, 0);
	return 1;
}

void SendPacket_ZC_NOTIFY_ACT(CCharacter* in_cpCharacter, unsigned long in_Src, unsigned long in_Dst,
	unsigned long in_Tick, int in_A, int in_B, int in_C, short in_D, unsigned char in_E, int in_F);


// OFFSET: 0x004DE984
// FUNCTION: fn_05145
int CPCBattle::GetMagicATKPower(CCharacter* in_cpTarget, bool in_bFlag)
{
	return m_pc->GetMagicBaseATKPower(in_cpTarget);
}

// The damage in percent of a weapon class (WEAPONTYPE_*) against a monster size (0 small, 1 medium, 2 large).
// OFFSET: 0x004DE5BB
// FUNCTION: fn_05137
int CPCBattle::GetDamagePercent(unsigned long in_weaponClass, unsigned short in_size)
{
	switch (in_weaponClass)
	{
	case WEAPONTYPE_SHORTSWORD:
		if (in_size == CHAR_SCALE_SMALL) return 100;
		if (in_size == CHAR_SCALE_MEDIUM) return 75;
		if (in_size == CHAR_SCALE_LARGE) return 50;
		break;
	case WEAPONTYPE_AXE:
	case WEAPONTYPE_TWOHANDAXE:
		if (in_size == CHAR_SCALE_SMALL) return 50;
		if (in_size == CHAR_SCALE_MEDIUM) return 75;
		if (in_size == CHAR_SCALE_LARGE) return 100;
		break;
	case WEAPONTYPE_MACE:
	case WEAPONTYPE_TWOHANDMACE:
		if (in_size == CHAR_SCALE_SMALL) return 75;
		if (in_size == CHAR_SCALE_MEDIUM) return 100;
		if (in_size == CHAR_SCALE_LARGE) return 100;
		break;
	case WEAPONTYPE_BOW:
	case WEAPONTYPE_KNUKLE:
		if (in_size == CHAR_SCALE_SMALL) return 100;
		if (in_size == CHAR_SCALE_MEDIUM) return 100;
		if (in_size == CHAR_SCALE_LARGE) return 75;
		break;
	case WEAPONTYPE_WHIP:
		if (in_size == CHAR_SCALE_SMALL) return 75;
		if (in_size == CHAR_SCALE_MEDIUM) return 100;
		if (in_size == CHAR_SCALE_LARGE) return 50;
		break;
	case WEAPONTYPE_BOOK:
		if (in_size == CHAR_SCALE_SMALL) return 100;
		if (in_size == CHAR_SCALE_MEDIUM) return 100;
		if (in_size == CHAR_SCALE_LARGE) return 50;
		break;
	case WEAPONTYPE_SWORD:
	case WEAPONTYPE_INSTRUMENT:
	case WEAPONTYPE_CATARRH:
		if (in_size == CHAR_SCALE_SMALL) return 75;
		if (in_size == CHAR_SCALE_MEDIUM) return 100;
		if (in_size == CHAR_SCALE_LARGE) return 75;
		break;
	case WEAPONTYPE_TWOHANDSWORD:
	case WEAPONTYPE_SPEAR:
	case WEAPONTYPE_TWOHANDSPEAR:
	case WPCLASS_SYURIKEN:
		if (in_size == CHAR_SCALE_SMALL) return 75;
		if (in_size == CHAR_SCALE_MEDIUM) return 75;
		if (in_size == CHAR_SCALE_LARGE) return 100;
		break;
	case WEAPONTYPE_ROD:
	case WPCLASS_TWOHANDROD:
		return 100;
	default:
		return 100;
	}
	return 0;
}

// OFFSET: 0x004E5498
// FUNCTION: fn_05204
void CPCBattle::ReflectDamage(CCharacter* in_cpAtkChar, int in_Damage)
{
	ConstraintReflectDamage(m_pc, in_Damage);
	int attackMT;
	in_cpAtkChar->GetParameterValue(VAR_ATTACKMT,  // VAR_ATTACKMT
		 attackMT);
	int attackedMT;
	in_cpAtkChar->GetParameterValue(VAR_ATTACKEDMT,  // VAR_ATTACKEDMT
		 attackedMT);
	SendPacket_ZC_NOTIFY_ACT(in_cpAtkChar, in_cpAtkChar->GetAccountID(), in_cpAtkChar->GetAccountID(), timeGetTime(),
		attackMT, attackedMT, in_Damage, 1, 4, 0);
	if (in_Damage > 0)
	{
		COMMAND_QUEUE command;
		command.commandID = ATTACKED_IN;
		command.executionTime = timeGetTime() + attackMT;
		command.sender = m_pc->GetAccountID();
		command.par1 = in_Damage;
		command.par2 = 1;
		in_cpAtkChar->InsertCommand(&command);
	}
}

void CPCBattle::ModifyDamage_ATKED(CCharacter* in_cpAtkChar, int& io_damage, int in_isRangeAttack, int in_type,
	int in_property, int in_SKID, int in_par)
{
	m_pc->ModifyDamage_ATKED(in_cpAtkChar, io_damage, in_isRangeAttack, in_type, in_property, in_SKID, in_par);
}

// 0x4de3d9, name ours: one HP and one SP are left
// OFFSET: 0x004DE3D9
// FUNCTION: fn_05130
static void PutInComa(CCharacter* in_cpTarget)
{
	int hp = 0;
	int sp = 0;
	in_cpTarget->GetParameterValue(VAR_HP, hp);  // VAR_HP
	in_cpTarget->GetParameterValue(VAR_SP, sp);  // VAR_SP
	if (hp > 0)
		in_cpTarget->UpdateParameterValue(VAR_HP, 1 - hp);
	if (sp > 0)
		in_cpTarget->UpdateParameterValue(VAR_SP, 1 - sp);
}

// OFFSET: 0x004E48B6
// FUNCTION: fn_05199
void CPCBattle::ProcessEffect_ATK(CCharacter* in_cpTarget, int in_damage, int in_isRangeAttack, int in_flag, int in_unknown)
{
	int effectState;
	in_cpTarget->GetParameterValue(VAR_EFFECTSTATE, effectState);  // VAR_EFFECTSTATE
	if (effectState & EFFECTSTATE_SPECIALHIDING)
		return;


	int type = in_cpTarget->GetType();
	int _class;
	in_cpTarget->GetParameterValue(VAR_CLASS, _class);  // VAR_CLASS
	int job;
	in_cpTarget->GetParameterValue(VAR_JOB, job);  // VAR_JOB
	in_cpTarget->GetParameterValue64(VAR_RACE);  // VAR_RACE: the target asks for it and doesn't use it
	CPC* pc = m_pc;

	if (_class != 1 && job != JT_EMPELIUM && _class != 4)  // JT_EMPELIUM
	{
		const int percent = pc->GetRaceInfo(in_cpTarget, CRACE_INFO::FIELD_COMAPERCENT, 0);
		if (GetServerRandom(0, 20000) % 10000 < percent)
			PutInComa(in_cpTarget);
	}

	int gainSP = m_pc->GetRaceInfo(in_cpTarget, CRACE_INFO::FIELD_SPAMOUNT_ATTACK, 0);
	if (gainSP != 0)
		m_pc->UpdateParameterValue(VAR_SP, gainSP);

	const int destroyPercent = m_pc->m_fvars_DestroySP_Percent();  // 0x4e497f: the original takes the chance from the second value, the amount from the first
	if (destroyPercent > 0 && destroyPercent > GetServerRandom(0, 20000) % 1000)
	{
		int maxSP;
		in_cpTarget->GetParameterValue(VAR_MAXSP, maxSP);  // VAR_MAXSP
		in_cpTarget->UpdateParameterValue(VAR_SP, m_pc->m_fvars_DestroySP_Probability() * maxSP / -100);
	}

	{
		int kind;
		int randomMob;
		const int targetClass = _class;
		const int targetJob = job;
		const int changePercent = pc->m_characterInfo.changeMonPercent;
		if (changePercent > 0 && GetServerRandom(0, 20000) % 100 < changePercent
			&& targetClass == 0 && targetJob != 1288 && in_cpTarget->GetType() == NPC_MOB_TYPE && ((CNPC*)in_cpTarget)->m_npcType != 29
			&& ((CNPC*)in_cpTarget)->GetMyCreatorPCAID() == 0)  // 0x4e4a34
		{
			kind = 0;
			randomMob = -1;
			g_summonMonsterTable.GetRandomMatch(604, randomMob, kind);
			MONPARAMETER* param = g_monParameter.GetMonParameter(randomMob);
			if (param != NULL && param->_class == 0 && param->dex != 999)
			{
				SummonMobList list = { 0 };
				list.num = 1;
				list.summonMob.clear();
				const int mobJob = randomMob;
				list.summonMob.push_front(mobJob);
				((CNPC*)in_cpTarget)->Metamorphosis(&list);
				((CNPC*)in_cpTarget)->SetCurrentFSMState(0);
			}
		}
	}

	if (in_flag == 0)
		ProcessAutoSpell(in_cpTarget, in_isRangeAttack);
	if (in_flag & 2)
		CheckAutoActItem(1);
	else
		CheckAutoActItem(0);

	if (in_isRangeAttack == 1 && in_flag == 0)
	{
		int level = m_pc->GetEffective(EFST_POISONINGWEAPON, 1);
		if (level != 0)
		{
			int poisonPercent = m_pc->GetEffective(EFST_POISONINGWEAPON, 2);
			const int random = GetServerRandom(0, 20000) % 100;
			TestTrace(m_pc, "GC_POISONINGWEAPON, Percent = %d, Random = %d", poisonPercent, random);
			if (random < poisonPercent && in_cpTarget->IsActor())
				((CActor*)in_cpTarget)->SetEffective_POISONINGWEAPON(level, m_pc, 0);
		}
	}

	// Inspiration: the player takes 1% of the damage he deals
	if (in_cpTarget != m_pc && m_pc->GetEffective(EFST_INSPIRATION, 0) != 0 && in_damage / 100 > 0)
		ReflectDamage(m_pc, in_damage / 100);

	int spiritsPercent = m_pc->GetEffective(EFST_GENTLETOUCH_ENERGYGAIN, 1);
	if (spiritsPercent > 0 && GetServerRandom(0, 20000) % 100 < spiritsPercent
		&& m_pc->m_pcSkill.GetNumOfSpirits() < m_pc->GetEnableMaxNumSpirits(0))
		m_pc->m_pcSkill.AddSpirits(1, 5);

	if (in_isRangeAttack == 1 && m_pc->GetEffective(EFST_DEADLYINFECT, 0) != 0)
	{
		static const ESTATE_DEADLYINFECT* cpEFST_DEADLYINFECT =
			static_cast<ESTATE_DEADLYINFECT*>(EStateTypeInfoMgr::GetObj()->GetPtr(EFST_DEADLYINFECT));
		if (in_cpTarget->IsActor())
			cpEFST_DEADLYINFECT->TransferEFST(m_pc, (CActor*)in_cpTarget);
	}
	if (m_pc->GetEffective(EFST_SOULREAPER, 0) != 0  // 0x4e4ca1
		&& GetServerRandom(0, 20000) % 100 < m_pc->GetEffective(EFST_SOULREAPER, 0))
	{
		m_pc->OnShowEffect(0x4b8);
		m_pc->m_pcSkill.AddSoul();
	}
}

// a part of ProcessEffectOnKill (0x4e4819): killed from a distance, with a normal attack or a skill that is not magic
inline void CPCBattle::HealOnRangeKill()
{
	if (m_optionInfo.healHP_KillRange > 0)
		m_pc->UpdateParameterValue(VAR_HP, m_optionInfo.healHP_KillRange);
	if (m_optionInfo.healSP_KillRange > 0)
		m_pc->UpdateParameterValue(VAR_SP, m_optionInfo.healSP_KillRange);
}

// OFFSET: 0x004E467F
// FUNCTION: fn_05198
void CPCBattle::ProcessEffectOnKill(CCharacter* in_cpTarget, int in_isMeleeAttack, unsigned short in_SKID)
{
	int effectState;
	in_cpTarget->GetParameterValue(VAR_EFFECTSTATE, effectState);  // VAR_EFFECTSTATE
	if (effectState & EFFECTSTATE_SPECIALHIDING)
		return;

	if (in_isMeleeAttack == 1)
	{
		int gainSP = m_pc->GetRaceInfo(in_cpTarget, CRACE_INFO::FIELD_SPAMOUNT_KILL, 0);
		if (gainSP != 0)
			m_pc->UpdateParameterValue(VAR_SP, gainSP);  // VAR_SP
		if (m_optionInfo.healHP_Kill > 0)  // 0x4e46d3
			m_pc->UpdateParameterValue(VAR_HP, m_optionInfo.healHP_Kill);  // VAR_HP
		if (m_optionInfo.healSP_Kill > 0)
			m_pc->UpdateParameterValue(VAR_SP, m_optionInfo.healSP_Kill);
	}
	else if (0 != in_SKID)
	{
		CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo(in_SKID);
		if (info != NULL && info->GetPattern() == 2)
		{
			if (m_optionInfo.healHP_Kill_Magic > 0)
				m_pc->UpdateParameterValue(VAR_HP, m_optionInfo.healHP_Kill_Magic);
			if (m_optionInfo.healSP_Kill_Magic > 0)
				m_pc->UpdateParameterValue(VAR_SP, m_optionInfo.healSP_Kill_Magic);

			int level = m_pc->m_pcSkill.GetSkillLevel(SKID_HW_SOULDRAIN, 0);
			if (level > 0 && info->GetType() == SKILLTYPE_TOCHARACTER)
			{
				unsigned long lastTargetAID = m_pc->m_lastTargetAID;
				if (in_cpTarget->GetAccountID() == lastTargetAID && in_cpTarget->GetType() != PC_TYPE)
				{
					int clevel;
					in_cpTarget->GetParameterValue(VAR_CLEVEL, clevel);  // VAR_CLEVEL
					const int gain = (level * 15 + 95) * clevel / 100;
					m_pc->NotifyUseSkill(SKID_HW_SOULDRAIN, in_cpTarget->GetAccountID(), m_pc->GetAccountID(), level, true);
					m_pc->NotifyRecoveryValue(7, gain, m_pc->GetMaxSP());
				}
			}
		}
		else if (info != NULL)
		{
			if (m_optionInfo.healHP_KillRange > 0)
				m_pc->UpdateParameterValue(VAR_HP, m_optionInfo.healHP_KillRange);
			if (m_optionInfo.healSP_KillRange > 0)
				m_pc->UpdateParameterValue(VAR_SP, m_optionInfo.healSP_KillRange);
		}
	}
	else
	{
		if (m_optionInfo.healHP_KillRange > 0)
			m_pc->UpdateParameterValue(VAR_HP, m_optionInfo.healHP_KillRange);
		if (m_optionInfo.healSP_KillRange > 0)
			m_pc->UpdateParameterValue(VAR_SP, m_optionInfo.healSP_KillRange);
	}

	// 0x4e4851: only a monster nobody summoned, without the attribute that stops the extra drops, has money
	if (in_cpTarget->GetType() != NPC_MOB_TYPE)
		return;
	const CNPC* monster = static_cast<CNPC*>(in_cpTarget);
	if (monster->m_myParentAID != 0 || (monster->m_characterInfo.attr & 0x80) != 0)
		return;

	if (m_optionInfo.receiveZENYInfo.data1 != 0 && m_optionInfo.receiveZENYInfo.data1 > GetServerRandom(0, 20000) % 100)
		m_pc->AddMoney(GetServerRandom(m_optionInfo.receiveZENYInfo.data2, m_optionInfo.receiveZENYInfo.data3));
}

// OFFSET: 0x004DD80A
// FUNCTION: fn_05116
void CPCBattle::ApplyEffect_ATKED(CCharacter* in_cpAtkChar, int in_isMeleeAttack, int in_isMagic, unsigned short in_SKID,
	__int64 in_damage)
{
	ProcessAutoSpell_ATKED(in_cpAtkChar, in_isMeleeAttack, in_isMagic);
	m_enemyAID = in_cpAtkChar->GetAccountID();
	if (in_isMagic != 0)
		CheckAutoActItem(3);
	else
		CheckAutoActItem(2);
	ProcessTargetAttackedBuff(in_cpAtkChar, in_SKID);

	if (in_isMeleeAttack == 1)
	{
		if (m_pc->GetEffective(EFST_DEADLYINFECT, 0) != 0)
		{
			static const ESTATE_DEADLYINFECT* cpEFST_DEADLYINFECT =
				static_cast<ESTATE_DEADLYINFECT*>(EStateTypeInfoMgr::GetObj()->GetPtr(EFST_DEADLYINFECT));
			if (in_cpAtkChar->IsActor())
				cpEFST_DEADLYINFECT->TransferEFST(m_pc, (CActor*)in_cpAtkChar);
		}

		if ((0 == in_SKID && in_cpAtkChar != m_pc)
			|| (g_skillTypeInfoMgr.GetType(in_SKID) == SKILLTYPE_TOCHARACTER && in_cpAtkChar != m_pc))
		{
			int level = m_pc->GetEffective(EFST_CRESCENTELBOW, 0);
			if (level > 0)
			{
				int percent = m_pc->GetEffective(EFST_CRESCENTELBOW, 1);
				if (GetServerRandom(0, 20000) % 100 < percent)
				{
					COMMAND_QUEUE command;
					command.commandID = USE_AUTOSPELL_IN;
					command.executionTime = timeGetTime();
					command.sender = m_pc->GetAccountID();
					command.par1 = SKID_SR_CRESCENTELBOW_AUTOSPELL;
					command.par2 = in_cpAtkChar->GetAccountID();
					command.par3 = level;
					command.par7 = MSGpar::PutInt(in_damage);
					m_pc->InsertCommand(&command);
				}
			}
		}
	}

	int spiritsPercent = m_pc->GetEffective(EFST_GENTLETOUCH_ENERGYGAIN, 1);
	if (spiritsPercent > 0 && GetServerRandom(0, 20000) % 100 < spiritsPercent
		&& m_pc->m_pcSkill.GetNumOfSpirits() < m_pc->GetEnableMaxNumSpirits(0))
		m_pc->m_pcSkill.AddSpirits(1, 5);
}

// OFFSET: 0x004E44CD
// FUNCTION: fn_05196
void CPCBattle::ProcessAutoSpell(CCharacter* in_cpTarget, int in_isMeleeAttack)
{
	if (m_pc->GetEffective(EFST_ROKISWEIL, 0) != 0 ||
		m_pc->GetEffective(EFST_ALL_RIDING, 0) != 0 ||
		m_pc->GetEffective(EFST_NOACTION, 0) != 0)
		return;

	AutoSpell(m_AutoSpell[0], m_pc, in_isMeleeAttack ? true : false);
	AutoSpell(m_AutoSpell[1], in_cpTarget, in_isMeleeAttack ? true : false);
	if (in_isMeleeAttack == 1)
	{
		AutoSpell(m_AutoSpell_MLEATK[0], m_pc, true);
		AutoSpell(m_AutoSpell_MLEATK[1], in_cpTarget, true);
	}
	else
	{
		AutoSpell(m_AutoSpell_RANGEATK[0], m_pc, true);
		AutoSpell(m_AutoSpell_RANGEATK[1], in_cpTarget, true);
	}
}

// OFFSET: 0x004E4597
// FUNCTION: fn_05197
void CPCBattle::ProcessAutoSpell_ATKED(CCharacter* in_cpAtkChar, int in_isMeleeAttack, int in_isMagic)
{
	if (m_pc->GetEffective(EFST_ROKISWEIL, 0) != 0 || m_pc->GetEffective(EFST_ALL_RIDING, 0) != 0 ||
		m_pc->GetEffective(EFST_NOACTION, 0) != 0)
		return;

	if (in_isMagic == 0)
	{
		AutoSpell(m_AutoSpell_MLEATKED[0], m_pc, in_isMeleeAttack ? true : false);
		AutoSpell(m_AutoSpell_MLEATKED[1], in_cpAtkChar, in_isMeleeAttack ? true : false);
		if (in_isMeleeAttack == 1)
		{
			AutoSpell(m_AutoSpell_MLEATKED_Short[0], m_pc, true);
			AutoSpell(m_AutoSpell_MLEATKED_Short[1], in_cpAtkChar, true);
		}
		else
		{
			AutoSpell(m_AutoSpell_MLEATKED_Long[0], m_pc, true);
			AutoSpell(m_AutoSpell_MLEATKED_Long[1], in_cpAtkChar, true);
		}
	}
	else
	{
		AutoSpell(m_AutoSpell_MAGATKED[0], m_pc, true);
		AutoSpell(m_AutoSpell_MAGATKED[1], in_cpAtkChar, true);
	}
}

// OFFSET: 0x004DDA4A
// FUNCTION: fn_05117
void CPCBattle::AutoSpell(const std::map<unsigned short, CAutoSpellVar>& in_AutoSpell, CCharacter* in_cpTarget, bool in_bFull)
{
	for (std::map<unsigned short, CAutoSpellVar>::const_iterator iter = in_AutoSpell.begin(); iter != in_AutoSpell.end(); ++iter)
	{
		const unsigned short SKID = iter->first;
		const CAutoSpellVar& var = iter->second;
		if (var.GetPlayRefCnt() <= 0)
			continue;

		unsigned int level = var.GetLevel();
		int permill;
		if (in_bFull)
			permill = var.GetPermill();
		else
			permill = var.GetPermill() / 2;
		if (GetServerRandom(0, 20000) % 1000 >= permill)
			continue;

		COMMAND_QUEUE command;
		command.commandID = USE_AUTOSPELL_IN;
		command.executionTime = timeGetTime();
		command.sender = m_pc->GetAccountID();
		command.par1 = SKID;
		command.par2 = in_cpTarget->GetAccountID();
		command.par3 = level;
		command.par4 = 0;
		m_pc->InsertCommand(&command);
	}
}

// 0x4df1f0 (name ours): a spell a card or item casts by itself still asks for the falcon or a living target
// OFFSET: 0x004DF1F0
// FUNCTION: fn_05160
static bool IsAutoSpellUsable(int in_SKID, CPC* in_cpPC, CCharacter* in_cpTarget)
{
	switch (in_SKID)
	{
	case SKID_HT_BLITZBEAT:
		if (!(in_cpPC->GetEffectState() & EFFECTSTATE_BIRD))
			return false;
		break;
	case SKID_SU_BITE:
	case SKID_SU_SCRATCH:
	case SKID_SU_SV_STEMSPEAR:
	case SKID_SU_SCAROFTAROU:
	case SKID_SU_PICKYPECK:
		if (in_cpTarget->GetState() == CHARACTER_STATE_DEAD)
			return false;
		break;
	}
	return true;
}

// OFFSET: 0x004E9C97
// FUNCTION: fn_05329
void CPCBattle::UseAutoSpell(unsigned short in_SKID, CCharacter* in_cpTarget, short in_level, MSGpar::CVar in_par)
{
	if (m_pc->GetEffectState() & EFFECTSTATE_MADOGEAR)
		return;
	int magicPower = m_pc->GetEffective(EFST_MAGICPOWER, 0);
	if (magicPower != 0)
	{
		CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo(in_SKID);
		if (info == NULL)
			return;
		if (magicPower & 0xffffff00)
			m_pc->ResetEffective(EFST_MAGICPOWER, 0);
		else if (info->GetPattern() == 2)
			m_pc->UpdateEffective(EFST_MAGICPOWER, 0x100, 0);
	}

	if (!IsAutoSpellUsable(in_SKID, m_pc, in_cpTarget))
		return;
	if (!m_pc->IsSkillEnableMapProperty(in_SKID))
		return;

	if (g_skillTypeInfoMgr.GetType(in_SKID) == SKILLTYPE_TOGROUND)
	{
		MSG_TYPE1_TWODWORD pos = { 0 };
		pos.data1 = in_cpTarget->GetParameterValue64(VAR_CURXPOS);
		pos.data2 = in_cpTarget->GetParameterValue64(VAR_CURYPOS);
		g_skillTypeInfoMgr.SendMsg(m_pc, in_SKID, SM_USE_SKILL, in_level, 0, (int)&pos, MSGpar::CVar());
	}
	else if (!g_skillTypeInfoMgr.IsSkillCategory(in_SKID, 1))
	{
		g_skillTypeInfoMgr.SendMsg(m_pc, in_SKID, SM_USE_SKILL, in_level, in_cpTarget->GetAccountID(), 0, in_par);
	}
	else
	{
		COMMAND_QUEUE command;
		command.commandID = USE_SKILL_IN;
		command.executionTime = timeGetTime();
		command.sender = m_pc->GetAccountID();
		command.par1 = in_SKID;
		command.par2 = in_cpTarget->GetAccountID();
		command.par3 = in_level;
		command.par4 = 0;
		m_pc->InsertCommand(&command);
	}
}

// OFFSET: 0x004E5563
// FUNCTION: fn_05205
int CPCBattle::ReflectMagic(CCharacter* in_cpAtkChar, SKILLATTACK_MSG* io_msg, int in_damage)
{
	if (m_optionInfo.reflectMagic <= 0)
		return 0;
	if (in_cpAtkChar->GetType() == PC_TYPE && ((CPC*)in_cpAtkChar)->m_pcBattle.m_isReflectedMAGIC != 0)
		return 0;
	if (m_pc->GetEffective(EFST_KYOMU, 0) != 0)
		return 0;

	if (GetServerRandom(0, 20000) % 100 < m_optionInfo.reflectMagic)
	{
		int damage = (io_msg->m_Flag == 0 && io_msg->m_HitCount > 1) ? in_damage / io_msg->m_HitCount : in_damage;
		ConstraintReflectDamage(m_pc, damage);
		m_isReflectedMAGIC = 1;
		io_msg->msgtype = 1;
		io_msg->targetAID = in_cpAtkChar->GetAccountID();
		io_msg->par1 = damage;
		m_pc->SkillAttack(io_msg, 100, 100, false);
		m_isReflectedMAGIC = 0;
		return 1;
	}
	return 0;
}

// OFFSET: 0x004DF298
// FUNCTION: fn_05163
int CPCBattle::IsImmuneMagic(CCharacter* in_cpTarget, int in_SKID)
{
	if (in_cpTarget != NULL && g_skillTypeInfoMgr.GetSkillPattern(in_SKID) == 2)
	{
		int value;
		in_cpTarget->GetParameterValue(VAR_ISMAGICIMMUNE, value);  // VAR_ISMAGICIMMUNE
		if (value != 0)
			return 1;
	}
	return 0;
}

// OFFSET: 0x004E8145
// FUNCTION: fn_05277
void CPCBattle::SetATKPercentInfo(int in_ID, unsigned long in_Time, int in_Percent)
{
	CharacterInfo& charInfo = m_pc->m_characterInfo;
	std::map<int, AMOUNT_INFO>::iterator iter = m_ATKPercentList.find(in_ID);
	if (iter != m_ATKPercentList.end())
	{
		const int percent = abs(in_Percent);
		if (percent < abs(iter->second.amount))
			return;
		charInfo.ATKPercent -= iter->second.amount;
	}
	if (charInfo.ATKPercent + in_Percent < 0)
		in_Percent = -charInfo.ATKPercent;
	charInfo.ATKPercent += in_Percent;
	unsigned long time = (in_Time != 9999) ? timeGetTime() + in_Time : 9999;
	AMOUNT_INFO& info = m_ATKPercentList[in_ID];
	info.time = time;
	info.amount = in_Percent;
	m_pc->UpdateParameterValue(VAR_UNKNOWN_01, 0);  // VAR_ATTPOWER
}

// OFFSET: 0x004E5987
// FUNCTION: fn_05208
void CPCBattle::ResetATKPercentInfo(int in_ID)
{
	CharacterInfo& characterInfo = m_pc->m_characterInfo;
	std::map<int, AMOUNT_INFO>::iterator iter = m_ATKPercentList.find(in_ID);
	if (iter != m_ATKPercentList.end())
	{
		AMOUNT_INFO& info = iter->second;
		characterInfo.ATKPercent -= info.amount;
		info.time = 0;
		info.amount = 0;
		m_pc->UpdateParameterValue(VAR_UNKNOWN_01, 0);  // VAR_ATTPOWER
	}
}

// OFFSET: 0x004E8663
// FUNCTION: fn_05293
void CPCBattle::SetDEFPercentInfo(int in_ID, unsigned long in_Time, int in_Percent)
{
	CharacterInfo& charInfo = m_pc->m_characterInfo;
	std::map<int, AMOUNT_INFO>::iterator iter = m_DEFPercentList.find(in_ID);
	if (iter != m_DEFPercentList.end())
	{
		if (abs(in_Percent) < abs(iter->second.amount))
			return;
		charInfo.DEFPercent -= iter->second.amount;
	}
	if (charInfo.DEFPercent + in_Percent < 0)
		in_Percent = -charInfo.DEFPercent;
	charInfo.DEFPercent += in_Percent;
	unsigned long time = (in_Time == 9999) ? 9999 : timeGetTime() + in_Time;
	AMOUNT_INFO& info = m_DEFPercentList[in_ID];
	info.time = time;
	info.amount = in_Percent;
}

// OFFSET: 0x004E5B8F
// FUNCTION: fn_05219
void CPCBattle::ResetDEFPercentInfo(int in_ID)
{
	CharacterInfo& characterInfo = m_pc->m_characterInfo;
	std::map<int, AMOUNT_INFO>::iterator iter = m_DEFPercentList.find(in_ID);
	if (iter != m_DEFPercentList.end())
	{
		AMOUNT_INFO& info = iter->second;
		characterInfo.DEFPercent -= info.amount;
		info.time = 0;
		info.amount = 0;
	}
}

// OFFSET: 0x004E927C
// FUNCTION: fn_05306
void CPCBattle::SetMATKPercentInfo(int in_ID, unsigned long in_Time, int in_Percent)
{
	CharacterInfo& charInfo = m_pc->m_characterInfo;
	std::map<int, AMOUNT_INFO>::iterator iter = m_MATKPercentList.find(in_ID);
	if (iter != m_MATKPercentList.end())
	{
		if (abs(in_Percent) < abs(iter->second.amount))
			return;
		charInfo.MATKPercent -= iter->second.amount;
	}
	if (charInfo.MATKPercent + in_Percent < 0)
		in_Percent = -charInfo.MATKPercent;
	charInfo.MATKPercent += in_Percent;
	unsigned long time = (in_Time == 9999) ? 9999 : timeGetTime() + in_Time;
	AMOUNT_INFO& info = m_MATKPercentList[in_ID];
	info.time = time;
	info.amount = in_Percent;
}

// OFFSET: 0x004E5BD6
// FUNCTION: fn_05220
void CPCBattle::ResetMATKPercentInfo(int in_ID)
{
	CharacterInfo& characterInfo = m_pc->m_characterInfo;
	std::map<int, AMOUNT_INFO>::iterator iter = m_MATKPercentList.find(in_ID);
	if (iter != m_MATKPercentList.end())
	{
		AMOUNT_INFO& info = iter->second;
		characterInfo.MATKPercent -= info.amount;
		info.time = 0;
		info.amount = 0;
	}
}

// OFFSET: 0x004E932A
// FUNCTION: fn_05307
void CPCBattle::SetMDEFPercentInfo(int in_ID, unsigned long in_Time, int in_Percent)
{
	CharacterInfo& charInfo = m_pc->m_characterInfo;
	std::map<int, AMOUNT_INFO>::iterator iter = m_MDEFPercentList.find(in_ID);
	if (iter != m_MDEFPercentList.end())
	{
		const int percent = abs(in_Percent);
		if (percent < abs(iter->second.amount))
			return;
		charInfo.MDEFPercent -= iter->second.amount;
	}
	if (charInfo.MDEFPercent + in_Percent < 0)
		in_Percent = -charInfo.MDEFPercent;
	charInfo.MDEFPercent += in_Percent;
	unsigned long time = (in_Time != 9999) ? timeGetTime() + in_Time : 9999;
	AMOUNT_INFO& info = m_MDEFPercentList[in_ID];
	info.time = time;
	info.amount = in_Percent;
	m_pc->UpdateParameterValue(VAR_MAGICSTATUSDEFPOWER, 0);  // VAR_MAGICSTATUSDEFPOWER
}

// OFFSET: 0x004E5C1D
// FUNCTION: fn_05221
void CPCBattle::ResetMDEFPercentInfo(int in_ID)
{
	CharacterInfo& characterInfo = m_pc->m_characterInfo;
	std::map<int, AMOUNT_INFO>::iterator iter = m_MDEFPercentList.find(in_ID);
	if (iter != m_MDEFPercentList.end())
	{
		AMOUNT_INFO& info = iter->second;
		characterInfo.MDEFPercent -= info.amount;
		info.time = 0;
		info.amount = 0;
		m_pc->UpdateParameterValue(VAR_MAGICSTATUSDEFPOWER, 0);  // VAR_MAGICSTATUSDEFPOWER
	}
}

// OFFSET: 0x004E91EE
// FUNCTION: fn_05304
void CPCBattle::SetHealPercent_ITEM(ITEMID in_ITID, int in_Percent)
{
	std::map<ITEMID, int>::iterator iter = m_healPercent_ITEM.find(in_ITID);
	if (iter != m_healPercent_ITEM.end())
	{
		iter->second += in_Percent;
		if (iter->second == 0)
			m_healPercent_ITEM.erase(iter);
	}
	else
	{
		m_healPercent_ITEM[in_ITID] = in_Percent;
	}
}

namespace
{
typedef std::map<unsigned short, CAutoSpellVar> AUTOSPELL_CONTAINER;

// OFFSET: 0x004E8234
// FUNCTION: fn_05279
void SetAutoSpell2Impl(AUTOSPELL_CONTAINER (&io_AutoSpell)[2], const int in_Type, const int in_SKID, const int in_Level,
	const int in_Percent, const unsigned int in_ID)
{
	if (in_Type < 0 || in_Type >= _countof(io_AutoSpell))
		return;
	if (in_SKID <= 0)
		return;
	if (in_Level < 1 || in_Level > 10)
		return;
	io_AutoSpell[in_Type][static_cast<unsigned short>(in_SKID)].Set(in_ID, in_Level, in_Percent);
}

// OFFSET: 0x004E5A03
// FUNCTION: fn_05210
void ResetAutoSpell2Impl(AUTOSPELL_CONTAINER (&io_AutoSpell)[2], const int in_Type, const int in_SKID, const unsigned int in_ID)
{
	if (in_Type < 0 || in_Type >= _countof(io_AutoSpell))
		return;
	AUTOSPELL_CONTAINER::iterator iter = io_AutoSpell[in_Type].find(static_cast<unsigned short>(in_SKID));
	if (iter == io_AutoSpell[in_Type].end())
		return;
	iter->second.Reset(in_ID);
	if (iter->second.GetLevel() <= 0)
		io_AutoSpell[in_Type].erase(iter);
}

// OFFSET: 0x004E4286
// FUNCTION: fn_05188
void PauseAutoSpell2Impl(AUTOSPELL_CONTAINER (&io_AutoSpell)[2], const int in_Type, const int in_SKID, const unsigned int in_ID)
{
	if (in_Type < 0 || in_Type >= _countof(io_AutoSpell))
		return;
	if (in_SKID <= 0)
		return;
	io_AutoSpell[in_Type][static_cast<unsigned short>(in_SKID)].Pause(in_ID);
}

// OFFSET: 0x004E5EE2
// FUNCTION: fn_05228
void ResumeAutoSpell2Impl(AUTOSPELL_CONTAINER (&io_AutoSpell)[2], const int in_Type, const int in_SKID, const unsigned int in_ID)
{
	if (in_Type < 0 || in_Type >= _countof(io_AutoSpell))
		return;
	AUTOSPELL_CONTAINER::iterator iter = io_AutoSpell[in_Type].find(static_cast<unsigned short>(in_SKID));
	if (iter == io_AutoSpell[in_Type].end())
		return;
	iter->second.Resume(in_ID);
}
}
  // namespace

// OFFSET: 0x004E4267
// FUNCTION: fn_05187
void CPCBattle::PauseAutoSpell2(int in_Type, int in_SKID, unsigned int in_ID)
{
	PauseAutoSpell2Impl(m_AutoSpell, in_Type, in_SKID, in_ID);
}

// OFFSET: 0x004E4305
// FUNCTION: fn_05191
void CPCBattle::PauseAutoSpell2_MLEATKED(int in_Type, int in_SKID, unsigned int in_ID)
{
	PauseAutoSpell2Impl(m_AutoSpell_MLEATKED, in_Type, in_SKID, in_ID);
}

// OFFSET: 0x004E4343
// FUNCTION: fn_05193
void CPCBattle::PauseAutoSpell2_MLEATKED_Short(int in_Type, int in_SKID, unsigned int in_ID)
{
	PauseAutoSpell2Impl(m_AutoSpell_MLEATKED_Short, in_Type, in_SKID, in_ID);
}

// OFFSET: 0x004E4324
// FUNCTION: fn_05192
void CPCBattle::PauseAutoSpell2_MLEATKED_Long(int in_Type, int in_SKID, unsigned int in_ID)
{
	PauseAutoSpell2Impl(m_AutoSpell_MLEATKED_Long, in_Type, in_SKID, in_ID);
}

// OFFSET: 0x004E42C7
// FUNCTION: fn_05189
void CPCBattle::PauseAutoSpell2_MAGATKED(int in_Type, int in_SKID, unsigned int in_ID)
{
	PauseAutoSpell2Impl(m_AutoSpell_MAGATKED, in_Type, in_SKID, in_ID);
}

// OFFSET: 0x004E42E6
// FUNCTION: fn_05190
void CPCBattle::PauseAutoSpell2_MLEATK(int in_Type, int in_SKID, unsigned int in_ID)
{
	PauseAutoSpell2Impl(m_AutoSpell_MLEATK, in_Type, in_SKID, in_ID);
}

// OFFSET: 0x004E4362
// FUNCTION: fn_05194
void CPCBattle::PauseAutoSpell2_RANGEATK(int in_Type, int in_SKID, unsigned int in_ID)
{
	PauseAutoSpell2Impl(m_AutoSpell_RANGEATK, in_Type, in_SKID, in_ID);
}

// OFFSET: 0x004E5EC3
// FUNCTION: fn_05227
void CPCBattle::ResumeAutoSpell2(int in_Type, int in_SKID, unsigned int in_ID)
{
	ResumeAutoSpell2Impl(m_AutoSpell, in_Type, in_SKID, in_ID);
}

// OFFSET: 0x004E5F62
// FUNCTION: fn_05231
void CPCBattle::ResumeAutoSpell2_MLEATKED(int in_Type, int in_SKID, unsigned int in_ID)
{
	ResumeAutoSpell2Impl(m_AutoSpell_MLEATKED, in_Type, in_SKID, in_ID);
}

// OFFSET: 0x004E5FA0
// FUNCTION: fn_05233
void CPCBattle::ResumeAutoSpell2_MLEATKED_Short(int in_Type, int in_SKID, unsigned int in_ID)
{
	ResumeAutoSpell2Impl(m_AutoSpell_MLEATKED_Short, in_Type, in_SKID, in_ID);
}

// OFFSET: 0x004E5F81
// FUNCTION: fn_05232
void CPCBattle::ResumeAutoSpell2_MLEATKED_Long(int in_Type, int in_SKID, unsigned int in_ID)
{
	ResumeAutoSpell2Impl(m_AutoSpell_MLEATKED_Long, in_Type, in_SKID, in_ID);
}

// OFFSET: 0x004E5F24
// FUNCTION: fn_05229
void CPCBattle::ResumeAutoSpell2_MAGATKED(int in_Type, int in_SKID, unsigned int in_ID)
{
	ResumeAutoSpell2Impl(m_AutoSpell_MAGATKED, in_Type, in_SKID, in_ID);
}

// OFFSET: 0x004E5F43
// FUNCTION: fn_05230
void CPCBattle::ResumeAutoSpell2_MLEATK(int in_Type, int in_SKID, unsigned int in_ID)
{
	ResumeAutoSpell2Impl(m_AutoSpell_MLEATK, in_Type, in_SKID, in_ID);
}

// OFFSET: 0x004E5FBF
// FUNCTION: fn_05234
void CPCBattle::ResumeAutoSpell2_RANGEATK(int in_Type, int in_SKID, unsigned int in_ID)
{
	ResumeAutoSpell2Impl(m_AutoSpell_RANGEATK, in_Type, in_SKID, in_ID);
}

// OFFSET: 0x004E820F
// FUNCTION: fn_05278
void CPCBattle::SetAutoSpell2(int in_Type, int in_SKID, int in_Level, int in_Percent, unsigned int in_ID)
{
	SetAutoSpell2Impl(m_AutoSpell, in_Type, in_SKID, in_Level, in_Percent, in_ID);
}

// OFFSET: 0x004E59E4
// FUNCTION: fn_05209
void CPCBattle::ResetAutoSpell2(int in_Type, int in_SKID, unsigned int in_ID)
{
	ResetAutoSpell2Impl(m_AutoSpell, in_Type, in_SKID, in_ID);
}

// OFFSET: 0x004E82D0
// FUNCTION: fn_05282
void CPCBattle::SetAutoSpell2_MLEATKED(int in_Type, int in_SKID, int in_Level, int in_Percent, unsigned int in_ID)
{
	SetAutoSpell2Impl(m_AutoSpell_MLEATKED, in_Type, in_SKID, in_Level, in_Percent, in_ID);
}

// OFFSET: 0x004E5A97
// FUNCTION: fn_05213
void CPCBattle::ResetAutoSpell2_MLEATKED(int in_Type, int in_SKID, unsigned int in_ID)
{
	ResetAutoSpell2Impl(m_AutoSpell_MLEATKED, in_Type, in_SKID, in_ID);
}

// OFFSET: 0x004E8286
// FUNCTION: fn_05280
void CPCBattle::SetAutoSpell2_MAGATKED(int in_Type, int in_SKID, int in_Level, int in_Percent, unsigned int in_ID)
{
	SetAutoSpell2Impl(m_AutoSpell_MAGATKED, in_Type, in_SKID, in_Level, in_Percent, in_ID);
}

// OFFSET: 0x004E5A59
// FUNCTION: fn_05211
void CPCBattle::ResetAutoSpell2_MAGATKED(int in_Type, int in_SKID, unsigned int in_ID)
{
	ResetAutoSpell2Impl(m_AutoSpell_MAGATKED, in_Type, in_SKID, in_ID);
}

// OFFSET: 0x004E9649
// FUNCTION: fn_05318
void CPCBattle::SetPushingSkill(int in_SKID, int in_Value)
{
	std::map<unsigned short, PUSHSKILL_INFO>::iterator iter = m_pushSkillList.find(static_cast<unsigned short>(in_SKID));
	if (iter != m_pushSkillList.end())
	{
		++iter->second.data1;
		return;
	}
	PUSHSKILL_INFO info;
	info.data1 = 1;
	info.data2 = in_Value;
	m_pushSkillList[static_cast<unsigned short>(in_SKID)] = info;
}

// OFFSET: 0x004E5C77
// FUNCTION: fn_05222
void CPCBattle::ResetPushingSkill(int in_SKID)
{
	std::map<unsigned short, PUSHSKILL_INFO>::iterator iter = m_pushSkillList.find(static_cast<unsigned short>(in_SKID));
	if (iter != m_pushSkillList.end() && --iter->second.data1 == 0)
		m_pushSkillList.erase(iter);
}

// OFFSET: 0x004E8587
// FUNCTION: fn_05291
void CPCBattle::SetBadState_MLEATK(int in_State, int in_Percent, unsigned short in_Type)
{
	std::map<unsigned short, unsigned short>::iterator iter = m_badState_MLEATK[in_Type].find(static_cast<unsigned short>(in_State));
	if (iter != m_badState_MLEATK[in_Type].end())
	{
		iter->second += static_cast<unsigned short>(in_Percent);
		if (iter->second == 0)
			m_badState_MLEATK[in_Type].erase(iter);
	}
	else
	{
		m_badState_MLEATK[in_Type][static_cast<unsigned short>(in_State)] = static_cast<unsigned short>(in_Percent);
	}
}

// OFFSET: 0x004E85F5
// FUNCTION: fn_05292
void CPCBattle::SetBadState_MLEAttacked(int in_State, int in_Percent, unsigned short in_Type)
{
	std::map<unsigned short, unsigned short>::iterator iter = m_badState_MLEAttacked[in_Type].find(static_cast<unsigned short>(in_State));
	if (iter != m_badState_MLEAttacked[in_Type].end())
	{
		iter->second += static_cast<unsigned short>(in_Percent);
		if (iter->second == 0)
			m_badState_MLEAttacked[in_Type].erase(iter);
	}
	else
	{
		m_badState_MLEAttacked[in_Type][static_cast<unsigned short>(in_State)] = static_cast<unsigned short>(in_Percent);
	}
}

// OFFSET: 0x004E84AB
// FUNCTION: fn_05289
void CPCBattle::SetBadState_MATK(int in_State, int in_Percent, unsigned short in_Type)
{
	std::map<unsigned short, unsigned short>::iterator iter = m_badState_MATK[in_Type].find(static_cast<unsigned short>(in_State));
	if (iter != m_badState_MATK[in_Type].end())
	{
		iter->second += static_cast<unsigned short>(in_Percent);
		if (iter->second == 0)
			m_badState_MATK[in_Type].erase(iter);
	}
	else
	{
		m_badState_MATK[in_Type][static_cast<unsigned short>(in_State)] = static_cast<unsigned short>(in_Percent);
	}
}

// OFFSET: 0x004E8519
// FUNCTION: fn_05290
void CPCBattle::SetBadState_MAttacked(int in_State, int in_Percent, unsigned short in_Type)
{
	std::map<unsigned short, unsigned short>::iterator iter = m_badState_MAttacked[in_Type].find(static_cast<unsigned short>(in_State));
	if (iter != m_badState_MAttacked[in_Type].end())
	{
		iter->second += static_cast<unsigned short>(in_Percent);
		if (iter->second == 0)
			m_badState_MAttacked[in_Type].erase(iter);
	}
	else
	{
		m_badState_MAttacked[in_Type][static_cast<unsigned short>(in_State)] = static_cast<unsigned short>(in_Percent);
	}
}

// OFFSET: 0x004E839B
// FUNCTION: fn_05287
void CPCBattle::SetBadState_ArrowATK(int in_State, int in_Percent, unsigned short in_Type)
{
	std::map<unsigned short, unsigned short>::iterator iter = m_badState_ArrowATK[in_Type].find(static_cast<unsigned short>(in_State));
	if (iter != m_badState_ArrowATK[in_Type].end())
	{
		iter->second += static_cast<unsigned short>(in_Percent);
		if (iter->second == 0)
			m_badState_ArrowATK[in_Type].erase(iter);
	}
	else
	{
		m_badState_ArrowATK[in_Type][static_cast<unsigned short>(in_State)] = static_cast<unsigned short>(in_Percent);
	}
}

// OFFSET: 0x004E876D
// FUNCTION: fn_05295
void CPCBattle::SetDamagePercent_PROP(unsigned short in_Key, int in_Percent, unsigned short in_Type)
{
	if (10 == in_Key)  // 0x4e876d: every property
	{
		for (int property = PROPERTY_NOTHING; property <= 9; ++property)
			SetDamagePercent_PROP((unsigned short)property, in_Percent, in_Type);
	}
	else if (0 == in_Type)
		m_pc->m_fvarind_AttackedDamagePercent_Property.Set(in_Key, in_Percent);
	else if (1 == in_Type)
		m_pc->m_fvarind_AttackDamagePercent_Property.Set(in_Key, in_Percent);
}

// OFFSET: 0x004E87E1
// FUNCTION: fn_05296
void CPCBattle::SetDamagePercent_SKID(unsigned short in_Key, int in_Percent, unsigned short in_Type)
{
	std::map<unsigned short, int>::iterator iter = m_damagePercent_SKID[in_Type].find(in_Key);
	if (iter != m_damagePercent_SKID[in_Type].end())
	{
		int& percent = iter->second;
		percent += in_Percent;
		if (percent == 0)
			m_damagePercent_SKID[in_Type].erase(iter);
	}
	else
	{
		m_damagePercent_SKID[in_Type][in_Key] = in_Percent;
	}
}

// OFFSET: 0x004E8711
// FUNCTION: fn_05294
void CPCBattle::SetDamagePercent_MON(unsigned short in_Key, int in_Percent, unsigned short in_Type)
{
	std::map<unsigned short, int>::iterator iter = m_damagePercent_MON[in_Type].find(in_Key);
	if (iter != m_damagePercent_MON[in_Type].end())
	{
		iter->second += in_Percent;
		if (iter->second == 0)
			m_damagePercent_MON[in_Type].erase(iter);
	}
	else
	{
		m_damagePercent_MON[in_Type][in_Key] = in_Percent;
	}
}

// OFFSET: 0x004E93F1
// FUNCTION: fn_05308
void CPCBattle::SetMagicDamagePercent_MON(unsigned short in_Key, int in_Percent, unsigned short in_Type)
{
	std::map<unsigned short, int>::iterator iter = m_magicDamagePercent_MON[in_Type].find(in_Key);
	if (iter != m_magicDamagePercent_MON[in_Type].end())
	{
		iter->second += in_Percent;
		if (iter->second == 0)
			m_magicDamagePercent_MON[in_Type].erase(iter);
	}
	else
	{
		m_magicDamagePercent_MON[in_Type][in_Key] = in_Percent;
	}
}

// OFFSET: 0x004E944D
// FUNCTION: fn_05309
void CPCBattle::SetSkillMagicDamagePercent_PROP(unsigned short in_Key, int in_Percent, unsigned short in_Type)
{
	if (10 == in_Key)  // 0x4e944d: every property
	{
		for (int property = PROPERTY_NOTHING; property <= 9; ++property)
			SetSkillMagicDamagePercent_PROP((unsigned short)property, in_Percent, in_Type);
	}
	else if (0 == in_Type)
		m_pc->m_fvarind_AttackedMDamagePercent_Property.Set(in_Key, in_Percent);
	else if (1 == in_Type)
		m_pc->m_fvarind_AttackMDamagePercent_Property.Set(in_Key, in_Percent);
}

int CPCBattle::GetSkillMagicDamagePercent_PROP(unsigned short in_Key, unsigned short in_Type)
{
	return in_Type == 0 ? m_pc->m_fvarind_AttackedMDamagePercent_Property(in_Key) : m_pc->m_fvarind_AttackMDamagePercent_Property(in_Key);
}

// OFFSET: 0x004E94C1
// FUNCTION: fn_05310
void CPCBattle::SetMagicDamagePercent_PROP(unsigned short in_Property, int in_Percent)
{
	if (10 == in_Property)  // 0x4e94c1: every property
	{
		for (int property = PROPERTY_NOTHING; property < 10; ++property)
			m_pc->m_fvarind_MagicDamagePercent_Property.Set(property, in_Percent);
	}
	else
		m_pc->m_fvarind_MagicDamagePercent_Property.Set(in_Property, in_Percent);
}

// OFFSET: 0x004DE999
// FUNCTION: fn_05146
int CPCBattle::GetMagicDamagePercent_PROP(unsigned short in_Property)
{
	return m_pc->m_fvarind_MagicDamagePercent_Property(in_Property);
}

#define RESIST_BY_PROPERTY(in_Property) *(int*)((char*)m_resistByProperty + 0x174 + in_Property * 4)
// OFFSET: 0x004E883D
// FUNCTION: fn_05297
void CPCBattle::SetDamage_PropTM(ITEMID in_Key, unsigned short in_Property, int in_Amount, int in_Time,
	unsigned short in_Type)
{
	std::map<BATTLEITEMKEY, PropTM_Info>::iterator iter = m_damageTM_PROP[in_Type].find(in_Key);
	if (iter != m_damageTM_PROP[in_Type].end())
	{
		PropTM_Info& info = iter->second;
		std::map<unsigned short, short>::iterator propIter = info.propAmount.find(in_Property);
		if (propIter == info.propAmount.end())
		{
			info.propAmount[in_Property] = static_cast<short>(in_Amount);
			m_pc->m_resistByProperty.Set(in_Property, in_Amount);
		}
		info.time = timeGetTime() + in_Time;
		if (in_Amount > 0)  // 0x4e88cc: the client shows the resistance as a state
			m_pc->SetEffective(EFST_RESIST_PROPERTY_NOTHING + in_Property, in_Time, in_Key, in_Property, info.propAmount[in_Property], 1);
	}
	else
	{
		PropTM_Info info;
		info.propAmount.clear();
		info.propAmount[in_Property] = static_cast<short>(in_Amount);
		info.time = timeGetTime() + in_Time;
		m_pc->m_resistByProperty.Set(in_Property, in_Amount);
		if (in_Amount > 0)
			m_pc->SetEffective(EFST_RESIST_PROPERTY_NOTHING + in_Property, in_Time, in_Key, in_Property, in_Amount, 1);
		m_damageTM_PROP[in_Type][in_Key] = info;
	}
}

// OFFSET: 0x004DE6AE
// FUNCTION: fn_05138
int CPCBattle::GetDamagePercent_SKID(int in_SKID, int in_Type) const
{
	std::map<unsigned short, int>::const_iterator iter = m_damagePercent_SKID[in_Type].find(static_cast<unsigned short>(in_SKID));
	if (iter != m_damagePercent_SKID[in_Type].end())
		return iter->second;
	return 0;
}

// OFFSET: 0x004DE733
// FUNCTION: fn_05141
int CPCBattle::GetHealPercent_ITEM(ITEMID in_ITID)
{
	std::map<ITEMID, int>::iterator iter = m_healPercent_ITEM.find(in_ITID);
	if (iter != m_healPercent_ITEM.end())
	{
		return iter->second;
	}
	return 0;
}


// OFFSET: 0x004DEB2D
// FUNCTION: fn_05152
int CPCBattle::GetSKCastingTM(CSkillTypeInfo* in_cpSkillTypeInfo, short in_level, CCharacter* in_cpTarget, int in_xPos,
	int in_yPos, int in_bSoulLink)
{
	short level = in_level;
	if (in_cpSkillTypeInfo->GetFlag() & 8)  // the cast time grows with the distance
	{
		const MOVEINFO& moveInfo = m_pc->m_pathInfo.m_moveInfo;
		if (in_cpSkillTypeInfo->GetType() != SKILLTYPE_TOGROUND)
		{
			in_cpTarget->GetParameterValue(VAR_CURXPOS, in_xPos);  // VAR_CURXPOS
			in_cpTarget->GetParameterValue(VAR_CURYPOS, in_yPos);  // VAR_CURYPOS
		}
		float square = (float)((moveInfo.xPos - in_xPos) * (moveInfo.xPos - in_xPos)
			+ (moveInfo.yPos - in_yPos) * (moveInfo.yPos - in_yPos));
		int distance = (int)sqrt(square);
		if (distance <= 3)
			level = 1;
		else if (distance <= 6)
			level = 2;
		else
			level = 3;
	}

	const unsigned short SKID = in_cpSkillTypeInfo->GetSKID();
	int castingTM = m_pc->ModifyVariableSKcastingTM(GetAdditionalSkillStateCastTime(SKID) + in_cpSkillTypeInfo->GetCastStatDelay(level), SKID);

	int fixedTM = in_cpSkillTypeInfo->GetCastFixedDelay(level);
	if (!(in_cpSkillTypeInfo->GetFlag() & 0x1000))  // 0x4dec25: a fixed cast time nothing changes
		fixedTM = m_pc->ModifyFixedSKcastingTM(fixedTM, SKID);
	if (castingTM < 0)
		castingTM = 0;
	if (fixedTM < 0)
		fixedTM = 0;

	switch (SKID)
	{
	case SKID_MO_FINGEROFFENSIVE:
	{
		int spirits = m_pc->m_pcSkill.GetNumOfSpirits();
		break;
	}
	case SKID_MO_EXTREMITYFIST:
	{
		int combo = m_pc->GetEffective(EFST_COMBOATTACK, 0);
		if (combo == 4 || combo == 6)
		{
			castingTM = 0;
			fixedTM = 0;
#pragma pack(push, 1)
			struct PACKET_ZC_USESKILL_ACK
			{
				short PacketType;
				unsigned long AID;
				unsigned long targetID;
				short xPos;
				short yPos;
				unsigned short SKID;
				unsigned long property;
				unsigned long delayTime;
			};
#pragma pack(pop)
			PACKET_ZC_USESKILL_ACK packet;
			packet.PacketType = HEADER_ZC_USESKILL_ACK;  // HEADER_ZC_USESKILL_ACK
			packet.property = in_cpSkillTypeInfo->GetProperty();
			packet.SKID = SKID_MO_EXTREMITYFIST;
			packet.delayTime = 1;
			packet.targetID = in_cpTarget->GetAccountID();
			packet.xPos = 0;
			packet.yPos = 0;
			packet.AID = m_pc->GetAccountID();
			m_pc->Send(sizeof(packet), (char*)&packet);
			m_pc->MultiCast((char*)&packet, sizeof(packet));
		}
		break;
	}
	case SKID_ST_CHASEWALK:
		if (m_pc->GetEffective(EFST_CHASEWALK, 0) != 0)
			castingTM = 0;
		break;
	case SKID_NC_DISJOINT:
		if (!SK_NC_FAW::IsMyFAW(m_pc, in_cpTarget))
			castingTM *= 2;
		break;
	case SKID_SR_TIGERCANNON:
	case SKID_SR_GATEOFHELL:
		if (m_pc->GetEffective(EFST_COMBOATTACK, 0) == 9)
			castingTM = 0;
		break;
	}

	if (!(in_cpSkillTypeInfo->GetFlag() & 4))  // not a fixed cast time
	{
		int skillType = m_pc->m_pcSkill.GetSkillType(SKID);
		if (skillType != 2 && skillType != 3 && m_pc->GetEffective(EFST_MEMORIZE, 0) != 0)
		{
			castingTM /= 2;
			m_pc->UpdateEffective(EFST_MEMORIZE, -1, 0);
			if (m_pc->GetEffective(EFST_MEMORIZE, 0) == 0)
				m_pc->ResetEffective(EFST_MEMORIZE, 0);
		}
		int stat = m_pc->GetDexValue() * 2 + m_pc->GetIntValue();
		if (stat <= 0)
			stat = 0;
		castingTM = (int)(castingTM - castingTM * sqrt(stat / 530.0));
		if (castingTM < 0)
			castingTM = 0;
		m_pc->ReductionPredelay(castingTM);
		if (SKID == SKID_HW_MAGICPOWER)
			castingTM += 700;
	}

	if (castingTM != 0)
	{
		int percent = m_pc->GetEffective(EFST_SLOWCAST, 0) + GetSkillCastTimePercent(SKID);
		if (in_cpSkillTypeInfo->GetProperty() == 1 && m_pc->GetEffective(EFST_WATER_INSIGNIA, 0) == 3)
			percent -= 30;
		if (percent != 0)
			castingTM += percent * castingTM / 100;
	}

	if (castingTM < 400 && m_pc->GetEffective(EFST_DA_SPACE, 0) != 0
		&& in_cpSkillTypeInfo->GetCastStatDelay(level) + in_cpSkillTypeInfo->GetCastFixedDelay(level) != 0)
		castingTM = 400;

	castingTM += fixedTM;
	if (in_bSoulLink != 0)
		castingTM += GetSoulLinkSKCastingTM(SKID, level, castingTM);
	return castingTM;
}

// OFFSET: 0x004E8B30
// FUNCTION: fn_05299
void CPCBattle::SetDropItemOfRace_KILL(int in_Race, ITEMID in_ITID, int in_Percent)
{
	if ((unsigned int)in_Race > 11)  // 0x4e8b38
		return;
	std::map<ITEMID, int>::iterator iter = m_dropItemOfRace_KILL[in_Race].find(in_ITID);
	if (iter != m_dropItemOfRace_KILL[in_Race].end())
	{
		if ((iter->second += in_Percent) == 0)
			m_dropItemOfRace_KILL[in_Race].erase(iter);
	}
	else
	{
		m_dropItemOfRace_KILL[in_Race][in_ITID] = in_Percent;
	}
}

// OFFSET: 0x004E3DD9
// FUNCTION: fn_05180
void CPCBattle::OnDoubleCasting(int in_SKID, int in_targetID, int in_skLevel, int in_spCost)
{
	if (!g_skillTypeInfoMgr.IsSkillCategory(in_SKID, 1))
		return;

	int percent = m_pc->GetEffective(EFST_DOUBLECASTING, 0);
	if (percent == 0)
	{
		m_DoubleCastingSKID = 0;
		return;
	}

	if (m_DoubleCastingSKID != 0)
	{
		if (m_DoubleCastingSKID == in_SKID)
			m_DoubleCastingSKID = 0;
		return;
	}

	if (GetServerRandom(0, 20000) % 100 >= percent)
		return;

	COMMAND_QUEUE command;
	command.commandID = USE_SKILL_IN;
	command.executionTime = timeGetTime() + 500;
	command.sender = m_pc->GetAccountID();
	command.par1 = in_SKID;
	command.par2 = in_targetID;
	command.par3 = in_skLevel;
	command.par4 = 0;
	m_pc->InsertCommand(&command);
	m_DoubleCastingSKID = static_cast<unsigned short>(in_SKID);
}

// OFFSET: 0x004E924C
// FUNCTION: fn_05305
void CPCBattle::SetHomunDBInfo(HOMUN_DBINFO* in_pInfo)
{
	if (in_pInfo == NULL)
		memset(&m_homunDBInfo, 0, sizeof(m_homunDBInfo));
	else
		memcpy_s(&m_homunDBInfo, sizeof(m_homunDBInfo), in_pInfo, sizeof(HOMUN_DBINFO));
}

// OFFSET: 0x004E9512
// FUNCTION: fn_05311
void CPCBattle::SetMerceDBInfo(MERSOL_DBINFO* in_pInfo)
{
	if (in_pInfo == NULL)
	{
		memset(&m_merceDBInfo, 0, sizeof(m_merceDBInfo));
		return;
	}
	memcpy_s(&m_merceDBInfo, sizeof(m_merceDBInfo), in_pInfo, sizeof(m_merceDBInfo));
	m_faith = in_pInfo->faith;
	m_summonCount[0] = in_pInfo->summonCount[0];
	m_summonCount[1] = in_pInfo->summonCount[1];
	m_summonCount[2] = in_pInfo->summonCount[2];
}

// OFFSET: 0x004DEB13
// FUNCTION: fn_05151
CNpcHomun* CPCBattle::GetMyHomun()
{
	if (m_myHomunID == 0)
		return NULL;
	return (CNpcHomun*)CCharacterMgr::GetObj()->FindCharacter(m_myHomunID, NPC_TYPE);
}

// OFFSET: 0x004DF1AB
// FUNCTION: fn_05159
short CPCBattle::IsCallableHomun()
{
	if (m_myHomunID != 0)
		return 0;
	if (m_pc->GetEffective(EFST_GROOMY, 0) != 0)
		return 0;
	if (m_homunDBInfo.modified & 4)
	{
		return 0;
	}
	if (m_homunDBInfo.modified & 2)
		return 2;
	if (m_homunDBInfo.modified & 0x10)
		return 0;
	return 1;
}

// OFFSET: 0x004DF26A
// FUNCTION: fn_05162
short CPCBattle::IsHomunState()
{
	if (m_myHomunID != 0)
	{
		if (m_homunDBInfo.modified & 4)
			return 3;
		if (m_homunDBInfo.modified & 2)
			return 1;
		if (m_homunDBInfo.modified & 0x10)
			return 4;
		return 2;
	}
	return 0;
}

// OFFSET: 0x004DDB2C
// FUNCTION: fn_05118
CNpcHomun* CPCBattle::CallHomun(short in_Flag)
{
	if (m_homunDBInfo.name[0] == '\0')
		return NULL;
	if (m_pc->GetEffective(EFST_GROOMY, 0) != 0)
		return NULL;
	if (m_homunDBInfo.modified & 0x10)
		return NULL;

	switch (in_Flag)
	{
	case 0:
		if (m_homunDBInfo.modified & 4)
			return NULL;
		if (m_homunDBInfo.modified & 2)
			return NULL;
		break;
	case 1:
		if (!(m_homunDBInfo.modified & 2))
			return NULL;
		break;
	case 2:
		if (!(m_homunDBInfo.modified & 4))
			return NULL;
		break;
	}

	const short job = m_homunDBInfo.job;
	PACKET_NZ_NEWNPC packet = { 0 };
	packet.NAID = 0;
	packet.xPos = (short)m_pc->m_pathInfo.m_moveInfo.xPos;
	packet.yPos = (short)m_pc->m_pathInfo.m_moveInfo.yPos;
	packet.xSize = 0;
	packet.ySize = 0;
	packet.force = true;
	packet.spriteType = job;
	packet.npcType = 34;  // HOMUN_TYPE
	packet.direction = 0;
	packet.RegenMinTime = 1;
	packet.RegenMaxTime = 1;
	packet.RegenType = 0;
	strncpy(packet.mapName, m_pc->m_characterInfo.mapName, 16);
	packet.mapName[15] = '\0';
	memcpy_s(packet.NPCName, 24, m_homunDBInfo.name, 24);
	packet.NPCName[23] = '\0';

	CNPC* npc = CCharacterMgr::GetObj()->AddNPC(&packet, m_pc->GetAccountID(), m_pc->GetCharacterID());
	CNpcHomun* homun = (CNpcHomun*)npc;
	if (homun != NULL)
	{
		homun->SetCharInfo(&m_homunDBInfo);
		homun->SetEffectData(m_Homun.m_EfstList);
		homun->LoadSkill(m_Homun.m_Skill);
		homun->UpdateParameterValue(VAR_STATUSATTACKPOWER, 0);
		homun->SetSpeed(m_pc->GetSpeed());
		m_myHomunID = homun->GetAccountID();
		switch (in_Flag)
		{
		case 1:
			homun->ResetModifiedState(2);
			break;
		case 2:
			homun->ResetModifiedState(4);
			break;
		}
	}
	return homun;
}

// OFFSET: 0x004E564B
// FUNCTION: fn_05206
void CPCBattle::RemoveHomun()
{
	CNpcHomun* homun = GetMyHomun();
	if (homun != NULL)
	{
		homun->UpdateHomunDBInfo(&m_homunDBInfo);
		m_Homun.SetHomunData(homun);
		homun->OnMsg(NULL, NULL, CM_DISAPPEAR, 0, 0, 0 , MSGpar::CVar());  // CM_HOMUN_DISAPPEAR
		m_myHomunID = 0;
	}
}

// OFFSET: 0x004E5E35
// FUNCTION: fn_05226
int CPCBattle::RestHomun(int in_bForce)
{
	CNpcHomun* homun = GetMyHomun();
	if (homun != NULL)
	{
		int hp;
		homun->GetParameterValue(VAR_HP, hp);  // VAR_HP
		int limit = homun->GetMaxHP() * 80 / 100;
		if (in_bForce != 0 || hp >= limit)
		{
			homun->SetModifiedState(2);
			homun->OnMsg(NULL, NULL, CM_DISAPPEAR, 0, 0, 0, MSGpar::CVar());  // CM_HOMUN_DISAPPEAR
			m_myHomunID = 0;
			if (m_pc != NULL && m_pc->GetMapRes() != NULL)
			{
				m_pc->GetMapRes()->Insert_QuestArlimiCheck(m_pc->GetAccountID());
			}
			return 1;
		}
	}
	return 0;
}

// OFFSET: 0x004DE54B
// FUNCTION: fn_05133
void CPCBattle::EvolutionHomun()
{
	CNpcHomun* homun = GetMyHomun();
	if (homun != NULL && homun->EvolutionHomun() == 0)
		homun->OnEmotion(ET_SCRATCH);
}

// OFFSET: 0x004E96A6
// FUNCTION: fn_05319
bool CPCBattle::SetReadyMutationHomun()
{
	CNpcHomun* homun = GetMyHomun();
	if (homun == NULL)
		return false;
	if (!homun->IsReadyMutationHomun())
		return false;

	homun->SetModifiedState(0x10);
	homun->OnMsg(NULL, NULL, CM_DISAPPEAR, 0, 0, 0, MSGpar::CVar());  // CM_HOMUN_DISAPPEAR
	m_myHomunID = 0;
	m_pc->OnAddItem(6415, 0, 1, 0, false, (2));  // the homunculus's embryo
	return true;
}

namespace
{
// OFFSET: 0x004DEA1B
// FUNCTION: fn_05150
const HOMUN_DBINFO GetMutationHomunInfo(const HOMUN_DBINFO* in_pInfo, const int in_Job)
{
	HOMUN_DBINFO info = {0};
	const STAT_PLUSTABLE* table = g_zoneScript.GetHomunMutationStatTable(in_Job);
	if (table == NULL)
		return info;

	memcpy_s(&info, sizeof(info), in_pInfo, sizeof(HOMUN_DBINFO));
	info.job = static_cast<short>(in_Job);
	int maxHP = GetServerRandom(table->maxHP.min, table->maxHP.max);
	if (info.maxhp + maxHP > 0x7fff)
		maxHP = 0x7fff - info.maxhp;
	info.maxhp += maxHP;
	info.maxsp += GetServerRandom(table->maxSP.min, table->maxSP.max);
	info.Str += GetServerRandom(table->Str.min, table->Str.max);
	info.Int += GetServerRandom(table->Int.min, table->Int.max);
	info.Vit += GetServerRandom(table->Vit.min, table->Vit.max);
	info.Dex += GetServerRandom(table->Dex.min, table->Dex.max);
	info.Agi += GetServerRandom(table->Agi.min, table->Agi.max);
	info.Luk += GetServerRandom(table->Luk.min, table->Luk.max);
	info.relation = 10.0f;
	return info;
}

// OFFSET: 0x004DE43C
// FUNCTION: fn_05131
CNpcHomun* CreateDummyHomun(const HOMUN_DBINFO& in_Info, const int in_parentAID, const int in_parentGID,
	const char* in_mapName, const int in_xPos, const int in_yPos)
{
	PACKET_NZ_NEWNPC packet;
	memset(&packet, 0, sizeof(packet));
	packet.xSize = 0;
	packet.ySize = 0;
	packet.force = true;
	packet.xPos = static_cast<short>(in_xPos);
	packet.yPos = static_cast<short>(in_yPos);
	packet.spriteType = in_Info.job;
	packet.npcType = 34;  // HOMUN_TYPE
	packet.RegenMinTime = 1;
	packet.RegenMaxTime = 1;
	packet.direction = 0;
	packet.RegenType = 0;
	strncpy(packet.mapName, in_mapName, 16);
	strncpy(packet.NPCName, in_Info.name, 24);
	return (CNpcHomun*)CCharacterMgr::GetObj()->AddNPC(&packet, in_parentAID, in_parentGID);
}
}
  // namespace

// OFFSET: 0x004DFD58
// FUNCTION: fn_05176
bool CPCBattle::MutationHomun(int in_Job)
{
	if (m_pc->m_mapRes == NULL)
		return false;
	if (!(m_homunDBInfo.modified & 0x10))
		return false;
	if (0 == m_pc->GetItemCount(6415))
		return false;

	HOMUN_DBINFO info = GetMutationHomunInfo(&m_homunDBInfo, in_Job);
	if (0 == info.job)
		return false;

	CNpcHomun* homun = CreateDummyHomun(info, m_pc->GetAccountID(), m_pc->GetCharacterID(), m_pc->GetMapRes()->GetName(),
		m_pc->m_pathInfo.m_moveInfo.xPos, m_pc->m_pathInfo.m_moveInfo.yPos);
	if (homun == NULL)
		return false;

	homun->CompleteMutationHomun(m_homunDBInfo.job, &info, m_Homun.m_Skill);
	SetHomunDBInfo(&info);
	m_Homun.m_EfstList.clear();
	m_myHomunID = homun->GetAccountID();
	m_pc->ConsumeItem(6415, 1, NULL, 0);
	return true;
}

// OFFSET: 0x004DE9B6
// FUNCTION: fn_05147
CNpcMercenary* CPCBattle::GetMercenary()
{
	if (m_mercenaryID == 0)
		return NULL;
	return (CNpcMercenary*)CCharacterMgr::GetObj()->FindCharacter(m_mercenaryID, NPC_TYPE);
}

// the player's speed changed: the homunculus and the mercenary walk as fast as their owner
// OFFSET: 0x004DDCC9
// FUNCTION: fn_05119
void CPCBattle::SetHomunSpeed()
{
	CNpcHomun* homun = GetMyHomun();
	if (homun != NULL)
		homun->SetSpeed(m_pc->GetSpeed());
}

// OFFSET: 0x004DDCEE
// FUNCTION: fn_05120
void CPCBattle::SetMercenarySpeed()
{
	CNpcMercenary* mercenary = GetMercenary();
	if (mercenary != NULL)
		mercenary->SetSpeed(m_pc->GetSpeed());
}

// OFFSET: 0x004DF3F1
// FUNCTION: fn_05166
bool CPCBattle::MercenaryCall(enumMercenary_CallType in_Type, int in_Job)
{
	switch (in_Type)
	{
	case CREATE:
		return MercenaryCall_Create(in_Job);
	case LOAD:
		return MercenaryCall_Load();
	}
	return false;
}

// OFFSET: 0x004DF538
// FUNCTION: fn_05168
void CPCBattle::MercenaryCall_Create_After(int in_Job)
{
	m_Mercenary.m_WorkStep = CPCBattleMercenary::WORKSTEP_NONE;
	if (m_Mercenary.isCall() == true)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcbattle.cpp", 0x20cb, "\xc0\xcc\xb9\xcc\xbb\xfd\xbc\xba\xc7\xd1 \xbf\xeb\xba\xb4\xc0\xcc \xc0\xd6\xb4\xd9. charID=%d", m_pc->GetCharacterID());
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcbattle.cpp", 8396, 4, timeGetTime());
		return;
	}

	CPCBattleMercenary::TypicalJobInfo typicalJobInfo;
	if (!m_Mercenary.GetTypicalJobInfo(CNpcMercenary::GetTypicalJob(in_Job), typicalJobInfo))
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcbattle.cpp", 8402, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcbattle.cpp", 8403, "Typical Info reading error charID=%d", m_pc->GetCharacterID());
		return;
	}

	CNpcMercenary* mercenary = (CNpcMercenary*)m_pc->CallMonster(in_Job, m_pc->m_pathInfo.m_moveInfo.xPos,
		m_pc->m_pathInfo.m_moveInfo.yPos, m_pc->m_characterInfo.mapName, g_monParameter.GetMonsterName(in_Job),
		m_pc->GetAccountID(), m_pc->GetCharacterID(), 35);
	if (mercenary == NULL)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcbattle.cpp", 8428, 4, timeGetTime());
		return;
	}

	mercenary->SetSpeed(m_pc->GetSpeed());
	*mercenary = typicalJobInfo;
	m_Mercenary.m_ProxyDB.m_Info = *mercenary;
	m_Mercenary.m_ProxyDB.m_bLoad = true;
	m_Mercenary.m_ProxyDB.m_EffectLength = 0;
	CMercenarySkillMgr::GetObj()->AddSkill(mercenary);
	if (CNpcMercenary::GetTypicalJob(in_Job) != CPCBattleMercenary::JOB_UNUSED)
		++typicalJobInfo.tatal_call_number;
	m_Mercenary.SetCall(TRUE);
	m_Mercenary.UpdateTypicalJobInfo(CNpcMercenary::GetTypicalJob(in_Job), typicalJobInfo);
	SetMercenaryID(mercenary->GetAccountID());
	mercenary->PacketSend_ZC_MER_INIT();
	mercenary->PacketSend_ZC_MER_SKILLINFO_LIST();
	CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CMercenaryLogDB"));
	CMercenaryLogDB* mercenaryLogDB = static_cast<CMercenaryLogDB*>(logWork.get());
	if (mercenaryLogDB != NULL)
	{
		mercenaryLogDB->SetMercenaryLog((CMercenaryLogRecord::enumType)1, mercenary, m_pc);
		CAdvancedDBLogMgr::GetObj()->Request(logWork);
	}
}

// OFFSET: 0x004DF418
// FUNCTION: fn_05167
bool CPCBattle::MercenaryCall_Create(int in_Job)
{
	if (m_Mercenary.GetWorkStep() != CPCBattleMercenary::WORKSTEP_NONE)
		return false;
	if (m_Mercenary.isCall() == true)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcbattle.cpp", 8483, "\xc0\xcc\xb9\xcc\xbb\xfd\xbc\xba\xc7\xd1 \xbf\xeb\xba\xb4\xc0\xcc \xc0\xd6\xb4\xd9. charID=%d", m_pc->GetCharacterID());
		return false;
	}

	CMercenaryCreateADBWork* work = new (std::nothrow) CMercenaryCreateADBWork(m_pc->GetAccountID(), m_pc->GetCharacterID(), in_Job, 1);
	if (work == NULL)
		return false;
	if (!NAsyncDBMgr::GetObj()->RequestWork(work))
	{
		delete work;
		return false;
	}
	const int type = work->GetType();
	const unsigned int identity = work->GetIdentity();
	m_pc->SetEffective(EFST_NOACTION_WAIT, 40000, identity, type, timeGetTime(), 0);
	m_Mercenary.m_WorkStep = (CPCBattleMercenary::enumWorkStep)2;  // the create step
	UpdateAchievement(m_pc, ACHEVENT_MERCENARY_CALL, 1);  // 0x4df529
	return true;
}

// OFFSET: 0x004DF908
// FUNCTION: fn_05170
bool CPCBattle::MercenaryCall_Load()
{
	if (!m_Mercenary.m_ProxyDB.m_bLoad)
		return false;

	CPCBattleMercenary::TypicalJobInfo typicalJobInfo;
	if (!m_Mercenary.GetTypicalJobInfo(CNpcMercenary::GetTypicalJob(m_Mercenary.m_ProxyDB.m_Info.Job), typicalJobInfo))
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcbattle.cpp", 8534, "Typical Info reading error charID=%d", m_pc->GetCharacterID());
		return false;
	}

	CNpcMercenary* mercenary = (CNpcMercenary*)m_pc->CallMonster(m_Mercenary.m_ProxyDB.m_Info.Job, m_pc->m_pathInfo.m_moveInfo.xPos,
		m_pc->m_pathInfo.m_moveInfo.yPos, m_pc->m_characterInfo.mapName, g_monParameter.GetMonsterName(m_Mercenary.m_ProxyDB.m_Info.Job),
		m_pc->GetAccountID(), m_pc->GetCharacterID(), 35);
	if (mercenary == NULL)
		return false;

	mercenary->SetSpeed(m_pc->GetSpeed());
	*mercenary = typicalJobInfo;
	*mercenary = m_Mercenary.m_ProxyDB.m_Info;
	CMercenarySkillMgr::GetObj()->AddSkill(mercenary);
	if (!mercenary->ParseEffectData(m_Mercenary.m_ProxyDB.m_EffectLength, m_Mercenary.m_ProxyDB.m_EffectData))
	{
		mercenary->Release();
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcbattle.cpp", 0x2177, "load skill error charID=%d", m_pc->GetCharacterID());
		return false;
	}
	mercenary->SetStateDBFmt(m_Mercenary.m_ProxyDB.m_StateData, m_Mercenary.m_ProxyDB.m_StateLength);
	SetMercenaryID(mercenary->GetAccountID());
	mercenary->PacketSend_ZC_MER_INIT();
	mercenary->PacketSend_ZC_MER_SKILLINFO_LIST();
	return true;
}

// OFFSET: 0x004DFB2F
// FUNCTION: fn_05172
void CPCBattle::Mercenary_Release(bool in_bSave)
{
	CNpcMercenary* mercenary = GetMercenary();
	if (mercenary == NULL)
		return;
	if (!in_bSave)
	{
		m_Mercenary.m_ProxyDB.m_Info = *mercenary;
		m_Mercenary.m_ProxyDB.m_EffectLength = mercenary->GetEffectDBFmt(m_Mercenary.m_ProxyDB.m_EffectData, 512);
		m_Mercenary.m_ProxyDB.m_StateLength = mercenary->GetStateDBFmt(m_Mercenary.m_ProxyDB.m_StateData, 512);
	}
	SetMercenaryID(0);
	mercenary->Release();
}

// OFFSET: 0x004DF79A
// FUNCTION: fn_05169
void CPCBattle::MercenaryCall_Delete_After(int in_Reason)
{
	m_Mercenary.m_WorkStep = CPCBattleMercenary::WORKSTEP_NONE;
	CNpcMercenary* mercenary = GetMercenary();
	if (mercenary == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcbattle.cpp", 8618, "\xc1\xb8\xc0\xe7\xc7\xcf\xc1\xf6 \xbe\xca\xb4\xc2 \xbf\xeb\xba\xb4\xc0\xbb \xbb\xe8\xc1\xa6\xc7\xcf\xb7\xc1 \xc7\xcf\xbf\xb4\xb4\xd9.charID=%d", m_pc->GetCharacterID());
		return;
	}

	CMercenaryLogRecord::enumType logType = (CMercenaryLogRecord::enumType)6;
	switch (in_Reason)
	{
	case 0:
		m_pc->SendZCMsg(MSI_MER_DIE);
		logType = (CMercenaryLogRecord::enumType)2;
		break;
	case 1:
		m_pc->SendZCMsg(MSI_MER_FINISH);
		logType = (CMercenaryLogRecord::enumType)3;
		break;
	case 2:
		m_pc->SendZCMsg(MSI_MER_RETIRE);
		logType = (CMercenaryLogRecord::enumType)4;
		break;
	case 3:
		m_pc->SendZCMsg(MSI_MER_RUNAWAY);
		logType = (CMercenaryLogRecord::enumType)5;
		break;
	case 4:
		m_pc->SendZCMsg(MSI_MER_RETIRE);
		logType = (CMercenaryLogRecord::enumType)8;
		break;
	}
	{
		CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CMercenaryLogDB"));
		CMercenaryLogDB* mercenaryLogDB = static_cast<CMercenaryLogDB*>(logWork.get());
		if (mercenaryLogDB != NULL)
		{
			mercenaryLogDB->SetMercenaryLog(logType, mercenary, m_pc);
			CAdvancedDBLogMgr::GetObj()->Request(logWork);
		}
	}
	m_Mercenary.SetCall(FALSE);
	m_Mercenary.m_ProxyDB.m_bLoad = false;
	SetMercenaryID(0);
	mercenary->Release();
}

// OFFSET: 0x004DFA5E
// FUNCTION: fn_05171
void CPCBattle::Mercenary_Delete(int in_Reason)
{
	CPCBattleMercenary& mercenary = m_Mercenary;
	const CPCBattleMercenary::enumWorkStep workStep = mercenary.m_WorkStep;
	if (workStep != CPCBattleMercenary::WORKSTEP_NONE)
		return;
	if (GetMercenary() == NULL)
		return;

	CMercenaryDeleteADBWork* work = new (std::nothrow) CMercenaryDeleteADBWork(m_pc->GetAccountID(), m_pc->GetCharacterID(), in_Reason);
	if (work == NULL)
		return;
	if (!NAsyncDBMgr::GetObj()->RequestWork(work))
	{
		delete work;
		return;
	}
	m_pc->SetEffective(EFST_NOACTION_WAIT, 40000, work->GetIdentity(), work->GetType(), timeGetTime(), 0);
	mercenary.m_WorkStep = (CPCBattleMercenary::enumWorkStep)1;  // the delete step
}

// OFFSET: 0x004DFC30
// FUNCTION: fn_05174
void CPCBattle::Mercenary_TYPICALJOBINFO_CHANGED()
{
	CNpcMercenary* mercenary = GetMercenary();
	if (mercenary == NULL)
		return;
	m_Mercenary.UpdateTypicalJobInfo(mercenary->GetTypicalJob(), *mercenary);
}

// OFFSET: 0x004E9571
// FUNCTION: fn_05312
void CPCBattle::SetMercenaryID(int in_ID)
{
	m_mercenaryID = in_ID;
}

// OFFSET: 0x004E99F9
// FUNCTION: fn_05324
void CPCBattle::SetSkillCastTimePercent(unsigned short in_SKID, int in_Percent)
{
	std::map<unsigned short, int>::iterator iter = m_skillCastTimePercent.find(in_SKID);
	if (iter == m_skillCastTimePercent.end())
		m_skillCastTimePercent[in_SKID] = in_Percent;
	else
		m_skillCastTimePercent[in_SKID] += in_Percent;
}

// OFFSET: 0x004DF030
// FUNCTION: fn_05154
int CPCBattle::GetSkillCastTimePercent(unsigned short in_SKID)
{
	std::map<unsigned short, int>::iterator iter = m_skillCastTimePercent.find(in_SKID);
	if (iter == m_skillCastTimePercent.end())
		return 0;
	return iter->second;
}

// OFFSET: 0x004E90A4
// FUNCTION: fn_05301
void CPCBattle::SetHPAmountTime(ITEMID in_ID, unsigned long in_Term, short in_Amount)
{
	std::map<BATTLEITEMKEY, HEAL_REGULARLY_INFO>::iterator iter = m_HPhealRegularlyAmountInfo.find(in_ID);
	if (iter == m_HPhealRegularlyAmountInfo.end())
	{
		HEAL_REGULARLY_INFO info;
		info.Set(in_Term, in_Amount);
		m_HPhealRegularlyAmountInfo.insert(std::pair<BATTLEITEMKEY, HEAL_REGULARLY_INFO>(in_ID, info));
	}
	else
	{
		iter->second.amount += in_Amount;
		if (0 == iter->second.amount)
			m_HPhealRegularlyAmountInfo.erase(iter);
	}
}

// OFFSET: 0x004E9726
// FUNCTION: fn_05320
void CPCBattle::SetSPAmountTime(ITEMID in_ID, unsigned long in_Term, short in_Amount)
{
	std::map<BATTLEITEMKEY, HEAL_REGULARLY_INFO>::iterator iter = m_SPhealRegularlyAmountInfo.find(in_ID);
	if (iter == m_SPhealRegularlyAmountInfo.end())
	{
		HEAL_REGULARLY_INFO info;
		info.Set(in_Term, in_Amount);
		m_SPhealRegularlyAmountInfo.insert(std::pair<BATTLEITEMKEY, HEAL_REGULARLY_INFO>(in_ID, info));
	}
	else
	{
		iter->second.amount += in_Amount;
		if (0 == iter->second.amount)
			m_SPhealRegularlyAmountInfo.erase(iter);
	}
}

// OFFSET: 0x004E9139
// FUNCTION: fn_05302
void CPCBattle::SetHPPercentTime(ITEMID in_ID, unsigned long in_Term, short in_Amount)
{
	std::map<BATTLEITEMKEY, HEAL_REGULARLY_INFO>::iterator iter = m_HPhealRegularlyPercentInfo.find(in_ID);
	if (iter == m_HPhealRegularlyPercentInfo.end())
	{
		HEAL_REGULARLY_INFO info;
		info.Set(in_Term, in_Amount);
		m_HPhealRegularlyPercentInfo.insert(std::pair<BATTLEITEMKEY, HEAL_REGULARLY_INFO>(in_ID, info));
	}
	else
	{
		iter->second.amount += in_Amount;
		if (0 == iter->second.amount)
			m_HPhealRegularlyPercentInfo.erase(iter);
	}
}

// OFFSET: 0x004E97BB
// FUNCTION: fn_05321
void CPCBattle::SetSPPercentTime(ITEMID in_ID, unsigned long in_Term, short in_Amount)
{
	std::map<BATTLEITEMKEY, HEAL_REGULARLY_INFO>::iterator iter = m_SPhealRegularlyPercentInfo.find(in_ID);
	if (iter == m_SPhealRegularlyPercentInfo.end())
	{
		HEAL_REGULARLY_INFO info;
		info.Set(in_Term, in_Amount);
		m_SPhealRegularlyPercentInfo.insert(std::pair<BATTLEITEMKEY, HEAL_REGULARLY_INFO>(in_ID, info));
	}
	else
	{
		iter->second.amount += in_Amount;
		if (0 == iter->second.amount)
			m_SPhealRegularlyPercentInfo.erase(iter);
	}
}

// OFFSET: 0x004DF156
// FUNCTION: fn_05157
int CPCBattle::GetTotalHealRegularlyAmount(std::map<BATTLEITEMKEY, HEAL_REGULARLY_INFO>* in_pInfo)
{
	int total = 0;
	unsigned long now = timeGetTime();
	for (std::map<BATTLEITEMKEY, HEAL_REGULARLY_INFO>::iterator iter = in_pInfo->begin(); iter != in_pInfo->end(); ++iter)
	{
		if (iter->second.nextUpdateTime < now)
		{
			iter->second.nextUpdateTime = iter->second.term + now;
			total += iter->second.amount;
		}
	}
	return total;
}

// OFFSET: 0x004E4D56
// FUNCTION: fn_05200
void CPCBattle::ProcessItemHealRegularly()
{
	if (m_pc->GetState() == CHARACTER_STATE_DEAD)
		return;
	if (m_pc->GetEffective(EFST_BERSERK, 0) > 0)
		return;

	int maxHP = m_pc->GetMaxHP();
	int maxSP = m_pc->GetMaxSP();
	if (m_pc->m_HPAmount < maxHP)
	{
		int percent = GetTotalHealRegularlyAmount(&m_HPhealRegularlyPercentInfo);
		if (percent != 0)
			m_pc->UpdateParameterValue(VAR_HP, percent * maxHP / 100);
		int amount = GetTotalHealRegularlyAmount(&m_HPhealRegularlyAmountInfo);
		if (amount != 0)
			m_pc->UpdateParameterValue(VAR_HP, amount);
	}
	if (m_pc->m_SPAmount < maxSP)
	{
		int percent = GetTotalHealRegularlyAmount(&m_SPhealRegularlyPercentInfo);
		if (percent != 0)
			m_pc->UpdateParameterValue(VAR_SP, percent * maxSP / 100);
		int amount = GetTotalHealRegularlyAmount(&m_SPhealRegularlyAmountInfo);
		if (amount != 0)
			m_pc->UpdateParameterValue(VAR_SP, amount);
	}
}

// OFFSET: 0x004DFBBD
// FUNCTION: fn_05173
void CPCBattle::Mercenary_SaveToProxyDB()
{
	CNpcMercenary* mercenary = GetMercenary();
	if (mercenary == NULL)
		return;
	m_Mercenary.m_ProxyDB.m_Info = *mercenary;
	m_Mercenary.m_ProxyDB.m_EffectLength = mercenary->GetEffectDBFmt(m_Mercenary.m_ProxyDB.m_EffectData, 512);
	m_Mercenary.m_ProxyDB.m_StateLength = mercenary->GetStateDBFmt(m_Mercenary.m_ProxyDB.m_StateData, 512);
}

// OFFSET: 0x004DDD13
// FUNCTION: fn_05121
void CPCBattle::CheckAutoActItem(unsigned char in_Type)
{
	std::map<unsigned char, std::list<AUTO_ACT_ITEMINFO> >::iterator iter = m_autoActItemInfo.find(in_Type);
	if (iter == m_autoActItemInfo.end())
		return;
	for (std::list<AUTO_ACT_ITEMINFO>::iterator info = iter->second.begin(); info != iter->second.end(); ++info)
	{
		const int percent = info->percent;
		if (GetServerRandom(0, 20000) % 1000 < percent)
			AddAutoActItemScript(in_Type, info->itemID, info->time * 1000);
	}
}

// OFFSET: 0x004E4381
// FUNCTION: fn_05195
void CPCBattle::ProcessAutoActItemScript()
{
	unsigned long now = timeGetTime();
	std::list<AUTO_ACT_ITEMSCRIPT>::iterator iter = m_autoActItemScriptList.begin();
	while (iter != m_autoActItemScriptList.end())
	{
		unsigned long current = now;
		unsigned long time = iter->time;
		if (time < current)
		{
		IVItEquipItem* firstItem = m_pc->m_pcitemInventoryMgr.GetEquipedItem(LOCATION_LARM);
		IVItEquipItem* secondItem = m_pc->m_pcitemInventoryMgr.GetEquipedItem(LOCATION_RARM);
		short index = 0;
		if (firstItem != NULL && secondItem != NULL && iter->itemID == firstItem->m_ID && iter->itemID == secondItem->m_ID)
			index = (firstItem->GetRefiningLevel() > secondItem->GetRefiningLevel()) ? firstItem->m_index : secondItem->m_index;
		else if (firstItem != NULL && iter->itemID == firstItem->m_ID)
			index = firstItem->m_index;
		else if (secondItem != NULL && iter->itemID == secondItem->m_ID)
			index = secondItem->m_index;

		if (iter->type == 0)
			g_specialItmMgr.SendMsg(iter->itemID, 10, m_pc->GetAccountID(), index);
		else if (iter->type == 1)
			g_specialItmMgr.SendMsg(iter->itemID, 12, m_pc->GetAccountID(), index);
		else if (iter->type == 2)
			g_specialItmMgr.SendMsg(iter->itemID, 14, m_pc->GetAccountID(), index);
		else if (iter->type == 3)
			g_specialItmMgr.SendMsg(iter->itemID, 16, m_pc->GetAccountID(), index);
		iter = m_autoActItemScriptList.erase(iter);
		}
		else
			++iter;
	}
}

// OFFSET: 0x004DD52B
// FUNCTION: fn_05113
void CPCBattle::AddAutoActItem(unsigned char in_Type, unsigned long in_ItemID, short in_Percent, short in_Time)
{
	std::map<unsigned char, std::list<AUTO_ACT_ITEMINFO> >::iterator iter = m_autoActItemInfo.find(in_Type);
	AUTO_ACT_ITEMINFO info;
	info.itemID = in_ItemID;
	info.percent = in_Percent;
	info.time = in_Time;
	if (iter == m_autoActItemInfo.end())
	{
		std::list<AUTO_ACT_ITEMINFO> infoList;
		infoList.push_back(info);
		m_autoActItemInfo.insert(std::make_pair(in_Type, infoList));
	}
	else
	{
		iter->second.push_back(info);
	}
}

// OFFSET: 0x004E9A85
// FUNCTION: fn_05326
void CPCBattle::SubAutoActItem(unsigned char in_Type, unsigned long in_ItemID, short in_Percent, short in_Time)
{
	std::map<unsigned char, std::list<AUTO_ACT_ITEMINFO> >::iterator iter = m_autoActItemInfo.find(in_Type);
	if (iter == m_autoActItemInfo.end())
		return;
	for (std::list<AUTO_ACT_ITEMINFO>::iterator info = iter->second.begin(); info != iter->second.end(); ++info)
	{
		if (info->itemID == in_ItemID)
		{
			SubAutoActItemScript(in_Type, in_ItemID);
			iter->second.erase(info);
			return;
		}
	}
}

// OFFSET: 0x004DD5E4
// FUNCTION: fn_05114
void CPCBattle::AddAutoActItemScript(unsigned char in_Type, unsigned long in_ItemID, unsigned long in_Time)
{
	for (std::list<AUTO_ACT_ITEMSCRIPT>::iterator iter = m_autoActItemScriptList.begin(); iter != m_autoActItemScriptList.end(); ++iter)
	{
		if (iter->itemID == in_ItemID)
		{
			iter->time = timeGetTime() + in_Time;
			return;
		}
	}

	AUTO_ACT_ITEMSCRIPT script;
	script.itemID = in_ItemID;
	script.time = timeGetTime() + in_Time;
	script.type = in_Type;
	m_autoActItemScriptList.push_back(script);

	IVItEquipItem* firstItem = m_pc->m_pcitemInventoryMgr.GetEquipedItem(LOCATION_LARM);
	IVItEquipItem* secondItem = m_pc->m_pcitemInventoryMgr.GetEquipedItem(LOCATION_RARM);
	short index = 0;
	if (firstItem != NULL && secondItem != NULL && in_ItemID == firstItem->m_ID && in_ItemID == secondItem->m_ID)
		index = (firstItem->GetRefiningLevel() > secondItem->GetRefiningLevel()) ? firstItem->m_index : secondItem->m_index;
	else if (firstItem != NULL && in_ItemID == firstItem->m_ID)
		index = firstItem->m_index;
	else if (secondItem != NULL && in_ItemID == secondItem->m_ID)
		index = secondItem->m_index;

	if (in_Type == 0)
		g_specialItmMgr.SendMsg(in_ItemID, 9, m_pc->GetAccountID(), index);
	else if (in_Type == 1)
		g_specialItmMgr.SendMsg(in_ItemID, 11, m_pc->GetAccountID(), index);
	else if (in_Type == 2)
		g_specialItmMgr.SendMsg(in_ItemID, 13, m_pc->GetAccountID(), index);
	else if (in_Type == 3)
		g_specialItmMgr.SendMsg(in_ItemID, 15, m_pc->GetAccountID(), index);
}

// OFFSET: 0x004E9AE7
// FUNCTION: fn_05327
void CPCBattle::SubAutoActItemScript(unsigned char in_Type, unsigned long in_ItemID)
{
	for (std::list<AUTO_ACT_ITEMSCRIPT>::iterator iter = m_autoActItemScriptList.begin(); iter != m_autoActItemScriptList.end(); ++iter)
	{
		if (iter->itemID == in_ItemID && iter->type == in_Type)
		{
			IVItEquipItem* firstItem = m_pc->m_pcitemInventoryMgr.GetEquipedItem(LOCATION_LARM);
			IVItEquipItem* secondItem = m_pc->m_pcitemInventoryMgr.GetEquipedItem(LOCATION_RARM);
			short index = 0;
			if (firstItem != NULL && secondItem != NULL && in_ItemID == firstItem->m_ID && in_ItemID == secondItem->m_ID)
				index = (firstItem->GetRefiningLevel() > secondItem->GetRefiningLevel()) ? firstItem->m_index : secondItem->m_index;
			else if (firstItem != NULL && in_ItemID == firstItem->m_ID)
				index = firstItem->m_index;
			else if (secondItem != NULL && in_ItemID == secondItem->m_ID)
				index = secondItem->m_index;

			if (iter->type == 0)
				g_specialItmMgr.SendMsg(iter->itemID, 10, m_pc->GetAccountID(), index);
			else if (iter->type == 1)
				g_specialItmMgr.SendMsg(iter->itemID, 12, m_pc->GetAccountID(), index);
			else if (iter->type == 2)
				g_specialItmMgr.SendMsg(iter->itemID, 14, m_pc->GetAccountID(), index);
			else if (iter->type == 3)
				g_specialItmMgr.SendMsg(iter->itemID, 16, m_pc->GetAccountID(), index);
			m_autoActItemScriptList.erase(iter);
			return;
		}
	}
}

// OFFSET: 0x004E53F9
// FUNCTION: fn_05203
void CPCBattle::ProcessTargetAttackedBuff(CCharacter* in_cpTarget, unsigned short in_SKID)
{
	if (in_cpTarget == NULL)
		return;
	if (0 != in_SKID)
	{
		CSkillTypeInfo* skillInfo = g_skillTypeInfoMgr.SearchSkillTypeInfo(in_SKID);
		if (skillInfo == NULL || skillInfo->GetType() != SKILLTYPE_TOCHARACTER)
			return;
	}
	for (std::list<TARGET_ATTACKED_BUFF>::iterator iter = m_targetAttackedBuff.begin(); iter != m_targetAttackedBuff.end(); ++iter)
	{
		TARGET_ATTACKED_BUFF* buff = &*iter;
		if (buff == NULL)
			continue;
		if ((unsigned long)(GetServerRandom(0, 20000) % 100) >= buff->percent)
			continue;
		if (buff->who == 0)
			m_pc->SetEffective(buff->buffType, buff->time, buff->value, 0, 0, 0);
		else
			in_cpTarget->SetEffective(buff->buffType, buff->time, buff->value, 0, 0, 0);
	}
}

// OFFSET: 0x004E9A48
// FUNCTION: fn_05325
void CPCBattle::SetTargetAttackedBuff(unsigned long in_Percent, short in_Who, unsigned short in_BuffType, unsigned long in_Time, unsigned long in_Value)
{
	TARGET_ATTACKED_BUFF buff;
	buff.percent = in_Percent;
	buff.who = in_Who;
	buff.buffType = in_BuffType;
	buff.time = in_Time;
	buff.value = in_Value;
	m_targetAttackedBuff.push_back(buff);
}

// OFFSET: 0x004E5DD0
// FUNCTION: fn_05225
void CPCBattle::ResetTargetAttackedBuff(unsigned long in_Percent, short in_Who, unsigned short in_BuffType, unsigned long in_Time, unsigned long in_Value)
{
	std::list<TARGET_ATTACKED_BUFF>::iterator iter = m_targetAttackedBuff.begin();
	while (iter != m_targetAttackedBuff.end())
	{
		const TARGET_ATTACKED_BUFF* buff = &*iter;
		if (buff != NULL && buff->buffType == in_BuffType && buff->percent == in_Percent && buff->time == in_Time
			&& buff->value == in_Value && buff->who == in_Who)
		{
			m_targetAttackedBuff.erase(iter);
			return;
		}
		++iter;
	}
}

// OFFSET: 0x004DFC68
// FUNCTION: fn_05175
void CPCBattle::ModifyDamage_MATK(CCharacter* in_cpTarget, int& io_Damage)
{
	if (io_Damage <= 0)
		return;

	for (int i = 0; i <= 1; ++i)
	{
		CCharacter* ch;
		int time;
		if (i == 0)
		{
			ch = m_pc;
			time = m_pc->GetAttackedMotionTime();
		}
		else
		{
			ch = in_cpTarget;
			time = m_pc->GetAttackMotionTime() + 500;
		}

		for (std::map<unsigned short, unsigned short>::iterator iter = m_badState_MATK[i].begin(); iter != m_badState_MATK[i].end(); ++iter)
			m_pc->SetHandicapState(iter->first, ch, iter->second, time, 0, 0, 0);

		for (std::map<int, stBADSTATE_EFST_INFO>::iterator iter = m_pc->m_pcBattle.m_badSate_EFST_ATK[2][i].begin(); iter != m_pc->m_pcBattle.m_badSate_EFST_ATK[2][i].end(); ++iter)
			m_pc->SetHandicapStateEFST(ch, iter->first, time, iter->second.wPercent, iter->second.dwKeepTime);
	}
	CheckAutoSpellMagic(in_cpTarget);
}

// OFFSET: 0x004DE9E4
// FUNCTION: fn_05149
int CPCBattle::GetMercenary_Type()
{
	CNpcMercenary* mercenary = GetMercenary();
	if (mercenary == NULL)
		return -1;
	switch (CNpcMercenary::GetTypicalJob(mercenary->GetJob()))
	{
	case CPCBattleMercenary::JOB_ARCHER:
	case CPCBattleMercenary::JOB_SPEARMAN:
	case CPCBattleMercenary::JOB_SWORDMAN:
		return 1;
	case CPCBattleMercenary::JOB_UNUSED:
		return 0;
	}
	return -1;
}

// OFFSET: 0x004DE9D0
// FUNCTION: fn_05148
short CPCBattle::GetMercenaryJob()
{
	CNpcMercenary* mercenary = GetMercenary();
	if (mercenary != NULL)
		return mercenary->GetJob();
	return -1;
}

// OFFSET: 0x004E9945
// FUNCTION: fn_05323
void CPCBattle::SetSkillAutoSpell(unsigned long in_Key, unsigned long in_Percent, unsigned long in_SKID, short in_Level, short in_Who)
{
	SKILL_AUTOSPELL info;
	info.percent = in_Percent;
	info.SKID = in_SKID;
	info.level = in_Level;
	info.who = in_Who;
	std::map<unsigned long, std::list<SKILL_AUTOSPELL> >::iterator iter = m_skillAutoSpellInfo.find(in_Key);
	if (iter == m_skillAutoSpellInfo.end())
	{
		std::list<SKILL_AUTOSPELL> infoList;
		infoList.push_back(info);
		m_skillAutoSpellInfo[in_Key] = infoList;
	}
	else
	{
		iter->second.push_back(info);
	}
}

// OFFSET: 0x004E5D5B
// FUNCTION: fn_05224
void CPCBattle::ResetSkillAutoSpell(unsigned long in_Key, unsigned long in_Percent, unsigned long in_SKID, short in_Level, short in_Who)
{
	std::map<unsigned long, std::list<SKILL_AUTOSPELL> >::iterator iter = m_skillAutoSpellInfo.find(in_Key);
	if (iter == m_skillAutoSpellInfo.end())
		return;
	for (std::list<SKILL_AUTOSPELL>::iterator info = iter->second.begin(); info != iter->second.end(); ++info)
	{
		if (info->percent == in_Percent && info->SKID == in_SKID && info->who == in_Who && info->level == in_Level)
		{
			iter->second.erase(info);
			return;
		}
	}
}

// OFFSET: 0x004DDFF3
// FUNCTION: fn_05126
void CPCBattle::CheckSkillAutoSpell(unsigned long in_SKID, CCharacter* in_cpTarget, short in_xPos, short in_yPos)
{
	std::map<unsigned long, std::list<SKILL_AUTOSPELL> >::iterator iter = m_skillAutoSpellInfo.find(in_SKID);
	if (iter == m_skillAutoSpellInfo.end())
		return;
	for (std::list<SKILL_AUTOSPELL>::iterator info = iter->second.begin(); info != iter->second.end(); ++info)
	{
		if ((unsigned long)(GetServerRandom(0, 20000) % 1000) >= info->percent)
			continue;

		COMMAND_QUEUE command;
		if (info->who == 2)
		{
			command.commandID = USE_AUTOSPELL_GROUND_IN;
			command.par2 = in_xPos;
			command.par3 = in_yPos;
			command.par4 = info->level;
		}
		else
		{
			command.commandID = USE_AUTOSPELL_IN;
			CCharacter* ch = (info->who == 0) ? (CCharacter*)m_pc : in_cpTarget;
			command.par2 = ch->GetAccountID();
			command.par3 = info->level;
		}
		command.executionTime = timeGetTime();
		command.sender = m_pc->GetAccountID();
		command.par1 = info->SKID;
		m_pc->InsertCommand(&command);
	}
}

// OFFSET: 0x004E9E73
// FUNCTION: fn_05330
void CPCBattle::UseAutoSpellToGround(unsigned short in_SKID, short in_xPos, short in_yPos, short in_Level)
{
	int magicPower = m_pc->GetEffective(EFST_MAGICPOWER, 0);
	if (magicPower != 0)
	{
		CSkillTypeInfo* skillInfo = g_skillTypeInfoMgr.SearchSkillTypeInfo(in_SKID);
		if (skillInfo == NULL)
			return;
		if (magicPower & 0xffffff00)
			m_pc->ResetEffective(EFST_MAGICPOWER, 0);
		else if (skillInfo->GetPattern() == 2)
			m_pc->UpdateEffective(EFST_MAGICPOWER, 0x100, 0);
	}

	if (!m_pc->IsSkillEnableMapProperty(in_SKID))
		return;
	if (g_skillTypeInfoMgr.GetType(in_SKID) != 2)
		return;

	MSG_TYPE1_TWODWORD pos;
	pos.data1 = in_xPos;
	pos.data2 = in_yPos;
	g_skillTypeInfoMgr.SendMsg(m_pc, in_SKID, SM_USE_SKILL, in_Level, 0, (int)&pos, MSGpar::CVar());
}

// OFFSET: 0x004E9850
// FUNCTION: fn_05322
void CPCBattle::SetSkillActivate(unsigned long in_ItemID, unsigned long in_SKID, unsigned long in_Percent, unsigned long in_Time)
{
	std::map<unsigned long, std::list<SKILL_ACTIVE> >::iterator iter = m_skillActiveInfo.skillActiveList.find(in_SKID);
	if (iter == m_skillActiveInfo.skillActiveList.end())
	{
		SKILL_ACTIVE info;
		info.itemID = in_ItemID;
		info.SKID = in_SKID;
		info.percent = in_Percent;
		info.time = in_Time;
		info.count = 1;
		std::list<SKILL_ACTIVE> infoList;
		infoList.push_back(info);
		m_skillActiveInfo.skillActiveList[in_SKID] = infoList;
	}
	else
	{
		std::list<SKILL_ACTIVE>& infoList = iter->second;
		for (std::list<SKILL_ACTIVE>::iterator active = infoList.begin(); active != infoList.end(); ++active)
		{
			SKILL_ACTIVE& skill = *active;
			if (skill.itemID == in_ItemID && skill.SKID == in_SKID && skill.percent == in_Percent && skill.time == in_Time)
			{
				++skill.count;
				return;
			}
		}
		SKILL_ACTIVE info;
		info.itemID = in_ItemID;
		info.SKID = in_SKID;
		info.percent = in_Percent;
		info.time = in_Time;
		info.count = 1;
		infoList.push_back(info);
	}
}


// 0x4e5cb6: the last item of its kind ends the running effect, too; an effect that isn't an item's (2000000000 up) always does
// OFFSET: 0x004E5CB6
// FUNCTION: fn_05223
void CPCBattle::ResetSkillActivate(unsigned long in_ItemID, unsigned long in_SKID, unsigned long in_Percent, unsigned long in_Time)
{
	std::map<unsigned long, std::list<SKILL_ACTIVE> >::iterator iter = m_skillActiveInfo.skillActiveList.find(in_SKID);
	if (iter == m_skillActiveInfo.skillActiveList.end())
		return;
	std::list<SKILL_ACTIVE>& list = iter->second;
	for (std::list<SKILL_ACTIVE>::iterator active = list.begin(); active != list.end(); ++active)
	{
		if (active->itemID != in_ItemID || active->percent != in_Percent || active->time != in_Time)
			continue;
		if (in_ItemID >= 2000000000)
		{
			list.erase(active);
			EndSkillActivate(in_ItemID, in_SKID);
		}
		else
		{
			--active->count;
			if (active->count <= 0)
			{
				EndSkillActivate(in_ItemID, in_SKID);
				list.erase(active);
			}
		}
		return;
	}
}

// 0x4de4de, name ours: what ProcessSkillActivate does when the time is over
// OFFSET: 0x004DE4DE
// FUNCTION: fn_05132
void CPCBattle::EndSkillActivate(unsigned long in_ItemID, unsigned long in_SKID)
{
	for (std::list<SKILL_ACTIVE_OPTION>::iterator option = m_skillActiveInfo.skillDeactiveList.begin(); option != m_skillActiveInfo.skillDeactiveList.end(); ++option)
	{
		if (in_ItemID == option->itemID && in_SKID == option->SKID)
		{
			m_skillActiveInfo.lastDeactivatedSkill = in_SKID;
			g_specialItmMgr.SendMsg(in_ItemID, 18, m_pc->GetAccountID(), 0);
			m_skillActiveInfo.lastDeactivatedSkill = 0;
			m_skillActiveInfo.skillDeactiveList.erase(option);
			return;
		}
	}
}

// OFFSET: 0x004DDEEC
// FUNCTION: fn_05125
void CPCBattle::CheckSkillActivate(unsigned long in_SKID)
{
	std::map<unsigned long, std::list<SKILL_ACTIVE> >::iterator iter = m_skillActiveInfo.skillActiveList.find(in_SKID);
	if (iter == m_skillActiveInfo.skillActiveList.end())
		return;

	m_skillActiveInfo.lastActivatedSkill = in_SKID;
	for (std::list<SKILL_ACTIVE>::iterator active = iter->second.begin(); active != iter->second.end(); ++active)
	{
		if ((unsigned long)(GetServerRandom(0, 20000) % 1000) >= active->percent)
			continue;

		for (std::list<SKILL_ACTIVE_OPTION>::iterator option = m_skillActiveInfo.skillDeactiveList.begin(); option != m_skillActiveInfo.skillDeactiveList.end(); ++option)
		{
			if (option->itemID == active->itemID && option->SKID == active->SKID)
			{
				// base bytes: refresh the running entry and return at once (lastActivatedSkill stays set)
				option->time = timeGetTime() + active->time * 1000;
				return;
			}
		}

		SKILL_ACTIVE_OPTION option;
		option.itemID = active->itemID;
		option.SKID = active->SKID;
		option.time = timeGetTime() + active->time * 1000;
		m_skillActiveInfo.skillDeactiveList.push_back(option);
		g_specialItmMgr.SendMsg(active->itemID, 17, m_pc->GetAccountID(), 0);
	}
	m_skillActiveInfo.lastActivatedSkill = 0;
}

// OFFSET: 0x004E5386
// FUNCTION: fn_05202
void CPCBattle::ProcessSkillActivate()
{
	unsigned long now = timeGetTime();
	std::list<SKILL_ACTIVE_OPTION>::iterator option = m_skillActiveInfo.skillDeactiveList.begin();
	while (option != m_skillActiveInfo.skillDeactiveList.end())
	{
		if (option->time < now)
		{
			m_skillActiveInfo.lastDeactivatedSkill = option->SKID;
			g_specialItmMgr.SendMsg(option->itemID, 18, m_pc->GetAccountID(), 0);
			m_skillActiveInfo.lastDeactivatedSkill = 0;
			option = m_skillActiveInfo.skillDeactiveList.erase(option);
		}
		else
		{
			++option;
		}
	}
}

// OFFSET: 0x004DD739
// FUNCTION: fn_05115
void CPCBattle::AddState_SKID(short in_Who, unsigned long in_SKID, short in_State, int in_Percent)
{
	std::map<unsigned long, std::list<SKILL_HANDICAP> >::iterator iter = m_skillHandicapInfo.find(in_SKID);
	SKILL_HANDICAP info;
	info.who = in_Who;
	info.state = in_State;
	info.percent = in_Percent;
	if (iter != m_skillHandicapInfo.end())
	{
		for (std::list<SKILL_HANDICAP>::iterator handicap = iter->second.begin(); handicap != iter->second.end(); ++handicap)
		{
			if (handicap->state == in_State && handicap->who == in_Who)
			{
				handicap->percent += in_Percent;
				return;
			}
		}
		iter->second.push_back(info);
	}
	else
	{
		std::list<SKILL_HANDICAP> infoList;
		infoList.push_back(info);
		m_skillHandicapInfo[in_SKID] = infoList;
	}
}

// OFFSET: 0x004E9C2A
// FUNCTION: fn_05328
void CPCBattle::SubState_SKID(short in_Who, unsigned long in_SKID, short in_State, int in_Percent)
{
	std::map<unsigned long, std::list<SKILL_HANDICAP> >::iterator iter = m_skillHandicapInfo.find(in_SKID);
	if (iter == m_skillHandicapInfo.end())
		return;
	for (std::list<SKILL_HANDICAP>::iterator handicap = iter->second.begin(); handicap != iter->second.end(); ++handicap)
	{
		SKILL_HANDICAP& info = *handicap;
		if (info.state == in_State && info.who == in_Who)
		{
			info.percent -= in_Percent;
			if (info.percent <= 0)
				iter->second.erase(handicap);
			return;
		}
	}
}

// OFFSET: 0x004DE100
// FUNCTION: fn_05127
void CPCBattle::CheckSkillHandicap(unsigned long in_SKID, CCharacter* in_cpTarget, short in_Who)
{
	if (0 == in_Who)
		in_cpTarget = m_pc;
	std::map<unsigned long, std::list<SKILL_HANDICAP> >::iterator iter = m_skillHandicapInfo.find(in_SKID);
	if (iter == m_skillHandicapInfo.end())
		return;
	for (std::list<SKILL_HANDICAP>::iterator handicap = iter->second.begin(); handicap != iter->second.end(); ++handicap)
	{
		if (in_Who != handicap->who)
			continue;
		if (1 == in_Who && !in_cpTarget->IsTarget(m_pc, 0))
			continue;
		m_pc->SetHandicapState(handicap->state, in_cpTarget, handicap->percent, m_pc->GetAttackedMotionTime(), 0, 0, 0);
	}
}

// OFFSET: 0x004DE1AC
// FUNCTION: fn_05128
void CPCBattle::CheckSkillSpecialOption(unsigned long in_SKID, CCharacter* in_cpTarget, short in_xPos, short in_yPos)
{
	CheckSkillAutoSpell(in_SKID, in_cpTarget, in_xPos, in_yPos);
	CheckSkillActivate(in_SKID);
	CheckSkillHandicap(in_SKID, m_pc, 0);
}

// OFFSET: 0x004E8364
// FUNCTION: fn_05286
void CPCBattle::SetAutoSpellMagic(unsigned long in_SKID, short in_Level, short in_Who, int in_Percent)
{
	AUTOSPELL_MAGIC info;
	info.SKID = in_SKID;
	info.level = in_Level;
	info.who = in_Who;
	info.percent = in_Percent;
	m_autoSpellMagicList.push_back(info);
}

// OFFSET: 0x004E5B13
// FUNCTION: fn_05217
void CPCBattle::ResetAutoSpellMagic(unsigned long in_SKID, short in_Level, short in_Who, int in_Percent)
{
	for (std::list<AUTOSPELL_MAGIC>::iterator iter = m_autoSpellMagicList.begin(); iter != m_autoSpellMagicList.end(); ++iter)
	{
		if (iter->SKID == in_SKID && iter->level == in_Level && iter->who == in_Who && iter->percent == in_Percent)
		{
			m_autoSpellMagicList.erase(iter);
			return;
		}
	}
}

// OFFSET: 0x004DDD92
// FUNCTION: fn_05122
void CPCBattle::CheckAutoSpellMagic(CCharacter* in_cpTarget)
{
	for (std::list<AUTOSPELL_MAGIC>::iterator iter = m_autoSpellMagicList.begin(); iter != m_autoSpellMagicList.end(); ++iter)
	{
		const int percent = iter->percent;
		if (GetServerRandom(0, 20000) % 1000 >= percent)
			continue;

		COMMAND_QUEUE command;
		command.commandID = USE_AUTOSPELL_IN;
		command.executionTime = timeGetTime();
		command.sender = m_pc->GetAccountID();
		command.par1 = iter->SKID;
		CCharacter* ch = (iter->who == 0) ? (CCharacter*)m_pc : in_cpTarget;
		command.par2 = ch->GetAccountID();
		command.par3 = iter->level;
		command.par4 = 0;
		m_pc->InsertCommand(&command);
	}
}

// OFFSET: 0x004E82AB
// FUNCTION: fn_05281
void CPCBattle::SetAutoSpell2_MLEATK(int in_Type, int in_SKID, int in_Level, int in_Percent, unsigned int in_ID)
{
	SetAutoSpell2Impl(m_AutoSpell_MLEATK, in_Type, in_SKID, in_Level, in_Percent, in_ID);
}

// OFFSET: 0x004E5A78
// FUNCTION: fn_05212
void CPCBattle::ResetAutoSpell2_MLEATK(int in_Type, int in_SKID, unsigned int in_ID)
{
	ResetAutoSpell2Impl(m_AutoSpell_MLEATK, in_Type, in_SKID, in_ID);
}

// OFFSET: 0x004E833F
// FUNCTION: fn_05285
void CPCBattle::SetAutoSpell2_RANGEATK(int in_Type, int in_SKID, int in_Level, int in_Percent, unsigned int in_ID)
{
	SetAutoSpell2Impl(m_AutoSpell_RANGEATK, in_Type, in_SKID, in_Level, in_Percent, in_ID);
}

// OFFSET: 0x004E5AF4
// FUNCTION: fn_05216
void CPCBattle::ResetAutoSpell2_RANGEATK(int in_Type, int in_SKID, unsigned int in_ID)
{
	ResetAutoSpell2Impl(m_AutoSpell_RANGEATK, in_Type, in_SKID, in_ID);
}

// OFFSET: 0x004DDE9B
// FUNCTION: fn_05124
void CPCBattle::CheckPushingSkill(unsigned long in_SKID, CCharacter* in_cpTarget)
{
	if (m_pushSkillList.size() < 1)
		return;
	std::map<unsigned short, PUSHSKILL_INFO>::iterator iter = m_pushSkillList.find((unsigned short)in_SKID);
	if (iter == m_pushSkillList.end())
		return;
	m_pc->KnuckBack(in_cpTarget, (short)iter->second.data2, 100, 1);
}

// OFFSET: 0x004DF0AA
// FUNCTION: fn_05156
int CPCBattle::GetSoulLinkSKCastingTM(unsigned short in_SKID, short in_Level, int in_CastTime)
{
	const int soulLink = m_pc->GetEffective(EFST_SOULLINK, 0);
	if (soulLink == 0)
		return 0;

	switch (soulLink)
	{
	case 9:
		switch (in_SKID)
		{
		case SKID_MG_SAFETYWALL:
		case SKID_MG_STONECURSE:
		case SKID_HW_GRAVITATION:
			return in_CastTime / 2;
		case SKID_WZ_FIREPILLAR:
			if (in_Level >= 5)
				return in_CastTime / 2;
			break;
		}
	case 19:
		if (CPC::GetCategorySecondJob(m_pc->m_characterInfo.job) == JT_BARD)
		{
			switch (in_SKID)
			{
			case SKID_DC_HUMMING:
			case SKID_DC_DONTFORGETME:
			case SKID_DC_FORTUNEKISS:
			case SKID_DC_SERVICEFORYOU:
				return in_CastTime / 2;
			}
		}
		else
		{
			switch (in_SKID)
			{
			case SKID_BA_WHISTLE:
			case SKID_BA_ASSASSINCROSS:
			case SKID_BA_POEMBRAGI:
			case SKID_BA_APPLEIDUN:
				return in_CastTime / 2;
			}
		}
		break;
	case 12:
		if (in_SKID == SKID_AS_SONICBLOW)
			return in_CastTime;
		break;
	}
	return 0;
}

// OFFSET: 0x004E89E5
// FUNCTION: fn_05298
void CPCBattle::SetDropItemOfMonster_Kill(unsigned short in_MonsterID, ITEMID in_ItemID, int in_Percent)
{
	std::map<unsigned short, std::map<ITEMID, int> >::const_iterator iter = m_dropItemOfMonster_KILL.find(in_MonsterID);
	if (iter != m_dropItemOfMonster_KILL.end())
	{
		std::map<ITEMID, int> itemList = iter->second;
		std::map<ITEMID, int>::iterator item = itemList.find(in_ItemID);
		if (item != itemList.end())
		{
			const int itemID = item->first;
			const int percent = item->second + in_Percent;
			if (percent < 1)
				itemList.erase(itemID);
			if (itemList.size() < 1)
				m_dropItemOfMonster_KILL.erase(in_MonsterID);
		}
		else
		{
			itemList.insert(std::pair<int, int>(in_ItemID, in_Percent));
		}
	}
	else
	{
		std::map<ITEMID, int> itemList;
		itemList.insert(std::pair<int, int>(in_ItemID, in_Percent));
		m_dropItemOfMonster_KILL.insert(std::make_pair(in_MonsterID, itemList));
	}
}

// OFFSET: 0x004DE6E9
// FUNCTION: fn_05139
std::map<int, int>& CPCBattle::GetDropItemOfRace_KILL(const int in_Race)
{
	return m_dropItemOfRace_KILL[in_Race];
}

// OFFSET: 0x004DE6FC
// FUNCTION: fn_05140
bool CPCBattle::GetDropItemOfMonster_Kill(unsigned short in_MonsterID, std::map<ITEMID, int>& out_ItemList)
{
	std::map<unsigned short, std::map<ITEMID, int> >::const_iterator iter = m_dropItemOfMonster_KILL.find(in_MonsterID);
	if (iter != m_dropItemOfMonster_KILL.end())
	{
		out_ItemList = iter->second;
		return true;
	}
	return false;
}

// OFFSET: 0x004E831A
// FUNCTION: fn_05284
void CPCBattle::SetAutoSpell2_MLEATKED_Short(int in_Type, int in_SKID, int in_Level, int in_Percent, unsigned int in_ID)
{
	SetAutoSpell2Impl(m_AutoSpell_MLEATKED_Short, in_Type, in_SKID, in_Level, in_Percent, in_ID);
}

// OFFSET: 0x004E5AD5
// FUNCTION: fn_05215
void CPCBattle::ResetAutoSpell2_MLEATKED_Short(int in_Type, int in_SKID, unsigned int in_ID)
{
	ResetAutoSpell2Impl(m_AutoSpell_MLEATKED_Short, in_Type, in_SKID, in_ID);
}

// OFFSET: 0x004E82F5
// FUNCTION: fn_05283
void CPCBattle::SetAutoSpell2_MLEATKED_Long(int in_Type, int in_SKID, int in_Level, int in_Percent, unsigned int in_ID)
{
	SetAutoSpell2Impl(m_AutoSpell_MLEATKED_Long, in_Type, in_SKID, in_Level, in_Percent, in_ID);
}

// OFFSET: 0x004E5AB6
// FUNCTION: fn_05214
void CPCBattle::ResetAutoSpell2_MLEATKED_Long(int in_Type, int in_SKID, unsigned int in_ID)
{
	ResetAutoSpell2Impl(m_AutoSpell_MLEATKED_Long, in_Type, in_SKID, in_ID);
}

// OFFSET: 0x004E408D
// FUNCTION: fn_05185
void CPCBattle::OperateSkillStdOption(const unsigned short in_SKID, unsigned long in_Func, const unionSkillStdOption& in_Value)
{
	std::map<unsigned short, std::map<unsigned short, unionSkillStdOption> >::iterator iter = m_SkillSTD.find(in_SKID);
	if (iter == m_SkillSTD.end())
	{
		std::map<unsigned short, unionSkillStdOption> optionList;
		optionList.insert(std::make_pair(in_Func, in_Value));
		m_SkillSTD.insert(std::make_pair(in_SKID, optionList));
	}
	else
	{
		std::map<unsigned short, unionSkillStdOption>& optionList = iter->second;
		std::map<unsigned short, unionSkillStdOption>::iterator option = optionList.find((unsigned short)in_Func);
		if (option == optionList.end())
			optionList.insert(std::make_pair(in_Func, in_Value));
		else
			option->second.m_tagSkillData += in_Value.m_tagSkillData;
	}
}

// OFFSET: 0x004DF05D
// FUNCTION: fn_05155
const CPCBattle::unionSkillStdOption* CPCBattle::GetSkillStdOption(unsigned short in_SKID, unsigned long in_Func)
{
	std::map<unsigned short, std::map<unsigned short, unionSkillStdOption> >::iterator iter = m_SkillSTD.find(in_SKID);
	if (iter != m_SkillSTD.end())
	{
		std::map<unsigned short, unionSkillStdOption>& options = iter->second;
		std::map<unsigned short, unionSkillStdOption>::iterator option = options.find((unsigned short)in_Func);
		if (option != options.end())
			return &option->second;
	}
	return NULL;
}

// OFFSET: 0x004E4023
// FUNCTION: fn_05183
void CPCBattle::OperateFUNC_ADDSKILLSP(unsigned short in_SKID, int in_Value)
{
	unionSkillStdOption option;
	memset(&option, 0, sizeof(option));
	option.m_tagSkillSP = in_Value;
	OperateSkillStdOption(in_SKID, 574, option);
}

// OFFSET: 0x004DE587
// FUNCTION: fn_05135
int CPCBattle::GetAdditionalSkillSPCost(unsigned short in_SKID)
{
	const unionSkillStdOption* option = GetSkillStdOption(in_SKID, 574);
	if (option == NULL)
		return 0;
	return option->m_tagSkillSP;
}

// OFFSET: 0x004E3FEE
// FUNCTION: fn_05182
void CPCBattle::OperateFUNC_ADDSKILLDELAY(unsigned short in_SKID, int in_Value)
{
	unionSkillStdOption option;
	memset(&option, 0, sizeof(option));
	option.m_tagSkillDelay = in_Value;
	OperateSkillStdOption(in_SKID, 576, option);
}

// OFFSET: 0x004DE56D
// FUNCTION: fn_05134
int CPCBattle::GetAdditionalSkillDelayTime(unsigned short in_SKID)
{
	const unionSkillStdOption* option = GetSkillStdOption(in_SKID, 576);
	if (option == NULL)
		return 0;
	return option->m_tagSkillDelay;
}

// OFFSET: 0x004E4058
// FUNCTION: fn_05184
void CPCBattle::OperateFUNC_ADDSTATECASTTIME(unsigned short in_SKID, int in_Value)
{
	unionSkillStdOption option;
	memset(&option, 0, sizeof(option));
	option.m_tagSkillStateCastTime = in_Value;
	OperateSkillStdOption(in_SKID, 580, option);
}

// OFFSET: 0x004DE5A1
// FUNCTION: fn_05136
int CPCBattle::GetAdditionalSkillStateCastTime(unsigned short in_SKID)
{
	const unionSkillStdOption* option = GetSkillStdOption(in_SKID, 580);
	if (option == NULL)
		return 0;
	return option->m_tagSkillStateCastTime;
}

// OFFSET: 0x004E8409
// FUNCTION: fn_05288
void CPCBattle::SetBadState_EFSTATK(int in_EfstID, unsigned short in_Percent, unsigned short in_Type, int in_KeepTime, unsigned short in_Who)
{
	if (6 <= in_Type || 2 <= in_Who)
		return;

	std::map<int, stBADSTATE_EFST_INFO>::iterator iter = m_badSate_EFST_ATK[in_Type][in_Who].find(in_EfstID);
	if (iter != m_badSate_EFST_ATK[in_Type][in_Who].end())
	{
		iter->second.wPercent += in_Percent;
		if (iter->second.wPercent == 0)
			m_badSate_EFST_ATK[in_Type][in_Who].erase(iter);
	}
	else
	{
		m_badSate_EFST_ATK[in_Type][in_Who][in_EfstID].wPercent = in_Percent;
		m_badSate_EFST_ATK[in_Type][in_Who][in_EfstID].dwKeepTime = in_KeepTime;
	}
}

// OFFSET: 0x004E5B68
// FUNCTION: fn_05218
void CPCBattle::ResetBadState_EFSTATK()
{
	for (int i = 0; i < 6; ++i)
		for (int j = 0; j < 2; ++j)
			m_badSate_EFST_ATK[i][j].clear();
}

// OFFSET: 0x004DE81A
// FUNCTION: fn_05143
const std::map<int, CPCBattle::CAttackInfoForRace::stValues>& CPCBattle::CAttackInfoForRace::GetInfo(int in_race)
{
	static std::map<int, stValues> blankList;
	std::map<int, std::map<int, stValues> >::const_iterator iter = m_RaceAtkInfo.find(in_race);
	if (iter == m_RaceAtkInfo.end())
		return blankList;
	return iter->second;
}

// OFFSET: 0x004DE768
// FUNCTION: fn_05142
const CPCBattle::CAttackInfoForRace::stValues& CPCBattle::CAttackInfoForRace::GetInfo(int in_race, int in_type)
{
	static stValues blankList;
	std::map<int, std::map<int, stValues> >::const_iterator iter = m_RaceAtkInfo.find(in_race);
	if (m_RaceAtkInfo.end() != iter)
	{
		std::map<int, stValues>::const_iterator info = iter->second.find(in_type);
		if (iter->second.end() != info)
			return info->second;
	}
	return blankList;
}

// OFFSET: 0x004EA24B
// FUNCTION: fn_05346
void CPCBattle::CAttackInfoForRace::add(int in_race, int in_type, int in_value1, int in_value2, int in_value3)
{
	std::map<int, std::map<int, stValues> >::iterator iter = m_RaceAtkInfo.find(in_race);
	switch (in_type)
	{
	case 20001:
	case 20002:
	{
		if (m_RaceAtkInfo.end() != iter)
		{
			std::map<int, stValues>::iterator info = iter->second.find(in_type);
			if (iter->second.end() != info)
			{
				info->second.value1 += in_value1;
				info->second.value2 += in_value2;
				info->second.value3 += in_value3;
				if (info->second.value3 <= 0)
					iter->second.erase(info);
				return;
			}
		}
		m_RaceAtkInfo[in_race][in_type] = stValues(in_value1, in_value2, in_value3);
		break;
	}
	case 20003:
	{
		if (m_RaceAtkInfo.end() != iter)
		{
			std::map<int, stValues>::iterator info = iter->second.find(in_type);
			if (iter->second.end() != info)
			{
				info->second.value1 += in_value1;
				info->second.value2 += in_value2;
				if (info->second.value1 <= 0 && info->second.value2 <= 0)
					iter->second.erase(info);
				return;
			}
		}
		m_RaceAtkInfo[in_race][in_type] = stValues(in_value1, in_value2, in_value3);
		break;
	}
	default:
	{
		if (!EnumConditionState::CEnumConditionStateMgr::GetObj()->IsExist(in_type))
			return;
		if (m_RaceAtkInfo.end() != iter)
		{
			std::map<int, stValues>::iterator info = iter->second.find(in_type);
			if (iter->second.end() != info)
			{
				info->second.value1 += in_value1;
				info->second.value2 += in_value2;
				if (info->second.value1 <= 0)
					iter->second.erase(info);
				return;
			}
		}
		m_RaceAtkInfo[in_race][in_type] = stValues(in_value1, in_value2, 0);
		break;
	}
	}
}

// OFFSET: 0x004DD4E3
// FUNCTION: fn_05112
void CPCBattle::CAttackInfoForRace::AddAttackInfoForRace(int in_race, int in_type, int in_value1, int in_value2, int in_value3)
{
	if (in_race == 9999)
	{
		for (int race = 0; race < CRACE_INFO::RACE_COUNT; ++race)
			add(race, in_type, in_value1, in_value2, in_value3);
	}
	else
	{
		add(in_race, in_type, in_value1, in_value2, in_value3);
	}
}

// OFFSET: 0x004E91CE
// FUNCTION: fn_05303
void CPCBattle::SetHandicapState_Race(int in_race, int in_state, int in_percent, int in_time)
{
	m_AttackInfoForRace.AddAttackInfoForRace(in_race, in_state, in_percent, in_time, 0);
}

// OFFSET: 0x004E9581
// FUNCTION: fn_05313
void CPCBattle::SetNumDef_Race(int in_race, int in_value, int in_percent, int in_time)
{
	m_AttackInfoForRace.AddAttackInfoForRace(in_race, 20001, in_percent, in_value, in_time);
}

// OFFSET: 0x004E95A4
// FUNCTION: fn_05314
void CPCBattle::SetNumMDef_Race(int in_race, int in_value, int in_percent, int in_time)
{
	m_AttackInfoForRace.AddAttackInfoForRace(in_race, 20002, in_percent, in_value, in_time);
}

// OFFSET: 0x004E95F5
// FUNCTION: fn_05316
void CPCBattle::SetPerDef_Self(int in_percent)
{
	m_pc->SetEffective(EFST_SET_PER_DEF, 9999, in_percent, 0, 0, 0);
}

// OFFSET: 0x004E961F
// FUNCTION: fn_05317
void CPCBattle::SetPerMDef_Self(int in_percent)
{
	m_pc->SetEffective(EFST_SET_PER_MDEF, 9999, in_percent, 0, 0, 0);
}

// OFFSET: 0x004E95C7
// FUNCTION: fn_05315
void CPCBattle::SetPerDamage_Race(int in_race, int in_percent, int in_value)
{
	if (in_percent > 0 && in_value > 0)
		return;
	m_AttackInfoForRace.AddAttackInfoForRace(in_race, 20003, in_percent, in_value, 0);
}

