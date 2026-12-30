// PC3rd1_Warlock.obj: the Warlock's skills (base build PDB). Work in progress; the skill pointers are
// function-local statics writing the globals, as the base build has them.
#include "AegisChanges.h"
#include "GameNames.h"
#include "PC.h"
#include "CVarLenPacketPtr.h"
#include "ActorScheduler.h"
#include "NPC.h"
#include "CharacterMgr.h"
#include "MapRes.h"
#include "SectionMgr.h"
#include "MSGpar.h"
#include "PosInfo.h"
#include "ITP.h"
#include "EFFECTIVE_INFO.h"
#include "SkillID.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfo2.h"
#include "SkillTypeInfoMgr.h"
#include "SKILLATTACK_MSG.h"
#include "MSG_TYPE.h"
#include "ZoneEnums.h"
#include "SkillOperationAsb7.h"
#include "ZoneProcessStuff.h"
#include "ZoneSkillGroupUniqueIDGenerator.h"
#include "CInstantVar.h"
#include "PC3rd2_WandererMinstrel.h"  // PAR_SEGREATE_INT_HIGH
#include "Skill.h"
#include "PCSkill.h"
#include "PCBattle.h"
#include "ExpParameter.h"
#include <windows.h>
#include <list>
#include <vector>
#include "Skills/SK_WL_RELEASE.h"
#include "Skills/SK_WL_WHITEIMPRISON.h"
#include "Skills/SK_WL_FROSTMISTY.h"
#include "Skills/SK_WL_SIENNAEXECRATE.h"
#include "Skills/SK_WL_STASIS.h"
#include "Skills/SK_WL_SOULEXPANSION.h"
#include "Skills/SK_WL_JACKFROST.h"
#include "Skills/SK_WL_DRAINLIFE.h"
#include "Skills/SK_WL_HELLINFERNO.h"
#include "Skills/SK_WL_MARSHOFABYSS.h"
#include "Skills/SK_WL_CRIMSONROCK.h"
#include "Skills/SK_WL_SUMMON.h"
#include "Skills/SK_WL_FREEZE_SP.h"
#include "Skills/SK_WL_RADIUS.h"
#include "Skills/SK_WL_TETRAVORTEX.h"
#include "Skills/SK_WL_EARTHSTRAIN.h"
#include "CMyPoint.h"
#include "ESTATE_FROSTMISTY.h"
#include "ESTATE_SPELLBOOK.h"
#include "SectionMgr.h"
#include <windows.h>
#include <list>
#include <vector>

#define CLEVEL m_characterInfo.clevel

// the base calls some CPC virtuals by slot (the PDB names are not settled): plain vtable calls
static __forceinline bool VB0(void* o, int off) { return ((bool(__thiscall*)(void*))(*(void***)o)[off / 4])(o); }
static __forceinline short VS0(void* o, int off) { return ((short(__thiscall*)(void*))(*(void***)o)[off / 4])(o); }

struct AegisPcjob49Pod { int SKID; int skLevel; int zero; };

// OFFSET: 0x004C4252
// FUNCTION: fn_04722
CActor::SKILL_RETURN CPC::WL_RELEASE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg)
{
	static SK_WL_RELEASE* cpSK_WL_RELEASE = (SK_WL_RELEASE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_RELEASE);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->NotifyUseSkill(SKID_WL_RELEASE, in_cpTarget->GetAccountID(), this->GetAccountID(), in_Data.skLevel, true);
	int efst = ESTATE_SPELLBOOK::GetRandomPreservationSKEfstID(this);
	if (efst != 0)
	{
		int a = this->GetEffective(efst, 0);
		int b = this->GetEffective(efst, 1);
		COMMAND_QUEUE cmd;
		cmd.commandID = USE_AUTOSPELL_IN;
		cmd.executionTime = this->GetAttackMotionTime() + timeGetTime();
		cmd.sender = this->GetAccountID();
		cmd.par1 = a;
		cmd.par2 = in_cpTarget->GetAccountID();
		cmd.par3 = b;
		cmd.par4 = 0;
		this->InsertCommand(&cmd);
		this->ResetEffective(efst, 0);
	}
	else
	{
		int i = 0;
		for (int n = 0; n < 5; ++n)
		{
			const int efstID = SK_WL_SUMMON::m_EFSTList[n];
			union
			{
				/* 0000 */ int value;
				struct
				{
					/* 0000 */ unsigned int type : 2;
					/* 0000 */ unsigned int level : 4;
				};
			} summon;
			summon.value = this->GetEffective(efstID, 0);
			if (summon.level > 0)
			{
				this->ResetEffective(efstID, 0);
				COMMAND_QUEUE cmd;
				cmd.commandID = USE_AUTOSPELL_IN;
				cmd.executionTime = this->GetAttackMotionTime() * i + timeGetTime();
				cmd.sender = this->GetAccountID();
				int SKID;
				if (summon.type == 0)
					SKID = SKID_WL_SUMMON_ATK_FIRE;
				else if (summon.type == 1)
					SKID = SKID_WL_SUMMON_ATK_WIND;
				else if (summon.type == 2)
					SKID = SKID_WL_SUMMON_ATK_WATER;
				else
					SKID = SKID_WL_SUMMON_ATK_GROUND;
				cmd.par1 = SKID;
				cmd.par2 = in_cpTarget->GetAccountID();
				cmd.par3 = summon.level;
				cmd.par4 = 0;
				this->InsertCommand(&cmd);
				++i;
				if (in_Data.skLevel <= 1)
					break;
			}
		}
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C4D7D
// FUNCTION: fn_04727
CActor::SKILL_RETURN CPC::WL_WHITEIMPRISON(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WL_WHITEIMPRISON* cpWL_WHITEIMPRISON = (SK_WL_WHITEIMPRISON*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_WHITEIMPRISON);
	this->ReduceSPByUseSkill(in_Data.spCost);
	if (!in_cpTarget->IsActor())
		return SKILL_RETURN_FAIL;
	if (8 == VS0(in_cpTarget, ((0x16c) < 0xc8 ? (0x16c) + 0x28 : (0x16c) < 0x130 ? (0x16c) + 0x24 : (0x16c) + 0x28)))
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL);
		return SKILL_RETURN_FAIL;
	}
	int time = (m_characterInfo.joblevel / 4 + in_Data.skLevel * 3 + 0x32) * 10;
	int dur;
	int tgtType = in_cpTarget->GetType();
	if (tgtType == 0)
	{
		if (this == in_cpTarget)
			dur = 5000;
		else
			dur = cpWL_WHITEIMPRISON->GetLifeTM_when_targetISplayer_and_exclusionOneself(in_Data.skLevel);
	}
	else if (tgtType == 5)
	{
		int a = 0, b = 0;
		in_cpTarget->GetParameterValue(VAR_VIT, a);
		in_cpTarget->GetParameterValue(VAR_LUK, b);
		dur = 0x4e20 - (a + b) / 0x14;
		if (dur <= 0x2710)
			dur = 0x2710;
	}
	else
	{
		return SKILL_RETURN_FAIL;  // base: no answer to the client
	}
	if (SetHandicapState(BODY_IMPRISON, in_cpTarget, time, 0, dur, 0, in_cpTarget->GetType() == PC_TYPE) == 0)
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL);
		return SKILL_RETURN_FAIL;
	}
	in_cpTarget->SetInstantVar(CInstantVar::WL_WHITEIMPRISON_SPELL_LEVEL, in_Data.skLevel);
	in_cpTarget->SetInstantVar(CInstantVar::WL_WHITEIMPRISON_SPELL_SPELL_ACTORAID, this->GetAccountID());
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C38D1
// FUNCTION: fn_04716
CActor::SKILL_RETURN CPC::WL_FROSTMISTY(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WL_FROSTMISTY* cpSK_WL_FROSTMISTY = (SK_WL_FROSTMISTY*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_FROSTMISTY);
	const double add = (3 == GetEffective(EFST_WATER_INSIGNIA, 0)) ? 25 : 0;
	int dmg = (int)((CLEVEL / 100.0) * (int)((in_Data.skLevel + 2) * 100) + add);
	int range = cpSK_WL_FROSTMISTY->GetDamageRange(in_Data.skLevel);
	int x = m_pathInfo.m_moveInfo.xPos, y = m_pathInfo.m_moveInfo.yPos;
	this->ReduceSPByUseSkill(in_Data.spCost);
	MSG_TYPE2_THREEDWORD pod(in_Data.SKID, in_Data.skLevel, 0);
	this->SplashAttack(dmg, (short)x, (short)y, 0, range, range, this->GetAccountID(), &pod, 100, 1);
	return SKILL_RETURN_SUCCESS;
}

