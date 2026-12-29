// The 2-2 job skills' type information, second part (SkillTypeInfo2_2(2).obj): Init and OnMsg of the Rogue, Alchemist, Bard, Dancer,
// Sniper, Whitesmith, Stalker, Creator and Assassin Cross skills. Generated from the base build's code (cut decoded by
#include "PC.h"
#include "SkillTypeInfo.h"
#include "SkillID.h"
#include "CharacterMgr.h"
#include "Character.h"
#include "AegisChanges.h"
#include "GameNames.h"
#include "CITP.h"
#include "MSG_TYPE.h"
#include "ZoneEnums.h"
#include "ZoneProcessStuff.h"
#include "Skills/SK_AM_ACIDTERROR.h"
#include "Skills/SK_AM_AXEMASTERY.h"
#include "Skills/SK_AM_BIOETHICS.h"
#include "Skills/SK_AM_BIOTECHNOLOGY.h"
#include "Skills/SK_AM_CALLHOMUN.h"
#include "Skills/SK_AM_CANNIBALIZE.h"
#include "Skills/SK_AM_CP_ARMOR.h"
#include "Skills/SK_AM_CP_HELM.h"
#include "Skills/SK_AM_CP_SHIELD.h"
#include "Skills/SK_AM_CP_WEAPON.h"
#include "Skills/SK_AM_CREATECREATURE.h"
#include "Skills/SK_AM_CULTIVATION.h"
#include "Skills/SK_AM_DEMONSTRATION.h"
#include "Skills/SK_AM_DRILLMASTER.h"
#include "Skills/SK_AM_FLAMECONTROL.h"
#include "Skills/SK_AM_HEALHOMUN.h"
#include "Skills/SK_AM_LEARNINGPOTION.h"
#include "Skills/SK_AM_PHARMACY.h"
#include "Skills/SK_AM_POTIONPITCHER.h"
#include "Skills/SK_AM_REST.h"
#include "Skills/SK_AM_SPHEREMINE.h"
#include "Skills/SK_ASC_BREAKER.h"
#include "Skills/SK_ASC_CDP.h"
#include "Skills/SK_ASC_EDP.h"
#include "Skills/SK_ASC_KATAR.h"
#include "Skills/SK_ASC_METEORASSAULT.h"
#include "Skills/SK_BA_APPLEIDUN.h"
#include "Skills/SK_BA_ASSASSINCROSS.h"
#include "Skills/SK_BA_DISSONANCE.h"
#include "Skills/SK_BA_FROSTJOKER.h"
#include "Skills/SK_BA_MUSICALLESSON.h"
#include "Skills/SK_BA_MUSICALSTRIKE.h"
#include "Skills/SK_BA_PANGVOICE.h"
#include "Skills/SK_BA_POEMBRAGI.h"
#include "Skills/SK_BA_WHISTLE.h"
#include "Skills/SK_BD_ADAPTATION.h"
#include "Skills/SK_BD_DRUMBATTLEFIELD.h"
#include "Skills/SK_BD_ENCORE.h"
#include "Skills/SK_BD_ETERNALCHAOS.h"
#include "Skills/SK_BD_INTOABYSS.h"
#include "Skills/SK_BD_LULLABY.h"
#include "Skills/SK_BD_RICHMANKIM.h"
#include "Skills/SK_BD_RINGNIBELUNGEN.h"
#include "Skills/SK_BD_ROKISWEIL.h"
#include "Skills/SK_BD_SIEGFRIED.h"
#include "Skills/SK_CG_ARROWVULCAN.h"
#include "Skills/SK_CG_HERMODE.h"
#include "Skills/SK_CG_LONGINGFREEDOM.h"
#include "Skills/SK_CG_MARIONETTE.h"
#include "Skills/SK_CG_MOONLIT.h"
#include "Skills/SK_CG_TAROTCARD.h"
#include "Skills/SK_CR_ACIDDEMONSTRATION.h"
#include "Skills/SK_CR_FULLPROTECTION.h"
#include "Skills/SK_CR_SLIMPITCHER.h"
#include "Skills/SK_DC_DANCINGLESSON.h"
#include "Skills/SK_DC_DONTFORGETME.h"
#include "Skills/SK_DC_FORTUNEKISS.h"
#include "Skills/SK_DC_HUMMING.h"
#include "Skills/SK_DC_SCREAM.h"
#include "Skills/SK_DC_SERVICEFORYOU.h"
#include "Skills/SK_DC_THROWARROW.h"
#include "Skills/SK_DC_UGLYDANCE.h"
#include "Skills/SK_DC_WINKCHARM.h"
#include "Skills/SK_RG_BACKSTAP.h"
#include "Skills/SK_RG_CLEANER.h"
#include "Skills/SK_RG_CLOSECONFINE.h"
#include "Skills/SK_RG_COMPULSION.h"
#include "Skills/SK_RG_FLAGGRAFFITI.h"
#include "Skills/SK_RG_GANGSTER.h"
#include "Skills/SK_RG_GRAFFITI.h"
#include "Skills/SK_RG_INTIMIDATE.h"
#include "Skills/SK_RG_PLAGIARISM.h"
#include "Skills/SK_RG_RAID.h"
#include "Skills/SK_RG_SNATCHER.h"
#include "Skills/SK_RG_STEALCOIN.h"
#include "Skills/SK_RG_STRIPARMOR.h"
#include "Skills/SK_RG_STRIPHELM.h"
#include "Skills/SK_RG_STRIPSHIELD.h"
#include "Skills/SK_RG_STRIPWEAPON.h"
#include "Skills/SK_RG_TUNNELDRIVE.h"
#include "Skills/SK_SN_FALCONASSAULT.h"
#include "Skills/SK_SN_SHARPSHOOTING.h"
#include "Skills/SK_SN_SIGHT.h"
#include "Skills/SK_SN_WINDWALK.h"
#include "Skills/SK_ST_CHASEWALK.h"
#include "Skills/SK_ST_FULLSTRIP.h"
#include "Skills/SK_ST_PRESERVE.h"
#include "Skills/SK_ST_REJECTSWORD.h"
#include "Skills/SK_ST_STEALBACKPACK.h"
#include "Skills/SK_WS_CARTBOOST.h"
#include "Skills/SK_WS_CARTTERMINATION.h"
#include "Skills/SK_WS_CREATECOIN.h"
#include "Skills/SK_WS_CREATENUGGET.h"
#include "Skills/SK_WS_MELTDOWN.h"
#include "Skills/SK_WS_OVERTHRUSTMAX.h"
#include "Skills/SK_WS_SYSTEMCREATE.h"
#include "Skills/SK_WS_WEAPONREFINE.h"


