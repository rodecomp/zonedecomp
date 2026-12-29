// PC3rd1_Archbishop.obj: the Arch Bishop's skills that need a unit of their own (base build PDB; Epiclesis, Renovatio,
// Secrament, Expiatio, Canto Candidus, Clementia, Praefatio, Lauda Agnus, Lauda Ramus, Judex, Adoramus, Silentium,
// Clearance, Cheal) and SkillStuff::PartyOperation. The skill pointers other units reference are globals.
#include "AegisChanges.h"
#include "GameNames.h"
#include "PC.h"
#include "NPC.h"
#include "CharacterMgr.h"
#include "MapRes.h"
#include "SectionMgr.h"
#include "MSGpar.h"
#include "SkillID.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfo2.h"
#include "SkillTypeInfoMgr.h"
#include "SKILLATTACK_MSG.h"
#include "MSG_TYPE.h"
#include "ZoneEnums.h"
#include "ZoneProcessStuff.h"
#include "ZoneSkillGroupUniqueIDGenerator.h"
#include "CInstantVar.h"
#include "PCSkill.h"
#include "MyRect.h"
#include "Skills/SK_AB_ADORAMUS.h"
#include "Skills/SK_AB_CANTO.h"
#include "Skills/SK_AB_CHEAL.h"
#include "Skills/SK_AB_CLEARANCE.h"
#include "Skills/SK_AB_CLEMENTIA.h"
#include "Skills/SK_AB_EPICLESIS.h"
#include "Skills/SK_AB_EXPIATIO.h"
#include "Skills/SK_AB_JUDEX.h"
#include "Skills/SK_AB_LAUDAAGNUS.h"
#include "Skills/SK_AB_LAUDARAMUS.h"
#include "Skills/SK_AB_PRAEFATIO.h"
#include "Skills/SK_AB_RENOVATIO.h"
#include "Skills/SK_AB_SECRAMENT.h"
#include "Skills/SK_AB_SILENTIUM.h"
#include "../../common/packet.h"
#include <windows.h>
#include <mmsystem.h>
#include <list>
#include <vector>



namespace SkillStuff
{
struct Operation_BT
{
public:
	virtual void operator()(CActor*) const = 0;
};

// OFFSET: 0x00452B8A
// FUNCTION: fn_02605
inline void PartyOperation(CPC* in_cpPC, int in_Range, Operation_BT& in_Op, bool in_IncludeSelf)
{
	if (in_cpPC->m_groupMember.size() <= 0)
	{
		if (in_IncludeSelf && !in_cpPC->IsDeadState())
			in_Op(in_cpPC);
		return;
	}
	for (std::list<unsigned long>::iterator it = in_cpPC->m_groupMember.begin(); it != in_cpPC->m_groupMember.end(); ++it)
	{
		CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(*it, 0);
		if (ch != NULL && in_cpPC->IsMyArea(ch, in_Range) && !((CPC*)ch)->IsDeadState())
			in_Op((CActor*)ch);
	}
}
}

// OFFSET: 0x004B9AC3
// FUNCTION: fn_04571
CActor::SKILL_RETURN CPC::AB_EPICLESIS(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_AB_EPICLESIS* cpSK_AB_EPICLESIS = (SK_AB_EPICLESIS*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_AB_EPICLESIS);
	int range = cpSK_AB_EPICLESIS->GetGNDRange(1);
	CMyRect rect(in_Data.xPos - range, in_Data.yPos - range, range * 2, range * 2);
	if (cpSK_AB_EPICLESIS->IsDUPLICATE(this, rect))
	{
		this->SkillUseAck(SKID_AB_EPICLESIS, 0, false, USESKILL_FAIL_DUPLICATE_RANGEIN);
		return SKILL_RETURN_FAIL_CONDITION;
	}
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(0x302d, 1, false);
	this->ConsumeItemByUseSkill(0x20b, 1, false);
#define mgr CCharacterMgr::GetObj()
	CSkill* skill = mgr->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), in_Data.xPos, in_Data.yPos,
		m_mapRes, 0xca, this->GetAccountID(), cpSK_AB_EPICLESIS->GetLifeTime(in_Data.skLevel) + timeGetTime(), (short)in_Data.skLevel, SKID_AB_EPICLESIS, 1, 0,
		0, -1);
#undef mgr
	return skill != NULL ? SKILL_RETURN_SUCCESS : SKILL_RETURN_FAIL;
}

