#include "AegisChanges.h"
#include "GameNames.h"
// NPC skills' type information (NpcSkillTypeInfo.obj): Init and OnMsg of the SK_NPC_* classes. Generated from the base
// build's code.
#include "SkillTypeInfo.h"
#include "SkillID.h"
#include "CharacterMgr.h"
#include "Character.h"
#include "MSG_TYPE.h"
#include "ZoneEnums.h"
#include "ZoneProcessStuff.h"
#include "Skills/SK_MER_CRASH.h"
#include "Skills/SK_NPC_AGIUP.h"
#include "Skills/SK_NPC_UGLYDANCE.h"
#include "Skills/SK_NPC_DISSONANCE.h"
#include "Skills/SK_NPC_ASSASSINCROSS.h"
#include "Skills/SK_NPC_ALLHEAL.h"
#include "Skills/SK_NPC_ARMORBRAKE.h"
#include "Skills/SK_NPC_ATTRICHANGE.h"
#include "Skills/SK_NPC_BARRIER.h"
#include "Skills/SK_NPC_BLINDATTACK.h"
#include "Skills/SK_NPC_BLOODDRAIN.h"
#include "Skills/SK_NPC_CALLSLAVE.h"
#include "Skills/SK_NPC_CHANGEDARKNESS.h"
#include "Skills/SK_NPC_CHANGEFIRE.h"
#include "Skills/SK_NPC_CHANGEGROUND.h"
#include "Skills/SK_NPC_CHANGEHOLY.h"
#include "Skills/SK_NPC_CHANGEPOISON.h"
#include "Skills/SK_NPC_CHANGETELEKINESIS.h"
#include "Skills/SK_NPC_CHANGEUNDEAD.h"
#include "Skills/SK_NPC_CHANGEUNDEAD2.h"
#include "Skills/SK_NPC_CHANGEWATER.h"
#include "Skills/SK_NPC_CHANGEWIND.h"
#include "Skills/SK_NPC_CHARACTERSKILL.h"
#include "Skills/SK_NPC_COMBOATTACK.h"
#include "Skills/SK_NPC_CRITICALSLASH.h"
#include "Skills/SK_NPC_CURSEATTACK.h"
#include "Skills/SK_NPC_DARKBLESSING.h"
#include "Skills/SK_NPC_DARKBREATH.h"
#include "Skills/SK_NPC_DARKCROSS.h"
#include "Skills/SK_NPC_DARKNESSATTACK.h"
#include "Skills/SK_NPC_DARKSTRIKE.h"
#include "Skills/SK_NPC_DARKTHUNDER.h"
#include "Skills/SK_NPC_DEFENDER.h"
#include "Skills/SK_NPC_EMOTION.h"
#include "Skills/SK_NPC_EMOTION_ON.h"
#include "Skills/SK_NPC_ENERGYDRAIN.h"
#include "Skills/SK_NPC_FIREATTACK.h"
#include "Skills/SK_NPC_GRANDDARKNESS.h"
#include "Skills/SK_NPC_GROUNDATTACK.h"
#include "Skills/SK_NPC_GUIDEDATTACK.h"
#include "Skills/SK_NPC_HALLUCINATION.h"
#include "Skills/SK_NPC_HANDICAPATTACK.h"
#include "Skills/SK_NPC_HELLPOWER.h"
#include "Skills/SK_NPC_HELMBRAKE.h"
#include "Skills/SK_NPC_HOLYATTACK.h"
#include "Skills/SK_NPC_INVINCIBLE.h"
#include "Skills/SK_NPC_INVINCIBLEOFF.h"
#include "Skills/SK_NPC_INVISIBLE.h"
#include "Skills/SK_NPC_KEEPING.h"
#include "Skills/SK_NPC_LICK.h"
#include "Skills/SK_NPC_MAGICALATTACK.h"
#include "Skills/SK_NPC_MENTALBREAKER.h"
#include "Skills/SK_NPC_METAMORPHOSIS.h"
#include "Skills/SK_NPC_PETRIFYATTACK.h"
#include "Skills/SK_NPC_PIERCINGATT.h"
#include "Skills/SK_NPC_POISON.h"
#include "Skills/SK_NPC_POISONATTACK.h"
#include "Skills/SK_NPC_POWERUP.h"
#include "Skills/SK_NPC_PROPERTYATTACK.h"
#include "Skills/SK_NPC_PROVOCATION.h"
#include "Skills/SK_NPC_RANDOMATTACK.h"
#include "Skills/SK_NPC_RANDOMMOVE.h"
#include "Skills/SK_NPC_RANGEATTACK.h"
#include "Skills/SK_NPC_REBIRTH.h"
#include "Skills/SK_NPC_REVENGE.h"
#include "Skills/SK_NPC_RUN.h"
#include "Skills/SK_NPC_SELFDESTRUCTION.h"
#include "Skills/SK_NPC_SELFSKILL.h"
#include "Skills/SK_NPC_SHIELDBRAKE.h"
#include "Skills/SK_NPC_SIEGEMODE.h"
#include "Skills/SK_NPC_SILENCEATTACK.h"
#include "Skills/SK_NPC_SLEEPATTACK.h"
#include "Skills/SK_NPC_SMOKING.h"
#include "Skills/SK_NPC_SPEEDUP.h"
#include "Skills/SK_NPC_SPLASHATTACK.h"
#include "Skills/SK_NPC_STOP.h"
#include "Skills/SK_NPC_STUNATTACK.h"
#include "Skills/SK_NPC_SUICIDE.h"
#include "Skills/SK_NPC_SUMMONMONSTER.h"
#include "Skills/SK_NPC_SUMMONSLAVE.h"
#include "Skills/SK_NPC_TALK.h"
#include "Skills/SK_NPC_TELEKINESISATTACK.h"
#include "Skills/SK_NPC_TRANSFORMATION.h"
#include "Skills/SK_NPC_UNDEADATTACK.h"
#include "Skills/SK_NPC_WATERATTACK.h"
#include "Skills/SK_NPC_WEAPONBRAKER.h"
#include "Skills/SK_NPC_WIDEBODYBURNNING.h"
#include "Skills/SK_NPC_WIDECOLD.h"
#include "Skills/SK_NPC_WIDEFROSTMISTY.h"
#include "Skills/SK_NPC_WIDEHEALTHFEAR.h"
#include "Skills/SK_NPC_WIDEHELLDIGNITY.h"
#include "Skills/SK_NPC_WIDESIREN.h"
#include "Skills/SK_NPC_WIDE_DEEP_SLEEP.h"
#include "Skills/SK_NPC_WINDATTACK.h"