// OFFSET: 0x00663B35
// FUNCTION: fn_15134
int SK_RG_SNATCHER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GETINFO_SKILL:
		if (skLevel % 2)
			return (skLevel + 1) / 2 * 3 + 4;
		return skLevel / 2 * 3 + 5;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00661F59
// FUNCTION: fn_15063
void SK_RG_SNATCHER::Init()
{
	m_SKID = SKID_RG_SNATCHER;
	this->SetType(0);
}

// OFFSET: 0x00661F6D
// FUNCTION: fn_15064
void SK_RG_STEALCOIN::Init()
{
	m_SKID = SKID_RG_STEALCOIN;
	this->SetType(1);
	m_attackRange = 1;
}

// OFFSET: 0x00663B7F
// FUNCTION: fn_15135
int SK_RG_STEALCOIN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 10;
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


// OFFSET: 0x00662034
// FUNCTION: fn_15069
void SK_RG_TUNNELDRIVE::Init()
{
	m_SKID = SKID_RG_TUNNELDRIVE;
	this->SetType(0);
}

// OFFSET: 0x00663CA4
// FUNCTION: fn_15137
int SK_RG_TUNNELDRIVE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GETINFO_SKILL:
		return (skLevel + -20) * 6;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00661F37
// FUNCTION: fn_15062
void SK_RG_RAID::Init()
{
	m_SKID = SKID_RG_RAID;
	this->SetType(4);
	m_pattern = 1;
}

// OFFSET: 0x00663A9A
// FUNCTION: fn_15133
int SK_RG_RAID::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 150 + 50;
		data.data2 = (skLevel * 30) + 100;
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

// OFFSET: 0x0066200B
// FUNCTION: fn_15068
void SK_RG_STRIPWEAPON::Init()
{
	m_SKID = SKID_RG_STRIPWEAPON;
	this->SetType(1);
	m_attackRange = 1;
	m_dispel = 1;
}

// FOLDED: fn_15136
int SK_RG_STRIPWEAPON::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 1) * 50;
		data.data2 = 10;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_2, receiver, targetID, (int)&data , par4);
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00661FE2
// FUNCTION: fn_15067
void SK_RG_STRIPSHIELD::Init()
{
	m_SKID = SKID_RG_STRIPSHIELD;
	this->SetType(1);
	m_attackRange = 1;
	m_dispel = 1;
}