// OFFSET: 0x004B9C52
// FUNCTION: fn_04572
void CPC::AB_EPICLESIS_OnTouched(CCharacter* in_cpTarget, int in_SKLevel)
{
	if ((in_cpTarget->GetEffectState() & EFFECTSTATE_MADOGEAR) != 0)  // 0x4b9c52: not in a mado gear
		return;
	if (in_cpTarget->GetType() != PC_TYPE)
		return;
	int dead = 0;
	in_cpTarget->GetParameterValue(VAR_ISMAGICIMMUNE, dead);
	if (dead != 0)
		return;
	if (in_cpTarget->IsRightProperty(PROPERTY_UNDEAD))
		return;
	if (in_cpTarget->GetEffective(EFST_BERSERK, 0))
		return;
	static SK_AB_EPICLESIS* cpSK_AB_EPICLESIS = (SK_AB_EPICLESIS*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_AB_EPICLESIS);
	int sp = 0;
	int hp = 0;
	in_cpTarget->GetParameterValue(VAR_MAXSP, sp);
	in_cpTarget->GetParameterValue(VAR_MAXHP, hp);
	((CPC*)in_cpTarget)->NotifyRecoveryValue(5, (int)((double)cpSK_AB_EPICLESIS->GetRecoveryHPpercent(in_SKLevel) / 100.0 * hp), hp);
	((CPC*)in_cpTarget)->NotifyRecoveryValue(7, (int)((double)cpSK_AB_EPICLESIS->GetRecoverySPpercent(in_SKLevel) / 100.0 * sp), sp);
	((CPC*)in_cpTarget)->SetInvincibleTimeInfo(3000, SKID_AB_EPICLESIS);
	in_cpTarget->SetEffective(EFST_EPICLESIS, 0x270f, cpSK_AB_EPICLESIS->GetMAXHPPercent(in_SKLevel), 0, 0, 0);
}

namespace
{
// 0x4b924e; name ours
class AB_RENOVATIOoperation : public SkillStuff::Operation_BT
{
public:
	const unsigned long m_casterAID;
	const int m_lifeTM;
	const int m_level;
	const int m_percent;
	// OFFSET: 0x004B924E
	// FUNCTION: fn_04561
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->GetType() != PC_TYPE)
			return;
		CCharacter* caster = CCharacterMgr::GetObj()->FindCharacter(m_casterAID, 0);
		int dead = 0;
		in_cpActor->GetParameterValue(VAR_ISMAGICIMMUNE, dead);
		if (dead != 0)
			return;
		static_cast<CPC*>(in_cpActor)->NotifyUseSkill(SKID_AB_RENOVATIO, in_cpActor->GetAccountID(), in_cpActor->GetAccountID(),
			caster == in_cpActor ? m_level : -1, true);
		in_cpActor->SetEffective(EFST_RENOVATIO, m_lifeTM, m_casterAID, m_percent, 0, 0);
	}
	AB_RENOVATIOoperation(unsigned long in_casterAID, int in_lifeTM, int in_level, int in_percent)
		: m_casterAID(in_casterAID), m_lifeTM(in_lifeTM), m_level(in_level), m_percent(in_percent)
	{
	}
};
}