// OFFSET: 0x00602203
// FUNCTION: fn_12399
int SK_NPC_SELFSKILL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x006004F8
// FUNCTION: fn_12320
void SK_NPC_PIERCINGATT::Init()
{
	m_attackRange = 7;
	m_SKID = SKID_NPC_PIERCINGATT;
	this->SetType(1);
	m_pattern = 1;
}

// OFFSET: 0x00601EE5
// FUNCTION: fn_12394
int SK_NPC_PIERCINGATT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = (skLevel + 10) * 10;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTACKSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x00600484
// FUNCTION: fn_12317
void SK_NPC_MENTALBREAKER::Init()
{
	m_attackRange = 7;
	m_SKID = SKID_NPC_MENTALBREAKER;
	this->SetType(1);
	SetProperty(PROPERTY_TELEKINESIS);
	m_pattern = 1;
}

// OFFSET: 0x00601DB0
// FUNCTION: fn_12392
int SK_NPC_MENTALBREAKER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		if (skLevel == 5)
			data.data1 = 100;
		else
			data.data1 = 100 / ((5 - skLevel) * 2);
		data.data2 = 120;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTACKSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x006005D4
// FUNCTION: fn_12327
void SK_NPC_RANGEATTACK::Init()
{
	m_attackRange = 7;
	m_SKID = SKID_NPC_RANGEATTACK;
	this->SetType(1);
	m_pattern = 1;
}

// OFFSET: 0x005FFE8A
// FUNCTION: fn_12272
void SK_NPC_ATTRICHANGE::Init()
{
	m_SKID = SKID_NPC_ATTRICHANGE;
	this->SetType(4);
}

// OFFSET: 0x00600AC6
// FUNCTION: fn_12361
int SK_NPC_ATTRICHANGE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (((GetServerRandom(0, 20000)) % 4) + 1) * 20;
		data.data2 = GetServerRandom(0, 20000) % 10;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005FFFE9
// FUNCTION: fn_12285
void SK_NPC_CHANGEWATER::Init()
{
	m_SKID = SKID_NPC_CHANGEWATER;
	this->SetType(4);
}

// OFFSET: 0x006010E5
// FUNCTION: fn_12370
int SK_NPC_CHANGEWATER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (((GetServerRandom(0, 20000)) % 4) + 1) * 20;
		data.data2 = 1;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005FFF50
// FUNCTION: fn_12279
void SK_NPC_CHANGEGROUND::Init()
{
	m_SKID = SKID_NPC_CHANGEGROUND;
	this->SetType(4);
}

// OFFSET: 0x00600CE3
// FUNCTION: fn_12364
int SK_NPC_CHANGEGROUND::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (((GetServerRandom(0, 20000)) % 4) + 1) * 20;
		data.data2 = 2;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005FFF3C
// FUNCTION: fn_12278
void SK_NPC_CHANGEFIRE::Init()
{
	m_SKID = SKID_NPC_CHANGEFIRE;
	this->SetType(4);
}