// FOLDED: fn_15136
int SK_RG_STRIPSHIELD::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 1) * 50;
		data.data2 = 10;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_2, receiver, targetID, (int)&data , par4);
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00661F90
// FUNCTION: fn_15065
void SK_RG_STRIPARMOR::Init()
{
	m_SKID = SKID_RG_STRIPARMOR;
	this->SetType(1);
	m_attackRange = 1;
	m_dispel = 1;
}

// OFFSET: 0x00663C0B
// FUNCTION: fn_15136
int SK_RG_STRIPARMOR::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 1) * 50;
		data.data2 = 10;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_2, receiver, targetID, (int)&data , par4);
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15136
int SK_RG_STRIPHELM::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 1) * 50;
		data.data2 = 10;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_2, receiver, targetID, (int)&data , par4);
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00661FB9
// FUNCTION: fn_15066
void SK_RG_STRIPHELM::Init()
{
	m_SKID = SKID_RG_STRIPHELM;
	this->SetType(1);
	m_attackRange = 1;
	m_dispel = 1;
}

// OFFSET: 0x00661EFA
// FUNCTION: fn_15060
void SK_RG_INTIMIDATE::Init()
{
	m_SKID = SKID_RG_INTIMIDATE;
	this->SetType(1);
	m_attackRange = 1;
	m_pattern = 1;
}

// OFFSET: 0x00663987
// FUNCTION: fn_15131
int SK_RG_INTIMIDATE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel * 30) + 100;
		data.data2 = 0;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_2, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00661ED8
// FUNCTION: fn_15059
void SK_RG_GRAFFITI::Init()
{
	m_SKID = SKID_RG_GRAFFITI;
	this->SetType(2);
	m_attackRange = 1;
}

// OFFSET: 0x00663837
// FUNCTION: fn_15129
int SK_RG_FLAGGRAFFITI::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		int tbl[5] = { 1, 3, 6, 10, 15 };
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = GetServerRandom(1, tbl[skLevel - 1]);
		data.data2 = 0x429;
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

// OFFSET: 0x00661EA1
// FUNCTION: fn_15057
void SK_RG_FLAGGRAFFITI::Init()
{
	m_SKID = SKID_RG_FLAGGRAFFITI;
	this->SetType(1);
	m_attackRange = 1;
}

// OFFSET: 0x00661E3E
// FUNCTION: fn_15054
void SK_RG_CLEANER::Init()
{
	m_SKID = SKID_RG_CLEANER;
	this->SetType(1);
	m_attackRange = 1;
}

// OFFSET: 0x006636F2
// FUNCTION: fn_15126
int SK_RG_CLEANER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 0;
		data.data2 = 1065;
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

// OFFSET: 0x00661EC4
// FUNCTION: fn_15058
void SK_RG_GANGSTER::Init()
{
	m_SKID = SKID_RG_GANGSTER;
	this->SetType(0);
}

// FOLDED: fn_14412
int SK_RG_GANGSTER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
	return 0;
}

// OFFSET: 0x006637F8
// FUNCTION: fn_15128
int SK_RG_COMPULSION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GETINFO_SKILL:
		return skLevel > 0 ? 95 - skLevel * 4 : 100;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00661E8D
// FUNCTION: fn_15056
void SK_RG_COMPULSION::Init()
{
	m_SKID = SKID_RG_COMPULSION;
	this->SetType(0);
}

// OFFSET: 0x00661F23
// FUNCTION: fn_15061
void SK_RG_PLAGIARISM::Init()
{
	m_SKID = SKID_RG_PLAGIARISM;
	this->SetType(0);
}

// OFFSET: 0x00663A1C
// FUNCTION: fn_15132
int SK_RG_PLAGIARISM::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	// 0x663a1c: ASPD goes up by the skill level
	switch (MsgID)
	{
	case SM_USE_SKILL:
		if (sender->GetType() == PC_TYPE)
			static_cast<CActor*>(sender)->OnChangeStatusAmount(SKID_RG_PLAGIARISM, VAR_PLUSASPDPERCENT, 9999, skLevel);
		break;
	case SM_RESET_SKILL:
		if (sender->GetType() == PC_TYPE)
			static_cast<CActor*>(sender)->ResetStatusAmount(SKID_RG_PLAGIARISM, 167);
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00661E61
// FUNCTION: fn_15055
void SK_RG_CLOSECONFINE::Init()
{
	m_SKID = SKID_RG_CLOSECONFINE;
	this->SetType(1);
	m_isEventSkill = 1;
	m_attackRange = 2;
}

// OFFSET: 0x0066377F
// FUNCTION: fn_15127
int SK_RG_CLOSECONFINE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	if (MsgID == SM_USE_SKILL)
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 10;
		data.data2 = 0;
		data.data3 = 15000;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOCHAR22_2, receiver, targetID, (int)&data, MSGpar::CVar());
	}
	return 0;
}

