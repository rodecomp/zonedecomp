// PC3rd2_RoyalGuard.obj: the Royal Guard's skills (base build PDB; Cannon Spear, Banishing Point, Trample, Shield Press,
// Reflect Damage, Pinpoint Attack, Force of Vanguard, Rage Burst, Shield Spell, Exceed Break, Overbrand, Prestige,
// Banding, Moon Slasher, Ray of Genesis, Piety, Earth Drive, Hesperus Lit, Inspiration). The skill pointers are
// function-local statics, as the base build has them.
#include "../shared/AegisChanges.h"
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
#include "PCStuff.h"
#include "ITPMgr.h"
#include "ITP.h"
#include "IVItItem.h"
#include "PCItemInventoryMgr.h"
#include "PCBattle.h"
#include "Skills/SK_LG_BANDING.h"
#include "Skills/SK_LG_BANISHINGPOINT.h"
#include "Skills/SK_LG_CANNONSPEAR.h"
#include "Skills/SK_LG_EARTHDRIVE.h"
#include "Skills/SK_LG_EXEEDBREAK.h"
#include "Skills/SK_LG_FORCEOFVANGUARD.h"
#include "Skills/SK_LG_HESPERUSLIT.h"
#include "Skills/SK_LG_INSPIRATION.h"
#include "ExpParameter.h"
#include "Skills/SK_LG_MOONSLASHER.h"
#include "Skills/SK_LG_OVERBRAND.h"
#include "Skills/SK_LG_OVERBRAND_BRANDISH.h"
#include "Skills/SK_LG_OVERBRAND_PLUSATK.h"
#include "Skills/SK_LG_PIETY.h"
#include "Skills/SK_LG_PINPOINTATTACK.h"
#include "Skills/SK_LG_PRESTIGE.h"
#include "Skills/SK_LG_RAGEBURST.h"
#include "Skills/SK_LG_RAYOFGENESIS.h"
#include "Skills/SK_LG_REFLECTDAMAGE.h"
#include "Skills/SK_LG_SHIELDPRESS.h"
#include "Skills/SK_LG_SHIELDSPELL.h"
#include "Skills/SK_LG_TRAMPLE.h"
#include "../../common/packet.h"
#include <windows.h>
#include <mmsystem.h>
#include <list>
#include <vector>


#define CLEVEL m_characterInfo.clevel

int PAR_SEGREATE_INT_LOW(int in_Value);

#define LG_SKILL(T, ID) static T* cp = (T*)g_skillTypeInfoMgr.SearchSkillTypeInfo(ID)

// the base build has no function for it: every handler holds its own copy
#define IS_SHIELD_EQUIPED(pc, out_item) \
	(((out_item) = (pc)->m_pcitemInventoryMgr.GetEquipedItem(LOCATION_LARM)) != NULL \
	 && ((itpTmp = g_itpMgr.GetITP((out_item)->GetID())) != NULL) && itpTmp->GetType() == 4)

#include <cmath>
#include "Skill.h"
#include "SkillOperationAsb7.h"

namespace
{
// 0x4c883b: what stands within a cell of the line from the player to the target; an ice wall counts too
class LG_CANNONSPEARoperation : public SkillStuff::Operation_BT_V2
{
public:
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;
	CMapRes* m_cpMapRes;
	int m_xFrom;
	int m_yFrom;
	int m_xTo;
	int m_yTo;