// OFFSET: 0x00600C34
// FUNCTION: fn_12363
int SK_NPC_CHANGEFIRE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (((GetServerRandom(0, 20000)) % 4) + 1) * 20;
		data.data2 = 3;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005FFFFD
// FUNCTION: fn_12286
void SK_NPC_CHANGEWIND::Init()
{
	m_SKID = SKID_NPC_CHANGEWIND;
	this->SetType(4);
}

// OFFSET: 0x00601194
// FUNCTION: fn_12371
int SK_NPC_CHANGEWIND::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		int rnd = (((GetServerRandom(0, 20000)) % 4) + 1) * 20;
		data.data1 = rnd;
		data.data2 = 4;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005FFF78
// FUNCTION: fn_12281
void SK_NPC_CHANGEPOISON::Init()
{
	m_SKID = SKID_NPC_CHANGEPOISON;
	this->SetType(4);
}

// OFFSET: 0x00600E41
// FUNCTION: fn_12366
int SK_NPC_CHANGEPOISON::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (((GetServerRandom(0, 20000)) % 4) + 1) * 20;
		data.data2 = 5;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005FFF64
// FUNCTION: fn_12280
void SK_NPC_CHANGEHOLY::Init()
{
	m_SKID = SKID_NPC_CHANGEHOLY;
	this->SetType(4);
}

// OFFSET: 0x00600D92
// FUNCTION: fn_12365
int SK_NPC_CHANGEHOLY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (((GetServerRandom(0, 20000)) % 4) + 1) * 20;
		data.data2 = 6;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005FFF28
// FUNCTION: fn_12277
void SK_NPC_CHANGEDARKNESS::Init()
{
	m_SKID = SKID_NPC_CHANGEDARKNESS;
	this->SetType(4);
}

// OFFSET: 0x00600B85
// FUNCTION: fn_12362
int SK_NPC_CHANGEDARKNESS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (((GetServerRandom(0, 20000)) % 4) + 1) * 20;
		data.data2 = 7;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005FFF8C
// FUNCTION: fn_12282
void SK_NPC_CHANGETELEKINESIS::Init()
{
	m_SKID = SKID_NPC_CHANGETELEKINESIS;
	this->SetType(4);
}

// OFFSET: 0x00600EF0
// FUNCTION: fn_12367
int SK_NPC_CHANGETELEKINESIS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (((GetServerRandom(0, 20000)) % 4) + 1) * 20;
		data.data2 = 8;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005FFFA0
// FUNCTION: fn_12283
void SK_NPC_CHANGEUNDEAD2::Init()
{
	m_SKID = SKID_NPC_CHANGEUNDEAD2;
	this->SetType(4);
}

// OFFSET: 0x00600F9F
// FUNCTION: fn_12368
int SK_NPC_CHANGEUNDEAD2::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (((GetServerRandom(0, 20000)) % 4) + 1) * 20;
		data.data2 = 9;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, par4);
		break;
	}
	return 0;
}

// OFFSET: 0x0060003D
// FUNCTION: fn_12288
void SK_NPC_CRITICALSLASH::Init()
{
	m_attackRange = 7;
	m_SKID = SKID_NPC_CRITICALSLASH;
	this->SetType(1);
	m_pattern = 1;
}

// OFFSET: 0x00601404
// FUNCTION: fn_12375
int SK_NPC_CRITICALSLASH::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) * 10;
		data.data2 = (17 - skLevel) * 5;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTACKSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x00600011
// FUNCTION: fn_12287
void SK_NPC_COMBOATTACK::Init()
{
	m_attackRange = 7;
	m_SKID = SKID_NPC_COMBOATTACK;
	this->SetType(1);
	m_pattern = 1;
}

// OFFSET: 0x006012D3
// FUNCTION: fn_12373
int SK_NPC_COMBOATTACK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 120;
		data.data3 = skLevel + 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTACKSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x006002BC
// FUNCTION: fn_12303
void SK_NPC_GUIDEDATTACK::Init()
{
	m_attackRange = 7;
	m_SKID = SKID_NPC_GUIDEDATTACK;
	this->SetType(1);
	m_pattern = 1;
}

// OFFSET: 0x006018A1
// FUNCTION: fn_12383
int SK_NPC_GUIDEDATTACK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel * 15) + 35;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTACKSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x0060063C
// FUNCTION: fn_12331
void SK_NPC_SELFDESTRUCTION::Init()
{
	m_SKID = SKID_NPC_SELFDESTRUCTION;
	this->SetType(4);
	SetProperty(PROPERTY_FIRE);
	m_pattern = 2;
}

// OFFSET: 0x0060070B
// FUNCTION: fn_12338
void SK_NPC_SPLASHATTACK::Init()
{
	m_attackRange = 9;
	m_SKID = SKID_NPC_SPLASHATTACK;
	this->SetType(1);
	m_pattern = 1;
}

