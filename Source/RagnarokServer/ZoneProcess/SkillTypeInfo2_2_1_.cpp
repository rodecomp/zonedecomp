// The 2-2 job skills' type information (SkillTypeInfo2_2(1).obj): Init and OnMsg of 279 skill classes. Generated from the
// base build's code; the per-skill values are the skills' own.
#include "SkillTypeInfo.h"
#include "SkillID.h"
#include "CharacterMgr.h"
#include "Character.h"
#include "MSG_TYPE.h"
#include "ZoneEnums.h"
#include "Skills/SK_ALL_TIMEIN.h"
#include "Skills/SK_AM_BERSERKPITCHER.h"
#include "Skills/SK_AM_BIOETHICS.h"
#include "Skills/SK_AM_TWILIGHT1.h"
#include "Skills/SK_AM_TWILIGHT2.h"
#include "Skills/SK_AM_TWILIGHT3.h"
#include "Skills/SK_AM_TWILIGHT4.h"
#include "Skills/SK_BS_ADRENALINE2.h"
#include "Skills/SK_CH_CHAINCRUSH.h"
#include "Skills/SK_CH_PALMSTRIKE.h"
#include "Skills/SK_CH_SOULCOLLECT.h"
#include "Skills/SK_CH_TIGERFIST.h"
#include "Skills/SK_CR_AUTOGUARD.h"
#include "Skills/SK_CR_DEFENDER.h"
#include "Skills/SK_CR_DEVOTION.h"
#include "Skills/SK_CR_GRANDCROSS.h"
#include "Skills/SK_CR_HOLYCROSS.h"
#include "Skills/SK_CR_PROVIDENCE.h"
#include "Skills/SK_CR_REFLECTSHIELD.h"
#include "Skills/SK_CR_SHIELDBOOMERANG.h"
#include "Skills/SK_CR_SHIELDCHARGE.h"
#include "Skills/SK_CR_SHRINK.h"
#include "Skills/SK_CR_SPEARQUICKEN.h"
#include "Skills/SK_CR_TRUST.h"
#include "Skills/SK_DA_ACCESSORYMIX.h"
#include "Skills/SK_DA_BLACK.h"
#include "Skills/SK_DA_CARTSWING.h"
#include "Skills/SK_DA_CLOUD.h"
#include "Skills/SK_DA_CONTRACT.h"
#include "Skills/SK_DA_COPY.h"
#include "Skills/SK_DA_CRUSH.h"
#include "Skills/SK_DA_CRYSTAL.h"
#include "Skills/SK_DA_DARKPOWER.h"
#include "Skills/SK_DA_DREAM.h"
#include "Skills/SK_DA_EARPLUG.h"
#include "Skills/SK_DA_EDARKNESS.h"
#include "Skills/SK_DA_EGUARDIAN.h"
#include "Skills/SK_DA_ENERGY.h"
#include "Skills/SK_DA_EXP.h"
#include "Skills/SK_DA_EXPLOSION.h"
#include "Skills/SK_DA_FIRSTSLOT.h"
#include "Skills/SK_DA_HEADDEF.h"
#include "Skills/SK_DA_ILLUSION.h"
#include "Skills/SK_DA_ITEMREBUILD.h"
#include "Skills/SK_DA_JOBCHANGE.h"
#include "Skills/SK_DA_MAGICCART.h"
#include "Skills/SK_DA_NUETRALIZE.h"
#include "Skills/SK_DA_REBUILD.h"
#include "Skills/SK_DA_REVENGE.h"
#include "Skills/SK_DA_REWARD.h"
#include "Skills/SK_DA_RUNNER.h"
#include "Skills/SK_DA_SPACE.h"
#include "Skills/SK_DA_TIMEOUT.h"
#include "Skills/SK_DA_TRANSFER.h"
#include "Skills/SK_DA_TRANSFORM.h"
#include "Skills/SK_DA_WALL.h"
#include "Skills/SK_DA_ZENYRANK.h"
#include "Skills/SK_DE_ACCEL.h"
#include "Skills/SK_DE_AURA.h"
#include "Skills/SK_DE_BERSERKAIZER.h"
#include "Skills/SK_DE_BLOCKDOUBLE.h"
#include "Skills/SK_DE_BLOCKFAR.h"
#include "Skills/SK_DE_BLOCKMELEE.h"
#include "Skills/SK_DE_CHANGEATTACK.h"
#include "Skills/SK_DE_COIL.h"
#include "Skills/SK_DE_DANGERATTACK.h"
#include "Skills/SK_DE_ENERGY.h"
#include "Skills/SK_DE_FREEZER.h"
#include "Skills/SK_DE_FRONTATTACK.h"
#include "Skills/SK_DE_GAUGE.h"
#include "Skills/SK_DE_GKILL.h"
#include "Skills/SK_DE_GPAIN.h"
#include "Skills/SK_DE_GSKILL.h"
#include "Skills/SK_DE_GTIME.h"
#include "Skills/SK_DE_INSTANT.h"
#include "Skills/SK_DE_NIGHTMARE.h"
#include "Skills/SK_DE_PASSIVE.h"
#include "Skills/SK_DE_PATTACK.h"
#include "Skills/SK_DE_PCRITICAL.h"
#include "Skills/SK_DE_PDEFENSE.h"
#include "Skills/SK_DE_PHP.h"
#include "Skills/SK_DE_POISON.h"
#include "Skills/SK_DE_PSP.h"
#include "Skills/SK_DE_PSPEED.h"
#include "Skills/SK_DE_PTRIPLE.h"
#include "Skills/SK_DE_PUNISH.h"
#include "Skills/SK_DE_RANKEDGRADIUS.h"
#include "Skills/SK_DE_RANKEDKNIFE.h"
#include "Skills/SK_DE_RANKING.h"
#include "Skills/SK_DE_REBIRTH.h"
#include "Skills/SK_DE_RESET.h"
#include "Skills/SK_DE_SLASH.h"
#include "Skills/SK_DE_TWINATTACK.h"
#include "Skills/SK_DE_WARNING.h"
#include "Skills/SK_DE_WATERATTACK.h"
#include "Skills/SK_DE_WAVE.h"
#include "Skills/SK_DE_WINDATTACK.h"
#include "Skills/SK_HP_ASSUMPTIO.h"
#include "Skills/SK_HP_BASILICA.h"
#include "Skills/SK_HP_MANARECHARGE.h"
#include "Skills/SK_HP_MEDITATIO.h"
#include "Skills/SK_HW_GANBANTEIN.h"
#include "Skills/SK_HW_GRAVITATION.h"
#include "Skills/SK_HW_MAGICCRASHER.h"
#include "Skills/SK_HW_MAGICPOWER.h"
#include "Skills/SK_HW_NAPALMVULCAN.h"
#include "Skills/SK_HW_SOULDRAIN.h"
#include "Skills/SK_KN_ONEHAND.h"
#include "Skills/SK_LK_AURABLADE.h"
#include "Skills/SK_LK_BERSERK.h"
#include "Skills/SK_LK_CONCENTRATION.h"
#include "Skills/SK_LK_FURY.h"
#include "Skills/SK_LK_HEADCRUSH.h"
#include "Skills/SK_LK_JOINTBEAT.h"
#include "Skills/SK_LK_PARRYING.h"
#include "Skills/SK_LK_SPIRALPIERCE.h"
#include "Skills/SK_LK_TENSIONRELAX.h"
#include "Skills/SK_MB_BODYALTER.h"
#include "Skills/SK_MB_BODYSTUDY.h"
#include "Skills/SK_MB_B_DRIFT.h"
#include "Skills/SK_MB_B_EQUIP.h"
#include "Skills/SK_MB_B_EXCLUDE.h"
#include "Skills/SK_MB_B_GAIN.h"
#include "Skills/SK_MB_B_GATHERING.h"
#include "Skills/SK_MB_B_WALLRUSH.h"
#include "Skills/SK_MB_B_WALLSHIFT.h"
#include "Skills/SK_MB_CARDPITCHER.h"
#include "Skills/SK_MB_FIGHTING.h"
#include "Skills/SK_MB_MENTAL.h"
#include "Skills/SK_MB_MISSION.h"
#include "Skills/SK_MB_MUNAKBALL.h"
#include "Skills/SK_MB_MUNAKKNOWLEDGE.h"
#include "Skills/SK_MB_M_GAIN.h"
#include "Skills/SK_MB_M_GATHERING.h"
#include "Skills/SK_MB_M_REINCARNATION.h"
#include "Skills/SK_MB_M_TELEPORT.h"
#include "Skills/SK_MB_M_WALLCRASH.h"
#include "Skills/SK_MB_M_WALLRUSH.h"
#include "Skills/SK_MB_NEUTRAL.h"
#include "Skills/SK_MB_PETMEMORY.h"
#include "Skills/SK_MB_PETPITCHER.h"
#include "Skills/SK_MB_SCROLL.h"
#include "Skills/SK_MB_TAIMING_PUTI.h"
#include "Skills/SK_MB_WHITEPOTION.h"
#include "Skills/SK_MO_ABSORBSPIRITS.h"
#include "Skills/SK_MO_BALKYOUNG.h"
#include "Skills/SK_MO_BLADESTOP.h"
#include "Skills/SK_MO_BODYRELOCATION.h"
#include "Skills/SK_MO_CALLSPIRITS.h"
#include "Skills/SK_MO_CHAINCOMBO.h"
#include "Skills/SK_MO_COMBOFINISH.h"
#include "Skills/SK_MO_DODGE.h"
#include "Skills/SK_MO_EXPLOSIONSPIRITS.h"
#include "Skills/SK_MO_EXTREMITYFIST.h"
#include "Skills/SK_MO_FINGEROFFENSIVE.h"
#include "Skills/SK_MO_INVESTIGATE.h"
#include "Skills/SK_MO_IRONHAND.h"
#include "Skills/SK_MO_KITRANSLATION.h"
#include "Skills/SK_MO_SPIRITSRECOVERY.h"
#include "Skills/SK_MO_STEELBODY.h"
#include "Skills/SK_MO_TRIPLEATTACK.h"
#include "Skills/SK_PA_GOSPEL.h"
#include "Skills/SK_PA_PRESSURE.h"
#include "Skills/SK_PA_SACRIFICE.h"
#include "Skills/SK_PA_SHIELDCHAIN.h"
#include "Skills/SK_PF_DOUBLECASTING.h"
#include "Skills/SK_PF_FOGWALL.h"
#include "Skills/SK_PF_HPCONVERSION.h"
#include "Skills/SK_PF_MEMORIZE.h"
#include "Skills/SK_PF_MINDBREAKER.h"
#include "Skills/SK_PF_SOULBURN.h"
#include "Skills/SK_PF_SOULCHANGE.h"
#include "Skills/SK_PF_SPIDERWEB.h"
#include "Skills/SK_SA_ABRACADABRA.h"
#include "Skills/SK_SA_ADVANCEDBOOK.h"
#include "Skills/SK_SA_AUTOSPELL.h"
#include "Skills/SK_SA_CASTCANCEL.h"
#include "Skills/SK_SA_CLASSCHANGE.h"
#include "Skills/SK_SA_COMA.h"
#include "Skills/SK_SA_CREATECON.h"
#include "Skills/SK_SA_DEATH.h"
#include "Skills/SK_SA_DELUGE.h"
#include "Skills/SK_SA_DISPELL.h"
#include "Skills/SK_SA_DRAGONOLOGY.h"
#include "Skills/SK_SA_ELEMENTFIRE.h"
#include "Skills/SK_SA_ELEMENTGROUND.h"
#include "Skills/SK_SA_ELEMENTWATER.h"
#include "Skills/SK_SA_ELEMENTWIND.h"
#include "Skills/SK_SA_FLAMELAUNCHER.h"
#include "Skills/SK_SA_FORTUNE.h"
#include "Skills/SK_SA_FREECAST.h"
#include "Skills/SK_SA_FROSTWEAPON.h"
#include "Skills/SK_SA_FULLRECOVERY.h"
#include "Skills/SK_SA_GRAVITY.h"
#include "Skills/SK_SA_INSTANTDEATH.h"
#include "Skills/SK_SA_LANDPROTECTOR.h"
#include "Skills/SK_SA_LEVELUP.h"
#include "Skills/SK_SA_LIGHTNINGLOADER.h"
#include "Skills/SK_SA_MAGICROD.h"
#include "Skills/SK_SA_MONOCELL.h"
#include "Skills/SK_SA_QUESTION.h"
#include "Skills/SK_SA_REVERSEORCISH.h"
#include "Skills/SK_SA_SEISMICWEAPON.h"
#include "Skills/SK_SA_SPELLBREAKER.h"
#include "Skills/SK_SA_SUMMONMONSTER.h"
#include "Skills/SK_SA_TAMINGMONSTER.h"
#include "Skills/SK_SA_VIOLENTGALE.h"
#include "Skills/SK_SA_VOLCANO.h"
#include "Skills/SK_SG_DEVIL.h"
#include "Skills/SK_SG_FEEL.h"
#include "Skills/SK_SG_FRIEND.h"
#include "Skills/SK_SG_FUSION.h"
#include "Skills/SK_SG_HATE.h"
#include "Skills/SK_SG_KNOWLEDGE.h"
#include "Skills/SK_SG_MOON_ANGER.h"
#include "Skills/SK_SG_MOON_BLESS.h"
#include "Skills/SK_SG_MOON_COMFORT.h"
#include "Skills/SK_SG_MOON_WARM.h"
#include "Skills/SK_SG_STAR_ANGER.h"
#include "Skills/SK_SG_STAR_BLESS.h"
#include "Skills/SK_SG_STAR_COMFORT.h"
#include "Skills/SK_SG_STAR_WARM.h"
#include "Skills/SK_SG_SUN_ANGER.h"
#include "Skills/SK_SG_SUN_BLESS.h"
#include "Skills/SK_SG_SUN_COMFORT.h"
#include "Skills/SK_SG_SUN_WARM.h"
#include "Skills/SK_SL_ALCHEMIST.h"
#include "Skills/SK_SL_ASSASIN.h"
#include "Skills/SK_SL_BARDDANCER.h"
#include "Skills/SK_SL_BLACKSMITH.h"
#include "Skills/SK_SL_COLLECTOR.h"
#include "Skills/SK_SL_CRUSADER.h"
#include "Skills/SK_SL_DEATHKNIGHT.h"
#include "Skills/SK_SL_GUNNER.h"
#include "Skills/SK_SL_HIGH.h"
#include "Skills/SK_SL_HUNTER.h"
#include "Skills/SK_SL_KAAHI.h"
#include "Skills/SK_SL_KAINA.h"
#include "Skills/SK_SL_KAITE.h"
#include "Skills/SK_SL_KAIZEL.h"
#include "Skills/SK_SL_KAUPE.h"
#include "Skills/SK_SL_KNIGHT.h"
#include "Skills/SK_SL_MONK.h"
#include "Skills/SK_SL_NINJA.h"
#include "Skills/SK_SL_PRIEST.h"
#include "Skills/SK_SL_ROGUE.h"
#include "Skills/SK_SL_SAGE.h"
#include "Skills/SK_SL_SKA.h"
#include "Skills/SK_SL_SKE.h"
#include "Skills/SK_SL_SMA.h"
#include "Skills/SK_SL_SOULLINKER.h"
#include "Skills/SK_SL_STAR.h"
#include "Skills/SK_SL_STIN.h"
#include "Skills/SK_SL_STUN.h"
#include "Skills/SK_SL_SUPERNOVICE.h"
#include "Skills/SK_SL_SWOO.h"
#include "Skills/SK_SL_WIZARD.h"
#include "Skills/SK_TK_COUNTER.h"
#include "Skills/SK_TK_DODGE.h"
#include "Skills/SK_TK_DOWNKICK.h"
#include "Skills/SK_TK_HIGHJUMP.h"
#include "Skills/SK_TK_HPTIME.h"
#include "Skills/SK_TK_MISSION.h"
#include "Skills/SK_TK_POWER.h"
#include "Skills/SK_TK_READYCOUNTER.h"
#include "Skills/SK_TK_READYDOWN.h"
#include "Skills/SK_TK_READYSTORM.h"
#include "Skills/SK_TK_READYTURN.h"
#include "Skills/SK_TK_RUN.h"
#include "Skills/SK_TK_SEVENWIND.h"
#include "Skills/SK_TK_SPTIME.h"
#include "Skills/SK_TK_STORMKICK.h"
#include "Skills/SK_TK_TURNKICK.h"
#include "Skills/SK_WE_BABY.h"
#include "Skills/SK_WE_CALLBABY.h"
#include "Skills/SK_WE_CALLPARENT.h"
#include "Skills/SK_WE_CALLPARTNER.h"
#include "Skills/SK_WE_FEMALE.h"
#include "Skills/SK_WE_MALE.h"

