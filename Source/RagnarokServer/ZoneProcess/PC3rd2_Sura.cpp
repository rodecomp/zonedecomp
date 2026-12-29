// PC3rd2_Sura.obj: the Sura's skills (base build PDB). Work in progress; the skill pointers are
// function-local statics writing the globals, as the base build has them.
#include "../shared/AegisChanges.h"
#include "GameNames.h"
#include "PC.h"
#include "ActorFormula_CommonSupport.h"
#include "NPC.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfo2.h"
#include "SkillTypeInfoMgr.h"
#include "SKILLATTACK_MSG.h"
#include "MSG_TYPE.h"
#include "ZoneProcessStuff.h"
#include "Skills/SK_SR_LIGHTNINGWALK.h"
#include "Skills/SK_SR_RAISINGDRAGON.h"
#include "Skills/SK_SR_WINDMILL.h"
#include "Skills/SK_SR_SKYNETBLOW.h"
#include "Skills/SK_SR_EARTHSHAKER.h"
#include "Skills/SK_SR_RAMPAGEBLASTER.h"
#include "CharacterMgr.h"
#define g_characterMgr (*InstanceCCharacterMgr())
#include "Skills/SK_SR_GENTLETOUCH_QUIET.h"
#include "Skills/SK_SR_CRESCENTELBOW.h"
#include "Skills/SK_SR_CRESCENTELBOW_AUTOSPELL.h"
#include "Skills/SK_SR_GENTLETOUCH_CURE.h"
#include "PC3rd2_WandererMinstrel.h"
#include "PCBattle.h"
#include <math.h>
#include <mmsystem.h>
#include "Skills/SK_SR_CURSEDCIRCLE.h"
#include "Skills/SK_SR_ASSIMILATEPOWER.h"
#include "Skills/SK_SR_GENTLETOUCH_ENERGYGAIN.h"
#include "Skills/SK_SR_GENTLETOUCH_CHANGE.h"
#include "Skills/SK_SR_GENTLETOUCH_REVITALIZE.h"
#include "Skills/SK_SR_KNUCKLEARROW.h"
#include "Skills/SK_SR_FALLENEMPIRE.h"
#include "Skills/SK_SR_TIGERCANNON.h"
#include "Skills/SK_SR_HOWLINGOFLION.h"
#include "Skills/SK_SR_RIDEINLIGHTNING.h"
#include "Skills/SK_SR_DRAGONCOMBO.h"
#include "Skills/SK_SR_GATEOFHELL.h"
#include "EStateTypeInfoStates.h"
#include "ZoneEnums.h"


void SendPacket_ZC_NOTIFY_ACT(CCharacter* in_cpCharacter, unsigned long in_Src, unsigned long in_Dst,
	unsigned long in_Tick, int in_A, int in_B, int in_C, short in_D, unsigned char in_E, int in_F);
typedef MSG_TYPE2_THREEDWORD AegisPcjob49Pos;  // 0x4d5761: the third is cleared, after the broadcast


// --- SR_LIGHTNINGWALK ---
// OFFSET: 0x004D545E
// FUNCTION: fn_04959
CActor::SKILL_RETURN CPC::SR_LIGHTNINGWALK(MSG_TYPE_SKILLDATA* in_pData)
{
	static SK_SR_LIGHTNINGWALK* cpSK_SR_LIGHTNINGWALK = (SK_SR_LIGHTNINGWALK*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SR_LIGHTNINGWALK);
	this->ReduceSPByUseSkill(in_pData->spCost);
	int val1 = cpSK_SR_LIGHTNINGWALK->GetApplyPercent(in_pData->skLevel) + m_characterInfo.joblevel / 2;
	this->SetEffective(EFST_LIGHTNINGWALK, cpSK_SR_LIGHTNINGWALK->GetLifeTM(in_pData->skLevel), val1, 0, 0, 0);
	return SKILL_RETURN_SUCCESS;
}

// --- SR_RAISINGDRAGON ---
// OFFSET: 0x004D558D
// FUNCTION: fn_04961
CActor::SKILL_RETURN CPC::SR_RAISINGDRAGON(MSG_TYPE_SKILLDATA* in_pData)
{
	static SK_SR_RAISINGDRAGON* cpSK_SR_RAISINGDRAGON = (SK_SR_RAISINGDRAGON*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SR_RAISINGDRAGON);
	this->ReduceSPByUseSkill(in_pData->spCost);
	this->SetEffective(EFST_RAISINGDRAGON, cpSK_SR_RAISINGDRAGON->GetLifeTM((in_pData->skLevel)), (in_pData->skLevel), cpSK_SR_RAISINGDRAGON->GetMaxSpiritsNum((in_pData->skLevel)),
		cpSK_SR_RAISINGDRAGON->GetIncMHPandMSPpercent((in_pData->skLevel)), 0);
	return SKILL_RETURN_SUCCESS;
}

// --- SR_WINDMILL ---
// OFFSET: 0x004D5DA7
// FUNCTION: fn_04966
CActor::SKILL_RETURN CPC::SR_WINDMILL(MSG_TYPE_SKILLDATA* in_pData)
{
	static SK_SR_WINDMILL* cpSK_SR_WINDMILL = (SK_SR_WINDMILL*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SR_WINDMILL);
	this->ReduceSPByUseSkill(in_pData->spCost);
	int dmg = (int)((m_characterInfo.clevel + this->GetDexValue()) * (m_characterInfo.clevel / 100.0));
	int radius = cpSK_SR_WINDMILL->GetRadiusRange(in_pData->skLevel);
	this->Broadcast_ZC_NOTIFY_SKILL2(this->GetAccountID(), (unsigned short)in_pData->SKID, in_pData->skLevel);
	AegisPcjob49Pos pos(in_pData->SKID, in_pData->skLevel, 0);
	this->SplashAttack(dmg, (short)m_pathInfo.m_moveInfo.xPos, (short)m_pathInfo.m_moveInfo.yPos, 0, radius, radius, this->GetAccountID(), &pos, 0, 1);
	return SKILL_RETURN_SUCCESS;
}

