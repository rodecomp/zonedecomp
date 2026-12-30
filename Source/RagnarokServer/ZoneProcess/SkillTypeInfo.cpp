// CSkillTypeInfo and the first skills' type information: each skill's Init (its ID, type, range, property) and its
// answers to the messages of its use (OnMsg). From the base build (SkillTypeInfo.obj), in its order.
#include "AegisBuilds.h"
#include "GameNames.h"
#include "SkillTypeInfo.h"
#include "SkillID.h"
#include "CharacterMgr.h"
#include "Character.h"
#include "MSG_TYPE.h"
#include "ZoneEnums.h"
#include <string.h>
#include <stddef.h>
#include "Skills/SK_AC_CHARGEARROW.h"
#include "Skills/SK_AC_CONCENTRATION.h"
#include "Skills/SK_AC_DOUBLE.h"
#include "Skills/SK_AC_MAKINGARROW.h"
#include "Skills/SK_AC_OWL.h"
#include "Skills/SK_AC_SHOWER.h"
#include "Skills/SK_AC_VULTURE.h"
#include "Skills/SK_ALL_ANGEL_PROTECT.h"
#include "Skills/SK_ALL_CATCRY.h"
#include "Skills/SK_ALL_DREAM_SUMMERNIGHT.h"
#include "Skills/SK_ALL_PARTYFLEE.h"
#include "Skills/SK_ALL_RESURRECTION.h"
#include "Skills/SK_ALL_REVERSEORCISH.h"
#include "Skills/SK_ALL_SONKRAN.h"
#include "Skills/SK_ALL_WEWISH.h"
#include "Skills/SK_AL_ANGELUS.h"
#include "Skills/SK_AL_BLESSING.h"
#include "Skills/SK_AL_CRUCIS.h"
#include "Skills/SK_AL_CURE.h"
#include "Skills/SK_AL_DECAGI.h"
#include "Skills/SK_AL_DEMONBANE.h"
#include "Skills/SK_AL_DP.h"
#include "Skills/SK_AL_HEAL.h"
#include "Skills/SK_AL_HOLYLIGHT.h"
#include "Skills/SK_AL_HOLYWATER.h"
#include "Skills/SK_AL_INCAGI.h"
#include "Skills/SK_AL_PNEUMA.h"
#include "Skills/SK_AL_RUWACH.h"
#include "Skills/SK_AL_TELEPORT.h"
#include "Skills/SK_AL_WARP.h"
#include "Skills/SK_AS_CLOAKING.h"
#include "Skills/SK_AS_ENCHANTPOISON.h"
#include "Skills/SK_AS_GRIMTOOTH.h"
#include "Skills/SK_AS_KATAR.h"
#include "Skills/SK_AS_LEFT.h"
#include "Skills/SK_AS_POISONREACT.h"
#include "Skills/SK_AS_RIGHT.h"
#include "Skills/SK_AS_SONICACCEL.h"
#include "Skills/SK_AS_SONICBLOW.h"
#include "Skills/SK_AS_SPLASHER.h"
#include "Skills/SK_AS_VENOMDUST.h"
#include "Skills/SK_AS_VENOMKNIFE.h"
#include "Skills/SK_BS_ADRENALINE.h"
#include "Skills/SK_BS_AXE.h"
#include "Skills/SK_BS_DAGGER.h"
#include "Skills/SK_BS_ENCHANTEDSTONE.h"
#include "Skills/SK_BS_FINDINGORE.h"
#include "Skills/SK_BS_GREED.h"
#include "Skills/SK_BS_HAMMERFALL.h"
#include "Skills/SK_BS_HILTBINDING.h"
#include "Skills/SK_BS_IRON.h"
#include "Skills/SK_BS_KNUCKLE.h"
#include "Skills/SK_BS_MACE.h"
#include "Skills/SK_BS_MAXIMIZE.h"
#include "Skills/SK_BS_ORIDEOCON.h"
#include "Skills/SK_BS_OVERTHRUST.h"
#include "Skills/SK_BS_REPAIRWEAPON.h"
#include "Skills/SK_BS_SKINTEMPER.h"
#include "Skills/SK_BS_SPEAR.h"
#include "Skills/SK_BS_STEEL.h"
#include "Skills/SK_BS_SWORD.h"
#include "Skills/SK_BS_TWOHANDSWORD.h"
#include "Skills/SK_BS_UNFAIRLYTRICK.h"
#include "Skills/SK_BS_WEAPONPERFECT.h"
#include "Skills/SK_BS_WEAPONRESEARCH.h"
#include "Skills/SK_CASH_ASSUMPTIO.h"
#include "Skills/SK_CASH_BLESSING.h"
#include "Skills/SK_CASH_INCAGI.h"
#include "Skills/SK_GM_SANDMAN.h"
#include "Skills/SK_GS_ADJUSTMENT.h"
#include "Skills/SK_GS_BULLSEYE.h"
#include "Skills/SK_GS_CHAINACTION.h"
#include "Skills/SK_GS_CRACKER.h"
#include "Skills/SK_GS_DESPERADO.h"
#include "Skills/SK_GS_DISARM.h"
#include "Skills/SK_GS_DUST.h"
#include "Skills/SK_GS_FLING.h"
#include "Skills/SK_GS_FULLBUSTER.h"
#include "Skills/SK_GS_GATLINGFEVER.h"
#include "Skills/SK_GS_GLITTERING.h"
#include "Skills/SK_GS_GROUNDDRIFT.h"
#include "Skills/SK_GS_INCREASING.h"
#include "Skills/SK_GS_MADNESSCANCEL.h"
#include "Skills/SK_GS_MAGICALBULLET.h"
#include "Skills/SK_GS_PIERCINGSHOT.h"
#include "Skills/SK_GS_RAPIDSHOWER.h"
#include "Skills/SK_GS_SINGLEACTION.h"
#include "Skills/SK_GS_SNAKEEYE.h"
#include "Skills/SK_GS_SPREADATTACK.h"
#include "Skills/SK_GS_TRACKING.h"
#include "Skills/SK_GS_TRIPLEACTION.h"
#include "Skills/SK_HT_ANKLESNARE.h"
#include "Skills/SK_HT_BEASTBANE.h"
#include "Skills/SK_HT_BLASTMINE.h"
#include "Skills/SK_HT_BLITZBEAT.h"
#include "Skills/SK_HT_CLAYMORETRAP.h"
#include "Skills/SK_HT_DETECTING.h"
#include "Skills/SK_HT_FALCON.h"
#include "Skills/SK_HT_FLASHER.h"
#include "Skills/SK_HT_FREEZINGTRAP.h"
#include "Skills/SK_HT_LANDMINE.h"
#include "Skills/SK_HT_PHANTASMIC.h"
#include "Skills/SK_HT_POWER.h"
#include "Skills/SK_HT_REMOVETRAP.h"
#include "Skills/SK_HT_SANDMAN.h"
#include "Skills/SK_HT_SHOCKWAVE.h"
#include "Skills/SK_HT_SKIDTRAP.h"
#include "Skills/SK_HT_SPRINGTRAP.h"
#include "Skills/SK_HT_STEELCROW.h"
#include "Skills/SK_HT_TALKIEBOX.h"
#include "Skills/SK_ITEM_ENCHANTARMS.h"
#include "Skills/SK_ITM_TOMAHAWK.h"
#include "Skills/SK_KN_AUTOCOUNTER.h"
#include "Skills/SK_KN_BOWLINGBASH.h"
#include "Skills/SK_KN_BRANDISHSPEAR.h"
#include "Skills/SK_KN_CAVALIERMASTERY.h"
#include "Skills/SK_KN_CHARGEATK.h"
#include "Skills/SK_KN_PIERCE.h"
#include "Skills/SK_KN_RIDING.h"
#include "Skills/SK_KN_SPEARBOOMERANG.h"
#include "Skills/SK_KN_SPEARMASTERY.h"
#include "Skills/SK_KN_SPEARSTAB.h"
#include "Skills/SK_KN_TWOHANDQUICKEN.h"
#include "Skills/SK_MC_CARTREVOLUTION.h"
#include "Skills/SK_MC_CHANGECART.h"
#include "Skills/SK_MC_DISCOUNT.h"
#include "Skills/SK_MC_IDENTIFY.h"
#include "Skills/SK_MC_INCCARRY.h"
#include "Skills/SK_MC_LOUD.h"
#include "Skills/SK_MC_MAMMONITE.h"
#include "Skills/SK_MC_OVERCHARGE.h"
#include "Skills/SK_MC_PUSHCART.h"
#include "Skills/SK_MC_VENDING.h"
#include "Skills/SK_MG_COLDBOLT.h"
#include "Skills/SK_MG_ENERGYCOAT.h"
#include "Skills/SK_MG_FIREBALL.h"
#include "Skills/SK_MG_FIREBOLT.h"
#include "Skills/SK_MG_FIREWALL.h"
#include "Skills/SK_MG_FROSTDIVER.h"
#include "Skills/SK_MG_LIGHTNINGBOLT.h"
#include "Skills/SK_MG_NAPALMBEAT.h"
#include "Skills/SK_MG_SAFETYWALL.h"
#include "Skills/SK_MG_SIGHT.h"
#include "Skills/SK_MG_SOULSTRIKE.h"
#include "Skills/SK_MG_SRECOVERY.h"
#include "Skills/SK_MG_STONECURSE.h"
#include "Skills/SK_MG_THUNDERSTORM.h"
#include "Skills/SK_NJ_BAKUENRYU.h"
#include "Skills/SK_NJ_BUNSINJYUTSU.h"
#include "Skills/SK_NJ_HUUJIN.h"
#include "Skills/SK_NJ_HUUMA.h"
#include "Skills/SK_NJ_HYOUSENSOU.h"
#include "Skills/SK_NJ_HYOUSYOURAKU.h"
#include "Skills/SK_NJ_ISSEN.h"
#include "Skills/SK_NJ_KAENSIN.h"
#include "Skills/SK_NJ_KAMAITACHI.h"
#include "Skills/SK_NJ_KASUMIKIRI.h"
#include "Skills/SK_NJ_KIRIKAGE.h"
#include "Skills/SK_NJ_KOUENKA.h"
#include "Skills/SK_NJ_KUNAI.h"
#include "Skills/SK_NJ_NEN.h"
#include "Skills/SK_NJ_NINPOU.h"
#include "Skills/SK_NJ_RAIGEKISAI.h"
#include "Skills/SK_NJ_SHADOWJUMP.h"
#include "Skills/SK_NJ_SUITON.h"
#include "Skills/SK_NJ_SYURIKEN.h"
#include "Skills/SK_NJ_TATAMIGAESHI.h"
#include "Skills/SK_NJ_TOBIDOUGU.h"
#include "Skills/SK_NJ_UTSUSEMI.h"
#include "Skills/SK_NJ_ZENYNAGE.h"
#include "Skills/SK_NV_BASIC.h"
#include "Skills/SK_NV_FIRSTAID.h"
#include "Skills/SK_NV_TRICKDEAD.h"
#include "Skills/SK_PR_ASPERSIO.h"
#include "Skills/SK_PR_BENEDICTIO.h"
#include "Skills/SK_PR_GLORIA.h"
#include "Skills/SK_PR_IMPOSITIO.h"
#include "Skills/SK_PR_KYRIE.h"
#include "Skills/SK_PR_LEXAETERNA.h"
#include "Skills/SK_PR_LEXDIVINA.h"
#include "Skills/SK_PR_MACEMASTERY.h"
#include "Skills/SK_PR_MAGNIFICAT.h"
#include "Skills/SK_PR_MAGNUS.h"
#include "Skills/SK_PR_REDEMPTIO.h"
#include "Skills/SK_PR_SANCTUARY.h"
#include "Skills/SK_PR_SLOWPOISON.h"
#include "Skills/SK_PR_STRECOVERY.h"
#include "Skills/SK_PR_SUFFRAGIUM.h"
#include "Skills/SK_PR_TURNUNDEAD.h"
#include "Skills/SK_SM_AUTOBERSERK.h"
#include "Skills/SK_SM_BASH.h"
#include "Skills/SK_SM_ENDURE.h"
#include "Skills/SK_SM_FATALBLOW.h"
#include "Skills/SK_SM_MAGNUM.h"
#include "Skills/SK_SM_MOVINGRECOVERY.h"
#include "Skills/SK_SM_PROVOKE.h"
#include "Skills/SK_SM_RECOVERY.h"
#include "Skills/SK_SM_SELFPROVOKE.h"
#include "Skills/SK_SM_SWORD.h"
#include "Skills/SK_SM_TWOHAND.h"
#include "Skills/SK_TF_BACKSLIDING.h"
#include "Skills/SK_TF_DETOXIFY.h"
#include "Skills/SK_TF_DOUBLE.h"
#include "Skills/SK_TF_HIDING.h"
#include "Skills/SK_TF_MISS.h"
#include "Skills/SK_TF_PICKSTONE.h"
#include "Skills/SK_TF_POISON.h"
#include "Skills/SK_TF_SPRINKLESAND.h"
#include "Skills/SK_TF_STEAL.h"
#include "Skills/SK_TF_THROWSTONE.h"
#include "Skills/SK_WZ_EARTHSPIKE.h"
#include "Skills/SK_WZ_ESTIMATION.h"
#include "Skills/SK_WZ_FIREPILLAR.h"
#include "Skills/SK_WZ_FROSTNOVA.h"
#include "Skills/SK_WZ_HEAVENDRIVE.h"
#include "Skills/SK_WZ_ICEWALL.h"
#include "Skills/SK_WZ_JUPITEL.h"
#include "Skills/SK_WZ_METEOR.h"
#include "Skills/SK_WZ_QUAGMIRE.h"
#include "Skills/SK_WZ_SIGHTBLASTER.h"
#include "Skills/SK_WZ_SIGHTRASHER.h"
#include "Skills/SK_WZ_STORMGUST.h"
#include "Skills/SK_WZ_VERMILION.h"
#include "Skills/SK_WZ_WATERBALL.h"