// the Sages' elemental attack bonus per level (linker/CIL.obj, the base build's values)
int plusPercent[5] = { 10, 14, 17, 19, 20 };

#include "AegisChanges.h"
#include "GameNames.h"

// OFFSET: 0x00659A8D
// FUNCTION: fn_14599
void SK_CR_TRUST::Init()
{
	m_SKID = SKID_CR_TRUST;
	this->SetType(0);
}

// OFFSET: 0x0065C3CD
// FUNCTION: fn_14871
int SK_CR_TRUST::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 200;
		data.data2 = skLevel * 5;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659917
// FUNCTION: fn_14588
void SK_CR_AUTOGUARD::Init()
{
	m_SKID = SKID_CR_AUTOGUARD;
	this->SetType(4);
}

// OFFSET: 0x0065BD08
// FUNCTION: fn_14860
int SK_CR_AUTOGUARD::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	static short guardPercent[10] = { 5, 10, 14, 18, 21, 24, 26, 28, 29, 30 };
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = guardPercent[skLevel - 1];
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GET_POSTDELAY:
		if (skLevel == 10)
			return 100;
		else if (skLevel >= 6)
			return 200;
		else
			return 300;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659A2B
// FUNCTION: fn_14596
void SK_CR_SHIELDCHARGE::Init()
{
	m_SKID = SKID_CR_SHIELDCHARGE;
	this->SetType(1);
	m_attackRange = 3;
	m_pattern = 1;
}

// OFFSET: 0x0065C1EA
// FUNCTION: fn_14868
int SK_CR_SHIELDCHARGE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 5) * 20;
		data.data2 = (skLevel + 3) * 50;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659A09
// FUNCTION: fn_14595
void SK_CR_SHIELDBOOMERANG::Init()
{
	m_SKID = SKID_CR_SHIELDBOOMERANG;
	this->SetType(1);
	m_pattern = 1;
}

// OFFSET: 0x0065C158
// FUNCTION: fn_14867
int SK_CR_SHIELDBOOMERANG::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 0;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x006599F5
// FUNCTION: fn_14594
void SK_CR_REFLECTSHIELD::Init()
{
	m_SKID = SKID_CR_REFLECTSHIELD;
	this->SetType(4);
}

// OFFSET: 0x0065C0BE
// FUNCTION: fn_14866
int SK_CR_REFLECTSHIELD::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel * 3) + 10;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065999E
// FUNCTION: fn_14592
void SK_CR_HOLYCROSS::Init()
{
	m_SKID = SKID_CR_HOLYCROSS;
	this->SetType(1);
	SetProperty(PROPERTY_SAINT);
	m_attackRange = 2;
	m_pattern = 1;
}

// OFFSET: 0x0065BF8F
// FUNCTION: fn_14864
int SK_CR_HOLYCROSS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel * 35) + 100;
		data.data2 = skLevel * 30;
		data.data3 = 2;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659953
// FUNCTION: fn_14591
void SK_CR_GRANDCROSS::Init()
{
	m_SKID = SKID_CR_GRANDCROSS;
	this->SetType(4);
	SetProperty(PROPERTY_SAINT);
	m_pattern = 2;
	m_dispel = 1;
	m_attackRange = 9;
	AddFlag(0x100);
}

// OFFSET: 0x0065BEF8
// FUNCTION: fn_14863
int SK_CR_GRANDCROSS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = 0;
		data.data2 = 0;
		data.data3 = 3;
		data.data4 = 900;
		data.data5 = par3;
		data.data6 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065993F
// FUNCTION: fn_14590
void SK_CR_DEVOTION::Init()
{
	m_SKID = SKID_CR_DEVOTION;
	this->SetType(16);
}

// OFFSET: 0x0065BE5D
// FUNCTION: fn_14862
int SK_CR_DEVOTION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel + 6;
		data.data2 = (skLevel + 1) * 15000;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x006599D3
// FUNCTION: fn_14593
void SK_CR_PROVIDENCE::Init()
{
	m_SKID = SKID_CR_PROVIDENCE;
	this->SetType(16);
	m_attackRange = 9;
}

// OFFSET: 0x0065C027
// FUNCTION: fn_14865
int SK_CR_PROVIDENCE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 5;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065992B
// FUNCTION: fn_14589
void SK_CR_DEFENDER::Init()
{
	m_SKID = SKID_CR_DEFENDER;
	this->SetType(4);
}

// OFFSET: 0x0065BDC3
// FUNCTION: fn_14861
int SK_CR_DEFENDER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel * 10) + 5;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659A79
// FUNCTION: fn_14598
void SK_CR_SPEARQUICKEN::Init()
{
	m_SKID = SKID_CR_SPEARQUICKEN;
	this->SetType(4);
}

// OFFSET: 0x0065C333
// FUNCTION: fn_14870
int SK_CR_SPEARQUICKEN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 7;
		data.data2 = skLevel * 30000;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659A57
// FUNCTION: fn_14597
void SK_CR_SHRINK::Init()
{
	m_SKID = SKID_CR_SHRINK;
	this->SetType(4);
	m_isEventSkill = 1;
}

// OFFSET: 0x0065C285
// FUNCTION: fn_14869
int SK_CR_SHRINK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_GET_SKILLLEVEL, SKID_CR_AUTOGUARD, 0, 0, MSGpar::CVar()) * 5;
		data.data2 = 0;
		data.data3 = 300000;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A9A8
// FUNCTION: fn_14730
void SK_MO_IRONHAND::Init()
{
	m_SKID = SKID_MO_IRONHAND;
	this->SetType(0);
}

// FOLDED: fn_14402
int SK_MO_IRONHAND::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GET_PLUSATTPOWER:
		return skLevel * 3;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A9E8
// FUNCTION: fn_14732
void SK_MO_SPIRITSRECOVERY::Init()
{
	m_SKID = SKID_MO_SPIRITSRECOVERY;
	this->SetType(0);
}

// OFFSET: 0x0065EB82
// FUNCTION: fn_14937
int SK_MO_SPIRITSRECOVERY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GET_PLUSHEALVELOCITY:
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_HP_PLUS, 0, 10000, 0, MSGpar::CVar());
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SP_PLUS, 0, 10000, 0, MSGpar::CVar());
		break;
	case SM_LEVEL_UP:
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_HP_PLUS, receiver, 10000, 0, MSGpar::CVar());
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SP_PLUS, 0, 10000, 0, MSGpar::CVar());
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A890
// FUNCTION: fn_14723
void SK_MO_CALLSPIRITS::Init()
{
	m_SKID = SKID_MO_CALLSPIRITS;
	this->SetType(4);
	m_dispel = 1;
}

// OFFSET: 0x0065E689
// FUNCTION: fn_14929
int SK_MO_CALLSPIRITS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A81D
// FUNCTION: fn_14720
void SK_MO_ABSORBSPIRITS::Init()
{
	m_SKID = SKID_MO_ABSORBSPIRITS;
	this->SetType(16);
	m_attackRange = 9;
}

// OFFSET: 0x0065E4CA
// FUNCTION: fn_14926
int SK_MO_ABSORBSPIRITS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 1;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AA1E
// FUNCTION: fn_14734
void SK_MO_TRIPLEATTACK::Init()
{
	m_SKID = SKID_MO_TRIPLEATTACK;
	this->SetType(0);
	m_pattern = 1;
}

// OFFSET: 0x0065EC93
// FUNCTION: fn_14939
int SK_MO_TRIPLEATTACK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
		if (targetID != 0)
		{
			MSG_TYPE4_FIVEDWORD data;
			data.data1 = (skLevel + 5) * 20;
			data.data2 = 2;
			data.data3 = 3;
			data.data4 = par3;
			data.data5 = skLevel;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		}
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A8B2
// FUNCTION: fn_14724
void SK_MO_CHAINCOMBO::Init()
{
	m_SKID = SKID_MO_CHAINCOMBO;
	this->SetType(4);
	m_attackRange = 2;
	m_pattern = 1;
}

// OFFSET: 0x0065E721
// FUNCTION: fn_14930
int SK_MO_CHAINCOMBO::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 5) * 50;
		data.data2 = 3;
		data.data3 = 4;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A8DE
// FUNCTION: fn_14725
void SK_MO_COMBOFINISH::Init()
{
	m_SKID = SKID_MO_COMBOFINISH;
	this->SetType(4);
	m_attackRange = 2;
	m_pattern = 1;
}

// OFFSET: 0x0065E7BC
// FUNCTION: fn_14931
int SK_MO_COMBOFINISH::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = sender->GetParameterValue64(VAR_STR) * 5 + (skLevel + 3) * 150;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A86E
// FUNCTION: fn_14722
void SK_MO_BODYRELOCATION::Init()
{
	m_SKID = SKID_MO_BODYRELOCATION;
	this->SetType(2);
	m_attackRange = 18;
}

// OFFSET: 0x0065E5ED
// FUNCTION: fn_14928
int SK_MO_BODYRELOCATION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 0;
		data.data4 = 0;
		data.data5 = targetID;
		data.data6 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE22_1, receiver, targetID, (int)&data, par4);  // the direction
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A90A
// FUNCTION: fn_14726
void SK_MO_DODGE::Init()
{
	m_SKID = SKID_MO_DODGE;
	this->SetType(0);
}

// OFFSET: 0x0065E87F
// FUNCTION: fn_14932
int SK_MO_DODGE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
		sender->UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
		break;
	case SM_GETINFO_SKILL:
	{
		int avoidance[11] = { 0, 1, 3, 4, 6, 7, 9, 10, 12, 13, 15 };
		return avoidance[skLevel];
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A96A
// FUNCTION: fn_14729
void SK_MO_INVESTIGATE::Init()
{
	m_attackRange = 2;
	m_SKID = SKID_MO_INVESTIGATE;
	this->SetType(1);
	m_pattern = 1;
	m_dispel = 1;
	AddFlag(0x100);
}

// OFFSET: 0x0065EA51
// FUNCTION: fn_14935
int SK_MO_INVESTIGATE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659721
// FUNCTION: fn_14575
short SK_MO_INVESTIGATE::GetSPCost(short level)
{
	int spCost[6] = { 0, 10, 14, 17, 19, 20 };
	if (level > 5)
		return 0;
	return spCost[level];
}


// OFFSET: 0x0065A9FC
// FUNCTION: fn_14733
void SK_MO_STEELBODY::Init()
{
	m_SKID = SKID_MO_STEELBODY;
	this->SetType(4);
	m_dispel = 1;
}

// OFFSET: 0x0065EBF9
// FUNCTION: fn_14938
int SK_MO_STEELBODY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 30000;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}


// OFFSET: 0x0065A91E
// FUNCTION: fn_14727
void SK_MO_EXPLOSIONSPIRITS::Init()
{
	m_SKID = SKID_MO_EXPLOSIONSPIRITS;
	this->SetType(4);
}

// OFFSET: 0x0065E90F
// FUNCTION: fn_14933
int SK_MO_EXPLOSIONSPIRITS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 3) * 25;
		data.data2 = 180000;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A932
// FUNCTION: fn_14728
void SK_MO_EXTREMITYFIST::Init()
{
	m_SKID = SKID_MO_EXTREMITYFIST;
	this->SetType(1);
	m_attackRange = 2;
	m_pattern = 1;
	AddFlag(0x100);
}

// OFFSET: 0x0065E9AA
// FUNCTION: fn_14934
int SK_MO_EXTREMITYFIST::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel * 150) + 250;
		data.data2 = (7 - skLevel) * 500;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A9BC
// FUNCTION: fn_14731
void SK_MO_KITRANSLATION::Init()
{
	m_SKID = SKID_MO_KITRANSLATION;
	this->SetType(16);
	m_isEventSkill = 1;
	m_attackRange = 9;
}