// --- SR_SKYNETBLOW ---
// OFFSET: 0x004D59B0
// FUNCTION: fn_04964
CActor::SKILL_RETURN CPC::SR_SKYNETBLOW(MSG_TYPE_SKILLDATA* in_pData)
{
	static SK_SR_SKYNETBLOW* cpSK_SR_SKYNETBLOW = (SK_SR_SKYNETBLOW*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SR_SKYNETBLOW);
	this->ReduceSPByUseSkill(in_pData->spCost);
	int radius = cpSK_SR_SKYNETBLOW->GetRadisRange(in_pData->skLevel);
	int atkCount = cpSK_SR_SKYNETBLOW->GetAtkCount(in_pData->skLevel);
	int stat1 = 0;
	this->GetParameterValue(VAR_CLEVEL, stat1);
	int stat2 = 0;
	this->GetParameterValue(VAR_AGI, stat2);
	int dmg;
	if (this->GetEffective(EFST_COMBOATTACK, 0) == 7)
		dmg = (int)((in_pData->skLevel * 100 + 150 + stat2) * (stat1 / 100.0));
	else
		dmg = (int)((in_pData->skLevel * 80 + stat2) * (stat1 / 100.0));
	this->Broadcast_ZC_NOTIFY_SKILL2(this->GetAccountID(), (unsigned short)in_pData->SKID, in_pData->skLevel);
	AegisPcjob49Pos pos(in_pData->SKID, in_pData->skLevel, 0);
	this->SplashAttack(dmg, (short)m_pathInfo.m_moveInfo.xPos, (short)m_pathInfo.m_moveInfo.yPos, 1, radius, radius, this->GetAccountID(), &pos, dmg, atkCount);
	return SKILL_RETURN_SUCCESS;
}


#pragma pack(push, 1)
struct AegisPcjob49ComboPkt { short hdr; int aid; int delay; };
#pragma pack(pop)

// --- SetComboAttackPostDelay (473bc0; LTCG, mangled has one more int than the stack shows) ---
// OFFSET: 0x004D3AD3
// FUNCTION: fn_04943
int CPC::GetComboDelay(int in_Delay)
{
	int agi = GetAgiValue() * 2;
	int dex = GetDexValue();
	int dec = (agi + dex) * 2;
	in_Delay -= dec;
	if (in_Delay < 0)
		in_Delay = 0;
	return in_Delay;
}

// OFFSET: 0x004D5ED9
// FUNCTION: fn_04967
void CPC::SetComboAttackPostDelay(int in_Reg, bool in_Flag, int in_Add, int in_Target)
{
	const int delay = GetComboDelay(in_Reg);
	AegisPcjob49ComboPkt pkt;
	pkt.hdr = 0x1d2;
	pkt.aid = this->GetAccountID();
	pkt.delay = delay;
	if (in_Flag)
		pkt.delay = delay + 300;
	this->Send(0xa, (char*)&pkt);
	this->MultiCast((char*)&pkt, 10);
	if (in_Flag) {
		this->SetEffective(EFST_COMBOATTACK, pkt.delay, in_Add + 100, 0, 0, 0);
		this->SetTargetAID(in_Target);
	} else {
		this->SetEffective(EFST_COMBOATTACK, pkt.delay, 100, 0, 0, 0);
	}
}

// --- SR_EARTHSHAKER ---
// OFFSET: 0x004D42ED
// FUNCTION: fn_04949
CActor::SKILL_RETURN CPC::SR_EARTHSHAKER(MSG_TYPE_SKILLDATA* in_pData)
{
	static SK_SR_EARTHSHAKER* cpSK_SR_EARTHSHAKER = (SK_SR_EARTHSHAKER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SR_EARTHSHAKER);
	this->m_pcSkill.MinusSpirits(1);
	this->ReduceSPByUseSkill(in_pData->spCost);
	bool combo = this->m_pcSkill.GetSkillLevel(SKID_SR_RAMPAGEBLASTER, 0) != 0;
	this->SetComboAttackPostDelay(1000, combo, 8, 0);
	int radius = cpSK_SR_EARTHSHAKER->GetRadisRange(in_pData->skLevel);
	this->Broadcast_ZC_NOTIFY_SKILL2(this->GetAccountID(), (unsigned short)in_pData->SKID, in_pData->skLevel);
	AegisPcjob49Pos pos(in_pData->SKID, in_pData->skLevel, 0);
	this->SplashAttack(100, (short)m_pathInfo.m_moveInfo.xPos, (short)m_pathInfo.m_moveInfo.yPos, 0, radius, radius, this->GetAccountID(), &pos, 100, 1);
	return SKILL_RETURN_SUCCESS;
}

// --- SR_RAMPAGEBLASTER ---
// OFFSET: 0x004D5655
// FUNCTION: fn_04962
CActor::SKILL_RETURN CPC::SR_RAMPAGEBLASTER(MSG_TYPE_SKILLDATA* in_pData)
{
	static SK_SR_RAMPAGEBLASTER* cpSK_SR_RAMPAGEBLASTER = (SK_SR_RAMPAGEBLASTER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SR_RAMPAGEBLASTER);
	int spirits = (short)m_pcSkill.GetNumOfSpirits();
	this->m_pcSkill.ResetSpirits();
	this->ReduceSPByUseSkill(in_pData->spCost);
	int radius = cpSK_SR_RAMPAGEBLASTER->GetRadisRange(in_pData->skLevel);
	int stat = 0;
	this->GetParameterValue(VAR_CLEVEL, stat);
	int eff = this->GetEffective(EFST_EXPLOSIONSPIRITS, 1);
	int dmg;
	if (eff > 0) {
		int base = (in_pData->skLevel + eff) * spirits * 20;
		dmg = (int)((double)base * ((double)stat / 120.0));
	} else {
		dmg = (int)((double)(in_pData->skLevel * spirits * 20) * ((double)stat / 150.0));
	}
	this->Broadcast_ZC_NOTIFY_SKILL2(this->GetAccountID(), (unsigned short)in_pData->SKID, in_pData->skLevel);
	AegisPcjob49Pos pos(in_pData->SKID, in_pData->skLevel, 0);
	this->SplashAttack(dmg, (short)m_pathInfo.m_moveInfo.xPos, (short)m_pathInfo.m_moveInfo.yPos, 0, radius, radius, this->GetAccountID(), &pos, 0, 1);
	return SKILL_RETURN_SUCCESS;
}