namespace
{
// 0x9b is the "is dead" value; a helper of its own because the base loads the vtable before it clears the value
inline bool IsDeadCharacter(CCharacter* in_cpCharacter)
{
	int dead = 0;
	in_cpCharacter->GetParameterValue(VAR_ISMAGICIMMUNE, dead);
	return dead != 0;
}
}

// OFFSET: 0x004C4498
// FUNCTION: fn_04723
CActor::SKILL_RETURN CPC::WL_SIENNAEXECRATE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg)
{
	static SK_WL_SIENNAEXECRATE* cpSK_WL_SIENNAEXECRATE = (SK_WL_SIENNAEXECRATE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_SIENNAEXECRATE);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int chance = m_characterInfo.joblevel / 4 + in_Data.skLevel * 8 + 0x28;
	if (GetServerRandom(0, 20000) % 100 >= chance)
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL);
		return SKILL_RETURN_FAIL;
	}
	this->NotifyUseSkill(SKID_WL_SIENNAEXECRATE, in_cpTarget->GetAccountID(), this->GetAccountID(), in_Data.skLevel, true);
	this->ConsumeItemByUseSkill(0x2cc, 2, true);
	int tx = 0, ty = 0;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, tx);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, ty);
	int range = cpSK_WL_SIENNAEXECRATE->GetApplyEFSTrange(in_Data.skLevel);
	CMapRes* map = this->GetMapRes();

	{
		NEIGHBORHOOD_SECTION sections;
		sections.section[0] = NULL;
		sections.section[1] = NULL;
		sections.section[2] = NULL;
		sections.section[3] = NULL;
		map->m_sectionMgr.GetNeighborhoodSections(tx, ty, range, &sections);
		for (int i = 0; i < 4; ++i)
		{
			std::vector<CCharacter*>* list = sections.section[i];
			if (list == NULL)
				continue;
			for (std::vector<CCharacter*>::iterator it = list->begin(); it != list->end(); ++it)
			{
				CCharacter* ch = *it;
				if (ch == NULL || this == ch || !ch->IsActor())
					continue;
				int x = 0, y = 0;
				ch->GetParameterValue(VAR_CURXPOS, x);
				ch->GetParameterValue(VAR_CURYPOS, y);
				if (abs(tx - x) > range || abs(ty - y) > range)
					continue;
				if (ch->IsTarget(this, 0) == 0)
					continue;
				if (IsDeadCharacter(ch))
					continue;
				static_cast<CActor*>(ch)->SetHandicapState(BODY_STONECURSE, ch, 0x3e8, 0, cpSK_WL_SIENNAEXECRATE->GetSTONECURSElifeTM(in_Data.skLevel), 0, 1);
			}
		}
	}
	return SKILL_RETURN_SUCCESS;
}