	LG_CANNONSPEARoperation(CPC* in_cpPC, int in_xTo, int in_yTo) : m_cpPC(in_cpPC), m_cpMapRes(in_cpPC->GetMapRes()), m_xTo(in_xTo), m_yTo(in_yTo)
	{
		in_cpPC->GetParameterValue(VAR_CURXPOS, m_xFrom);
		in_cpPC->GetParameterValue(VAR_CURYPOS, m_yFrom);
	}
	// OFFSET: 0x004C883B
	// FUNCTION: fn_04784
	virtual void operator()(CCharacter* in_cpCharacter) const
	{
		if (in_cpCharacter->IsTarget(m_cpPC, 0) == 0 || in_cpCharacter == m_cpPC)
			return;
		int xPos = 0;
		int yPos = 0;
		in_cpCharacter->GetParameterValue(VAR_CURXPOS, xPos);
		in_cpCharacter->GetParameterValue(VAR_CURYPOS, yPos);
		if (in_cpCharacter->GetType() == SKILL_TYPE)
		{
			if (SKID_WZ_ICEWALL != static_cast<CSkill*>(in_cpCharacter)->GetSKID())
				return;
		}
		else
		{
			if (!in_cpCharacter->IsActor())
				return;
			if (!m_cpMapRes->IsDirectPath2(m_xFrom, m_yFrom, xPos, yPos, true))
				return;
		}
		const float fromStart = (float)((m_xTo - m_xFrom) * (xPos - m_xFrom) + (m_yTo - m_yFrom) * (yPos - m_yFrom));
		if (0 > fromStart)
			return;
		const float distance = (float)(std::pow(xPos - m_xFrom, 2) + std::pow(yPos - m_yFrom, 2));
		const float length = (float)(std::pow(m_xTo - m_xFrom, 2) + std::pow(m_yTo - m_yFrom, 2));
		if (distance - fromStart * fromStart / length > 1.0f)
			return;
		CCharacter* target = in_cpCharacter;
		m_List.push_back(target);
	}
	// OFFSET: 0x004C87F6
	// FUNCTION: fn_04783
	~LG_CANNONSPEARoperation() {}
	void final(int in_SKLevel, int in_Percent) const
	{
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_LG_CANNONSPEAR;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_Cell1 = (short)m_xFrom;
		msg.m_Cell2 = (short)m_yFrom;
		for (std::vector<CCharacter*>::const_iterator it = m_List.begin(); it != m_List.end(); ++it)
		{
			msg.targetAID = (*it)->GetAccountID();
			msg.Property = -1;
			msg.bSilenceSkill = false;
			m_cpPC->SkillAttack_Manual(&msg, in_Percent, 100);
		}
	}
};
}

// 0x4c8bd8
// OFFSET: 0x004C8BD8
// FUNCTION: fn_04789
CActor::SKILL_RETURN CPC::LG_CANNONSPEAR(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData, SKILLATTACK_MSG* in_pMsg)
{
	LG_SKILL(SK_LG_CANNONSPEAR, 0x903);
	this->ReduceSPByUseSkill(in_pData->spCost);
	PosInfo pos;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, pos.x);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, pos.y);
	Broadcast_ZC_NOTIFY_SKILL2(in_cpTarget->GetAccountID(), (unsigned short)in_pData->SKID, in_pData->skLevel);
	const LG_CANNONSPEARoperation op(this, pos.x, pos.y);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(m_mapRes, m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos,
		cp->GetAttackRange(in_pData->skLevel)), op);
	const int percent = (GetStrValue() + 50) * (CLEVEL * in_pData->skLevel) / 100;
	op.final(in_pData->skLevel, percent);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C8AF3
// FUNCTION: fn_04788
CActor::SKILL_RETURN CPC::LG_BANISHINGPOINT(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData, SKILLATTACK_MSG* in_pMsg)
{
	LG_SKILL(SK_LG_BANISHINGPOINT, 0x904);
	this->ReduceSPByUseSkill(in_pData->spCost);
	const unsigned short bash = m_pcSkill.GetSkillLevel(SKID_SM_BASH, 0);
	int base = (short)bash * 30 + in_pData->skLevel * 50;
	int percent = (int)((double)(base * CLEVEL) / 100.0);
	return this->SkillAttack(in_pMsg, percent, cp->GetHitPercent(in_pData->skLevel), false) ? SKILL_RETURN_SUCCESS : SKILL_RETURN_FAIL;
}

// OFFSET: 0x004CA7FD
// FUNCTION: fn_04807
CActor::SKILL_RETURN CPC::LG_TRAMPLE(MSG_TYPE_SKILLDATA* in_pData)
{
	this->ReduceSPByUseSkill(in_pData->spCost);

	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_pData->SKID, in_pData->skLevel);
	int dmg = in_pData->skLevel * 5 + (GetDexValue() + GetAgiValue()) / 4;
	this->SplashAttack(dmg, (short)m_pathInfo.m_moveInfo.xPos, (short)m_pathInfo.m_moveInfo.yPos, 0, 2, 2, this->GetAccountID(), &MSG_TYPE2_THREEDWORD(in_pData->SKID, in_pData->skLevel, 0), 0, 1);
	// (sic) looked up and not used
	static SK_LG_TRAMPLE* cpSK_LG_TRAMPLE = (SK_LG_TRAMPLE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_LG_TRAMPLE);
	if (GetServerRandom(0, 20000) % 100 < cpSK_LG_TRAMPLE->GetSuccessPercent(in_pData->skLevel))
		this->ResetEffective(EFST_SV_ROOTTWIST, 0);  // 0x4ca7fd
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004CA160
// FUNCTION: fn_04805
CActor::SKILL_RETURN CPC::LG_SHIELDPRESS(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData, SKILLATTACK_MSG* in_pMsg)
{
	LG_SKILL(SK_LG_SHIELDPRESS, 0x906);
	IVItEquipItem* shield;
	CITP* itpTmp;
	if (!IS_SHIELD_EQUIPED(this, shield))
		return SKILL_RETURN_FAIL_CONDITION;
	this->ReduceSPByUseSkill(in_pData->spCost);
	int percent = (int)((double)((GetStrValue() + itpTmp->m_weight / 10 + in_pData->skLevel * 200) * CLEVEL) / 100.0);  // 0x4ca160
	int bonus = PAR_SEGREATE_INT_LOW(this->GetEffective(EFST_GLOOMYDAY, 1));
	if (bonus > 0)
		percent = (int)((double)(bonus + 100) / 100.0 * percent);
	int damage = GetAttackFinalDamage(in_cpTarget, 2, PROPERTY_NOTHING, percent, 100, 1, 0, (unsigned short)in_pData->SKID, 0);
	in_pMsg->par1 = damage + shield->GetRefiningLevel() * GetVitValue();
	in_pMsg->m_HitCount = 5;
	in_pMsg->m_Flag = 1;
	in_pMsg->msgtype = 1;
	return this->SkillAttack(in_pMsg, 100, 100, false) ? SKILL_RETURN_SUCCESS : SKILL_RETURN_FAIL;
}

