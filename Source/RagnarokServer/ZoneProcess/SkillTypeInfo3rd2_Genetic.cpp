// SkillTypeInfo3rd2_Genetic.obj: the Genetic's skills' value tables (read once from the skill script, tokens 10009...),
// cast conditions, the training sword and cart remodeling messages and Metalic Sound's (base build PDB). The cpSK_GN_X
// this unit: the skills' Init and the other OnMsg (SkillTypeBaseInfo, other units).

#include <vector>
#include "PC.h"
#include "Actor.h"
#include "SkillTypeInfo2.h"
#include "Character.h"
#include "CharacterMgr.h"
#include "CInstantVar.h"
#include "IVItItem.h"
#include "ITP.h"
#include "ITPMgr.h"
#include "MapRes.h"
#include "MSG_TYPE.h"
#include "SectionMgr.h"
#include "Skill.h"
#include "ZoneEnums.h"
#include "Skills/SK_GN_BLOOD_SUCKER.h"
#include "Skills/SK_GN_CARTBOOST.h"
#include "Skills/SK_GN_CARTCANNON.h"
#include "Skills/SK_GN_CART_TORNADO.h"
#include "Skills/SK_GN_CHANGEMATERIAL.h"
#include "Skills/SK_GN_CRAZYWEED.h"
#include "Skills/SK_GN_DEMONIC_FIRE.h"
#include "Skills/SK_GN_FIRE_EXPANSION.h"
#include "Skills/SK_GN_FIRE_EXPANSION_ACID.h"
#include "Skills/SK_GN_HELLS_PLANT.h"
#include "Skills/SK_GN_MAKEBOMB.h"
#include "Skills/SK_GN_MANDRAGORA.h"
#include "Skills/SK_GN_MIX_COOKING.h"
#include "Skills/SK_GN_REMODELING_CART.h"
#include "Skills/SK_GN_SLINGITEM.h"
#include "Skills/SK_GN_SPORE_EXPLOSION.h"
#include "Skills/SK_GN_S_PHARMACY.h"
#include "Skills/SK_GN_THORNS_TRAP.h"
#include "Skills/SK_GN_TRAINING_SWORD.h"
#include "Skills/SK_GN_WALLOFTHORN.h"
#include "Skills/SK_WM_METALICSOUND.h"
#include "Skills/SK_SO_VARETYR_SPEAR.h"
#include "Skills/SK_SO_POISON_BUSTER.h"
#include "Skills/SK_SC_TRIANGLESHOT.h"
#include "Skills/SK_SC_FATALMENACE.h"
#include "Skills/SK_LG_OVERBRAND_PLUSATK.h"
#include "Skills/SK_LG_SHIELDPRESS.h"
#include "Skills/SK_RA_WUGSTRIKE.h"
#include "Skills/SK_RA_AIMEDBOLT.h"
#include "Skills/SK_RA_ARROWSTORM.h"
#include "Skills/SK_NC_POWERSWING.h"
#include "Skills/SK_NC_AXEBOOMERANG.h"
#include "Skills/SK_NC_ANALYZE.h"
#include "Skills/SK_NC_ARMSCANNON.h"
#include "Skills/SK_NC_FLAMELAUNCHER.h"
#include "Skills/SK_NC_VULCANARM.h"
#include "Skills/SK_NC_PILEBUNKER.h"
#include "Skills/SK_NC_BOOSTKNUCKLE.h"
#include "Skills/SK_GC_CROSSIMPACT.h"
#include "Skills/SK_AB_DUPLELIGHT_MAGIC.h"
#include "Skills/SK_AB_DUPLELIGHT_MELEE.h"
#include "Skills/SK_AB_JUDEX.h"


void SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(CPC* const in_cpPlayer, int in_SKID, int in_ITID, int in_Count);

