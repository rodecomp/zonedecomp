// PC3rd2_Sorcerer.cpp - Sorcerer (3rd class 2) skills, elemental spirit control and the insignia
#include "AegisChanges.h"
#include "GameNames.h"
#include <vector>
#include <map>
#include "PC.h"
#include "ZoneEnums.h"
#include "SkillOperationAsb7.h"
#include "ZoneSkillGroupUniqueIDGenerator.h"
#include "EFFECTIVE_INFO.h"
#include "NPC.h"
#include "NPCElemental.h"
#include "Skill.h"
#include "SkillID.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfoMgr.h"
#include "MSG_TYPE.h"
#include "CInstantVar.h"
#include "PCSkill.h"
#include "ZoneProcessStuff.h"
#include "CharacterMgr.h"
#include "MapRes.h"
#include "PCStuff.h"
#include "SKILLATTACK_MSG.h"
#include "Skills/SK_SO_SPELLFIST.h"
#include "EStateTypeInfoCommon.h"
#include "Skills/SK_SO_PSYCHIC_WAVE.h"
#include "Skills/SK_SO_CLOUD_KILL.h"
#include "ITP.h"
#include "Skills/SK_SO_POISON_BUSTER.h"
#include "Skills/SK_SO_EARTHGRAVE.h"
#include "Skills/SK_SO_WARMER.h"
#include "Skills/SK_SO_VACUUM_EXTREME.h"
#include "Skills/SK_SO_VARETYR_SPEAR.h"
#include "Skills/SK_SO_DIAMONDDUST.h"
#include "Skills/SK_SO_STRIKING.h"
#include "Skills/SK_SO_FIRE_INSIGNIA.h"
#include "Skills/SK_SO_WATER_INSIGNIA.h"
#include "Skills/SK_SO_WIND_INSIGNIA.h"
#include "Skills/SK_SO_EARTH_INSIGNIA.h"
#include "Skills/SK_SO_EL_CURE.h"
#include "Skills/SK_SO_ARRULLO.h"
#include "Skills/SK_SO_SUMMON_AGNI.h"
#include "Skills/SK_SO_SUMMON_AQUA.h"
#include "Skills/SK_SO_SUMMON_VENTUS.h"
#include "Skills/SK_SO_SUMMON_TERA.h"
#include "Skills/SK_SO_EL_ACTION.h"
#include "Skills/SK_SO_EL_ANALYSIS.h"
#include "Skills/SK_SO_EL_CONTROL.h"
#include "PCElemental.h"
#include "Skills/SK_EL_CIRCLE_OF_FIRE.h"
#include "Skills/SK_EL_FIRE_CLOAK.h"
#include "Skills/SK_EL_FIRE_MANTLE.h"
#include "Skills/SK_EL_WATER_SCREEN.h"
#include "Skills/SK_EL_WATER_DROP.h"
#include "Skills/SK_EL_WATER_BARRIER.h"
#include "Skills/SK_EL_WIND_STEP.h"
#include "Skills/SK_EL_WIND_CURTAIN.h"
#include "Skills/SK_EL_ZEPHYR.h"
#include "Skills/SK_EL_SOLID_SKIN.h"
#include "Skills/SK_EL_STONE_SHIELD.h"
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