#include "NpcPet.h"
#include "NpcHomun.h"
#include "NPCMercenaryV2.h"
#include "NPCElemental.h"
// 0x4c2b4e; name ours
// OFFSET: 0x004C2B4E
// FUNCTION: fn_04708
CCharacter* OwnerOfAsb7(CCharacter* in_cpCharacter)
{
	if (in_cpCharacter != NULL)
	switch (in_cpCharacter->GetType())
	{
	case PC_TYPE:
		return NULL;
	case NPC_MOB_TYPE:
	{
		const unsigned long parent = static_cast<CNPC*>(in_cpCharacter)->m_myParentAID;
		if (parent != 0)
			return CCharacterMgr::GetObj()->FastFindCharacter(parent);
		return NULL;
	}
	case NPC_PET_TYPE:
		return static_cast<CNpcPet*>(in_cpCharacter)->GetOwner();
	case NPC_HO_TYPE:
		return static_cast<CNpcHomun*>(in_cpCharacter)->GetOwner();
	case NPC_MERSOL_TYPE:
		return static_cast<CNpcMercenary*>(in_cpCharacter)->GetOwner();
	case NPC_ELEMENTAL_TYPE:
		return static_cast<CNpcElemental*>(in_cpCharacter)->GetOwner();
	}
	return NULL;
}
// 0x4c2b1a; name ours
// OFFSET: 0x004C2B1A
// FUNCTION: fn_04707
CCharacter* TopOwnerOfAsb7(CCharacter* in_cpCharacter)
{
	CCharacter* owner = OwnerOfAsb7(in_cpCharacter);
	if (owner == NULL)
		return NULL;
	for (int i = 1; i <= 10; ++i)
	{
		CCharacter* next = OwnerOfAsb7(owner);
		if (next == NULL)
			return owner;
		owner = next;
	}
	return NULL;
}

namespace
{
// INLINED
static __forceinline void ApplyStasis(CCharacter* in_cpCh, int in_life, int in_skLevel)
{
	int dead = 0;
	in_cpCh->GetParameterValue(VAR_ISMAGICIMMUNE, dead);
	if (dead != 0)
		return;
	int p0xf = 0, p0x11 = 0;
	in_cpCh->GetParameterValue(VAR_VIT, p0xf);
	in_cpCh->GetParameterValue(VAR_DEX, p0x11);
	int t = in_life - (p0x11 + p0xf) / 0x14 * 0x3e8;
	int dur = 0x2710;
	if (t > 0)
		dur = t + 0x2710;
	in_cpCh->SetEffective(EFST_STASIS, dur, in_skLevel, 0, 0, 0);
}
}

// OFFSET: 0x004C4830
// FUNCTION: fn_04725
CActor::SKILL_RETURN CPC::WL_STASIS(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WL_STASIS* cpSK_WL_STASIS = (SK_WL_STASIS*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_STASIS);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int skLevel = in_Data.skLevel;
	int x = m_pathInfo.m_moveInfo.xPos, y = m_pathInfo.m_moveInfo.yPos;
	int range = cpSK_WL_STASIS->GetApplyRange(skLevel);
	int life = cpSK_WL_STASIS->GetStaticLifeTimeByLevel(skLevel);
	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	this->GetMapRes()->m_sectionMgr.GetNeighborhoodSections(x, y, range, &sections);
	for (int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* section = sections.section[i];
		if (section == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end(); ++it)
		{
			CCharacter* ch = *it;
			if (ch == NULL)
				continue;
			int cx = 0, cy = 0;
			ch->GetParameterValue(VAR_CURXPOS, cx);
			ch->GetParameterValue(VAR_CURYPOS, cy);
			if (abs(x - cx) > range || abs(y - cy) > range)
				continue;
			if (ch->IsItPossible(0) == 0)
			{
				if (ch->GetType() == PC_TYPE)
					continue;
				CCharacter* owner = TopOwnerOfAsb7(ch);
				if (owner != NULL && owner->GetType() == PC_TYPE)
					continue;
			}
			ApplyStasis(ch, life, skLevel);
		}
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C46EE
// FUNCTION: fn_04724
CActor::SKILL_RETURN CPC::WL_SOULEXPANSION(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg)
{
	static SK_WL_SOULEXPANSION* cpSK_WL_SOULEXPANSION = (SK_WL_SOULEXPANSION*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_SOULEXPANSION);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int dmg = (int)((this->GetIntValue() + (in_Data.skLevel + 4) * 100) * (CLEVEL / 100.0));
	int range = cpSK_WL_SOULEXPANSION->GetDamageRange(in_Data.skLevel);
	int x = 0, y = 0;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, x);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, y);
	MSG_TYPE2_THREEDWORD pod(in_Msg.SKID, in_Msg.skLevel, 0);
	this->SplashAttack(dmg, (short)x, (short)y, 0, range, range, this->GetAccountID(), &pod, 100, 2);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C3BFE
// FUNCTION: fn_04718
CActor::SKILL_RETURN CPC::WL_JACKFROST(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WL_JACKFROST* cpSK_WL_JACKFROST = (SK_WL_JACKFROST*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_JACKFROST);
	int atk = cpSK_WL_JACKFROST->GetATKPercent(in_Data.skLevel);
	int range = cpSK_WL_JACKFROST->GetDamageRange(in_Data.skLevel);
	int x = m_pathInfo.m_moveInfo.xPos, y = m_pathInfo.m_moveInfo.yPos;
	this->ReduceSPByUseSkill(in_Data.spCost);
	MSG_TYPE2_THREEDWORD pod(in_Data.SKID, in_Data.skLevel, 0);
	this->SplashAttack(atk, (short)x, (short)y, 0, range, range, this->GetAccountID(), &pod, 100, 5);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C321E
// FUNCTION: fn_04713
CActor::SKILL_RETURN CPC::WL_DRAINLIFE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg)
{
	static SK_WL_DRAINLIFE* cpSK_WL_DRAINLIFE = (SK_WL_DRAINLIFE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_DRAINLIFE);
	this->ReduceSPByUseSkill(in_Data.spCost);
	SKILLATTACK_MSG msg;
	msg.SKID = in_Msg.SKID;
	msg.targetAID = in_Msg.targetAID;
	msg.m_HitCount = 1;
	msg.m_SKLevel = in_Msg.skLevel;
	msg.skLevel = in_Msg.skLevel;
	msg.m_Cell1 = in_Msg.m_Cell1;
	msg.m_Cell2 = in_Msg.m_Cell2;
	msg.actionType = ACTION_SKILL;
	int a = 0, b = 0;
	this->GetParameterValue(VAR_INT, a);
	this->GetParameterValue(VAR_CLEVEL, b);
	int val = (int)((a + in_Msg.skLevel * 200) * (b / 100.0));
	if (static_cast<CActor*>(this)->SkillAttack(&msg, val, 100, false) != 0)
	{
		if (msg.finalDamage > 0 && (in_cpTarget->GetType() == PC_TYPE || in_cpTarget->GetType() == NPC_MOB_TYPE))
		{
			int p37 = 0, p0xb = 0;
			this->GetParameterValue(VAR_CLEVEL, p0xb);
			this->GetParameterValue(VAR_JOBLEVEL, p37);
			int chance = p37 / 5 + in_Msg.skLevel * 4 + 0x46;
			if (GetServerRandom(0, 20000) % 100 < chance)
			{
				const double hpRate = p0xb / 100.0;
				int heal = (int)(hpRate * (in_Msg.skLevel * 8));
				const int damage = msg.finalDamage;
				int maxHp = this->GetMaxHP();
				this->NotifyRecoveryValue2(VAR_HP, (int)(heal / 100.0 * damage), maxHp);
			}
		}
		return SKILL_RETURN_SUCCESS;
	}
	return SKILL_RETURN_FAIL;
}

namespace
{
// Hell Inferno's delayed second hit: 200 ms later it repeats the attack as a fire (property 7) silence skill
class CTask_WL_HELLINFERNO : public ActorScheduler::CTask
{
	SKILLATTACK_MSG m_msg;
	int m_dmg;
public:
	virtual bool operator()(CActor* in_cpActor)
	{
		if (in_cpActor->GetType() == PC_TYPE)
		{
			m_msg.Property = 7;
			m_msg.bSilenceSkill = true;
			static_cast<CPC*>(in_cpActor)->SkillAttack_Manual(&m_msg, m_dmg, 100);
		}
		return true;
	}
	CTask_WL_HELLINFERNO(const SKILLATTACK_MSG& in_msg, int in_dmg)
		: CTask(0x29, timeGetTime()), m_msg(in_msg), m_dmg(in_dmg)
	{
		m_Time = timeGetTime() + 200;
	}
	~CTask_WL_HELLINFERNO() {}
};
}

// OFFSET: 0x004C3A16
// FUNCTION: fn_04717
CActor::SKILL_RETURN CPC::WL_HELLINFERNO(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, const SKILLATTACK_MSG& in_Msg)
{
	static SK_WL_HELLINFERNO* cpSK_WL_HELLINFERNO = (SK_WL_HELLINFERNO*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_HELLINFERNO);
	this->ReduceSPByUseSkill(in_Data.spCost);
	SKILLATTACK_MSG msg;
	msg.SKID = in_Msg.SKID;
	msg.targetAID = in_Msg.targetAID;
	msg.m_HitCount = 1;
	msg.m_SKLevel = in_Msg.skLevel;
	msg.skLevel = in_Msg.skLevel;
	msg.actionType = ACTION_SKILL;
	msg.m_Cell1 = in_Msg.m_Cell1;
	msg.m_Cell2 = in_Msg.m_Cell2;
	int dmg = (int)((in_Msg.skLevel * 300) * (CLEVEL / 100.0) * 0.8);
	InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_WL_HELLINFERNO(msg, dmg)));
	msg.Property = 3;
	msg.bSilenceSkill = true;
	int dmg2 = (int)((CLEVEL / 100.0) * (in_Msg.skLevel * 300) * 0.2);
	SKILL_RETURN result = SKILL_RETURN_SUCCESS;
	if (this->SkillAttack_Manual(&msg, dmg2, 100) != 0)
		SetHandicapState(BODY_BURNNING, in_cpTarget, cpSK_WL_HELLINFERNO->GetBURNNINGSuccessPermil(in_Msg.skLevel), 0,
			cpSK_WL_HELLINFERNO->GetBURNNINGLifeTM(in_Msg.skLevel), 0, 0);
	else
		result = SKILL_RETURN_FAIL;
	return result;
}