// OFFSET: 0x00661A35
// FUNCTION: fn_15019
void SK_AM_AXEMASTERY::Init()
{
	m_SKID = SKID_AM_AXEMASTERY;
	this->SetType(0);
}

// OFFSET: 0x00653922
// FUNCTION: fn_14402
int SK_AM_AXEMASTERY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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

// OFFSET: 0x00661BEC
// FUNCTION: fn_15033
void SK_AM_LEARNINGPOTION::Init()
{
	m_SKID = SKID_AM_LEARNINGPOTION;
	this->SetType(0);
}

// OFFSET: 0x00662AFB
// FUNCTION: fn_15105
int SK_AM_LEARNINGPOTION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GETINFO_SKILL:
		return skLevel * 5;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00661C00
// FUNCTION: fn_15034
void SK_AM_PHARMACY::Init()
{
	m_SKID = SKID_AM_PHARMACY;
	this->SetType(4);
}

// OFFSET: 0x0066295E
// FUNCTION: fn_15102
int SK_AM_DEMONSTRATION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 0;
		data.data4 = (skLevel + 7) * 5000;
		data.data5 = targetID;
		data.data6 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE22_2, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		if (targetID == 1)
			return (skLevel + 5) * 20;
		if (targetID == 2)
			return skLevel * 3;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00661B51
// FUNCTION: fn_15029
void SK_AM_DEMONSTRATION::Init()
{
	m_SKID = SKID_AM_DEMONSTRATION;
	this->SetType(2);
	SetProperty(PROPERTY_FIRE);
	m_attackRange = 9;
	m_GNDRange = 1;
	AddFlag(0x100);
	m_pattern = 1;
}

// OFFSET: 0x00661A07
// FUNCTION: fn_15018
void SK_AM_ACIDTERROR::Init()
{
	m_SKID = SKID_AM_ACIDTERROR;
	this->SetType(1);
	m_attackRange = 9;
	AddFlag(0x100);
}

// OFFSET: 0x006624E5
// FUNCTION: fn_15094
int SK_AM_ACIDTERROR::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GETINFO_SKILL:
		return skLevel * 30;
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel * 80) + 200;
		data.data2 = skLevel * 10 - 5;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_2, receiver, targetID, (int)&data, MSGpar::CVar());

		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00661C14
// FUNCTION: fn_15035
void SK_AM_POTIONPITCHER::Init()
{
	m_SKID = SKID_AM_POTIONPITCHER;
	this->SetType(16);
	m_attackRange = 9;
}

// OFFSET: 0x00662B29
// FUNCTION: fn_15106
int SK_AM_POTIONPITCHER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GETINFO_SKILL:
		return (skLevel + 10) * 10;
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel + 500;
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

// OFFSET: 0x00661A7F
// FUNCTION: fn_15022
void SK_AM_CANNIBALIZE::Init()
{
	m_SKID = SKID_AM_CANNIBALIZE;
	this->SetType(2);
	m_attackRange = 4;
}

// OFFSET: 0x006625C0
// FUNCTION: fn_15096
int SK_AM_CANNIBALIZE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = (skLevel * 200) + 1500;
		data.data4 = (6 - skLevel) * 60000;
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

// OFFSET: 0x00661C4A
// FUNCTION: fn_15037
void SK_AM_SPHEREMINE::Init()
{
	m_SKID = SKID_AM_SPHEREMINE;
	this->SetType(2);
	m_attackRange = 1;
}

// OFFSET: 0x00662BCE
// FUNCTION: fn_15107
int SK_AM_SPHEREMINE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = (skLevel + 5) * 400;
		data.data4 = 30000;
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

// OFFSET: 0x00661B07
// FUNCTION: fn_15026
void SK_AM_CP_WEAPON::Init()
{
	m_SKID = SKID_AM_CP_WEAPON;
	this->SetType(16);
	m_attackRange = 1;
}

// OFFSET: 0x00662833
// FUNCTION: fn_15100
int SK_AM_CP_WEAPON::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 54;
		data.data2 = skLevel * 120000;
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