namespace {

// The elemental spirit casts a defensive or passive skill: no SP means a refusal, otherwise a queued command.
// OFFSET: 0x004CE589
// FUNCTION: fn_04867
void ELEMENTAL_AGNI_DEFENSIVE_SMALL(CNpcElemental* npc)
{
	static SK_EL_CIRCLE_OF_FIRE* cpSK_EL_CIRCLE_OF_FIRE = (SK_EL_CIRCLE_OF_FIRE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_CIRCLE_OF_FIRE);
	int spCost = cpSK_EL_CIRCLE_OF_FIRE->GetSPCost(1);
	if (npc->m_characterInfo.sp < spCost) {
		npc->OnMsg(npc, npc, CM_EMOTION, 9, 0, 0, MSGpar::CVar());
	} else {
		COMMAND_QUEUE cq;
		cq.commandID = USE_SKILL_IN;
		cq.executionTime = timeGetTime();
		cq.sender = npc->GetAccountID();
		cq.par1 = SKID_EL_CIRCLE_OF_FIRE;
		cq.par2 = npc->GetAccountID();
		cq.par3 = 1;
		cq.par4 = spCost;
		npc->InsertCommand(&cq);
	}
}

// OFFSET: 0x004CE488
// FUNCTION: fn_04866
void ELEMENTAL_AGNI_DEFENSIVE_MEDIUM(CNpcElemental* npc)
{
	static SK_EL_FIRE_CLOAK* cpSK_EL_FIRE_CLOAK = (SK_EL_FIRE_CLOAK*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_FIRE_CLOAK);
	int spCost = cpSK_EL_FIRE_CLOAK->GetSPCost(1);
	if (npc->m_characterInfo.sp < spCost) {
		npc->OnMsg(npc, npc, CM_EMOTION, 9, 0, 0, MSGpar::CVar());
	} else {
		COMMAND_QUEUE cq;
		cq.commandID = USE_SKILL_IN;
		cq.executionTime = timeGetTime();
		cq.sender = npc->GetAccountID();
		cq.par1 = SKID_EL_FIRE_CLOAK;
		cq.par2 = npc->GetAccountID();
		cq.par3 = 1;
		cq.par4 = spCost;
		npc->InsertCommand(&cq);
	}
}

// OFFSET: 0x004CE387
// FUNCTION: fn_04865
void ELEMENTAL_AGNI_DEFENSIVE_BIG(CNpcElemental* npc)
{
	static SK_EL_FIRE_MANTLE* cpSK_EL_FIRE_MANTLE = (SK_EL_FIRE_MANTLE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_FIRE_MANTLE);
	int spCost = cpSK_EL_FIRE_MANTLE->GetSPCost(1);
	if (npc->m_characterInfo.sp < spCost) {
		npc->OnMsg(npc, npc, CM_EMOTION, 9, 0, 0, MSGpar::CVar());
	} else {
		COMMAND_QUEUE cq;
		cq.commandID = USE_SKILL_IN;
		cq.executionTime = timeGetTime();
		cq.sender = npc->GetAccountID();
		cq.par1 = SKID_EL_FIRE_MANTLE;
		cq.par2 = npc->GetAccountID();
		cq.par3 = 1;
		cq.par4 = spCost;
		npc->InsertCommand(&cq);
	}
}

// OFFSET: 0x004CEB8F
// FUNCTION: fn_04873
void ELEMENTAL_AQUA_DEFENSIVE_SMALL(CNpcElemental* npc)
{
	static SK_EL_WATER_SCREEN* cpSK_EL_WATER_SCREEN = (SK_EL_WATER_SCREEN*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_WATER_SCREEN);
	int spCost = cpSK_EL_WATER_SCREEN->GetSPCost(1);
	if (npc->m_characterInfo.sp < spCost) {
		npc->OnMsg(npc, npc, CM_EMOTION, 9, 0, 0, MSGpar::CVar());
	} else {
		COMMAND_QUEUE cq;
		cq.commandID = USE_SKILL_IN;
		cq.executionTime = timeGetTime();
		cq.sender = npc->GetAccountID();
		cq.par1 = SKID_EL_WATER_SCREEN;
		cq.par2 = npc->GetAccountID();
		cq.par3 = 1;
		cq.par4 = spCost;
		npc->InsertCommand(&cq);
	}
}

// OFFSET: 0x004CEA8E
// FUNCTION: fn_04872
void ELEMENTAL_AQUA_DEFENSIVE_MEDIUM(CNpcElemental* npc)
{
	static SK_EL_WATER_DROP* cpSK_EL_WATER_DROP = (SK_EL_WATER_DROP*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_WATER_DROP);
	int spCost = cpSK_EL_WATER_DROP->GetSPCost(1);
	if (npc->m_characterInfo.sp < spCost) {
		npc->OnMsg(npc, npc, CM_EMOTION, 9, 0, 0, MSGpar::CVar());
	} else {
		COMMAND_QUEUE cq;
		cq.commandID = USE_SKILL_IN;
		cq.executionTime = timeGetTime();
		cq.sender = npc->GetAccountID();
		cq.par1 = SKID_EL_WATER_DROP;
		cq.par2 = npc->GetAccountID();
		cq.par3 = 1;
		cq.par4 = spCost;
		npc->InsertCommand(&cq);
	}
}

// OFFSET: 0x004CE98D
// FUNCTION: fn_04871
void ELEMENTAL_AQUA_DEFENSIVE_BIG(CNpcElemental* npc)
{
	static SK_EL_WATER_BARRIER* cpSK_EL_WATER_BARRIER = (SK_EL_WATER_BARRIER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_WATER_BARRIER);
	int spCost = cpSK_EL_WATER_BARRIER->GetSPCost(1);
	if (npc->m_characterInfo.sp < spCost) {
		npc->OnMsg(npc, npc, CM_EMOTION, 9, 0, 0, MSGpar::CVar());
	} else {
		COMMAND_QUEUE cq;
		cq.commandID = USE_SKILL_IN;
		cq.executionTime = timeGetTime();
		cq.sender = npc->GetAccountID();
		cq.par1 = SKID_EL_WATER_BARRIER;
		cq.par2 = npc->GetAccountID();
		cq.par3 = 1;
		cq.par4 = spCost;
		npc->InsertCommand(&cq);
	}
}

// OFFSET: 0x004CF79B
// FUNCTION: fn_04885
void ELEMENTAL_VENTUS_DEFENSIVE_SMALL(CNpcElemental* npc)
{
	static SK_EL_WIND_STEP* cpSK_EL_WIND_STEP = (SK_EL_WIND_STEP*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_WIND_STEP);
	int spCost = cpSK_EL_WIND_STEP->GetSPCost(1);
	if (npc->m_characterInfo.sp < spCost) {
		npc->OnMsg(npc, npc, CM_EMOTION, 9, 0, 0, MSGpar::CVar());
	} else {
		COMMAND_QUEUE cq;
		cq.commandID = USE_SKILL_IN;
		cq.executionTime = timeGetTime();
		cq.sender = npc->GetAccountID();
		cq.par1 = SKID_EL_WIND_STEP;
		cq.par2 = npc->GetAccountID();
		cq.par3 = 1;
		cq.par4 = spCost;
		npc->InsertCommand(&cq);
	}
}

// OFFSET: 0x004CF69A
// FUNCTION: fn_04884
void ELEMENTAL_VENTUS_DEFENSIVE_MEDIUM(CNpcElemental* npc)
{
	static SK_EL_WIND_CURTAIN* cpSK_EL_WIND_CURTAIN = (SK_EL_WIND_CURTAIN*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_WIND_CURTAIN);
	int spCost = cpSK_EL_WIND_CURTAIN->GetSPCost(1);
	if (npc->m_characterInfo.sp < spCost) {
		npc->OnMsg(npc, npc, CM_EMOTION, 9, 0, 0, MSGpar::CVar());
	} else {
		COMMAND_QUEUE cq;
		cq.commandID = USE_SKILL_IN;
		cq.executionTime = timeGetTime();
		cq.sender = npc->GetAccountID();
		cq.par1 = SKID_EL_WIND_CURTAIN;
		cq.par2 = npc->GetAccountID();
		cq.par3 = 1;
		cq.par4 = spCost;
		npc->InsertCommand(&cq);
	}
}

// OFFSET: 0x004CF599
// FUNCTION: fn_04883
void ELEMENTAL_VENTUS_DEFENSIVE_BIG(CNpcElemental* npc)
{
	static SK_EL_ZEPHYR* cpSK_EL_ZEPHYR = (SK_EL_ZEPHYR*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_ZEPHYR);
	int spCost = cpSK_EL_ZEPHYR->GetSPCost(1);
	if (npc->m_characterInfo.sp < spCost) {
		npc->OnMsg(npc, npc, CM_EMOTION, 9, 0, 0, MSGpar::CVar());
	} else {
		COMMAND_QUEUE cq;
		cq.commandID = USE_SKILL_IN;
		cq.executionTime = timeGetTime();
		cq.sender = npc->GetAccountID();
		cq.par1 = SKID_EL_ZEPHYR;
		cq.par2 = npc->GetAccountID();
		cq.par3 = 1;
		cq.par4 = spCost;
		npc->InsertCommand(&cq);
	}
}

// OFFSET: 0x004CF195
// FUNCTION: fn_04879
void ELEMENTAL_TERA_DEFENSIVE_SMALL(CNpcElemental* npc)
{
	static SK_EL_SOLID_SKIN* cpSK_EL_SOLID_SKIN = (SK_EL_SOLID_SKIN*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_SOLID_SKIN);
	int spCost = cpSK_EL_SOLID_SKIN->GetSPCost(1);
	if (npc->m_characterInfo.sp < spCost) {
		npc->OnMsg(npc, npc, CM_EMOTION, 9, 0, 0, MSGpar::CVar());
	} else {
		COMMAND_QUEUE cq;
		cq.commandID = USE_SKILL_IN;
		cq.executionTime = timeGetTime();
		cq.sender = npc->GetAccountID();
		cq.par1 = SKID_EL_SOLID_SKIN;
		cq.par2 = npc->GetAccountID();
		cq.par3 = 1;
		cq.par4 = spCost;
		npc->InsertCommand(&cq);
	}
}

void ELEMENTAL_TERA_DEFENSIVE_MEDIUM(CNpcElemental* npc)
{
	static SK_EL_STONE_SHIELD* cpSK_EL_STONE_SHIELD = (SK_EL_STONE_SHIELD*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_STONE_SHIELD);
	int spCost = cpSK_EL_STONE_SHIELD->GetSPCost(1);
	if (npc->m_characterInfo.sp < spCost) {
		npc->OnMsg(npc, npc, CM_EMOTION, 9, 0, 0, MSGpar::CVar());
	} else {
		COMMAND_QUEUE cq;
		cq.commandID = USE_SKILL_IN;
		cq.executionTime = timeGetTime();
		cq.sender = npc->GetAccountID();
		cq.par1 = SKID_EL_STONE_SHIELD;
		cq.par2 = npc->GetAccountID();
		cq.par3 = 1;
		cq.par4 = spCost;
		npc->InsertCommand(&cq);
	}
}

void ELEMENTAL_TERA_DEFENSIVE_BIG(CNpcElemental* npc)
{
	static SK_EL_POWER_OF_GAIA* cpSK_EL_POWER_OF_GAIA = (SK_EL_POWER_OF_GAIA*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_POWER_OF_GAIA);
	int spCost = cpSK_EL_POWER_OF_GAIA->GetSPCost(1);
	if (npc->m_characterInfo.sp < spCost) {
		npc->OnMsg(npc, npc, CM_EMOTION, 9, 0, 0, MSGpar::CVar());
	} else {
		COMMAND_QUEUE cq;
		cq.commandID = USE_SKILL_IN;
		cq.executionTime = timeGetTime();
		cq.sender = npc->GetAccountID();
		cq.par1 = SKID_EL_POWER_OF_GAIA;
		cq.par2 = npc->GetAccountID();
		cq.par3 = 1;
		cq.par4 = spCost;
		npc->InsertCommand(&cq);
	}
}

// OFFSET: 0x004CE88C
// FUNCTION: fn_04870
void ELEMENTAL_AGNI_PASSIVE_SMALL(CNpcElemental* npc)
{
	static SK_EL_PYROTECHNIC* cpSK_EL_PYROTECHNIC = (SK_EL_PYROTECHNIC*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_PYROTECHNIC);
	int spCost = cpSK_EL_PYROTECHNIC->GetSPCost(1);
	if (npc->m_characterInfo.sp < spCost) {
		npc->OnMsg(npc, npc, CM_EMOTION, 9, 0, 0, MSGpar::CVar());
	} else {
		COMMAND_QUEUE cq;
		cq.commandID = USE_SKILL_IN;
		cq.executionTime = timeGetTime();
		cq.sender = npc->GetAccountID();
		cq.par1 = SKID_EL_PYROTECHNIC;
		cq.par2 = npc->GetAccountID();
		cq.par3 = 1;
		cq.par4 = spCost;
		npc->InsertCommand(&cq);
	}
}

// OFFSET: 0x004CE78B
// FUNCTION: fn_04869
void ELEMENTAL_AGNI_PASSIVE_MEDIUM(CNpcElemental* npc)
{
	static SK_EL_HEATER* cpSK_EL_HEATER = (SK_EL_HEATER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_HEATER);
	int spCost = cpSK_EL_HEATER->GetSPCost(1);
	if (npc->m_characterInfo.sp < spCost) {
		npc->OnMsg(npc, npc, CM_EMOTION, 9, 0, 0, MSGpar::CVar());
	} else {
		COMMAND_QUEUE cq;
		cq.commandID = USE_SKILL_IN;
		cq.executionTime = timeGetTime();
		cq.sender = npc->GetAccountID();
		cq.par1 = SKID_EL_HEATER;
		cq.par2 = npc->GetAccountID();
		cq.par3 = 1;
		cq.par4 = spCost;
		npc->InsertCommand(&cq);
	}
}

// OFFSET: 0x004CE68A
// FUNCTION: fn_04868
void ELEMENTAL_AGNI_PASSIVE_BIG(CNpcElemental* npc)
{
	static SK_EL_TROPIC* cpSK_EL_TROPIC = (SK_EL_TROPIC*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_TROPIC);
	int spCost = cpSK_EL_TROPIC->GetSPCost(1);
	if (npc->m_characterInfo.sp < spCost) {
		npc->OnMsg(npc, npc, CM_EMOTION, 9, 0, 0, MSGpar::CVar());
	} else {
		COMMAND_QUEUE cq;
		cq.commandID = USE_SKILL_IN;
		cq.executionTime = timeGetTime();
		cq.sender = npc->GetAccountID();
		cq.par1 = SKID_EL_TROPIC;
		cq.par2 = npc->GetAccountID();
		cq.par3 = 1;
		cq.par4 = spCost;
		npc->InsertCommand(&cq);
	}
}

void ELEMENTAL_AQUA_PASSIVE_SMALL(CNpcElemental* npc)
{
	static SK_EL_AQUAPLAY* cpSK_EL_AQUAPLAY = (SK_EL_AQUAPLAY*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_AQUAPLAY);
	int spCost = cpSK_EL_AQUAPLAY->GetSPCost(1);
	if (npc->m_characterInfo.sp < spCost) {
		npc->OnMsg(npc, npc, CM_EMOTION, 9, 0, 0, MSGpar::CVar());
	} else {
		COMMAND_QUEUE cq;
		cq.commandID = USE_SKILL_IN;
		cq.executionTime = timeGetTime();
		cq.sender = npc->GetAccountID();
		cq.par1 = SKID_EL_AQUAPLAY;
		cq.par2 = npc->GetAccountID();
		cq.par3 = 1;
		cq.par4 = spCost;
		npc->InsertCommand(&cq);
	}
}

void ELEMENTAL_AQUA_PASSIVE_MEDIUM(CNpcElemental* npc)
{
	static SK_EL_COOLER* cpSK_EL_COOLER = (SK_EL_COOLER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_COOLER);
	int spCost = cpSK_EL_COOLER->GetSPCost(1);
	if (npc->m_characterInfo.sp < spCost) {
		npc->OnMsg(npc, npc, CM_EMOTION, 9, 0, 0, MSGpar::CVar());
	} else {
		COMMAND_QUEUE cq;
		cq.commandID = USE_SKILL_IN;
		cq.executionTime = timeGetTime();
		cq.sender = npc->GetAccountID();
		cq.par1 = SKID_EL_COOLER;
		cq.par2 = npc->GetAccountID();
		cq.par3 = 1;
		cq.par4 = spCost;
		npc->InsertCommand(&cq);
	}
}

// OFFSET: 0x004CEC90
// FUNCTION: fn_04874
void ELEMENTAL_AQUA_PASSIVE_BIG(CNpcElemental* npc)
{
	static SK_EL_CHILLY_AIR* cpSK_EL_CHILLY_AIR = (SK_EL_CHILLY_AIR*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_CHILLY_AIR);
	int spCost = cpSK_EL_CHILLY_AIR->GetSPCost(1);
	if (npc->m_characterInfo.sp < spCost) {
		npc->OnMsg(npc, npc, CM_EMOTION, 9, 0, 0, MSGpar::CVar());
	} else {
		COMMAND_QUEUE cq;
		cq.commandID = USE_SKILL_IN;
		cq.executionTime = timeGetTime();
		cq.sender = npc->GetAccountID();
		cq.par1 = SKID_EL_CHILLY_AIR;
		cq.par2 = npc->GetAccountID();
		cq.par3 = 1;
		cq.par4 = spCost;
		npc->InsertCommand(&cq);
	}
}

// OFFSET: 0x004CFA9E
// FUNCTION: fn_04888
void ELEMENTAL_VENTUS_PASSIVE_SMALL(CNpcElemental* npc)
{
	static SK_EL_GUST* cpSK_EL_GUST = (SK_EL_GUST*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_GUST);
	int spCost = cpSK_EL_GUST->GetSPCost(1);
	if (npc->m_characterInfo.sp < spCost) {
		npc->OnMsg(npc, npc, CM_EMOTION, 9, 0, 0, MSGpar::CVar());
	} else {
		COMMAND_QUEUE cq;
		cq.commandID = USE_SKILL_IN;
		cq.executionTime = timeGetTime();
		cq.sender = npc->GetAccountID();
		cq.par1 = SKID_EL_GUST;
		cq.par2 = npc->GetAccountID();
		cq.par3 = 1;
		cq.par4 = spCost;
		npc->InsertCommand(&cq);
	}
}

// OFFSET: 0x004CF99D
// FUNCTION: fn_04887
void ELEMENTAL_VENTUS_PASSIVE_MEDIUM(CNpcElemental* npc)
{
	static SK_EL_BLAST* cpSK_EL_BLAST = (SK_EL_BLAST*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_BLAST);
	int spCost = cpSK_EL_BLAST->GetSPCost(1);
	if (npc->m_characterInfo.sp < spCost) {
		npc->OnMsg(npc, npc, CM_EMOTION, 9, 0, 0, MSGpar::CVar());
	} else {
		COMMAND_QUEUE cq;
		cq.commandID = USE_SKILL_IN;
		cq.executionTime = timeGetTime();
		cq.sender = npc->GetAccountID();
		cq.par1 = SKID_EL_BLAST;
		cq.par2 = npc->GetAccountID();
		cq.par3 = 1;
		cq.par4 = spCost;
		npc->InsertCommand(&cq);
	}
}

// OFFSET: 0x004CF89C
// FUNCTION: fn_04886
void ELEMENTAL_VENTUS_PASSIVE_BIG(CNpcElemental* npc)
{
	static SK_EL_WILD_STORM* cpSK_EL_WILD_STORM = (SK_EL_WILD_STORM*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_WILD_STORM);
	int spCost = cpSK_EL_WILD_STORM->GetSPCost(1);
	if (npc->m_characterInfo.sp < spCost) {
		npc->OnMsg(npc, npc, CM_EMOTION, 9, 0, 0, MSGpar::CVar());
	} else {
		COMMAND_QUEUE cq;
		cq.commandID = USE_SKILL_IN;
		cq.executionTime = timeGetTime();
		cq.sender = npc->GetAccountID();
		cq.par1 = SKID_EL_WILD_STORM;
		cq.par2 = npc->GetAccountID();
		cq.par3 = 1;
		cq.par4 = spCost;
		npc->InsertCommand(&cq);
	}
}

// OFFSET: 0x004CF498
// FUNCTION: fn_04882
void ELEMENTAL_TERA_PASSIVE_SMALL(CNpcElemental* npc)
{
	static SK_EL_PETROLOGY* cpSK_EL_PETROLOGY = (SK_EL_PETROLOGY*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_PETROLOGY);
	int spCost = cpSK_EL_PETROLOGY->GetSPCost(1);
	if (npc->m_characterInfo.sp < spCost) {
		npc->OnMsg(npc, npc, CM_EMOTION, 9, 0, 0, MSGpar::CVar());
	} else {
		COMMAND_QUEUE cq;
		cq.commandID = USE_SKILL_IN;
		cq.executionTime = timeGetTime();
		cq.sender = npc->GetAccountID();
		cq.par1 = SKID_EL_PETROLOGY;
		cq.par2 = npc->GetAccountID();
		cq.par3 = 1;
		cq.par4 = spCost;
		npc->InsertCommand(&cq);
	}
}

// OFFSET: 0x004CF397
// FUNCTION: fn_04881
void ELEMENTAL_TERA_PASSIVE_MEDIUM(CNpcElemental* npc)
{
	static SK_EL_CURSED_SOIL* cpSK_EL_CURSED_SOIL = (SK_EL_CURSED_SOIL*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_CURSED_SOIL);
	int spCost = cpSK_EL_CURSED_SOIL->GetSPCost(1);
	if (npc->m_characterInfo.sp < spCost) {
		npc->OnMsg(npc, npc, CM_EMOTION, 9, 0, 0, MSGpar::CVar());
	} else {
		COMMAND_QUEUE cq;
		cq.commandID = USE_SKILL_IN;
		cq.executionTime = timeGetTime();
		cq.sender = npc->GetAccountID();
		cq.par1 = SKID_EL_CURSED_SOIL;
		cq.par2 = npc->GetAccountID();
		cq.par3 = 1;
		cq.par4 = spCost;
		npc->InsertCommand(&cq);
	}
}

// OFFSET: 0x004CF296
// FUNCTION: fn_04880
void ELEMENTAL_TERA_PASSIVE_BIG(CNpcElemental* npc)
{
	static SK_EL_UPHEAVAL* cpSK_EL_UPHEAVAL = (SK_EL_UPHEAVAL*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_UPHEAVAL);
	int spCost = cpSK_EL_UPHEAVAL->GetSPCost(1);
	if (npc->m_characterInfo.sp < spCost) {
		npc->OnMsg(npc, npc, CM_EMOTION, 9, 0, 0, MSGpar::CVar());
	} else {
		COMMAND_QUEUE cq;
		cq.commandID = USE_SKILL_IN;
		cq.executionTime = timeGetTime();
		cq.sender = npc->GetAccountID();
		cq.par1 = SKID_EL_UPHEAVAL;
		cq.par2 = npc->GetAccountID();
		cq.par3 = 1;
		cq.par4 = spCost;
		npc->InsertCommand(&cq);
	}
}


typedef void (*ELEMENTAL_FUNC)(CNpcElemental*);
typedef std::map<int, std::map<int, std::map<int, ELEMENTAL_FUNC> > > ELEMENTAL_FUNC_TBL;

// OFFSET: 0x004CFDEA
// FUNCTION: fn_04891
ELEMENTAL_FUNC_TBL GetFuncTbl()
{
	ELEMENTAL_FUNC_TBL tbl;
	tbl[1][1][2] = ELEMENTAL_AGNI_DEFENSIVE_SMALL;
	tbl[1][2][2] = ELEMENTAL_AGNI_DEFENSIVE_MEDIUM;
	tbl[1][3][2] = ELEMENTAL_AGNI_DEFENSIVE_BIG;
	tbl[1][1][1] = ELEMENTAL_AGNI_PASSIVE_SMALL;
	tbl[1][2][1] = ELEMENTAL_AGNI_PASSIVE_MEDIUM;
	tbl[1][3][1] = ELEMENTAL_AGNI_PASSIVE_BIG;
	tbl[2][1][2] = ELEMENTAL_AQUA_DEFENSIVE_SMALL;
	tbl[2][2][2] = ELEMENTAL_AQUA_DEFENSIVE_MEDIUM;
	tbl[2][3][2] = ELEMENTAL_AQUA_DEFENSIVE_BIG;
	tbl[2][1][1] = ELEMENTAL_AQUA_PASSIVE_SMALL;
	tbl[2][2][1] = ELEMENTAL_AQUA_PASSIVE_MEDIUM;
	tbl[2][3][1] = ELEMENTAL_AQUA_PASSIVE_BIG;
	tbl[3][1][2] = ELEMENTAL_VENTUS_DEFENSIVE_SMALL;
	tbl[3][2][2] = ELEMENTAL_VENTUS_DEFENSIVE_MEDIUM;
	tbl[3][3][2] = ELEMENTAL_VENTUS_DEFENSIVE_BIG;
	tbl[3][1][1] = ELEMENTAL_VENTUS_PASSIVE_SMALL;
	tbl[3][2][1] = ELEMENTAL_VENTUS_PASSIVE_MEDIUM;
	tbl[3][3][1] = ELEMENTAL_VENTUS_PASSIVE_BIG;
	tbl[4][1][2] = ELEMENTAL_TERA_DEFENSIVE_SMALL;
	tbl[4][2][2] = ELEMENTAL_TERA_DEFENSIVE_MEDIUM;
	tbl[4][3][2] = ELEMENTAL_TERA_DEFENSIVE_BIG;
	tbl[4][1][1] = ELEMENTAL_TERA_PASSIVE_SMALL;
	tbl[4][2][1] = ELEMENTAL_TERA_PASSIVE_MEDIUM;
	tbl[4][3][1] = ELEMENTAL_TERA_PASSIVE_BIG;
	return tbl;
}

void ELEMENTAL_NOOP(CNpcElemental*)
{
}

// OFFSET: 0x004CFD22
// FUNCTION: fn_04890
ELEMENTAL_FUNC GetElementalControlFuncPtr(ElementalStuff::enumKind kind, ElementalStuff::enumScale scale, ElementalStuff::enumMODE mode)
{
	static ELEMENTAL_FUNC_TBL tbl = GetFuncTbl();
	ELEMENTAL_FUNC fn = tbl[kind][scale][mode];
	return fn != NULL ? fn : ELEMENTAL_NOOP;
}

}  // namespace

