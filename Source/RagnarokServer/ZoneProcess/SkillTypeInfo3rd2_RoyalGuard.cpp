// SkillTypeInfo3rd2_RoyalGuard.obj: the Royal Guard skills' value tables (read once from the skill script, tokens 10009...)
// and cast conditions (base build PDB), plus the OnMsg bodies the base build folded into this unit.

#include "PC.h"
#include "ExpParameter.h"
#include "SkillTypeInfo2.h"
#include "CharacterMgr.h"
#include "MSG_TYPE.h"
#include "Character.h"
#include "PCStuff.h"
#include "ITP.h"
#include "ITPMgr.h"
#include "ZoneEnums.h"
#include "Skills/SK_GC_ANTIDOTE.h"
#include "Skills/SK_GC_CLOAKINGEXCEED.h"
#include "Skills/SK_GC_HALLUCINATIONWALK.h"
#include "Skills/SK_GC_POISONINGWEAPON.h"
#include "Skills/SK_GC_ROLLINGCUTTER.h"
#include "Skills/SK_GC_VENOMIMPRESS.h"
#include "Skills/SK_GC_WEAPONBLOCKING.h"
#include "Skills/SK_GC_WEAPONCRUSH.h"
#include "Skills/SK_RK_DRAGONBREATH.h"
#include "Skills/SK_RK_ENCHANTBLADE.h"
#include "Skills/SK_RK_IGNITIONBREAK.h"
#include "Skills/SK_EL_WATER_BARRIER.h"
#include "Skills/SK_EL_ZEPHYR.h"
#include "Skills/SK_EL_POWER_OF_GAIA.h"
#include "Skills/SK_EL_PYROTECHNIC.h"
#include "Skills/SK_EL_HEATER.h"
#include "Skills/SK_EL_TROPIC.h"
#include "Skills/SK_EL_AQUAPLAY.h"
#include "Skills/SK_EL_COOLER.h"
#include "Skills/SK_EL_CHILLY_AIR.h"
#include "Skills/SK_EL_GUST.h"
#include "Skills/SK_EL_BLAST.h"
#include "Skills/SK_EL_WILD_STORM.h"
#include "Skills/SK_EL_PETROLOGY.h"
#include "Skills/SK_EL_CURSED_SOIL.h"
#include "Skills/SK_EL_UPHEAVAL.h"
#include "Skills/SK_EL_CIRCLE_OF_FIRE.h"
#include "Skills/SK_EL_FIRE_CLOAK.h"
#include "Skills/SK_EL_WATER_SCREEN.h"
#include "Skills/SK_EL_WATER_DROP.h"
#include "Skills/SK_EL_WIND_STEP.h"
#include "Skills/SK_EL_WIND_CURTAIN.h"
#include "Skills/SK_EL_SOLID_SKIN.h"
#include "Skills/SK_EL_STONE_SHIELD.h"
#include "Skills/SK_LG_TRAMPLE.h"
#include "Skills/SK_LG_REFLECTDAMAGE.h"
#include "Skills/SK_LG_FORCEOFVANGUARD.h"
#include "Skills/SK_LG_EXEEDBREAK.h"
#include "Skills/SK_LG_OVERBRAND_BRANDISH.h"
#include "Skills/SK_LG_PRESTIGE.h"
#include "Skills/SK_LG_BANDING.h"
#include "Skills/SK_LG_MOONSLASHER.h"
#include "Skills/SK_LG_RAYOFGENESIS.h"
#include "Skills/SK_LG_PIETY.h"
#include "Skills/SK_LG_EARTHDRIVE.h"
#include "Skills/SK_LG_INSPIRATION.h"
#include "Skills/SK_LG_HESPERUSLIT.h"
#include "Skills/SK_SR_RIDEINLIGHTNING.h"
#include "Skills/SK_GC_POISONSMOKE.h"
#include "Skills/SK_GN_CRAZYWEED.h"
#include "Skills/SK_GN_CRAZYWEED_ATK.h"
#include "Skills/SK_GN_DEMONIC_FIRE.h"
#include "Skills/SK_GN_FIRE_EXPANSION.h"
#include "Skills/SK_GN_HELLS_PLANT.h"
#include "Skills/SK_GN_THORNS_TRAP.h"
#include "Skills/SK_LG_OVERBRAND.h"
#include "Skills/SK_LG_BANISHINGPOINT.h"
#include "Skills/SK_LG_CANNONSPEAR.h"
#include "Skills/SK_LG_PINPOINTATTACK.h"
#include "Skills/SK_LG_SHIELDPRESS.h"
#include "Skills/SK_LG_SHIELDSPELL.h"
#include "Skills/SK_NC_COLDSLOWER.h"
#include "Skills/SK_NC_MAGICDECOY.h"
#include "Skills/SK_NC_SILVERSNIPER.h"
#include "Skills/SK_RA_CLUSTERBOMB.h"
#include "Skills/SK_RA_COBALTTRAP.h"
#include "Skills/SK_RA_ELECTRICSHOCKER.h"
#include "Skills/SK_RA_FIRINGTRAP.h"
#include "Skills/SK_RA_ICEBOUNDTRAP.h"
#include "Skills/SK_RA_MAGENTATRAP.h"
#include "Skills/SK_RA_MAIZETRAP.h"
#include "Skills/SK_RA_VERDURETRAP.h"
#include "Skills/SK_RK_WINDCUTTER.h"
#include "Skills/SK_SO_ARRULLO.h"
#include "Skills/SK_SO_CLOUD_KILL.h"
#include "Skills/SK_SO_DIAMONDDUST.h"
#include "Skills/SK_SO_EARTHGRAVE.h"
#include "Skills/SK_SO_EARTH_INSIGNIA.h"
#include "Skills/SK_SO_FIRE_INSIGNIA.h"
#include "Skills/SK_SO_PSYCHIC_WAVE.h"
#include "Skills/SK_SO_VACUUM_EXTREME.h"
#include "Skills/SK_SO_WARMER.h"
#include "Skills/SK_SO_WATER_INSIGNIA.h"
#include "Skills/SK_SO_WIND_INSIGNIA.h"
#include "Skills/SK_AB_ANCILLA.h"
#include "Skills/SK_AB_CANTO.h"
#include "Skills/SK_AB_CHEAL.h"
#include "Skills/SK_AB_CLEARANCE.h"
#include "Skills/SK_AB_CLEMENTIA.h"
#include "Skills/SK_AB_DUPLELIGHT.h"
#include "Skills/SK_AB_EXPIATIO.h"
#include "Skills/SK_AB_LAUDAAGNUS.h"
#include "Skills/SK_AB_LAUDARAMUS.h"
#include "Skills/SK_AB_ORATIO.h"
#include "Skills/SK_AB_PRAEFATIO.h"
#include "Skills/SK_AB_RENOVATIO.h"
#include "Skills/SK_AB_SECRAMENT.h"
#include "Skills/SK_AB_SILENTIUM.h"
#include "Skills/SK_EL_FIRE_MANTLE.h"
#include "Skills/SK_GC_COUNTERSLASH.h"
#include "Skills/SK_GC_CREATENEWPOISON.h"
#include "Skills/SK_GC_PHANTOMMENACE.h"
#include "Skills/SK_GN_CARTBOOST.h"
#include "Skills/SK_GN_CART_TORNADO.h"
#include "Skills/SK_GN_CHANGEMATERIAL.h"
#include "Skills/SK_GN_MAKEBOMB.h"
#include "Skills/SK_GN_MANDRAGORA.h"
#include "Skills/SK_GN_MIX_COOKING.h"
#include "Skills/SK_GN_SLINGITEM.h"
#include "Skills/SK_GN_S_PHARMACY.h"
#include "Skills/SK_GN_WALLOFTHORN.h"
#include "Skills/SK_KG_KAGEMUSYA.h"
#include "Skills/SK_MI_ECHOSONG.h"
#include "Skills/SK_MI_HARMONIZE.h"
#include "Skills/SK_MI_RUSH_WINDMILL.h"
#include "Skills/SK_NC_ACCELERATION.h"
#include "Skills/SK_NC_AXETORNADO.h"
#include "Skills/SK_NC_B_SIDESLIDE.h"
#include "Skills/SK_NC_DISJOINT.h"
#include "Skills/SK_NC_EMERGENCYCOOL.h"
#include "Skills/SK_NC_F_SIDESLIDE.h"
#include "Skills/SK_NC_HOVERING.h"
#include "Skills/SK_NC_INFRAREDSCAN.h"
#include "Skills/SK_NC_MAGNETICFIELD.h"
#include "Skills/SK_NC_NEUTRALBARRIER.h"
#include "Skills/SK_NC_REPAIR.h"
#include "Skills/SK_NC_SELFDESTRUCTION.h"
#include "Skills/SK_NC_SHAPESHIFT.h"
#include "Skills/SK_NC_STEALTHFIELD.h"
#include "Skills/SK_OB_OBOROGENSOU.h"
#include "Skills/SK_OB_ZANGETSU.h"
#include "Skills/SK_RA_CAMOUFLAGE.h"
#include "Skills/SK_RA_FEARBREEZE.h"
#include "Skills/SK_RA_SENSITIVEKEEN.h"
#include "Skills/SK_RA_WUGMASTERY.h"
#include "Skills/SK_RA_WUGRIDER.h"
#include "Skills/SK_RK_CRUSHSTRIKE.h"
#include "Skills/SK_SC_AUTOSHADOWSPELL.h"
#include "Skills/SK_SC_BODYPAINT.h"
#include "Skills/SK_SC_DEADLYINFECT.h"
#include "Skills/SK_SC_ENERVATION.h"
#include "Skills/SK_SC_FEINTBOMB.h"
#include "Skills/SK_SC_GROOMY.h"
#include "Skills/SK_SC_IGNORANCE.h"
#include "Skills/SK_SC_INVISIBILITY.h"
#include "Skills/SK_SC_LAZINESS.h"
#include "Skills/SK_SC_SHADOWFORM.h"
#include "Skills/SK_SC_UNLUCKY.h"
#include "Skills/SK_SC_WEAKNESS.h"
#include "Skills/SK_SO_ELECTRICWALK.h"
#include "Skills/SK_SO_EL_ACTION.h"
#include "Skills/SK_SO_EL_ANALYSIS.h"
#include "Skills/SK_SO_EL_CONTROL.h"
#include "Skills/SK_SO_EL_CURE.h"
#include "Skills/SK_SO_FIREWALK.h"
#include "Skills/SK_SO_SPELLFIST.h"
#include "Skills/SK_SO_STRIKING.h"
#include "Skills/SK_SO_SUMMON_AGNI.h"
#include "Skills/SK_SO_SUMMON_AQUA.h"
#include "Skills/SK_SO_SUMMON_TERA.h"
#include "Skills/SK_SO_SUMMON_VENTUS.h"
#include "Skills/SK_WA_MOONLIT_SERENADE.h"
#include "Skills/SK_WA_SWING_DANCE.h"
#include "Skills/SK_WA_SYMPHONY_OF_LOVER.h"
#include "Skills/SK_WM_BEYOND_OF_WARCRY.h"
#include "Skills/SK_WM_DANCE_WITH_WUG.h"
#include "Skills/SK_WM_DEADHILLHERE.h"
#include "Skills/SK_WM_LERADS_DEW.h"
#include "Skills/SK_WM_LULLABY_DEEPSLEEP.h"
#include "Skills/SK_WM_MELODYOFSINK.h"
#include "Skills/SK_WM_RANDOMIZESPELL.h"
#include "Skills/SK_WM_SATURDAY_NIGHT_FEVER.h"
#include "Skills/SK_WM_SIRCLEOFNATURE.h"
#include "Skills/SK_WM_SONG_OF_MANA.h"
#include "Skills/SK_WM_UNLIMITED_HUMMING_VOICE.h"
#include "Skills/SK_WM_VOICEOFSIREN.h"