// OFFSET: 0x00602293
// FUNCTION: fn_12400
int SK_NPC_SPLASHATTACK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data3 = 0;
		data.data1 = 100;
		data.data2 = 100;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SPATTACKSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x00600777
// FUNCTION: fn_12341
void SK_NPC_SUICIDE::Init()
{
	m_SKID = SKID_NPC_SUICIDE;
	this->SetType(4);
}

// OFFSET: 0x006019D8
// FUNCTION: fn_12385
int SK_NPC_HANDICAPATTACK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 120;
		data.data2 = skLevel * 200;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTACKSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x00600524
// FUNCTION: fn_12321
void SK_NPC_POISON::Init()
{
	m_attackRange = 7;
	m_SKID = SKID_NPC_POISON;
	this->SetType(1);
	SetProperty(PROPERTY_POISON);
}

// OFFSET: 0x005FFEB2
// FUNCTION: fn_12274
void SK_NPC_BLINDATTACK::Init()
{
	m_attackRange = 7;
	m_SKID = SKID_NPC_BLINDATTACK;
	this->SetType(1);
	SetProperty(PROPERTY_DARKNESS);
}

// OFFSET: 0x006006A7
// FUNCTION: fn_12334
void SK_NPC_SILENCEATTACK::Init()
{
	m_attackRange = 7;
	m_SKID = SKID_NPC_SILENCEATTACK;
	this->SetType(1);
}

// OFFSET: 0x00600759
// FUNCTION: fn_12340
void SK_NPC_STUNATTACK::Init()
{
	m_attackRange = 7;
	m_SKID = SKID_NPC_STUNATTACK;
	this->SetType(1);
}

// OFFSET: 0x006004CD
// FUNCTION: fn_12319
void SK_NPC_PETRIFYATTACK::Init()
{
	m_attackRange = 7;
	m_SKID = SKID_NPC_PETRIFYATTACK;
	this->SetType(1);
	SetProperty(PROPERTY_GROUND);
}

// OFFSET: 0x00600069
// FUNCTION: fn_12289
void SK_NPC_CURSEATTACK::Init()
{
	m_attackRange = 7;
	m_SKID = SKID_NPC_CURSEATTACK;
	this->SetType(1);
	SetProperty(PROPERTY_DARKNESS);
}

// OFFSET: 0x006006C5
// FUNCTION: fn_12335
void SK_NPC_SLEEPATTACK::Init()
{
	m_attackRange = 7;
	m_SKID = SKID_NPC_SLEEPATTACK;
	this->SetType(1);
}

// OFFSET: 0x006005A2
// FUNCTION: fn_12325
void SK_NPC_RANDOMATTACK::Init()
{
	m_attackRange = 7;
	m_SKID = SKID_NPC_RANDOMATTACK;
	this->SetType(1);
}

// OFFSET: 0x00602096
// FUNCTION: fn_12397
int SK_NPC_RANDOMATTACK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		int property = GetServerRandom(0, 20000) % 9 + 1;
		SetProperty(property);
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTACKSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x00601F81
// FUNCTION: fn_12395
int SK_NPC_PROPERTYATTACK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTACKSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x00600831
// FUNCTION: fn_12348
void SK_NPC_WATERATTACK::Init()
{
	m_attackRange = 7;
	m_SKID = SKID_NPC_WATERATTACK;
	this->SetType(1);
	SetProperty(PROPERTY_WATER);
}

// OFFSET: 0x00600291
// FUNCTION: fn_12302
void SK_NPC_GROUNDATTACK::Init()
{
	m_attackRange = 7;
	m_SKID = SKID_NPC_GROUNDATTACK;
	this->SetType(1);
	SetProperty(PROPERTY_GROUND);
}

// OFFSET: 0x0060023B
// FUNCTION: fn_12300
void SK_NPC_FIREATTACK::Init()
{
	m_attackRange = 7;
	m_SKID = SKID_NPC_FIREATTACK;
	this->SetType(1);
	SetProperty(PROPERTY_FIRE);
}

// OFFSET: 0x006008D2
// FUNCTION: fn_12357
void SK_NPC_WINDATTACK::Init()
{
	m_attackRange = 7;
	m_SKID = SKID_NPC_WINDATTACK;
	this->SetType(1);
	SetProperty(PROPERTY_WIND);
}

// OFFSET: 0x0060054F
// FUNCTION: fn_12322
void SK_NPC_POISONATTACK::Init()
{
	m_attackRange = 7;
	m_SKID = SKID_NPC_POISONATTACK;
	this->SetType(1);
	SetProperty(PROPERTY_POISON);
}

// OFFSET: 0x0060037B
// FUNCTION: fn_12308
void SK_NPC_HOLYATTACK::Init()
{
	m_attackRange = 7;
	m_SKID = SKID_NPC_HOLYATTACK;
	this->SetType(1);
	SetProperty(PROPERTY_SAINT);
}