// OFFSET: 0x004C3CF9
// FUNCTION: fn_04719
CActor::SKILL_RETURN CPC::WL_MARSHOFABYSS(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, const SKILLATTACK_MSG& in_Msg)
{
	static SK_WL_MARSHOFABYSS* cpSK_WL_MARSHOFABYSS = (SK_WL_MARSHOFABYSS*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_MARSHOFABYSS);
	if (!in_cpTarget->IsActor())
		return SKILL_RETURN_FAIL;
	int flag = 0;
	in_cpTarget->GetParameterValue((unsigned short)0x7d, flag);
	if (flag == 1)
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL_TOTARGET);
		return SKILL_RETURN_FAIL_CONDITION;
	}
	this->ReduceSPByUseSkill(in_Data.spCost);
	if (in_cpTarget->GetEffective(EFST_REFRESH, 0) != 0)
		return SKILL_RETURN_SUCCESS;
	int boss = 0;
	in_cpTarget->GetParameterValue((unsigned short)0x9b, boss);
	if (boss != 0)
		return SKILL_RETURN_SUCCESS;
	this->NotifyUseSkill(SKID_WL_MARSHOFABYSS, in_cpTarget->GetAccountID(), this->GetAccountID(), in_Data.skLevel, true);
	in_cpTarget->ResetEffective(EFST_INC_AGI, 0);
	in_cpTarget->ResetEffective(EFST_WINDWALK, 0);
	in_cpTarget->ResetEffective(EFST_MOVHASTE_POTION, 0);
	int a = 0, b = 0, c = 0;
	this->GetParameterValue((unsigned short)0x10, a);
	this->GetParameterValue((unsigned short)0x12, b);
	this->GetParameterValue((unsigned short)0x37, c);
	int t = 5000;
	int base = (25 - (a + b) / 20) * 1000;
	if (base > 0)
		t = base + 5000;
	in_cpTarget->SetEffective(EFST_MARSHOFABYSS, t, in_Msg.skLevel, a / 10 + c / 2 + 10, 0, 0);
	return SKILL_RETURN_SUCCESS;
}

// --- WL_CRIMSONROCK ---
namespace SkillStuff
{
const std::vector<CActor*> GetNeighborActorList(CMapRes* in_cpMapRes, int in_xPos, int in_yPos, int in_Range);
}