// OFFSET: 0x0065EAE8
// FUNCTION: fn_14936
int SK_MO_KITRANSLATION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel * 25) - 25;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A83F
// FUNCTION: fn_14721
void SK_MO_BALKYOUNG::Init()
{
	m_SKID = SKID_MO_BALKYOUNG;
	this->SetType(1);
	m_pattern = 1;
	m_isEventSkill = 1;
	m_attackRange = 1;
}

// OFFSET: 0x0065E559
// FUNCTION: fn_14927
int SK_MO_BALKYOUNG::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 300;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AC14
// FUNCTION: fn_14748
void SK_SA_ADVANCEDBOOK::Init()
{
	m_SKID = SKID_SA_ADVANCEDBOOK;
	this->SetType(0);
}

// OFFSET: 0x0065F43D
// FUNCTION: fn_14951
int SK_SA_ADVANCEDBOOK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GET_PLUSATTPOWER:
		return skLevel * 3;
	case SM_USE_SKILL:
		sender->UpdateParameterValue(VAR_ASPD, 0);
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AC3C
// FUNCTION: fn_14750
void SK_SA_CASTCANCEL::Init()
{
	m_SKID = SKID_SA_CASTCANCEL;
	this->SetType(4);
}

// OFFSET: 0x0065F542
// FUNCTION: fn_14953
int SK_SA_CASTCANCEL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 110 - (skLevel * 20);
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AF10
// FUNCTION: fn_14772
void SK_SA_MAGICROD::Init()
{
	m_SKID = SKID_SA_MAGICROD;
	this->SetType(4);
}

// OFFSET: 0x0065FCD4
// FUNCTION: fn_14966
int SK_SA_MAGICROD::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 20;
		data.data2 = (skLevel + 1) * 200;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AF99
// FUNCTION: fn_14777
void SK_SA_SPELLBREAKER::Init()
{
	m_SKID = SKID_SA_SPELLBREAKER;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14936
int SK_SA_SPELLBREAKER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel * 25) - 25;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AE33
// FUNCTION: fn_14764
void SK_SA_FREECAST::Init()
{
	m_SKID = SKID_SA_FREECAST;
	this->SetType(0);
}

// FOLDED: fn_14412
int SK_SA_FREECAST::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x0065AC28
// FUNCTION: fn_14749
void SK_SA_AUTOSPELL::Init()
{
	m_SKID = SKID_SA_AUTOSPELL;
	this->SetType(4);
}

// the spells to choose from, in the order the levels open them
// OFFSET: 0x00659604
// FUNCTION: fn_14573
std::vector<int> SK_SA_AUTOSPELL::GetAllSkills()
{
	std::vector<int> list;
	list.push_back(SKID_MG_FIREBOLT);
	list.push_back(SKID_MG_COLDBOLT);
	list.push_back(SKID_MG_LIGHTNINGBOLT);
	list.push_back(SKID_MG_SOULSTRIKE);
	list.push_back(SKID_MG_FIREBALL);
	list.push_back(SKID_MG_FROSTDIVER);
	list.push_back(0x5a);
	list.push_back(0x15);
	list.push_back(0x5b);
	return list;
}

// OFFSET: 0x0065976C
// FUNCTION: fn_14576
static __declspec(noinline) int GetSkillCount(int level)
{
	switch (level)
	{
	case 1:
	case 2:
	case 3:
		return 3;
	case 4:
	case 5:
	case 6:
		return 5;
	case 7:
	case 8:
	case 9:
		return 7;
	case 10:
		return 9;
	}
	return 0;
}

// OFFSET: 0x006596D7
// FUNCTION: fn_14574
std::vector<int> SK_SA_AUTOSPELL::GetSkillList(int level)
{
	std::vector<int> list = GetAllSkills();
	list.resize(GetSkillCount(level));
	return list;
}

// OFFSET: 0x0065B8F5
// FUNCTION: fn_14853
bool SK_SA_AUTOSPELL::IsListedSkill(int SKID)
{
	const std::vector<int> list = GetAllSkills();
	return std::find(list.begin(), list.end(), SKID) != list.end();
}

// OFFSET: 0x0065F47F
// FUNCTION: fn_14952
int SK_SA_AUTOSPELL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 2;
		data.data2 = (skLevel + 3) * 30000;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_AUTOSPELLLIST, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		return skLevel * 2;
	case SM_RESET_SKILL:  // 0x65f4c7
		sender->ResetEffective(EFST_AUTOSPELL, 0);
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065ADE6
// FUNCTION: fn_14762
void SK_SA_FLAMELAUNCHER::Init()
{
	m_SKID = SKID_SA_FLAMELAUNCHER;
	this->SetType(16);
	m_attackRange = 9;
	SetProperty(PROPERTY_FIRE);
}

// OFFSET: 0x0065FA59
// FUNCTION: fn_14962
int SK_SA_FLAMELAUNCHER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 7) * 10;
		data.data2 = 3;
		data.data3 = 6360;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AE47
// FUNCTION: fn_14765
void SK_SA_FROSTWEAPON::Init()
{
	m_SKID = SKID_SA_FROSTWEAPON;
	this->SetType(16);
	m_attackRange = 9;
	SetProperty(PROPERTY_WATER);
}

// OFFSET: 0x0065FAF4
// FUNCTION: fn_14963
int SK_SA_FROSTWEAPON::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 7) * 10;
		data.data2 = 1;
		data.data3 = 6361;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AEE5
// FUNCTION: fn_14771
void SK_SA_LIGHTNINGLOADER::Init()
{
	m_SKID = SKID_SA_LIGHTNINGLOADER;
	this->SetType(16);
	m_attackRange = 9;
	SetProperty(PROPERTY_WIND);
}

// OFFSET: 0x0065FC39
// FUNCTION: fn_14965
int SK_SA_LIGHTNINGLOADER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 7) * 10;
		data.data2 = 4;
		data.data3 = 6362;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AF6E
// FUNCTION: fn_14776
void SK_SA_SEISMICWEAPON::Init()
{
	m_SKID = SKID_SA_SEISMICWEAPON;
	this->SetType(16);
	m_attackRange = 9;
	SetProperty(PROPERTY_GROUND);
}

// OFFSET: 0x0065FD6F
// FUNCTION: fn_14967
int SK_SA_SEISMICWEAPON::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 7) * 10;
		data.data2 = 2;
		data.data3 = 6363;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AD22
// FUNCTION: fn_14757
void SK_SA_DRAGONOLOGY::Init()
{
	m_SKID = SKID_SA_DRAGONOLOGY;
	this->SetType(0);
}

// OFFSET: 0x0065F7DE
// FUNCTION: fn_14957
int SK_SA_DRAGONOLOGY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 4;
		data.data2 = skLevel * 4;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B01D
// FUNCTION: fn_14781
void SK_SA_VOLCANO::Init()
{
	m_SKID = SKID_SA_VOLCANO;
	this->SetType(2);
	SetProperty(PROPERTY_FIRE);
	m_attackRange = 2;
}

// OFFSET: 0x0065FEE0
// FUNCTION: fn_14969
int SK_SA_VOLCANO::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GET_PLUSATTPOWER:
		if (skLevel > 0 && skLevel <= sizeof(plusPercent) / sizeof(plusPercent[0]))
			return plusPercent[skLevel - 1];
		break;
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 1;
		data.data4 = skLevel * 60000;
		data.data5 = targetID;
		data.data6 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		return (skLevel + 1) * 5;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065ACCA
// FUNCTION: fn_14755
void SK_SA_DELUGE::Init()
{
	m_SKID = SKID_SA_DELUGE;
	this->SetType(2);
	SetProperty(PROPERTY_WATER);
	m_attackRange = 2;
}

// OFFSET: 0x0065F656
// FUNCTION: fn_14955
int SK_SA_DELUGE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GET_PLUSATTPOWER:
		if (skLevel > 0 && skLevel <= sizeof(plusPercent) / sizeof(plusPercent[0]))
			return plusPercent[skLevel - 1];
		break;
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 2;
		data.data4 = skLevel * 60000;
		data.data5 = targetID;
		data.data6 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		if (skLevel > 0 && skLevel <= sizeof(plusPercent) / sizeof(plusPercent[0]))
			return plusPercent[skLevel - 1] - 5;
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AFF1
// FUNCTION: fn_14780
void SK_SA_VIOLENTGALE::Init()
{
	m_SKID = SKID_SA_VIOLENTGALE;
	this->SetType(2);
	SetProperty(PROPERTY_WIND);
	m_attackRange = 2;
}

// OFFSET: 0x0065FE0A
// FUNCTION: fn_14968
int SK_SA_VIOLENTGALE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GET_PLUSATTPOWER:
		if (skLevel > 0 && skLevel <= sizeof(plusPercent) / sizeof(plusPercent[0]))
			return plusPercent[skLevel - 1];
		break;
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 4;
		data.data4 = skLevel * 60000;
		data.data5 = targetID;
		data.data6 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		return skLevel * 3;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AEAE
// FUNCTION: fn_14769
void SK_SA_LANDPROTECTOR::Init()
{
	m_SKID = SKID_SA_LANDPROTECTOR;
	this->SetType(2);
	m_attackRange = 2;
}

// OFFSET: 0x0065FB8F
// FUNCTION: fn_14964
int SK_SA_LANDPROTECTOR::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = skLevel * 5;
		data.data4 = (skLevel * 45000) + 75000;
		data.data5 = targetID;
		data.data6 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065ACF6
// FUNCTION: fn_14756
void SK_SA_DISPELL::Init()
{
	m_SKID = SKID_SA_DISPELL;
	this->SetType(1);
	m_attackRange = 9;
	m_pattern = 2;
}

// OFFSET: 0x0065F743
// FUNCTION: fn_14956
int SK_SA_DISPELL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 5) * 10;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AC00
// FUNCTION: fn_14747
void SK_SA_ABRACADABRA::Init()
{
	m_SKID = SKID_SA_ABRACADABRA;
	this->SetType(4);
}

// FOLDED: fn_14383
int SK_SA_ABRACADABRA::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AF24
// FUNCTION: fn_14773
void SK_SA_MONOCELL::Init()
{
	m_SKID = SKID_SA_MONOCELL;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14949
int SK_SA_MONOCELL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AC50
// FUNCTION: fn_14751
void SK_SA_CLASSCHANGE::Init()
{
	m_SKID = SKID_SA_CLASSCHANGE;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14949
int SK_SA_CLASSCHANGE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AF5A
// FUNCTION: fn_14775
void SK_SA_REVERSEORCISH::Init()
{
	m_SKID = SKID_SA_REVERSEORCISH;
	this->SetType(4);
}

// FOLDED: fn_14383
int SK_SA_REVERSEORCISH::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AFBB
// FUNCTION: fn_14778
void SK_SA_SUMMONMONSTER::Init()
{
	m_SKID = SKID_SA_SUMMONMONSTER;
	this->SetType(4);
}

// FOLDED: fn_14383
int SK_SA_SUMMONMONSTER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065ACA8
// FUNCTION: fn_14754
void SK_SA_DEATH::Init()
{
	m_SKID = SKID_SA_DEATH;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14949
int SK_SA_DEATH::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AE11
// FUNCTION: fn_14763
void SK_SA_FORTUNE::Init()
{
	m_SKID = SKID_SA_FORTUNE;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14949
int SK_SA_FORTUNE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AFCF
// FUNCTION: fn_14779
void SK_SA_TAMINGMONSTER::Init()
{
	m_SKID = SKID_SA_TAMINGMONSTER;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14949
int SK_SA_TAMINGMONSTER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AF46
// FUNCTION: fn_14774
void SK_SA_QUESTION::Init()
{
	m_SKID = SKID_SA_QUESTION;
	this->SetType(4);
}

// FOLDED: fn_14383
int SK_SA_QUESTION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AE86
// FUNCTION: fn_14767
void SK_SA_GRAVITY::Init()
{
	m_SKID = SKID_SA_GRAVITY;
	this->SetType(4);
}

// FOLDED: fn_14383
int SK_SA_GRAVITY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AED1
// FUNCTION: fn_14770
void SK_SA_LEVELUP::Init()
{
	m_SKID = SKID_SA_LEVELUP;
	this->SetType(4);
}

// FOLDED: fn_14383
int SK_SA_LEVELUP::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AE9A
// FUNCTION: fn_14768
void SK_SA_INSTANTDEATH::Init()
{
	m_SKID = SKID_SA_INSTANTDEATH;
	this->SetType(4);
}

// FOLDED: fn_14383
int SK_SA_INSTANTDEATH::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AE72
// FUNCTION: fn_14766
void SK_SA_FULLRECOVERY::Init()
{
	m_SKID = SKID_SA_FULLRECOVERY;
	this->SetType(4);
}

// FOLDED: fn_14383
int SK_SA_FULLRECOVERY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AC72
// FUNCTION: fn_14752
void SK_SA_COMA::Init()
{
	m_SKID = SKID_SA_COMA;
	this->SetType(4);
}

// FOLDED: fn_14383
int SK_SA_COMA::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AC86
// FUNCTION: fn_14753
void SK_SA_CREATECON::Init()
{
	m_SKID = SKID_SA_CREATECON;
	this->SetType(4);
	m_isEventSkill = 1;
}

// OFFSET: 0x0065F5E0
// FUNCTION: fn_14954
int SK_SA_CREATECON::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	if (MsgID == SM_USE_SKILL)
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
	}
	return 0;
}

// OFFSET: 0x0065AD8E
// FUNCTION: fn_14760
void SK_SA_ELEMENTWATER::Init()
{
	m_SKID = SKID_SA_ELEMENTWATER;
	this->SetType(1);
	m_isEventSkill = 1;
	m_attackRange = 9;
}

// OFFSET: 0x0065F963
// FUNCTION: fn_14960
int SK_SA_ELEMENTWATER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	if (MsgID == SM_USE_SKILL)
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 1;
		data.data2 = 550;
		data.data3 = 12115;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
	}
	return 0;
}

// OFFSET: 0x0065AD62
// FUNCTION: fn_14759
void SK_SA_ELEMENTGROUND::Init()
{
	m_SKID = SKID_SA_ELEMENTGROUND;
	this->SetType(1);
	m_isEventSkill = 1;
	m_attackRange = 9;
}

// OFFSET: 0x0065F8E8
// FUNCTION: fn_14959
int SK_SA_ELEMENTGROUND::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	if (MsgID == SM_USE_SKILL)
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 2;
		data.data2 = 550;
		data.data3 = 12116;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
	}
	return 0;
}