// OFFSET: 0x004BA2B5
// FUNCTION: fn_04578
CActor::SKILL_RETURN CPC::AB_RENOVATIO(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_AB_RENOVATIO* cpSK_AB_RENOVATIO = (SK_AB_RENOVATIO*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_AB_RENOVATIO);
	// 0x4ba2e6 (sic): the level of the last cast is kept once for all players, not for the caster
	static int lastLevel = 0;
	if (lastLevel > in_Data.skLevel && this->GetEffective(EFST_RENOVATIO, 0) != 0)
		return SKILL_RETURN_FAIL;
	lastLevel = in_Data.skLevel;
	this->ReduceSPByUseSkill(in_Data.spCost);
	AB_RENOVATIOoperation op(this->GetAccountID(), cpSK_AB_RENOVATIO->GetLifeTime(in_Data.skLevel), in_Data.skLevel,
		cpSK_AB_RENOVATIO->GetHPRecoveryPercent(in_Data.skLevel));
	SkillStuff::PartyOperation(this, cpSK_AB_RENOVATIO->GetApplyRange(in_Data.skLevel), op, true);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004BA3CE
// FUNCTION: fn_04579
CActor::SKILL_RETURN CPC::AB_SECRAMENT(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_AB_SECRAMENT* cpSK_AB_SECRAMENT = (SK_AB_SECRAMENT*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_AB_SECRAMENT);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int dead = 0;
	in_cpTarget->GetParameterValue(VAR_ISMAGICIMMUNE, dead);
	if (dead == 0)
	{
		// 0x4ba3ce: the caller notifies the skill
		in_cpTarget->SetEffective(EFST_AB_SECRAMENT, cpSK_AB_SECRAMENT->GetLifeTime(in_Data.skLevel), in_Data.skLevel,
			cpSK_AB_SECRAMENT->GetFixedCastingReducePercent(in_Data.skLevel), 0, 0);
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004B9E03
// FUNCTION: fn_04573
CActor::SKILL_RETURN CPC::AB_EXPIATIO(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_AB_EXPIATIO* cpSK_AB_EXPIATIO = (SK_AB_EXPIATIO*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_AB_EXPIATIO);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int dead = 0;
	in_cpTarget->GetParameterValue(VAR_ISMAGICIMMUNE, dead);
	if (dead == 0)
		in_cpTarget->SetEffective(EFST_EXPIATIO, cpSK_AB_EXPIATIO->GetLifeTime(in_Data.skLevel), in_Data.skLevel, 0, 0, 0);
	return SKILL_RETURN_SUCCESS;
}

namespace
{
// Canto Candidus / Clementia style buff applied to each party member in range.
class AB_CANTOoperation : public SkillStuff::Operation_BT
{
public:
	CPC* m_caster;
	int m_level;
	int m_lifeTM;
	int m_value;
	// OFFSET: 0x004B8DAF
	// FUNCTION: fn_04555
	virtual void operator()(CActor* in_cpActor) const
	{

		CCharacter* target = (CCharacter*)in_cpActor;
		int dead = 0;
		target->GetParameterValue(VAR_ISMAGICIMMUNE, dead);
		if (dead != 0)
			return;
		target->SetEffective(EFST_INC_AGI, m_lifeTM, m_value, 0, 0, 0);
		if (target->GetType() == PC_TYPE)
		{
			int id = (target == m_caster) ? m_level : -1;
			((CPC*)target)->NotifyUseSkill(SKID_AB_CANTO, target->GetAccountID(), target->GetAccountID(), id, true);
		}
	}
	AB_CANTOoperation(CPC* in_caster, int in_level, int in_lifeTM, int in_value)
		: m_caster(in_caster), m_level(in_level), m_lifeTM(in_lifeTM), m_value(in_value)
	{
	}
};
}

// OFFSET: 0x004B962C
// FUNCTION: fn_04566
CActor::SKILL_RETURN CPC::AB_CANTO(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_AB_CANTO* cpAB_CANTO = (SK_AB_CANTO*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_AB_CANTO);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int lv = m_pcSkill.GetSkillLevel(SKID_AL_INCAGI, 0);
	if (lv <= 0)
		return SKILL_RETURN_FAIL_CONDITION;
	AB_CANTOoperation op(this, in_Data.skLevel, cpAB_CANTO->GetLifeTM(in_Data.skLevel), lv + m_characterInfo.joblevel / 10);
	SkillStuff::PartyOperation(this, cpAB_CANTO->GetApplyRadiusRange(in_Data.skLevel), op, true);
	return SKILL_RETURN_SUCCESS;
}

namespace
{
// Canto Candidus / Clementia style buff applied to each party member in range.
class AB_CLEMENTIAoperation : public SkillStuff::Operation_BT
{
public:
	CPC* m_caster;
	int m_level;
	int m_blessingLevel;  // +0xc (name ours)
	int m_lifeTM;
	int m_value;
	// OFFSET: 0x004B8E6E
	// FUNCTION: fn_04557
	virtual void operator()(CActor* in_cpActor) const
	{

		CCharacter* target = (CCharacter*)in_cpActor;
		int dead = 0;
		target->GetParameterValue(VAR_ISMAGICIMMUNE, dead);
		if (dead != 0)
			return;
		// 0x4b8eb4: the stat bonus and the hit bonus
		CCharacterMgr::GetObj()->SendMsg(NULL, target, CM_BLESSING_FROM_ACOLYTE, m_value + m_blessingLevel, m_lifeTM, m_value + m_blessingLevel * 2, MSGpar::CVar());
		if (target->GetType() == PC_TYPE)
		{
			int id = (target == m_caster) ? m_level : -1;
			((CPC*)target)->NotifyUseSkill(SKID_AB_CLEMENTIA, target->GetAccountID(), target->GetAccountID(), id, true);
		}
	}
	AB_CLEMENTIAoperation(CPC* in_caster, int in_level, int in_blessingLevel, int in_lifeTM, int in_value)
		: m_caster(in_caster), m_level(in_level), m_blessingLevel(in_blessingLevel), m_lifeTM(in_lifeTM), m_value(in_value)
	{
	}
};
}

// OFFSET: 0x004B991E
// FUNCTION: fn_04569
CActor::SKILL_RETURN CPC::AB_CLEMENTIA(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_AB_CLEMENTIA* cpAB_CLEMENTIA = (SK_AB_CLEMENTIA*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_AB_CLEMENTIA);
	int lv = m_pcSkill.GetSkillLevel(SKID_AL_BLESSING, 0);
	if (lv <= 0)
		return SKILL_RETURN_FAIL_CONDITION;
	this->ReduceSPByUseSkill(in_Data.spCost);
	AB_CLEMENTIAoperation op(this, in_Data.skLevel, lv, cpAB_CLEMENTIA->GetLifeTM(in_Data.skLevel), m_characterInfo.joblevel / 10);
	SkillStuff::PartyOperation(this, cpAB_CLEMENTIA->GetApplyRadiusRange(in_Data.skLevel), op, true);
	return SKILL_RETURN_SUCCESS;
}

namespace
{
// Praefatio: collects the living party members in range, then buffs them with the size of the group.
class AB_PRAEFATIOoperation : public SkillStuff::Operation_BT
{
public:
	std::vector<CActor*> m_members;
	virtual void operator()(CActor* in_cpActor) const
	{
		const_cast<AB_PRAEFATIOoperation*>(this)->m_members.push_back(in_cpActor);
	}
	// OFFSET: 0x004BAA7E
	// FUNCTION: fn_04584
	void operation(const CPC* in_cpPC, int in_Level, int in_LifeTime, int in_DefenceNum, int in_DefencePercent)
	{
		int count = (int)m_members.size();
		for (std::vector<CActor*>::iterator it = m_members.begin(); it != m_members.end(); ++it)
		{
			CCharacter* member = *it;
			int dead = 0;
			member->GetParameterValue(VAR_ISMAGICIMMUNE, dead);
			if (dead != 0)
				return;  // base: stops at the first dead member
			CCharacterMgr::GetObj()->SendMsg((CCharacter*)in_cpPC, member, CM_SETEFFECTIVE, 0x13, in_LifeTime, in_DefenceNum + 1, MSGpar::CVar());
			int maxHP = 0;
			member->GetParameterValue(VAR_MAXHP, maxHP);
			int amount = (int)((double)((in_DefencePercent + 2 * count) * maxHP) / 100.0);
			CCharacterMgr::GetObj()->SendMsg((CCharacter*)in_cpPC, member, CM_SETEFFECTIVE, 0x31, in_LifeTime, amount, MSGpar::CVar());
			if (member->GetType() == PC_TYPE)
			{
				int id = (in_cpPC == (const CPC*)member) ? in_Level : -1;
				((CPC*)member)->NotifyUseSkill(SKID_AB_PRAEFATIO, member->GetAccountID(), member->GetAccountID(), id, true);
			}
		}
	}
};
}

// OFFSET: 0x004BA1B6
// FUNCTION: fn_04577
CActor::SKILL_RETURN CPC::AB_PRAEFATIO(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_AB_PRAEFATIO* cpSK_AB_PRAEFATIO = (SK_AB_PRAEFATIO*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_AB_PRAEFATIO);
	this->ReduceSPByUseSkill(in_Data.spCost);
	AB_PRAEFATIOoperation op;
	SkillStuff::PartyOperation(this, 0x12, op, true);
	op.operation(this, in_Data.skLevel, cpSK_AB_PRAEFATIO->GetLifeTime(in_Data.skLevel),
		cpSK_AB_PRAEFATIO->GetDefenceNum(in_Data.skLevel), cpSK_AB_PRAEFATIO->GetDefencePercent(in_Data.skLevel));
	return SKILL_RETURN_SUCCESS;
}

namespace
{
// LAUDAAGNUS: debuff cure style effect on every party member in range (VIT).
class AB_LAUDAAGNUSoperation : public SkillStuff::Operation_BT
{
public:
	CPC* m_caster;
	int m_level;
	int m_percent;
	int m_lifeTM;
	int m_value;
	// OFFSET: 0x004B8F8F
	// FUNCTION: fn_04559
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->GetType() != PC_TYPE)
			return;
		CPC* pc = (CPC*)in_cpActor;
		pc->NotifyUseSkill(SKID_AB_LAUDAAGNUS, pc->GetAccountID(), pc->GetAccountID(), (m_caster == pc ? m_level : -1), true);
		int dead = 0;
		pc->GetParameterValue(VAR_ISMAGICIMMUNE, dead);
		if (dead != 0)
			return;
		unsigned short bodyState = (unsigned short)pc->GetBodyState();
		unsigned short health = (unsigned short)pc->GetHealthState();
		if (bodyState == BODYSTATE_FREEZING || bodyState == BODYSTATE_STONECURSE || (health & 0x10) || bodyState == BODYSTATE_BURNNING || pc->GetEffective(EFST_FROSTMISTY, 0) || pc->GetEffective(EFST_COLD, 0))
		{
			const int percent = m_percent;
			if (GetServerRandom(0, 20000) % 100 >= percent)
				return;
			if (bodyState == BODYSTATE_FREEZING || bodyState == BODYSTATE_STONECURSE || bodyState == BODYSTATE_BURNNING)
				CCharacterMgr::GetObj()->SendMsg(NULL, pc, CM_TIME_BODYSTATE, 0, 0, 0, MSGpar::CVar());
			if (health & 0x10)
				pc->ResetHealthState(0x10);
			pc->ResetEffective(EFST_FROSTMISTY, 0);
			pc->ResetEffective(EFST_COLD, 0);
		}
		else
		{
			pc->SetEffective(EFST_LAUDAAGNUS, m_lifeTM, m_level, m_value, 0, 0);
		}
	}
	AB_LAUDAAGNUSoperation(CPC* in_caster, int in_level, int in_percent, int in_lifeTM, int in_value)
		: m_caster(in_caster), m_level(in_level), m_percent(in_percent), m_lifeTM(in_lifeTM), m_value(in_value)
	{
	}
};
}

// OFFSET: 0x004B9FEE
// FUNCTION: fn_04575
CActor::SKILL_RETURN CPC::AB_LAUDAAGNUS(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_AB_LAUDAAGNUS* cpSK_AB_LAUDAAGNUS = (SK_AB_LAUDAAGNUS*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_AB_LAUDAAGNUS);
	this->ReduceSPByUseSkill(in_Data.spCost);
	AB_LAUDAAGNUSoperation op(this, in_Data.skLevel, cpSK_AB_LAUDAAGNUS->GetDeBuffApplyPercent(in_Data.skLevel), cpSK_AB_LAUDAAGNUS->GetVITplusTime(in_Data.skLevel), cpSK_AB_LAUDAAGNUS->GetVITplusValue(in_Data.skLevel));
	SkillStuff::PartyOperation(this, 0x12, op, true);
	return SKILL_RETURN_SUCCESS;
}

namespace
{
// LAUDARAMUS: debuff cure style effect on every party member in range (LUK).
class AB_LAUDARAMUSoperation : public SkillStuff::Operation_BT
{
public:
	CPC* m_caster;
	int m_level;
	int m_percent;
	int m_lifeTM;
	int m_value;
	// OFFSET: 0x004B90FF
	// FUNCTION: fn_04560
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->GetType() != PC_TYPE)
			return;
		CPC* pc = (CPC*)in_cpActor;
		pc->NotifyUseSkill(SKID_AB_LAUDARAMUS, pc->GetAccountID(), pc->GetAccountID(), (m_caster == pc ? m_level : -1), true);
		int dead = 0;
		pc->GetParameterValue(VAR_ISMAGICIMMUNE, dead);
		if (dead != 0)
			return;
		unsigned short bodyState = (unsigned short)pc->GetBodyState();
		unsigned short health = (unsigned short)pc->GetHealthState();
		if (bodyState == BODYSTATE_SLEEP || bodyState == BODYSTATE_STUN || (health & 0x4) || pc->GetEffective(EFST_MANDRAGORA, 0) || pc->IsHandicapState(HANDICAPSTATE_DEEPSLEEP))
		{
			const int percent = m_percent;
			if (GetServerRandom(0, 20000) % 100 >= percent)
				return;
			if (bodyState == BODYSTATE_SLEEP || bodyState == BODYSTATE_STUN)
				CCharacterMgr::GetObj()->SendMsg(NULL, pc, CM_TIME_BODYSTATE, 0, 0, 0, MSGpar::CVar());
			if (health & 0x4)
				pc->ResetHealthState(0x4);
			pc->ResetEffective(EFST_MANDRAGORA, 0);
			pc->ResetHandicapState(pc, HANDICAPSTATE_DEEPSLEEP);
		}
		else
		{
			pc->SetEffective(EFST_LAUDARAMUS, m_lifeTM, m_level, m_value, 0, 0);
		}
	}
	AB_LAUDARAMUSoperation(CPC* in_caster, int in_level, int in_percent, int in_lifeTM, int in_value)
		: m_caster(in_caster), m_level(in_level), m_percent(in_percent), m_lifeTM(in_lifeTM), m_value(in_value)
	{
	}
};
}