// --- SR_GENTLETOUCH_ENERGYGAIN ---
// OFFSET: 0x004D4C52
// FUNCTION: fn_04954
CActor::SKILL_RETURN CPC::SR_GENTLETOUCH_ENERGYGAIN(MSG_TYPE_SKILLDATA* in_pData)
{
	static SK_SR_GENTLETOUCH_ENERGYGAIN* cpSK_SR_GENTLETOUCH_ENERGYGAIN = (SK_SR_GENTLETOUCH_ENERGYGAIN*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SR_GENTLETOUCH_ENERGYGAIN);
	this->ReduceSPByUseSkill(in_pData->spCost);
	double f = (double)cpSK_SR_GENTLETOUCH_ENERGYGAIN->GetReduceHPpercent(in_pData->skLevel) / 100.0;
	int hp = (int)((double)this->GetMaxHP() * f);
	this->UpdateParameterValue(VAR_HP, -hp);
	this->SetEffective(EFST_GENTLETOUCH_ENERGYGAIN, cpSK_SR_GENTLETOUCH_ENERGYGAIN->GetLifeTM(in_pData->skLevel), in_pData->skLevel, cpSK_SR_GENTLETOUCH_ENERGYGAIN->GetGainPercent(in_pData->skLevel), 0, 0);
	return SKILL_RETURN_SUCCESS;
}

// --- SR_GENTLETOUCH_CHANGE ---
// OFFSET: 0x004D490F
// FUNCTION: fn_04952
CActor::SKILL_RETURN CPC::SR_GENTLETOUCH_CHANGE(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData)
{
	static SK_SR_GENTLETOUCH_CHANGE* cpSK_SR_GENTLETOUCH_CHANGE = (SK_SR_GENTLETOUCH_CHANGE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SR_GENTLETOUCH_CHANGE);
	this->ReduceSPByUseSkill(in_pData->spCost);
	int hp = (int)(cpSK_SR_GENTLETOUCH_CHANGE->GetReduceHPpercent(in_pData->skLevel) / 100.0 * this->GetMaxHP());
	this->UpdateParameterValue(VAR_HP, -hp);
	this->m_pcSkill.MinusSpirits((short)in_pData->skLevel);
	int targetStat;
	in_cpTarget->GetParameterValue(VAR_AGI, targetStat);
	int intPart = ESTATE_GENTLETOUCH_CHANGE::GetVal3((short)targetStat, this->GetIntValue());
	((CActor*)in_cpTarget)->SetEffective(EFST_GENTLETOUCH_CHANGE, cpSK_SR_GENTLETOUCH_CHANGE->GetLifeTM(in_pData->skLevel), in_pData->skLevel, 
		ESTATE_GENTLETOUCH_CHANGE::GetVal2(this->GetStrValue(), this->GetDexValue()), intPart, 0);
	return SKILL_RETURN_SUCCESS;
}

// --- SR_GENTLETOUCH_REVITALIZE ---
// OFFSET: 0x004D4EC3
// FUNCTION: fn_04956
CActor::SKILL_RETURN CPC::SR_GENTLETOUCH_REVITALIZE(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData)
{
	static SK_SR_GENTLETOUCH_REVITALIZE* cpSK_SR_GENTLETOUCH_REVITALIZE = (SK_SR_GENTLETOUCH_REVITALIZE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SR_GENTLETOUCH_REVITALIZE);
	this->ReduceSPByUseSkill(in_pData->spCost);
	this->m_pcSkill.MinusSpirits((short)in_pData->skLevel);
	const int val1 = in_pData->skLevel * 2;
	const int val2 = this->GetVitValue() / 4 * in_pData->skLevel;
	const int val3 = in_pData->skLevel * 30 + 50;
	((CActor*)in_cpTarget)->SetEffective(EFST_GENTLETOUCH_REVITALIZE, cpSK_SR_GENTLETOUCH_REVITALIZE->GetLifeTM(in_pData->skLevel), val1, val2, val3, 0);
	return SKILL_RETURN_SUCCESS;
}

// --- SR_ASSIMILATEPOWER ---
// OFFSET: 0x004D3B01
// FUNCTION: fn_04944
CActor::SKILL_RETURN CPC::SR_ASSIMILATEPOWER(MSG_TYPE_SKILLDATA* in_pData)
{
	static SK_SR_ASSIMILATEPOWER* cpSK_SR_ASSIMILATEPOWER = (SK_SR_ASSIMILATEPOWER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SR_ASSIMILATEPOWER);
	this->ReduceSPByUseSkill(in_pData->spCost);
	int radius = cpSK_SR_ASSIMILATEPOWER->GetRadiusRange(in_pData->skLevel);
	int sp = (int)(this->GetMaxSP() * (cpSK_SR_ASSIMILATEPOWER->GetIncSPpercentPerSprits(in_pData->skLevel) / 100.0));
	this->Broadcast_ZC_NOTIFY_SKILL2(this->GetAccountID(), (unsigned short)in_pData->SKID, in_pData->skLevel);

	this->SplashAttack(sp, (short)m_pathInfo.m_moveInfo.xPos, (short)m_pathInfo.m_moveInfo.yPos, 0, radius, radius, 0, &AegisPcjob49Pos(in_pData->SKID, in_pData->skLevel, 0), 0, 1);
	return SKILL_RETURN_SUCCESS;
}

// --- SR_POWERVELOCITY ---
// The cut passes pData in ecx and this in ebx (LTCG); written as a normal member.
// OFFSET: 0x004D5524
// FUNCTION: fn_04960
CActor::SKILL_RETURN CPC::SR_POWERVELOCITY(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData)  // 0x4d5524
{
	this->ReduceSPByUseSkill(in_pData->spCost);
	int spirits = m_pcSkill.GetNumOfSpirits();
	if (spirits > 0 && in_cpTarget->GetType() == PC_TYPE)
	{
		CPC* target = (CPC*)in_cpTarget;
		int room = target->GetEnableMaxNumSpirits(5);
		int have = target->m_pcSkill.GetNumOfSpirits();
		spirits = (room - have <= spirits) ? room - have : spirits;
		target->m_pcSkill.AddSpirits(spirits, 5);
		this->m_pcSkill.ResetSpirits();
	}
	return SKILL_RETURN_SUCCESS;
}

// --- ReleaseCursedCircleTarget ---