extern int g_Free_Server;
extern int g_teleportSPCost;

#include "AegisChanges.h"

// OFFSET: 0x006509B5
// FUNCTION: fn_14152
CSkillTypeInfo::CSkillTypeInfo()
{
	m_attackRange = 1;
	m_referSKRNG = 0;
	m_pattern = 0;
	m_flag = 0;
	m_property = 0;
	m_isEventSkill = 0;
	m_dispel = 0;
	m_joblevel = 0;
	m_joblevel_ValidJob = 0;
	m_GNDRange = 0;
	memset(m_singlePostDelay, 0, sizeof(m_singlePostDelay));
	memset(m_globalPostDelay, 0, sizeof(m_globalPostDelay));
	memset(m_castFixedDelay, 0, sizeof(m_castFixedDelay));
	memset(m_castStatDelay, 0, sizeof(m_castStatDelay));
	_snprintf_s(m_name, sizeof(m_name), _TRUNCATE, "unknown");
}

// OFFSET: 0x00658EC7
// FUNCTION: fn_14556
void CSkillTypeInfo::SetType(int type)
{
	m_type = type;
}

#include "../shared/ThreadText.h"

// 0x658e18: a flag the script or a skill adds. The text: SKFLAG_EF_WARNING_PLANE is only for skills of the types TOGROUND
// and TOME, set the SkillType first
// OFFSET: 0x00658E18
// FUNCTION: fn_14553
void CSkillTypeInfo::AddFlag(unsigned long flag)
{
	if (flag == 0x800 && m_type != 2 && m_type != 4)
	{
		MessageBoxA(NULL, ThreadText(" [SkillSpecial.sc] %s\n SKFLAG_EF_WARNING_PLANE \xB4\xC2 TGROUND \xBF\xCD TOME \xC5\xB8\xC0\xD4\xC0\xC7 \xBD\xBA\xC5\xB3\xBF\xA1\xB8\xB8 \xC0\xFB\xBF\xEB\xC7\xD2 \xBC\xF6 \xC0\xD6\xBD\xC0\xB4\xCF\xB4\xD9.\n \xB9\xDD\xB5\xE5\xBD\xC3 SkillType \xB8\xED\xB7\xC9\xBE\xEE\xC0\xBB \xB8\xD5\xC0\xFA \xBB\xE7\xBF\xEB\xC7\xD8\xBE\xDF \xC7\xD5\xB4\xCF\xB4\xD9.\n ( SKFLAG_EF_WARNING_PLANE can only be applied to skills of type TGROUND and TOME.\n    Be sure to use the SkillType command first. ) ", GetName()), "Eror", MB_OK);
		exit(0);
	}
	m_flag |= flag;
}

// OFFSET: 0x00658E6A
// FUNCTION: fn_14554
void CSkillTypeInfo::SetName(const char* name)
{
	memcpy_s(m_name, sizeof(m_name), name, sizeof(m_name));
	m_name[sizeof(m_name) - 1] = '\0';
}

// OFFSET: 0x006528AC
// FUNCTION: fn_14373
int CSkillTypeInfo::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	if (MsgID == 9)
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_LEVELUP, receiver, 0, 0, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x00650A97
// FUNCTION: fn_14157
unsigned long CSkillTypeInfo::GetProperty()
{
	return m_property;
}

// OFFSET: 0x00658EB7
// FUNCTION: fn_14555
void CSkillTypeInfo::SetProperty(unsigned long property)
{
	m_property = property;
}

// OFFSET: 0x0065289F
// FUNCTION: fn_14372
bool CSkillTypeInfo::IsEnableIgnoreMagicImmune(int skLevel)
{
	if (m_pattern == 2)
		return false;
	return true;
}

// OFFSET: 0x00403832
// FUNCTION: fn_00180
int CSkillTypeInfo::IsAvailableJob(short job)
{
	return 0;
}

// OFFSET: 0x00652063
// FUNCTION: fn_14318
void SK_NV_BASIC::Init()
{
	m_SKID = SKID_NV_BASIC;
	this->SetType(0);
}

// OFFSET: 0x00657390
// FUNCTION: fn_14509
int SK_NV_BASIC::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_REQ_EXCHANGE_ITEM:
		if (skLevel >= 1)
			return 1;
		break;
	case SM_REQ_EMOTION:
		if (skLevel >= 2)
			return 1;
		break;
	case SM_REQ_SIT:
		if (skLevel >= 3)
			return 1;
		break;
	case SM_REQ_CHATROOM:
		if (skLevel >= 4)
			return 1;
		break;
	case SM_REQ_MAKEPARTY:
		if (skLevel >= 7)
			return 1;
		break;
	case SM_REQ_PK:
		if (skLevel >= 8)
			return 1;
		break;
	case SM_REQ_GIVE_MANNERPOINT:
		if (skLevel >= 9)
			return 1;
		break;
	case SM_JOINPARTY:
		if (skLevel >= 5)
			return 1;
	case SM_USE_SKILL:  // 0x657390
		if (skLevel >= 6)
			sender->SetEffective(EFST_KAFRA_STORE, 9999, 1, 0, 0, 0);
		break;
		return 0;
	case SM_RESET_SKILL:
		sender->ResetEffective(EFST_KAFRA_STORE, 0);
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00652075
// FUNCTION: fn_14319
void SK_NV_FIRSTAID::Init()
{
	m_SKID = SKID_NV_FIRSTAID;
	this->SetType(4);
	m_isEventSkill = 1;
}

// OFFSET: 0x00657469
// FUNCTION: fn_14510
int SK_NV_FIRSTAID::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 5;
		data.data2 = 0;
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

// OFFSET: 0x00652097
// FUNCTION: fn_14320
void SK_NV_TRICKDEAD::Init()
{
	m_SKID = SKID_NV_TRICKDEAD;
	this->SetType(4);
	m_isEventSkill = 1;
}

// FOLDED: fn_14377
int SK_NV_TRICKDEAD::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065244D
// FUNCTION: fn_14346
void SK_SM_SWORD::Init()
{
	m_SKID = SKID_SM_SWORD;
	this->SetType(0);
}

// FOLDED: fn_14439
int SK_SM_SWORD::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GET_PLUSATTPOWER:
		return skLevel * 4;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065245F
// FUNCTION: fn_14347
void SK_SM_TWOHAND::Init()
{
	m_SKID = SKID_SM_TWOHAND;
	this->SetType(0);
}

// FOLDED: fn_14439
int SK_SM_TWOHAND::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GET_PLUSATTPOWER:
		return skLevel * 4;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00652427
// FUNCTION: fn_14344
void SK_SM_RECOVERY::Init()
{
	m_SKID = SKID_SM_RECOVERY;
	this->SetType(0);
}

// OFFSET: 0x00658136
// FUNCTION: fn_14531
int SK_SM_RECOVERY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		int amount = skLevel * 5;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_HP_PLUS, 0, 10000, amount, MSGpar::CVar());
		break;
	}
	case SM_LEVEL_UP:
	{
		int amount = (skLevel + 1) * 5;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_HP_PLUS, receiver, 10000, amount, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00652365
// FUNCTION: fn_14338
void SK_SM_BASH::Init()
{
	m_attackRange = 1;
	m_SKID = SKID_SM_BASH;
	this->SetType(1);
	m_pattern = 1;
}

// OFFSET: 0x00657E41
// FUNCTION: fn_14526
int SK_SM_BASH::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 30 + 100;
		data.data2 = (skLevel + 20) * 5;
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

// OFFSET: 0x0065240B
// FUNCTION: fn_14343
void SK_SM_PROVOKE::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_SM_PROVOKE;
	this->SetType(1);
}

// OFFSET: 0x00658074
// FUNCTION: fn_14530
int SK_SM_PROVOKE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 34) * 3;
		data.data2 = (19 - skLevel) * 5;
		data.data3 = 30000;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		return (skLevel + 34) * 3;
	case SM_GETINFO_SKILL1:
		return (19 - skLevel) * 5;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x006523C0
// FUNCTION: fn_14341
void SK_SM_MAGNUM::Init()
{
	m_SKID = SKID_SM_MAGNUM;
	this->SetType(4);
	SetProperty(PROPERTY_FIRE);
	m_pattern = 1;
}

// OFFSET: 0x00657FB1
// FUNCTION: fn_14529
int SK_SM_MAGNUM::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 5) * 20;
		data.data2 = data.data1 - 50;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_2, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		return 20 - (skLevel - 1) / 2;
	case SM_GETINFO_SKILL1:
		return (skLevel + 10) * 10;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065238C
// FUNCTION: fn_14339
void SK_SM_ENDURE::Init()
{
	m_SKID = SKID_SM_ENDURE;
	this->SetType(4);
}

// OFFSET: 0x00657EDC
// FUNCTION: fn_14527
int SK_SM_ENDURE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 3000 + 7000;
		data.data2 = skLevel;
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

// OFFSET: 0x006523E9
// FUNCTION: fn_14342
void SK_SM_MOVINGRECOVERY::Init()
{
	m_SKID = SKID_SM_MOVINGRECOVERY;
	this->SetType(0);
	m_isEventSkill = 1;
}

// FOLDED: fn_14412
int SK_SM_MOVINGRECOVERY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x0065239E
// FUNCTION: fn_14340
void SK_SM_FATALBLOW::Init()
{
	m_SKID = SKID_SM_FATALBLOW;
	this->SetType(0);
	m_isEventSkill = 1;
}

// OFFSET: 0x00657F79
// FUNCTION: fn_14528
int SK_SM_FATALBLOW::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GETINFO_SKILL:
		if (skLevel <= 5)
			return 0;
		return (skLevel - 5) * 50;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00652343
// FUNCTION: fn_14337
void SK_SM_AUTOBERSERK::Init()
{
	m_SKID = SKID_SM_AUTOBERSERK;
	this->SetType(4);
	m_isEventSkill = 1;
}

// OFFSET: 0x00652AB2
// FUNCTION: fn_14377
int SK_SM_AUTOBERSERK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00651C5B
// FUNCTION: fn_14292
void SK_MG_SRECOVERY::Init()
{
	m_SKID = SKID_MG_SRECOVERY;
	this->SetType(0);
}

// OFFSET: 0x0065640E
// FUNCTION: fn_14484
int SK_MG_SRECOVERY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		int amount = skLevel * 3;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SP_PLUS, 0, 10000, amount, MSGpar::CVar());
		break;
	}
	case SM_LEVEL_UP:
	{
		int amount = (skLevel + 1) * 3;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SP_PLUS, receiver, 10000, amount, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00651C09
// FUNCTION: fn_14290
void SK_MG_SIGHT::Init()
{
	m_SKID = SKID_MG_SIGHT;
	this->SetType(4);
	SetProperty(PROPERTY_FIRE);
}

// OFFSET: 0x006562EA
// FUNCTION: fn_14482
int SK_MG_SIGHT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 10000;
		data.data2 = 3;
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

// OFFSET: 0x00651BAD
// FUNCTION: fn_14288
void SK_MG_NAPALMBEAT::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_MG_NAPALMBEAT;
	this->SetType(1);
	SetProperty(PROPERTY_TELEKINESIS);
	m_pattern = 2;
}

// OFFSET: 0x006561AF
// FUNCTION: fn_14480
int SK_MG_NAPALMBEAT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 7) * 10;
		data.data2 = 0;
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

// OFFSET: 0x00651BE0
// FUNCTION: fn_14289
void SK_MG_SAFETYWALL::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_MG_SAFETYWALL;
	this->SetType(2);
	SetProperty(PROPERTY_TELEKINESIS);
}

// OFFSET: 0x00656245
// FUNCTION: fn_14481
int SK_MG_SAFETYWALL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = skLevel + 1;
		data.data4 = skLevel * 5000;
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

// OFFSET: 0x00651C28
// FUNCTION: fn_14291
void SK_MG_SOULSTRIKE::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_MG_SOULSTRIKE;
	this->SetType(1);
	SetProperty(PROPERTY_TELEKINESIS);
	m_pattern = 2;
}

// OFFSET: 0x0065637C
// FUNCTION: fn_14483
int SK_MG_SOULSTRIKE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 0;
		data.data2 = 0;
		data.data3 = (skLevel + 1) / 2;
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

// OFFSET: 0x00651A59
// FUNCTION: fn_14281
void SK_MG_COLDBOLT::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_MG_COLDBOLT;
	this->SetType(1);
	SetProperty(PROPERTY_WATER);
	m_pattern = 2;
}

// OFFSET: 0x00655EA3
// FUNCTION: fn_14475
int SK_MG_COLDBOLT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 0;
		data.data2 = 0;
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

// OFFSET: 0x00651B47
// FUNCTION: fn_14286
void SK_MG_FROSTDIVER::Init()
{
	m_attackRange = 9;
	m_pattern = 2;
	m_SKID = SKID_MG_FROSTDIVER;
	this->SetType(1);
	SetProperty(PROPERTY_WATER);
}

// OFFSET: 0x00656112
// FUNCTION: fn_14479
int SK_MG_FROSTDIVER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 30 + 350;
		data.data2 = skLevel * 3000;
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

// OFFSET: 0x00651C6D
// FUNCTION: fn_14293
void SK_MG_STONECURSE::Init()
{
	m_attackRange = 2;
	m_pattern = 2;
	m_SKID = SKID_MG_STONECURSE;
	this->SetType(1);
	SetProperty(PROPERTY_GROUND);
}