namespace SkillStuff
{
// the functor the skills hand to an area; the 2013 RTTI names it as the base of every *operation
struct Operation_BT
{
	virtual void operator()(CActor* in_cpActor) const = 0;
};
// name ours: Gravity's code walks the list that GetNeighborActorList returns in an inlined helper
inline void ForEachActor(const std::vector<CActor*>& in_List, const Operation_BT& in_Operation)
{
	for (std::vector<CActor*>::const_iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
		in_Operation(*iter);
}
}

namespace
{
struct WL_CRIMSONROCKoperation : public SkillStuff::Operation_BT
{
	CPC* pc;
	int skLevel;
	int dmg;
	int x;
	int y;
	virtual void operator()(CActor* target) const
	{
		if (target == (CActor*)pc || target->IsTarget(pc, 0) == 0)
			return;
		SKILLATTACK_MSG m;
		m.SKID = SKID_WL_CRIMSONROCK;
		m.targetAID = target->GetAccountID();
		m.m_SKLevel = skLevel;
		m.skLevel = skLevel;
		m.m_HitCount = 7;
		m.actionType = ACTION_SPLASH;
		m.m_Flag = 1;
		m.m_Cell1 = (short)x;
		m.m_Cell2 = (short)y;
		m.Property = (char)0xff;
		m.bSilenceSkill = false;
		if (!pc->SkillAttack_Manual(&m, dmg, 100))
			return;
		pc->SetHandicapState(BODY_STUN, target, 400, 1000, 0, 0, 0);
		// knock the target back from the impact cell
		PosInfo from = { 0 };
		from.x = x;
		from.y = y;
		PosInfo to = { 0 };
		target->GetParameterValue(VAR_CURXPOS, to.x);
		target->GetParameterValue(VAR_CURYPOS, to.y);
		PosInfo pushed = { 0 };
		pc->GetPushedPosition(from, to, 3, pushed);
		InstanceCCharacterMgr()->SendMsg((CCharacter*)pc, (CCharacter*)target, CM_KNOCKBACK, pushed.x, pushed.y, 1, MSGpar::CVar());
	}
	WL_CRIMSONROCKoperation(CPC* in_cpPC, int in_SKLevel, int in_Damage, int in_xPos, int in_yPos)
		: pc(in_cpPC), skLevel(in_SKLevel), dmg(in_Damage), x(in_xPos), y(in_yPos) {}
};
}

// OFFSET: 0x004C309C
// FUNCTION: fn_04712
CActor::SKILL_RETURN CPC::WL_CRIMSONROCK(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg)
{
	static SK_WL_CRIMSONROCK* cpSK_WL_CRIMSONROCK = (SK_WL_CRIMSONROCK*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_CRIMSONROCK);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int v = 0;
	this->GetParameterValue(VAR_CLEVEL, v);
	const double add = (3 == this->GetEffective(EFST_FIRE_INSIGNIA, 0)) ? 25 : 0;
	int dmg = (int)((v / 100.0) * (in_Data.skLevel * 300) + 1300.0 + add);
	int x = 0, y = 0;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, x);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, y);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(m_mapRes, x, y, 3),
		WL_CRIMSONROCKoperation(this, in_Data.skLevel, dmg, m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos));
	return SKILL_RETURN_SUCCESS;
}

// --- WL_COMET ---
#include "Skills/SK_WL_COMET.h"
bool IsOn_SA_LANDPROTECTOR(CCharacter* in_cpCharacter);

namespace
{
struct WL_COMEToperation : public SkillStuff::Operation_BT_V2
{
	CPC* pc;
	std::vector<CCharacter*> targets;
	// collector: the actors the caster may hit
	// OFFSET: 0x004C28B1
	// FUNCTION: fn_04703
	virtual void operator()(CCharacter* actor) const
	{
		if (actor == (CActor*)pc || actor->IsTarget(pc, 0) == 0)
			return;
		if (actor->GetType() == SKILL_TYPE)
		{
			if (SKID_WZ_ICEWALL != reinterpret_cast<CSkill*>(actor)->GetSKID())
				return;
		}
		else if (!actor->IsActor())
			return;
		if (IsOn_SA_LANDPROTECTOR(actor))
			return;
		const_cast<WL_COMEToperation*>(this)->targets.push_back(actor);
	}
	void process(int skLevel, int px, int py, int a1, int a2, int a3, int a4)
	{
		for (std::vector<CCharacter*>::iterator it = targets.begin(); it != targets.end(); ++it)
		{
			CActor* t = static_cast<CActor*>(*it);
			SKILLATTACK_MSG m;
			m.SKID = SKID_WL_COMET;
			m.targetAID = t->GetAccountID();
			m.actionType = ACTION_SPLASH;
			m.m_SKLevel = skLevel;
			m.skLevel = skLevel;
			m.m_Cell1 = (short)px;
			m.m_Cell2 = (short)py;
			m.m_HitCount = 0x14;
			m.m_Flag = 1;
			m.Property = (char)0xff;
			m.bSilenceSkill = false;
			int ax = 0, ay = 0;
			t->GetParameterValue(VAR_CURXPOS, ax);
			t->GetParameterValue(VAR_CURYPOS, ay);
			int dmg = a4;
			if (abs(px - ax) <= 3 && abs(py - ay) <= 3)
				dmg = a1;
			else if (abs(px - ax) <= 5 && abs(py - ay) <= 5)
				dmg = a2;
			else if (abs(px - ax) <= 7 && abs(py - ay) <= 7)
				dmg = a3;
			if (pc->SkillAttack_Manual(&m, dmg, 100))
				pc->SetHandicapState(BODY_BURNNING, t, 1000, 0, 0, 0, 0);
		}
	}
	WL_COMEToperation(CPC* in_pc) : pc(in_pc) {}
};
}