// --- SR_CURSEDCIRCLE ---
// OFFSET: 0x004D3FE7
// FUNCTION: fn_04947
CActor::SKILL_RETURN CPC::SR_CURSEDCIRCLE(MSG_TYPE_SKILLDATA* in_pData)
{
	static SK_SR_CURSEDCIRCLE* cpSK_SR_CURSEDCIRCLE = (SK_SR_CURSEDCIRCLE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SR_CURSEDCIRCLE);
	this->ReduceSPByUseSkill(in_pData->spCost);
	int maxHp = this->GetMaxHP();
	int pct = cpSK_SR_CURSEDCIRCLE->GetReduceHPpercent(in_pData->skLevel);
	int hp = (int)((double)pct / 100.0 * (double)maxHp);
	this->UpdateParameterValue(VAR_HP, -hp);
	int radius = cpSK_SR_CURSEDCIRCLE->GetRadiusRange(in_pData->skLevel);
	int lifeTM = cpSK_SR_CURSEDCIRCLE->GetLifeTM(in_pData->skLevel);
	this->Broadcast_ZC_NOTIFY_SKILL2(this->GetAccountID(), (unsigned short)in_pData->SKID, in_pData->skLevel);
	AegisPcjob49Pos pos(in_pData->SKID, in_pData->skLevel, 0);
	this->SplashAttack(lifeTM, (short)m_pathInfo.m_moveInfo.xPos, (short)m_pathInfo.m_moveInfo.yPos, 0, radius, radius, this->GetAccountID(), &pos, 0, 1);
	this->SetEffective(EFST_CURSEDCIRCLE_ATKER, lifeTM, in_pData->skLevel, 0, 0, 0);
	return SKILL_RETURN_SUCCESS;
}

// LTCG in the base build: this in edi, pData on the stack.
// OFFSET: 0x004D3C38
// FUNCTION: fn_04945
CActor::SKILL_RETURN CPC::SR_CRESCENTELBOW(MSG_TYPE_SKILLDATA* in_pData)
{
	static SK_SR_CRESCENTELBOW* cpSK_SR_CRESCENTELBOW = (SK_SR_CRESCENTELBOW*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SR_CRESCENTELBOW);
	this->ReduceSPByUseSkill(in_pData->spCost);
	this->m_pcSkill.MinusSpirits(2);
	int val1 = cpSK_SR_CRESCENTELBOW->GetApplyPercent(in_pData->skLevel) + m_characterInfo.joblevel / 2;
	this->SetEffective(EFST_CRESCENTELBOW, cpSK_SR_CRESCENTELBOW->GetLifeTM(in_pData->skLevel), in_pData->skLevel, val1, 0, 0);
	return SKILL_RETURN_SUCCESS;
}

// LTCG in the base build: this in edi, pData in ebx.
// OFFSET: 0x004D4D5D
// FUNCTION: fn_04955
CActor::SKILL_RETURN CPC::SR_GENTLETOUCH_QUIET(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData, SKILLATTACK_MSG* in_pMsg)
{
	static SK_SR_GENTLETOUCH_QUIET* cpSK_SR_GENTLETOUCH_QUIET = (SK_SR_GENTLETOUCH_QUIET*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SR_GENTLETOUCH_QUIET);
	this->ReduceSPByUseSkill(in_pData->spCost);

	int a = (int)((double)(GetDexValue() + in_pData->skLevel * 100) * (m_characterInfo.clevel / 100.0));
	int b = (int)((double)(m_characterInfo.clevel + GetDexValue()) / 10.0 + (double)(in_pData->skLevel * 5));
	int r = static_cast<CActor*>(this)->SkillAttack(in_pMsg, a, b, false);
	if (r != 0 && in_cpTarget->IsActor())
	{
		if (!(static_cast<CActor*>(in_cpTarget)->GetHealthState() & HEALTHSTATE_SILENCE))
		{
			int v = 0;
			in_cpTarget->GetParameterValue(VAR_CLASS, v);
			if (v != 1)
				SetHandicapState(HEALTH_SILENCE, in_cpTarget, 1000, 1000, cpSK_SR_GENTLETOUCH_QUIET->GetSilenceTM(in_pData->skLevel), 0, 1);
		}
		return SKILL_RETURN_SUCCESS;
	}
	return SKILL_RETURN_FAIL;
}

// LTCG in the base build: this in ebx (first stack slot), target in edi, pData on the stack.
// OFFSET: 0x004D4A67
// FUNCTION: fn_04953
CActor::SKILL_RETURN CPC::SR_GENTLETOUCH_CURE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_pData)
{
	static SK_SR_GENTLETOUCH_CURE* cpSK_SR_GENTLETOUCH_CURE = (SK_SR_GENTLETOUCH_CURE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SR_GENTLETOUCH_CURE);
	if (!in_cpTarget->IsActor())
		return SKILL_RETURN_FAIL;
	this->ReduceSPByUseSkill(in_pData.spCost);
	this->m_pcSkill.MinusSpirits((short)in_pData.skLevel);
	if (in_cpTarget->GetType() != NPC_MOB_TYPE)  // a monster isn't healed
	{
	int sp;
	in_cpTarget->GetParameterValue(VAR_MAXHP, sp);
	const int heal = (int)(((double)in_pData.skLevel / 100.0) * (double)sp + (double)(in_pData.skLevel * 120));
	in_cpTarget->UpdateParameterValue(VAR_HP, heal);
	}
	const double chance = in_pData.skLevel * 5 + (GetDexValue() + m_characterInfo.clevel) * 0.25;
	int cut = (int)(chance - (double)GetServerRandom(1, 10));
	if (GetServerRandom(0, 20000) % 100 < cut)
	{
		if ((unsigned)(static_cast<CActor*>(in_cpTarget)->GetBodyState() - 1) <= 2)
			g_characterMgr.SendMsg((CCharacter*)NULL, in_cpTarget, CM_TIME_BODYSTATE, 0, 0, 0, MSGpar::CVar());
		int flags = static_cast<CActor*>(in_cpTarget)->GetHealthState();
		if (flags & 0x10)
			static_cast<CActor*>(in_cpTarget)->ResetHealthState(0x10);
		if (flags & 4)
			static_cast<CActor*>(in_cpTarget)->ResetHealthState(4);
		if (flags & 1)
			static_cast<CActor*>(in_cpTarget)->ResetHealthState(1);
		in_cpTarget->ResetEffective(EFST_ILLUSION, 0);
		return SKILL_RETURN_SUCCESS;
	}
	return SKILL_RETURN_FAIL;
}