// OFFSET: 0x004D0527
// FUNCTION: fn_04892
CNpcElemental* CPC::GetNpcElemental() const
{
	unsigned long aid = m_Elemental.GetAID();
	if (aid == 0) return NULL;
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(aid, 1);
	return (CNpcElemental*)((ch != NULL && ch->GetType() == NPC_ELEMENTAL_TYPE) ? ch : NULL);
}

// OFFSET: 0x004CE364
// FUNCTION: fn_04864
void CPC::ClearElemental()
{
	CNpcElemental* npc = GetNpcElemental();
	if (npc != NULL) {
		CCharacterMgr::GetObj()->SendMsg(this, npc, CM_DISAPPEAR, 0, 0, 0, MSGpar::CVar());
	}
}

// --- sorc55: the SO_* skills ---

// OFFSET: 0x004CE2D7
// FUNCTION: fn_04863
void AddPropertyWalkList(std::map<unsigned short, fatsovector<unsigned long> >* in_List,
	const unsigned short in_Key, unsigned long in_AID)
{
	std::map<unsigned short, fatsovector<unsigned long> >::iterator it = in_List->find(in_Key);
	if (it == in_List->end())
	{
		in_List->insert(std::make_pair(in_Key, fatsovector<unsigned long>(16, in_AID)));
	}
	else
	{
		it->second.push_back(in_AID);
	}
}

// OFFSET: 0x004D055E
// FUNCTION: fn_04893
void RemoveRropertyWalkList_Oldest(std::map<unsigned short, fatsovector<unsigned long> >* in_List,
	unsigned short in_Key, int in_Max)
{
	std::map<unsigned short, fatsovector<unsigned long> >::iterator it = in_List->find(in_Key);
	if (it == in_List->end())
		return;
	if (it->second.size() >= (unsigned int)in_Max)
	{
		fatsovector<unsigned long>::iterator oldest = it->second.begin();
		if (oldest != it->second.end())
		{
			CCharacterMgr::GetObj()->SendMsg((CCharacter*)NULL, *oldest, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
			it->second.erase(oldest);
		}
	}
}

// OFFSET: 0x004D1CEB
// FUNCTION: fn_04910
CActor::SKILL_RETURN CPC::SO_PROPERTYWALK(const MSG_TYPE_SKILLDATA& in_Data, int in_Par)
{
	CSkillTypeInfo2* cp = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)in_Data.SKID);
	this->ReduceSPByUseSkill(in_Data.spCost);
	if (this->SetEffective(EFST_PROPERTYWALK, (cp->GetData(0x2719, in_Data.skLevel)), in_Data.SKID, in_Data.skLevel, in_Par, 0) != 0)
		this->SetInstantVar((CInstantVar::enumVAR)0x1e, 0);
	return (SKILL_RETURN)3;
}

// OFFSET: 0x004D1D66
// FUNCTION: fn_04911
void CPC::SO_PROPERTYWALK_InstallActor(int in_xPos, int in_yPos)
{
	std::vector<CSkill*> skillList;
	if (CCharacterMgr::GetObj()->GetSkillList(in_xPos, in_yPos, skillList, NULL, this->GetMapRes()) != 0)
		return;

	const EFFECTIVE_INFO* eff = this->GetEffectiveInfo(0x1af);
	const int SKID = eff->val[0];
	const int skLevel = eff->val[1];
	CSkillTypeInfo2* cp = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)SKID);
	const int maxCnt = cp->GetData(0x271a, skLevel);
	const int cnt = this->GetInstantVar((CInstantVar::enumVAR)0x1e);
	if (maxCnt <= cnt)
	{
		this->ResetEffective(EFST_PROPERTYWALK, 0);
		return;
	}
	{
		RemoveRropertyWalkList_Oldest(&m_PropertyWalkList, (unsigned short)SKID, maxCnt);
		const int unitID = eff->val[2];
		const int lifeTM = cp->GetData(0x272c, skLevel);
		const int pattern = GetServerRandom(1, 3);
		CSkill* skill = CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), in_xPos,
			in_yPos, this->GetMapRes(), unitID, this->GetAccountID(), timeGetTime() + lifeTM, (short)skLevel,
			(unsigned short)SKID, pattern, 0, 0, -1);
		if (skill != NULL)
		{
			AddPropertyWalkList(&m_PropertyWalkList, (unsigned short)SKID, skill->GetAccountID());
			const int newCnt = cnt + 1;
			this->SetInstantVar((CInstantVar::enumVAR)0x1e, newCnt);
			if (maxCnt <= newCnt)
				this->ResetEffective(EFST_PROPERTYWALK, 0);
		}
	}
}