// OFFSET: 0x00656474
// FUNCTION: fn_14485
int SK_MG_STONECURSE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 5) * 40;
		data.data2 = 0;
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

// OFFSET: 0x00651AE1
// FUNCTION: fn_14284
void SK_MG_FIREBOLT::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_MG_FIREBOLT;
	this->SetType(1);
	SetProperty(PROPERTY_FIRE);
	m_pattern = 2;
}

// FOLDED: fn_14475
int SK_MG_FIREBOLT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 0;
		data.data2 = 0;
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

// OFFSET: 0x00651AAE
// FUNCTION: fn_14283
void SK_MG_FIREBALL::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_MG_FIREBALL;
	this->SetType(1);
	SetProperty(PROPERTY_FIRE);
	m_pattern = 2;
}

// OFFSET: 0x00655FBF
// FUNCTION: fn_14477
int SK_MG_FIREBALL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 7) * 20;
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

// OFFSET: 0x00651B14
// FUNCTION: fn_14285
void SK_MG_FIREWALL::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_MG_FIREWALL;
	this->SetType(2);
	SetProperty(PROPERTY_FIRE);
	m_pattern = 2;
}

// OFFSET: 0x0065606C
// FUNCTION: fn_14478
int SK_MG_FIREWALL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 0;
		data.data4 = (skLevel + 4) * 1000;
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

// OFFSET: 0x00651B7A
// FUNCTION: fn_14287
void SK_MG_LIGHTNINGBOLT::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_MG_LIGHTNINGBOLT;
	this->SetType(1);
	SetProperty(PROPERTY_WIND);
	m_pattern = 2;
}

// FOLDED: fn_14475
int SK_MG_LIGHTNINGBOLT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 0;
		data.data2 = 0;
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

// OFFSET: 0x00651C9D
// FUNCTION: fn_14294
void SK_MG_THUNDERSTORM::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_MG_THUNDERSTORM;
	this->SetType(2);
	SetProperty(PROPERTY_WIND);
	m_pattern = 2;
	m_GNDRange = 2;
}

// OFFSET: 0x00656504
// FUNCTION: fn_14486
int SK_MG_THUNDERSTORM::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 80;
		data.data4 = skLevel;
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

// OFFSET: 0x00651A8C
// FUNCTION: fn_14282
void SK_MG_ENERGYCOAT::Init()
{
	m_SKID = SKID_MG_ENERGYCOAT;
	this->SetType(4);
	m_isEventSkill = 1;
}

// OFFSET: 0x00655F32
// FUNCTION: fn_14476
int SK_MG_ENERGYCOAT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 300000;
		data.data2 = 0;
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

// OFFSET: 0x00650DA6
// FUNCTION: fn_14180
void SK_AL_DP::Init()
{
	m_SKID = SKID_AL_DP;
	this->SetType(0);
}

// OFFSET: 0x0065322E
// FUNCTION: fn_14391
int SK_AL_DP::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
		if (skLevel == 0)
		{
			int plusDefPower = 0;
			sender->GetParameterValue(VAR_PLUSDEFPOWERINACOLYTE, plusDefPower);
			sender->UpdateParameterValue(VAR_PLUSDEFPOWERINACOLYTE, -plusDefPower);
		}
		else
		{
			int level;
			sender->GetParameterValue(VAR_CLEVEL, level);
			float plusDefPower = (level / 25.0f + 3.0f) * skLevel + 0.5f;
			sender->UpdateParameterValue(VAR_PLUSDEFPOWERINACOLYTE, (int)plusDefPower);
		}
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00650D94
// FUNCTION: fn_14179
void SK_AL_DEMONBANE::Init()
{
	m_SKID = SKID_AL_DEMONBANE;
	this->SetType(0);
}

// OFFSET: 0x006531CE
// FUNCTION: fn_14390
int SK_AL_DEMONBANE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GET_PLUSATTPOWER:
	{
		int level;
		sender->GetParameterValue(VAR_CLEVEL, level);
		float plusATK = (level / 20.0f + 3.0f) * skLevel;
		return (int)plusATK;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00650EA2
// FUNCTION: fn_14186
void SK_AL_RUWACH::Init()
{
	m_SKID = SKID_AL_RUWACH;
	this->SetType(4);
	SetProperty(PROPERTY_SAINT);
	m_pattern = 2;
	m_attackRange = 10;
}

// OFFSET: 0x0065353B
// FUNCTION: fn_14396
int SK_AL_RUWACH::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 145;
		data.data2 = 2;
		data.data3 = 10000;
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

// OFFSET: 0x00650E6F
// FUNCTION: fn_14185
void SK_AL_PNEUMA::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_AL_PNEUMA;
	this->SetType(2);
	SetProperty(PROPERTY_SAINT);
	m_GNDRange = 1;
}

// OFFSET: 0x0065349B
// FUNCTION: fn_14395
int SK_AL_PNEUMA::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 0;
		data.data4 = 10000;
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

// OFFSET: 0x00650ED5
// FUNCTION: fn_14187
void SK_AL_TELEPORT::Init()
{
	m_SKID = SKID_AL_TELEPORT;
	this->SetType(4);
	SetProperty(PROPERTY_SAINT);
}

// OFFSET: 0x006535CF
// FUNCTION: fn_14397
int SK_AL_TELEPORT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel;
		data.data2 = 0;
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

// OFFSET: 0x00650A9E
// FUNCTION: fn_14158
short SK_AL_TELEPORT::GetSPCost(short level)
{
	if (g_Free_Server == 1)
		return g_teleportSPCost;
	return 11 - level;
}

// OFFSET: 0x00650EF4
// FUNCTION: fn_14188
void SK_AL_WARP::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_AL_WARP;
	this->SetType(2);
	SetProperty(PROPERTY_SAINT);
}

// OFFSET: 0x00653659
// FUNCTION: fn_14398
int SK_AL_WARP::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = (skLevel + 1) * 5000;
		data.data4 = 8;
		data.data5 = targetID;
		data.data6 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		return skLevel - 1;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00650DB8
// FUNCTION: fn_14181
void SK_AL_HEAL::Init()
{
	m_attackRange = 9;
	m_pattern = 2;
	m_SKID = SKID_AL_HEAL;
	this->SetType(16);
	SetProperty(PROPERTY_SAINT);
}

// OFFSET: 0x00650A51
// FUNCTION: fn_14153
int SK_AL_HEAL::GetHealPercent(const int level) const
{
	return level * 25;
}

// OFFSET: 0x006532C5
// FUNCTION: fn_14392
int SK_AL_HEAL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = this->GetHealPercent(skLevel);
		data.data2 = 0;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		return this->GetHealPercent(skLevel);
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00650E3C
// FUNCTION: fn_14184
void SK_AL_INCAGI::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_AL_INCAGI;
	this->SetType(16);
	SetProperty(PROPERTY_SAINT);
	m_pattern = 2;
}

// OFFSET: 0x006533FD
// FUNCTION: fn_14394
int SK_AL_INCAGI::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) * 20000;
		data.data2 = 15;
		data.data3 = 25;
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

// OFFSET: 0x00650D61
// FUNCTION: fn_14178
void SK_AL_DECAGI::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_AL_DECAGI;
	this->SetType(1);
	SetProperty(PROPERTY_SAINT);
	m_pattern = 2;
}

// OFFSET: 0x0065312F
// FUNCTION: fn_14389
int SK_AL_DECAGI::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = -2 - skLevel;
		data.data2 = (skLevel + 3) * 10000;
		data.data3 = -25;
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

// OFFSET: 0x00650E2A
// FUNCTION: fn_14183
void SK_AL_HOLYWATER::Init()
{
	m_SKID = SKID_AL_HOLYWATER;
	this->SetType(4);
}

// FOLDED: fn_14377
int SK_AL_HOLYWATER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00650D0F
// FUNCTION: fn_14176
void SK_AL_CRUCIS::Init()
{
	m_SKID = SKID_AL_CRUCIS;
	this->SetType(4);
	SetProperty(PROPERTY_SAINT);
}

// OFFSET: 0x0065300F
// FUNCTION: fn_14387
int SK_AL_CRUCIS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 4 + 10;
		data.data2 = skLevel * 4 + 25;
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

// OFFSET: 0x00650CBD
// FUNCTION: fn_14174
void SK_AL_ANGELUS::Init()
{
	m_SKID = SKID_AL_ANGELUS;
	this->SetType(4);
	SetProperty(PROPERTY_SAINT);
}

// OFFSET: 0x00652ED7
// FUNCTION: fn_14385
int SK_AL_ANGELUS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 20) * 5;
		data.data2 = skLevel * 30000;
		data.data3 = skLevel * 50;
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

// OFFSET: 0x00650CDC
// FUNCTION: fn_14175
void SK_AL_BLESSING::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_AL_BLESSING;
	this->SetType(16);
	SetProperty(PROPERTY_SAINT);
	m_pattern = 2;
}

// OFFSET: 0x00652F71
// FUNCTION: fn_14386
int SK_AL_BLESSING::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel;
		data.data2 = (skLevel + 2) * 20000;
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

// OFFSET: 0x00650D2E
// FUNCTION: fn_14177
void SK_AL_CURE::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_AL_CURE;
	this->SetType(16);
	SetProperty(PROPERTY_SAINT);
	m_pattern = 2;
}

// FOLDED: fn_14388
int SK_AL_CURE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00650DEB
// FUNCTION: fn_14182
void SK_AL_HOLYLIGHT::Init()
{
	m_SKID = SKID_AL_HOLYLIGHT;
	this->SetType(1);
	SetProperty(PROPERTY_SAINT);
	m_attackRange = 9;
	m_pattern = 2;
	m_isEventSkill = 1;
}

// OFFSET: 0x00653369
// FUNCTION: fn_14393
int SK_AL_HOLYLIGHT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 125;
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

// OFFSET: 0x006519B4
// FUNCTION: fn_14275
void SK_MC_INCCARRY::Init()
{
	m_SKID = SKID_MC_INCCARRY;
	this->SetType(0);
}

// OFFSET: 0x00655C58
// FUNCTION: fn_14469
int SK_MC_INCCARRY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_INCCARRY, receiver, targetID, skLevel * 2000, MSGpar::CVar());
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00651986
// FUNCTION: fn_14273
void SK_MC_DISCOUNT::Init()
{
	m_SKID = SKID_MC_DISCOUNT;
	this->SetType(0);
}

// OFFSET: 0x00655BCF
// FUNCTION: fn_14467
int SK_MC_DISCOUNT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GETINFO_SKILL:
	{
		if (skLevel <= 0)
			return 100;
		return max(95 - skLevel * 2, 76);
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00651A0F
// FUNCTION: fn_14278
void SK_MC_OVERCHARGE::Init()
{
	m_SKID = SKID_MC_OVERCHARGE;
	this->SetType(0);
}

// OFFSET: 0x00655DA8
// FUNCTION: fn_14472
int SK_MC_OVERCHARGE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GETINFO_SKILL:
	{
		if (skLevel <= 0)
			return 100;
		return min(skLevel * 2 + 105, 124);
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00651A21
// FUNCTION: fn_14279
void SK_MC_PUSHCART::Init()
{
	m_attackRange = 1;
	m_SKID = SKID_MC_PUSHCART;
	this->SetType(0);
}

// OFFSET: 0x00655DED
// FUNCTION: fn_14473
int SK_MC_PUSHCART::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GETINFO_SKILL:
		return (10 - skLevel) * 5;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00651998
// FUNCTION: fn_14274
void SK_MC_IDENTIFY::Init()
{
	m_attackRange = 1;
	m_SKID = SKID_MC_IDENTIFY;
	this->SetType(4);
}

// OFFSET: 0x00655C14
// FUNCTION: fn_14468
int SK_MC_IDENTIFY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_ITEMIDENTIFY, receiver, targetID, par3, MSGpar::CVar());  // 0x655c38: the SP cost itself
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00651A3D
// FUNCTION: fn_14280
void SK_MC_VENDING::Init()
{
	m_attackRange = 1;
	m_SKID = SKID_MC_VENDING;
	this->SetType(4);
}

// OFFSET: 0x00655E20
// FUNCTION: fn_14474
int SK_MC_VENDING::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_VENDING data;
		data.data1 = skLevel + 2;
		data.data2 = par3;
		data.data3 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_VENDING, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x006519E8
// FUNCTION: fn_14277
void SK_MC_MAMMONITE::Init()
{
	m_attackRange = 1;
	m_SKID = SKID_MC_MAMMONITE;
	this->SetType(1);
	m_pattern = 1;
}

// OFFSET: 0x00655D10
// FUNCTION: fn_14471
int SK_MC_MAMMONITE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) * 50;
		data.data2 = skLevel * 100;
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

// OFFSET: 0x00651935
// FUNCTION: fn_14271
void SK_MC_CARTREVOLUTION::Init()
{
	m_attackRange = 1;
	m_SKID = SKID_MC_CARTREVOLUTION;
	this->SetType(1);
	m_isEventSkill = 1;
	m_pattern = 1;
}

// OFFSET: 0x00655B3D
// FUNCTION: fn_14466
int SK_MC_CARTREVOLUTION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 150;
		data.data2 = 0;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SPATTACKSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00651964
// FUNCTION: fn_14272
void SK_MC_CHANGECART::Init()
{
	m_SKID = SKID_MC_CHANGECART;
	this->SetType(4);
	m_isEventSkill = 1;
}

// FOLDED: fn_14377
int SK_MC_CHANGECART::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x006519C6
// FUNCTION: fn_14276
void SK_MC_LOUD::Init()
{
	m_SKID = SKID_MC_LOUD;
	this->SetType(4);
	m_isEventSkill = 1;
}