// Base build: LTCG (this in ebx, target in edi). The ZC_NOTIFY_ACT call pushes 7 arguments only (declaration has 10).
// OFFSET: 0x004D3D11
// FUNCTION: fn_04946
CActor::SKILL_RETURN CPC::SR_CRESCENTELBOW_AUTOSPELL(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData, int in_arg)
{
	static SK_SR_CRESCENTELBOW_AUTOSPELL* cpSK_SR_CRESCENTELBOW_AUTOSPELL = (SK_SR_CRESCENTELBOW_AUTOSPELL*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SR_CRESCENTELBOW_AUTOSPELL);
	const int* skLevel;
	{
		int hp = 0; in_cpTarget->GetParameterValue(VAR_HP, hp);
		if (hp > 100000) hp = 100000;
		skLevel = &in_pData->skLevel;
		int d = (int)((double)hp / 100.0 * (double)*skLevel * ((double)m_characterInfo.clevel / 125.0));
		int dmg = GetAttackFinalDamage(in_cpTarget, 2, PROPERTY_NOTHING, d, 100, 1, 0, 0, 0);
		dmg = (int)(((double)*skLevel * 0.2 + 1.0) * (double)in_arg + (double)dmg);
		int motion = GetAttackMotionTime();
		int v27; in_cpTarget->GetParameterValue(VAR_ATTACKEDMT, v27);
		SendPacket_ZC_NOTIFY_ACT(in_cpTarget, this->GetAccountID(), in_cpTarget->GetAccountID(), timeGetTime(), motion, v27, dmg, 1, 4, 0);
		{
			COMMAND_QUEUE cmd;
			cmd.commandID = ATTACKED_IN;
			cmd.executionTime = timeGetTime() + motion;
			cmd.sender = this->GetAccountID();
			cmd.par1 = dmg;
			cmd.par2 = 1;
			in_cpTarget->InsertCommand(&cmd);
		}
		// The base reflects the 10% onto the caster (this), not onto the target.
		m_pcBattle.ReflectDamage(this, (int)((double)dmg * 0.1));
		this->ResetEffective(EFST_CRESCENTELBOW, 0);
	}
	{
		int x0, y0, x1, y1;
		in_cpTarget->GetParameterValue(VAR_CURXPOS, x0);
		in_cpTarget->GetParameterValue(VAR_CURYPOS, y0);
		KnockBack(in_cpTarget, 7);
		in_cpTarget->GetParameterValue(VAR_CURXPOS, x1);
		in_cpTarget->GetParameterValue(VAR_CURYPOS, y1);
		int dist = (int)sqrt((double)((x0 - x1) * (x0 - x1) + (y0 - y1) * (y0 - y1)));
		if (dist < 7) {
			SKILLATTACK_MSG msg;
			msg.SKID = (unsigned short)in_pData->SKID;
			msg.targetAID = in_cpTarget->GetAccountID();
			msg.m_SKLevel = (unsigned short)*skLevel;
			msg.skLevel = (short)*skLevel;
			msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
			msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
			msg.actionType = ACTION_SKILL;
			msg.msgtype = 0;
			static_cast<CActor*>(this)->SkillAttack(&msg, cpSK_SR_CRESCENTELBOW_AUTOSPELL->GetKnockbackAddDamagePercent(*skLevel), 100, false);
		}
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004D5104
// FUNCTION: fn_04958
CActor::SKILL_RETURN CPC::SR_KNUCKLEARROW(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData, SKILLATTACK_MSG* in_pMsg)
{
	static SK_SR_KNUCKLEARROW* cpSK_SR_KNUCKLEARROW = (SK_SR_KNUCKLEARROW*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SR_KNUCKLEARROW);
	this->m_pcSkill.MinusSpirits(cpSK_SR_KNUCKLEARROW->GetNeedSpiritCount(in_pData->skLevel));  // 0x4d5104
	this->ReduceSPByUseSkill(in_pData->spCost);
	PosInfo src;
	src.x = m_pathInfo.m_moveInfo.xPos;
	src.y = m_pathInfo.m_moveInfo.yPos;
	PosInfo tgt;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, tgt.x);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, tgt.y);
	int dir = this->GetDirection(tgt, src);
	PosInfo fwd;
	this->GetForwardPosition(tgt.x, tgt.y, dir, 1, fwd);
	this->OnMoveStop(fwd.x, fwd.y, 1, false);
	int v = 0;
	this->GetParameterValue(VAR_CLEVEL, v);
	int dmg = (int)((double)((in_pData->skLevel + 5) * 100) * ((double)v / 100.0));
	if (static_cast<CActor*>(this)->SkillAttack(in_pMsg, dmg, 100, false))
	{
		if (IsItPossible(0x1d))
			return SKILL_RETURN_SUCCESS;
		if (in_cpTarget->GetType() == PC_TYPE)
		{
			if ((short)static_cast<CPC*>(in_cpTarget)->m_pcBattle.m_optionInfo.neverKnockBack > 0)
				return SKILL_RETURN_SUCCESS;
		}
		else if (in_cpTarget->GetType() == NPC_MOB_TYPE && static_cast<CNPC*>(in_cpTarget)->m_characterInfo._class == 1)
			return SKILL_RETURN_SUCCESS;
		int w = 0, maxw = 1;
		if (in_cpTarget->GetType() == PC_TYPE) {
			w = ((CPC*)in_cpTarget)->m_pcitemInventoryMgr.GetBodyItemWeight();
			maxw = ((CPC*)in_cpTarget)->GetBodyMaxItemWeight();
			if (maxw <= 0) maxw = 1;
		}
		int tv = 1;
		in_cpTarget->GetParameterValue(VAR_CLEVEL, tv);
		int sum = (int)(((float)w / (float)maxw * 1000.0f + (float)(150 * in_pData->skLevel)) + (tv * 5) * ((double)v / 150.0));  // 0x4d5104: the first part in float
		int dist = cpSK_SR_KNUCKLEARROW->GetKnockbackDistance(in_pData->skLevel);
		KnockBack(in_cpTarget, dist);
		PosInfo now;
		in_cpTarget->GetParameterValue(VAR_CURXPOS, now.x);
		in_cpTarget->GetParameterValue(VAR_CURYPOS, now.y);
		this->GetForwardPosition(now.x, now.y, dir, 1, fwd);
		this->OnMoveStop(fwd.x, fwd.y, 1, false);
		int dx = tgt.x - now.x, dy = tgt.y - now.y;
		int moved = (int)sqrt((double)(dx * dx + dy * dy));
		if (moved < dist) {
			SKILLATTACK_MSG msg;
			msg.SKID = (unsigned short)in_pData->SKID;
			msg.targetAID = in_cpTarget->GetAccountID();
			msg.m_SKLevel = (unsigned short)in_pData->skLevel;
			msg.skLevel = (short)in_pData->skLevel;
			msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
			msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
			msg.msgtype = 0;
			msg.actionType = ACTION_SKILL;
			static_cast<CActor*>(this)->SkillAttack(&msg, sum, 100, false);
		}
		return SKILL_RETURN_SUCCESS;
	}
	return SKILL_RETURN_FAIL;
}