// OFFSET: 0x004BA0D2
// FUNCTION: fn_04576
CActor::SKILL_RETURN CPC::AB_LAUDARAMUS(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_AB_LAUDARAMUS* cpSK_AB_LAUDARAMUS = (SK_AB_LAUDARAMUS*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_AB_LAUDARAMUS);
	this->ReduceSPByUseSkill(in_Data.spCost);
	AB_LAUDARAMUSoperation op(this, in_Data.skLevel, cpSK_AB_LAUDARAMUS->GetDeBuffApplyPercent(in_Data.skLevel), cpSK_AB_LAUDARAMUS->GetLUKplusTime(in_Data.skLevel), cpSK_AB_LAUDARAMUS->GetLUKplusValue(in_Data.skLevel));
	SkillStuff::PartyOperation(this, 0x12, op, true);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004B9ECB
// FUNCTION: fn_04574
CActor::SKILL_RETURN CPC::AB_JUDEX(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, const SKILLATTACK_MSG& in_Msg)
{
	static SK_AB_JUDEX* cpSK_AB_JUDEX = (SK_AB_JUDEX*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_AB_JUDEX);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int value = (int)((in_Data.skLevel * 40 + 300) * ((short)(int)m_characterInfo.clevel / 100.0));  // 0x4b9ecb
	int x = 0;
	int y = 0;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, x);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, y);
	MSG_TYPE2_THREEDWORD blk((unsigned short)in_Msg.SKID, (short)in_Msg.skLevel, 0);
	this->SplashAttack(value, x, y, 0, 1, 1, this->GetAccountID(), &blk, 0x64, 3);
	return SKILL_RETURN_SUCCESS;
}