// OFFSET: 0x0065AD36
// FUNCTION: fn_14758
void SK_SA_ELEMENTFIRE::Init()
{
	m_SKID = SKID_SA_ELEMENTFIRE;
	this->SetType(1);
	m_isEventSkill = 1;
	m_attackRange = 9;
}

// OFFSET: 0x0065F86D
// FUNCTION: fn_14958
int SK_SA_ELEMENTFIRE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	if (MsgID == SM_USE_SKILL)
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 3;
		data.data2 = 550;
		data.data3 = 12114;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
	}
	return 0;
}

// OFFSET: 0x0065ADBA
// FUNCTION: fn_14761
void SK_SA_ELEMENTWIND::Init()
{
	m_SKID = SKID_SA_ELEMENTWIND;
	this->SetType(1);
	m_isEventSkill = 1;
	m_attackRange = 9;
}

// OFFSET: 0x0065F9DE
// FUNCTION: fn_14961
int SK_SA_ELEMENTWIND::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	if (MsgID == SM_USE_SKILL)
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 4;
		data.data2 = 550;
		data.data3 = 12117;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
	}
	return 0;
}

// OFFSET: 0x0065B8CA
// FUNCTION: fn_14852
void SK_WE_MALE::Init()
{
	m_SKID = SKID_WE_MALE;
	this->SetType(4);
	SetProperty(PROPERTY_FIRE);
	m_attackRange = 9;
}

// FOLDED: fn_14383
int SK_WE_MALE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B89F
// FUNCTION: fn_14851
void SK_WE_FEMALE::Init()
{
	m_SKID = SKID_WE_FEMALE;
	this->SetType(4);
	SetProperty(PROPERTY_FIRE);
	m_attackRange = 9;
}

// FOLDED: fn_14383
int SK_WE_FEMALE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B88B
// FUNCTION: fn_14850
void SK_WE_CALLPARTNER::Init()
{
	m_SKID = SKID_WE_CALLPARTNER;
	this->SetType(4);
}

// FOLDED: fn_14383
int SK_WE_CALLPARTNER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A447
// FUNCTION: fn_14684
void SK_LK_AURABLADE::Init()
{
	m_SKID = SKID_LK_AURABLADE;
	this->SetType(4);
}

// OFFSET: 0x0065DA65
// FUNCTION: fn_14909
int SK_LK_AURABLADE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		int clevel = 0;
		sender->GetParameterValue(VAR_CLEVEL, clevel);
		data.data1 = (skLevel + 3) * clevel;
		data.data2 = (skLevel + 1) * 20000;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A4EF
// FUNCTION: fn_14690
void SK_LK_PARRYING::Init()
{
	m_SKID = SKID_LK_PARRYING;
	this->SetType(4);
}

// OFFSET: 0x0065DD72
// FUNCTION: fn_14914
int SK_LK_PARRYING::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel * 30) + 200;
		data.data2 = (skLevel + 2) * 5000;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A46F
// FUNCTION: fn_14686
void SK_LK_CONCENTRATION::Init()
{
	m_SKID = SKID_LK_CONCENTRATION;
	this->SetType(4);
}

// OFFSET: 0x0065DBAB
// FUNCTION: fn_14911
int SK_LK_CONCENTRATION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 10;
		data.data2 = skLevel * 2 + 5;
		data.data3 = skLevel * 2 + 5;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A535
// FUNCTION: fn_14692
void SK_LK_TENSIONRELAX::Init()
{
	m_SKID = SKID_LK_TENSIONRELAX;
	this->SetType(4);
}

// FOLDED: fn_14383
int SK_LK_TENSIONRELAX::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A45B
// FUNCTION: fn_14685
void SK_LK_BERSERK::Init()
{
	m_SKID = SKID_LK_BERSERK;
	this->SetType(4);
}

// OFFSET: 0x0065DB17
// FUNCTION: fn_14910
int SK_LK_BERSERK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 150;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A483
// FUNCTION: fn_14687
void SK_LK_FURY::Init()
{
	m_SKID = SKID_LK_FURY;
	this->SetType(4);
}

// FOLDED: fn_14910
int SK_LK_FURY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 150;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A503
// FUNCTION: fn_14691
void SK_LK_SPIRALPIERCE::Init()
{
	m_SKID = SKID_LK_SPIRALPIERCE;
	this->SetType(1);
	m_attackRange = 4;
	m_pattern = 1;
	m_dispel = 1;
}

// OFFSET: 0x0065DE12
// FUNCTION: fn_14915
int SK_LK_SPIRALPIERCE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 3) * 50;
		data.data2 = 100;
		data.data3 = 5;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A497
// FUNCTION: fn_14688
void SK_LK_HEADCRUSH::Init()
{
	m_SKID = SKID_LK_HEADCRUSH;
	this->SetType(1);
	m_attackRange = 4;
	m_pattern = 1;
}

// OFFSET: 0x0065DC3F
// FUNCTION: fn_14912
int SK_LK_HEADCRUSH::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel * 40) + 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A4C3
// FUNCTION: fn_14689
void SK_LK_JOINTBEAT::Init()
{
	m_SKID = SKID_LK_JOINTBEAT;
	this->SetType(1);
	m_attackRange = 4;
	m_pattern = 1;
}

// OFFSET: 0x0065DCD7
// FUNCTION: fn_14913
int SK_LK_JOINTBEAT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 5) * 10;
		data.data2 = (skLevel + 1) * 50;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A2E8
// FUNCTION: fn_14673
void SK_HP_ASSUMPTIO::Init()
{
	m_SKID = SKID_HP_ASSUMPTIO;
	this->SetType(16);
	m_attackRange = 9;
	m_pattern = 2;
}

// OFFSET: 0x0065D3D1
// FUNCTION: fn_14898
int SK_HP_ASSUMPTIO::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 20000;
		data.data2 = (skLevel + 10) * 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A314
// FUNCTION: fn_14674
void SK_HP_BASILICA::Init()
{
	m_SKID = SKID_HP_BASILICA;
	this->SetType(4);
}

// OFFSET: 0x0065D46C
// FUNCTION: fn_14899
int SK_HP_BASILICA::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 1) * 30000;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A33C
// FUNCTION: fn_14676
void SK_HP_MEDITATIO::Init()
{
	m_SKID = SKID_HP_MEDITATIO;
	this->SetType(0);
}

// OFFSET: 0x0065D59E
// FUNCTION: fn_14901
int SK_HP_MEDITATIO::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 3;
		data.data2 = skLevel;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A41F
// FUNCTION: fn_14682
void SK_HW_SOULDRAIN::Init()
{
	m_SKID = SKID_HW_SOULDRAIN;
	this->SetType(0);
}

// OFFSET: 0x0065D941
// FUNCTION: fn_14907
int SK_HW_SOULDRAIN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel + skLevel;
		data.data2 = skLevel * 10;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A39E
// FUNCTION: fn_14679
void SK_HW_MAGICCRASHER::Init()
{
	m_SKID = SKID_HW_MAGICCRASHER;
	this->SetType(1);
	m_attackRange = 9;
	m_pattern = 1;
	AddFlag(0x100);
}

// OFFSET: 0x0065D783
// FUNCTION: fn_14904
int SK_HW_MAGICCRASHER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A3D6
// FUNCTION: fn_14680
void SK_HW_MAGICPOWER::Init()
{
	m_SKID = SKID_HW_MAGICPOWER;
	this->SetType(4);
}

// OFFSET: 0x0065D812
// FUNCTION: fn_14905
int SK_HW_MAGICPOWER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 5;
		data.data2 = 30000;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A3EA
// FUNCTION: fn_14681
void SK_HW_NAPALMVULCAN::Init()
{
	m_SKID = SKID_HW_NAPALMVULCAN;
	this->SetType(1);
	m_attackRange = 9;
	SetProperty(PROPERTY_TELEKINESIS);
	m_pattern = 2;
}

// OFFSET: 0x0065D8A9
// FUNCTION: fn_14906
int SK_HW_NAPALMVULCAN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 70;
		data.data2 = 100;
		data.data3 = skLevel;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AA54
// FUNCTION: fn_14736
void SK_PA_PRESSURE::Init()
{
	m_SKID = SKID_PA_PRESSURE;
	this->SetType(1);
	m_attackRange = 9;
	SetProperty(PROPERTY_SAINT);
	m_dispel = 0;
	m_pattern = 2;
}

// OFFSET: 0x0065EDE2
// FUNCTION: fn_14941
int SK_PA_PRESSURE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 150 + 500;
		data.data2 = (skLevel + 3) * 500;
		data.data3 = 3;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AA90
// FUNCTION: fn_14737
void SK_PA_SACRIFICE::Init()
{
	m_SKID = SKID_PA_SACRIFICE;
	this->SetType(4);
	m_attackRange = 2;
	m_pattern = 1;
	AddFlag(0x100);
}

// OFFSET: 0x0065EE85
// FUNCTION: fn_14942
int SK_PA_SACRIFICE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 6) * 15;
		data.data2 = (skLevel + 1) * 5;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 9) * 10;
		data.data2 = 90;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AA40
// FUNCTION: fn_14735
void SK_PA_GOSPEL::Init()
{
	m_SKID = SKID_PA_GOSPEL;
	this->SetType(4);
}

// OFFSET: 0x0065ED34
// FUNCTION: fn_14940
int SK_PA_GOSPEL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = 0;
		data.data2 = 0;
		data.data3 = 3;
		data.data4 = 1000;
		data.data5 = par3;
		data.data6 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		if (skLevel != 0)
			return (skLevel + 10) * 5;
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x006598AB
// FUNCTION: fn_14585
void SK_CH_PALMSTRIKE::Init()
{
	m_SKID = SKID_CH_PALMSTRIKE;
	this->SetType(1);
	m_attackRange = 2;
	m_pattern = 1;
}

// OFFSET: 0x0065BB90
// FUNCTION: fn_14858
int SK_CH_PALMSTRIKE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) * 50;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 200;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x006598EB
// FUNCTION: fn_14587
void SK_CH_TIGERFIST::Init()
{
	m_SKID = SKID_CH_TIGERFIST;
	this->SetType(4);
	m_attackRange = 2;
	m_pattern = 1;
}

// OFFSET: 0x0065BC68
// FUNCTION: fn_14859
int SK_CH_TIGERFIST::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 150 + 500;
		data.data2 = (skLevel + 1) * 10;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065987F
// FUNCTION: fn_14584
void SK_CH_CHAINCRUSH::Init()
{
	m_SKID = SKID_CH_CHAINCRUSH;
	this->SetType(4);
	m_attackRange = 2;
	m_pattern = 1;
}

// OFFSET: 0x0065BAE5
// FUNCTION: fn_14857
int SK_CH_CHAINCRUSH::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 200;
		data.data2 = 100;
		data.data3 = (skLevel % 2 != 0) ? skLevel / 2 + 1 : skLevel / 2;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x006598D7
// FUNCTION: fn_14586
void SK_CH_SOULCOLLECT::Init()
{
	m_SKID = SKID_CH_SOULCOLLECT;
	this->SetType(4);
}

// FOLDED: fn_14383
int SK_CH_SOULCOLLECT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AB2E
// FUNCTION: fn_14741
void SK_PF_HPCONVERSION::Init()
{
	m_SKID = SKID_PF_HPCONVERSION;
	this->SetType(4);
}

// OFFSET: 0x0065F147
// FUNCTION: fn_14946
int SK_PF_HPCONVERSION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 10;
		data.data2 = skLevel * 10;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065ABB2
// FUNCTION: fn_14745
void SK_PF_SOULCHANGE::Init()
{
	m_SKID = SKID_PF_SOULCHANGE;
	this->SetType(16);
	m_attackRange = 9;
	m_pattern = 2;
}

// OFFSET: 0x0065F317
// FUNCTION: fn_14949
int SK_PF_SOULCHANGE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AB86
// FUNCTION: fn_14744
void SK_PF_SOULBURN::Init()
{
	m_SKID = SKID_PF_SOULBURN;
	this->SetType(1);
	m_attackRange = 9;
	m_pattern = 2;
}

// OFFSET: 0x0065F273
// FUNCTION: fn_14948
int SK_PF_SOULBURN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel == 5 ? 70 : (skLevel + 3) * 10;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AB64
// FUNCTION: fn_14743
void SK_PF_MINDBREAKER::Init()
{
	m_SKID = SKID_PF_MINDBREAKER;
	this->SetType(1);
	m_attackRange = 9;
}

// OFFSET: 0x0065F1DE
// FUNCTION: fn_14947
int SK_PF_MINDBREAKER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 20;
		data.data2 = skLevel * 12;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AB42
// FUNCTION: fn_14742
void SK_PF_MEMORIZE::Init()
{
	m_SKID = SKID_PF_MEMORIZE;
	this->SetType(4);
	m_flag = 4;
}

// FOLDED: fn_14383
int SK_PF_MEMORIZE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AB0C
// FUNCTION: fn_14740
void SK_PF_FOGWALL::Init()
{
	m_SKID = SKID_PF_FOGWALL;
	this->SetType(2);
	m_attackRange = 9;
}

// OFFSET: 0x0065F0A5
// FUNCTION: fn_14945
int SK_PF_FOGWALL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 1;
		data.data4 = 20000;
		data.data5 = targetID;
		data.data6 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065ABDE
// FUNCTION: fn_14746
void SK_PF_SPIDERWEB::Init()
{
	m_SKID = SKID_PF_SPIDERWEB;
	this->SetType(1);
	m_attackRange = 9;
}

// OFFSET: 0x0065F3A6
// FUNCTION: fn_14950
int SK_PF_SPIDERWEB::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = 0;
		data.data2 = 0;
		data.data3 = 1;
		data.data4 = 8000;
		data.data5 = par3;
		data.data6 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AAC8
// FUNCTION: fn_14738
void SK_PA_SHIELDCHAIN::Init()
{
	m_SKID = SKID_PA_SHIELDCHAIN;
	this->SetType(1);
	m_pattern = 1;
}

// OFFSET: 0x0065EF6B
// FUNCTION: fn_14943
int SK_PA_SHIELDCHAIN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 200 + 300;
		data.data2 = 20;
		data.data3 = 5;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A328
// FUNCTION: fn_14675
void SK_HP_MANARECHARGE::Init()
{
	m_SKID = SKID_HP_MANARECHARGE;
	this->SetType(0);
}