// OFFSET: 0x004CA06A
// FUNCTION: fn_04804
CActor::SKILL_RETURN CPC::LG_REFLECTDAMAGE(MSG_TYPE_SKILLDATA* in_pData)
{
	LG_SKILL(SK_LG_REFLECTDAMAGE, 0x907);
	this->ReduceSPByUseSkill(in_pData->spCost);
	if (this->GetEffective(EFST_LG_REFLECTDAMAGE, 0) != 0)
		this->ResetEffective(EFST_LG_REFLECTDAMAGE, 0);
	else
		this->SetEffective(EFST_LG_REFLECTDAMAGE, cp->GetDelayTime(in_pData->skLevel), cp->GetReflectPercent(in_pData->skLevel),
			cp->GetReduceSPValue(in_pData->skLevel), in_pData->skLevel, 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C9B08
// FUNCTION: fn_04800
CActor::SKILL_RETURN CPC::LG_PINPOINTATTACK(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData, SKILLATTACK_MSG* in_pMsg)
{
	if (!this->IsDirectPath(in_cpTarget, 0))
	{
		this->SkillUseAck((unsigned short)in_pData->SKID, 0, false, USESKILL_FAIL);
		return SKILL_RETURN_FAIL_CONDITION;
	}
	this->ReduceSPByUseSkill(in_pData->spCost);
	PosInfo pos;
	pos.x = m_pathInfo.m_moveInfo.xPos;
	pos.y = m_pathInfo.m_moveInfo.yPos;
	PosInfo targetPos;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, targetPos.x);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, targetPos.y);
	int dir = this->GetDirection(targetPos, pos);
	PosInfo dest;
	this->GetForwardPosition(targetPos.x, targetPos.y, dir, 1, dest);  // base: the cell next to the target
	this->OnMoveStop(dest.x, dest.y, 1, false);
	int percent = (int)((double)((GetAgiValue() + in_pData->skLevel * 20) * CLEVEL * 5) / 120.0);
	if (this->SkillAttack(in_pMsg, percent, 100, false))
	{
		short bonusLevel = m_pcSkill.GetSkillLevel(SKID_LG_PINPOINTATTACK, 0);
		int val = (int)((double)(GetAgiValue() + CLEVEL) / 10.0 + (double)(bonusLevel * 5));
		if (in_pData->skLevel == 1)
		{
			SetHandicapState(HEALTH_BLOODING, in_cpTarget, val * 10, 0, 0, 0, 0);
		}
		else if (GetServerRandom(0, 20000) % 100 < val)
		{
			switch (in_pData->skLevel)
			{
			case 2:
				CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_DAMAGE_EQUIPMENT, 0x100, 0, 0, MSGpar::CVar());
				break;
			case 3:
				CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_DAMAGE_EQUIPMENT, 0x20, 0, 0, MSGpar::CVar());
				break;
			case 4:
				CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_DAMAGE_ARMOR, 0, 0, 0, MSGpar::CVar());
				break;
			case 5:
				CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_DAMAGE_WEAPON, 0, 0, 0, MSGpar::CVar());
				break;
			}
		}
		return SKILL_RETURN_SUCCESS;
	}
	return SKILL_RETURN_FAIL;
}