namespace SkillStuff
{
const std::vector<CActor*> GetNeighborActorList(CMapRes* in_cpMapRes, int in_xPos, int in_yPos, int in_Range);
inline void ForEachActor(const std::vector<CActor*>& in_List, const Operation_BT& in_Operation)
{
	for (std::vector<CActor*>::const_iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
		in_Operation(*iter);
}
}  // namespace SkillStuff

extern bool IsOn_SA_LANDPROTECTOR(CCharacter* in_cpCharacter);

namespace
{
// 0x4b8c2a, name ours: Adoramus on everybody around the target
struct AB_ADORAMUS_Operation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	int m_SKLevel;
	int m_DECAGILifeTM;
	int m_BLINDLifeTM;
	int m_DECAGIAmount;
	int m_xPos;
	int m_yPos;
	AB_ADORAMUS_Operation(CPC* in_cpPC, int in_SKLevel, int in_DECAGILifeTM, int in_BLINDLifeTM, int in_DECAGIAmount, int in_xPos, int in_yPos)
		: m_cpPC(in_cpPC), m_SKLevel(in_SKLevel), m_DECAGILifeTM(in_DECAGILifeTM), m_BLINDLifeTM(in_BLINDLifeTM), m_DECAGIAmount(in_DECAGIAmount),
		  m_xPos(in_xPos), m_yPos(in_yPos)
	{
	}
	// OFFSET: 0x004B8C2A
	// FUNCTION: fn_04554
	virtual void operator()(CActor* in_cpTarget) const
	{
		const PARAMVALUE monsterClass = in_cpTarget->GetParameterValue64(VAR_CLASS);
		if (m_cpPC == in_cpTarget || in_cpTarget->IsTarget(m_cpPC, 0) == 0 || IsOn_SA_LANDPROTECTOR(in_cpTarget))
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_AB_ADORAMUS;
		msg.skLevel = (short)m_SKLevel;
		msg.srcAID = m_cpPC->GetAccountID();
		msg.targetAID = in_cpTarget->GetAccountID();
		msg.m_HitCount = 10;
		msg.m_SKLevel = (short)m_SKLevel;
		msg.m_Cell1 = (short)m_xPos;
		msg.m_Cell2 = (short)m_yPos;
		msg.m_Flag = 1;
		msg.actionType = ACTION_SPLASH;
		const int percent = (int)(m_cpPC->m_characterInfo.clevel / 100.0 * (m_SKLevel * 70 + 330));
		if (!static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, percent, 100, false))
			return;
		if (!in_cpTarget->IsActor() || monsterClass == 1)
			return;
		const int chance = (int)(m_cpPC->m_characterInfo.joblevel * 0.5f + m_SKLevel * 4);
		if (GetServerRandom(0, 20000) % 100 < chance)
		{
			in_cpTarget->SetHandicapState(HEALTH_BLIND, in_cpTarget, 10000, 0, m_BLINDLifeTM, 0, 0);
			in_cpTarget->SetEffective(EFST_ADORAMUS, m_DECAGILifeTM, -m_DECAGIAmount, 0, 0, 0);
		}
	}
};
}