// OFFSET: 0x0065D50A
// FUNCTION: fn_14900
int SK_HP_MANARECHARGE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 4;
		data.data2 = 4;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065AAEA
// FUNCTION: fn_14739
void SK_PF_DOUBLECASTING::Init()
{
	m_SKID = SKID_PF_DOUBLECASTING;
	this->SetType(4);
	m_flag = 4;
}

// OFFSET: 0x0065F00A
// FUNCTION: fn_14944
int SK_PF_DOUBLECASTING::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 3) * 10;
		data.data2 = 90000;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A350
// FUNCTION: fn_14677
void SK_HW_GANBANTEIN::Init()
{
	m_SKID = SKID_HW_GANBANTEIN;
	this->SetType(2);
	m_attackRange = 18;
}

// OFFSET: 0x0065D636
// FUNCTION: fn_14902
int SK_HW_GANBANTEIN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 0;
		data.data4 = 0;
		data.data5 = targetID;
		data.data6 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A372
// FUNCTION: fn_14678
void SK_HW_GRAVITATION::Init()
{
	m_SKID = SKID_HW_GRAVITATION;
	this->SetType(2);
	m_attackRange = 18;
	m_pattern = 2;
}

// OFFSET: 0x0065D6CF
// FUNCTION: fn_14903
int SK_HW_GRAVITATION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = skLevel * 2 + 8;
		data.data4 = 0;
		data.data5 = targetID;
		data.data6 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		return skLevel * 50;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B812
// FUNCTION: fn_14847
void SK_WE_BABY::Init()
{
	m_SKID = SKID_WE_BABY;
	this->SetType(4);
	SetProperty(PROPERTY_FIRE);
	m_attackRange = 9;
	m_isEventSkill = 1;
}

// FOLDED: fn_14383
int SK_WE_BABY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B869
// FUNCTION: fn_14849
void SK_WE_CALLPARENT::Init()
{
	m_SKID = SKID_WE_CALLPARENT;
	this->SetType(4);
	m_isEventSkill = 1;
}

// FOLDED: fn_14383
int SK_WE_CALLPARENT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B847
// FUNCTION: fn_14848
void SK_WE_CALLBABY::Init()
{
	m_SKID = SKID_WE_CALLBABY;
	this->SetType(4);
	m_isEventSkill = 1;
}

// FOLDED: fn_14383
int SK_WE_CALLBABY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B792
// FUNCTION: fn_14842
void SK_TK_RUN::Init()
{
	m_SKID = SKID_TK_RUN;
	this->SetType(4);
}

// OFFSET: 0x00660F90
// FUNCTION: fn_14997
int SK_TK_RUN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GET_PLUSATTPOWER:
		return skLevel * 10;
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B6E4
// FUNCTION: fn_14834
void SK_TK_HIGHJUMP::Init()
{
	m_SKID = SKID_TK_HIGHJUMP;
	this->SetType(4);
	m_dispel = 1;
}

// FOLDED: fn_14383
int SK_TK_HIGHJUMP::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B76A
// FUNCTION: fn_14840
void SK_TK_READYSTORM::Init()
{
	m_SKID = SKID_TK_READYSTORM;
	this->SetType(4);
}

// OFFSET: 0x00660E68
// FUNCTION: fn_14995
int SK_TK_READYSTORM::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 135;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B7CE
// FUNCTION: fn_14845
void SK_TK_STORMKICK::Init()
{
	m_SKID = SKID_TK_STORMKICK;
	this->SetType(4);
	m_pattern = 1;
}

// OFFSET: 0x0066102B
// FUNCTION: fn_14998
int SK_TK_STORMKICK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 8) * 20;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B756
// FUNCTION: fn_14839
void SK_TK_READYDOWN::Init()
{
	m_SKID = SKID_TK_READYDOWN;
	this->SetType(4);
}

// OFFSET: 0x00660DD4
// FUNCTION: fn_14994
int SK_TK_READYDOWN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 137;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B6C2
// FUNCTION: fn_14833
void SK_TK_DOWNKICK::Init()
{
	m_SKID = SKID_TK_DOWNKICK;
	this->SetType(4);
	m_pattern = 1;
}

// OFFSET: 0x00660CA5
// FUNCTION: fn_14992
int SK_TK_DOWNKICK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 8) * 20;
		data.data2 = 100;
		data.data3 = 3;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B77E
// FUNCTION: fn_14841
void SK_TK_READYTURN::Init()
{
	m_SKID = SKID_TK_READYTURN;
	this->SetType(4);
}

// OFFSET: 0x00660EFC
// FUNCTION: fn_14996
int SK_TK_READYTURN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 139;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B7F0
// FUNCTION: fn_14846
void SK_TK_TURNKICK::Init()
{
	m_SKID = SKID_TK_TURNKICK;
	this->SetType(4);
	m_pattern = 1;
}

// OFFSET: 0x006610C6
// FUNCTION: fn_14999
int SK_TK_TURNKICK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel * 30) + 190;
		data.data2 = 100;
		data.data3 = 3;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B742
// FUNCTION: fn_14838
void SK_TK_READYCOUNTER::Init()
{
	m_SKID = SKID_TK_READYCOUNTER;
	this->SetType(4);
}

// OFFSET: 0x00660D40
// FUNCTION: fn_14993
int SK_TK_READYCOUNTER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 141;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B68C
// FUNCTION: fn_14831
void SK_TK_COUNTER::Init()
{
	m_SKID = SKID_TK_COUNTER;
	this->SetType(4);
	m_pattern = 1;
}

// OFFSET: 0x00660B75
// FUNCTION: fn_14990
int SK_TK_COUNTER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel * 30) + 190;
		data.data2 = 2000;
		data.data3 = 3;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B6AE
// FUNCTION: fn_14832
void SK_TK_DODGE::Init()
{
	m_SKID = SKID_TK_DODGE;
	this->SetType(4);
}

// OFFSET: 0x00660C11
// FUNCTION: fn_14991
int SK_TK_DODGE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 143;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B706
// FUNCTION: fn_14835
void SK_TK_HPTIME::Init()
{
	m_SKID = SKID_TK_HPTIME;
	this->SetType(0);
}

// FOLDED: fn_14412
int SK_TK_HPTIME::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x0065B7BA
// FUNCTION: fn_14844
void SK_TK_SPTIME::Init()
{
	m_SKID = SKID_TK_SPTIME;
	this->SetType(0);
}

// FOLDED: fn_14412
int SK_TK_SPTIME::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x0065B72E
// FUNCTION: fn_14837
void SK_TK_POWER::Init()
{
	m_SKID = SKID_TK_POWER;
	this->SetType(0);
}

// FOLDED: fn_14412
int SK_TK_POWER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x0065B7A6
// FUNCTION: fn_14843
void SK_TK_SEVENWIND::Init()
{
	m_SKID = SKID_TK_SEVENWIND;
	this->SetType(4);
}

// FOLDED: fn_14383
int SK_TK_SEVENWIND::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B71A
// FUNCTION: fn_14836
void SK_TK_MISSION::Init()
{
	m_SKID = SKID_TK_MISSION;
	this->SetType(4);
}

// FOLDED: fn_14383
int SK_TK_MISSION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B05D
// FUNCTION: fn_14783
void SK_SG_FEEL::Init()
{
	m_SKID = SKID_SG_FEEL;
	this->SetType(4);
}

// FOLDED: fn_14383
int SK_SG_FEEL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B1D1
// FUNCTION: fn_14799
void SK_SG_SUN_WARM::Init()
{
	m_SKID = SKID_SG_SUN_WARM;
	this->SetType(4);
	m_pattern = 1;
}

// FOLDED: fn_14976
int SK_SG_SUN_WARM::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		if (skLevel == 3)
			data.data1 = 60000;
		else
			data.data1 = skLevel * 10000;
		data.data2 = 134;
		data.data3 = 500000;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B115
// FUNCTION: fn_14791
void SK_SG_MOON_WARM::Init()
{
	m_SKID = SKID_SG_MOON_WARM;
	this->SetType(4);
	m_pattern = 1;
}

// OFFSET: 0x006602A3
// FUNCTION: fn_14976
int SK_SG_MOON_WARM::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		if (skLevel == 3)
			data.data1 = 60000;
		else
			data.data1 = skLevel * 10000;
		data.data2 = 134;
		data.data3 = 500000;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B173
// FUNCTION: fn_14795
void SK_SG_STAR_WARM::Init()
{
	m_SKID = SKID_SG_STAR_WARM;
	this->SetType(4);
	m_pattern = 1;
}

// FOLDED: fn_14976
int SK_SG_STAR_WARM::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		if (skLevel == 3)
			data.data1 = 60000;
		else
			data.data1 = skLevel * 10000;
		data.data2 = 134;
		data.data3 = 500000;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B099
// FUNCTION: fn_14786
void SK_SG_HATE::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_SG_HATE;
	this->SetType(1);
	m_pattern = 2;
}

// FOLDED: fn_14453
int SK_SG_HATE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 0;
		data.data2 = 0;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B195
// FUNCTION: fn_14796
void SK_SG_SUN_ANGER::Init()
{
	m_SKID = SKID_SG_SUN_ANGER;
	this->SetType(0);
}