// OFFSET: 0x004C90D6
// FUNCTION: fn_04792
CActor::SKILL_RETURN CPC::LG_FORCEOFVANGUARD(MSG_TYPE_SKILLDATA* in_pData)
{
	LG_SKILL(SK_LG_FORCEOFVANGUARD, 0x909);
	this->ReduceSPByUseSkill(in_pData->spCost);
	if (this->GetEffective(EFST_FORCEOFVANGUARD, 0) != 0)
		this->ResetEffective(EFST_FORCEOFVANGUARD, 0);
	else
	{
		const short reduceSP = (short)cp->GetReduceSPValue(in_pData->skLevel);
		int val2 = ((short)in_pData->skLevel << 16) | (unsigned short)reduceSP;
		this->SetEffective(EFST_FORCEOFVANGUARD, 0x270f, cp->GetMaxForceOfRageCount(in_pData->skLevel),
			val2, cp->GetForceOfRageAcquirePercent(in_pData->skLevel), 0);
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C9E4F
// FUNCTION: fn_04802
CActor::SKILL_RETURN CPC::LG_RAGEBURST(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData, SKILLATTACK_MSG* in_pMsg)
{
	this->ReduceSPByUseSkill(in_pData->spCost);
	int rage = (int)m_pcSkill.m_forceOfVanguard.size();
	m_pcSkill.ResetForceOfVanguard();
	int curHP = (int)m_HPAmount;
	int percent = (int)(((double)(GetMaxHP() - curHP) / 100.0 + (double)(rage * 200)) * (double)CLEVEL / 100.0);
	return this->SkillAttack(in_pMsg, percent, 100, false) != 0 ? SKILL_RETURN_SUCCESS : SKILL_RETURN_FAIL;
}

// OFFSET: 0x004CA313
// FUNCTION: fn_04806
CActor::SKILL_RETURN CPC::LG_SHIELDSPELL(MSG_TYPE_SKILLDATA* in_pData)
{
	LG_SKILL(SK_LG_SHIELDSPELL, 0x90b);
	IVItEquipItem* shield = m_pcitemInventoryMgr.GetEquipedItem(LOCATION_LARM);
	if (shield == NULL)
		return SKILL_RETURN_FAIL_CONDITION;
	CITP* itp = g_itpMgr.GetITP(shield->GetID());
	if (itp == NULL || itp->GetType() != TYPE_ARMOR)
		return SKILL_RETURN_FAIL_CONDITION;
	this->ReduceSPByUseSkill(in_pData->spCost);
	this->ResetEffective(EFST_SHIELDSPELL_DEF, 0);
	this->ResetEffective(EFST_SHIELDSPELL_MDEF, 0);
	this->ResetEffective(EFST_SHIELDSPELL_REF, 0);
	int rnd = GetServerRandom(0, 20000) % 3 + 1;
	switch (in_pData->skLevel)
	{
	case 1:
	{
		int def = 0;
		itp->GetDefence((short&)def);
		switch (rnd)
		{
		case 1:
		{
			int k;
			if ((short)def <= 0x28)
				k = 1;
			else
				k = (short)def > 0x50 ? 3 : 2;
			int val = (GetVitValue() + CLEVEL * 2 + (short)def * 5) * 2;
			this->SetEffective(EFST_SHIELDSPELL_DEF, 9999, 1, 0, 0, 0);
			Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_pData->SKID, in_pData->skLevel);
			MSG_TYPE2_THREEDWORD info(in_pData->SKID, in_pData->skLevel, 0);
			this->SplashAttack(val, (short)m_pathInfo.m_moveInfo.xPos, (short)m_pathInfo.m_moveInfo.yPos, 1, k, k, GetAccountID(), &info, val, 1);
			this->ResetEffective(EFST_SHIELDSPELL_DEF, 0);
			break;
		}
		case 2:
			this->SetEffective(EFST_SHIELDSPELL_DEF, (short)def * 1000, 2, (short)def / 10, 0, 0);
			break;
		case 3:
			this->SetEffective(EFST_SHIELDSPELL_DEF, (short)def * 3000, 3, (short)def, 0, 0);
			break;
		}
		break;
	}
	case 2:
	{
		int mdef = 0;
		itp->GetMagicDefence((short&)mdef);
		if ((short)mdef == 0)
			return SKILL_RETURN_FAIL;
		if (rnd > 0)
		{
			if (rnd > 2)
			{
				if (rnd == 3)
					this->SetEffective(EFST_SHIELDSPELL_MDEF, (short)mdef * 30000, 3, 0, 0, 0);
			}
			else
			{
				int k;
				if ((short)mdef <= 3)
					k = 1;
				else
					k = (short)mdef > 5 ? 3 : 2;
				int val = (GetIntValue() + (CLEVEL + (short)mdef * 25) * 2) * 2;
				this->SetEffective(EFST_SHIELDSPELL_MDEF, 9999, rnd, 0, 0, 0);
				Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_pData->SKID, in_pData->skLevel);
				MSG_TYPE2_THREEDWORD info(in_pData->SKID, in_pData->skLevel, 0);
				this->SplashAttack(val, (short)m_pathInfo.m_moveInfo.xPos, (short)m_pathInfo.m_moveInfo.yPos, 0, k, k, GetAccountID(), &info, rnd, 1);
				this->ResetEffective(EFST_SHIELDSPELL_MDEF, 0);
			}
		}
		break;
	}
	case 3:
	{
		short refine = shield->GetRefiningLevel();
		if (refine == 0)
			return SKILL_RETURN_FAIL;
		switch (rnd)
		{
		case 1:
		{
			int val = (int)((double)GetLukValue() / 10.0 + (double)(refine * 2));
			this->SetEffective(EFST_SHIELDSPELL_REF, refine * 30000, 1, val, 0, 0);
			break;
		}
		case 2:
		{
			int val = (int)((double)(CLEVEL * refine * 10) / 100.0);
			this->SetEffective(EFST_SHIELDSPELL_REF, refine * 20000, 2, val, 0, 0);
			break;
		}
		case 3:
		{
			int maxsp;
			this->GetParameterValue(VAR_MAXHP, maxsp);
			int amount = (int)((double)CLEVEL / 10.0 + (double)refine + 1.0) * maxsp / 100;
			this->UpdateParameterValue(VAR_HP, amount);
			this->NotifyUseSkill(SKID_AL_HEAL, GetAccountID(), GetAccountID(), (AEGIS_USESKILL_LEVEL)amount, true);
			break;
		}
		}
		break;
	}
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C8F85
// FUNCTION: fn_04791
CActor::SKILL_RETURN CPC::LG_EXEEDBREAK(MSG_TYPE_SKILLDATA* in_pData)
{
	LG_SKILL(SK_LG_EXEEDBREAK, 0x90c);
	this->ReduceSPByUseSkill(in_pData->spCost);
	int delay = cp->GetDelayTime(in_pData->skLevel);
	int weight = 0;
	int level = 0;
	CITP* weapon = GetITPEquipedWeapon();
	if (weapon != NULL)
	{
		weight = weapon->m_weight / 10;
		level = weapon->GetItemLevel();
	}
	int value = (int)((in_pData->skLevel * 10 + m_characterInfo.joblevel) * 10 + CLEVEL * level * weight / 100.0);
	const int percent = m_pcBattle.GetDamagePercent_SKID(SKID_LG_EXEEDBREAK, 1);
	if (percent > 0)
		value = (int)(value + value * (percent / 100.0));
	this->SetEffective(EFST_EXEEDBREAK, delay, value, 0, 0, 0);
	return SKILL_RETURN_SUCCESS;
}

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);

// OFFSET: 0x004C96E9
// FUNCTION: fn_04796
CActor::SKILL_RETURN CPC::LG_OVERBRAND(MSG_TYPE_SKILLDATA* in_pData)
{
	this->ReduceSPByUseSkill(in_pData->spCost);
	const unsigned short level = m_pcSkill.GetSkillLevel(SKID_CR_SPEARQUICKEN, 0);
	int dmg = (int)((double)(CLEVEL * ((short)level + in_pData->skLevel * 8) * 50) / 150.0);
	PosInfo pos;
	pos.x = in_pData->xPos;
	pos.y = in_pData->yPos;
	MSG_TYPE1_TWODWORD msg;
	msg.data1 = in_pData->SKID;
	msg.data2 = in_pData->skLevel;
	NotifyGroundSkillUsing((unsigned short)in_pData->SKID, (short)in_pData->skLevel, (short)in_pData->xPos, (short)in_pData->yPos, timeGetTime());
	this->SplashAttack2(dmg, pos, 0, 1, 7, &msg, 1, 100, NULL);
	COMMAND_QUEUE cq;
	cq.commandID = USE_AUTOSPELL_GROUND_IN;
	cq.sender = GetAccountID();
	cq.executionTime = this->GetAttackMotionTime() + timeGetTime();
	cq.par1 = 0x9d7;
	cq.par2 = in_pData->xPos;
	cq.par3 = in_pData->yPos;
	cq.par4 = in_pData->skLevel;
	this->InsertCommand(&cq);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C9839
// FUNCTION: fn_04797
CActor::SKILL_RETURN CPC::LG_OVERBRAND_BRANDISH(MSG_TYPE_SKILLDATA* in_pData)
{
	int dmg = (int)((double)((GetStrValue() + GetDexValue() + in_pData->skLevel * 300) * CLEVEL) / 150.0);
	PosInfo pos;
	pos.x = in_pData->xPos;
	pos.y = in_pData->yPos;
	MSG_TYPE1_TWODWORD msg;
	msg.data1 = in_pData->SKID;
	msg.data2 = in_pData->skLevel;
	NotifyGroundSkillUsing((unsigned short)in_pData->SKID, -1, (short)in_pData->xPos, (short)in_pData->yPos, timeGetTime());
	this->SplashAttack2(dmg, pos, 1, 5, 4, &msg, 1, 100, NULL);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C9906
// FUNCTION: fn_04798
CActor::SKILL_RETURN CPC::LG_OVERBRAND_PLUSATK(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData, SKILLATTACK_MSG* in_pMsg)
{
	LG_SKILL(SK_LG_OVERBRAND_PLUSATK, 0x9d8);
	int percent = in_pData->skLevel * 200;
	in_pMsg->m_SKLevel = -1;
	in_pMsg->actionType = ACTION_SPLASH;
	return this->SkillAttack(in_pMsg, percent, 100, false) != 0 ? SKILL_RETURN_SUCCESS : SKILL_RETURN_FAIL;
}

// OFFSET: 0x004C9CFA
// FUNCTION: fn_04801
CActor::SKILL_RETURN CPC::LG_PRESTIGE(MSG_TYPE_SKILLDATA* in_pData)
{
	LG_SKILL(SK_LG_PRESTIGE, 0x90e);
	this->ReduceSPByUseSkill(in_pData->spCost);
	int delay = cp->GetDelayTime(in_pData->skLevel);
	int val1 = (int)((double)((GetIntValue() + GetLukValue()) * in_pData->skLevel) / 20.0 * (double)CLEVEL / 200.0 + (double)in_pData->skLevel);
	const unsigned short level = m_pcSkill.GetSkillLevel(SKID_CR_DEFENDER, 0);
	int val2 = (int)((double)(((short)level * 10 + in_pData->skLevel * 15) * CLEVEL) / 100.0);
	this->SetEffective(EFST_PRESTIGE, delay, val1, val2, 0, 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C89D2
// FUNCTION: fn_04786
CActor::SKILL_RETURN CPC::LG_BANDING(MSG_TYPE_SKILLDATA* in_pData)
{
	this->ReduceSPByUseSkill(in_pData->spCost);
	if (this->GetEffective(EFST_BANDING, 0) != 0)
		this->ResetEffective(EFST_BANDING, 0);
	else
		this->SetEffective(EFST_BANDING, 0x270f, in_pData->skLevel, 0, 0, 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C8A33
// FUNCTION: fn_04787
void CPC::LG_BANDING_OnTouched(CCharacter* in_cpTarget, short in_SKLevel)
{
	if (in_cpTarget->GetEffective(EFST_BANDING_DEFENCE, 0) != 0)
		return;
	CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_SETINVINCIBLE, 0xbb8, 0x90f, 0, MSGpar::CVar());
	if (in_cpTarget->IsTarget(this, 0) == 0)
		return;
	int v = 0;
	in_cpTarget->GetParameterValue(VAR_AGI, v);
	int chance = CLEVEL / 5 + in_SKLevel * 5 - v / 10;
	if (GetServerRandom(0, 0x4e20) % 100 < chance)
		in_cpTarget->SetEffective(EFST_BANDING_DEFENCE, in_SKLevel * 0x7d0, -0x5a, 0, 0, 0);
}

// OFFSET: 0x004C9588
// FUNCTION: fn_04795
CActor::SKILL_RETURN CPC::LG_MOONSLASHER(MSG_TYPE_SKILLDATA* in_pData)
{
	LG_SKILL(SK_LG_MOONSLASHER, 0x910);
	this->ReduceSPByUseSkill(in_pData->spCost);
	const unsigned short overbrand = m_pcSkill.GetSkillLevel(SKID_LG_OVERBRAND, 0);
	int dmg = (int)((double)(((short)overbrand * 0x50 + in_pData->skLevel * 0x78) * CLEVEL) / 100.0);
	int range = cp->GetSplashRange(in_pData->skLevel);
	int rigidity = cp->GetRigidityPercent(in_pData->skLevel);
	int x, y;
	this->GetParameterValue(VAR_CURXPOS, x);
	this->GetParameterValue(VAR_CURYPOS, y);
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_pData->SKID, in_pData->skLevel);
	MSG_TYPE2_THREEDWORD msg(in_pData->SKID, in_pData->skLevel, 0);
	this->SplashAttack(dmg, (short)x, (short)y, 0, range, range, this->GetAccountID(), &msg, rigidity, 1);
	return SKILL_RETURN_SUCCESS;
}

#include "SkillOperationAsb7.h"

namespace
{
struct LG_RAYOFGENESISoperation : public SkillStuff::Operation_BT_V2
{
	LG_RAYOFGENESISoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// OFFSET: 0x004C8996
	// FUNCTION: fn_04785
	virtual void operator()(CCharacter* in_cpCharacter) const
	{
		if (in_cpCharacter != m_cpPC && in_cpCharacter->IsTarget(m_cpPC, 0) != 0 && in_cpCharacter->IsActor())
			m_targets.push_back(in_cpCharacter);
	}
	void Attack(int in_SKLevel, int in_xPos, int in_yPos);  // name ours

private:
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_targets;};

void LG_RAYOFGENESISoperation::Attack(int in_SKLevel, int in_xPos, int in_yPos)  // 0x4ca93c
{
	if (m_targets.empty())
		return;
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_LG_RAYOFGENESIS;
	msg.m_SKLevel = (short)in_SKLevel;
	msg.skLevel = (short)in_SKLevel;
	msg.m_Cell1 = (short)in_xPos;
	msg.actionType = ACTION_SPLASH;
	msg.m_Cell2 = (short)in_yPos;
	msg.srcAID = m_cpPC->GetAccountID();
	msg.m_HitCount = 7;
	msg.m_Flag = 1;
	const int percent = (int)((short)m_cpPC->m_characterInfo.clevel * in_SKLevel * 200 / 100.0);
	for (std::vector<CCharacter*>::const_iterator iter = m_targets.begin(); iter != m_targets.end(); ++iter)
	{
		CCharacter* actor = *iter;
		msg.targetAID = actor->GetAccountID();
		if (!static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, percent, 100, false))
			continue;
		if (actor->IsRightProperty(PROPERTY_UNDEAD) || actor->GetParameterValue64(VAR_RACE) == 6)
			m_cpPC->SetHandicapState(HEALTH_BLIND, actor, 500, m_cpPC->GetAttackMotionTime(), 0, 0, 0);
	}
}
}

// OFFSET: 0x004C9EE8
// FUNCTION: fn_04803
CActor::SKILL_RETURN CPC::LG_RAYOFGENESIS(MSG_TYPE_SKILLDATA* in_pData)
{
	LG_SKILL(SK_LG_RAYOFGENESIS, 0x911);
	const int needHPPercent = cp->GetNeedHPPercent(in_pData->skLevel);
	const int needHP = GetMaxHP() * needHPPercent;
	this->ReduceSPByUseSkill(in_pData->spCost);
	this->UpdateParameterValue(VAR_HP, needHP / -100);
	int range = cp->GetSplashRange(in_pData->skLevel);
	if (m_mapRes == NULL)
		return SKILL_RETURN_FAIL;
	NotifyGroundSkillUsing((unsigned short)in_pData->SKID, (short)in_pData->skLevel, (short)in_pData->xPos, (short)in_pData->yPos, timeGetTime());
	LG_RAYOFGENESISoperation operation(this);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(m_mapRes, in_pData->xPos, in_pData->yPos, range), operation);
	operation.Attack(in_pData->skLevel, (int)this->GetParameterValue64(VAR_CURXPOS), (int)this->GetParameterValue64(VAR_CURYPOS));
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C99A1
// FUNCTION: fn_04799
CActor::SKILL_RETURN CPC::LG_PIETY(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData)
{
	LG_SKILL(SK_LG_PIETY, 0x912);
	this->ConsumeItem(0x20b, 2, NULL, 0);
	this->ReduceSPByUseSkill(in_pData->spCost);
	int delay = cp->GetDelayTime(in_pData->skLevel);
	if (this == in_cpTarget && (int)m_groupMember.size() == 0)
	{
		this->SetEffective(EFST_BENEDICTIO, delay, 1, 0, 0, 0);
		this->SetCurrentState(6);
		Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_pData->SKID, in_pData->skLevel);
		return SKILL_RETURN_SUCCESS;
	}
	for (std::list<unsigned long>::iterator it = m_groupMember.begin(); it != m_groupMember.end(); ++it)
	{
		const unsigned long memberAID = *it;
		CPC* member = (CPC*)CCharacterMgr::GetObj()->FindCharacter(memberAID, 0);
		if (member != NULL && in_cpTarget->IsMyArea(member, 1))
		{
			member->SetEffective(EFST_BENEDICTIO, delay, 1, 0, 0, 0);
			member->SetCurrentState(6);
			member->Broadcast_ZC_NOTIFY_SKILL2(member->GetAccountID(), (unsigned short)in_pData->SKID, in_pData->skLevel);
		}
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C8DCD
// FUNCTION: fn_04790
CActor::SKILL_RETURN CPC::LG_EARTHDRIVE(MSG_TYPE_SKILLDATA* in_pData)
{
	LG_SKILL(SK_LG_EARTHDRIVE, 0x913);
	IVItEquipItem* shield;
	CITP* itpTmp;
	if (!IS_SHIELD_EQUIPED(this, shield))
		return SKILL_RETURN_FAIL_CONDITION;
	this->ReduceSPByUseSkill(in_pData->spCost);
	int range = cp->GetSplashRange(in_pData->skLevel);
	int count = cp->GetAttackCount(in_pData->skLevel);
	int weight = itpTmp->m_weight;
	int dmg = (int)((double)(CLEVEL * (weight / 10) * (in_pData->skLevel + 1)) / 100.0);
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_pData->SKID, in_pData->skLevel);
	MSG_TYPE2_THREEDWORD msg(in_pData->SKID, in_pData->skLevel, 0);
	if (this->SplashAttack(dmg, (short)m_pathInfo.m_moveInfo.xPos, (short)m_pathInfo.m_moveInfo.yPos, 0, range, range, this->GetAccountID(), &msg, count, 1) != 0)
	{
		const int percent = in_pData->skLevel;
		if (GetServerRandom(0, 0x4e20) % 100 < percent)
			this->OnDamageEquipment(0x20);
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C91E0
// FUNCTION: fn_04793
CActor::SKILL_RETURN CPC::LG_HESPERUSLIT(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData, SKILLATTACK_MSG* in_pMsg)
{
	LG_SKILL(SK_LG_HESPERUSLIT, 0x914);
	this->ReduceSPByUseSkill(in_pData->spCost);
	std::vector<CPC*> list;
	RoyalGuardBanding::GetPlayerList(this, &list);
	int count = (int)list.size();
	if (count < 2 && this->GetEffective(EFST_INSPIRATION, 0) != 0)
		count = 3;
	else
	{
		for (std::vector<CPC*>::iterator it = list.begin(); it != list.end(); ++it)
		{
			if (*it != this)
				(*it)->ReduceSPByUseSkill(in_pData->spCost / 2);
		}
	}
	int percent = (int)((double)((in_pData->skLevel * 0x78 + count * 0xc8) * CLEVEL) / 100.0);
	if (count == 6)
		percent = percent * 150 / 100;
	in_pMsg->m_HitCount = (short)count;
	if (this->SkillAttack(in_pMsg, percent, 100, false) != 0)
	{
		if (count == 4)
		{
			int rnd = GetServerRandom(0xfa0, 0x1f40);
			SetHandicapState(BODY_STUN, in_cpTarget, 0x3e8, this->GetAttackMotionTime(), rnd, 0, 1);
		}
		else if (count == 6)
		{
			int rnd = GetServerRandom(0, 20000) % 5 + 1;
			COMMAND_QUEUE cq;
			cq.commandID = USE_AUTOSPELL_IN;
			cq.sender = this->GetAccountID();
			cq.executionTime = this->GetAttackMotionTime() + timeGetTime();
			cq.par1 = 0x908;
			cq.par2 = in_cpTarget->GetAccountID();
			cq.par3 = rnd;
			this->InsertCommand(&cq);
		}
		else if (count == 7)
		{
			for (std::vector<CPC*>::iterator it = list.begin(); it != list.end(); ++it)
			{
				CPC* p = *it;
				p->m_pcSkill.AddForceOfVanguard((unsigned short)p->GetEffective(EFST_FORCEOFVANGUARD, 0));
			}
		}
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C9447
// FUNCTION: fn_04794
CActor::SKILL_RETURN CPC::LG_INSPIRATION(MSG_TYPE_SKILLDATA* in_pData)
{
	LG_SKILL(SK_LG_INSPIRATION, 0x915);
	this->ReduceSPByUseSkill(in_pData->spCost);
	this->ResetAllEffective(7);
	this->ResetAllEffective(1);
	int packed = (CLEVEL << 16) + m_characterInfo.joblevel;
	this->SetEffective(EFST_INSPIRATION, cp->GetDelayTime(in_pData->skLevel), in_pData->skLevel, GetMaxHP(), packed, 0);
	this->SetBodyStateTimeInfo(0, 0, 0);
	this->SetHealthStateTimeInfo(0, 0, 0);
	// 0x4c951e: at most a million
	double loss = (double)g_expParameter.GetNextExp(m_characterInfo.clevel, m_characterInfo.job) / 100.0;
	if (loss > 1000000.0)
		loss = 1000000.0;
	this->UpdateParameterValue(VAR_EXP, -(int)loss);
	return SKILL_RETURN_SUCCESS;
}