// OFFSET: 0x00661AE5
// FUNCTION: fn_15025
void SK_AM_CP_SHIELD::Init()
{
	m_SKID = SKID_AM_CP_SHIELD;
	this->SetType(16);
	m_attackRange = 1;
}

// OFFSET: 0x0066279E
// FUNCTION: fn_15099
int SK_AM_CP_SHIELD::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 55;
		data.data2 = skLevel * 120000;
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

// OFFSET: 0x00661AA1
// FUNCTION: fn_15023
void SK_AM_CP_ARMOR::Init()
{
	m_SKID = SKID_AM_CP_ARMOR;
	this->SetType(16);
	m_attackRange = 1;
}

// OFFSET: 0x00662674
// FUNCTION: fn_15097
int SK_AM_CP_ARMOR::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 56;
		data.data2 = skLevel * 120000;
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

// OFFSET: 0x00661AC3
// FUNCTION: fn_15024
void SK_AM_CP_HELM::Init()
{
	m_SKID = SKID_AM_CP_HELM;
	this->SetType(16);
	m_attackRange = 1;
}

// OFFSET: 0x00662709
// FUNCTION: fn_15098
int SK_AM_CP_HELM::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 57;
		data.data2 = skLevel * 120000;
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

// OFFSET: 0x00661A49
// FUNCTION: fn_15020
void SK_AM_BIOETHICS::Init()
{
	m_SKID = SKID_AM_BIOETHICS;
	this->SetType(0);
	m_isEventSkill = 1;
}

// OFFSET: 0x00661A6B
// FUNCTION: fn_15021
void SK_AM_BIOTECHNOLOGY::Init()
{
	m_SKID = SKID_AM_BIOTECHNOLOGY;
	this->SetType(0);
}

// OFFSET: 0x00662592
// FUNCTION: fn_15095
int SK_AM_BIOTECHNOLOGY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GETINFO_SKILL:
		return skLevel * 50;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00661B29
// FUNCTION: fn_15027
void SK_AM_CREATECREATURE::Init()
{
	m_SKID = SKID_AM_CREATECREATURE;
	this->SetType(4);
}

// OFFSET: 0x00661B3D
// FUNCTION: fn_15028
void SK_AM_CULTIVATION::Init()
{
	m_SKID = SKID_AM_CULTIVATION;
	this->SetType(4);
}

// FOLDED: fn_15101
int SK_AM_CULTIVATION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GETINFO_SKILL:
		return skLevel * 20;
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

// OFFSET: 0x00662A32
// FUNCTION: fn_15103
int SK_AM_FLAMECONTROL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
		break;
	case SM_GETINFO_SKILL:
		return skLevel * 4;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00661BAD
// FUNCTION: fn_15031
void SK_AM_FLAMECONTROL::Init()
{
	m_SKID = SKID_AM_FLAMECONTROL;
	this->SetType(0);
}

// OFFSET: 0x00661C36
// FUNCTION: fn_15036
void SK_AM_REST::Init()
{
	m_SKID = SKID_AM_REST;
	this->SetType(4);
}

// OFFSET: 0x00661B99
// FUNCTION: fn_15030
void SK_AM_DRILLMASTER::Init()
{
	m_SKID = SKID_AM_DRILLMASTER;
	this->SetType(0);
}


// OFFSET: 0x00661BC1
// FUNCTION: fn_15032
void SK_AM_HEALHOMUN::Init()
{
	m_SKID = SKID_AM_HEALHOMUN;
	this->SetType(16);
	SetProperty(PROPERTY_SAINT);
	m_attackRange = 9;
}

// OFFSET: 0x00662A6A
// FUNCTION: fn_15104
int SK_AM_HEALHOMUN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 8 + 4;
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


// OFFSET: 0x00661CF8
// FUNCTION: fn_15043
void SK_BA_FROSTJOKER::Init()
{
	m_SKID = SKID_BA_FROSTJOKER;
	this->SetType(4);
}

// OFFSET: 0x00662F2F
// FUNCTION: fn_15113
int SK_BA_FROSTJOKER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 3) * 50;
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


// OFFSET: 0x00661E2A
// FUNCTION: fn_15053
void SK_DC_SCREAM::Init()
{
	m_SKID = SKID_DC_SCREAM;
	this->SetType(4);
}

// OFFSET: 0x00663662
// FUNCTION: fn_15125
int SK_DC_SCREAM::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 5) * 50;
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