// OFFSET: 0x00660124
// FUNCTION: fn_14974
int SK_SG_SUN_ANGER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GET_PLUSATTPOWER:
	{
		int clevel, luk, dex;
		sender->GetParameterValue(VAR_CLEVEL, clevel); // VAR_CLEVEL
		sender->GetParameterValue(VAR_LUK, luk); // VAR_LUK
		sender->GetParameterValue(VAR_DEX, dex); // VAR_DEX
		if (skLevel > 0)
		{
			float plusATK = ((float)luk + clevel + dex) / 9.0f * skLevel;
			return (int)plusATK;
		}
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B0D9
// FUNCTION: fn_14788
void SK_SG_MOON_ANGER::Init()
{
	m_SKID = SKID_SG_MOON_ANGER;
	this->SetType(0);
}

// FOLDED: fn_14974
int SK_SG_MOON_ANGER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GET_PLUSATTPOWER:
	{
		int clevel, luk, dex;
		sender->GetParameterValue(VAR_CLEVEL, clevel); // VAR_CLEVEL
		sender->GetParameterValue(VAR_LUK, luk); // VAR_LUK
		sender->GetParameterValue(VAR_DEX, dex); // VAR_DEX
		if (skLevel > 0)
		{
			float plusATK = ((float)luk + clevel + dex) / 9.0f * skLevel;
			return (int)plusATK;
		}
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B137
// FUNCTION: fn_14792
void SK_SG_STAR_ANGER::Init()
{
	m_SKID = SKID_SG_STAR_ANGER;
	this->SetType(0);
}

// OFFSET: 0x0066034F
// FUNCTION: fn_14977
int SK_SG_STAR_ANGER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GET_PLUSATTPOWER:
	{
		int clevel, luk, dex, str;
		sender->GetParameterValue(VAR_CLEVEL, clevel); // VAR_CLEVEL
		sender->GetParameterValue(VAR_LUK, luk); // VAR_LUK
		sender->GetParameterValue(VAR_DEX, dex); // VAR_DEX
		sender->GetParameterValue(VAR_STR, str); // VAR_STR
		if (skLevel > 0)
		{
			float plusATK = ((float)str + clevel + luk + dex) / 9.0f * skLevel;
			return (int)plusATK;
		}
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B1BD
// FUNCTION: fn_14798
void SK_SG_SUN_COMFORT::Init()
{
	m_SKID = SKID_SG_SUN_COMFORT;
	this->SetType(4);
}

// OFFSET: 0x006603FF
// FUNCTION: fn_14978
int SK_SG_SUN_COMFORT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 80000;
		data.data2 = 0;
		{
			int clevel, vit, luk, dex;
			sender->GetParameterValue(VAR_CLEVEL, clevel); // VAR_CLEVEL
			sender->GetParameterValue(VAR_LUK, luk); // VAR_LUK
			sender->GetParameterValue(VAR_DEX, dex); // VAR_DEX
			sender->GetParameterValue(VAR_VIT, vit); // VAR_VIT
			float defense = (clevel + luk + dex) / 10;
			data.data3 = (int)defense;
		}
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B101
// FUNCTION: fn_14790
void SK_SG_MOON_COMFORT::Init()
{
	m_SKID = SKID_SG_MOON_COMFORT;
	this->SetType(4);
}

// OFFSET: 0x006601B8
// FUNCTION: fn_14975
int SK_SG_MOON_COMFORT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 80000;
		data.data2 = 0;
		{
			int clevel, luk, dex;
			sender->GetParameterValue(VAR_CLEVEL, clevel); // VAR_CLEVEL
			sender->GetParameterValue(VAR_LUK, luk); // VAR_LUK
			sender->GetParameterValue(VAR_DEX, dex); // VAR_DEX
			float aspd = ((float)luk + clevel + dex) / 10.0f;
			data.data3 = (int)aspd;
		}
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B15F
// FUNCTION: fn_14794
void SK_SG_STAR_COMFORT::Init()
{
	m_SKID = SKID_SG_STAR_COMFORT;
	this->SetType(4);
}

// FOLDED: fn_14975
int SK_SG_STAR_COMFORT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 80000;
		data.data2 = 0;
		{
			int clevel, luk, dex;
			sender->GetParameterValue(VAR_CLEVEL, clevel); // VAR_CLEVEL
			sender->GetParameterValue(VAR_LUK, luk); // VAR_LUK
			sender->GetParameterValue(VAR_DEX, dex); // VAR_DEX
			float aspd = ((float)luk + clevel + dex) / 10.0f;
			data.data3 = (int)aspd;
		}
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B1A9
// FUNCTION: fn_14797
void SK_SG_SUN_BLESS::Init()
{
	m_SKID = SKID_SG_SUN_BLESS;
	this->SetType(0);
}

// FOLDED: fn_14412
int SK_SG_SUN_BLESS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x0065B0ED
// FUNCTION: fn_14789
void SK_SG_MOON_BLESS::Init()
{
	m_SKID = SKID_SG_MOON_BLESS;
	this->SetType(0);
}

// FOLDED: fn_14412
int SK_SG_MOON_BLESS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x0065B14B
// FUNCTION: fn_14793
void SK_SG_STAR_BLESS::Init()
{
	m_SKID = SKID_SG_STAR_BLESS;
	this->SetType(0);
}

// FOLDED: fn_14412
int SK_SG_STAR_BLESS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x0065B071
// FUNCTION: fn_14784
void SK_SG_FRIEND::Init()
{
	m_SKID = SKID_SG_FRIEND;
	this->SetType(0);
}

// OFFSET: 0x00660003
// FUNCTION: fn_14971
int SK_SG_FRIEND::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_SG_FRIEND, receiver, targetID, skLevel, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B049
// FUNCTION: fn_14782
void SK_SG_DEVIL::Init()
{
	m_SKID = SKID_SG_DEVIL;
	this->SetType(0);
}

// OFFSET: 0x0065FFB9
// FUNCTION: fn_14970
int SK_SG_DEVIL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_SG_DEVIL, receiver, targetID, skLevel, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B0C5
// FUNCTION: fn_14787
void SK_SG_KNOWLEDGE::Init()
{
	m_SKID = SKID_SG_KNOWLEDGE;
	this->SetType(0);
}

// OFFSET: 0x006600DA
// FUNCTION: fn_14973
int SK_SG_KNOWLEDGE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_SG_KNOWLEDGE, receiver, targetID, skLevel, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B085
// FUNCTION: fn_14785
void SK_SG_FUSION::Init()
{
	m_SKID = SKID_SG_FUSION;
	this->SetType(4);
}

// OFFSET: 0x0066004D
// FUNCTION: fn_14972
int SK_SG_FUSION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 600000;
		data.data2 = 0;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B1F3
// FUNCTION: fn_14800
void SK_SL_ALCHEMIST::Init()
{
	m_SKID = SKID_SL_ALCHEMIST;
	this->SetType(1);
	m_attackRange = 9;
}

// OFFSET: 0x006604E5
// FUNCTION: fn_14979
int SK_SL_ALCHEMIST::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) * 50000;
		data.data2 = 0;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x006597C1
// FUNCTION: fn_14578
void SK_AM_BERSERKPITCHER::Init()
{
	m_SKID = SKID_AM_BERSERKPITCHER;
	this->SetType(16);
	m_attackRange = 9;
}

// OFFSET: 0x0065407A
// FUNCTION: fn_14419
int SK_AM_BERSERKPITCHER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 0;
		data.data2 = 0;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_2, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00653D9E
// FUNCTION: fn_14412
int SK_AM_BIOETHICS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x006597E3
// FUNCTION: fn_14579
void SK_AM_TWILIGHT1::Init()
{
	m_SKID = SKID_AM_TWILIGHT1;
	this->SetType(4);
	m_flag = 4;
}

// FOLDED: fn_14855
int SK_AM_TWILIGHT1::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 0;
		data.data2 = 0;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_2, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659805
// FUNCTION: fn_14580
void SK_AM_TWILIGHT2::Init()
{
	m_SKID = SKID_AM_TWILIGHT2;
	this->SetType(4);
	m_flag = 4;
}

// FOLDED: fn_14855
int SK_AM_TWILIGHT2::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 0;
		data.data2 = 0;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_2, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659827
// FUNCTION: fn_14581
void SK_AM_TWILIGHT3::Init()
{
	m_SKID = SKID_AM_TWILIGHT3;
	this->SetType(4);
	m_flag = 4;
}

// FOLDED: fn_14855
int SK_AM_TWILIGHT3::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 0;
		data.data2 = 0;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_2, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659849
// FUNCTION: fn_14582
void SK_AM_TWILIGHT4::Init()
{
	m_SKID = SKID_AM_TWILIGHT4;
	this->SetType(4);
	m_flag = 4;
}

// FOLDED: fn_14855
int SK_AM_TWILIGHT4::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 0;
		data.data2 = 0;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_2, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B437
// FUNCTION: fn_14816
void SK_SL_MONK::Init()
{
	m_SKID = SKID_SL_MONK;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14979
int SK_SL_MONK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) * 50000;
		data.data2 = 0;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B590
// FUNCTION: fn_14825
void SK_SL_STAR::Init()
{
	m_SKID = SKID_SL_STAR;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14979
int SK_SL_STAR::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) * 50000;
		data.data2 = 0;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B4BF
// FUNCTION: fn_14820
void SK_SL_SAGE::Init()
{
	m_SKID = SKID_SL_SAGE;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14979
int SK_SL_SAGE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) * 50000;
		data.data2 = 0;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B29D
// FUNCTION: fn_14805
void SK_SL_CRUSADER::Init()
{
	m_SKID = SKID_SL_CRUSADER;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14979
int SK_SL_CRUSADER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) * 50000;
		data.data2 = 0;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B61C
// FUNCTION: fn_14828
void SK_SL_SUPERNOVICE::Init()
{
	m_SKID = SKID_SL_SUPERNOVICE;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14979
int SK_SL_SUPERNOVICE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) * 50000;
		data.data2 = 0;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B415
// FUNCTION: fn_14815
void SK_SL_KNIGHT::Init()
{
	m_SKID = SKID_SL_KNIGHT;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14979
int SK_SL_KNIGHT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) * 50000;
		data.data2 = 0;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A433
// FUNCTION: fn_14683
void SK_KN_ONEHAND::Init()
{
	m_SKID = SKID_KN_ONEHAND;
	this->SetType(4);
}

// OFFSET: 0x0065D9D3
// FUNCTION: fn_14908
int SK_KN_ONEHAND::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 30;
		data.data2 = 300000;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B66A
// FUNCTION: fn_14830
void SK_SL_WIZARD::Init()
{
	m_SKID = SKID_SL_WIZARD;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14979
int SK_SL_WIZARD::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) * 50000;
		data.data2 = 0;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B47B
// FUNCTION: fn_14818
void SK_SL_PRIEST::Init()
{
	m_SKID = SKID_SL_PRIEST;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14979
int SK_SL_PRIEST::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) * 50000;
		data.data2 = 0;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B237
// FUNCTION: fn_14802
void SK_SL_BARDDANCER::Init()
{
	m_SKID = SKID_SL_BARDDANCER;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14979
int SK_SL_BARDDANCER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) * 50000;
		data.data2 = 0;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B49D
// FUNCTION: fn_14819
void SK_SL_ROGUE::Init()
{
	m_SKID = SKID_SL_ROGUE;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14979
int SK_SL_ROGUE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) * 50000;
		data.data2 = 0;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B215
// FUNCTION: fn_14801
void SK_SL_ASSASIN::Init()
{
	m_SKID = SKID_SL_ASSASIN;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14979
int SK_SL_ASSASIN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) * 50000;
		data.data2 = 0;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B259
// FUNCTION: fn_14803
void SK_SL_BLACKSMITH::Init()
{
	m_SKID = SKID_SL_BLACKSMITH;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14979
int SK_SL_BLACKSMITH::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) * 50000;
		data.data2 = 0;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065986B
// FUNCTION: fn_14583
void SK_BS_ADRENALINE2::Init()
{
	m_SKID = SKID_BS_ADRENALINE2;
	this->SetType(4);
}

// OFFSET: 0x0065BA53
// FUNCTION: fn_14856
int SK_BS_ADRENALINE2::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 30;
		data.data2 = 150000;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B325
// FUNCTION: fn_14809
void SK_SL_HUNTER::Init()
{
	m_SKID = SKID_SL_HUNTER;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14979
int SK_SL_HUNTER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) * 50000;
		data.data2 = 0;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B56E
// FUNCTION: fn_14824
void SK_SL_SOULLINKER::Init()
{
	m_SKID = SKID_SL_SOULLINKER;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14979
int SK_SL_SOULLINKER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) * 50000;
		data.data2 = 0;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B303
// FUNCTION: fn_14808
void SK_SL_HIGH::Init()
{
	m_SKID = SKID_SL_HIGH;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14979
int SK_SL_HIGH::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) * 50000;
		data.data2 = 0;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B2BF
// FUNCTION: fn_14806
void SK_SL_DEATHKNIGHT::Init()
{
	m_SKID = SKID_SL_DEATHKNIGHT;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14979
int SK_SL_DEATHKNIGHT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) * 50000;
		data.data2 = 0;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B27B
// FUNCTION: fn_14804
void SK_SL_COLLECTOR::Init()
{
	m_SKID = SKID_SL_COLLECTOR;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14979
int SK_SL_COLLECTOR::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) * 50000;
		data.data2 = 0;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B459
// FUNCTION: fn_14817
void SK_SL_NINJA::Init()
{
	m_SKID = SKID_SL_NINJA;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14979
int SK_SL_NINJA::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) * 50000;
		data.data2 = 0;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B2E1
// FUNCTION: fn_14807
void SK_SL_GUNNER::Init()
{
	m_SKID = SKID_SL_GUNNER;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14979
int SK_SL_GUNNER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) * 50000;
		data.data2 = 0;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B3B3
// FUNCTION: fn_14813
void SK_SL_KAIZEL::Init()
{
	m_SKID = SKID_SL_KAIZEL;
	this->SetType(16);
	m_attackRange = 9;
	m_pattern = 2;
	m_flag = 4;
}

// OFFSET: 0x00660763
// FUNCTION: fn_14983
int SK_SL_KAIZEL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 1800000;
		data.data2 = skLevel;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_2, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B347
// FUNCTION: fn_14810
void SK_SL_KAAHI::Init()
{
	m_SKID = SKID_SL_KAAHI;
	this->SetType(16);
	m_attackRange = 9;
	m_pattern = 2;
}

// OFFSET: 0x0066057E
// FUNCTION: fn_14980
int SK_SL_KAAHI::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 350000;
		data.data2 = skLevel;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_2, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B3E9
// FUNCTION: fn_14814
void SK_SL_KAUPE::Init()
{
	m_SKID = SKID_SL_KAUPE;
	this->SetType(16);
	m_attackRange = 9;
	m_pattern = 2;
}

// OFFSET: 0x006607F8
// FUNCTION: fn_14984
int SK_SL_KAUPE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 600000;
		data.data2 = (skLevel * 33) + 1;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_2, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B387
// FUNCTION: fn_14812
void SK_SL_KAITE::Init()
{
	m_SKID = SKID_SL_KAITE;
	this->SetType(16);
	m_attackRange = 9;
	m_pattern = 2;
}

// OFFSET: 0x006606AB
// FUNCTION: fn_14982
int SK_SL_KAITE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		if (skLevel < 7)
			data.data1 = skLevel * 60000;
		else if (skLevel == 7)
			data.data1 = 600000;
		if (skLevel < 5)
			data.data2 = 1;
		else
			data.data2 = 2;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_2, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B373
// FUNCTION: fn_14811
void SK_SL_KAINA::Init()
{
	m_SKID = SKID_SL_KAINA;
	this->SetType(0);
}

// OFFSET: 0x00660613
// FUNCTION: fn_14981
int SK_SL_KAINA::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 3) * 10;
		data.data2 = skLevel * 30;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B5B2
// FUNCTION: fn_14826
void SK_SL_STIN::Init()
{
	m_SKID = SKID_SL_STIN;
	this->SetType(1);
	m_attackRange = 9;
	m_pattern = 2;
	SetProperty(PROPERTY_NOTHING);
}

// OFFSET: 0x006609B2
// FUNCTION: fn_14987
int SK_SL_STIN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 10;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTACKSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B5E7
// FUNCTION: fn_14827
void SK_SL_STUN::Init()
{
	m_SKID = SKID_SL_STUN;
	this->SetType(1);
	m_attackRange = 9;
	m_pattern = 2;
	SetProperty(PROPERTY_NOTHING);
}

// OFFSET: 0x00660A49
// FUNCTION: fn_14988
int SK_SL_STUN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 5;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTACKSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B539
// FUNCTION: fn_14823
void SK_SL_SMA::Init()
{
	m_SKID = SKID_SL_SMA;
	this->SetType(1);
	m_attackRange = 9;
	m_pattern = 2;
	SetProperty(PROPERTY_NOTHING);
}

// OFFSET: 0x0066091A
// FUNCTION: fn_14986
int SK_SL_SMA::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 40;
		data.data2 = 100;
		data.data3 = skLevel;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTACKSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B63E
// FUNCTION: fn_14829
void SK_SL_SWOO::Init()
{
	m_SKID = SKID_SL_SWOO;
	this->SetType(1);
	m_attackRange = 9;
	m_pattern = 2;
}

// OFFSET: 0x00660AE0
// FUNCTION: fn_14989
int SK_SL_SWOO::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 0;
		data.data2 = skLevel * 1000;
		data.data3 = -300;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B50D
// FUNCTION: fn_14822
void SK_SL_SKE::Init()
{
	m_SKID = SKID_SL_SKE;
	this->SetType(1);
	m_attackRange = 9;
	m_pattern = 2;
}

// FOLDED: fn_14985
int SK_SL_SKE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 0;
		data.data2 = skLevel * 10000;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065B4E1
// FUNCTION: fn_14821
void SK_SL_SKA::Init()
{
	m_SKID = SKID_SL_SKA;
	this->SetType(1);
	m_attackRange = 9;
	m_pattern = 2;
}

// OFFSET: 0x0066088B
// FUNCTION: fn_14985
int SK_SL_SKA::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 0;
		data.data2 = skLevel * 10000;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A653
// FUNCTION: fn_14703
void SK_MB_FIGHTING::Init()
{
	m_SKID = SKID_MB_FIGHTING; this->SetType(0);
}

// FOLDED: fn_14412
int SK_MB_FIGHTING::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x0065A797
// FUNCTION: fn_14714
void SK_MB_NEUTRAL::Init()
{
	m_SKID = SKID_MB_NEUTRAL; this->SetType(0);
}

// FOLDED: fn_14412
int SK_MB_NEUTRAL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x0065A7F5
// FUNCTION: fn_14718
void SK_MB_TAIMING_PUTI::Init()
{
	m_SKID = SKID_MB_TAIMING_PUTI; this->SetType(0);
}

// FOLDED: fn_14412
int SK_MB_TAIMING_PUTI::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x0065A809
// FUNCTION: fn_14719
void SK_MB_WHITEPOTION::Init()
{
	m_SKID = SKID_MB_WHITEPOTION;
	this->SetType(4);
}

// FOLDED: fn_14383
int SK_MB_WHITEPOTION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A667
// FUNCTION: fn_14704
void SK_MB_MENTAL::Init()
{
	m_SKID = SKID_MB_MENTAL;
	this->SetType(4);
}

// FOLDED: fn_14383
int SK_MB_MENTAL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A631
// FUNCTION: fn_14702
void SK_MB_CARDPITCHER::Init()
{
	m_SKID = SKID_MB_CARDPITCHER;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14886
int SK_MB_CARDPITCHER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 0;
		data.data2 = 0;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A7BF
// FUNCTION: fn_14716
void SK_MB_PETPITCHER::Init()
{
	m_SKID = SKID_MB_PETPITCHER;
	this->SetType(4);
	m_pattern = 1;
}

// OFFSET: 0x0065E42F
// FUNCTION: fn_14925
int SK_MB_PETPITCHER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 20) * 5;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A55D
// FUNCTION: fn_14694
void SK_MB_BODYSTUDY::Init()
{
	m_SKID = SKID_MB_BODYSTUDY; this->SetType(0);
}

// FOLDED: fn_14412
int SK_MB_BODYSTUDY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x0065A549
// FUNCTION: fn_14693
void SK_MB_BODYALTER::Init()
{
	m_SKID = SKID_MB_BODYALTER; this->SetType(0);
}

// FOLDED: fn_14412
int SK_MB_BODYALTER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x0065A7AB
// FUNCTION: fn_14715
void SK_MB_PETMEMORY::Init()
{
	m_SKID = SKID_MB_PETMEMORY;
	this->SetType(4);
}

// FOLDED: fn_14383
int SK_MB_PETMEMORY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A731
// FUNCTION: fn_14711
void SK_MB_M_TELEPORT::Init()
{
	m_SKID = SKID_MB_M_TELEPORT;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14886
int SK_MB_M_TELEPORT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 0;
		data.data2 = 0;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A5BB
// FUNCTION: fn_14698
void SK_MB_B_GAIN::Init()
{
	m_SKID = SKID_MB_B_GAIN;
	this->SetType(1);
	m_attackRange = 9;
	m_pattern = 1;
}

// FOLDED: fn_14885
int SK_MB_B_GAIN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A6E7
// FUNCTION: fn_14708
void SK_MB_M_GAIN::Init()
{
	m_SKID = SKID_MB_M_GAIN;
	this->SetType(1);
	m_attackRange = 9;
}

// OFFSET: 0x0065E12E
// FUNCTION: fn_14920
int SK_MB_M_GAIN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 1;
		data.data2 = (skLevel + skLevel) + 7;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A67B
// FUNCTION: fn_14705
void SK_MB_MISSION::Init()
{
	m_SKID = SKID_MB_MISSION;
	this->SetType(4);
}

// FOLDED: fn_14383
int SK_MB_MISSION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A6C5
// FUNCTION: fn_14707
void SK_MB_MUNAKKNOWLEDGE::Init()
{
	m_SKID = SKID_MB_MUNAKKNOWLEDGE;
	this->SetType(2);
	m_attackRange = 4;
}

// OFFSET: 0x0065E08C
// FUNCTION: fn_14919
int SK_MB_MUNAKKNOWLEDGE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 30000;
		data.data4 = 360000;
		data.data5 = targetID;
		data.data6 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE22_2, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A68F
// FUNCTION: fn_14706
void SK_MB_MUNAKBALL::Init()
{
	m_SKID = SKID_MB_MUNAKBALL;
	this->SetType(1);
	SetProperty(PROPERTY_UNDEAD);
	m_pattern = 2;
	m_attackRange = 9;
}

// OFFSET: 0x0065DFE3
// FUNCTION: fn_14918
int SK_MB_MUNAKBALL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 100;
		data.data2 = data.data1 * 75 / 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTACKSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A7E1
// FUNCTION: fn_14717
void SK_MB_SCROLL::Init()
{
	m_SKID = SKID_MB_SCROLL; this->SetType(0);
}

// FOLDED: fn_14412
int SK_MB_SCROLL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x0065A5E7
// FUNCTION: fn_14699
void SK_MB_B_GATHERING::Init()
{
	m_SKID = SKID_MB_B_GATHERING;
	this->SetType(4);
}

// OFFSET: 0x0065DEAD
// FUNCTION: fn_14916
int SK_MB_B_GATHERING::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 3) * 5;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A709
// FUNCTION: fn_14709
void SK_MB_M_GATHERING::Init()
{
	m_SKID = SKID_MB_M_GATHERING;
	this->SetType(4);
}

// OFFSET: 0x0065E1C7
// FUNCTION: fn_14921
int SK_MB_M_GATHERING::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel * 3) - 1;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A599
// FUNCTION: fn_14697
void SK_MB_B_EXCLUDE::Init()
{
	m_SKID = SKID_MB_B_EXCLUDE;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14886
int SK_MB_B_EXCLUDE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 0;
		data.data2 = 0;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A571
// FUNCTION: fn_14695
void SK_MB_B_DRIFT::Init()
{
	m_SKID = SKID_MB_B_DRIFT;
	this->SetType(4);
}

// FOLDED: fn_14383
int SK_MB_B_DRIFT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A5FB
// FUNCTION: fn_14700
void SK_MB_B_WALLRUSH::Init()
{
	m_SKID = SKID_MB_B_WALLRUSH;
	this->SetType(1);
	m_pattern = 1;
}

// OFFSET: 0x0065DF48
// FUNCTION: fn_14917
int SK_MB_B_WALLRUSH::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 1) * 50;
		data.data2 = (skLevel * 15) - 5;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A775
