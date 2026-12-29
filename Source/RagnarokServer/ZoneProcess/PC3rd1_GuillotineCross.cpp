// PC3rd1_GuillotineCross.obj: the Guillotine Cross's Dark Illusion, Counter Slash, Hallucination Walk, Rolling Cutter
// and Cross Ripper Slasher (base build PDB). OnThirdJobSkillOperateToCharacter calls them.
// The file name is part of the name of the anonymous-namespace classes (a hash of it).
#include "AegisChanges.h"
#include "GameNames.h"
#include "PC.h"
#include "TestTrace.h"
#include "SkillID.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfoMgr.h"
#include "MSG_TYPE.h"
#include "CInstantVar.h"
#include "PCSkill.h"
#include "SKILLATTACK_MSG.h"
#include "ZoneProcessStuff.h"
#include "ZoneEnums.h"
#include "MapRes.h"
#include "Skills/SK_GC_DARKILLUSION.h"
#include "Skills/SK_GC_COUNTERSLASH.h"
#include "Skills/SK_GC_HALLUCINATIONWALK.h"
#include "Skills/SK_GC_ROLLINGCUTTER.h"
#include "Skills/SK_GC_CROSSRIPPERSLASHER.h"
#include "AegisStl.h"

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);
float fabs(float) AEGIS_NOEXCEPT;

// OFFSET: 0x004BBAFF
// FUNCTION: fn_04601
CActor::SKILL_RETURN CPC::GC_DARKILLUSION(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data,
	SKILLATTACK_MSG& in_Msg)
{
	static SK_GC_DARKILLUSION* cpSK_GC_DARKILLUSION = (SK_GC_DARKILLUSION*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GC_DARKILLUSION);
	int x = 0;
	int y = 0;
	int tx = 0; int ty = 0;
	this->GetParameterValue(VAR_CURXPOS, x);
	this->GetParameterValue(VAR_CURYPOS, y);

	in_cpTarget->GetParameterValue(VAR_CURXPOS, tx);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, ty);
	int dx = tx - x;
	int sx = dx > 0 ? -1 : 1;
	int dy = ty - y;
	int sy = dy > 0 ? -1 : 1;
	float ratio = (float)dy / dx;
	int destX;
	int destY;
	if (fabs(ratio) <= 1.0 / 3.0)
	{
		destX = tx + sx;
		destY = ty;
	}
	else if (fabs(ratio) >= 3.0f)
	{
		destX = tx;
		destY = ty + sy;
	}
	else
	{
		destX = tx + sx;
		destY = ty + sy;
	}
	if (m_mapRes->IsMovableCell(destX, destY)
		&& m_mapRes->IsDirectPath(x, y, destX, destY, 1))
	{
		this->ReduceSPByUseSkill(in_Data.spCost);
		this->OnMoveStop(destX, destY, 3, false);
		int percent = cpSK_GC_DARKILLUSION->GetCROSSIMPACTgenerationPercent(in_Data.skLevel);
		int level = (short)m_pcSkill.GetSkillLevel(SKID_GC_CROSSIMPACT, 0);
		int roll = GetServerRandom(0, 20000) % 100;
		TestTrace(this, "GC_DARKILLUSION -> GC_CROSSIMPACT, Percent = %d, Random = %d", percent, roll);
		if (level > 0 && roll < percent)
		{
			COMMAND_QUEUE cq;
			cq.commandID = USE_AUTOSPELL_IN;
			cq.executionTime = this->GetAttackMotionTime() + timeGetTime();
			cq.sender = this->GetAccountID();
			cq.par1 = SKID_GC_CROSSIMPACT;
			cq.par2 = in_cpTarget->GetAccountID();
			cq.par3 = level;
			cq.par4 = 0;
			this->InsertCommand(&cq);
		}
		else if (!this->SkillAttack(&in_Msg, 100, 100, false))
			return SKILL_RETURN_FAIL;
		return SKILL_RETURN_SUCCESS;
	}
	this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL);
	return SKILL_RETURN_FAIL_CONDITION;
}