// OFFSET: 0x004D1F04
// FUNCTION: fn_04912
void CPC::SO_PROPERTYWALK_OnTouched(CCharacter* in_cpCaster, unsigned long in_SKID, short in_Level, int in_xPos,
	int in_yPos, unsigned long in_TargetAID)
{
	CCharacter* target = CCharacterMgr::GetObj()->FindCharacter(in_TargetAID, 3);
	if (target == NULL)
		return;
	if (in_cpCaster->IsTarget(this, 0) == 0)
		return;
	SKILLATTACK_MSG msg;
	msg.SKID = (unsigned short)in_SKID;
	msg.targetAID = in_cpCaster->GetAccountID();
	msg.srcAID = in_TargetAID;
	msg.actionType = ACTION_SPLASH;
	msg.m_SKLevel = in_Level;
	msg.skLevel = in_Level;
	msg.m_Cell1 = (short)in_xPos;
	msg.m_Cell2 = (short)in_yPos;
	// the touched PC (this) takes the hit; the property-walk skill object (in_TargetAID) only has to exist
	int dmg = (int)((short)m_characterInfo.clevel * in_Level * 0x3c / 100.0);
	static_cast<CActor*>(this)->SkillAttack(&msg, dmg, 100, 0);
	CCharacterMgr::GetObj()->SendMsg(this, in_TargetAID, CM_SKILLOBJ_DECLIFECOUNT, 0, 0, 0, MSGpar::CVar());
	CCharacterMgr::GetObj()->SendMsg(this, in_cpCaster, CM_SETINVINCIBLE, 0xc8, in_SKID, 0, MSGpar::CVar());
}

bool IsOn_SA_LANDPROTECTOR(CCharacter* in_cpCharacter);

// OFFSET: 0x004D2208
// FUNCTION: fn_04915
CActor::SKILL_RETURN CPC::SO_SPELLFIST(const MSG_TYPE_SKILLDATA& in_Data)
{
	static CSkillTypeInfo2* cp = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SO_SPELLFIST);
	COMMAND_QUEUE* cmd = this->SearchCommand(USE_SKILL_IN);
	if (cmd == NULL)
		return SKILL_RETURN_FAIL_CONDITION;
	int skid = cmd->par1;
	if (!g_skillTypeInfoMgr.IsSkillCategory((unsigned short)skid, 1))
		return SKILL_RETURN_FAIL_CONDITION;
	int lvl = cmd->par3;
	int spCost = g_skillTypeInfoMgr.GetSkillSPCost((unsigned short)skid, (short)lvl) / 2 + in_Data.spCost;
	this->ReduceSPByUseSkill(spCost);
	this->CancelCasting(1);
	this->SetEffective(EFST_SPELLFIST, ((SK_SO_SPELLFIST*)cp)->GetLifeTM(in_Data.skLevel), ((SK_SO_SPELLFIST*)cp)->GetAtkCnt(in_Data.skLevel),
		cp->GetATKPercent(in_Data.skLevel), ESTATE_SPELLFIST::lcVar(skid, lvl), 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004D1FF9
// FUNCTION: fn_04913
CActor::SKILL_RETURN CPC::SO_PSYCHIC_WAVE(const MSG_TYPE_SKILLDATA& in_Data)
{
	static CSkillTypeInfo2* cp = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SO_PSYCHIC_WAVE);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int cnt = ((SK_SO_PSYCHIC_WAVE*)cp)->GetRepeatAtkCnt(in_Data.skLevel);
	const int lifeTM = (cnt + 10) * 500;
	this->NotifyGroundSkillUsing((unsigned short)in_Data.SKID, (short)in_Data.skLevel, (short)in_Data.xPos,
		(short)in_Data.yPos, timeGetTime());
	CSkill* skill = CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(),
		in_Data.xPos, in_Data.yPos, m_mapRes, 0xdf, this->GetAccountID(), timeGetTime() + lifeTM,
		(short)in_Data.skLevel, (unsigned short)in_Data.SKID, cnt, 0, 0, -1);
	return skill != NULL ? SKILL_RETURN_SUCCESS : SKILL_RETURN_FAIL;
}

// OFFSET: 0x004D2140
// FUNCTION: fn_04914
void CPC::SO_PSYCHIC_WAVE_OnTouched(CCharacter* in_cpTarget, SKILLATTACK_MSG& in_Msg)
{
	static CSkillTypeInfo2* cp = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SO_PSYCHIC_WAVE);
	if (IsOn_SA_LANDPROTECTOR(in_cpTarget))
		return;
	int dmg = (int)((float)(in_Msg.m_SKLevel * 70 + this->GetIntValue() * 3) * ((short)m_characterInfo.clevel / AEGIS_F7(100.0)));
	static_cast<CActor*>(this)->SkillAttack(&in_Msg, dmg, 100, 0);
}

// OFFSET: 0x004D06F5
// FUNCTION: fn_04895
CActor::SKILL_RETURN CPC::SO_CLOUD_KILL(const MSG_TYPE_SKILLDATA& in_Data)
{
	static CSkillTypeInfo2* cp = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SO_CLOUD_KILL);
	if ((int)in_Data.spCost > 0)
	this->ConsumeItemByUseSkill(0x2cc, 2, true);
	CSkill* skill = CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(),
		in_Data.xPos, in_Data.yPos, m_mapRes, 0xe0, this->GetAccountID(), ((SK_SO_CLOUD_KILL*)cp)->GetLifeTM(in_Data.skLevel) + timeGetTime(),
		(short)in_Data.skLevel, (unsigned short)in_Data.SKID, 1, 0, 0, -1);
	if (skill != NULL)
	{
		this->SetInstantVar((CInstantVar::enumVAR)0x21, skill->GetAccountID());
		this->ReduceSPByUseSkill(in_Data.spCost);
		this->NotifyGroundSkillUsing((unsigned short)in_Data.SKID, (short)in_Data.skLevel, (short)in_Data.xPos,
			(short)in_Data.yPos, timeGetTime());
		return SKILL_RETURN_SUCCESS;
	}
	return SKILL_RETURN_FAIL_CONDITION;
}

// OFFSET: 0x004D0862
// FUNCTION: fn_04896
void CPC::SO_CLOUD_KILL_OnTouched(CCharacter* in_cpOther, int in_Level, unsigned long in_SkillAID)
{
	static CSkillTypeInfo2* cp = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SO_CLOUD_KILL);
	if (in_cpOther->IsTarget(this, 0) == 0)
		return;
	if (in_cpOther->IsActor() && IsOn_SA_LANDPROTECTOR(in_cpOther))
		return;
	CCharacter* skill = CCharacterMgr::GetObj()->FindCharacter(in_SkillAID, 3);
	if (skill == NULL)
		return;
	int x, y;
	skill->GetParameterValue(VAR_CURXPOS, x);
	skill->GetParameterValue(VAR_CURYPOS, y);
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_SO_CLOUD_KILL;
	msg.m_SKLevel = -1;
	msg.m_Cell1 = (short)x;
	msg.m_Cell2 = (short)y;
	msg.m_HitCount = 1;
	msg.actionType = ACTION_SPLASH;
	msg.skLevel = (short)in_Level;
	msg.targetAID = in_cpOther->GetAccountID();
	int dmg = (int)((double)((short)m_characterInfo.clevel * in_Level * 40) / 100.0);
	static_cast<CActor*>(this)->SkillAttack(&msg, dmg, 100, 0);
	SetHandicapState(HEALTH_POISON, in_cpOther, 1000, 0, in_Level * 4000, 0, 1);
}


#include "SkillOperationAsb7.h"

namespace SkillStuff
{
class Operation_BT
{
public:
	virtual void operator()(CActor*) const = 0;
};
const std::vector<CActor*> GetNeighborActorList(CMapRes* in_cpMapRes, int in_xPos, int in_yPos, int in_Range);
// name ours: Gravity's code walks the list that GetNeighborActorList returns in an inlined helper
inline void ForEachActor(const std::vector<CActor*>& in_List, const Operation_BT& in_Operation)
{
	for (std::vector<CActor*>::const_iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
		in_Operation(*iter);
}
}

namespace
{
class SO_POISON_BUSTERoperation : public SkillStuff::Operation_BT
{
public:
	virtual void operator()(CActor* in_cpActor) const
	{
		int v = 0;
		in_cpActor->GetParameterValue(VAR_PROPERTY, v);
		if (v % 10 == 5)
			return;
		if ((in_cpActor->GetHealthState() & (HEALTHSTATE_POISON | HEALTHSTATE_HEAVYPOISON)) == 0)
			return;
		if (!in_cpActor->IsTarget(m_cpPC, 0))
			return;
		if (m_cpPC == in_cpActor)
			return;
		const_cast<std::vector<CActor*>&>(m_list).push_back(in_cpActor);
	}
	// OFFSET: 0x004D3715
	// FUNCTION: fn_04939
	void final(int in_Level, int in_Damage, int in_X, int in_Y) const
	{
		if (m_list.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_SO_POISON_BUSTER;
		msg.actionType = ACTION_SPLASH;
		msg.m_SKLevel = (short)in_Level;
		msg.skLevel = (short)in_Level;
		msg.m_HitCount = 1;
		msg.m_Cell1 = (short)in_X;
		msg.m_Cell2 = (short)in_Y;
		for (std::vector<CActor*>::const_iterator it = m_list.begin(); it != m_list.end(); ++it)
		{
			CActor* actor = *it;
			msg.targetAID = actor->GetAccountID();
			if (static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, in_Damage, 100, true))
			{
				actor->UpdateParameterValue(VAR_RESETHEALTHSTATE, 1);
				actor->UpdateParameterValue(VAR_RESETHEALTHSTATE, 0x80);
			}
		}
	}
	SO_POISON_BUSTERoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	CPC* m_cpPC;
	std::vector<CActor*> m_list;
};
}

// OFFSET: 0x004D1B8F
// FUNCTION: fn_04909
CActor::SKILL_RETURN CPC::SO_POISON_BUSTER(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg)
{
	static SK_SO_POISON_BUSTER* cpSK_SO_POISON_BUSTER = (SK_SO_POISON_BUSTER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SO_POISON_BUSTER);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int x = 0, y = 0;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, x);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, y);
	int damage = (int)((double)((short)m_characterInfo.clevel * (in_Data.skLevel * 300 + 1000)) / 120.0);
	SO_POISON_BUSTERoperation operation(this);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(m_mapRes, x, y, cpSK_SO_POISON_BUSTER->GetApplyRadiusRange(in_Data.skLevel)), operation);
	operation.final(in_Data.skLevel, damage, x, y);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004D2331
// FUNCTION: fn_04916
CActor::SKILL_RETURN CPC::SO_STRIKING(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SO_STRIKING* cpSK_SO_STRIKING = (SK_SO_STRIKING*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SO_STRIKING);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int v = 0;
	in_cpTarget->GetParameterValue(VAR_ISMAGICIMMUNE, v);
	if (v != 0)
		return SKILL_RETURN_SUCCESS;
	if (this->GetAccountID() != in_cpTarget->GetAccountID())
	{
		if (in_cpTarget->GetType() != PC_TYPE || (this->IsItPossible(0) != 1 && this->IsMyPartyMember(in_cpTarget->GetAccountID()) != 1))
			return SKILL_RETURN_FAIL;
	}
	CITP* weapon = static_cast<CPC*>(in_cpTarget)->m_pcitemInventoryMgr.GetITPEquipedWeapon();
	int weaponLevel = weapon != NULL ? weapon->GetItemLevel() : 0;
	const unsigned short level1 = m_pcSkill.GetSkillLevel(SKID_SA_FLAMELAUNCHER, 0);
	const unsigned short level2 = m_pcSkill.GetSkillLevel(SKID_SA_FROSTWEAPON, 0);
	const unsigned short level3 = m_pcSkill.GetSkillLevel(SKID_SA_LIGHTNINGLOADER, 0);
	const unsigned short level4 = m_pcSkill.GetSkillLevel(SKID_SA_SEISMICWEAPON, 0);
	const int level = in_Data.skLevel;
	const int atk = (level + 4) * weaponLevel * 2 + ((short)level1 + (short)level2 + (short)level3 + (short)level4) * 5;
	static_cast<CActor*>(in_cpTarget)->SetEffective(EFST_STRIKING, cpSK_SO_STRIKING->GetLifeTM(level), atk, level, 0, 0);
	return SKILL_RETURN_SUCCESS;
}