// FUNCTION: fn_14713
void SK_MB_M_WALLRUSH::Init()
{
	m_SKID = SKID_MB_M_WALLRUSH;
	this->SetType(1);
	m_pattern = 1;
}

// OFFSET: 0x0065E394
// FUNCTION: fn_14924
int SK_MB_M_WALLRUSH::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel * 40) + 20;
		data.data2 = (skLevel * 15) - 5;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A61D
// FUNCTION: fn_14701
void SK_MB_B_WALLSHIFT::Init()
{
	m_SKID = SKID_MB_B_WALLSHIFT;
	this->SetType(4);
}

// FOLDED: fn_14383
int SK_MB_B_WALLSHIFT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A753
// FUNCTION: fn_14712
void SK_MB_M_WALLCRASH::Init()
{
	m_SKID = SKID_MB_M_WALLCRASH;
	this->SetType(1);
	m_pattern = 1;
}

// OFFSET: 0x0065E2F9
// FUNCTION: fn_14923
int SK_MB_M_WALLCRASH::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 5) * 50;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A71D
// FUNCTION: fn_14710
void SK_MB_M_REINCARNATION::Init()
{
	m_SKID = SKID_MB_M_REINCARNATION;
	this->SetType(4);
}

// OFFSET: 0x0065E25F
// FUNCTION: fn_14922
int SK_MB_M_REINCARNATION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 5000;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A585
// FUNCTION: fn_14696
void SK_MB_B_EQUIP::Init()
{
	m_SKID = SKID_MB_B_EQUIP; this->SetType(0);
}

// FOLDED: fn_14412
int SK_MB_B_EQUIP::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x0065A0B1
// FUNCTION: fn_14652
void SK_DE_PASSIVE::Init()
{
	m_SKID = SKID_DE_PASSIVE; this->SetType(0);
}

// FOLDED: fn_14412
int SK_DE_PASSIVE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x0065A0C5
// FUNCTION: fn_14653
void SK_DE_PATTACK::Init()
{
	m_SKID = SKID_DE_PATTACK; this->SetType(0);
}

// FOLDED: fn_14412
int SK_DE_PATTACK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x0065A14B
// FUNCTION: fn_14659
void SK_DE_PSPEED::Init()
{
	m_SKID = SKID_DE_PSPEED; this->SetType(0);
}

// FOLDED: fn_14412
int SK_DE_PSPEED::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x0065A0ED
// FUNCTION: fn_14655
void SK_DE_PDEFENSE::Init()
{
	m_SKID = SKID_DE_PDEFENSE; this->SetType(0);
}

// FOLDED: fn_14412
int SK_DE_PDEFENSE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x0065A0D9
// FUNCTION: fn_14654
void SK_DE_PCRITICAL::Init()
{
	m_SKID = SKID_DE_PCRITICAL; this->SetType(0);
}

// FOLDED: fn_14412
int SK_DE_PCRITICAL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x0065A101
// FUNCTION: fn_14656
void SK_DE_PHP::Init()
{
	m_SKID = SKID_DE_PHP; this->SetType(0);
}

// FOLDED: fn_14412
int SK_DE_PHP::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x0065A137
// FUNCTION: fn_14658
void SK_DE_PSP::Init()
{
	m_SKID = SKID_DE_PSP; this->SetType(0);
}

// FOLDED: fn_14412
int SK_DE_PSP::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x0065A1EF
// FUNCTION: fn_14666
void SK_DE_RESET::Init()
{
	m_SKID = SKID_DE_RESET;
	this->SetType(4);
}

// FOLDED: fn_14383
int SK_DE_RESET::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A1C7
// FUNCTION: fn_14664
void SK_DE_RANKING::Init()
{
	m_SKID = SKID_DE_RANKING; this->SetType(0);
}

// FOLDED: fn_14412
int SK_DE_RANKING::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x0065A15F
// FUNCTION: fn_14660
void SK_DE_PTRIPLE::Init()
{
	m_SKID = SKID_DE_PTRIPLE; this->SetType(0);
}

// FOLDED: fn_14412
int SK_DE_PTRIPLE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x00659FAD
// FUNCTION: fn_14642
void SK_DE_ENERGY::Init()
{
	m_SKID = SKID_DE_ENERGY;
	this->SetType(4);
}

// FOLDED: fn_14383
int SK_DE_ENERGY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A08F
// FUNCTION: fn_14651
void SK_DE_NIGHTMARE::Init()
{
	m_SKID = SKID_DE_NIGHTMARE;
	this->SetType(2);
	m_attackRange = 4;
}

// OFFSET: 0x0065CFA0
// FUNCTION: fn_14891
int SK_DE_NIGHTMARE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 10000;
		data.data4 = 180000;
		data.data5 = targetID;
		data.data6 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE22_2, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A203
// FUNCTION: fn_14667
void SK_DE_SLASH::Init()
{
	m_SKID = SKID_DE_SLASH;
	this->SetType(1);
	m_pattern = 1;
}

// OFFSET: 0x0065D20B
// FUNCTION: fn_14895
int SK_DE_SLASH::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 1) * 150;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659F69
// FUNCTION: fn_14640
void SK_DE_COIL::Init()
{
	m_SKID = SKID_DE_COIL;
	this->SetType(1);
	m_attackRange = 7;
}

// OFFSET: 0x0065CCB1
// FUNCTION: fn_14886
int SK_DE_COIL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 0;
		data.data2 = 0;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A292
// FUNCTION: fn_14671
void SK_DE_WAVE::Init()
{
	m_SKID = SKID_DE_WAVE;
	this->SetType(4);
	SetProperty(PROPERTY_DARKNESS);
	m_pattern = 1;
}

// FOLDED: fn_14383
int SK_DE_WAVE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A1DB
// FUNCTION: fn_14665
void SK_DE_REBIRTH::Init()
{
	m_SKID = SKID_DE_REBIRTH; this->SetType(0);
}

// FOLDED: fn_14412
int SK_DE_REBIRTH::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x00659ED5
// FUNCTION: fn_14634
void SK_DE_AURA::Init()
{
	m_SKID = SKID_DE_AURA;
	this->SetType(4);
	m_pattern = 1;
}

// OFFSET: 0x0065CAEA
// FUNCTION: fn_14883
int SK_DE_AURA::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = skLevel * 30000;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659FC1
// FUNCTION: fn_14643
void SK_DE_FREEZER::Init()
{
	m_SKID = SKID_DE_FREEZER;
	this->SetType(1);
	m_attackRange = 7;
	m_pattern = 1;
	SetProperty(PROPERTY_WATER);
}

// OFFSET: 0x0065CDD4
// FUNCTION: fn_14888
int SK_DE_FREEZER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 7) * 50;
		data.data2 = skLevel * 10000;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659F47
// FUNCTION: fn_14639
void SK_DE_CHANGEATTACK::Init()
{
	m_SKID = SKID_DE_CHANGEATTACK;
	this->SetType(1);
	m_pattern = 1;
}

// OFFSET: 0x0065CC22
// FUNCTION: fn_14885
int SK_DE_CHANGEATTACK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A173
// FUNCTION: fn_14661
void SK_DE_PUNISH::Init()
{
	m_SKID = SKID_DE_PUNISH; this->SetType(0);
}

// FOLDED: fn_14412
int SK_DE_PUNISH::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x0065A115
// FUNCTION: fn_14657
void SK_DE_POISON::Init()
{
	m_SKID = SKID_DE_POISON;
	this->SetType(1);
	m_pattern = 1;
}

// OFFSET: 0x0065D042
// FUNCTION: fn_14892
int SK_DE_POISON::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 4) * 100;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A07B
// FUNCTION: fn_14650
void SK_DE_INSTANT::Init()
{
	m_SKID = SKID_DE_INSTANT;
	this->SetType(4);
}

// OFFSET: 0x0065CF06
// FUNCTION: fn_14890
int SK_DE_INSTANT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = skLevel * 3000;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A247
// FUNCTION: fn_14669
void SK_DE_WARNING::Init()
{
	m_SKID = SKID_DE_WARNING;
	this->SetType(1);
	m_attackRange = 7;
}

// FOLDED: fn_14885
int SK_DE_WARNING::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A19B
// FUNCTION: fn_14663
void SK_DE_RANKEDKNIFE::Init()
{
	m_SKID = SKID_DE_RANKEDKNIFE;
	this->SetType(1);
	m_attackRange = 7;
	m_pattern = 1;
}

// OFFSET: 0x0065D172
// FUNCTION: fn_14894
int SK_DE_RANKEDKNIFE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 1) * 200;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A187
// FUNCTION: fn_14662
void SK_DE_RANKEDGRADIUS::Init()
{
	m_SKID = SKID_DE_RANKEDGRADIUS;
	this->SetType(4);
}

// OFFSET: 0x0065D0D8
// FUNCTION: fn_14893
int SK_DE_RANKEDGRADIUS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel * 15) - 5;
		data.data2 = 180000;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A017
// FUNCTION: fn_14645
void SK_DE_GAUGE::Init()
{
	m_SKID = SKID_DE_GAUGE; this->SetType(0);
}