// OFFSET: 0x004C2EC2
// FUNCTION: fn_04711
CActor::SKILL_RETURN CPC::WL_COMET(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WL_COMET* cpSK_WL_COMET = (SK_WL_COMET*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_COMET);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int x = in_Data.xPos;
	int y = in_Data.yPos;
	WL_COMEToperation op(this);
	{
		SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(this->GetMapRes(), x, y, 9), op);
	}
	CPC* helper = cpSK_WL_COMET->GetHelper(this, (short)cpSK_WL_COMET->GetSPCost((short)in_Data.skLevel) / 2);
	if (helper == 0)
	{
		this->ConsumeItemByUseSkill(0x2cc, 2, true);
		op.process(in_Data.skLevel, x, y,
			cpSK_WL_COMET->GetMATKPercent(in_Data.skLevel, 1), cpSK_WL_COMET->GetMATKPercent(in_Data.skLevel, 2),
			cpSK_WL_COMET->GetMATKPercent(in_Data.skLevel, 3), cpSK_WL_COMET->GetMATKPercent(in_Data.skLevel, 4));
	}
	else
	{
		helper->ReduceSPByUseSkill(in_Data.spCost / 2);
		int dmg = (int)(CLEVEL / 120.0 * (in_Data.skLevel * 400) + 2500.0);
		op.process(in_Data.skLevel, x, y, dmg, dmg, dmg, dmg);
	}
	return SKILL_RETURN_SUCCESS;
}

// --- WL_CHAINLIGHTNING ---
#include "Skills/SK_WL_CHAINLIGHTNING.h"

// OFFSET: 0x004C2BC0
// FUNCTION: fn_04709
CActor::SKILL_RETURN CPC::WL_CHAINLIGHTNING(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg)
{
	static SK_WL_CHAINLIGHTNING* cpSK_WL_CHAINLIGHTNING = (SK_WL_CHAINLIGHTNING*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_CHAINLIGHTNING);
	this->ReduceSPByUseSkill(in_Data.spCost);
	COMMAND_QUEUE cmd;
	cmd.commandID = USE_AUTOSPELL_IN;
	cmd.executionTime = timeGetTime() + this->GetAttackMotionTime();
	cmd.sender = this->GetAccountID();
	cmd.par1 = 0x8a7;
	cmd.par2 = in_cpTarget->GetAccountID();
	cmd.par4 = 0;
	cmd.par3 = in_Data.skLevel;
	cmd.par7 = MSGpar::PutChars((char)cpSK_WL_CHAINLIGHTNING->GetTransitionATKNum(in_Data.skLevel), 1);
	this->InsertCommand(&cmd);
	return SKILL_RETURN_SUCCESS;
}

// --- WL_READING_SB ---
#include "Skills/SK_WL_READING_SB.h"

struct PACKET_ZC_MAKINGARROW_LIST  // 0x1ad: the item IDs follow
{
	short PacketType;
	unsigned short PacketLength;
};

// OFFSET: 0x004C3EDB
// FUNCTION: fn_04720
CActor::SKILL_RETURN CPC::WL_READING_SB(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WL_READING_SB* cpSK_WL_READING_SB = (SK_WL_READING_SB*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_READING_SB);
	this->ReduceSPByUseSkill(in_Data.spCost);
	typedef std::map<int, int> SBTbl;
	const SBTbl& tbl = cpSK_WL_READING_SB->GetSpellBookList();
	CVarLenPacketPtr<PACKET_ZC_MAKINGARROW_LIST, 20 * sizeof(ITEMID)> packet;
	for (SBTbl::const_iterator it = tbl.begin(); it != tbl.end(); ++it)
	{
		ITEMID key = (ITEMID)it->first;
		if (this->IsExistItem(key, 1, true))
			packet.add((unsigned char*)&key, sizeof(key));
	}
	const int size = packet.size();
	if ((unsigned int)size > sizeof(PACKET_ZC_MAKINGARROW_LIST))
	{
		this->OnDisableItemMove();
		this->SetEffective(EFST_STOP, 0x270f, 1, 0, 0, 0 , false, -1);
		packet->PacketType = HEADER_ZC_MAKINGARROW_LIST;
		packet->PacketLength = (unsigned short)size;
		this->Send(packet->PacketLength, packet);
		return SKILL_RETURN_SUCCESS;
	}
	else
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL_SPELLBOOK);
		return SKILL_RETURN_FAIL_CONDITION;
	}
}

// OFFSET: 0x004C403B
// FUNCTION: fn_04721
void CPC::WL_READING_SBoperation(int in_Key)
{
	this->OnEnableItemMove(0);
	this->ResetEffective(EFST_STOP, 0);
	static SK_WL_READING_SB* cpSK_WL_READING_SB = (SK_WL_READING_SB*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_READING_SB);
	int skid = 0;
	int point = 0;
	int curSK;
	int curPoint;
	if (cpSK_WL_READING_SB->GetSKIDandPOINT(in_Key, skid, point))
	{
		int lvl = this->m_pcSkill.GetSkillLevel((unsigned short)skid, 0);
		if (lvl <= 0)
		{
			this->SkillUseAck(SKID_WL_READING_SB, 0, false, USESKILL_FAIL_SPELLBOOK_DIFFICULT_SLEEP);
			this->SetHandicapState(BODY_SLEEP, (CCharacter*)this, 1000, 0, 0, 0, 0);
			return;
		}
		curSK = 0;
		curPoint = 0;
		ESTATE_SPELLBOOK::GetCurPreservationSK(this, curSK, curPoint);
		if (curSK == 0)
		{
			this->SkillUseAck(SKID_WL_READING_SB, 0, false, USESKILL_FAIL_SPELLBOOK_READING);
			return;
		}
		static SK_WL_FREEZE_SP* cpSK_WL_FREEZE_SP = (SK_WL_FREEZE_SP*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_FREEZE_SP);
		int lvl2 = this->m_pcSkill.GetSkillLevel(SKID_WL_FREEZE_SP, 0);
		if (lvl2 <= 0)
			lvl2 = 1;
		if (curPoint + point > cpSK_WL_FREEZE_SP->GetMaxPreservationPoint(this, lvl2))
		{
			this->SkillUseAck(SKID_WL_READING_SB, 0, false, USESKILL_FAIL_SPELLBOOK_PRESERVATION_POINT);
			return;
		}
		CSkillTypeInfo* ti = g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)skid);
		if (ti)
		{
			int spc = ti->GetSPCost((short)lvl);
			if (this->GetSP() < spc)
			{
				this->SkillUseAck(SKID_WL_READING_SB, 0, false, USESKILL_FAIL_SP_INSUFFICIENT);
				return;
			}
			this->ReduceSPByUseSkill(spc);
			this->SetEffective(curSK, 0x270f, skid, lvl, point, 0 , false, -1);
		}
	}
}