namespace
{
class SO_ARRULLOoperation : public SkillStuff::Operation_BT
{
public:
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor == m_cpPC)
			return;
		if (!in_cpActor->IsTarget(m_cpPC, 0))
			return;
		const_cast<std::vector<CActor*>&>(m_list).push_back(in_cpActor);
	}
	SO_ARRULLOoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	__declspec(noinline) void final(int in_Level, int in_X, int in_Y, int in_Percent, int in_Delay) const
	{
		for (std::vector<CActor*>::const_iterator it = m_list.begin(); it != m_list.end(); ++it)
		{
			CActor* actor = *it;
			if (actor->GetEffective(EFST_ONAIR, 0) != 0)  // 0x4d3457
				continue;
			int v = 0;
			actor->GetParameterValue(VAR_ISMAGICIMMUNE, v);
			if (v != 0)
				continue;
			int p0 = 0, p1 = 0, a0 = 0, a1 = 0;
			m_cpPC->GetParameterValue(VAR_INT, p0);
			m_cpPC->GetParameterValue(VAR_JOBLEVEL, p1);
			actor->GetParameterValue(VAR_INT, a0);
			actor->GetParameterValue(VAR_LUK, a1);
			int chance = in_Percent + p1 / 5 + p0 / 5 + a0 / -6 - a1 / 10;
			if (GetServerRandom(0, 20000) % 100 < chance)
				m_cpPC->SetHandicapState(HANDICAPSTATE_DEEPSLEEP, actor, 1000, 0, in_Delay, 0, 0);
		}
	}
	CPC* m_cpPC;
	std::vector<CActor*> m_list;
};
class SO_EARTHGRAVEoperation : public SkillStuff::OperationCharacter_BT
{
public:
	virtual void operator()(CCharacter* in_cpActor) const
	{
		if (in_cpActor == m_cpPC)
			return;
		if (!in_cpActor->IsTarget(m_cpPC, 0))
			return;
		if (IsOn_SA_LANDPROTECTOR(in_cpActor))
			return;
		if (!((in_cpActor)->GetType() == SKILL_TYPE  	? SKID_WZ_ICEWALL == reinterpret_cast<CSkill*>(in_cpActor)->GetSKID() : (in_cpActor)->IsActor() != 0))
			return;
		const_cast<std::vector<CCharacter*>&>(m_list).push_back(in_cpActor);
	}
	SO_EARTHGRAVEoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	void final(int in_Level, int in_X, int in_Y, int in_Damage, int in_Bleed) const
	{
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_SO_EARTHGRAVE;
		msg.m_SKLevel = (short)in_Level;
		msg.skLevel = (short)in_Level;
		msg.m_Cell1 = (short)in_X;
		msg.m_Cell2 = (short)in_Y;
		msg.actionType = ACTION_SPLASH;
		msg.m_HitCount = 3;
		msg.m_Flag = 1;
		int time = in_Level * 3000 + 5000;
		for (std::vector<CCharacter*>::const_iterator it = m_list.begin(); it != m_list.end(); ++it)
		{
			CActor* actor = static_cast<CActor*>(*it);
			msg.targetAID = actor->GetAccountID();
			if (static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, in_Damage, 100, false))
				m_cpPC->SetHandicapState(HEALTH_BLOODING, actor, in_Bleed, m_cpPC->GetAttackMotionTime(), time, 0, 1);
		}
	}
	CPC* m_cpPC;
	std::vector<CCharacter*> m_list;
};
}

namespace
{
class SO_DIAMONDDUSToperation : public SkillStuff::OperationCharacter_BT
{
public:
	// OFFSET: 0x004CE1D4
	// FUNCTION: fn_04860
	virtual void operator()(CCharacter* in_cpCharacter) const
	{
		if (in_cpCharacter == m_cpPC)
			return;
		if (!in_cpCharacter->IsTarget(m_cpPC, 0))
			return;
		if (IsOn_SA_LANDPROTECTOR(in_cpCharacter))
			return;
		if (in_cpCharacter->GetType() == SKILL_TYPE)
		{
			if (SKID_WZ_ICEWALL != reinterpret_cast<CSkill*>(in_cpCharacter)->GetSKID())
				return;
		}
		else if (!in_cpCharacter->IsActor())
			return;
		const_cast<std::vector<CCharacter*>&>(m_list).push_back(in_cpCharacter);
	}
	SO_DIAMONDDUSToperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// OFFSET: 0x004D3568
	// FUNCTION: fn_04937
	void final(int in_Level, int in_X, int in_Y, int in_Damage, int in_Cold) const
	{
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_SO_DIAMONDDUST;
		msg.m_SKLevel = (short)in_Level;
		msg.skLevel = (short)in_Level;
		msg.m_Cell1 = (short)in_X;
		msg.m_Cell2 = (short)in_Y;
		msg.actionType = ACTION_SPLASH;
		int time = (in_Level + 5) * 2000;
		msg.m_HitCount = 5;
		msg.m_Flag = 1;
		for (std::vector<CCharacter*>::const_iterator it = m_list.begin(); it != m_list.end(); ++it)
		{
			CActor* actor = static_cast<CActor*>(*it);
			msg.targetAID = actor->GetAccountID();
			if (!static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, in_Damage, 100, false))
				continue;
			if (in_Cold > GetServerRandom(0, 20000) % 100)
			{
				int v = 0;
				actor->GetParameterValue(VAR_STANDARD_VIT, v);
				int resist = v * 1000 / 10;
				if (time > resist)
				{
					time -= resist;
					actor->SetEffective(EFST_COLD, time, in_Level, 0, 0, 0);
				}
			}
		}
	}
	CPC* m_cpPC;
	std::vector<CCharacter*> m_list;
};
}

namespace
{
class SO_VARETYR_SPEARoperation : public SkillStuff::Operation_BT
{
public:
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor == m_cpPC)
			return;
		if (!in_cpActor->IsTarget(m_cpPC, 0))
			return;
		if (IsOn_SA_LANDPROTECTOR(in_cpActor))
			return;
		const_cast<std::vector<CCharacter*>&>(m_list).push_back(in_cpActor);
	}
	SO_VARETYR_SPEARoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// OFFSET: 0x004D37BB
	// FUNCTION: fn_04940
	int final(int in_Level, int in_X, int in_Y, unsigned long in_Property, int in_Stun, int in_Time) const  // 0x4d37bb
	{
		int hit = 0;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_SO_VARETYR_SPEAR;
		msg.m_SKLevel = (short)in_Level;
		msg.skLevel = (short)in_Level;
		msg.m_Cell1 = (short)in_X;
		msg.m_Cell2 = (short)in_Y;
		msg.actionType = ACTION_SPLASH;
		msg.m_HitCount = 3;
		msg.m_Flag = 1;
		const int seismicLevel = m_cpPC->m_pcSkill.GetSkillLevel(SKID_SA_LIGHTNINGLOADER, 0);
		const int strikingLevel = m_cpPC->m_pcSkill.GetSkillLevel(SKID_SO_STRIKING, 0);
		const int percent = (int)(((short)m_cpPC->GetIntValue() * 0.5 * in_Level + (strikingLevel + seismicLevel) * 120)
			* (short)m_cpPC->m_characterInfo.clevel / 100.0);
		for (std::vector<CCharacter*>::const_iterator it = m_list.begin(); it != m_list.end(); ++it)
		{
			CActor* actor = (CActor*)*it;
			msg.targetAID = actor->GetAccountID();
			if (static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, percent, 100, false))
			{
				++hit;
				m_cpPC->SetHandicapState(BODY_STUN, actor, in_Stun, m_cpPC->GetAttackMotionTime(), in_Time, 0, 1);
			}
		}
		return hit;
	}
	CPC* m_cpPC;
	std::vector<CCharacter*> m_list;
};
}

// OFFSET: 0x004D0BCF
// FUNCTION: fn_04898
CActor::SKILL_RETURN CPC::SO_EARTHGRAVE(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SO_EARTHGRAVE* cp = (SK_SO_EARTHGRAVE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SO_EARTHGRAVE);
	if (CCharacterMgr::GetObj()->GetSkill(SKID_SA_LANDPROTECTOR, in_Data.xPos, in_Data.yPos, m_mapRes))
		return SKILL_RETURN_FAIL_CONDITION;
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->NotifyGroundSkillUsing((unsigned short)in_Data.SKID, (short)in_Data.skLevel, (short)in_Data.xPos,
		(short)in_Data.yPos, timeGetTime());
	SO_EARTHGRAVEoperation operation(this);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(m_mapRes, in_Data.xPos, in_Data.yPos, cp->GetApplyRadiusRange(in_Data.skLevel)), operation);
	const short lv = m_pcSkill.GetSkillLevel(SKID_SA_SEISMICWEAPON, 0);
	const int insignia = this->GetEffective(EFST_EARTH_INSIGNIA, 0);
	const double base = insignia == 3 ? 0x19 : 0;
	double power = (in_Data.skLevel * this->GetIntValue() + lv * 200) * m_characterInfo.clevel / 100.0;
	int damage = (int)(power + base);
	operation.final(in_Data.skLevel, in_Data.xPos, in_Data.yPos, damage, cp->GetBloodingPercent(in_Data.skLevel) * 10);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004D09D1
// FUNCTION: fn_04897
CActor::SKILL_RETURN CPC::SO_DIAMONDDUST(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SO_DIAMONDDUST* cp = (SK_SO_DIAMONDDUST*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SO_DIAMONDDUST);
	if (CCharacterMgr::GetObj()->GetSkill(SKID_SA_LANDPROTECTOR, in_Data.xPos, in_Data.yPos, m_mapRes))
		return SKILL_RETURN_FAIL_CONDITION;
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->NotifyGroundSkillUsing((unsigned short)in_Data.SKID, (short)in_Data.skLevel, (short)in_Data.xPos,
		(short)in_Data.yPos, timeGetTime());
	SO_DIAMONDDUSToperation operation(this);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(m_mapRes, in_Data.xPos, in_Data.yPos, cp->GetApplyRadiusRange(in_Data.skLevel)), operation);
	const unsigned short lv = m_pcSkill.GetSkillLevel(SKID_SA_FROSTWEAPON, 0);
	const int insignia = this->GetEffective(EFST_WATER_INSIGNIA, 0);
	const double base = insignia == 3 ? 25 : 0;
	double power = (in_Data.skLevel * this->GetIntValue() + (short)lv * 200) * m_characterInfo.clevel / 100.0;
	int damage = (int)(power + base);
	int cold = cp->GetColdPercent(in_Data.skLevel);
	cold += this->GetEffective(EFST_COOLER_OPTION, 2) / 5;
	operation.final(in_Data.skLevel, in_Data.xPos, in_Data.yPos, damage, cold);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004D2D65