// OFFSET: 0x00600134
// FUNCTION: fn_12293
void SK_NPC_DARKNESSATTACK::Init()
{
	m_attackRange = 7;
	m_SKID = SKID_NPC_DARKNESSATTACK;
	this->SetType(1);
	SetProperty(PROPERTY_DARKNESS);
}

// OFFSET: 0x006007C7
// FUNCTION: fn_12345
void SK_NPC_TELEKINESISATTACK::Init()
{
	m_attackRange = 7;
	m_SKID = SKID_NPC_TELEKINESISATTACK;
	this->SetType(1);
	SetProperty(PROPERTY_TELEKINESIS);
}

// OFFSET: 0x00600436
// FUNCTION: fn_12315
void SK_NPC_MAGICALATTACK::Init()
{
	m_attackRange = 7;
	m_SKID = SKID_NPC_MAGICALATTACK;
	this->SetType(1);
	m_pattern = 2;
}

// OFFSET: 0x006004B9
// FUNCTION: fn_12318
void SK_NPC_METAMORPHOSIS::Init()
{
	m_SKID = SKID_NPC_METAMORPHOSIS;
	this->SetType(4);
}

// OFFSET: 0x0060058E
// FUNCTION: fn_12324
void SK_NPC_PROVOCATION::Init()
{
	m_SKID = SKID_NPC_PROVOCATION;
	this->SetType(4);
}

// OFFSET: 0x006006E3
// FUNCTION: fn_12336
void SK_NPC_SMOKING::Init()
{
	m_SKID = SKID_NPC_SMOKING;
	this->SetType(4);
}

// OFFSET: 0x0060079F
// FUNCTION: fn_12343
void SK_NPC_SUMMONSLAVE::Init()
{
	m_SKID = SKID_NPC_SUMMONSLAVE;
	this->SetType(4);
}

// OFFSET: 0x0060078B
// FUNCTION: fn_12342
void SK_NPC_SUMMONMONSTER::Init()
{
	m_SKID = SKID_NPC_SUMMONMONSTER;
	this->SetType(4);
}

// OFFSET: 0x006001DE
// FUNCTION: fn_12297
void SK_NPC_EMOTION::Init()
{
	m_SKID = SKID_NPC_EMOTION;
	this->SetType(4);
}

// OFFSET: 0x006007F2
// FUNCTION: fn_12346
void SK_NPC_TRANSFORMATION::Init()
{
	m_SKID = SKID_NPC_TRANSFORMATION;
	this->SetType(4);
}

// OFFSET: 0x00601243
// FUNCTION: fn_12372
int SK_NPC_CHARACTERSKILL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005FFEDE
// FUNCTION: fn_12275
void SK_NPC_BLOODDRAIN::Init()
{
	m_SKID = SKID_NPC_BLOODDRAIN;
	this->SetType(1);
	SetProperty(PROPERTY_DARKNESS);
	m_pattern = 1;
	m_attackRange = 7;
}

// OFFSET: 0x00600206
// FUNCTION: fn_12299
void SK_NPC_ENERGYDRAIN::Init()
{
	m_SKID = SKID_NPC_ENERGYDRAIN;
	this->SetType(1);
	SetProperty(PROPERTY_DARKNESS);
	m_attackRange = 9;
	m_pattern = 2;
}

// OFFSET: 0x006003F9
// FUNCTION: fn_12313
void SK_NPC_KEEPING::Init()
{
	m_SKID = SKID_NPC_KEEPING;
	this->SetType(4);
}

// OFFSET: 0x006000CA
// FUNCTION: fn_12291
void SK_NPC_DARKBREATH::Init()
{
	m_SKID = SKID_NPC_DARKBREATH;
	this->SetType(1);
	SetProperty(PROPERTY_DARKNESS);
	m_attackRange = 9;
	m_pattern = 2;
}

// OFFSET: 0x006014A4
// FUNCTION: fn_12376
int SK_NPC_DARKBREATH::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		if (skLevel > 5)
			data.data1 = 50;
		else
			data.data1 = 100 / ((6 - skLevel) * 2);
		data.data2 = 50;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTACKSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x00600095
// FUNCTION: fn_12290
void SK_NPC_DARKBLESSING::Init()
{
	m_SKID = SKID_NPC_DARKBLESSING;
	this->SetType(1);
	SetProperty(PROPERTY_DARKNESS);
	m_attackRange = 9;
	m_pattern = 2;
}

// OFFSET: 0x005FFE9E
// FUNCTION: fn_12273
void SK_NPC_BARRIER::Init()
{
	m_SKID = SKID_NPC_BARRIER;
	this->SetType(4);
}

// OFFSET: 0x006001CA
// FUNCTION: fn_12296
void SK_NPC_DEFENDER::Init()
{
	m_SKID = SKID_NPC_DEFENDER;
	this->SetType(4);
}