#include "Skills/SK_WL_CHAINLIGHTNING_ATK.h"

// OFFSET: 0x004C2CCD
// FUNCTION: fn_04710
CActor::SKILL_RETURN CPC::WL_CHAINLIGHTNING_ATK(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg, MSGpar::CVar in_Var)
{
	static SK_WL_CHAINLIGHTNING_ATK* cpSK_WL_CHAINLIGHTNING_ATK = (SK_WL_CHAINLIGHTNING_ATK*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_CHAINLIGHTNING_ATK);
	SKILLATTACK_MSG msg;
	msg.SKID = in_Msg.SKID;
	msg.targetAID = in_Msg.targetAID;
	msg.actionType = ACTION_SPLASH;
	msg.m_HitCount = 1;
	msg.m_SKLevel = in_Msg.skLevel;
	msg.skLevel = in_Msg.skLevel;
	msg.m_Cell1 = in_Msg.m_Cell1;
	msg.m_Cell2 = in_Msg.m_Cell2;
	const MSGpar::CHARS count = MSGpar::GetChars(in_Var);
	const int cur = count.second;
	const int total = count.first;
	const double bonus = (3 == GetEffective(EFST_WIND_INSIGNIA, 0)) ? 25 : 0;
	int dmg = (int)((in_Msg.skLevel + 5) * 100 * (m_characterInfo.clevel / 100.0) + bonus + (total - cur) * 100);
	static_cast<CActor*>(this)->SkillAttack(&msg, dmg, 100, true);
	if (cur < total)
	{
		CCharacter* next = cpSK_WL_CHAINLIGHTNING_ATK->SelectTarget(this, in_cpTarget);
		if (next == NULL)
		{
			if (cur >= 4)
				return SKILL_RETURN_SUCCESS;
			next = in_cpTarget;
		}
		COMMAND_QUEUE cmd;
		cmd.commandID = USE_AUTOSPELL_IN;
		cmd.executionTime = timeGetTime() + 0x28a;
		cmd.sender = this->GetAccountID();
		cmd.par1 = 0x8a7;
		cmd.par2 = next->GetAccountID();
		cmd.par3 = in_Data.skLevel;
		cmd.par4 = 0;
		cmd.par7 = MSGpar::PutChars((char)total, (char)(cur + 1));
		this->InsertCommand(&cmd);
	}
	return SKILL_RETURN_SUCCESS;
}

namespace
{
// Tetra Vortex: one elemental hit every 200 ms per consumed state, then one random status on the target
class CTask_WL_TETRAVORTEX : public ActorScheduler::CTask
{
	std::vector<int> m_list;
	int m_idx;
	int m_atk;
	SKILLATTACK_MSG m_msg;
public:
	virtual bool operator()(CActor* in_cpActor)
	{
		CCharacter* ch = InstanceCCharacterMgr()->FastFindCharacter(m_msg.targetAID);
		if (ch == NULL || in_cpActor->m_mapRes != ch->m_mapRes)
			return true;
		if (ch->GetType() == PC_TYPE && static_cast<CPC*>(ch)->IsDeadState())
			return true;
		if (in_cpActor->GetType() != PC_TYPE)
			return true;
		if (m_idx < m_list.size() && m_idx < 4)
		{
			int kind = m_list[m_idx];
			if (kind == 0)
			{
				m_msg.Property = 3;
				static_cast<CPC*>(in_cpActor)->NotifyUseSkill(SKID_WL_TETRAVORTEX_FIRE, m_msg.targetAID, in_cpActor->GetAccountID(), 1, true);
			}
			else if (kind == 1)
			{
				m_msg.Property = 4;
				static_cast<CPC*>(in_cpActor)->NotifyUseSkill(SKID_WL_TETRAVORTEX_WIND, m_msg.targetAID, in_cpActor->GetAccountID(), 1, true);
			}
			else if (kind == 2)
			{
				m_msg.Property = 1;
				static_cast<CPC*>(in_cpActor)->NotifyUseSkill(SKID_WL_TETRAVORTEX_WATER, m_msg.targetAID, in_cpActor->GetAccountID(), 1, true);
			}
			else if (kind == 3)
			{
				m_msg.Property = 2;
				static_cast<CPC*>(in_cpActor)->NotifyUseSkill(SKID_WL_TETRAVORTEX_GROUND, m_msg.targetAID, in_cpActor->GetAccountID(), 1, true);
			}
			static_cast<CPC*>(in_cpActor)->SkillAttack_Manual(&m_msg, m_atk, 100);
			++m_idx;
			m_Time += 200;
			return false;
		}
		const unsigned int count = m_list.size() <= 4 ? m_list.size() : 4;
		int r = GetServerRandom(0, 20000) % count;
		switch (m_list[r])
		{
		case 0: in_cpActor->SetHandicapState(BODY_BURNNING, ch, 1000, 0, 0, 0, 0); break;
		case 1: in_cpActor->SetHandicapState(HEALTH_BLOODING, ch, 10000, 0, 0, 0, 0); break;
		case 2: ch->SetEffective(EFST_FROSTMISTY, ESTATE_FROSTMISTY::GetDefaultLifeTM(ch), m_msg.m_SKLevel, 0, 0, 0); break;
		case 3: in_cpActor->SetHandicapState(BODY_STUN, ch, 1000, 0, 0, 0, 0); break;
		}
		return true;
	}
	CTask_WL_TETRAVORTEX(const SKILLATTACK_MSG& in_msg, int in_atk, std::vector<int> in_list)
		: CTask(0x2a, timeGetTime()), m_list(in_list), m_idx(0), m_atk(in_atk), m_msg(in_msg)
	{
		m_Time = timeGetTime() + 200;
	}
	~CTask_WL_TETRAVORTEX() {}
};
}