// FOLDED: fn_15526
int SK_LG_MOONSLASHER::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE && !((CPC*)ch)->IsRightWeaponItemClass(4, 5, 24))
	{
		result = 6;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0066FBCD
// FUNCTION: fn_15524
int SK_LG_TRAMPLE::GetSuccessPercent(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* SuccessPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (SuccessPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_LG_TRAMPLE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0066F21D
// FUNCTION: fn_15504
int SK_LG_REFLECTDAMAGE::GetDelayTime(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DelayTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (DelayTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066F961
// FUNCTION: fn_15519
int SK_LG_REFLECTDAMAGE::GetReflectPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReflectPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ReflectPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066F8E5
// FUNCTION: fn_15518
int SK_LG_REFLECTDAMAGE::GetReduceSPValue(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceSPValueTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (ReduceSPValueTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066FC49
// FUNCTION: fn_15525
int SK_LG_REFLECTDAMAGE::GetSuccessRate(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* SuccessRateTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10029);
	return (SuccessRateTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066EF35
// FUNCTION: fn_15498
int SK_LG_REFLECTDAMAGE::GetDamageCountToSkillOff(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DamageCountToSkillOffTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10030);
	return (DamageCountToSkillOffTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_LG_REFLECTDAMAGE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0066F391
// FUNCTION: fn_15507
int SK_LG_FORCEOFVANGUARD::GetMaxForceOfRageCount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* MaxForceOfRageCountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (MaxForceOfRageCountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066F7ED
// FUNCTION: fn_15516
int SK_LG_FORCEOFVANGUARD::GetReduceSPValue(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceSPValueTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ReduceSPValueTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066F299
// FUNCTION: fn_15505
int SK_LG_FORCEOFVANGUARD::GetForceOfRageAcquirePercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ForceOfRageAcquirePercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (ForceOfRageAcquirePercentTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_LG_FORCEOFVANGUARD::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0066F02D
// FUNCTION: fn_15500
int SK_LG_EXEEDBREAK::GetDelayTime(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* DelayTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (DelayTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066F679
// FUNCTION: fn_15513
int SK_LG_EXEEDBREAK::GetReduceCastingPercent(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* ReduceCastingPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ReduceCastingPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_LG_EXEEDBREAK::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0066F315
// FUNCTION: fn_15506
int SK_LG_OVERBRAND_BRANDISH::GetKnockBackDistance(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* KnockBackDistanceTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (KnockBackDistanceTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03159
int SK_LG_OVERBRAND_BRANDISH::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int spCost, int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0066FED1
// FUNCTION: fn_15531
int SK_LG_PRESTIGE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetEffective(EFST_BANDING, 0))
	{
		result = 10;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0066F1A1
// FUNCTION: fn_15503
int SK_LG_PRESTIGE::GetDelayTime(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* DelayTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (DelayTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_LG_PRESTIGE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0066F771
// FUNCTION: fn_15515
int SK_LG_BANDING::GetReduceSPValue(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* ReduceSPValueTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ReduceSPValueTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066F505
// FUNCTION: fn_15510
int SK_LG_BANDING::GetPlusATK(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* PlusATKTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (PlusATKTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066F581
// FUNCTION: fn_15511
int SK_LG_BANDING::GetPlusDEF(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* PlusDEFTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (PlusDEFTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_LG_BANDING::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0066FAD5
// FUNCTION: fn_15522
int SK_LG_MOONSLASHER::GetSplashRange(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* SplashRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (SplashRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066F9DD
// FUNCTION: fn_15520
int SK_LG_MOONSLASHER::GetRigidityPercent(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* RigidityPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (RigidityPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_LG_MOONSLASHER::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0066FEFE
// FUNCTION: fn_15532
int SK_LG_RAYOFGENESIS::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		int needHPPercent = GetNeedHPPercent(level);
		int hp;
		int maxHP;
		ch->GetParameterValue(VAR_HP, hp);
		ch->GetParameterValue(VAR_MAXHP, maxHP);
		if (hp < maxHP * needHPPercent / 100)
		{
			result = 2;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x0066F40D
// FUNCTION: fn_15508
int SK_LG_RAYOFGENESIS::GetNeedHPPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* NeedHPPercentTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (NeedHPPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066FB51
// FUNCTION: fn_15523
int SK_LG_RAYOFGENESIS::GetSplashRange(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* SplashRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (SplashRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03159
int SK_LG_RAYOFGENESIS::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int spCost, int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0066F125
// FUNCTION: fn_15502
int SK_LG_PIETY::GetDelayTime(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* DelayTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (DelayTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_LG_PIETY::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0066FA59
// FUNCTION: fn_15521
int SK_LG_EARTHDRIVE::GetSplashRange(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* SplashRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (SplashRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066EEB9
// FUNCTION: fn_15497
int SK_LG_EARTHDRIVE::GetAttackCount(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* AttackCountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (AttackCountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066F489
// FUNCTION: fn_15509
int SK_LG_EARTHDRIVE::GetPenaltyPercent(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* PenaltyPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (PenaltyPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066EFB1
// FUNCTION: fn_15499
int SK_LG_EARTHDRIVE::GetDelayTime(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* DelayTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10029);
	return (DelayTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_LG_EARTHDRIVE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0066FD00
// FUNCTION: fn_15527
int SK_LG_EARTHDRIVE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		IVItEquipItem* shield = ((CPC*)ch)->m_pcitemInventoryMgr.GetEquipedItem(LOCATION_LARM);
		if (shield == NULL)
		{
			result = 6;
			return 0;
		}
		CITP* shieldITP = g_itpMgr.GetITP(shield->GetID());
		if (shieldITP == NULL || shieldITP->GetType() != TYPE_ARMOR)
		{
			result = 6;
			return 0;
		}
	}
	return 1;
}

// FOLDED: fn_15527
int SK_LG_REFLECTDAMAGE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		IVItEquipItem* shield = ((CPC*)ch)->m_pcitemInventoryMgr.GetEquipedItem(LOCATION_LARM);
		if (shield == NULL)
		{
			result = 6;
			return 0;
		}
		CITP* shieldITP = g_itpMgr.GetITP(shield->GetID());
		if (shieldITP == NULL || shieldITP->GetType() != TYPE_ARMOR)
		{
			result = 6;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x0066FE66
// FUNCTION: fn_15530
int SK_LG_PIETY::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (target == NULL)
		return 0;
	if (ch->GetType() == PC_TYPE)
	{
		if (((CPC*)ch)->GetItemCount(0x20b) < 2)
		{
			result = 13;
			return 0;
		}
		if (ch != target)
		{
			CPC* pc = (CPC*)ch;
			for (std::list<unsigned long>::iterator iter = pc->m_groupMember.begin(); iter != pc->m_groupMember.end(); ++iter)
			{
				if (*iter == target->GetAccountID())
					return 1;
			}
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x0066FD56
// FUNCTION: fn_15528
int SK_LG_HESPERUSLIT::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		int banding = ch->GetEffective(EFST_INSPIRATION, 0);
		if (!banding && !ch->GetEffective(EFST_BANDING, 0))
			return 0;
		if (!((CPC*)ch)->IsRightWeaponItemClass(4, 5, 24))
		{
			result = 6;
			return 0;
		}
		if (!banding && RoyalGuardBanding::GetPlayerCount((CPC*)ch) < 3)
		{
			result = 77;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x0066F0A9
// FUNCTION: fn_15501
int SK_LG_INSPIRATION::GetDelayTime(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DelayTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (DelayTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066F6F5
// FUNCTION: fn_15514
int SK_LG_INSPIRATION::GetReduceHPValue(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* ReduceHPValueTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ReduceHPValueTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066F869
// FUNCTION: fn_15517
int SK_LG_INSPIRATION::GetReduceSPValue(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* ReduceSPValueTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ReduceSPValueTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_LG_INSPIRATION::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// the base build's ICF kept this copy of CSkillTypeInfo_ThirdJob_Ground::OnMsg in this unit
// FOLDED: fn_03159
int SK_SR_RIDEINLIGHTNING::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// the base build folds these into the Royal Guard unit: one shared body for the ground skills

// FOLDED: fn_03159
int SK_GC_POISONSMOKE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03159
int SK_GN_CRAZYWEED::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03159
int SK_GN_CRAZYWEED_ATK::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03159
int SK_GN_DEMONIC_FIRE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03159
int SK_GN_FIRE_EXPANSION::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03159
int SK_GN_HELLS_PLANT::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03159
int SK_GN_THORNS_TRAP::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03159
int SK_LG_OVERBRAND::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03159
int SK_NC_COLDSLOWER::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03159
int SK_NC_MAGICDECOY::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03159
int SK_NC_SILVERSNIPER::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03159
int SK_RA_CLUSTERBOMB::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03159
int SK_RA_COBALTTRAP::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03159
int SK_RA_ELECTRICSHOCKER::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03159
int SK_RA_FIRINGTRAP::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03159
int SK_RA_ICEBOUNDTRAP::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03159
int SK_RA_MAGENTATRAP::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03159
int SK_RA_MAIZETRAP::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03159
int SK_RA_VERDURETRAP::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03159
int SK_RK_WINDCUTTER::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03159
int SK_SO_ARRULLO::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03159
int SK_SO_CLOUD_KILL::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03159
int SK_SO_DIAMONDDUST::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03159
int SK_SO_EARTHGRAVE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03159
int SK_SO_EARTH_INSIGNIA::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03159
int SK_SO_FIRE_INSIGNIA::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03159
int SK_SO_PSYCHIC_WAVE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03159
int SK_SO_VACUUM_EXTREME::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03159
int SK_SO_WARMER::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03159
int SK_SO_WATER_INSIGNIA::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03159
int SK_SO_WIND_INSIGNIA::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost,
	int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// and one for the skills cast on a target

// FOLDED: fn_03157
int SK_AB_ANCILLA::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_AB_CANTO::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_AB_CHEAL::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_AB_CLEARANCE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_AB_CLEMENTIA::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_AB_DUPLELIGHT::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_AB_EXPIATIO::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_AB_LAUDAAGNUS::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_AB_LAUDARAMUS::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_AB_ORATIO::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_AB_PRAEFATIO::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_AB_RENOVATIO::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_AB_SECRAMENT::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_AB_SILENTIUM::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_EL_FIRE_MANTLE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_GC_COUNTERSLASH::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_GC_CREATENEWPOISON::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_GC_PHANTOMMENACE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_GN_CARTBOOST::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_GN_CART_TORNADO::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_GN_CHANGEMATERIAL::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_GN_MAKEBOMB::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_GN_MANDRAGORA::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_GN_MIX_COOKING::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_GN_SLINGITEM::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_GN_S_PHARMACY::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_GN_WALLOFTHORN::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_KG_KAGEMUSYA::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_MI_ECHOSONG::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_MI_HARMONIZE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_MI_RUSH_WINDMILL::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_NC_ACCELERATION::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_NC_AXETORNADO::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_NC_B_SIDESLIDE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_NC_DISJOINT::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_NC_EMERGENCYCOOL::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_NC_F_SIDESLIDE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_NC_HOVERING::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_NC_INFRAREDSCAN::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_NC_MAGNETICFIELD::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_NC_NEUTRALBARRIER::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_NC_REPAIR::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_NC_SELFDESTRUCTION::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_NC_SHAPESHIFT::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_NC_STEALTHFIELD::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_OB_OBOROGENSOU::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_OB_ZANGETSU::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_RA_CAMOUFLAGE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_RA_FEARBREEZE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_RA_SENSITIVEKEEN::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_RA_WUGMASTERY::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_RA_WUGRIDER::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_RK_CRUSHSTRIKE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_SC_AUTOSHADOWSPELL::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_SC_BODYPAINT::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_SC_DEADLYINFECT::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_SC_ENERVATION::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_SC_FEINTBOMB::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_SC_GROOMY::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_SC_IGNORANCE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_SC_INVISIBILITY::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_SC_LAZINESS::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_SC_SHADOWFORM::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_SC_UNLUCKY::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_SC_WEAKNESS::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_SO_ELECTRICWALK::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_SO_EL_ACTION::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_SO_EL_ANALYSIS::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_SO_EL_CONTROL::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_SO_EL_CURE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_SO_FIREWALK::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_SO_SPELLFIST::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_SO_STRIKING::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_SO_SUMMON_AGNI::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_SO_SUMMON_AQUA::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_SO_SUMMON_TERA::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_SO_SUMMON_VENTUS::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_WA_MOONLIT_SERENADE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_WA_SWING_DANCE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_WA_SYMPHONY_OF_LOVER::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_WM_BEYOND_OF_WARCRY::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_WM_DANCE_WITH_WUG::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_WM_DEADHILLHERE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_WM_LERADS_DEW::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_WM_LULLABY_DEEPSLEEP::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_WM_MELODYOFSINK::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_WM_RANDOMIZESPELL::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_WM_SATURDAY_NIGHT_FEVER::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_WM_SIRCLEOFNATURE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_WM_SONG_OF_MANA::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_WM_UNLIMITED_HUMMING_VOICE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03157
int SK_WM_VOICEOFSIREN::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15527
int SK_LG_SHIELDPRESS::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		IVItEquipItem* shield = ((CPC*)ch)->m_pcitemInventoryMgr.GetEquipedItem(LOCATION_LARM);
		if (shield == NULL)
		{
			result = 6;
			return 0;
		}
		CITP* shieldITP = g_itpMgr.GetITP(shield->GetID());
		if (shieldITP == NULL || shieldITP->GetType() != TYPE_ARMOR)
		{
			result = 6;
			return 0;
		}
	}
	return 1;
}

// FOLDED: fn_15527
int SK_LG_SHIELDSPELL::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		IVItEquipItem* shield = ((CPC*)ch)->m_pcitemInventoryMgr.GetEquipedItem(LOCATION_LARM);
		if (shield == NULL)
		{
			result = 6;
			return 0;
		}
		CITP* shieldITP = g_itpMgr.GetITP(shield->GetID());
		if (shieldITP == NULL || shieldITP->GetType() != TYPE_ARMOR)
		{
			result = 6;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x0066FCC5
// FUNCTION: fn_15526
int SK_LG_BANISHINGPOINT::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE && !((CPC*)ch)->IsRightWeaponItemClass(4, 5, 24))
	{
		result = 6;
		return 0;
	}
	return 1;
}

// FOLDED: fn_15526
int SK_LG_CANNONSPEAR::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE && !((CPC*)ch)->IsRightWeaponItemClass(4, 5, 24))
	{
		result = 6;
		return 0;
	}
	return 1;
}

// FOLDED: fn_15526
int SK_LG_OVERBRAND::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE && !((CPC*)ch)->IsRightWeaponItemClass(4, 5, 24))
	{
		result = 6;
		return 0;
	}
	return 1;
}

// FOLDED: fn_15526
int SK_LG_PINPOINTATTACK::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE && !((CPC*)ch)->IsRightWeaponItemClass(4, 5, 24))
	{
		result = 6;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0066FDDB
// FUNCTION: fn_15529
int SK_LG_INSPIRATION::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != PC_TYPE)
		return 0;
	int clevel = 0, job = 0;
	ch->GetParameterValue(VAR_CLEVEL, clevel);
	ch->GetParameterValue(VAR_JOB, job);
	const PARAMVALUE exp = ch->GetParameterValue64(VAR_EXP);  // 0x66fe1b
	if (exp < (PARAMVALUE)(g_expParameter.GetNextExp(clevel, job) / 100.0))
	{
		result = 29;
		return 0;
	}
	return 1;
}