// OFFSET: 0x00655CA7
// FUNCTION: fn_14470
int SK_MC_LOUD::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		// 0x655ca7: an operation like the third jobs'
		MSG_TYPE_SKILLDATA data;
		data.SKID = SKID_MC_LOUD;
		data.skLevel = skLevel;
		data.spCost = par3;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00650B52
// FUNCTION: fn_14163
void SK_AC_OWL::Init()
{
	m_attackRange = 1;
	m_SKID = SKID_AC_OWL;
	this->SetType(0);
}

// OFFSET: 0x00652B38
// FUNCTION: fn_14378
int SK_AC_OWL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_OWL, receiver, targetID, skLevel, MSGpar::CVar());
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00650B98
// FUNCTION: fn_14165
void SK_AC_VULTURE::Init()
{
	m_attackRange = 1;
	m_SKID = SKID_AC_VULTURE;
	this->SetType(0);
}

// OFFSET: 0x00652C2C
// FUNCTION: fn_14380
int SK_AC_VULTURE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
		sender->UpdateParameterValue(VAR_BASICHIT, 0);
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_VULTURE, receiver, targetID, skLevel, MSGpar::CVar());
		break;
	case SM_GETINFO_SKILL:
		return skLevel;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00650AF4
// FUNCTION: fn_14160
void SK_AC_CONCENTRATION::Init()
{
	m_SKID = SKID_AC_CONCENTRATION;
	this->SetType(4);
}

// OFFSET: 0x0065296A
// FUNCTION: fn_14375
int SK_AC_CONCENTRATION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel + 2;
		data.data2 = (skLevel + 2) * 20000;
		data.data3 = 3;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		return skLevel + 2;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00650B06
// FUNCTION: fn_14161
void SK_AC_DOUBLE::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_AC_DOUBLE;
	this->SetType(1);
	m_pattern = 1;
}

// OFFSET: 0x00652A17
// FUNCTION: fn_14376
int SK_AC_DOUBLE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 9) * 10;
		data.data2 = 100;
		data.data3 = 2;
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

// OFFSET: 0x00651657
// FUNCTION: fn_14251
void SK_HT_POWER::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_HT_POWER;
	this->SetType(1);
	m_pattern = 1;
}

// OFFSET: 0x006551BC
// FUNCTION: fn_14449
int SK_HT_POWER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 50;
		data.data2 = 100;
		data.data3 = 2;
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

// OFFSET: 0x00650B6E
// FUNCTION: fn_14164
void SK_AC_SHOWER::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_AC_SHOWER;
	this->SetType(2);
	m_pattern = 1;
}

// OFFSET: 0x00652B82
// FUNCTION: fn_14379
int SK_AC_SHOWER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = (skLevel + 15) * 10;
		data.data4 = par3;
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

// OFFSET: 0x00650B30
// FUNCTION: fn_14162
void SK_AC_MAKINGARROW::Init()
{
	m_SKID = SKID_AC_MAKINGARROW;
	this->SetType(4);
	m_isEventSkill = 1;
}

// FOLDED: fn_14377
int SK_AC_MAKINGARROW::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00650ABC
// FUNCTION: fn_14159
void SK_AC_CHARGEARROW::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_AC_CHARGEARROW;
	this->SetType(1);
	m_isEventSkill = 1;
	m_pattern = 1;
	m_dispel = 1;
}

// OFFSET: 0x006528D6
// FUNCTION: fn_14374
int SK_AC_CHARGEARROW::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 150;
		data.data2 = 6;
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

// OFFSET: 0x006524BC
// FUNCTION: fn_14350
void SK_TF_DOUBLE::Init()
{
	m_SKID = SKID_TF_DOUBLE;
	this->SetType(0);
}

// OFFSET: 0x00658239
// FUNCTION: fn_14533
int SK_TF_DOUBLE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GETINFO_SKILL:
		return skLevel * 5;
	case SM_GETINFO_SKILL1:
		return skLevel;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x006524EA
// FUNCTION: fn_14352
void SK_TF_MISS::Init()
{
	m_SKID = SKID_TF_MISS;
	this->SetType(0);
}

// OFFSET: 0x00658302
// FUNCTION: fn_14535
int SK_TF_MISS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
		sender->UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
		sender->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	case SM_GETINFO_SKILL:
		return skLevel * 3;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00652583
// FUNCTION: fn_14356
void SK_TF_STEAL::Init()
{
	m_attackRange = 1;
	m_SKID = SKID_TF_STEAL;
	this->SetType(1);
}

// OFFSET: 0x00658488
// FUNCTION: fn_14538
int SK_TF_STEAL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 6 + 4;
		data.data2 = 0;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		return (skLevel > 0) ? skLevel * 3 + 10 : 0;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x006524CE
// FUNCTION: fn_14351
void SK_TF_HIDING::Init()
{
	m_attackRange = 1;
	m_SKID = SKID_TF_HIDING;
	this->SetType(4);
}

// OFFSET: 0x00658273
// FUNCTION: fn_14534
int SK_TF_HIDING::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065251E
// FUNCTION: fn_14354
void SK_TF_POISON::Init()
{
	m_attackRange = 2;
	m_SKID = SKID_TF_POISON;
	this->SetType(1);
	SetProperty(PROPERTY_POISON);
	m_pattern = 1;
}

// OFFSET: 0x0065835C
// FUNCTION: fn_14536
int SK_TF_POISON::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 40 + 100;
		data.data2 = skLevel * 15;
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

// OFFSET: 0x00652493
// FUNCTION: fn_14349
void SK_TF_DETOXIFY::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_TF_DETOXIFY;
	this->SetType(16);
	SetProperty(PROPERTY_POISON);
}

// FOLDED: fn_14388
int SK_TF_DETOXIFY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00652551
// FUNCTION: fn_14355
void SK_TF_SPRINKLESAND::Init()
{
	m_attackRange = 1;
	m_SKID = SKID_TF_SPRINKLESAND;
	this->SetType(1);
	SetProperty(PROPERTY_GROUND);
	m_isEventSkill = 1;
}

// OFFSET: 0x006583F4
// FUNCTION: fn_14537
int SK_TF_SPRINKLESAND::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 130;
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

// OFFSET: 0x00652471
// FUNCTION: fn_14348
void SK_TF_BACKSLIDING::Init()
{
	m_SKID = SKID_TF_BACKSLIDING;
	this->SetType(4);
	m_isEventSkill = 1;
}

// FOLDED: fn_14377
int SK_TF_BACKSLIDING::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x006524FC
// FUNCTION: fn_14353
void SK_TF_PICKSTONE::Init()
{
	m_SKID = SKID_TF_PICKSTONE;
	this->SetType(4);
	m_isEventSkill = 1;
}

// FOLDED: fn_14377
int SK_TF_PICKSTONE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065259E
// FUNCTION: fn_14357
void SK_TF_THROWSTONE::Init()
{
	m_attackRange = 7;
	m_SKID = SKID_TF_THROWSTONE;
	this->SetType(1);
	m_isEventSkill = 1;
}

// OFFSET: 0x00658533
// FUNCTION: fn_14539
int SK_TF_THROWSTONE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 50;
		data.data2 = 0;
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

// OFFSET: 0x006518E7
// FUNCTION: fn_14268
void SK_KN_SPEARMASTERY::Init()
{
	m_SKID = SKID_KN_SPEARMASTERY;
	this->SetType(0);
}

// FOLDED: fn_14439
int SK_KN_SPEARMASTERY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GET_PLUSATTPOWER:
		return skLevel * 4;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065187B
// FUNCTION: fn_14265
void SK_KN_PIERCE::Init()
{
	m_attackRange = 2;
	m_SKID = SKID_KN_PIERCE;
	this->SetType(1);
	m_pattern = 1;
}

// OFFSET: 0x00655837
// FUNCTION: fn_14461
int SK_KN_PIERCE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 10) * 10;
		data.data2 = (skLevel + 20) * 5;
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

// OFFSET: 0x00651800
// FUNCTION: fn_14262
void SK_KN_BRANDISHSPEAR::Init()
{
	m_attackRange = 2;
	m_SKID = SKID_KN_BRANDISHSPEAR;
	this->SetType(1);
	m_pattern = 1;
	m_dispel = 1;
}

// OFFSET: 0x006556B8
// FUNCTION: fn_14458
int SK_KN_BRANDISHSPEAR::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 5) * 20;
		if (skLevel >= 10)
			data.data2 = 5;
		else if (skLevel >= 7)
			data.data2 = 4;
		else if (skLevel >= 4)
			data.data2 = 3;
		else
			data.data2 = 2;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SPATTACKSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x006518F9
// FUNCTION: fn_14269
void SK_KN_SPEARSTAB::Init()
{
	m_attackRange = 4;
	m_SKID = SKID_KN_SPEARSTAB;
	this->SetType(1);
	m_pattern = 1;
}

// OFFSET: 0x00655A07
// FUNCTION: fn_14464
int SK_KN_SPEARSTAB::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 5) * 20;
		data.data2 = m_attackRange;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SPATTACKSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x006518B7
// FUNCTION: fn_14267
void SK_KN_SPEARBOOMERANG::Init()
{
	m_attackRange = 1;
	m_SKID = SKID_KN_SPEARBOOMERANG;
	this->SetType(1);
	SetProperty(PROPERTY_NOTHING);
	m_pattern = 1;
}

// OFFSET: 0x0065596C
// FUNCTION: fn_14463
int SK_KN_SPEARBOOMERANG::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTACKSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00651923
// FUNCTION: fn_14270
void SK_KN_TWOHANDQUICKEN::Init()
{
	m_SKID = SKID_KN_TWOHANDQUICKEN;
	this->SetType(4);
}

// OFFSET: 0x00655AA8
// FUNCTION: fn_14465
int SK_KN_TWOHANDQUICKEN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 30;
		data.data2 = skLevel * 30000;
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

// OFFSET: 0x006517EE
// FUNCTION: fn_14261
void SK_KN_AUTOCOUNTER::Init()
{
	m_SKID = SKID_KN_AUTOCOUNTER;
	this->SetType(4);
}

// OFFSET: 0x00655629
// FUNCTION: fn_14457
int SK_KN_AUTOCOUNTER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 400;
		data.data2 = 0;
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


// OFFSET: 0x006518A5
// FUNCTION: fn_14266
void SK_KN_RIDING::Init()
{
	m_SKID = SKID_KN_RIDING;
	this->SetType(0);
}

// OFFSET: 0x006558D2
// FUNCTION: fn_14462
int SK_KN_RIDING::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 0;
		data.data4 = 0;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_REQ_SIT:
		if (skLevel >= 1)
			return 1;
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00651830
// FUNCTION: fn_14263
void SK_KN_CAVALIERMASTERY::Init()
{
	m_SKID = SKID_KN_CAVALIERMASTERY;
	this->SetType(0);
}

// OFFSET: 0x00655778
// FUNCTION: fn_14459
int SK_KN_CAVALIERMASTERY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
		sender->UpdateParameterValue(VAR_ASPD, 0);
		break;
	case SM_GETINFO_SKILL:
		return (skLevel * 5 + 25) * 2;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00651842
// FUNCTION: fn_14264
void SK_KN_CHARGEATK::Init()
{
	m_SKID = SKID_KN_CHARGEATK;
	this->SetType(1);
	m_isEventSkill = 1;
	m_flag |= 8;
	m_attackRange = 14;
	m_pattern = 1;
}

// OFFSET: 0x006557C1
// FUNCTION: fn_14460
int SK_KN_CHARGEATK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	if (MsgID == SM_USE_SKILL)
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTACKSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
	}
	return 0;
}

// OFFSET: 0x006521DF
// FUNCTION: fn_14328
void SK_PR_MACEMASTERY::Init()
{
	m_SKID = SKID_PR_MACEMASTERY;
	this->SetType(0);
}

// OFFSET: 0x0065793E
// FUNCTION: fn_14518
int SK_PR_MACEMASTERY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GET_PLUSATTPOWER:
		return skLevel * 3;
	case SM_USE_SKILL:  // 0x65793e
		sender->SetEffective(EFST_MACEMASTERY_EQUIPPED, 9999, skLevel * 10, 0, 0, 0);
		break;
	case SM_RESET_SKILL:
		sender->ResetEffective(EFST_MACEMASTERY_EQUIPPED, 0);
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065213E
// FUNCTION: fn_14324
void SK_PR_IMPOSITIO::Init()
{
	m_SKID = SKID_PR_IMPOSITIO;
	this->SetType(4);
}

// OFFSET: 0x006576D6
// FUNCTION: fn_14514
int SK_PR_IMPOSITIO::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 5;
		data.data2 = 120000;
		data.data3 = 15;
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

// OFFSET: 0x006522FE
// FUNCTION: fn_14335
void SK_PR_SUFFRAGIUM::Init()
{
	m_SKID = SKID_PR_SUFFRAGIUM;
	this->SetType(4);
}

// OFFSET: 0x00657CEF
// FUNCTION: fn_14524
int SK_PR_SUFFRAGIUM::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
		if (skLevel >= 1 && skLevel <= 3)
		{
			MSG_TYPE4_FIVEDWORD data;
			int table[3][2] = { { 10, 60 }, { 15, 60 }, { 20, 60 } };
			data.data1 = table[skLevel - 1][0];
			data.data2 = table[skLevel - 1][1] * 1000;
			data.data3 = 16;
			data.data4 = par3;
			data.data5 = skLevel;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		}
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x006520B9
// FUNCTION: fn_14321
void SK_PR_ASPERSIO::Init()
{
	m_attackRange = 9;
	m_pattern = 2;
	m_SKID = SKID_PR_ASPERSIO;
	this->SetType(16);
	SetProperty(PROPERTY_SAINT);
}

// OFFSET: 0x006574F6
// FUNCTION: fn_14511
int SK_PR_ASPERSIO::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 40;
		data.data2 = (skLevel + 1) * 30000;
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