// OFFSET: 0x004B93E9
// FUNCTION: fn_04565
CActor::SKILL_RETURN CPC::AB_ADORAMUS(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg)
{
	static SK_AB_ADORAMUS* cpAB_ADORAMUS = (SK_AB_ADORAMUS*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_AB_ADORAMUS);
	if (in_cpTarget->GetParameterValue64(VAR_ISMAGICIMMUNE) != 0)
		return SKILL_RETURN_SUCCESS;
	CPC* helper = SK_AB_ADORAMUS::GetHELPERPtr(this, in_Data.skLevel * 2);
	if (helper != NULL && !helper->IsDeadState())
	{
		if (in_Data.spCost != 0)
		{
			this->ReduceSPByUseSkill(in_Data.spCost);
			helper->UpdateParameterValue(VAR_SP, -in_Data.skLevel * 2);
		}
	}
	else
	{
		if (in_Data.spCost != 0)
		{
			const int need = in_Data.spCost + 2 * in_Msg.m_SKLevel;
			int cur = 0;
			this->GetParameterValue(VAR_SP, cur);
			if (cur < need)
			{
				this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL_SP_INSUFFICIENT);
				return SKILL_RETURN_FAIL_CONDITION;
			}
			this->ReduceSPByUseSkill(need);
		}
		if (!this->IsExistItem(0x2cd, 1, true))
		{
			this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL_BLUEJAMSTONE);
			return SKILL_RETURN_FAIL_CONDITION;
		}
		this->ConsumeItemByUseSkill(0x2cd, 1, true);
	}
	const int skLevel = in_Data.skLevel;
	const PARAMVALUE x = in_cpTarget->GetParameterValue64(VAR_CURXPOS);
	const PARAMVALUE y = in_cpTarget->GetParameterValue64(VAR_CURYPOS);
	CMapRes* const mapRes = m_mapRes;
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(mapRes, (int)x, (int)y, cpAB_ADORAMUS->GetVAL4(skLevel)),
		AB_ADORAMUS_Operation(this, in_Data.skLevel, cpAB_ADORAMUS->GetDECAGILifeTM(skLevel), cpAB_ADORAMUS->GetBLINDLifeTM(skLevel),
			cpAB_ADORAMUS->GetDECAGIAmount(skLevel), (int)x, (int)y));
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