// OFFSET: 0x0065B9CD
// FUNCTION: fn_14855
int SK_AM_CALLHOMUN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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


// OFFSET: 0x00661CC2
// FUNCTION: fn_15041
void SK_ASC_KATAR::Init()
{
	m_SKID = SKID_ASC_KATAR;
	this->SetType(0);
}

// OFFSET: 0x00662E5C
// FUNCTION: fn_15111
int SK_ASC_KATAR::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		return 0;
	case SM_GETINFO_SKILL:
		return skLevel <= 0 ? 0 : skLevel * 2 + 10;
	}
	return 0;
}

// OFFSET: 0x00662D9D
// FUNCTION: fn_15110
int SK_ASC_EDP::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GETINFO_SKILL:
		return (skLevel + 21) * 5;
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = ((skLevel + 1) / 2 + 2) * 10;
		data.data2 = (skLevel + 1) * 20000;
		data.data3 = (skLevel + 5) * 30;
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

// OFFSET: 0x00661CAE
// FUNCTION: fn_15040
void SK_ASC_EDP::Init()
{
	m_SKID = SKID_ASC_EDP;
	this->SetType(4);
}

// OFFSET: 0x00661C6C
// FUNCTION: fn_15038
void SK_ASC_BREAKER::Init()
{
	m_SKID = SKID_ASC_BREAKER;
	this->SetType(1);
	m_attackRange = 9;
	AddFlag(0x100);
}

// OFFSET: 0x00662C77
// FUNCTION: fn_15108
int SK_ASC_BREAKER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 4) * 200;
		data.data2 = 0;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_2, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00661CD6
// FUNCTION: fn_15042
void SK_ASC_METEORASSAULT::Init()
{
	m_SKID = SKID_ASC_METEORASSAULT;
	this->SetType(4);
	m_pattern = 1;
}

// OFFSET: 0x00662E95
// FUNCTION: fn_15112
int SK_ASC_METEORASSAULT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 120 + 200;
		data.data2 = (skLevel + 1) * 50;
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

// OFFSET: 0x00661C9A
// FUNCTION: fn_15039
void SK_ASC_CDP::Init()
{
	m_SKID = SKID_ASC_CDP;
	this->SetType(4);
}

// OFFSET: 0x00662D10
// FUNCTION: fn_15109
int SK_ASC_CDP::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 20;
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

// OFFSET: 0x00662096
// FUNCTION: fn_15072
void SK_SN_SIGHT::Init()
{
	m_SKID = SKID_SN_SIGHT;
	this->SetType(4);
}

// OFFSET: 0x00663E1F
// FUNCTION: fn_15140
int SK_SN_SIGHT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 3;
		data.data2 = skLevel * 10;
		data.data3 = 30000;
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

// OFFSET: 0x00662048
// FUNCTION: fn_15070
void SK_SN_FALCONASSAULT::Init()
{
	m_SKID = SKID_SN_FALCONASSAULT;
	this->SetType(1);
	m_attackRange = 9;
}

// OFFSET: 0x00663CD5
// FUNCTION: fn_15138
int SK_SN_FALCONASSAULT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_2, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0066206A
// FUNCTION: fn_15071
void SK_SN_SHARPSHOOTING::Init()
{
	m_SKID = SKID_SN_SHARPSHOOTING;
	this->SetType(1);
	m_attackRange = 9;
	m_pattern = 1;
}

// OFFSET: 0x00663D6C
// FUNCTION: fn_15139
int SK_SN_SHARPSHOOTING::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GETINFO_SKILL:
		return 400;
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 200 + 150;
		data.data2 = 14;
		data.data3 = (skLevel * 200) + 300;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SPATTSKILL_TOCHAR22_2, receiver, targetID, (int)&data, MSGpar::CVar());

		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00663EB4
// FUNCTION: fn_15141
int SK_SN_WINDWALK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 1) / 2;
		data.data2 = skLevel * 2;
		data.data3 = skLevel * 30000 + 100000;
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

// OFFSET: 0x006620AA
// FUNCTION: fn_15073
void SK_SN_WINDWALK::Init()
{
	m_SKID = SKID_SN_WINDWALK;
	this->SetType(4);
}

// OFFSET: 0x006621A5
// FUNCTION: fn_15083
void SK_WS_MELTDOWN::Init()
{
	m_SKID = SKID_WS_MELTDOWN;
	this->SetType(4);
}

// OFFSET: 0x006642CA
// FUNCTION: fn_15148
int SK_WS_MELTDOWN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 100;
		data.data2 = skLevel * 70;
		data.data3 = (skLevel + 2) * 5000;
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