// OFFSET: 0x0060040D
// FUNCTION: fn_12314
void SK_NPC_LICK::Init()
{
	m_SKID = SKID_NPC_LICK;
	this->SetType(1);
	m_attackRange = 1;
	m_pattern = 1;
}

// OFFSET: 0x00601C8E
// FUNCTION: fn_12390
int SK_NPC_LICK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = (skLevel * 200) - 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x006002E8
// FUNCTION: fn_12304
void SK_NPC_HALLUCINATION::Init()
{
	m_SKID = SKID_NPC_HALLUCINATION;
	this->SetType(1);
	m_attackRange = 9;
	m_pattern = 2;
}

// OFFSET: 0x0060193C
// FUNCTION: fn_12384
int SK_NPC_HALLUCINATION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 20;
		data.data2 = 30000;
		data.data3 = (skLevel + skLevel) + 4;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x00600600
// FUNCTION: fn_12328
void SK_NPC_REBIRTH::Init()
{
	m_SKID = SKID_NPC_REBIRTH;
	this->SetType(4);
}

// OFFSET: 0x0060214E
// FUNCTION: fn_12398
int SK_NPC_REBIRTH::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		if (skLevel >= 5)
			data.data1 = 100;
		else if (skLevel <= 1)
			data.data1 = 20;
		else
			data.data1 = skLevel * 100 / 5;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOSELF, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x006005C0
// FUNCTION: fn_12326
void SK_NPC_RANDOMMOVE::Init()
{
	m_SKID = SKID_NPC_RANDOMMOVE;
	this->SetType(4);
}

// OFFSET: 0x006006F7
// FUNCTION: fn_12337
void SK_NPC_SPEEDUP::Init()
{
	m_SKID = SKID_NPC_SPEEDUP;
	this->SetType(4);
}

// OFFSET: 0x00600614
// FUNCTION: fn_12329
void SK_NPC_REVENGE::Init()
{
	m_SKID = SKID_NPC_REVENGE;
	this->SetType(4);
}

// OFFSET: 0x006000FF
// FUNCTION: fn_12292
void SK_NPC_DARKCROSS::Init()
{
	m_SKID = SKID_NPC_DARKCROSS;
	this->SetType(1);
	SetProperty(PROPERTY_DARKNESS);
	m_attackRange = 2;
	m_pattern = 1;
}

// OFFSET: 0x00601555
// FUNCTION: fn_12377
int SK_NPC_DARKCROSS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel * 35) + 100;
		data.data2 = 100;
		data.data3 = 2;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTACKSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x00600266
// FUNCTION: fn_12301
void SK_NPC_GRANDDARKNESS::Init()
{
	m_SKID = SKID_NPC_GRANDDARKNESS;
	this->SetType(4);
	SetProperty(PROPERTY_DARKNESS);
	m_pattern = 2;
}

// FOLDED: fn_12374
int SK_NPC_GRANDDARKNESS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	int* pos = (int*)par3;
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x00600160
// FUNCTION: fn_12294
void SK_NPC_DARKSTRIKE::Init()
{
	m_SKID = SKID_NPC_DARKSTRIKE;
	this->SetType(1);
	SetProperty(PROPERTY_DARKNESS);
	m_attackRange = 9;
	m_pattern = 2;
}

// OFFSET: 0x006015EE
// FUNCTION: fn_12378
int SK_NPC_DARKSTRIKE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = (skLevel + 1) / 2;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTACKSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x00600195
// FUNCTION: fn_12295
void SK_NPC_DARKTHUNDER::Init()
{
	m_SKID = SKID_NPC_DARKTHUNDER;
	this->SetType(1);
	SetProperty(PROPERTY_DARKNESS);
	m_attackRange = 9;
	m_pattern = 2;
}

// OFFSET: 0x00601687
// FUNCTION: fn_12379
int SK_NPC_DARKTHUNDER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x00600737
// FUNCTION: fn_12339
void SK_NPC_STOP::Init()
{
	m_SKID = SKID_NPC_STOP;
	this->SetType(1);
	m_attackRange = 2;
}

// FOLDED: fn_12387
int SK_NPC_STOP::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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

// OFFSET: 0x0060085C
// FUNCTION: fn_12349
void SK_NPC_WEAPONBRAKER::Init()
{
	m_SKID = SKID_NPC_WEAPONBRAKER;
	this->SetType(4);
}

// OFFSET: 0x00602463
// FUNCTION: fn_12403
int SK_NPC_WEAPONBRAKER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel + skLevel;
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

// OFFSET: 0x005FFE5E
// FUNCTION: fn_12271
void SK_NPC_ARMORBRAKE::Init()
{
	m_SKID = SKID_NPC_ARMORBRAKE;
	this->SetType(1);
	m_attackRange = 2;
	m_pattern = 1;
}