// OFFSET: 0x006520EC
// FUNCTION: fn_14322
void SK_PR_BENEDICTIO::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_PR_BENEDICTIO;
	this->SetType(2);
	SetProperty(PROPERTY_SAINT);
	m_pattern = 2;
}

// OFFSET: 0x0065758F
// FUNCTION: fn_14512
int SK_PR_BENEDICTIO::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = skLevel * 8 + 4;
		data.data4 = skLevel * 40000;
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

// OFFSET: 0x00652276
// FUNCTION: fn_14332
void SK_PR_SANCTUARY::Init()
{
	m_SKID = SKID_PR_SANCTUARY;
	this->SetType(2);
	m_attackRange = 9;
	m_pattern = 2;
	m_GNDRange = 1;
}

// OFFSET: 0x00657B87
// FUNCTION: fn_14522
int SK_PR_SANCTUARY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = skLevel * 100;
		if (skLevel > 6)
			data.data3 = 777;
		data.data4 = skLevel * 3000 + 1000;
		data.data5 = targetID;
		data.data6 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		return skLevel * 2 + 6;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x006522D4
// FUNCTION: fn_14334
void SK_PR_STRECOVERY::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_PR_STRECOVERY;
	this->SetType(16);
	m_pattern = 2;
}

// FOLDED: fn_14388
int SK_PR_STRECOVERY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x006522AA
// FUNCTION: fn_14333
void SK_PR_SLOWPOISON::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_PR_SLOWPOISON;
	this->SetType(16);
	m_pattern = 2;
}

// OFFSET: 0x00657C5A
// FUNCTION: fn_14523
int SK_PR_SLOWPOISON::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 10000;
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

// OFFSET: 0x00652150
// FUNCTION: fn_14325
void SK_PR_KYRIE::Init()
{
	m_SKID = SKID_PR_KYRIE;
	this->SetType(16);
	m_attackRange = 9;
	SetProperty(PROPERTY_SAINT);
}

// OFFSET: 0x0065776D
// FUNCTION: fn_14515
int SK_PR_KYRIE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) / 2 + 5;
		data.data2 = skLevel * 2 + 10;
		data.data3 = 120000;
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

// OFFSET: 0x006521F1
// FUNCTION: fn_14329
void SK_PR_MAGNIFICAT::Init()
{
	m_SKID = SKID_PR_MAGNIFICAT;
	this->SetType(4);
	SetProperty(PROPERTY_SAINT);
}

// OFFSET: 0x006579AE
// FUNCTION: fn_14519
int SK_PR_MAGNIFICAT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 1;
		data.data2 = (skLevel + 1) * 15000;
		data.data3 = 20;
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

// OFFSET: 0x0065211F
// FUNCTION: fn_14323
void SK_PR_GLORIA::Init()
{
	m_SKID = SKID_PR_GLORIA;
	this->SetType(4);
	SetProperty(PROPERTY_SAINT);
}

// OFFSET: 0x00657638
// FUNCTION: fn_14513
int SK_PR_GLORIA::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 30;
		data.data2 = (skLevel + 1) * 5000;
		data.data3 = 21;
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

// OFFSET: 0x006521AC
// FUNCTION: fn_14327
void SK_PR_LEXDIVINA::Init()
{
	m_attackRange = 5;
	m_SKID = SKID_PR_LEXDIVINA;
	this->SetType(1);
	SetProperty(PROPERTY_SAINT);
	m_pattern = 2;
}

// OFFSET: 0x006578A0
// FUNCTION: fn_14517
int SK_PR_LEXDIVINA::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 0;
		data.data2 = skLevel > 5 ? 60000 : (skLevel + 5) * 5000;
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

// OFFSET: 0x00652310
// FUNCTION: fn_14336
void SK_PR_TURNUNDEAD::Init()
{
	m_attackRange = 5;
	m_SKID = SKID_PR_TURNUNDEAD;
	this->SetType(1);
	SetProperty(PROPERTY_SAINT);
	m_pattern = 2;
}

// OFFSET: 0x00657DAC
// FUNCTION: fn_14525
int SK_PR_TURNUNDEAD::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 10;
		data.data2 = skLevel * 20;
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

// OFFSET: 0x00652179
// FUNCTION: fn_14326
void SK_PR_LEXAETERNA::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_PR_LEXAETERNA;
	this->SetType(1);
	SetProperty(PROPERTY_SAINT);
	m_pattern = 2;
}

// OFFSET: 0x0065780E
// FUNCTION: fn_14516
int SK_PR_LEXAETERNA::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 1;
		data.data2 = 90000;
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

// OFFSET: 0x00652210
// FUNCTION: fn_14330
void SK_PR_MAGNUS::Init()
{
	m_SKID = SKID_PR_MAGNUS;
	this->SetType(2);
	SetProperty(PROPERTY_SAINT);
	m_attackRange = 9;
	m_pattern = 2;
	m_GNDRange = 1;
}

// OFFSET: 0x00657A4C
// FUNCTION: fn_14520
int SK_PR_MAGNUS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = skLevel;
		data.data4 = (skLevel + 4) * 1000;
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

// OFFSET: 0x0065224D
// FUNCTION: fn_14331
void SK_PR_REDEMPTIO::Init()
{
	m_SKID = SKID_PR_REDEMPTIO;
	this->SetType(4);
	m_isEventSkill = 1;
	m_flag |= 4;
}

// OFFSET: 0x00657AFA
// FUNCTION: fn_14521
int SK_PR_REDEMPTIO::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 1;
		data.data2 = 0;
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

// OFFSET: 0x00652627
// FUNCTION: fn_14360
void SK_WZ_FIREPILLAR::Init()
{
	m_SKID = SKID_WZ_FIREPILLAR;
	this->SetType(2);
	SetProperty(PROPERTY_FIRE);
	m_attackRange = 9;
	m_pattern = 2;
	m_GNDRange = 1;
}

// OFFSET: 0x0065865D
// FUNCTION: fn_14541
int SK_WZ_FIREPILLAR::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 0;
		data.data4 = 30000;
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

// OFFSET: 0x006527C9
// FUNCTION: fn_14368
void SK_WZ_SIGHTRASHER::Init()
{
	m_SKID = SKID_WZ_SIGHTRASHER;
	this->SetType(4);
	SetProperty(PROPERTY_FIRE);
	m_pattern = 2;
}

// OFFSET: 0x00658B9C
// FUNCTION: fn_14549
int SK_WZ_SIGHTRASHER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 5) * 20;
		data.data2 = (skLevel + -1) / 2 + 3;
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

// OFFSET: 0x00652725
// FUNCTION: fn_14365
void SK_WZ_METEOR::Init()
{
	m_SKID = SKID_WZ_METEOR;
	SetProperty(PROPERTY_FIRE);
	this->SetType(2);
	m_attackRange = 9;
	m_pattern = 2;
	m_GNDRange = 3;
}

// OFFSET: 0x006589A5
// FUNCTION: fn_14546
int SK_WZ_METEOR::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = skLevel / 2 + 2;
		data.data4 = (skLevel + -1) / 2 + 1;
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

// OFFSET: 0x006526F2
// FUNCTION: fn_14364
void SK_WZ_JUPITEL::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_WZ_JUPITEL;
	this->SetType(1);
	SetProperty(PROPERTY_WIND);
	m_pattern = 2;
}

// OFFSET: 0x00658906
// FUNCTION: fn_14545
int SK_WZ_JUPITEL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = (skLevel + 2) / 2 + 1;
		data.data3 = skLevel + 2;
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

// OFFSET: 0x0065282F
// FUNCTION: fn_14370
void SK_WZ_VERMILION::Init()
{
	m_SKID = SKID_WZ_VERMILION;
	this->SetType(2);
	SetProperty(PROPERTY_WIND);
	m_attackRange = 9;
	m_pattern = 2;
	m_GNDRange = 1;
}

// OFFSET: 0x00658CDB
// FUNCTION: fn_14551
int SK_WZ_VERMILION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	static int ATKPERCENT[10] = { 100, 105, 115, 130, 150, 175, 205, 240, 280, 330 };
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = (skLevel + 4) * 100;
		data.data4 = 20;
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

// OFFSET: 0x0065286C
// FUNCTION: fn_14371
void SK_WZ_WATERBALL::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_WZ_WATERBALL;
	this->SetType(1);
	SetProperty(PROPERTY_WATER);
	m_pattern = 2;
}

// OFFSET: 0x00658D81
// FUNCTION: fn_14552
int SK_WZ_WATERBALL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 30;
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

// OFFSET: 0x00652664
// FUNCTION: fn_14361
void SK_WZ_FROSTNOVA::Init()
{
	m_SKID = SKID_WZ_FROSTNOVA;
	this->SetType(4);
	SetProperty(PROPERTY_WATER1);
	m_attackRange = 9;
	m_pattern = 2;
}

// OFFSET: 0x006586FD
// FUNCTION: fn_14542
int SK_WZ_FROSTNOVA::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		return skLevel * 50 + 330;
	case SM_GETINFO_SKILL1:
		return skLevel * 3000 / 2;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x006526C9
// FUNCTION: fn_14363
void SK_WZ_ICEWALL::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_WZ_ICEWALL;
	this->SetType(2);
	SetProperty(PROPERTY_WATER);
}

// OFFSET: 0x0065885D
// FUNCTION: fn_14544
int SK_WZ_ICEWALL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 300000;
		data.data4 = (skLevel + 1) * 200;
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

// OFFSET: 0x006527F2
// FUNCTION: fn_14369
void SK_WZ_STORMGUST::Init()
{
	m_SKID = SKID_WZ_STORMGUST;
	this->SetType(2);
	SetProperty(PROPERTY_WATER);
	m_attackRange = 9;
	m_pattern = 2;
	m_GNDRange = 1;
}

// OFFSET: 0x00658C39
// FUNCTION: fn_14550
int SK_WZ_STORMGUST::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 1;
		data.data4 = 4500;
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

// OFFSET: 0x006525CA
// FUNCTION: fn_14358
void SK_WZ_EARTHSPIKE::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_WZ_EARTHSPIKE;
	this->SetType(1);
	SetProperty(PROPERTY_GROUND);
	m_pattern = 2;
}

// OFFSET: 0x006585C5
// FUNCTION: fn_14540
int SK_WZ_EARTHSPIKE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 200;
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

// OFFSET: 0x00652697
// FUNCTION: fn_14362
void SK_WZ_HEAVENDRIVE::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_WZ_HEAVENDRIVE;
	this->SetType(2);
	SetProperty(PROPERTY_GROUND);
	m_pattern = 2;
}

// OFFSET: 0x006587B8
// FUNCTION: fn_14543
int SK_WZ_HEAVENDRIVE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 100;
		data.data4 = skLevel;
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

// OFFSET: 0x00652762
// FUNCTION: fn_14366
void SK_WZ_QUAGMIRE::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_WZ_QUAGMIRE;
	this->SetType(2);
	SetProperty(PROPERTY_GROUND);
	m_pattern = 2;
}

// OFFSET: 0x00658A56
// FUNCTION: fn_14547
int SK_WZ_QUAGMIRE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 50;
		data.data4 = skLevel * 5000;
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

// OFFSET: 0x006525FD
// FUNCTION: fn_14359
void SK_WZ_ESTIMATION::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_WZ_ESTIMATION;
	this->SetType(1);
	m_pattern = 2;
}

// OFFSET: 0x006530A9
// FUNCTION: fn_14388
int SK_WZ_ESTIMATION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00652794
// FUNCTION: fn_14367
void SK_WZ_SIGHTBLASTER::Init()
{
	m_SKID = SKID_WZ_SIGHTBLASTER;
	this->SetType(4);
	SetProperty(PROPERTY_FIRE);
	m_isEventSkill = 1;
	m_pattern = 2;
}

// OFFSET: 0x00658AFB
// FUNCTION: fn_14548
int SK_WZ_SIGHTBLASTER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 1;
		data.data2 = 120000;
		data.data3 = 3;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		return skLevel;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00651143
// FUNCTION: fn_14209
void SK_BS_IRON::Init()
{
	m_SKID = SKID_BS_IRON;
	this->SetType(0);
}

// FOLDED: fn_14412
int SK_BS_IRON::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x006511F3
// FUNCTION: fn_14218
void SK_BS_STEEL::Init()
{
	m_SKID = SKID_BS_STEEL;
	this->SetType(0);
}

// FOLDED: fn_14412
int SK_BS_STEEL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x006510C2
// FUNCTION: fn_14204
void SK_BS_ENCHANTEDSTONE::Init()
{
	m_SKID = SKID_BS_ENCHANTEDSTONE;
	this->SetType(0);
}

// FOLDED: fn_14412
int SK_BS_ENCHANTEDSTONE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x0065118B
// FUNCTION: fn_14213
void SK_BS_ORIDEOCON::Init()
{
	m_SKID = SKID_BS_ORIDEOCON;
	this->SetType(0);
}

// OFFSET: 0x00653FBC
// FUNCTION: fn_14417
int SK_BS_ORIDEOCON::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GETINFO_SKILL:
		return skLevel * 2;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x006510B0
// FUNCTION: fn_14203
void SK_BS_DAGGER::Init()
{
	m_SKID = SKID_BS_DAGGER;
	this->SetType(0);
}

// FOLDED: fn_14412
int SK_BS_DAGGER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x00651205
// FUNCTION: fn_14219
void SK_BS_SWORD::Init()
{
	m_SKID = SKID_BS_SWORD;
	this->SetType(0);
}

// FOLDED: fn_14412
int SK_BS_SWORD::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x00651217
// FUNCTION: fn_14220
void SK_BS_TWOHANDSWORD::Init()
{
	m_SKID = SKID_BS_TWOHANDSWORD;
	this->SetType(0);
}