// base build 472926: the cut passes this and target in registers (LTCG); written as a normal member.
// OFFSET: 0x004D4421
// FUNCTION: fn_04950
CActor::SKILL_RETURN CPC::SR_FALLENEMPIRE(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData, SKILLATTACK_MSG* in_pMsg, bool in_isFlashCombo)  // name ours: no cost and no combo follow-up when SR_FLASHCOMBO strikes
{
	static SK_SR_FALLENEMPIRE* cpSK_SR_FALLENEMPIRE = (SK_SR_FALLENEMPIRE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SR_FALLENEMPIRE);
	if (!in_isFlashCombo)
	{
	this->m_pcSkill.MinusSpirits(cpSK_SR_FALLENEMPIRE->GetSpiritCount(in_pData->skLevel));  // 0x4d4421
	this->ReduceSPByUseSkill(in_pData->spCost);
	bool combo = false;
	if (this->m_pcSkill.GetSkillLevel(SKID_SR_TIGERCANNON, 0) > 0) {
		combo = true;
		this->m_pcSkill.NotifySkillInfo_FakeType(SKID_SR_TIGERCANNON, 4);
	}
	if (this->m_pcSkill.GetSkillLevel(SKID_SR_GATEOFHELL, 0) > 0) {
		combo = true;
		this->m_pcSkill.NotifySkillInfo_FakeType(SKID_SR_GATEOFHELL, 4);
	}
	SetComboAttackPostDelay(1000, combo, 9, in_cpTarget->GetAccountID());
	}
	int weight;
	if (in_cpTarget->GetType() == PC_TYPE) {
		weight = ((CPC*)in_cpTarget)->m_pcitemInventoryMgr.GetBodyItemWeight() / 10;
	} else {
		int size = 0;
		in_cpTarget->GetParameterValue(VAR_CLEVEL, size);
		weight = size * 0x32;
	}
	{
		int t93;
		in_cpTarget->GetParameterValue(VAR_SCALE, t93);
	}
	const int percent = (int)((in_pData->skLevel * 250 + 100) * ((short)m_characterInfo.clevel / 100.0));
	const int damage = GetAttackFinalDamage(in_cpTarget, 2, PROPERTY_NOTHING, percent, 100, 1, 0, SKID_SR_FALLENEMPIRE, 0);
	const int strDamage = (in_pData->skLevel + 1) * (short)this->GetStrValue();
	in_pMsg->par1 = weight * (short)this->GetDexValue() / 0x78 + strDamage + damage;
	in_pMsg->m_HitCount = 2;
	in_pMsg->m_Flag = 1;
	in_pMsg->msgtype = 1;
	if (static_cast<CActor*>(this)->SkillAttack(in_pMsg, 100, 100, false))
	{
		in_cpTarget->SetEffective(EFST_FALLENEMPIRE, cpSK_SR_FALLENEMPIRE->GetRigidityTM(in_pData->skLevel), in_pData->skLevel, 0, 0, 0);
		return SKILL_RETURN_SUCCESS;
	}
	return SKILL_RETURN_FAIL;
}

// --- SR_TIGERCANNON ---
// The cut passes pData in ecx and the target on the stack (LTCG); written as a normal member.
// The cut returns 2 (FAIL) on every path.

// OFFSET: 0x004D5B31
// FUNCTION: fn_04965
CActor::SKILL_RETURN CPC::SR_TIGERCANNON(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData, SKILLATTACK_MSG* in_pMsg, bool in_isFlashCombo)  // name ours: no cost and no combo follow-up when SR_FLASHCOMBO strikes
{
	static SK_SR_TIGERCANNON* cpSK_SR_TIGERCANNON = (SK_SR_TIGERCANNON*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SR_TIGERCANNON);
	int hpCost = (int)((double)(cpSK_SR_TIGERCANNON->GetReduceHPpercent(in_pData->skLevel) * this->GetMaxHP()) / 100.0);
	int spCost = (int)((double)(cpSK_SR_TIGERCANNON->GetReduceSPpercent(in_pData->skLevel) * (int)this->GetMaxSP()) / 100.0);
	if (!in_isFlashCombo)
	{
	this->m_pcSkill.MinusSpirits(2);
	this->ReduceSPByUseSkill(spCost);
	this->UpdateParameterValue(VAR_HP, -hpCost);
	}
	bool flag = (this->GetEffective(EFST_COMBOATTACK, 0) == 9);
	int t = 0;
	in_cpTarget->GetParameterValue(VAR_CLEVEL, t);
	int damage = GetAttackFinalDamage(in_cpTarget, 2, PROPERTY_NOTHING,
		(int)(flag == true ? m_characterInfo.clevel / 100.0 * ((spCost + hpCost) * 0.5) : m_characterInfo.clevel / 100.0 * ((spCost + hpCost) * 0.25)), 100, 1, 0, 0, 0);
	damage += (flag == true) ? in_pData->skLevel * 500 + t * 40 : in_pData->skLevel * 240 + t * 40;
	CActorFormula_CommonSupport support(this);
	damage = (int)(support.GetFinalDamageATKPercent_AfterApplyTargetMDEF(in_cpTarget, 0x91a) * damage / 100.0);
	int radius = cpSK_SR_TIGERCANNON->GetRadisRange(in_pData->skLevel);
	this->Broadcast_ZC_NOTIFY_SKILL2(this->GetAccountID(), (unsigned short)in_pData->SKID, in_pData->skLevel);
	int x = 0, y = 0;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, x);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, y);
	MSG_TYPE2_THREEDWORD data(in_pData->SKID, in_pData->skLevel, damage);
	this->SplashAttack(100, x, y, 0, radius, radius, this->GetAccountID(), &data, 100, 1);
	return SKILL_RETURN_FAIL;
}