// OFFSET: 0x004BA4A8
// FUNCTION: fn_04580
CActor::SKILL_RETURN CPC::AB_SILENTIUM(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_AB_SILENTIUM* cpSK_AB_SILENTIUM = (SK_AB_SILENTIUM*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_AB_SILENTIUM);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int x = m_pathInfo.m_moveInfo.xPos;
	int y = m_pathInfo.m_moveInfo.yPos;
	int range = cpSK_AB_SILENTIUM->GetAttackRange(in_Data.skLevel);
	int life = cpSK_AB_SILENTIUM->GetLifeTime(in_Data.skLevel);
	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	m_mapRes->m_sectionMgr.GetNeighborhoodSections(x, y, range, &sections);
	for (int i = 0; i < 4; i++)
	{
		std::vector<CCharacter*>* section = sections.section[i];
		if (section == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end(); ++it)
		{
			CCharacter* ch = *it;
			if (ch == NULL)
				continue;
			int cx = 0;
			int cy = 0;
			ch->GetParameterValue(VAR_CURXPOS, cx);
			ch->GetParameterValue(VAR_CURYPOS, cy);
			if (abs(x - cx) > range || abs(y - cy) > range)
				continue;
			if (this == ch || !ch->IsTarget(this, 0))
				continue;
			if (IsDeadCharacter(ch))
				continue;
			SetHandicapState(HEALTH_SILENCE, ch, 1000, 1000, life, 0, 0);
		}
	}
	return SKILL_RETURN_SUCCESS;
}