// FUNCTION: fn_04924
CActor::SKILL_RETURN CPC::SO_WARMER(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SO_WARMER* cp = (SK_SO_WARMER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SO_WARMER);
	this->ReduceSPByUseSkill(in_Data.spCost);
	CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), in_Data.xPos, in_Data.yPos, GetMapRes(), 0xe4,
		this->GetAccountID(), timeGetTime() + cp->GetLifeTM(in_Data.skLevel),
		(short)in_Data.skLevel, (unsigned short)in_Data.SKID, 1, 0, 0, -1);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004D2E74
// FUNCTION: fn_04925
void CPC::SO_WARMER_OnTouched(CCharacter* in_cpTargetCH, int in_Level)
{
	// 0x4d2e74: bosses, guardians and the like are only counted as touched
	int kind = 0;
	in_cpTargetCH->GetParameterValue(VAR_CLASS, kind);
	if (kind == 1 || kind == 2 || kind == 4)
	{
		CCharacterMgr::GetObj()->SendMsg(this, in_cpTargetCH, CM_SETINVINCIBLE, 3000, 0x994, 0, MSGpar::CVar());
		return;
	}
	int job;
	in_cpTargetCH->GetParameterValue(VAR_JOB, job);
	if (job != JT_EMPELIUM && in_cpTargetCH->GetEffective(EFST_WARMER, 0) == 0)
	{
		int dead = 0;
		in_cpTargetCH->GetParameterValue(VAR_ISMAGICIMMUNE, dead);
		if (dead != 0 || in_cpTargetCH->GetEffective(EFST_ONAIR, 0) != 0)
			return;
		in_cpTargetCH->ResetEffective(EFST_COLD, 0);
		if (in_cpTargetCH->IsActor() && static_cast<CActor*>(in_cpTargetCH)->GetBodyState() == BODYSTATE_FREEZING)
			CCharacterMgr::GetObj()->SendMsg(NULL, in_cpTargetCH, CM_TIME_BODYSTATE, 0, 0, 0, MSGpar::CVar());
		in_cpTargetCH->ResetEffective(EFST_FROSTMISTY, 0);
		if (!(bool)(((unsigned int)in_cpTargetCH->GetEffectState() >> 22) & 1) && in_cpTargetCH->GetType() != 5)
			in_cpTargetCH->SetEffective(EFST_WARMER, 0x270f, in_Level, this->GetAccountID(), 0, 0);
	}
	CCharacterMgr::GetObj()->SendMsg(this, in_cpTargetCH, CM_SETINVINCIBLE, 0xfa, 0x994, 0, MSGpar::CVar());
}

// OFFSET: 0x004D28F9
// FUNCTION: fn_04921
CActor::SKILL_RETURN CPC::SO_VACUUM_EXTREME(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SO_VACUUM_EXTREME* cp = (SK_SO_VACUUM_EXTREME*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SO_VACUUM_EXTREME);
	this->ReduceSPByUseSkill(in_Data.spCost);
	CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), in_Data.xPos, in_Data.yPos, GetMapRes(), 0xeb,
		this->GetAccountID(), timeGetTime() + cp->GetLifeTM(in_Data.skLevel),
		(short)in_Data.skLevel, (unsigned short)in_Data.SKID, 1, 0, 0, -1);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004D2A08
// FUNCTION: fn_04922
void CPC::SO_VACUUM_EXTREME_OnTouched(CCharacter* in_cpOther, int in_Level, unsigned long in_SkillAID)
{
	static SK_SO_VACUUM_EXTREME* cp = (SK_SO_VACUUM_EXTREME*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SO_VACUUM_EXTREME);
	if (!in_cpOther->IsTarget(this, 0)) {
		return;
	}
	CCharacter* skill = CCharacterMgr::GetObj()->FindCharacter(in_SkillAID, 3);
	if (!skill) {
		return;
	}
	if (in_cpOther->GetEffective(EFST_HALLUCINATIONWALK, 0) > 0) {
		return;
	}
	if (in_cpOther->GetEffective(EFST_NPC_HALLUCINATIONWALK, 0) > 0) {  // 0x4d2a08
		return;
	}
	int e = in_cpOther->GetEffective(EFST_VACUUM_EXTREME, 0);
	if (e == 0) {
		unsigned long now = timeGetTime();
		unsigned long end = static_cast<CSkill*>(skill)->m_expireTime;
		unsigned long remain = 0;
		if (end >= now)
			remain = end - now;
		int v = 0;
		in_cpOther->GetParameterValue(VAR_STANDARD_STR, v);
		unsigned long r = (unsigned long)(v * 1000 / 20);
		if (remain > r)
			remain -= r;
		else
			remain = 0;
		if (remain > 0) {
			in_cpOther->SetEffective(EFST_VACUUM_EXTREME, remain, 1, 0, 0, 0);
		}
	} else if (e == 1) {
		int sx, sy, tx, ty;
		skill->GetParameterValue(VAR_CURXPOS, sx);
		skill->GetParameterValue(VAR_CURYPOS, sy);
		in_cpOther->GetParameterValue(VAR_CURXPOS, tx);
		in_cpOther->GetParameterValue(VAR_CURYPOS, ty);
		if (sx != tx || sy != ty) {
			CCharacterMgr::GetObj()->SendMsg(this, (CCharacter*)in_cpOther, CM_MOVE_STOP, sx, sy, 1, MSGpar::CVar());
			CCharacterMgr::GetObj()->SendMsg(this, skill, CM_INSTANTVAR_SET, 0x38, 1, 0, MSGpar::CVar());
		}
		in_cpOther->UpdateEffective(EFST_VACUUM_EXTREME, 1, 0);
	}
}

// OFFSET: 0x004D2BE6
// FUNCTION: fn_04923
CActor::SKILL_RETURN CPC::SO_VARETYR_SPEAR(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg)
{
	static SK_SO_VARETYR_SPEAR* cpSK_SO_VARETYR_SPEAR = (SK_SO_VARETYR_SPEAR*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SO_VARETYR_SPEAR);
	int x, y;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, x);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, y);
	if (CCharacterMgr::GetObj()->GetSkill(SKID_SA_LANDPROTECTOR, x, y, m_mapRes))
		return SKILL_RETURN_FAIL_CONDITION;
	this->ReduceSPByUseSkill(in_Data.spCost);
	SO_VARETYR_SPEARoperation operation(this);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(m_mapRes, x, y, cpSK_SO_VARETYR_SPEAR->GetApplyRadiusRange(in_Data.skLevel)), operation);
	int hit = operation.final(in_Data.skLevel, x, y, cpSK_SO_VARETYR_SPEAR->GetProperty(),
	                          cpSK_SO_VARETYR_SPEAR->GetStunPercent(in_Data.skLevel) * 10, (in_Data.skLevel + 10) * 200);
	if (hit > 0)
		return SKILL_RETURN_SUCCESS;
	return SKILL_RETURN_FAIL;
}

// OFFSET: 0x004D05BA
// FUNCTION: fn_04894
CActor::SKILL_RETURN CPC::SO_ARRULLO(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SO_ARRULLO* cpSK_SO_ARRULLO = (SK_SO_ARRULLO*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SO_ARRULLO);
	this->ConsumeItemByUseSkill(0x2cb, 1, true);
	this->ReduceSPByUseSkill(in_Data.spCost);
	SO_ARRULLOoperation operation(this);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(m_mapRes, in_Data.xPos, in_Data.yPos, cpSK_SO_ARRULLO->GetApplyRadiusRange(in_Data.skLevel)), operation);
	operation.final(in_Data.skLevel, in_Data.xPos, in_Data.yPos, cpSK_SO_ARRULLO->GetDeepSleepPercent(in_Data.skLevel), cpSK_SO_ARRULLO->GetDeepSleepDelayTM(in_Data.skLevel));
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004D1A01
// FUNCTION: fn_04907
CActor::SKILL_RETURN CPC::SO_FIRE_INSIGNIA(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SO_FIRE_INSIGNIA* cpSK_SO_FIRE_INSIGNIA = (SK_SO_FIRE_INSIGNIA*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SO_FIRE_INSIGNIA);
	this->ConsumeItemByUseSkill(0x18d8, in_Data.skLevel, true);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->NotifyGroundSkillUsing((unsigned short)in_Data.SKID, (short)in_Data.skLevel, (short)in_Data.xPos,
		(short)in_Data.yPos, timeGetTime());
	CSkill* sk = CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), in_Data.xPos, in_Data.yPos, m_mapRes, 0xf1, this->GetAccountID(), timeGetTime() + 60000,
		(short)in_Data.skLevel, (unsigned short)in_Data.SKID, 2, 0, 0, -1);
	return sk ? SKILL_RETURN_SUCCESS : SKILL_RETURN_FAIL;
}

// OFFSET: 0x004D1B40
// FUNCTION: fn_04908
void CPC::SO_FIRE_INSIGNIA_OnTouched(CCharacter* in_cpOther, int in_Level)
{
	in_cpOther->SetEffective(EFST_FIRE_INSIGNIA, 0x270f, in_Level, 0, 0, 0);
	CCharacterMgr::GetObj()->SendMsg(this, in_cpOther, CM_SETINVINCIBLE, 0x3e8, 0x9a1, 0, MSGpar::CVar());
}

// OFFSET: 0x004D2FE1
// FUNCTION: fn_04926
CActor::SKILL_RETURN CPC::SO_WATER_INSIGNIA(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SO_WATER_INSIGNIA* cpSK_SO_WATER_INSIGNIA = (SK_SO_WATER_INSIGNIA*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SO_WATER_INSIGNIA);
	this->ConsumeItemByUseSkill(0x18d9, in_Data.skLevel, true);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->NotifyGroundSkillUsing((unsigned short)in_Data.SKID, (short)in_Data.skLevel, (short)in_Data.xPos,
		(short)in_Data.yPos, timeGetTime());
	CSkill* sk = CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), in_Data.xPos, in_Data.yPos, m_mapRes, 0xf2, this->GetAccountID(), timeGetTime() + 60000,
		(short)in_Data.skLevel, (unsigned short)in_Data.SKID, 2, 0, 0, -1);
	return sk ? SKILL_RETURN_SUCCESS : SKILL_RETURN_FAIL;
}

// OFFSET: 0x004D3120
// FUNCTION: fn_04927
void CPC::SO_WATER_INSIGNIA_OnTouched(CCharacter* in_cpOther, int in_Level)
{
	in_cpOther->SetEffective(EFST_WATER_INSIGNIA, 0x270f, in_Level, 0, 0, 0);
	CCharacterMgr::GetObj()->SendMsg(this, in_cpOther, CM_SETINVINCIBLE, 0x3e8, 0x9a2, 0, MSGpar::CVar());
}

// OFFSET: 0x004D316F
// FUNCTION: fn_04928
CActor::SKILL_RETURN CPC::SO_WIND_INSIGNIA(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SO_WIND_INSIGNIA* cpSK_SO_WIND_INSIGNIA = (SK_SO_WIND_INSIGNIA*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SO_WIND_INSIGNIA);
	this->ConsumeItemByUseSkill(0x18da, in_Data.skLevel, true);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->NotifyGroundSkillUsing((unsigned short)in_Data.SKID, (short)in_Data.skLevel, (short)in_Data.xPos,
		(short)in_Data.yPos, timeGetTime());
	CSkill* sk = CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), in_Data.xPos, in_Data.yPos, m_mapRes, 0xf3, this->GetAccountID(), timeGetTime() + 60000,
		(short)in_Data.skLevel, (unsigned short)in_Data.SKID, 2, 0, 0, -1);
	return sk ? SKILL_RETURN_SUCCESS : SKILL_RETURN_FAIL;
}