// OFFSET: 0x004C4A5E
// FUNCTION: fn_04726
CActor::SKILL_RETURN CPC::WL_TETRAVORTEX(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg, MSGpar::CVar in_Var)
{
	static SK_WL_TETRAVORTEX* cpSK_WL_TETRAVORTEX = (SK_WL_TETRAVORTEX*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_TETRAVORTEX);
	this->ReduceSPByUseSkill(in_Data.spCost);
	std::vector<int> list;
	for (int i = 0; i < 5; ++i)
	{
		unsigned v = this->GetEffective(SK_WL_SUMMON::m_EFSTList[i], 0);
		unsigned cnt = v >> 2;
		if ((int)(cnt & 0xf) > 0)
		{
			list.push_back(v & 3);
			this->ResetEffective(SK_WL_SUMMON::m_EFSTList[i], 0);
		}
	}
	int out = 0;
	in_cpTarget->GetParameterValue(VAR_ISMAGICIMMUNE, out);
	if (out == 0)
	{
		int cellX = m_pathInfo.m_moveInfo.xPos;
		int cellY = m_pathInfo.m_moveInfo.yPos;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_WL_TETRAVORTEX;
		msg.targetAID = in_cpTarget->GetAccountID();
		msg.actionType = ACTION_SPLASH;
		msg.m_HitCount = 1;
		msg.m_SKLevel = in_Data.skLevel;
		msg.skLevel = in_Data.skLevel;
		msg.m_Cell1 = (short)cellX;
		msg.m_Cell2 = (short)cellY;
		msg.bSilenceSkill = false;  // 0x4c4b62
		if (in_Data.skLevel < 6)
		{
			InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_WL_TETRAVORTEX(msg, ((CSkillTypeInfo2*)cpSK_WL_TETRAVORTEX)->GetATKPercent(in_Data.skLevel), list)));
		}
		else
		{
			NEIGHBORHOOD_SECTION sections;
			sections.section[0] = NULL;
			sections.section[1] = NULL;
			sections.section[2] = NULL;
			sections.section[3] = NULL;
			const int range = (short)cpSK_WL_TETRAVORTEX->GetSplashRange(in_Data.skLevel);
			in_cpTarget->GetMapRes()->m_sectionMgr.GetNeighborhoodSections(cellX, cellY, 0x12, &sections);
			for (unsigned int i = 0; i < 4; ++i)
			{
				std::vector<CCharacter*>* section = sections.section[i];
				if (section == NULL)
					continue;
				for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end(); ++it)
				{
					CCharacter* ch = *it;
					if (ch == NULL || this == ch || ch->IsTarget(this, 0) == 0 || in_cpTarget->IsMyArea(ch, range) != 1)
						continue;
					msg.targetAID = ch->GetAccountID();
					InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_WL_TETRAVORTEX(msg, ((CSkillTypeInfo2*)cpSK_WL_TETRAVORTEX)->GetATKPercent(in_Data.skLevel), list)));
				}
			}
		}
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C3432
// FUNCTION: fn_04714
CActor::SKILL_RETURN CPC::WL_EARTHSTRAIN(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WL_EARTHSTRAIN* cpSK_WL_EARTHSTRAIN = (SK_WL_EARTHSTRAIN*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_EARTHSTRAIN);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int x = m_pathInfo.m_moveInfo.xPos;
	int y = m_pathInfo.m_moveInfo.yPos;
	unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	int dir = cpSK_WL_EARTHSTRAIN->GetDirection(CMyPoint(x, y), CMyPoint(in_Data.xPos, in_Data.yPos));
	if (dir == 0)
	{
		for (int i = -7; i <= 7; ++i)
			InstanceCCharacterMgr()->CreateSkill2(group, x + i, y + 1, m_mapRes, 0xcb, m_characterInfo.accountID, timeGetTime() + 0xea60,
				(short)in_Data.skLevel, 0x8a8, dir, 0, 0, -1);
	}
	else if (dir == 2)
	{
		for (int i = -7; i <= 7; ++i)
			InstanceCCharacterMgr()->CreateSkill2(group, x - 1, y + i, m_mapRes, 0xcb, m_characterInfo.accountID, timeGetTime() + 0xea60,
				(short)in_Data.skLevel, 0x8a8, dir, 0, 0, -1);
	}
	else if (dir == 4)
	{
		for (int i = -7; i <= 7; ++i)
			InstanceCCharacterMgr()->CreateSkill2(group, x + i, y - 1, m_mapRes, 0xcb, m_characterInfo.accountID, timeGetTime() + 0xea60,
				(short)in_Data.skLevel, 0x8a8, dir, 0, 0, -1);
	}
	else if (dir == 6)
	{
		for (int i = -7; i <= 7; ++i)
			InstanceCCharacterMgr()->CreateSkill2(group, x + 1, y + i, m_mapRes, 0xcb, m_characterInfo.accountID, timeGetTime() + 0xea60,
				(short)in_Data.skLevel, 0x8a8, dir, 0, 0, -1);
	}
	else
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL_INVALID_DIR);
		return SKILL_RETURN_FAIL_CONDITION;
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C374E
// FUNCTION: fn_04715
void CPC::WL_EARTHSTRAIN_OnTouched(CCharacter* in_cpCh, int in_SKLevel, unsigned long in_SrcAID)
{
	static SK_WL_EARTHSTRAIN* cpSK_WL_EARTHSTRAIN = (SK_WL_EARTHSTRAIN*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_EARTHSTRAIN);
	if (in_cpCh->IsTarget(this, 0) == 0)
		return;
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_WL_EARTHSTRAIN;
	msg.targetAID = in_cpCh->GetAccountID();
	msg.m_SKLevel = (short)in_SKLevel;
	msg.skLevel = (short)in_SKLevel;
	msg.actionType = ACTION_SPLASH;
	msg.m_HitCount = 1;
	msg.srcAID = in_SrcAID;
	msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
	msg.m_HitCount = (short)cpSK_WL_EARTHSTRAIN->GetContinueAtkCnt(in_SKLevel);
	msg.m_Flag = 1;
	const double add = (3 == GetEffective(EFST_EARTH_INSIGNIA, 0)) ? 25 : 0;
	int dmg = (int)((double)(short)m_characterInfo.clevel / 100.0 * (double)((in_SKLevel + 0x14) * 100) + add);
	static_cast<CActor*>(this)->SkillAttack(&msg, dmg, 100, false);
	InstanceCCharacterMgr()->SendMsg((CCharacter*)this, in_cpCh, CM_SETINVINCIBLE, 500, 0x8a8, 0, MSGpar::CVar());
}