// FOLDED: fn_12359
int SK_NPC_SHIELDBRAKE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 25;
		data.data2 = 120;
		data.data3 = 1;
		data.data4 = skLevel + skLevel;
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

// OFFSET: 0x0060034F
// FUNCTION: fn_12307
void SK_NPC_HELMBRAKE::Init()
{
	m_SKID = SKID_NPC_HELMBRAKE;
	this->SetType(1);
	m_attackRange = 2;
	m_pattern = 1;
}

// OFFSET: 0x00600667
// FUNCTION: fn_12332
void SK_NPC_SHIELDBRAKE::Init()
{
	m_SKID = SKID_NPC_SHIELDBRAKE;
	this->SetType(1);
	m_attackRange = 2;
	m_pattern = 1;
}

// OFFSET: 0x00600806
// FUNCTION: fn_12347
void SK_NPC_UNDEADATTACK::Init()
{
	m_attackRange = 7;
	m_SKID = SKID_NPC_UNDEADATTACK;
	this->SetType(1);
	SetProperty(PROPERTY_UNDEAD);
}

// OFFSET: 0x005FFFB4
// FUNCTION: fn_12284
void SK_NPC_CHANGEUNDEAD::Init()
{
	m_SKID = SKID_NPC_CHANGEUNDEAD;
	this->SetType(1);
	SetProperty(PROPERTY_UNDEAD);
	m_attackRange = 2;
	m_pattern = 1;
}

// OFFSET: 0x0060104E
// FUNCTION: fn_12369
int SK_NPC_CHANGEUNDEAD::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 120;
		data.data3 = 1;
		data.data4 = skLevel * 10;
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

// OFFSET: 0x0060057A
// FUNCTION: fn_12323
void SK_NPC_POWERUP::Init()
{
	m_SKID = SKID_NPC_POWERUP;
	this->SetType(4);
}

// OFFSET: 0x005FFE28
// FUNCTION: fn_12269
void SK_NPC_AGIUP::Init()
{
	m_SKID = SKID_NPC_AGIUP;
	this->SetType(4);
}

// OFFSET: 0x00600693
// FUNCTION: fn_12333
void SK_NPC_SIEGEMODE::Init()
{
	m_SKID = SKID_NPC_SIEGEMODE;
	this->SetType(4);
}

// OFFSET: 0x005FFF14
// FUNCTION: fn_12276
void SK_NPC_CALLSLAVE::Init()
{
	m_SKID = SKID_NPC_CALLSLAVE;
	this->SetType(4);
}

// OFFSET: 0x006003E5
// FUNCTION: fn_12312
void SK_NPC_INVISIBLE::Init()
{
	m_SKID = SKID_NPC_INVISIBLE;
	this->SetType(4);
}

// OFFSET: 0x00600628
// FUNCTION: fn_12330
void SK_NPC_RUN::Init()
{
	m_SKID = SKID_NPC_RUN;
	this->SetType(4);
}

// OFFSET: 0x006001F2
// FUNCTION: fn_12298
void SK_NPC_EMOTION_ON::Init()
{
	m_SKID = SKID_NPC_EMOTION_ON;
	this->SetType(4);
}

// OFFSET: 0x006007B3
// FUNCTION: fn_12344
void SK_NPC_TALK::Init()
{
	m_SKID = SKID_NPC_TALK;
	this->SetType(4);
}

// OFFSET: 0x0060032D
// FUNCTION: fn_12306
void SK_NPC_HELLPOWER::Init()
{
	m_SKID = SKID_NPC_HELLPOWER;
	this->SetType(16);
	m_attackRange = 7;
}

// FOLDED: fn_12387
int SK_NPC_HELLPOWER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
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

// OFFSET: 0x006008A4
// FUNCTION: fn_12354
void SK_NPC_WIDEHELLDIGNITY::Init()
{
	m_SKID = SKID_NPC_WIDEHELLDIGNITY;
	this->SetType(4);
}

// OFFSET: 0x006003BD
// FUNCTION: fn_12310
void SK_NPC_INVINCIBLE::Init()
{
	m_SKID = SKID_NPC_INVINCIBLE;
	this->SetType(4);
}

// OFFSET: 0x006003D1
// FUNCTION: fn_12311
void SK_NPC_INVINCIBLEOFF::Init()
{
	m_SKID = SKID_NPC_INVINCIBLEOFF;
	this->SetType(4);
}

// OFFSET: 0x005FFE3C
// FUNCTION: fn_12270
void SK_NPC_ALLHEAL::Init()
{
	m_SKID = SKID_NPC_ALLHEAL;
	this->SetType(16);
	m_attackRange = 9;
}

// FOLDED: fn_02893
int SK_MER_CRASH::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02894
int SK_MER_CRASH::GetVAL2(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }

// OFFSET: 0x006008FD
// FUNCTION: fn_12358
int SK_MER_CRASH::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GET_POSTDELAY:
		if (skLevel >= 1 && skLevel <= 10)
			return m_globalPostDelay[skLevel - 1];
		return 0;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, par4);
		break;
	}
	return 0;
}

// OFFSET: 0x00600897
// FUNCTION: fn_12353
void SK_NPC_WIDEHEALTHFEAR::Init()
{
	m_SKID = SKID_NPC_WIDEHEALTHFEAR;
}

// OFFSET: 0x00602687
// FUNCTION: fn_12407
int SK_NPC_WIDEHEALTHFEAR::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data = { 0 };
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_2, 700, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, par4);
		break;
	}
	return 0;
}

// OFFSET: 0x00600870
// FUNCTION: fn_12350
void SK_NPC_WIDEBODYBURNNING::Init()
{
	m_SKID = SKID_NPC_WIDEBODYBURNNING;
}

// OFFSET: 0x006024FB
// FUNCTION: fn_12404
int SK_NPC_WIDEBODYBURNNING::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data = { 0 };
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_2, 701, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, par4);
		break;
	}
	return 0;
}

// OFFSET: 0x0060088A
// FUNCTION: fn_12352
void SK_NPC_WIDEFROSTMISTY::Init()
{
	m_SKID = SKID_NPC_WIDEFROSTMISTY;
}

// OFFSET: 0x00602603
// FUNCTION: fn_12406
int SK_NPC_WIDEFROSTMISTY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data = { 0 };
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_2, 702, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, par4);
		break;
	}
	return 0;
}

// OFFSET: 0x0060087D
// FUNCTION: fn_12351
void SK_NPC_WIDECOLD::Init()
{
	m_SKID = SKID_NPC_WIDECOLD;
}

// OFFSET: 0x0060257F
// FUNCTION: fn_12405
int SK_NPC_WIDECOLD::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data = { 0 };
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_2, 703, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, par4);
		break;
	}
	return 0;
}

// OFFSET: 0x006008C5
// FUNCTION: fn_12356
void SK_NPC_WIDE_DEEP_SLEEP::Init()
{
	m_SKID = SKID_NPC_WIDE_DEEP_SLEEP;
}

// OFFSET: 0x0060278F
// FUNCTION: fn_12409
int SK_NPC_WIDE_DEEP_SLEEP::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data = { 0 };
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_2, 704, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, par4);
		break;
	}
	return 0;
}

// OFFSET: 0x006008B8
// FUNCTION: fn_12355
void SK_NPC_WIDESIREN::Init()
{
	m_SKID = SKID_NPC_WIDESIREN;
}

// OFFSET: 0x0060270B
// FUNCTION: fn_12408
int SK_NPC_WIDESIREN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data = { 0 };
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_2, 705, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, par4);
		break;
	}
	return 0;
}

// OFFSET: 0x006009AA
// FUNCTION: fn_12359
int SK_NPC_ARMORBRAKE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 25;
		data.data2 = 120;
		data.data3 = 1;
		data.data4 = skLevel + skLevel;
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

// FOLDED: fn_12359
int SK_NPC_HELMBRAKE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 25;
		data.data2 = 120;
		data.data3 = 1;
		data.data4 = skLevel + skLevel;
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

// OFFSET: 0x00600A42
// FUNCTION: fn_12360
int SK_NPC_ASSASSINCROSS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data = { 0 };
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_2, 2539, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, par4);
		break;
	}
	return 0;
}

// OFFSET: 0x00601727
// FUNCTION: fn_12380
int SK_NPC_DISSONANCE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data = { 0 };
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_2, 2540, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, par4);
		break;
	}
	return 0;
}

// OFFSET: 0x006023DF
// FUNCTION: fn_12402
int SK_NPC_UGLYDANCE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data = { 0 };
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_2, 2541, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, par4);
		break;
	}
	return 0;
}


// OFFSET: 0x005FF6C2
// FUNCTION: fn_12253
int SK_NPC_WIDECOLD::GetLifeTM(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005FF7BA
// FUNCTION: fn_12255
int SK_NPC_WIDE_DEEP_SLEEP::GetLifeTM(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005FF73E
// FUNCTION: fn_12254
int SK_NPC_WIDESIREN::GetLifeTM(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005FF023
// FUNCTION: fn_12240
int SK_NPC_DISSONANCE::GetDamage(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DamageTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (DamageTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005FF197
// FUNCTION: fn_12243
int SK_NPC_UGLYDANCE::GetDamage(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DamageTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (DamageTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005FFCBE
// FUNCTION: fn_12266
int SK_NPC_ASSASSINCROSS::GetPercentASP_UP(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ASP_UPTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (ASP_UPTbl)->value.GetValue(in_SKLevel - 1);
}