// OFFSET: 0x004D32AE
// FUNCTION: fn_04929
void CPC::SO_WIND_INSIGNIA_OnTouched(CCharacter* in_cpOther, int in_Level)
{
	in_cpOther->SetEffective(EFST_WIND_INSIGNIA, 0x270f, in_Level, 0, 0, 0);
	CCharacterMgr::GetObj()->SendMsg(this, in_cpOther, CM_SETINVINCIBLE, 0x3e8, 0x9a3, 0, MSGpar::CVar());
}

// OFFSET: 0x004D0DB2
// FUNCTION: fn_04899
CActor::SKILL_RETURN CPC::SO_EARTH_INSIGNIA(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SO_EARTH_INSIGNIA* cpSK_SO_EARTH_INSIGNIA = (SK_SO_EARTH_INSIGNIA*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SO_EARTH_INSIGNIA);
	this->ConsumeItemByUseSkill(0x18db, in_Data.skLevel, true);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->NotifyGroundSkillUsing((unsigned short)in_Data.SKID, (short)in_Data.skLevel, (short)in_Data.xPos,
		(short)in_Data.yPos, timeGetTime());
	CSkill* sk = CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), in_Data.xPos, in_Data.yPos, m_mapRes, 0xf4, this->GetAccountID(), timeGetTime() + 60000,
		(short)in_Data.skLevel, (unsigned short)in_Data.SKID, 2, 0, 0, -1);
	return sk ? SKILL_RETURN_SUCCESS : SKILL_RETURN_FAIL;
}

// OFFSET: 0x004D0EF1
// FUNCTION: fn_04900
void CPC::SO_EARTH_INSIGNIA_OnTouched(CCharacter* in_cpOther, int in_Level)
{
	in_cpOther->SetEffective(EFST_EARTH_INSIGNIA, 0x270f, in_Level, 0, 0, 0);
	CCharacterMgr::GetObj()->SendMsg(this, in_cpOther, CM_SETINVINCIBLE, 0x3e8, 0x9a4, 0, MSGpar::CVar());
}

// OFFSET: 0x004D18AD
// FUNCTION: fn_04906
CActor::SKILL_RETURN CPC::SO_EL_CURE(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SO_EL_CURE* cpSK_SO_EL_CURE = (SK_SO_EL_CURE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SO_EL_CURE);
	int maxHP = 0;
	int maxSP = 0;
	this->GetParameterValue(VAR_MAXHP, maxHP);
	this->GetParameterValue(VAR_MAXSP, maxSP);
	int hp = (int)((double)maxHP * 0.1);
	int sp = (int)((double)maxSP * 0.1);
	this->UpdateParameterValue(VAR_HP, -hp);
	this->UpdateParameterValue(VAR_SP, -sp);
	const unsigned long elementalAID = m_Elemental.GetAID();
	CCharacter* elemental = CCharacterMgr::GetObj()->FindCharacter(elementalAID, 1);
	if (elemental && elemental->GetType() == NPC_ELEMENTAL_TYPE)
	{
		elemental->UpdateParameterValue(0xca, hp);
		elemental->UpdateParameterValue(0xcb, sp);
		return SKILL_RETURN_SUCCESS;
	}
	this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL_EL_SUMMON);
	return SKILL_RETURN_FAIL_CONDITION;
}