// OFFSET: 0x004BB86C
// FUNCTION: fn_04599
CActor::SKILL_RETURN CPC::GC_COUNTERSLASH(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_GC_COUNTERSLASH* cpSK_GC_COUNTERSLASH = (SK_GC_COUNTERSLASH*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GC_COUNTERSLASH);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ResetEffective(EFST_WEAPONBLOCKING_POSTDELAY, 0);
	int x = 0;
	int y = 0;
	this->GetParameterValue(VAR_CURXPOS, x);
	this->GetParameterValue(VAR_CURYPOS, y);
	this->Broadcast_ZC_NOTIFY_SKILL2(this->GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	int p0 = 0;
	int p1 = 0;
	p0 = (int)this->GetParameterValue64(0xe);
	p1 = (int)this->GetParameterValue64(0x37);
	int damage = (int)((double)(m_characterInfo.clevel) / 120.0 * (double)((in_Data.skLevel + 2) * 150)
		+ (double)(2 * p0) + (double)(4 * p1));
	MSG_TYPE2_THREEDWORD pos(in_Data.SKID, in_Data.skLevel, 0);  // SplashAttack reads all three
	this->SplashAttack(damage, (short)x, (short)y, 1, in_Data.skLevel > 5 ? 2 : 1, in_Data.skLevel > 5 ? 2 : 1, this->GetAccountID(), &pos, 0, 1);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004BBDAB
// FUNCTION: fn_04602
CActor::SKILL_RETURN CActor::GC_HALLUCINATIONWALK(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_GC_HALLUCINATIONWALK* cpSK_GC_HALLUCINATIONWALK = (SK_GC_HALLUCINATIONWALK*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GC_HALLUCINATIONWALK);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int percent = cpSK_GC_HALLUCINATIONWALK->GetReduceHPpercent(in_Data.skLevel);
	int maxHP = 0;
	this->GetParameterValue(VAR_MAXHP, maxHP);
	this->UpdateParameterValue(VAR_HP, (__int64)(-((double)percent / 100.0 * maxHP)));
	this->SetEffective(EFST_HALLUCINATIONWALK, cpSK_GC_HALLUCINATIONWALK->GetLifeTM(in_Data.skLevel), in_Data.skLevel,
		cpSK_GC_HALLUCINATIONWALK->GetPlusAVOIDamount(in_Data.skLevel),
		cpSK_GC_HALLUCINATIONWALK->GetImmuneMagicPercent(in_Data.skLevel), 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004BBED9
// FUNCTION: fn_04603
CActor::SKILL_RETURN CPC::GC_ROLLINGCUTTER(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_GC_ROLLINGCUTTER* cpSK_GC_ROLLINGCUTTER = (SK_GC_ROLLINGCUTTER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GC_ROLLINGCUTTER);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int x = 0;
	int y = 0;
	this->GetParameterValue(VAR_CURXPOS, x);
	this->GetParameterValue(VAR_CURYPOS, y);
	this->Broadcast_ZC_NOTIFY_SKILL2(this->GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	int radius = cpSK_GC_ROLLINGCUTTER->GetApplyRadiusRange(in_Data.skLevel);
	int damage = (int)((in_Data.skLevel + 1) * 50 * ((short)m_characterInfo.clevel / 100.0));
	MSG_TYPE2_THREEDWORD pos(in_Data.SKID, in_Data.skLevel, 0);  // SplashAttack reads all three
	this->SplashAttack(damage, (short)x, (short)y, 0, radius, radius, this->GetAccountID(), &pos, 0, 1);
	int count = this->GetEffective(EFST_ROLLINGCUTTER, 0) + 1;
	if (count > 10)
		count = 10;
	this->SetEffective(EFST_ROLLINGCUTTER, 5000, count, 0, 0, 1);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004BB9EE
// FUNCTION: fn_04600
CActor::SKILL_RETURN CPC::GC_CROSSRIPPERSLASHER(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data,
	SKILLATTACK_MSG& in_Msg)
{
	static SK_GC_CROSSRIPPERSLASHER* cpSK_GC_CROSSRIPPERSLASHER = (SK_GC_CROSSRIPPERSLASHER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GC_CROSSRIPPERSLASHER);
	int count = this->GetEffective(EFST_ROLLINGCUTTER, 0);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int percent = (int)((double)(count * this->GetAgiValue())
		+ (double)((in_Data.skLevel + 5) * 80) * ((double)m_characterInfo.clevel / 100.0));
	if (this->SkillAttack(&in_Msg, percent, 100, false))
	{
		this->ResetEffective(EFST_ROLLINGCUTTER, 0);
		return SKILL_RETURN_SUCCESS;
	}
	return SKILL_RETURN_FAIL;
}