// SR_HOWLINGOFLION (473e2f) and its per-actor functor (operator() at 473c7b, vtable 6e9784). The functor is built on
// the stack with {caster, x, y, skLevel, dmg, fear}; every actor in range that the target test (vt 0x54) accepts is hit
// and has its Sura states reset, then gets the fear handicap (state 0x1d).
namespace SkillStuff
{
const std::vector<CActor*> GetNeighborActorList(CMapRes* in_cpMapRes, int in_xPos, int in_yPos, int in_Range);
}

namespace SkillStuff
{
// the functor the skills hand to an area; the 2013 RTTI names it as the base of every *operation
class Operation_BT
{
public:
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
struct SR_HOWLINGOFLIONoperation : public SkillStuff::Operation_BT
{
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor == (CActor*)m_pc)
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_SR_HOWLINGOFLION;
		msg.targetAID = in_cpActor->GetAccountID();
		msg.m_SKLevel = (short)m_lv;
		msg.skLevel = (short)m_lv;
		msg.m_Cell1 = (short)m_x;
		msg.m_Cell2 = (short)m_y;
		msg.actionType = ACTION_SPLASH;
		msg.m_HitCount = 1;
		if (in_cpActor->IsTarget(m_pc, 0) == 1)
			static_cast<CActor*>(m_pc)->SkillAttack(&msg, m_dmg, 100, false);
		in_cpActor->ResetEffective(EFST_SWING, 0);
		in_cpActor->ResetEffective(EFST_SYMPHONY_LOVE, 0);
		in_cpActor->ResetEffective(EFST_MOONLIT_SERENADE, 0);
		in_cpActor->ResetEffective(EFST_RUSH_WINDMILL, 0);
		in_cpActor->ResetEffective(EFST_ECHOSONG, 0);
		in_cpActor->ResetEffective(EFST_HARMONIZE, 0);
		in_cpActor->ResetEffective(EFST_NETHERWORLD, 0);
		in_cpActor->ResetEffective(EFST_SIREN, 0);
		in_cpActor->ResetHandicapState(in_cpActor, HANDICAPSTATE_DEEPSLEEP);
		in_cpActor->ResetEffective(EFST_SIRCLEOFNATURE, 0);
		in_cpActor->ResetEffective(EFST_GLOOMYDAY, 0);
		in_cpActor->ResetEffective(EFST_SONG_OF_MANA, 0);
		in_cpActor->ResetEffective(EFST_DANCE_WITH_WUG, 0);
		in_cpActor->ResetEffective(EFST_SATURDAY_NIGHT_FEVER, 0);
		in_cpActor->ResetEffective(EFST_MELODYOFSINK, 0);
		in_cpActor->ResetEffective(EFST_BEYOND_OF_WARCRY, 0);
		in_cpActor->ResetEffective(EFST_UNLIMITED_HUMMING_VOICE, 0);
		m_pc->SetHandicapState(HEALTH_FEAR, in_cpActor, m_fear, 0, 0, 0, 0);
	}
	SR_HOWLINGOFLIONoperation(CPC* in_pc, int in_x, int in_y, int in_lv, int in_dmg, int in_fear)
		: m_pc(in_pc), m_x(in_x), m_y(in_y), m_lv(in_lv), m_dmg(in_dmg), m_fear(in_fear)
	{
	}
	CPC* m_pc;
	int m_x;
	int m_y;
	int m_lv;
	int m_dmg;
	int m_fear;
};
}

// OFFSET: 0x004D4FAA
// FUNCTION: fn_04957
CActor::SKILL_RETURN CPC::SR_HOWLINGOFLION(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SR_HOWLINGOFLION* cpSK_SR_HOWLINGOFLION = (SK_SR_HOWLINGOFLION*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SR_HOWLINGOFLION);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->m_pcSkill.MinusSpirits((short)in_Data.skLevel);
	const int x = m_pathInfo.m_moveInfo.xPos;
	const int y = m_pathInfo.m_moveInfo.yPos;
	const int dmg = (int)((double)(short)m_characterInfo.clevel / 150.0 * (double)(in_Data.skLevel * 300));
	SkillStuff::ForEachActor(
		SkillStuff::GetNeighborActorList(m_mapRes, x, y, cpSK_SR_HOWLINGOFLION->GetRadiusRange(in_Data.skLevel)),
		SR_HOWLINGOFLIONoperation(this, x, y, in_Data.skLevel, dmg, cpSK_SR_HOWLINGOFLION->GetApplyFEARpercent(in_Data.skLevel)));
	return SKILL_RETURN_SUCCESS;
}

// SR_RIDEINLIGHTNING (473f89, skill 0x9d6) and its collecting functor (operator() at 45e1bb, vtable 6e978c). The functor
// gathers every actor the target test (vt 0x54) accepts, except the caster; each one is then hit once.
namespace
{
struct SR_RIDEINLIGHTNINGoperation : public SkillStuff::Operation_BT
{
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->IsTarget(m_pc, 0) && in_cpActor != (CActor*)m_pc)
			m_hit.push_back(in_cpActor);
	}
	SR_RIDEINLIGHTNINGoperation(CPC* in_cpPC) : m_pc(in_cpPC) {}
	void final(int in_Percent, int in_xPos, int in_yPos, int in_SKLevel) const
	{
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_SR_RIDEINLIGHTNING;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_HitCount = 1;
		msg.m_Cell1 = (short)in_xPos;
		msg.m_Cell2 = (short)in_yPos;
		for (std::vector<CActor*>::iterator it = m_hit.begin(); it != m_hit.end(); ++it)
		{
			msg.targetAID = (*it)->GetAccountID();
			static_cast<CActor*>(m_pc)->SkillAttack(&msg, in_Percent, 100, false);
		}
	}
	CPC* m_pc;
	mutable std::vector<CActor*> m_hit;
};
}