// OFFSET: 0x0066217D
// FUNCTION: fn_15081
void SK_WS_CREATECOIN::Init()
{
	m_SKID = SKID_WS_CREATECOIN;
	this->SetType(4);
}

// OFFSET: 0x00662191
// FUNCTION: fn_15082
void SK_WS_CREATENUGGET::Init()
{
	m_SKID = SKID_WS_CREATENUGGET;
	this->SetType(4);
}

// OFFSET: 0x00662146
// FUNCTION: fn_15079
void SK_WS_CARTBOOST::Init()
{
	m_SKID = SKID_WS_CARTBOOST;
	this->SetType(4);
}

// OFFSET: 0x0066419F
// FUNCTION: fn_15146
int SK_WS_CARTBOOST::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 20;
		data.data2 = 0;
		data.data3 = 60000;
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

// OFFSET: 0x006621CD
// FUNCTION: fn_15085
void SK_WS_SYSTEMCREATE::Init()
{
	m_SKID = SKID_WS_SYSTEMCREATE;
	this->SetType(2);
	m_attackRange = 7;
}

// FOLDED: fn_15130
int SK_WS_SYSTEMCREATE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 0;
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

// OFFSET: 0x006620BE
// FUNCTION: fn_15074
void SK_ST_CHASEWALK::Init()
{
	m_SKID = SKID_ST_CHASEWALK;
	this->SetType(4);
}

// OFFSET: 0x00663F55
// FUNCTION: fn_15142
int SK_ST_CHASEWALK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel - 7) * 5;
		data.data2 = (skLevel + skLevel) + 10;
		data.data3 = 10000;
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

// OFFSET: 0x0066210F
// FUNCTION: fn_15077
void SK_ST_REJECTSWORD::Init()
{
	m_SKID = SKID_ST_REJECTSWORD;
	this->SetType(4);
}

// OFFSET: 0x0066410D
// FUNCTION: fn_15145
int SK_ST_REJECTSWORD::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 4;
		data.data2 = skLevel * 15;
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

// OFFSET: 0x00662123
// FUNCTION: fn_15078
void SK_ST_STEALBACKPACK::Init()
{
	m_SKID = SKID_ST_STEALBACKPACK;
	this->SetType(1);
	m_attackRange = 1;
}

// FOLDED: fn_14419
int SK_ST_STEALBACKPACK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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

// OFFSET: 0x00661D0C
// FUNCTION: fn_15044
void SK_CG_ARROWVULCAN::Init()
{
	m_SKID = SKID_CG_ARROWVULCAN;
	this->SetType(1);
	m_attackRange = 9;
	m_pattern = 1;
}

// OFFSET: 0x00663062
// FUNCTION: fn_15115
int SK_CG_ARROWVULCAN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 5) * 100;
		data.data2 = 100;
		data.data3 = 9;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_2, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00661D82
// FUNCTION: fn_15048
void SK_CG_MOONLIT::Init()
{
	m_SKID = SKID_CG_MOONLIT;
	this->SetType(4);
}

// OFFSET: 0x006632BE
// FUNCTION: fn_15119
int SK_CG_MOONLIT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 3) * 5000;
		data.data2 = 181;
		data.data3 = 10000;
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

// OFFSET: 0x00661D60
// FUNCTION: fn_15047
void SK_CG_MARIONETTE::Init()
{
	m_SKID = SKID_CG_MARIONETTE;
	this->SetType(16);
	m_attackRange = 7;
}

// OFFSET: 0x00663231
// FUNCTION: fn_15118
int SK_CG_MARIONETTE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 7;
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

// OFFSET: 0x006620FB
// FUNCTION: fn_15076
void SK_ST_PRESERVE::Init()
{
	m_SKID = SKID_ST_PRESERVE;
	this->SetType(4);
}

// OFFSET: 0x00664080
// FUNCTION: fn_15144
int SK_ST_PRESERVE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_2, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x006620D2
// FUNCTION: fn_15075
void SK_ST_FULLSTRIP::Init()
{
	m_SKID = SKID_ST_FULLSTRIP;
	this->SetType(1);
	m_attackRange = 1;
	m_dispel = 1;
}

// OFFSET: 0x00663FF1
// FUNCTION: fn_15143
int SK_ST_FULLSTRIP::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel * 20) + 50;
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