// FOLDED: fn_14412
int SK_BS_TWOHANDSWORD::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x0065109E
// FUNCTION: fn_14202
void SK_BS_AXE::Init()
{
	m_SKID = SKID_BS_AXE;
	this->SetType(0);
}

// FOLDED: fn_14412
int SK_BS_AXE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x00651167
// FUNCTION: fn_14211
void SK_BS_MACE::Init()
{
	m_SKID = SKID_BS_MACE;
	this->SetType(0);
}

// FOLDED: fn_14412
int SK_BS_MACE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x00651155
// FUNCTION: fn_14210
void SK_BS_KNUCKLE::Init()
{
	m_SKID = SKID_BS_KNUCKLE;
	this->SetType(0);
}

// FOLDED: fn_14412
int SK_BS_KNUCKLE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x006511E1
// FUNCTION: fn_14217
void SK_BS_SPEAR::Init()
{
	m_SKID = SKID_BS_SPEAR;
	this->SetType(0);
}

// FOLDED: fn_14412
int SK_BS_SPEAR::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x00651131
// FUNCTION: fn_14208
void SK_BS_HILTBINDING::Init()
{
	m_SKID = SKID_BS_HILTBINDING;
	this->SetType(0);
}

// OFFSET: 0x00653F22
// FUNCTION: fn_14416
int SK_BS_HILTBINDING::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		return skLevel > 0;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x006510D4
// FUNCTION: fn_14205
void SK_BS_FINDINGORE::Init()
{
	m_SKID = SKID_BS_FINDINGORE;
	this->SetType(0);
}

// OFFSET: 0x00653DC0
// FUNCTION: fn_14413
int SK_BS_FINDINGORE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GETINFO_SKILL:
		return skLevel > 0;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065125D
// FUNCTION: fn_14223
void SK_BS_WEAPONRESEARCH::Init()
{
	m_SKID = SKID_BS_WEAPONRESEARCH;
	this->SetType(0);
}

// OFFSET: 0x00654267
// FUNCTION: fn_14423
int SK_BS_WEAPONRESEARCH::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
		sender->UpdateParameterValue(VAR_BASICHIT, 0);
		break;
	case SM_GETINFO_SKILL:
		if (skLevel > 0)
			return skLevel * 2;
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x006511AF
// FUNCTION: fn_14215
void SK_BS_REPAIRWEAPON::Init()
{
	m_SKID = SKID_BS_REPAIRWEAPON;
	this->SetType(16);
	m_attackRange = 2;
}

// FOLDED: fn_14419
int SK_BS_REPAIRWEAPON::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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

// OFFSET: 0x006511CF
// FUNCTION: fn_14216
void SK_BS_SKINTEMPER::Init()
{
	m_SKID = SKID_BS_SKINTEMPER;
	this->SetType(0);
}

// OFFSET: 0x00654100
// FUNCTION: fn_14420
int SK_BS_SKINTEMPER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 4;
		data.data2 = skLevel;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		return skLevel * 5;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00651108
// FUNCTION: fn_14207
void SK_BS_HAMMERFALL::Init()
{
	m_attackRange = 1;
	m_SKID = SKID_BS_HAMMERFALL;
	this->SetType(2);
	SetProperty(PROPERTY_GROUND);
}

// OFFSET: 0x00653E7F
// FUNCTION: fn_14415
int SK_BS_HAMMERFALL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = (skLevel + 2) * 100;
		data.data4 = 0;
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

// OFFSET: 0x0065108C
// FUNCTION: fn_14201
void SK_BS_ADRENALINE::Init()
{
	m_SKID = SKID_BS_ADRENALINE;
	this->SetType(4);
}

// OFFSET: 0x00653D03
// FUNCTION: fn_14411
int SK_BS_ADRENALINE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 30;
		data.data2 = skLevel * 30000;
		data.data3 = skLevel * 3 + 5;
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

// OFFSET: 0x0065124B
// FUNCTION: fn_14222
void SK_BS_WEAPONPERFECT::Init()
{
	m_SKID = SKID_BS_WEAPONPERFECT;
	this->SetType(4);
}

// OFFSET: 0x006541D8
// FUNCTION: fn_14422
int SK_BS_WEAPONPERFECT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 10000;
		data.data2 = 0;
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

// OFFSET: 0x0065119D
// FUNCTION: fn_14214
void SK_BS_OVERTHRUST::Init()
{
	m_SKID = SKID_BS_OVERTHRUST;
	this->SetType(4);
}

// OFFSET: 0x00653FEB
// FUNCTION: fn_14418
int SK_BS_OVERTHRUST::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 20000;
		data.data2 = 0;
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

// OFFSET: 0x00651179
// FUNCTION: fn_14212
void SK_BS_MAXIMIZE::Init()
{
	m_SKID = SKID_BS_MAXIMIZE;
	this->SetType(4);
}

// FOLDED: fn_14377
int SK_BS_MAXIMIZE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00651229
// FUNCTION: fn_14221
void SK_BS_UNFAIRLYTRICK::Init()
{
	m_SKID = SKID_BS_UNFAIRLYTRICK;
	this->SetType(0);
	m_isEventSkill = 1;
}

// OFFSET: 0x006541A5
// FUNCTION: fn_14421
int SK_BS_UNFAIRLYTRICK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GETINFO_SKILL:
		if (skLevel >= 1)
			return 10;
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x006510E6
// FUNCTION: fn_14206
void SK_BS_GREED::Init()
{
	m_SKID = SKID_BS_GREED;
	this->SetType(4);
	m_isEventSkill = 1;
}

// OFFSET: 0x00653DF2
// FUNCTION: fn_14414
int SK_BS_GREED::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 2;
		data.data2 = 0;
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

// OFFSET: 0x00651713
// FUNCTION: fn_14255
void SK_HT_SKIDTRAP::Init()
{
	m_SKID = SKID_HT_SKIDTRAP;
	this->SetType(2);
	SetProperty(PROPERTY_GROUND);
	m_attackRange = 3;
	m_GNDRange = 1;
}

// OFFSET: 0x00655394
// FUNCTION: fn_14452
int SK_HT_SKIDTRAP::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = skLevel + 5;
		data.data4 = (6 - skLevel) * 60000;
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

// OFFSET: 0x006515EC
// FUNCTION: fn_14249
void SK_HT_LANDMINE::Init()
{
	m_attackRange = 3;
	m_SKID = SKID_HT_LANDMINE;
	this->SetType(2);
	SetProperty(PROPERTY_GROUND);
	m_GNDRange = 1;
	AddFlag(0x80);
}

// OFFSET: 0x0065507B
// FUNCTION: fn_14447
int SK_HT_LANDMINE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 0;
		data.data4 = (6 - skLevel) * 40000;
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

// OFFSET: 0x00651451
// FUNCTION: fn_14240
void SK_HT_ANKLESNARE::Init()
{
	m_attackRange = 3;
	m_SKID = SKID_HT_ANKLESNARE;
	this->SetType(2);
	SetProperty(PROPERTY_GROUND);
	m_GNDRange = 1;
}

// OFFSET: 0x00650A5C
// FUNCTION: fn_14154
int SK_HT_ANKLESNARE::GetLifeTM(int in_SKLevel) const
{
	return (6 - in_SKLevel) * 50000;
}

// OFFSET: 0x00654B9B
// FUNCTION: fn_14438
int SK_HT_ANKLESNARE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 0;
		data.data4 = GetLifeTM(skLevel);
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

// OFFSET: 0x006516E0
// FUNCTION: fn_14254
void SK_HT_SHOCKWAVE::Init()
{
	m_attackRange = 3;
	m_SKID = SKID_HT_SHOCKWAVE;
	this->SetType(2);
	SetProperty(PROPERTY_GROUND);
	m_GNDRange = 1;
}

// OFFSET: 0x006552E5
// FUNCTION: fn_14451
int SK_HT_SHOCKWAVE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = skLevel * 15 + 5;
		data.data4 = (6 - skLevel) * 40000;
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

// OFFSET: 0x006516AD
// FUNCTION: fn_14253
void SK_HT_SANDMAN::Init()
{
	m_attackRange = 3;
	m_SKID = SKID_HT_SANDMAN;
	this->SetType(2);
	SetProperty(PROPERTY_GROUND);
	m_GNDRange = 1;
}

// OFFSET: 0x00654F27
// FUNCTION: fn_14445
int SK_HT_SANDMAN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 0;
		data.data4 = (6 - skLevel) * 30000;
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

// OFFSET: 0x0065157A
// FUNCTION: fn_14247
void SK_HT_FLASHER::Init()
{
	m_attackRange = 3;
	m_SKID = SKID_HT_FLASHER;
	this->SetType(2);
	SetProperty(PROPERTY_GROUND);
	m_GNDRange = 1;
}

// FOLDED: fn_14445
int SK_HT_FLASHER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 0;
		data.data4 = (6 - skLevel) * 30000;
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

// OFFSET: 0x006515AD
// FUNCTION: fn_14248
void SK_HT_FREEZINGTRAP::Init()
{
	m_attackRange = 3;
	m_SKID = SKID_HT_FREEZINGTRAP;
	this->SetType(2);
	SetProperty(PROPERTY_WATER);
	m_GNDRange = 1;
	AddFlag(0x80);
}

// OFFSET: 0x00654FD0
// FUNCTION: fn_14446
int SK_HT_FREEZINGTRAP::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 100;
		data.data4 = (6 - skLevel) * 30000;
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

// OFFSET: 0x00651496
// FUNCTION: fn_14242
void SK_HT_BLASTMINE::Init()
{
	m_attackRange = 3;
	m_SKID = SKID_HT_BLASTMINE;
	this->SetType(2);
	SetProperty(PROPERTY_WIND);
	m_GNDRange = 1;
	AddFlag(0x80);
	m_pattern = 1;
}

// OFFSET: 0x00654C70
// FUNCTION: fn_14440
int SK_HT_BLASTMINE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 0;
		data.data4 = (6 - skLevel) * 5000 + 1500;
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

// OFFSET: 0x006514F8
// FUNCTION: fn_14244
void SK_HT_CLAYMORETRAP::Init()
{
	m_attackRange = 3;
	m_SKID = SKID_HT_CLAYMORETRAP;
	this->SetType(2);
	SetProperty(PROPERTY_FIRE);
	m_GNDRange = 1;
	AddFlag(0x80);
	m_pattern = 1;
}

// OFFSET: 0x00654DB2
// FUNCTION: fn_14442
int SK_HT_CLAYMORETRAP::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 0;
		data.data4 = skLevel * 20000 + 1500;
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

// OFFSET: 0x00651683
// FUNCTION: fn_14252
void SK_HT_REMOVETRAP::Init()
{
	m_attackRange = 2;
	m_SKID = SKID_HT_REMOVETRAP;
	this->SetType(32);
	SetProperty(PROPERTY_GROUND);
}

// OFFSET: 0x00655250
// FUNCTION: fn_14450
int SK_HT_REMOVETRAP::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 0;
		data.data2 = skLevel * 10000;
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

// OFFSET: 0x00651785
// FUNCTION: fn_14258
void SK_HT_TALKIEBOX::Init()
{
	m_attackRange = 3;
	m_SKID = SKID_HT_TALKIEBOX;
	this->SetType(2);
	m_GNDRange = 1;
}

// OFFSET: 0x006554FB
// FUNCTION: fn_14455
int SK_HT_TALKIEBOX::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 600000;
		data.data4 = 0;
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

// OFFSET: 0x00651484
// FUNCTION: fn_14241
void SK_HT_BEASTBANE::Init()
{
	m_SKID = SKID_HT_BEASTBANE;
	this->SetType(0);
}

// OFFSET: 0x00654C40
// FUNCTION: fn_14439
int SK_HT_BEASTBANE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GET_PLUSATTPOWER:
		return skLevel * 4;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00651568
// FUNCTION: fn_14246
void SK_HT_FALCON::Init()
{
	m_SKID = SKID_HT_FALCON;
	this->SetType(0);
}

// OFFSET: 0x00654EF2
// FUNCTION: fn_14444
int SK_HT_FALCON::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_REQ_SIT:
		if (skLevel >= 1)
			return 1;
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00651771
// FUNCTION: fn_14257
void SK_HT_STEELCROW::Init()
{
	m_SKID = SKID_HT_STEELCROW;
	this->SetType(0);
}

// OFFSET: 0x006554CD
// FUNCTION: fn_14454
int SK_HT_STEELCROW::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GET_PLUSATTPOWER:
		return skLevel * 6;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x006514DC
// FUNCTION: fn_14243
void SK_HT_BLITZBEAT::Init()
{
	m_attackRange = 5;
	m_SKID = SKID_HT_BLITZBEAT;
	this->SetType(1);
}

// OFFSET: 0x00654D1F
// FUNCTION: fn_14441
int SK_HT_BLITZBEAT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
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

// OFFSET: 0x0065153D
// FUNCTION: fn_14245
void SK_HT_DETECTING::Init()
{
	m_attackRange = 1;
	m_SKID = SKID_HT_DETECTING;
	this->SetType(2);
	SetProperty(PROPERTY_GROUND);
}

// OFFSET: 0x00654E59
// FUNCTION: fn_14443
int SK_HT_DETECTING::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00651746
// FUNCTION: fn_14256
void SK_HT_SPRINGTRAP::Init()
{
	m_attackRange = 3;
	m_SKID = SKID_HT_SPRINGTRAP;
	this->SetType(32);
	SetProperty(PROPERTY_GROUND);
}

// OFFSET: 0x00655440
// FUNCTION: fn_14453
int SK_HT_SPRINGTRAP::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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