// OFFSET: 0x004D57BD
// FUNCTION: fn_04963
CActor::SKILL_RETURN CPC::SR_RIDEINLIGHTNING(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SR_RIDEINLIGHTNING* cpSK_SR_RIDEINLIGHTNING = (SK_SR_RIDEINLIGHTNING*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SR_RIDEINLIGHTNING);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->m_pcSkill.MinusSpirits((short)cpSK_SR_RIDEINLIGHTNING->GetReduceSpiritsCnt(in_Data.skLevel));
	const int inc = this->GetWeaponProperty(2, 0) == 4 ? cpSK_SR_RIDEINLIGHTNING->GetIncATKpercentWhenWINDpropertyWeapon(in_Data.skLevel) : 0;
	const int dmg = (int)((double)(in_Data.skLevel * 200 + inc) * ((double)(short)m_characterInfo.clevel / 100.0));
	this->NotifyGroundSkillUsing((unsigned short)in_Data.SKID, (short)in_Data.skLevel, (short)in_Data.xPos,
		(short)in_Data.yPos, timeGetTime());
	SR_RIDEINLIGHTNINGoperation op(this);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(m_mapRes, in_Data.xPos, in_Data.yPos,
			cpSK_SR_RIDEINLIGHTNING->GetRadiusRange(in_Data.skLevel)), op);
	op.final(dmg, in_Data.xPos, in_Data.yPos, in_Data.skLevel);
	return SKILL_RETURN_SUCCESS;
}

// --- SR_DRAGONCOMBO ---
// OFFSET: 0x004D4160
// FUNCTION: fn_04948
CActor::SKILL_RETURN CPC::SR_DRAGONCOMBO(CCharacter* in_pTarget, MSG_TYPE_SKILLDATA* in_pData, SKILLATTACK_MSG* in_pMsg, bool in_isFlashCombo)  // name ours: no cost and no combo follow-up when SR_FLASHCOMBO strikes
{
	static SK_SR_DRAGONCOMBO* cpSK_SR_DRAGONCOMBO = (SK_SR_DRAGONCOMBO*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SR_DRAGONCOMBO);
	if (!in_isFlashCombo)
	{
	this->ReduceSPByUseSkill(in_pData->spCost);
	bool combo = false;
	if (this->m_pcSkill.GetSkillLevel(SKID_SR_SKYNETBLOW, 0) != 0 || this->m_pcSkill.GetSkillLevel(SKID_SR_EARTHSHAKER, 0) != 0)
		combo = true;
	if (this->m_pcSkill.GetSkillLevel(SKID_SR_FALLENEMPIRE, 0) != 0) {
		combo = true;
		this->m_pcSkill.NotifySkillInfo_FakeType(SKID_SR_FALLENEMPIRE, 4);
	}
	this->SetComboAttackPostDelay(1000, combo, 7, ((CActor*)in_pTarget)->GetAccountID());
	}
	int t = 0;
	this->GetParameterValue(VAR_CLEVEL, t);
	int dmg = (int)((double)(in_pData->skLevel * 40 + 100) * ((double)t / 100.0));
	in_pMsg->m_Flag = 1;
	in_pMsg->m_HitCount = 2;
	if (static_cast<CActor*>(this)->SkillAttack(in_pMsg, dmg, 100, false)) {
		SetHandicapState(BODY_STUN, in_pTarget, cpSK_SR_DRAGONCOMBO->GetStunPercent(in_pData->skLevel), 0, 0, 0, 0);
		return SKILL_RETURN_SUCCESS;
	}
	return SKILL_RETURN_FAIL;
}

// --- SR_GATEOFHELL ---
// OFFSET: 0x004D4663
// FUNCTION: fn_04951
CActor::SKILL_RETURN CPC::SR_GATEOFHELL(CCharacter* in_pTarget, MSG_TYPE_SKILLDATA* in_pData, SKILLATTACK_MSG* in_pMsg)
{
	static SK_SR_GATEOFHELL* cpSK_SR_GATEOFHELL = (SK_SR_GATEOFHELL*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SR_GATEOFHELL);
	this->m_pcSkill.MinusSpirits(5);
	bool boosted = this->GetEffective(EFST_COMBOATTACK, 0) == 9;
	const int spCost = (int)(this->GetMaxSP() * (in_pData->spCost / 100.0));
	this->ReduceSPByUseSkill(spCost);
	int dmg;
	if (boosted) {
		const int cLevel = (short)m_characterInfo.clevel;
		int base = (int)(cLevel / 100.0 * (in_pData->skLevel * 800));
		int fin = GetAttackFinalDamage(in_pTarget, 2, PROPERTY_NOTHING, base, 100, 1, 0, SKID_SR_GATEOFHELL, 0);
		int missing = max(0, this->GetMaxHP() - (int)m_HPAmount);
		dmg = (int)((double)cpSK_SR_GATEOFHELL->GetDamageAmplifyFactor(in_pData->skLevel) / 10.0 * (double)(int)this->GetMaxSP() + (double)missing + (double)((short)m_characterInfo.clevel * 40) + (double)fin);
	} else {
		const int cLevel = (short)m_characterInfo.clevel;
		int base = (int)(cLevel / 100.0 * (in_pData->skLevel * 500));
		int fin = GetAttackFinalDamage(in_pTarget, 2, PROPERTY_NOTHING, base, 100, 1, 0, SKID_SR_GATEOFHELL, 0);  // 0x4d47cf
		int missing = max(0, this->GetMaxHP() - (int)m_HPAmount);
		dmg = (int)((double)cpSK_SR_GATEOFHELL->GetDamageAmplifyFactor(in_pData->skLevel) / 10.0 * (double)(int)m_SPAmount + (double)missing + (double)((short)m_characterInfo.clevel * 10) + (double)fin);
	}
	in_pMsg->m_Flag = 1;
	in_pMsg->m_HitCount = 7;
	in_pMsg->par1 = dmg;
	in_pMsg->msgtype = 1;
	if (static_cast<CActor*>(this)->SkillAttack(in_pMsg, 100, 100, false))
		return SKILL_RETURN_SUCCESS;
	return SKILL_RETURN_FAIL;
}