namespace
{
// Cheal: heals every living party member in range, more the bigger the group is.
class AB_CHEALoperation : public SkillStuff::Operation_BT
{
public:
	std::vector<CCharacter*> m_members;
	// OFFSET: 0x004B8E2A
	// FUNCTION: fn_04556
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->GetType() == PC_TYPE)
		{
			int dead = 0;
			in_cpActor->GetParameterValue(VAR_ISMAGICIMMUNE, dead);
			if (dead == 0)
				const_cast<AB_CHEALoperation*>(this)->m_members.push_back((CCharacter*)in_cpActor);
		}
	}
	// OFFSET: 0x004BA876
	// FUNCTION: fn_04583
	void operation(CPC* in_cpPC, int in_Level) const
	{
		int count = (int)m_members.size();
		for (std::vector<CCharacter*>::const_iterator it = m_members.begin(); it != m_members.end(); ++it)
		{
			CCharacter* member = *it;
			if (member->IsRightProperty(PROPERTY_UNDEAD))
				return;
			if (member->GetEffectState() & EFFECTSTATE_MADOGEAR)
				return;
			if (((CPC*)member)->IsDeadState())
				return;
			member->ResetEffective(EFST_DARKCROW, 0);  // EFST_DARKCROW: healing ends it
			__int64 amount = in_cpPC->GetHealAmount(member, (short)in_Level, 0);
			amount += (int)((double)amount / 100.0 * (double)(count * 10) * 0.25);
			if (member->GetEffective(EFST_BERSERK, 0) > 0)
				amount = 0;
			member->GetModifiedHealAmount(amount);
			if (member->GetEffective(EFST_KAITE, 0) != 0 && GetServerRandom(0, 20000) % 2 == 0)
			{
				member->OnShowEffect(0x1b6);
				if (in_cpPC == (CPC*)member)
				{
					CCharacterMgr::GetObj()->SendMsg(in_cpPC, in_cpPC, CM_HEAL_HP, amount, 0, 0, MSGpar::CVar());
					in_cpPC->NotifyUseSkill(SKID_AB_CHEAL, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), amount, true);
				}
				else
					in_cpPC->NotifyUseSkill(SKID_AB_CHEAL, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), 0, true);
				member->ResetEffective(EFST_BITESCAR, 0);  // 0x4ba876
				if (member->GetEffective(EFST_KAITE, 0) <= 1)
					member->ResetEffective(EFST_KAITE, 0);
				else
					member->UpdateEffective(EFST_KAITE, -1, 0);
			}
			else
			{
				CCharacterMgr::GetObj()->SendMsg(in_cpPC, member, CM_HEAL_HP, amount, 0, 0, MSGpar::CVar());
				in_cpPC->NotifyUseSkill(SKID_AB_CHEAL, member->GetAccountID(), in_cpPC->GetAccountID(), amount, true);
			}
		}
	}
};
}

// OFFSET: 0x004B9720
// FUNCTION: fn_04567
CActor::SKILL_RETURN CPC::AB_CHEAL(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_AB_CHEAL* cpAB_CHEAL = (SK_AB_CHEAL*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_AB_CHEAL);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int level = m_pcSkill.GetSkillLevel(SKID_AL_HEAL, 0);
	if (level <= 0)
	{
		this->SkillUseAck(in_Data.SKID, 0, false, USESKILL_FAIL);
		return SKILL_RETURN_FAIL_CONDITION;
	}
	AB_CHEALoperation op;
	SkillStuff::PartyOperation(this, cpAB_CHEAL->GetApplyRadiusRange(in_Data.skLevel), op, true);
	op.operation(this, level);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004B982B
// FUNCTION: fn_04568
CActor::SKILL_RETURN CPC::AB_CLEARANCE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	if (!in_cpTarget->IsActor())
		return SKILL_RETURN_FAIL_CONDITION;
	this->ReduceSPByUseSkill(in_Data.spCost);
	static SK_AB_CLEARANCE* cpAB_CLEARANCE = (SK_AB_CLEARANCE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_AB_CLEARANCE);
	if (GetServerRandom(0, 20000) % 100 < cpAB_CLEARANCE->GetApplyRatio(in_Data.skLevel))
	{
		((CActor*)in_cpTarget)->ResetAllEffective(6);
		CCharacterMgr::GetObj()->SendMsg(NULL, in_cpTarget, CM_TIME_BODYSTATE, 0, 0, 0, MSGpar::CVar());
		CCharacterMgr::GetObj()->SendMsg(NULL, in_cpTarget, CM_TIME_HEALTHSTATE, 0, 0, 0, MSGpar::CVar());
	}
	return SKILL_RETURN_SUCCESS;
}