// OFFSET: 0x0065162B
// FUNCTION: fn_14250
void SK_HT_PHANTASMIC::Init()
{
	m_SKID = SKID_HT_PHANTASMIC;
	this->SetType(1);
	m_isEventSkill = 1;
	m_attackRange = 9;
}

// OFFSET: 0x00655124
// FUNCTION: fn_14448
int SK_HT_PHANTASMIC::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 150;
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

// OFFSET: 0x00650FB4
// FUNCTION: fn_14195
void SK_AS_RIGHT::Init()
{
	m_SKID = SKID_AS_RIGHT;
	this->SetType(0);
}

// OFFSET: 0x00653A2D
// FUNCTION: fn_14405
int SK_AS_RIGHT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GET_PLUSATTPOWER:
		return (skLevel + 5) * 10;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00650F8C
// FUNCTION: fn_14193
void SK_AS_LEFT::Init()
{
	m_SKID = SKID_AS_LEFT;
	this->SetType(0);
}

// OFFSET: 0x00653950
// FUNCTION: fn_14403
int SK_AS_LEFT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GET_PLUSATTPOWER:
		return (skLevel + 3) * 10;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00650F78
// FUNCTION: fn_14192
void SK_AS_KATAR::Init()
{
	m_SKID = SKID_AS_KATAR;
	this->SetType(0);
}

// FOLDED: fn_14402
int SK_AS_KATAR::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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

// OFFSET: 0x00650F1D
// FUNCTION: fn_14189
void SK_AS_CLOAKING::Init()
{
	m_SKID = SKID_AS_CLOAKING;
	this->SetType(4);
}

// OFFSET: 0x00653712
// FUNCTION: fn_14399
int SK_AS_CLOAKING::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel < 10 ? skLevel * 3 + 97 : 125;
		data.data2 = skLevel > 2 ? skLevel * 3 + 70 : -200;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		return skLevel > 1 ? skLevel * 1000 - 1000 : 500;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00650FEA
// FUNCTION: fn_14197
void SK_AS_SONICBLOW::Init()
{
	m_attackRange = 1;
	m_pattern = 1;
	m_SKID = SKID_AS_SONICBLOW;
	this->SetType(1);
}

// OFFSET: 0x00653A96
// FUNCTION: fn_14407
int SK_AS_SONICBLOW::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) * 100;
		data.data2 = (skLevel + 5) * 20;
		data.data3 = 8;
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

// OFFSET: 0x00650F4F
// FUNCTION: fn_14191
void SK_AS_GRIMTOOTH::Init()
{
	m_attackRange = 1;
	m_SKID = SKID_AS_GRIMTOOTH;
	this->SetType(1);
	m_pattern = 1;
}

// OFFSET: 0x0065388E
// FUNCTION: fn_14401
int SK_AS_GRIMTOOTH::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 5) * 20;
		data.data2 = data.data1;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SPATTACKSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00650F31
// FUNCTION: fn_14190
void SK_AS_ENCHANTPOISON::Init()
{
	m_attackRange = 1;
	m_SKID = SKID_AS_ENCHANTPOISON;
	this->SetType(16);
}

// OFFSET: 0x006537E7
// FUNCTION: fn_14400
int SK_AS_ENCHANTPOISON::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = ((skLevel + 1) / 2 + 2) * 10;
		data.data2 = 0;
		data.data3 = (skLevel + 1) * 15000;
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

// OFFSET: 0x00650FA0
// FUNCTION: fn_14194
void SK_AS_POISONREACT::Init()
{
	m_SKID = SKID_AS_POISONREACT;
	this->SetType(4);
}

// OFFSET: 0x00653981
// FUNCTION: fn_14404
int SK_AS_POISONREACT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel / 2 + 1;
		data.data2 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		data.data3 = skLevel < 10 ? (skLevel + 3) * 5000 : 60000;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065102A
// FUNCTION: fn_14199
void SK_AS_VENOMDUST::Init()
{
	m_SKID = SKID_AS_VENOMDUST;
	this->SetType(2);
	SetProperty(PROPERTY_POISON);
	m_attackRange = 2;
	m_GNDRange = 1;
}

// OFFSET: 0x00653BD2
// FUNCTION: fn_14409
int SK_AS_VENOMDUST::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[4 / 4];
		data.data3 = 0;
		data.data4 = skLevel * 5000;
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

// OFFSET: 0x0065100D
// FUNCTION: fn_14198
void SK_AS_SPLASHER::Init()
{
	m_attackRange = 1;
	m_SKID = SKID_AS_SPLASHER;
	this->SetType(1);
}

// OFFSET: 0x00653B31
// FUNCTION: fn_14408
int SK_AS_SPLASHER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel * 5 + 50) * 4;
		data.data2 = 100;
		data.data3 = (12 - skLevel) * 1000;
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

// OFFSET: 0x00650FC8
// FUNCTION: fn_14196
void SK_AS_SONICACCEL::Init()
{
	m_SKID = SKID_AS_SONICACCEL;
	this->SetType(0);
	m_isEventSkill = 1;
}

// OFFSET: 0x00653A5E
// FUNCTION: fn_14406
int SK_AS_SONICACCEL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GETINFO_SKILL:
		return 50;
	case SM_GETINFO_SKILL1:
		return 10;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00651060
// FUNCTION: fn_14200
void SK_AS_VENOMKNIFE::Init()
{
	m_SKID = SKID_AS_VENOMKNIFE;
	this->SetType(1);
	m_isEventSkill = 1;
	m_attackRange = 9;
}

// OFFSET: 0x00653C74
// FUNCTION: fn_14410
int SK_AS_VENOMKNIFE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTACKSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00650C38
// FUNCTION: fn_14170
void SK_ALL_RESURRECTION::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_ALL_RESURRECTION;
	this->SetType(16);
}

// OFFSET: 0x00652D27
// FUNCTION: fn_14382
int SK_ALL_RESURRECTION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		int amountTable[4] = { 10, 30, 50, 80 };
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = amountTable[skLevel - 1];
		data.data2 = 0;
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

// OFFSET: 0x006517C3
// FUNCTION: fn_14260
void SK_ITM_TOMAHAWK::Init()
{
	m_SKID = SKID_ITM_TOMAHAWK;
	this->SetType(1);
	SetProperty(PROPERTY_WIND);
	m_attackRange = 9;
}

// FOLDED: fn_14410
int SK_ITM_TOMAHAWK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTACKSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00652439
// FUNCTION: fn_14345
void SK_SM_SELFPROVOKE::Init()
{
	m_SKID = SKID_SM_SELFPROVOKE;
	this->SetType(4);
}

// OFFSET: 0x0065819C
// FUNCTION: fn_14532
int SK_SM_SELFPROVOKE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 34) * 3;
		data.data2 = (19 - skLevel) * 5;
		data.data3 = 30000;
		data.data4 = 0;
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

// OFFSET: 0x006517AF
// FUNCTION: fn_14259
void SK_ITEM_ENCHANTARMS::Init()
{
	m_SKID = SKID_ITEM_ENCHANTARMS;
	this->SetType(4);
}

// OFFSET: 0x0065559B
// FUNCTION: fn_14456
int SK_ITEM_ENCHANTARMS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 180000;
		data.data2 = skLevel - 1;
		data.data3 = 0;
		data.data4 = 0;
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

// OFFSET: 0x006513D5
// FUNCTION: fn_14235
void SK_GS_GLITTERING::Init()
{
	m_SKID = SKID_GS_GLITTERING;
	this->SetType(4);
}

// OFFSET: 0x00654889
// FUNCTION: fn_14433
int SK_GS_GLITTERING::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) * 10;
		data.data2 = 1;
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

// OFFSET: 0x0065139F
// FUNCTION: fn_14233
void SK_GS_FLING::Init()
{
	m_SKID = SKID_GS_FLING;
	this->SetType(1);
	m_attackRange = 9;
}

// OFFSET: 0x0065472A
// FUNCTION: fn_14431
int SK_GS_FLING::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 30000;
		data.data2 = 0;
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

// OFFSET: 0x00651425
// FUNCTION: fn_14239
void SK_GS_TRIPLEACTION::Init()
{
	m_SKID = SKID_GS_TRIPLEACTION;
	this->SetType(1);
	m_attackRange = 9;
	m_pattern = 1;
}

// OFFSET: 0x00654B07
// FUNCTION: fn_14437
int SK_GS_TRIPLEACTION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 150;
		data.data2 = 100;
		data.data3 = 3;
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

// OFFSET: 0x006512EB
// FUNCTION: fn_14229
void SK_GS_BULLSEYE::Init()
{
	m_SKID = SKID_GS_BULLSEYE;
	this->SetType(1);
	m_pattern = 1;
	m_attackRange = 9;
}

// OFFSET: 0x00654521
// FUNCTION: fn_14428
int SK_GS_BULLSEYE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 500;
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


// OFFSET: 0x006512D7
// FUNCTION: fn_14228
void SK_GS_ADJUSTMENT::Init()
{
	m_SKID = SKID_GS_ADJUSTMENT;
	this->SetType(4);
}

// OFFSET: 0x0065448C
// FUNCTION: fn_14427
int SK_GS_ADJUSTMENT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = -30;
		data.data2 = 30;
		data.data3 = 30000;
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

// OFFSET: 0x006513E9
// FUNCTION: fn_14236
void SK_GS_INCREASING::Init()
{
	m_SKID = SKID_GS_INCREASING;
	this->SetType(4);
}

// OFFSET: 0x0065491F
// FUNCTION: fn_14434
int SK_GS_INCREASING::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 20;
		data.data2 = 4;
		data.data3 = 60000;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		return 4;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}


// OFFSET: 0x00651317
// FUNCTION: fn_14230
void SK_GS_CRACKER::Init()
{
	m_SKID = SKID_GS_CRACKER;
	this->SetType(1);
	m_pattern = 1;
	m_attackRange = 9;
}

// FOLDED: fn_14388
int SK_GS_CRACKER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x006513FD
// FUNCTION: fn_14237
void SK_GS_SINGLEACTION::Init()
{
	m_SKID = SKID_GS_SINGLEACTION;
	this->SetType(0);
}

// OFFSET: 0x006549C0
// FUNCTION: fn_14435
int SK_GS_SINGLEACTION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_LEVEL_UP:
	case SM_USE_SKILL:
	case SM_RESET_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 2;
		data.data2 = (skLevel - 1) / 2 + 1;
		data.data3 = 0;
		data.data4 = MsgID;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00651411
// FUNCTION: fn_14238
void SK_GS_SNAKEEYE::Init()
{
	m_SKID = SKID_GS_SNAKEEYE;
	this->SetType(0);
}

// OFFSET: 0x00654A69
// FUNCTION: fn_14436
int SK_GS_SNAKEEYE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_LEVEL_UP:
	case SM_USE_SKILL:
	case SM_RESET_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel;
		data.data2 = 0;
		data.data3 = 0;
		data.data4 = MsgID;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}


// OFFSET: 0x0065136A
// FUNCTION: fn_14232
void SK_GS_DISARM::Init()
{
	m_SKID = SKID_GS_DISARM;
	this->SetType(1);
	this->AddFlag(16);
	m_pattern = 1;
	m_attackRange = 9;
}

// OFFSET: 0x00654658
// FUNCTION: fn_14430
int SK_GS_DISARM::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		int dex;
		int luk;
		sender->GetParameterValue(VAR_DEX, dex); // VAR_DEX;
		sender->GetParameterValue(VAR_LUK, luk); // VAR_LUK;
		data.data1 = luk / ((6 - skLevel) * 4) + dex / ((7 - skLevel) * 4);
		data.data2 = 100;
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


// OFFSET: 0x00651343
// FUNCTION: fn_14231
void SK_GS_DESPERADO::Init()
{
	m_SKID = SKID_GS_DESPERADO;
	this->SetType(4);
	m_pattern = 1;
	m_GNDRange = 1;
}

// OFFSET: 0x006545B5
// FUNCTION: fn_14429
int SK_GS_DESPERADO::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 5;
		data.data2 = 0;
		data.data3 = 10;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		return (skLevel + 1) * 50;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x006513C1
// FUNCTION: fn_14234
void SK_GS_GATLINGFEVER::Init()
{
	m_SKID = SKID_GS_GATLINGFEVER;
	this->SetType(4);
}

// OFFSET: 0x006547B7
// FUNCTION: fn_14432
int SK_GS_GATLINGFEVER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = -100;
		data.data2 = skLevel + 5;
		data.data3 = (skLevel + 1) * 15000;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		switch (targetID)
		{
		case 1:
			return (skLevel + 2) * 10;
		case 2:
			return skLevel * -5;
		case 3:
			return skLevel;
		}
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}


// OFFSET: 0x00652019
// FUNCTION: fn_14315
void SK_NJ_TOBIDOUGU::Init()
{
	m_SKID = SKID_NJ_TOBIDOUGU;
	this->SetType(0);
}

// FOLDED: fn_14506
int SK_NJ_TOBIDOUGU::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GETINFO_SKILL:
		return skLevel * 3;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00651FCD
// FUNCTION: fn_14313
void SK_NJ_SYURIKEN::Init()
{
	m_SKID = SKID_NJ_SYURIKEN;
	this->SetType(1);
	m_pattern = 1;
	m_attackRange = 9;
	AddFlag(0x100);
}

// OFFSET: 0x006570CB
// FUNCTION: fn_14504
int SK_NJ_SYURIKEN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel << 2;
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

// OFFSET: 0x00651EF4
// FUNCTION: fn_14307
void SK_NJ_KUNAI::Init()
{
	m_SKID = SKID_NJ_KUNAI;
	this->SetType(1);
	m_pattern = 1;
	m_attackRange = 9;
	AddFlag(0x100);
}