// OFFSET: 0x004D24E4
// FUNCTION: fn_04917
CActor::SKILL_RETURN CPC::SO_SUMMON_AGNI(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SO_SUMMON_AGNI* cpSK_SO_SUMMON_AGNI = (SK_SO_SUMMON_AGNI*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SO_SUMMON_AGNI);
	this->ReduceSPByUseSkill(in_Data.spCost);
	ElementalStuff::enumScale scale = ElementalStuff::SCALE_SMALL;
	switch (in_Data.skLevel)
	{
	case 1: scale = ElementalStuff::SCALE_SMALL; break;
	case 2: scale = ElementalStuff::SCALE_MEDIUM; break;
	case 3: scale = ElementalStuff::SCALE_BIG; break;
	}
	if (!m_Elemental.Create_Before(this, ElementalStuff::KIND_AGNI, scale, cpSK_SO_SUMMON_AGNI->GetLifeTM(in_Data.skLevel),
		cpSK_SO_SUMMON_AGNI->GetReduceSPAmount(in_Data.skLevel)))
		return SKILL_RETURN_FAIL;
	const int itemID = cpSK_SO_SUMMON_AGNI->GetItemID(in_Data.skLevel);
	const int itemCnt = cpSK_SO_SUMMON_AGNI->GetItemCnt(in_Data.skLevel);
	this->ConsumeItemByUseSkill(itemID, itemCnt, false);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004D25ED
// FUNCTION: fn_04918
CActor::SKILL_RETURN CPC::SO_SUMMON_AQUA(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SO_SUMMON_AQUA* cpSK_SO_SUMMON_AQUA = (SK_SO_SUMMON_AQUA*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SO_SUMMON_AQUA);
	this->ReduceSPByUseSkill(in_Data.spCost);
	ElementalStuff::enumScale scale = ElementalStuff::SCALE_SMALL;
	switch (in_Data.skLevel)
	{
	case 1: scale = ElementalStuff::SCALE_SMALL; break;
	case 2: scale = ElementalStuff::SCALE_MEDIUM; break;
	case 3: scale = ElementalStuff::SCALE_BIG; break;
	}
	if (!m_Elemental.Create_Before(this, ElementalStuff::KIND_AQUA, scale, cpSK_SO_SUMMON_AQUA->GetLifeTM(in_Data.skLevel),
		cpSK_SO_SUMMON_AQUA->GetReduceSPAmount(in_Data.skLevel)))
		return SKILL_RETURN_FAIL;
	const int itemID = cpSK_SO_SUMMON_AQUA->GetItemID(in_Data.skLevel);
	const int itemCnt = cpSK_SO_SUMMON_AQUA->GetItemCnt(in_Data.skLevel);
	this->ConsumeItemByUseSkill(itemID, itemCnt, false);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004D27F5
// FUNCTION: fn_04920
CActor::SKILL_RETURN CPC::SO_SUMMON_VENTUS(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SO_SUMMON_VENTUS* cpSK_SO_SUMMON_VENTUS = (SK_SO_SUMMON_VENTUS*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SO_SUMMON_VENTUS);
	this->ReduceSPByUseSkill(in_Data.spCost);
	ElementalStuff::enumScale scale = ElementalStuff::SCALE_SMALL;
	switch (in_Data.skLevel)
	{
	case 1: scale = ElementalStuff::SCALE_SMALL; break;
	case 2: scale = ElementalStuff::SCALE_MEDIUM; break;
	case 3: scale = ElementalStuff::SCALE_BIG; break;
	}
	if (!m_Elemental.Create_Before(this, ElementalStuff::KIND_VENTUS, scale, cpSK_SO_SUMMON_VENTUS->GetLifeTM(in_Data.skLevel),
		cpSK_SO_SUMMON_VENTUS->GetReduceSPAmount(in_Data.skLevel)))
		return SKILL_RETURN_FAIL;
	const int itemID = cpSK_SO_SUMMON_VENTUS->GetItemID(in_Data.skLevel);
	const int itemCnt = cpSK_SO_SUMMON_VENTUS->GetItemCnt(in_Data.skLevel);
	this->ConsumeItemByUseSkill(itemID, itemCnt, false);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004D26F1
// FUNCTION: fn_04919
CActor::SKILL_RETURN CPC::SO_SUMMON_TERA(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SO_SUMMON_TERA* cpSK_SO_SUMMON_TERA = (SK_SO_SUMMON_TERA*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SO_SUMMON_TERA);
	this->ReduceSPByUseSkill(in_Data.spCost);
	ElementalStuff::enumScale scale = ElementalStuff::SCALE_SMALL;
	switch (in_Data.skLevel)
	{
	case 1: scale = ElementalStuff::SCALE_SMALL; break;
	case 2: scale = ElementalStuff::SCALE_MEDIUM; break;
	case 3: scale = ElementalStuff::SCALE_BIG; break;
	}
	if (!m_Elemental.Create_Before(this, ElementalStuff::KIND_TERA, scale, cpSK_SO_SUMMON_TERA->GetLifeTM(in_Data.skLevel),
		cpSK_SO_SUMMON_TERA->GetReduceSPAmount(in_Data.skLevel)))
		return SKILL_RETURN_FAIL;
	const int itemID = cpSK_SO_SUMMON_TERA->GetItemID(in_Data.skLevel);
	const int itemCnt = cpSK_SO_SUMMON_TERA->GetItemCnt(in_Data.skLevel);
	this->ConsumeItemByUseSkill(itemID, itemCnt, false);
	return SKILL_RETURN_SUCCESS;
}

namespace {
struct tagEL_ACTION
{
	ElementalStuff::enumKind Kind;
	ElementalStuff::enumScale Scale;
	int SKID;
	int Level;
	int spCost;

	tagEL_ACTION(const ElementalStuff::enumKind in_Kind, const ElementalStuff::enumScale in_Scale, const int in_SKID,
		const int in_Level, const int in_spCost)
		: Kind(in_Kind), Scale(in_Scale), SKID(in_SKID), Level(in_Level), spCost(in_spCost) {}
	bool operator==(const tagEL_ACTION& in_Other) const { return Kind == in_Other.Kind && Scale == in_Other.Scale; }
};

// OFFSET: 0x004CFB9F
// FUNCTION: fn_04889
std::vector<tagEL_ACTION> GetEL_ACTIONTbl()
{
	std::vector<tagEL_ACTION> Tbl;
	Tbl.push_back(tagEL_ACTION(ElementalStuff::KIND_AGNI, ElementalStuff::SCALE_SMALL, SKID_EL_FIRE_ARROW, 1, 0));
	Tbl.push_back(tagEL_ACTION(ElementalStuff::KIND_AGNI, ElementalStuff::SCALE_MEDIUM, SKID_EL_FIRE_BOMB, 1, 0));
	Tbl.push_back(tagEL_ACTION(ElementalStuff::KIND_AGNI, ElementalStuff::SCALE_BIG, SKID_EL_FIRE_WAVE, 1, 0));
	Tbl.push_back(tagEL_ACTION(ElementalStuff::KIND_AQUA, ElementalStuff::SCALE_SMALL, SKID_EL_ICE_NEEDLE, 1, 0));
	Tbl.push_back(tagEL_ACTION(ElementalStuff::KIND_AQUA, ElementalStuff::SCALE_MEDIUM, SKID_EL_WATER_SCREW, 1, 0));
	Tbl.push_back(tagEL_ACTION(ElementalStuff::KIND_AQUA, ElementalStuff::SCALE_BIG, SKID_EL_TIDAL_WEAPON, 1, 0));
	Tbl.push_back(tagEL_ACTION(ElementalStuff::KIND_VENTUS, ElementalStuff::SCALE_SMALL, SKID_EL_WIND_SLASH, 1, 0));
	Tbl.push_back(tagEL_ACTION(ElementalStuff::KIND_VENTUS, ElementalStuff::SCALE_MEDIUM, SKID_EL_HURRICANE, 1, 0));
	Tbl.push_back(tagEL_ACTION(ElementalStuff::KIND_VENTUS, ElementalStuff::SCALE_BIG, SKID_EL_TYPOON_MIS, 1, 0));
	Tbl.push_back(tagEL_ACTION(ElementalStuff::KIND_TERA, ElementalStuff::SCALE_SMALL, SKID_EL_STONE_HAMMER, 1, 0));
	Tbl.push_back(tagEL_ACTION(ElementalStuff::KIND_TERA, ElementalStuff::SCALE_MEDIUM, SKID_EL_ROCK_CRUSHER, 1, 0));
	Tbl.push_back(tagEL_ACTION(ElementalStuff::KIND_TERA, ElementalStuff::SCALE_BIG, SKID_EL_STONE_RAIN, 1, 0));
	for (std::vector<tagEL_ACTION>::iterator it = Tbl.begin(); it != Tbl.end(); ++it)
		it->spCost = g_skillTypeInfoMgr.GetSkillSPCost((unsigned short)it->SKID, (short)it->Level);
	return Tbl;
}
}

// OFFSET: 0x004D0F40
// FUNCTION: fn_04901
CActor::SKILL_RETURN CPC::SO_EL_ACTION(CCharacter* target, const MSG_TYPE_SKILLDATA& in_Data)
{
	static std::vector<tagEL_ACTION> Tbl = GetEL_ACTIONTbl();
	static SK_SO_EL_ACTION* cpSK_SO_EL_ACTION = (SK_SO_EL_ACTION*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SO_EL_ACTION);
	this->ReduceSPByUseSkill(in_Data.spCost);
	const unsigned long elementalAID = m_Elemental.GetAID();
	CCharacter* el = CCharacterMgr::GetObj()->FindCharacter(elementalAID, 1);
	if (el == NULL || el->GetType() != NPC_ELEMENTAL_TYPE)
	{
		static_cast<CActor*>(this)->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL_EL_SUMMON);
		return SKILL_RETURN_FAIL_CONDITION;
	}
	std::vector<tagEL_ACTION>::iterator it = std::find(Tbl.begin(), Tbl.end(),
		tagEL_ACTION((ElementalStuff::enumKind)static_cast<CNpcElemental*>(el)->m_Kind,
			(ElementalStuff::enumScale)static_cast<CNpcElemental*>(el)->m_Scale, 0, 0, 0));
	if (it == Tbl.end())
		return SKILL_RETURN_FAIL_CONDITION;
	static_cast<CNPC*>(el)->SetEnemyAID(target->GetAccountID());
	COMMAND_QUEUE cq;
	cq.commandID = USE_SKILL_IN;
	cq.executionTime = timeGetTime();
	cq.sender = el->GetAccountID();
	cq.par1 = it->SKID;
	cq.par2 = target->GetAccountID();
	cq.par3 = it->Level;
	cq.par4 = it->spCost;
	el->InsertCommand(&cq);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004D1629
// FUNCTION: fn_04905
CActor::SKILL_RETURN CPC::SO_EL_CONTROL(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SO_EL_CONTROL* cpSK_SO_EL_CONTROL = (SK_SO_EL_CONTROL*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SO_EL_CONTROL);
	CNpcElemental* npc = this->GetNpcElemental();
	if (!npc)
		return SKILL_RETURN_FAIL;
	switch (in_Data.skLevel)
	{
	case 1:
		if (npc->GetEffective(EFST_EL_PASSIVE, 0))
			npc->ResetEffective(EFST_EL_PASSIVE, 0);
		else
		{
			npc->ResetEffective(EFST_EL_PASSIVE, 0);
			npc->ResetEffective(EFST_EL_DEFENSIVE, 0);
			npc->ResetEffective(EFST_EL_OFFENSIVE, 0);
			npc->ResetEffective(EFST_EL_WAIT, 0);
			npc->SetEffective(EFST_EL_PASSIVE, 0x270f, 1, 0, 0, 0);
			GetElementalControlFuncPtr((ElementalStuff::enumKind)npc->GetSummonKind(), (ElementalStuff::enumScale)npc->GetSummonScale(), (ElementalStuff::enumMODE)1)(npc);
		}
		break;
	case 2:
		if (npc->GetEffective(EFST_EL_DEFENSIVE, 0))
			npc->ResetEffective(EFST_EL_DEFENSIVE, 0);
		else
		{
			npc->ResetEffective(EFST_EL_PASSIVE, 0);
			npc->ResetEffective(EFST_EL_DEFENSIVE, 0);
			npc->ResetEffective(EFST_EL_OFFENSIVE, 0);
			npc->ResetEffective(EFST_EL_WAIT, 0);
			npc->SetEffective(EFST_EL_DEFENSIVE, 0x270f, 1, 0, 0, 0);
			GetElementalControlFuncPtr((ElementalStuff::enumKind)npc->GetSummonKind(), (ElementalStuff::enumScale)npc->GetSummonScale(), (ElementalStuff::enumMODE)2)(npc);
		}
		break;
	case 3:
		if (npc->GetEffective(EFST_EL_OFFENSIVE, 0))
			npc->ResetEffective(EFST_EL_OFFENSIVE, 0);
		else
		{
			npc->ResetEffective(EFST_EL_PASSIVE, 0);
			npc->ResetEffective(EFST_EL_DEFENSIVE, 0);
			npc->ResetEffective(EFST_EL_OFFENSIVE, 0);
			npc->ResetEffective(EFST_EL_WAIT, 0);
			npc->SetEffective(EFST_EL_OFFENSIVE, 0x270f, 1, 0, 0, 0);
		}
		break;
	case 4:
		CCharacterMgr::GetObj()->SendMsg(this, npc, CM_ELEMENTAL_DELETE, 0, 0, 0, MSGpar::CVar());
		break;
	}
	this->ReduceSPByUseSkill(in_Data.spCost);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004D111A
// FUNCTION: fn_04902
CActor::SKILL_RETURN CPC::SO_EL_ANALYSIS(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SO_EL_ANALYSIS* cpSK_SO_EL_ANALYSIS = (SK_SO_EL_ANALYSIS*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SO_EL_ANALYSIS);
	this->ReduceSPByUseSkill(in_Data.spCost);
#pragma pack(push, 1)
	struct PACKET_EL_ANALYSIS { unsigned short id; int mode; };
#pragma pack(pop)
	if (in_Data.skLevel == 1)
	{
		if (this->GetInstantVar((CInstantVar::enumVAR)0x3d) == 0)
		{
			PACKET_EL_ANALYSIS pkt = { 0 };
			pkt.id = 0x7e3;
			pkt.mode = 1;
			this->Send(6, (const char*)&pkt);
			// the state holds the item window and the wait count
			this->SetEffective(EFST_SO_EL_ANALYSIS_DISASSEMBLY_OPERATOR, 9999, 1, 0, 0, 0);
			return SKILL_RETURN_SUCCESS;
		}
		this->AddErrorCnt("PC3rd2_Sorcerer.cpp", 2782, 4, timeGetTime());
	}
	else if (in_Data.skLevel == 2)
	{
		if (this->GetInstantVar((CInstantVar::enumVAR)0x3e) == 0)
		{
			PACKET_EL_ANALYSIS pkt = { 0 };
			pkt.id = 0x7e3;
			pkt.mode = 2;
			this->Send(6, (const char*)&pkt);
			// the state holds the item window and the wait count
			this->SetEffective(EFST_SO_EL_ANALYSIS_COMBINATION_OPERATOR, 9999, 1, 0, 0, 0);
			return SKILL_RETURN_SUCCESS;
		}
		this->AddErrorCnt("PC3rd2_Sorcerer.cpp", 2802, 4, timeGetTime());
	}
	return SKILL_RETURN_FAIL;
}

// OFFSET: 0x004D142D
// FUNCTION: fn_04904
void CPC::SO_EL_ANALYSIS_DISASSEMBLY(bool in_bCancel, const std::vector<std::pair<int, int> >& in_Items)
{
	if ((int)m_InstantVar(CInstantVar::enumVAR(0x3d)) == 1)
	{
		if (!in_bCancel)
		{
			for (std::vector<std::pair<int, int> >::const_iterator it = in_Items.begin(); it != in_Items.end(); ++it)
			{
				int index = it->first;
				int cnt = it->second;
				IVItItem* item = m_pcitemInventoryMgr.SearchItem(0, (short)index);
				if (item == NULL || item->GetCount() < cnt)
				{
					this->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc3rd2_sorcerer.cpp", 0xb04, 4, timeGetTime());
					break;
				}
				if (!item->m_isIdentified)
					continue;
				int newID;
				switch (item->GetID())
				{
				case 0x3e2: newID = 0x3de; break;
				case 0x3e3: newID = 0x3df; break;
				case 0x3e4: newID = 0x3e0; break;
				case 0x3e5: newID = 0x3e1; break;
				default:
					newID = 0;
					break;
				}
				if (newID == 0)
				{
					this->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc3rd2_sorcerer.cpp", 0xb19, 4, timeGetTime());
					break;
				}
				int total = 0;
				for (int i = 0; i < cnt; ++i)
				{
					const int r = GetServerRandom(0, 20000) % 100;
					int add = 5;
					if (r <= 50)
						add = 3;
					else if (r <= 90)
						add = 4;
					total += add;
				}
				if (this->OnAddItem(newID, 0, total, 0, false, 2) != NULL)
				{
					m_pcitemInventoryMgr.DeleteItem(0, (short)index, (short)cnt);
					this->NotifyDeleteItemFromBody((unsigned short)index, (short)cnt, 7);
				}
			}
		}
	}
	else
	{
		this->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc3rd2_sorcerer.cpp", 0xb3f, 4, timeGetTime());
	}

	if (this->GetEffective(EFST_SO_EL_ANALYSIS_DISASSEMBLY_OPERATOR, 0) == 0)
		this->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc3rd2_sorcerer.cpp", 2885, 4, timeGetTime());
	else
		this->ResetEffective(EFST_SO_EL_ANALYSIS_DISASSEMBLY_OPERATOR, 0);
}

// OFFSET: 0x004D126A
// FUNCTION: fn_04903
void CPC::SO_EL_ANALYSIS_COMBINATION(bool in_bCancel, const std::vector<std::pair<int, int> >& in_Items)
{
	if ((int)m_InstantVar(CInstantVar::enumVAR(0x3e)) == 1)
	{
		if (!in_bCancel)
	{
		for (std::vector<std::pair<int, int> >::const_iterator it = in_Items.begin(); it != in_Items.end(); ++it)
		{
			int index = it->first;
			int cnt = it->second;
			IVItItem* item = m_pcitemInventoryMgr.SearchItem(0, (short)index);
			if (item == NULL || item->GetCount() < cnt)
			{
				this->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc3rd2_sorcerer.cpp", 0xb5c, 4, timeGetTime());
				break;
			}
			if (!item->m_isIdentified)
				continue;
			int n = cnt / 10;
			if (n <= 0)
				continue;
			int newID;
			switch (item->GetID())
			{
			case 0x3de: newID = 0x3e2; break;
			case 0x3df: newID = 0x3e3; break;
			case 0x3e0: newID = 0x3e4; break;
			case 0x3e1: newID = 0x3e5; break;
			default:
				newID = 0;
				break;
			}
			if (newID == 0)
			{
				this->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc3rd2_sorcerer.cpp", 0xb73, 4, timeGetTime());
				break;
			}
			if (GetServerRandom(0, 20000) % 100 <= 90)
			{
				if (this->OnAddItem(newID, 0, n, 0, false, (2)) == NULL)
					continue;
			}
			m_pcitemInventoryMgr.DeleteItem(0, (short)index, (short)(n * 10));
			this->NotifyDeleteItemFromBody((unsigned short)index, (short)(n * 10), 7);
		}
	}
	}
	else
		this->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc3rd2_sorcerer.cpp", 0xb82, 4, timeGetTime());
	if (this->GetEffective(EFST_SO_EL_ANALYSIS_COMBINATION_OPERATOR, 0) == 0)
		this->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc3rd2_sorcerer.cpp", 2953, 4, timeGetTime());
	else
		this->ResetEffective(EFST_SO_EL_ANALYSIS_COMBINATION_OPERATOR, 0);
}