// FOLDED: fn_14412
int SK_DE_GAUGE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x0065A067
// FUNCTION: fn_14649
void SK_DE_GTIME::Init()
{
	m_SKID = SKID_DE_GTIME; this->SetType(0);
}

// FOLDED: fn_14412
int SK_DE_GTIME::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x0065A03F
// FUNCTION: fn_14647
void SK_DE_GPAIN::Init()
{
	m_SKID = SKID_DE_GPAIN; this->SetType(0);
}

// FOLDED: fn_14412
int SK_DE_GPAIN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x0065A053
// FUNCTION: fn_14648
void SK_DE_GSKILL::Init()
{
	m_SKID = SKID_DE_GSKILL; this->SetType(0);
}

// FOLDED: fn_14412
int SK_DE_GSKILL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x0065A02B
// FUNCTION: fn_14646
void SK_DE_GKILL::Init()
{
	m_SKID = SKID_DE_GKILL; this->SetType(0);
}

// FOLDED: fn_14412
int SK_DE_GKILL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x00659EC1
// FUNCTION: fn_14633
void SK_DE_ACCEL::Init()
{
	m_SKID = SKID_DE_ACCEL;
	this->SetType(4);
}

// OFFSET: 0x0065CA56
// FUNCTION: fn_14882
int SK_DE_ACCEL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 360000;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659F0B
// FUNCTION: fn_14636
void SK_DE_BLOCKDOUBLE::Init()
{
	m_SKID = SKID_DE_BLOCKDOUBLE;
	this->SetType(4);
}

// OFFSET: 0x0065CB84
// FUNCTION: fn_14884
int SK_DE_BLOCKDOUBLE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = (skLevel + 1) * 500;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659F33
// FUNCTION: fn_14638
void SK_DE_BLOCKMELEE::Init()
{
	m_SKID = SKID_DE_BLOCKMELEE;
	this->SetType(4);
}

// FOLDED: fn_14884
int SK_DE_BLOCKMELEE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = (skLevel + 1) * 500;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659F1F
// FUNCTION: fn_14637
void SK_DE_BLOCKFAR::Init()
{
	m_SKID = SKID_DE_BLOCKFAR;
	this->SetType(4);
}

// FOLDED: fn_14884
int SK_DE_BLOCKFAR::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = (skLevel + 1) * 500;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659FF5
// FUNCTION: fn_14644
void SK_DE_FRONTATTACK::Init()
{
	m_SKID = SKID_DE_FRONTATTACK;
	this->SetType(4);
	m_pattern = 1;
}

// OFFSET: 0x0065CE6F
// FUNCTION: fn_14889
int SK_DE_FRONTATTACK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659F8B
// FUNCTION: fn_14641
void SK_DE_DANGERATTACK::Init()
{
	m_SKID = SKID_DE_DANGERATTACK;
	this->SetType(1);
	m_pattern = 1;
}

// OFFSET: 0x0065CD3E
// FUNCTION: fn_14887
int SK_DE_DANGERATTACK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) * 100;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A225
// FUNCTION: fn_14668
void SK_DE_TWINATTACK::Init()
{
	m_SKID = SKID_DE_TWINATTACK;
	this->SetType(1);
	m_pattern = 1;
}

// OFFSET: 0x0065D2A4
// FUNCTION: fn_14896
int SK_DE_TWINATTACK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) * 50;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A2BD
// FUNCTION: fn_14672
void SK_DE_WINDATTACK::Init()
{
	m_SKID = SKID_DE_WINDATTACK;
	this->SetType(4);
	SetProperty(PROPERTY_WIND);
	m_pattern = 2;
}

// OFFSET: 0x0065D33A
// FUNCTION: fn_14897
int SK_DE_WINDATTACK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 10000;
		data.data2 = targetID;
		data.data3 = skLevel;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065A269
// FUNCTION: fn_14670
void SK_DE_WATERATTACK::Init()
{
	m_SKID = SKID_DE_WATERATTACK;
	this->SetType(4);
	m_pattern = 1;
	SetProperty(PROPERTY_WATER);
}

// FOLDED: fn_14889
int SK_DE_WATERATTACK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659EF7
// FUNCTION: fn_14635
void SK_DE_BERSERKAIZER::Init()
{
	m_SKID = SKID_DE_BERSERKAIZER;
	this->SetType(4);
}

// FOLDED: fn_14854
int SK_DE_BERSERKAIZER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 1;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659C53
// FUNCTION: fn_14613
void SK_DA_ENERGY::Init()
{
	m_SKID = SKID_DA_ENERGY;
	this->SetType(4);
}

// FOLDED: fn_14383
int SK_DA_ENERGY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659AF9
// FUNCTION: fn_14603
void SK_DA_CLOUD::Init()
{
	m_SKID = SKID_DA_CLOUD;
	this->SetType(4);
	m_pattern = 2;
}

// OFFSET: 0x0065C4ED
// FUNCTION: fn_14873
int SK_DA_CLOUD::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		if (skLevel <= 5)
			data.data1 = skLevel * 5;
		else
			data.data1 = 25;
		if (skLevel <= 6)
			data.data2 = skLevel - 1;
		else
			data.data2 = (skLevel - 5) * 5;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659CB5
// FUNCTION: fn_14616
void SK_DA_FIRSTSLOT::Init()
{
	m_SKID = SKID_DA_FIRSTSLOT;
	this->SetType(16);
	m_attackRange = 9;
	m_pattern = 2;
}

// OFFSET: 0x0065C6BE
// FUNCTION: fn_14876
int SK_DA_FIRSTSLOT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 120000;
		data.data2 = 1;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_2, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659CE1
// FUNCTION: fn_14617
void SK_DA_HEADDEF::Init()
{
	m_SKID = SKID_DA_HEADDEF;
	this->SetType(16);
	m_attackRange = 9;
	m_pattern = 2;
}

// OFFSET: 0x0065C753
// FUNCTION: fn_14877
int SK_DA_HEADDEF::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 600000;
		data.data2 = skLevel + skLevel;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_2, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659DF5
// FUNCTION: fn_14627
void SK_DA_SPACE::Init()
{
	m_SKID = SKID_DA_SPACE;
	this->SetType(1);
	m_attackRange = 9;
}

// OFFSET: 0x0065C88C
// FUNCTION: fn_14879
int SK_DA_SPACE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 1) * 10000;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659E57
// FUNCTION: fn_14630
void SK_DA_TRANSFORM::Init()
{
	m_SKID = SKID_DA_TRANSFORM;
	this->SetType(1);
	m_attackRange = 9;
}

// OFFSET: 0x0065C925
// FUNCTION: fn_14880
int SK_DA_TRANSFORM::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (6 - skLevel) * 60000;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659C89
// FUNCTION: fn_14615
void SK_DA_EXPLOSION::Init()
{
	m_SKID = SKID_DA_EXPLOSION;
	this->SetType(1);
	m_attackRange = 9;
	m_pattern = 2;
}

// FOLDED: fn_14872
int SK_DA_EXPLOSION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 1;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659DB5
// FUNCTION: fn_14625
void SK_DA_REWARD::Init()
{
	m_SKID = SKID_DA_REWARD;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14872
int SK_DA_REWARD::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 1;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659B5F
// FUNCTION: fn_14606
void SK_DA_CRUSH::Init()
{
	m_SKID = SKID_DA_CRUSH;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14872
int SK_DA_CRUSH::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 1;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659D2F
// FUNCTION: fn_14619
void SK_DA_ITEMREBUILD::Init()
{
	m_SKID = SKID_DA_ITEMREBUILD;
	this->SetType(4);
}

// FOLDED: fn_14854
int SK_DA_ITEMREBUILD::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 1;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659D0D
// FUNCTION: fn_14618
void SK_DA_ILLUSION::Init()
{
	m_SKID = SKID_DA_ILLUSION;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14872
int SK_DA_ILLUSION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 1;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659D6B
// FUNCTION: fn_14622
void SK_DA_NUETRALIZE::Init()
{
	m_SKID = SKID_DA_NUETRALIZE; this->SetType(0);
}

// FOLDED: fn_14412
int SK_DA_NUETRALIZE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x00659DD7
// FUNCTION: fn_14626
void SK_DA_RUNNER::Init()
{
	m_SKID = SKID_DA_RUNNER;
	m_attackRange = 3;
	this->SetType(2);
}

// OFFSET: 0x0065C7E6
// FUNCTION: fn_14878
int SK_DA_RUNNER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 0;
		data.data4 = (skLevel + 1) * 5000;
		data.data5 = targetID;
		data.data6 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659E39
// FUNCTION: fn_14629
void SK_DA_TRANSFER::Init()
{
	m_SKID = SKID_DA_TRANSFER;
	m_attackRange = 3;
	this->SetType(2);
}

// FOLDED: fn_14878
int SK_DA_TRANSFER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 0;
		data.data4 = (skLevel + 1) * 5000;
		data.data5 = targetID;
		data.data6 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659E79
// FUNCTION: fn_14631
void SK_DA_WALL::Init()
{
	m_SKID = SKID_DA_WALL;
	SetType(1);
	m_attackRange = 9;
	m_pattern = 2;
	SetProperty(PROPERTY_UNDEAD);
}

// OFFSET: 0x0065C9BD
// FUNCTION: fn_14881
int SK_DA_WALL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 1) * 200;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTACKSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659DA1
// FUNCTION: fn_14624
void SK_DA_REVENGE::Init()
{
	m_SKID = SKID_DA_REVENGE; this->SetType(0);
}

// FOLDED: fn_14412
int SK_DA_REVENGE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x00659BF1
// FUNCTION: fn_14610
void SK_DA_EARPLUG::Init()
{
	m_SKID = SKID_DA_EARPLUG;
	this->SetType(16);
	m_attackRange = 9;
	m_pattern = 2;
}

// OFFSET: 0x0065C62F
// FUNCTION: fn_14875
int SK_DA_EARPLUG::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 30000;
		data.data2 = 0;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_2, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659B1B
// FUNCTION: fn_14604
void SK_DA_CONTRACT::Init()
{
	m_SKID = SKID_DA_CONTRACT;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14872
int SK_DA_CONTRACT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 1;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659AB5
// FUNCTION: fn_14601
void SK_DA_BLACK::Init()
{
	m_SKID = SKID_DA_BLACK;
	this->SetType(1);
	m_attackRange = 9;
}

// OFFSET: 0x0065C462
// FUNCTION: fn_14872
int SK_DA_BLACK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 1;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659BC5
// FUNCTION: fn_14609
void SK_DA_DREAM::Init()
{
	m_SKID = SKID_DA_DREAM;
	this->SetType(4);
	m_pattern = 2;
	m_flag = 4;
}

// FOLDED: fn_14854
int SK_DA_DREAM::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 1;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659D57
// FUNCTION: fn_14621
void SK_DA_MAGICCART::Init()
{
	m_SKID = SKID_DA_MAGICCART;
	this->SetType(4);
}

// FOLDED: fn_14854
int SK_DA_MAGICCART::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 1;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659BA3
// FUNCTION: fn_14608
void SK_DA_DARKPOWER::Init()
{
	m_SKID = SKID_DA_DARKPOWER;
	this->SetType(1);
	m_attackRange = 9;
}

// OFFSET: 0x0065C5A0
// FUNCTION: fn_14874
int SK_DA_DARKPOWER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 900000;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659B3D
// FUNCTION: fn_14605
void SK_DA_COPY::Init()
{
	m_SKID = SKID_DA_COPY;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14872
int SK_DA_COPY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 1;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659B81
// FUNCTION: fn_14607
void SK_DA_CRYSTAL::Init()
{
	m_SKID = SKID_DA_CRYSTAL;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14872
int SK_DA_CRYSTAL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 1;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659C67
// FUNCTION: fn_14614
void SK_DA_EXP::Init()
{
	m_SKID = SKID_DA_EXP;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14872
int SK_DA_EXP::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 1;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659AD7
// FUNCTION: fn_14602
void SK_DA_CARTSWING::Init()
{
	m_SKID = SKID_DA_CARTSWING;
	this->SetType(4);
	m_pattern = 1;
}

// FOLDED: fn_14854
int SK_DA_CARTSWING::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 1;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659D7F
// FUNCTION: fn_14623
void SK_DA_REBUILD::Init()
{
	m_SKID = SKID_DA_REBUILD;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14872
int SK_DA_REBUILD::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 1;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659D43
// FUNCTION: fn_14620
void SK_DA_JOBCHANGE::Init()
{
	m_SKID = SKID_DA_JOBCHANGE; this->SetType(0);
}

// FOLDED: fn_14412
int SK_DA_JOBCHANGE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x00659C1D
// FUNCTION: fn_14611
void SK_DA_EDARKNESS::Init()
{
	m_SKID = SKID_DA_EDARKNESS;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14872
int SK_DA_EDARKNESS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 1;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659C3F
// FUNCTION: fn_14612
void SK_DA_EGUARDIAN::Init()
{
	m_SKID = SKID_DA_EGUARDIAN;
	this->SetType(4);
}

// FOLDED: fn_14854
int SK_DA_EGUARDIAN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 1;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659E17
// FUNCTION: fn_14628
void SK_DA_TIMEOUT::Init()
{
	m_SKID = SKID_DA_TIMEOUT;
	this->SetType(1);
	m_attackRange = 9;
}

// FOLDED: fn_14872
int SK_DA_TIMEOUT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 1;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065979F
// FUNCTION: fn_14577
void SK_ALL_TIMEIN::Init()
{
	m_SKID = SKID_ALL_TIMEIN;
	this->SetType(4);
	m_flag = 4;
}

// OFFSET: 0x0065B942
// FUNCTION: fn_14854
int SK_ALL_TIMEIN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 1;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659EAD
// FUNCTION: fn_14632
void SK_DA_ZENYRANK::Init()
{
	m_SKID = SKID_DA_ZENYRANK;
	this->SetType(4);
}

// FOLDED: fn_14854
int SK_DA_ZENYRANK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 1;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00659AA1
// FUNCTION: fn_14600
void SK_DA_ACCESSORYMIX::Init()
{
	m_SKID = SKID_DA_ACCESSORYMIX;
	this->SetType(4);
}

// FOLDED: fn_14854
int SK_DA_ACCESSORYMIX::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 1;
		data.data2 = 1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