// OFFSET: 0x00656D60
// FUNCTION: fn_14499
int SK_NJ_KUNAI::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 300;
		data.data2 = 100;
		data.data3 = 3;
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

// OFFSET: 0x00651D54
// FUNCTION: fn_14298
void SK_NJ_HUUMA::Init()
{
	m_SKID = SKID_NJ_HUUMA;
	m_attackRange = 9;
	m_pattern = 1;
	m_dispel = 1;
	this->SetType(2);
}

// OFFSET: 0x00656794
// FUNCTION: fn_14490
int SK_NJ_HUUMA::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = (skLevel + 1) * 150;
		data.data4 = (skLevel + -1) / 2 + 3;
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

// OFFSET: 0x00652041
// FUNCTION: fn_14317
void SK_NJ_ZENYNAGE::Init()
{
	m_SKID = SKID_NJ_ZENYNAGE;
	this->SetType(1);
	m_attackRange = 7;
}

// OFFSET: 0x006572E2
// FUNCTION: fn_14508
int SK_NJ_ZENYNAGE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 500;
		data.data2 = skLevel * 1000;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTACKSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		return skLevel * 1000;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00652005
// FUNCTION: fn_14314
void SK_NJ_TATAMIGAESHI::Init()
{
	m_SKID = SKID_NJ_TATAMIGAESHI;
	this->SetType(4);
}

// OFFSET: 0x00657164
// FUNCTION: fn_14505
int SK_NJ_TATAMIGAESHI::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel * 5 + 50) * 2;
		data.data2 = skLevel / 2 + 1;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		return (skLevel + 10) * 20;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00651E6F
// FUNCTION: fn_14304
void SK_NJ_KASUMIKIRI::Init()
{
	m_SKID = SKID_NJ_KASUMIKIRI;
	this->SetType(1);
	m_pattern = 1;
}

// OFFSET: 0x00656B80
// FUNCTION: fn_14496
int SK_NJ_KASUMIKIRI::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 10) * 10;
		data.data2 = skLevel * 30000;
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

// OFFSET: 0x00651F89
// FUNCTION: fn_14311
void SK_NJ_SHADOWJUMP::Init()
{
	m_SKID = SKID_NJ_SHADOWJUMP;
	this->SetType(2);
	m_attackRange = 4;
}

// FOLDED: fn_14443
int SK_NJ_SHADOWJUMP::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00651E91
// FUNCTION: fn_14305
void SK_NJ_KIRIKAGE::Init()
{
	m_SKID = SKID_NJ_KIRIKAGE;
	this->SetType(1);
	m_referSKRNG = 529;
	m_pattern = 1;
}

// OFFSET: 0x00656C1B
// FUNCTION: fn_14497
int SK_NJ_KIRIKAGE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 100;
		data.data2 = skLevel * 5 + 25;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTACKSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		return (skLevel + 5) * 50;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0065202D
// FUNCTION: fn_14316
void SK_NJ_UTSUSEMI::Init()
{
	m_SKID = SKID_NJ_UTSUSEMI;
	this->SetType(4);
}

// OFFSET: 0x00657241
// FUNCTION: fn_14507
int SK_NJ_UTSUSEMI::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + -1) / 2 + 1;
		data.data2 = (skLevel + 1) * 10000;
		data.data3 = 1;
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

// OFFSET: 0x00651D0B
// FUNCTION: fn_14296
void SK_NJ_BUNSINJYUTSU::Init()
{
	m_SKID = SKID_NJ_BUNSINJYUTSU;
	this->SetType(4);
}

// OFFSET: 0x00656659
// FUNCTION: fn_14488
int SK_NJ_BUNSINJYUTSU::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + -1) / 2 + 1;
		data.data2 = (skLevel + 2) * 20000;
		data.data3 = 1;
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

// OFFSET: 0x00650A76
// FUNCTION: fn_14156
short SK_NJ_BUNSINJYUTSU::GetPreDelayTime(short level)
{
	if (level < 8)
		return (9 - level) * 500;
	return 1000;
}

// OFFSET: 0x00651F40
// FUNCTION: fn_14309
void SK_NJ_NINPOU::Init()
{
	m_SKID = SKID_NJ_NINPOU;
	this->SetType(0);
}

// OFFSET: 0x00656E90
// FUNCTION: fn_14501
int SK_NJ_NINPOU::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 10000;
		data.data2 = skLevel * 3;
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

// OFFSET: 0x00651EBF
// FUNCTION: fn_14306
void SK_NJ_KOUENKA::Init()
{
	m_SKID = SKID_NJ_KOUENKA;
	this->SetType(1);
	SetProperty(PROPERTY_FIRE);
	m_attackRange = 9;
	m_pattern = 2;
}

// OFFSET: 0x00656CC8
// FUNCTION: fn_14498
int SK_NJ_KOUENKA::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 90;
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

// OFFSET: 0x00651E19
// FUNCTION: fn_14302
void SK_NJ_KAENSIN::Init()
{
	m_SKID = SKID_NJ_KAENSIN;
	this->SetType(4);
	SetProperty(PROPERTY_FIRE);
	m_pattern = 2;
}

// OFFSET: 0x00656A3E
// FUNCTION: fn_14494
int SK_NJ_KAENSIN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 20000;
		data.data2 = (skLevel - 1) / 2 + 5;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		return 50;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00651CD6
// FUNCTION: fn_14295
void SK_NJ_BAKUENRYU::Init()
{
	m_SKID = SKID_NJ_BAKUENRYU;
	this->SetType(1);
	SetProperty(PROPERTY_FIRE);
	m_attackRange = 9;
	m_pattern = 2;
}

// OFFSET: 0x006565A9
// FUNCTION: fn_14487
int SK_NJ_BAKUENRYU::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 2;
		data.data2 = 200;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		return (skLevel + 1) * 150;
	case SM_GETINFO_SKILL1:
		return 3;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00651D81
// FUNCTION: fn_14299
void SK_NJ_HYOUSENSOU::Init()
{
	m_SKID = SKID_NJ_HYOUSENSOU;
	this->SetType(1);
	SetProperty(PROPERTY_WATER);
	m_attackRange = 9;
	m_pattern = 2;
}

// OFFSET: 0x00656846
// FUNCTION: fn_14491
int SK_NJ_HYOUSENSOU::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = skLevel + 2;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTACKSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		return skLevel * 2;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00651FAB
// FUNCTION: fn_14312
void SK_NJ_SUITON::Init()
{
	m_SKID = SKID_NJ_SUITON;
	this->SetType(2);
	m_attackRange = 9;
}

// OFFSET: 0x00656FDD
// FUNCTION: fn_14503
int SK_NJ_SUITON::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = (skLevel - 1) / 3 + 1;
		data.data4 = (skLevel * 5 + 10) * 1000;
		data.data5 = targetID;
		data.data6 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
	{
		if (skLevel - 1 >= 0)
		{
			short tbl[10] = { 0, 3, 3, 3, 5, 5, 5, 8, 8, 8 };
			return tbl[skLevel - 1];
		}
		break;
	}
	case SM_GETINFO_SKILL1:
		return 50;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00651DB6
// FUNCTION: fn_14300
void SK_NJ_HYOUSYOURAKU::Init()
{
	m_SKID = SKID_NJ_HYOUSYOURAKU;
	SetProperty(PROPERTY_WATER);
	this->SetType(4);
	m_pattern = 2;
}

// OFFSET: 0x006568E8
// FUNCTION: fn_14492
int SK_NJ_HYOUSYOURAKU::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 0;
		data.data2 = 0;
		data.data3 = 3;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		return (skLevel + 2) * 50;
	case SM_GETINFO_SKILL1:
		return (skLevel + 1) * 100;
	case SM_GETINFO_SKILL2:
		return skLevel * 5000;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00651D1F
// FUNCTION: fn_14297
void SK_NJ_HUUJIN::Init()
{
	m_SKID = SKID_NJ_HUUJIN;
	this->SetType(1);
	SetProperty(PROPERTY_WIND);
	m_pattern = 2;
	m_attackRange = 9;
}

// OFFSET: 0x006566FA
// FUNCTION: fn_14489
int SK_NJ_HUUJIN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 150;
		data.data2 = 100;
		data.data3 = skLevel / 2 + 1;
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

// OFFSET: 0x00651F54
// FUNCTION: fn_14310
void SK_NJ_RAIGEKISAI::Init()
{
	m_SKID = SKID_NJ_RAIGEKISAI;
	this->SetType(2);
	m_attackRange = 9;
	SetProperty(PROPERTY_WIND);
	m_pattern = 2;
}

// OFFSET: 0x00656F22
// FUNCTION: fn_14502
int SK_NJ_RAIGEKISAI::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[4 / 4];
		data.data3 = (skLevel - 1) / 2 + 1;
		data.data4 = 0;
		data.data5 = targetID;
		data.data6 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		return (skLevel + 4) * 40;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00651E44
// FUNCTION: fn_14303
void SK_NJ_KAMAITACHI::Init()
{
	m_SKID = SKID_NJ_KAMAITACHI;
	this->SetType(1);
	SetProperty(PROPERTY_WIND);
	m_pattern = 2;
}

// OFFSET: 0x00656AE8
// FUNCTION: fn_14495
int SK_NJ_KAMAITACHI::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 1) * 100;
		data.data2 = skLevel + 4;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SPATTACKSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00651F2C
// FUNCTION: fn_14308
void SK_NJ_NEN::Init()
{
	m_SKID = SKID_NJ_NEN;
	this->SetType(4);
}

// OFFSET: 0x00656DF4
// FUNCTION: fn_14500
int SK_NJ_NEN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 1) * 15000;
		data.data2 = skLevel;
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

// OFFSET: 0x00651DE1
// FUNCTION: fn_14301
void SK_NJ_ISSEN::Init()
{
	m_SKID = SKID_NJ_ISSEN;
	this->SetType(1);
	m_attackRange = 5;
	m_pattern = 1;
	AddFlag(0x100);
}

// OFFSET: 0x006569A4
// FUNCTION: fn_14493
int SK_NJ_ISSEN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 400;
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

// OFFSET: 0x006512AB
// FUNCTION: fn_14227
void SK_GM_SANDMAN::Init()
{
	m_SKID = SKID_GM_SANDMAN;
	this->SetType(16);
	m_isEventSkill = 1;
	m_attackRange = 9;
}

// FOLDED: fn_12387
int SK_GM_SANDMAN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00651283
// FUNCTION: fn_14225
void SK_CASH_BLESSING::Init()
{
	m_SKID = SKID_CASH_BLESSING;
	this->SetType(4);
}

// OFFSET: 0x00654350
// FUNCTION: fn_14425
int SK_CASH_BLESSING::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel;
		data.data2 = (skLevel + 2) * 20000;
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

// OFFSET: 0x00651297
// FUNCTION: fn_14226
void SK_CASH_INCAGI::Init()
{
	m_SKID = SKID_CASH_INCAGI;
	this->SetType(4);
}

// OFFSET: 0x006543EE
// FUNCTION: fn_14426
int SK_CASH_INCAGI::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) * 20000;
		data.data2 = 15;
		data.data3 = 25;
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

// OFFSET: 0x0065126F
// FUNCTION: fn_14224
void SK_CASH_ASSUMPTIO::Init()
{
	m_SKID = SKID_CASH_ASSUMPTIO;
	this->SetType(4);
}

// OFFSET: 0x006542B5
// FUNCTION: fn_14424
int SK_CASH_ASSUMPTIO::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00650BE0
// FUNCTION: fn_14167
void SK_ALL_CATCRY::Init()
{
	m_SKID = SKID_ALL_CATCRY;
	this->SetType(4);
	m_isEventSkill = 1;
}

// FOLDED: fn_14381
int SK_ALL_CATCRY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00650C24
// FUNCTION: fn_14169
void SK_ALL_PARTYFLEE::Init()
{
	m_SKID = SKID_ALL_PARTYFLEE;
	this->SetType(4);
}

// FOLDED: fn_14381
int SK_ALL_PARTYFLEE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00650BB4
// FUNCTION: fn_14166
void SK_ALL_ANGEL_PROTECT::Init()
{
	m_SKID = SKID_ALL_ANGEL_PROTECT;
	this->SetType(1);
	m_isEventSkill = 1;
	m_attackRange = 6;
}

// OFFSET: 0x00601AF2
// FUNCTION: fn_12387
int SK_ALL_ANGEL_PROTECT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00650C02
// FUNCTION: fn_14168
void SK_ALL_DREAM_SUMMERNIGHT::Init()
{
	m_SKID = SKID_ALL_DREAM_SUMMERNIGHT;
	this->SetType(4);
	m_isEventSkill = 1;
}

// FOLDED: fn_14381
int SK_ALL_DREAM_SUMMERNIGHT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00650C54
// FUNCTION: fn_14171
void SK_ALL_REVERSEORCISH::Init()
{
	m_SKID = SKID_ALL_REVERSEORCISH;
	this->SetType(4);
}

// OFFSET: 0x00652DC0
// FUNCTION: fn_14383
int SK_ALL_REVERSEORCISH::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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

// OFFSET: 0x00650C9B
// FUNCTION: fn_14173
void SK_ALL_WEWISH::Init()
{
	m_SKID = SKID_ALL_WEWISH;
	this->SetType(4);
	m_isEventSkill = 1;
}

// FOLDED: fn_14381
int SK_ALL_WEWISH::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00650C68
// FUNCTION: fn_14172
void SK_ALL_SONKRAN::Init()
{
	m_pattern = 0;
	m_attackRange = 6;
	m_SKID = SKID_ALL_SONKRAN;
	this->SetType(1);
	m_isEventSkill = 1;
}

// OFFSET: 0x00652E4F
// FUNCTION: fn_14384
int SK_ALL_SONKRAN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data = { 0 };
		data.data4 = 1;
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