#define FireExpansionNeedItem(level) ((unsigned int)(level) <= 5 ? m_NeedItem[(level) - 1].itemID : 0)
#define FireExpansionNeedCount(level) ((unsigned int)(level) <= 5 ? m_NeedItem[(level) - 1].count : 0)

// OFFSET: 0x0066EE33
// FUNCTION: fn_15496
int SK_GN_TRAINING_SWORD::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
		if (skLevel >= 1)
			sender->SetEffective(EFST_GN_TRAINING_SWORD, 9999, skLevel, GetPlusATKAmount(skLevel), GetPlusHitSuccessValueAmount(skLevel), 0);
		break;
	case SM_RESET_SKILL:
		sender->ResetEffective(EFST_GN_TRAINING_SWORD, 0);
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0066E329
// FUNCTION: fn_15471
int SK_GN_TRAINING_SWORD::GetPlusATKAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* PlusATKAmountTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (PlusATKAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066E421
// FUNCTION: fn_15473
int SK_GN_TRAINING_SWORD::GetPlusHitSuccessValueAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* PlusHitSuccessValueAmountTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (PlusHitSuccessValueAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066EDAD
// FUNCTION: fn_15495
int SK_GN_REMODELING_CART::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
		if (skLevel >= 1)
			sender->SetEffective(EFST_GN_REMODELING_CART, 9999, skLevel, GetPlusHitSuccessValueAmountForCartSK(skLevel),
				GetPlusCartMaxWeightAmount(skLevel), 0);
		break;
	case SM_RESET_SKILL:
		sender->ResetEffective(EFST_GN_REMODELING_CART, 0);
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0066E49D
// FUNCTION: fn_15474
int SK_GN_REMODELING_CART::GetPlusHitSuccessValueAmountForCartSK(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* PlusHitSuccessValueAmountForCartSKTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (PlusHitSuccessValueAmountForCartSKTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066E3A5
// FUNCTION: fn_15472
int SK_GN_REMODELING_CART::GetPlusCartMaxWeightAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* PlusCartMaxWeightAmountTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (PlusCartMaxWeightAmountTbl)->value.GetValue(in_SKLevel - 1);
}

int SK_GN_CART_TORNADO::GetKnockBackRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* KnockBackRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (KnockBackRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066D778
// FUNCTION: fn_15446
int SK_GN_CART_TORNADO::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ApplyRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066E8D0
// FUNCTION: fn_15483
int SK_GN_CARTCANNON::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		int cart = 0;
		ch->GetParameterValue(VAR_ISCARTON, cart);
		if (cart == 0)
		{
			result = 57;
			return 0;
		}
		IVItItem* arrow = ((CPC*)ch)->m_pcitemInventoryMgr.GetEquipedArrow();
		if (!arrow || arrow->GetCount() <= 0)
		{
			result = 37;
			return 0;
		}
		CITP* itp = g_itpMgr.GetITP(arrow->m_ID);
		if (!itp || 19 != itp->GetType())
		{
			result = 37;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x0066D6FC
// FUNCTION: fn_15445
int SK_GN_CARTCANNON::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066E890
// FUNCTION: fn_15482
int SK_GN_CARTBOOST::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		int cart = 0;
		ch->GetParameterValue(VAR_ISCARTON, cart);
		if (cart == 0)
		{
			result = 57;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x0066E0BD
// FUNCTION: fn_15466
int SK_GN_CARTBOOST::GetMoveHastPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* MoveHastPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (MoveHastPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066E2AD
// FUNCTION: fn_15470
int SK_GN_CARTBOOST::GetPlusATKAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* PlusATKAmountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (PlusATKAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066DDC4
// FUNCTION: fn_15459
int SK_GN_CARTBOOST::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066ECC0
// FUNCTION: fn_15493
int SK_GN_THORNS_TRAP::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetInstantVar(CInstantVar::GN_THORNS_TRAP_INSTALL_CNT) >= GetMaxInstallCnt(level))
	{
		result = 19;
		return 0;
	}
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CActor*)ch)->IsExistItem(6210, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_GN_THORNS_TRAP, 6210, 1);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x0066DECD
// FUNCTION: fn_15462
int SK_GN_THORNS_TRAP::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066DADC
// FUNCTION: fn_15453
int SK_GN_THORNS_TRAP::GetDamagePerSec(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DamagePerSecTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (DamagePerSecTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066E041
// FUNCTION: fn_15465
int SK_GN_THORNS_TRAP::GetMaxInstallCnt(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* MaxInstallCntTbl = (STRUCT_SK_INTVALUE*)GetInfo(10028);
	return (MaxInstallCntTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_15211
int SK_WM_METALICSOUND::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
			MSG_TYPE_SKILLDATA data;
			data.SKID = receiver;
			data.skLevel = skLevel;
			data.spCost = par3;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0066E821
// FUNCTION: fn_15481
int SK_GN_BLOOD_SUCKER::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (ch->GetInstantVar(CInstantVar::GN_BLOOD_SUCKER_CNT) >= 3)
		{
			result = 60;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(6211, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_GN_BLOOD_SUCKER, 6211, 1);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x0066DD48
// FUNCTION: fn_15458
int SK_GN_BLOOD_SUCKER::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066D9E4
// FUNCTION: fn_15451
int SK_GN_BLOOD_SUCKER::GetBloodSuckerDamage(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* BloodSuckerDamageTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (BloodSuckerDamageTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066DA60
// FUNCTION: fn_15452
int SK_GN_BLOOD_SUCKER::GetBloodSuckerPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* BloodSuckerPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (BloodSuckerPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066EC6E
// FUNCTION: fn_15492
int SK_GN_SPORE_EXPLOSION::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CActor*)ch)->IsExistItem(6212, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_GN_SPORE_EXPLOSION, 6212, 1);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x0066DCCC
// FUNCTION: fn_15457
int SK_GN_SPORE_EXPLOSION::GetExplosionDelayTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ExplosionDelayTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ExplosionDelayTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066D680
// FUNCTION: fn_15444
int SK_GN_SPORE_EXPLOSION::GetApplyRadius(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadiusTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (ApplyRadiusTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066ED3D
// FUNCTION: fn_15494
int SK_GN_WALLOFTHORN::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetInstantVar(CInstantVar::GN_WALLOFTHORN_CNT) > 0)
	{
		result = 19;
		return 0;
	}
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CActor*)ch)->IsExistItem(6210, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_GN_WALLOFTHORN, 6210, 1);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x0066DF49
// FUNCTION: fn_15463
int SK_GN_WALLOFTHORN::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066E231
// FUNCTION: fn_15469
int SK_GN_WALLOFTHORN::GetObjHP(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* pObjHPTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (pObjHPTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066E98B
// FUNCTION: fn_15485
int SK_GN_CRAZYWEED::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CActor*)ch)->IsExistItem(6210, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_GN_CRAZYWEED, 6210, 1);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x0066DC50
// FUNCTION: fn_15456
int SK_GN_CRAZYWEED::GetDropRadius(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DropRadiusTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (DropRadiusTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066DBD4
// FUNCTION: fn_15455
int SK_GN_CRAZYWEED::GetDropCnt(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DropCntTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (DropCntTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066E9DD
// FUNCTION: fn_15486
int SK_GN_DEMONIC_FIRE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CActor*)ch)->IsExistItem(7135, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_GN_DEMONIC_FIRE, 7135, 1);
			result = 70;
			return 0;
		}
	}
	if (IsExistInSCREEN(ch, SKID_GN_DEMONIC_FIRE))
	{
		result = 15;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0066E785
// FUNCTION: fn_15480
bool SK_GN_DEMONIC_FIRE::IsExistInSCREEN(CCharacter* ch, int level) const
{
	int x = 0;
	int y = 0;
	ch->GetParameterValue(VAR_CURXPOS, x);
	ch->GetParameterValue(VAR_CURYPOS, y);
	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	ch->GetMapRes()->m_sectionMgr.GetNeighborhoodSections(x, y, 18, &sections);
	for (int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* section = sections.section[i];
		if (section == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end(); ++it)
		{
			CCharacter* other = *it;
			if (other != NULL && other->GetType() == SKILL_TYPE && level == ((CSkill*)other)->GetSKID())  // ASB7: the second argument is the skill's ID
				return true;
		}
	}
	return false;
}

// OFFSET: 0x0066DE40
// FUNCTION: fn_15460
int SK_GN_DEMONIC_FIRE::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066D50C
// FUNCTION: fn_15441
int SK_GN_DEMONIC_FIRE::Get2secondMATKpercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* per2secondMATKpercentTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (per2secondMATKpercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066D490
// FUNCTION: fn_15440
int SK_GN_DEMONIC_FIRE::Get2secondBURNNINGpercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* per2secondBURNNINGpercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (per2secondBURNNINGpercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066EA50
// FUNCTION: fn_15487
int SK_GN_FIRE_EXPANSION::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (FireExpansionNeedCount(level) > 0
			&& !((CActor*)ch)->IsExistItem(FireExpansionNeedItem(level), FireExpansionNeedCount(level), true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_GN_FIRE_EXPANSION, FireExpansionNeedItem(level),
				FireExpansionNeedCount(level));
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x0066D588
// FUNCTION: fn_15442
int SK_GN_FIRE_EXPANSION_ACID::GetATKCnt(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ATKCntTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ATKCntTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066DB58
// FUNCTION: fn_15454
int SK_GN_FIRE_EXPANSION_ACID::GetDestructionItemPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DestructionItemPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (DestructionItemPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066EAEC
// FUNCTION: fn_15488
int SK_GN_HELLS_PLANT::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetInstantVar(CInstantVar::GN_HELLS_PLANT_INSTALL_CNT) >= GetMaxInstallCnt(level))
	{
		result = 19;
		return 0;
	}
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CActor*)ch)->IsExistItem(7137, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_GN_HELLS_PLANT, 7137, 1);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x0066DEBC
// FUNCTION: fn_15461
int SK_GN_HELLS_PLANT::GetLifeTM(int in_SKLevel) const
{
	return (in_SKLevel + 1) * 7000;
}

// OFFSET: 0x0066DFC5
// FUNCTION: fn_15464
int SK_GN_HELLS_PLANT::GetMaxInstallCnt(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* MaxInstallCntTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (MaxInstallCntTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066D968
// FUNCTION: fn_15450
int SK_GN_HELLS_PLANT::GetBLOODINGpercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* BLOODINGpercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (BLOODINGpercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066E68D
// FUNCTION: fn_15478
int SK_GN_HELLS_PLANT::GetSTUNpercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* STUNpercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (STUNpercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066EBBB
// FUNCTION: fn_15490
int SK_GN_MANDRAGORA::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CActor*)ch)->IsExistItem(6217, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_GN_MANDRAGORA, 6217, 1);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x0066D8EC
// FUNCTION: fn_15449
int SK_GN_MANDRAGORA::GetApplySuccessPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplySuccessPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplySuccessPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066E611
// FUNCTION: fn_15477
int SK_GN_MANDRAGORA::GetReduceSPPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceSPPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ReduceSPPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066E595
// FUNCTION: fn_15476
int SK_GN_MANDRAGORA::GetReduceINTAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceINTAmountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (ReduceINTAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066D870
// FUNCTION: fn_15448
int SK_GN_MANDRAGORA::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10029);
	return (ApplyRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046D85D
// FUNCTION: fn_03195
int SK_GN_MANDRAGORA::GetLifeTM(int in_SKLevel) const
{
	return (in_SKLevel + 1) * 5000;
}

// OFFSET: 0x0066E953
// FUNCTION: fn_15484
int SK_GN_CHANGEMATERIAL::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE && ch->GetInstantVar(CInstantVar::GN_CHANGEMATERIAL_WAIT_CNT) > 0)
	{
		result = 10;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0066E1B5
// FUNCTION: fn_15468
int SK_GN_MIX_COOKING::GetMultiplyFactor(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* MultiplyFactorTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (MultiplyFactorTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066E139
// FUNCTION: fn_15467
int SK_GN_MAKEBOMB::GetMultiplyFactor(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* MultiplyFactorTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (MultiplyFactorTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066E519
// FUNCTION: fn_15475
int SK_GN_S_PHARMACY::GetProductCnt(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ProductCntTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ProductCntTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066E709
// FUNCTION: fn_15479
int SK_GN_S_PHARMACY::GetStandardManufactureFactor(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* StandardManufactureFactorTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (StandardManufactureFactorTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066EC0D
// FUNCTION: fn_15491
int SK_GN_SLINGITEM::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != PC_TYPE)
	{
		result = 10;
		return 0;
	}
	IVItItem* arrow = ((CPC*)ch)->m_pcitemInventoryMgr.GetEquipedArrow();
	if (arrow)
	{
		CITP* itp = g_itpMgr.GetITP(arrow->m_ID);
		if (itp && 17 == itp->GetType())
			return 1;
	}
	result = 6;
	return 0;
}

// the Wall of Thorn's install offsets (linker/CIL.obj, the base build's values)
SK_GN_WALLOFTHORN::InstallOffsetPos SK_GN_WALLOFTHORN::m_InstallOffsetPosTbl[16] = {
	{ -2, 2 }, { -1, 2 }, { 0, 2 }, { 1, 2 }, { 2, 2 }, { 2, 1 }, { 2, 0 }, { 2, -1 },
	{ 2, -2 }, { 1, -2 }, { 0, -2 }, { -1, -2 }, { -2, -2 }, { -2, -1 }, { -2, 0 }, { -2, 1 },
};

// the item each Fire Expansion level needs (linker/CIL.obj, the base build's values)
SK_GN_FIRE_EXPANSION::NEEDITEM SK_GN_FIRE_EXPANSION::m_NeedItem[5] = {
	{ 6216, 1 }, { 6213, 1 }, { 6214, 1 }, { 6215, 1 }, { 7136, 1 },
};

// ICF twins of SK_WM_METALICSOUND::OnMsg (one body at 0x5b4755 in the base build; npcevent69)
// FOLDED: fn_15211
int SK_SO_VARETYR_SPEAR::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
			MSG_TYPE_SKILLDATA data;
			data.SKID = receiver;
			data.skLevel = skLevel;
			data.spCost = par3;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15211
int SK_SO_POISON_BUSTER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
			MSG_TYPE_SKILLDATA data;
			data.SKID = receiver;
			data.skLevel = skLevel;
			data.spCost = par3;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15211
int SK_SC_TRIANGLESHOT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
			MSG_TYPE_SKILLDATA data;
			data.SKID = receiver;
			data.skLevel = skLevel;
			data.spCost = par3;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15211
int SK_SC_FATALMENACE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
			MSG_TYPE_SKILLDATA data;
			data.SKID = receiver;
			data.skLevel = skLevel;
			data.spCost = par3;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15211
int SK_LG_OVERBRAND_PLUSATK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
			MSG_TYPE_SKILLDATA data;
			data.SKID = receiver;
			data.skLevel = skLevel;
			data.spCost = par3;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15211
int SK_LG_SHIELDPRESS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
			MSG_TYPE_SKILLDATA data;
			data.SKID = receiver;
			data.skLevel = skLevel;
			data.spCost = par3;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15211
int SK_GN_FIRE_EXPANSION_ACID::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
			MSG_TYPE_SKILLDATA data;
			data.SKID = receiver;
			data.skLevel = skLevel;
			data.spCost = par3;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15211
int SK_GN_SPORE_EXPLOSION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
			MSG_TYPE_SKILLDATA data;
			data.SKID = receiver;
			data.skLevel = skLevel;
			data.spCost = par3;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15211
int SK_GN_BLOOD_SUCKER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
			MSG_TYPE_SKILLDATA data;
			data.SKID = receiver;
			data.skLevel = skLevel;
			data.spCost = par3;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15211
int SK_GN_CARTCANNON::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
			MSG_TYPE_SKILLDATA data;
			data.SKID = receiver;
			data.skLevel = skLevel;
			data.spCost = par3;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15211
int SK_RA_WUGSTRIKE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
			MSG_TYPE_SKILLDATA data;
			data.SKID = receiver;
			data.skLevel = skLevel;
			data.spCost = par3;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15211
int SK_RA_AIMEDBOLT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
			MSG_TYPE_SKILLDATA data;
			data.SKID = receiver;
			data.skLevel = skLevel;
			data.spCost = par3;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15211
int SK_RA_ARROWSTORM::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
			MSG_TYPE_SKILLDATA data;
			data.SKID = receiver;
			data.skLevel = skLevel;
			data.spCost = par3;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15211
int SK_NC_POWERSWING::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
			MSG_TYPE_SKILLDATA data;
			data.SKID = receiver;
			data.skLevel = skLevel;
			data.spCost = par3;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15211
int SK_NC_AXEBOOMERANG::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
			MSG_TYPE_SKILLDATA data;
			data.SKID = receiver;
			data.skLevel = skLevel;
			data.spCost = par3;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15211
int SK_NC_ANALYZE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
			MSG_TYPE_SKILLDATA data;
			data.SKID = receiver;
			data.skLevel = skLevel;
			data.spCost = par3;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15211
int SK_NC_ARMSCANNON::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
			MSG_TYPE_SKILLDATA data;
			data.SKID = receiver;
			data.skLevel = skLevel;
			data.spCost = par3;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15211
int SK_NC_FLAMELAUNCHER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
			MSG_TYPE_SKILLDATA data;
			data.SKID = receiver;
			data.skLevel = skLevel;
			data.spCost = par3;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15211
int SK_NC_VULCANARM::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
			MSG_TYPE_SKILLDATA data;
			data.SKID = receiver;
			data.skLevel = skLevel;
			data.spCost = par3;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15211
int SK_NC_PILEBUNKER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
			MSG_TYPE_SKILLDATA data;
			data.SKID = receiver;
			data.skLevel = skLevel;
			data.spCost = par3;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15211
int SK_NC_BOOSTKNUCKLE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
			MSG_TYPE_SKILLDATA data;
			data.SKID = receiver;
			data.skLevel = skLevel;
			data.spCost = par3;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15211
int SK_GC_CROSSIMPACT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
			MSG_TYPE_SKILLDATA data;
			data.SKID = receiver;
			data.skLevel = skLevel;
			data.spCost = par3;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15211
int SK_AB_DUPLELIGHT_MAGIC::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
			MSG_TYPE_SKILLDATA data;
			data.SKID = receiver;
			data.skLevel = skLevel;
			data.spCost = par3;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15211
int SK_AB_DUPLELIGHT_MELEE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
			MSG_TYPE_SKILLDATA data;
			data.SKID = receiver;
			data.skLevel = skLevel;
			data.spCost = par3;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15211
int SK_AB_JUDEX::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
			MSG_TYPE_SKILLDATA data;
			data.SKID = receiver;
			data.skLevel = skLevel;
			data.spCost = par3;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// ICF twins of SK_GN_CARTBOOST::IsSpellConditionGratify (one body at 0x5b44c6 in the base build; npcevent69)
// FOLDED: fn_15482
int SK_GN_CART_TORNADO::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		int cart = 0;
		ch->GetParameterValue(VAR_ISCARTON, cart);
		if (cart == 0)
		{
			result = 57;
			return 0;
		}
	}
	return 1;
}