// OFFSET: 0x006621EF
// FUNCTION: fn_15086
void SK_WS_WEAPONREFINE::Init()
{
	m_SKID = SKID_WS_WEAPONREFINE;
	this->SetType(4);
}

// OFFSET: 0x00664403
// FUNCTION: fn_15150
int SK_WS_WEAPONREFINE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel;
		data.data2 = 50;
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

// OFFSET: 0x0066350C
// FUNCTION: fn_15123
int SK_CR_SLIMPITCHER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GETINFO_SKILL:
		return (skLevel + 10) * 10;
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 3;
		data.data4 = 0;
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

// OFFSET: 0x00661E08
// FUNCTION: fn_15052
void SK_CR_SLIMPITCHER::Init()
{
	m_SKID = SKID_CR_SLIMPITCHER;
	this->SetType(2);
	m_attackRange = 9;
}

// OFFSET: 0x00661DE6
// FUNCTION: fn_15051
void SK_CR_FULLPROTECTION::Init()
{
	m_SKID = SKID_CR_FULLPROTECTION;
	this->SetType(16);
	m_attackRange = 1;
}

// OFFSET: 0x0066347D
// FUNCTION: fn_15122
int SK_CR_FULLPROTECTION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 120000;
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

// OFFSET: 0x0066215A
// FUNCTION: fn_15080
void SK_WS_CARTTERMINATION::Init()
{
	m_SKID = SKID_WS_CARTTERMINATION;
	this->SetType(1);
	m_attackRange = 1;
}

// OFFSET: 0x00664231
// FUNCTION: fn_15147
int SK_WS_CARTTERMINATION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 16 - skLevel;
		data.data2 = skLevel * 50;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_2, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00661DB8
// FUNCTION: fn_15050
void SK_CR_ACIDDEMONSTRATION::Init()
{
	m_SKID = SKID_CR_ACIDDEMONSTRATION;
	this->SetType(1);
	m_attackRange = 9;
	AddFlag(0x100);
}

// OFFSET: 0x006633EA
// FUNCTION: fn_15121
int SK_CR_ACIDDEMONSTRATION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 70;
		data.data2 = skLevel;
		data.data3 = skLevel;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_2, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x006621B9
// FUNCTION: fn_15084
void SK_WS_OVERTHRUSTMAX::Init()
{
	m_SKID = SKID_WS_OVERTHRUSTMAX;
	this->SetType(4);
}

// OFFSET: 0x00664368
// FUNCTION: fn_15149
int SK_WS_OVERTHRUSTMAX::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 20;
		data.data3 = (skLevel + 5) * 500;
		data.data2 = 180000;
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

// OFFSET: 0x00661D4C
// FUNCTION: fn_15046
void SK_CG_LONGINGFREEDOM::Init()
{
	m_SKID = SKID_CG_LONGINGFREEDOM;
	this->SetType(4);
}

// OFFSET: 0x00663199
// FUNCTION: fn_15117
int SK_CG_LONGINGFREEDOM::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 3;
		data.data2 = (5 - skLevel) * 10;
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

// OFFSET: 0x00661D38
// FUNCTION: fn_15045
void SK_CG_HERMODE::Init()
{
	m_SKID = SKID_CG_HERMODE;
	this->SetType(4);
}

// OFFSET: 0x006630FD
// FUNCTION: fn_15116
int SK_CG_HERMODE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = 0;
		data.data2 = 0;
		data.data3 = 0;
		data.data4 = (skLevel + 1) * 5000;
		data.data5 = par3;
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

// OFFSET: 0x0066335C
// FUNCTION: fn_15120
int SK_CG_TAROTCARD::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 8;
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

// OFFSET: 0x00661D96
// FUNCTION: fn_15049
void SK_CG_TAROTCARD::Init()
{
	m_SKID = SKID_CG_TAROTCARD;
	this->SetType(1);
	m_attackRange = 9;
}

// OFFSET: 0x006638E7
// FUNCTION: fn_15130
int SK_RG_GRAFFITI::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 0;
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

// FOLDED: fn_14855
int SK_AM_PHARMACY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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

// OFFSET: 0x006628C8
// FUNCTION: fn_15101
int SK_AM_CREATECREATURE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GETINFO_SKILL:
		return skLevel * 20;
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

// FOLDED: fn_14855
int SK_AM_REST::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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

// OFFSET: 0x00657213
// FUNCTION: fn_14506
int SK_AM_DRILLMASTER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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


// FOLDED: fn_14855
int SK_WS_CREATECOIN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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

// FOLDED: fn_14855
int SK_WS_CREATENUGGET::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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

