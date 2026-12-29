// The functions of ASB7's new skill types (Skills/SkillTypeInfoAsb7.h), included by SkillTypeInfo3rd1_Mechanic.cpp after
// SkillTypeInfoAsb6.inc. Read from ASB7 (addresses at the functions); local names and those of the functions that read
// the skill script are ours.

#include "AegisChanges.h"
#include "ScriptFunc.h"
void SendPacket_ZC_ACK_TOUSESKILL_FAIL_COMBOSKILL(CPC* const in_cpPlayer, int in_SKID, int in_Num);  // HomunSKTypeInfo.cpp

#include "Skills/SK_AB_ADORAMUS.h"
#include "Skills/SK_RK_FIGHTINGSPIRIT.h"

namespace
{
enum
{
	FAIL_WRONG_TARGET = 11,
	FAIL_STATE_IN_THE_WAY = 23,
	FAIL_ONLY_PLAYERS = 35,
	FAIL_TARGET_MADO = 50,
	FAIL_NO_SOULS = 96
};
}  // namespace

// The messages. ASB7 has these functions once per class, as ASB6 (the linker folds them).
#define ASB7_TARGET_BODY(MESSAGE) \
{ \
	switch (MsgID) \
	{ \
	case SM_USE_SKILL: \
	{ \
		MSG_TYPE_SKILLDATA data; \
		data.SKID = receiver; \
		data.skLevel = skLevel; \
		data.spCost = par3; \
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, MESSAGE, receiver, targetID, (int)&data, MSGpar::CVar()); \
		break; \
	} \
	default: \
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar()); \
		break; \
	} \
	return 0; \
}
#define ASB7_TARGET_ONMSG(CLASS, MESSAGE) \
int CLASS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4) \
ASB7_TARGET_BODY(MESSAGE)
#define ASB7_TARGET_ONSERIESMSG(CLASS, MESSAGE) \
int CLASS::OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3) \
ASB7_TARGET_BODY(MESSAGE)

// on the ground
#define ASB7_GROUND_BODY(MESSAGE, DEFAULTPAR) \
{ \
	switch (MsgID) \
	{ \
	case SM_USE_SKILL: \
	{ \
		MSG_TYPE_SKILLDATA data; \
		data.SKID = receiver; \
		data.skLevel = skLevel; \
		data.spCost = spCost; \
		data.xPos = ((AEGIS_POSINT*)position)[0]; \
		data.yPos = ((AEGIS_POSINT*)position)[1]; \
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, MESSAGE, receiver, 0, (int)&data, MSGpar::CVar()); \
		break; \
	} \
	default: \
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, spCost, DEFAULTPAR, MSGpar::CVar()); \
		break; \
	} \
	return 0; \
}
#define ASB7_GROUND_ONMSG(CLASS, MESSAGE) \
int CLASS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int spCost, int position, MSGpar::CVar par4) \
ASB7_GROUND_BODY(MESSAGE, position)
// DEFAULTPAR: Meteor hands the default the SP cost in the place of the position too, which nothing reads
#define ASB7_GROUND_ONSERIESMSG(CLASS, MESSAGE, DEFAULTPAR) \
int CLASS::OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int spCost, int position) \
ASB7_GROUND_BODY(MESSAGE, DEFAULTPAR)

// a monster's: only the level
#define ASB7_LEVEL_ONMSG(CLASS, MESSAGE) \
int CLASS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4) \
{ \
	switch (MsgID) \
	{ \
	case SM_USE_SKILL: \
	{ \
		MSG_TYPE4_FIVEDWORD data = { 0 }; \
		data.data5 = skLevel; \
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, MESSAGE, receiver, targetID, (int)&data, MSGpar::CVar()); \
		break; \
	} \
	default: \
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar()); \
		break; \
	} \
	return 0; \
}

// a number of the skill script by level
#define ASB7_SKILL_VALUE(CLASS, METHOD, TOKEN) \
int CLASS::METHOD(int in_SKLevel) const \
{ \
	static STRUCT_SK_INTVALUE* s_table = (STRUCT_SK_INTVALUE*)this->GetInfo(TOKEN); \
	return AEGIS_SKVALUE(s_table, in_SKLevel - 1); \
}

// 0x466840
// FOLDED: fn_02967
ASB7_TARGET_ONMSG(SK_SU_BITE, CM_ASB6_JOB3_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SU_SCRATCH, CM_ASB6_JOB3_SKILL_ATTACK_TOCHARACTER)

// 0x4668a5
// FOLDED: fn_02968
ASB7_TARGET_ONMSG(SK_CG_SPECIALSINGER, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SU_HIDE, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SU_STOOP, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)

// 0x46690a
// OFFSET: 0x0046690A
// FUNCTION: fn_02969
ASB7_GROUND_ONMSG(SK_SU_LOPE, CM_ASB6_JOB3_SKILL_TOGROUND)

// 0x469b1d
// FOLDED: fn_03064
ASB7_TARGET_ONMSG(SK_RL_AM_BLAST, CM_UPPEREXTENDEDJOB_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_RL_BANISHING_BUSTER, CM_UPPEREXTENDEDJOB_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_RL_C_MARKER, CM_UPPEREXTENDEDJOB_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_RL_HAMMER_OF_GOD, CM_UPPEREXTENDEDJOB_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_RL_MASS_SPIRAL, CM_UPPEREXTENDEDJOB_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_RL_R_TRIP_PLUSATK, CM_UPPEREXTENDEDJOB_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_RL_SLUGSHOT, CM_UPPEREXTENDEDJOB_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_RL_S_STORM, CM_UPPEREXTENDEDJOB_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SJ_FALLINGSTAR_ATK2, CM_UPPEREXTENDEDJOB_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SJ_FLASHKICK, CM_UPPEREXTENDEDJOB_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SJ_NOVAEXPLOSING, CM_UPPEREXTENDEDJOB_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SJ_PROMINENCEKICK, CM_UPPEREXTENDEDJOB_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SP_CURSEEXPLOSION, CM_UPPEREXTENDEDJOB_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SP_SHA, CM_UPPEREXTENDEDJOB_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SP_SOULEXPLOSION, CM_UPPEREXTENDEDJOB_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SP_SPA, CM_UPPEREXTENDEDJOB_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SP_SWHOO, CM_UPPEREXTENDEDJOB_SKILL_ATTACK_TOCHARACTER)

// 0x469b82
// FOLDED: fn_03065
ASB7_TARGET_ONMSG(SK_RL_B_TRAP, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_RL_D_TAIL, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_RL_E_CHAIN, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_RL_FIREDANCE, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_RL_FLICKER, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_RL_HEAT_BARREL, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_RL_H_MINE, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_RL_P_ALTER, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_RL_QD_SHOT, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_RL_RICHS_COIN, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_RL_R_TRIP, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SJ_BOOKOFDIMENSION, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SJ_DOCUMENT, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SJ_FALLINGSTAR, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SJ_FALLINGSTAR_ATK, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SJ_FULLMOONKICK, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SJ_GRAVITYCONTROL, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SJ_LIGHTOFMOON, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SJ_LIGHTOFSTAR, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SJ_LIGHTOFSUN, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SJ_LUNARSTANCE, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SJ_NEWMOONKICK, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SJ_SOLARBURST, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SJ_STAREMPEROR, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SJ_STARSTANCE, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SJ_SUNSTANCE, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SJ_UNIVERSESTANCE, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SP_KAUTE, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SP_SOULCOLLECT, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SP_SOULCURSE, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SP_SOULDIVISION, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SP_SOULFAIRY, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SP_SOULFALCON, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SP_SOULGOLEM, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SP_SOULREAPER, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SP_SOULREVOLVE, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SP_SOULSHADOW, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SP_SOULUNITY, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER)

// 0x469c54
// FOLDED: fn_03067
ASB7_GROUND_ONMSG(SK_SJ_BOOKOFCREATINGSTAR, CM_UPPEREXTENDEDJOB_SKILL_TOGROUND)

// 0x46c756
// FOLDED: fn_03157
ASB7_TARGET_ONMSG(SK_AB_CONVENIO, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_AB_OFFERTORIUM, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_AB_VITUPERATUM, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_ALL_ASSISTANT_BUYING, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_ALL_ASSISTANT_VENDING, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_ALL_FULL_THROTTLE, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_GM_ITEM_ATKMAX, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_GM_ITEM_ATKMIN, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_GM_ITEM_MATKMAX, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_GM_ITEM_MATKMIN, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_LG_KINGS_GRACE, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_RK_FIGHTINGSPIRIT, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_SO_ELEMENTAL_SHIELD, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_WE_CALLALLFAMILY, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_WE_CHEERUP, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_WE_ONEFOREVER, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_WL_TELEKINESIS_INTENSE, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_WM_FRIGG_SONG, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER)

// 0x46e2aa
// OFFSET: 0x0046E2AA
// FUNCTION: fn_03219
ASB7_LEVEL_ONMSG(SK_NPC_ACIDBREATH2, CM_ATTACKSKILL_TOCHARACTER)
ASB7_LEVEL_ONMSG(SK_NPC_BLEEDING2, CM_ATTACKSKILL_TOCHARACTER)
ASB7_LEVEL_ONMSG(SK_NPC_ICEBREATH2, CM_ATTACKSKILL_TOCHARACTER)

// 0x46e32b
// OFFSET: 0x0046E32B
// FUNCTION: fn_03220
ASB7_LEVEL_ONMSG(SK_NPC_ALL_STAT_DOWN, CM_OPERATIONSKILL_TOCHARACTER)
ASB7_LEVEL_ONMSG(SK_NPC_GRADUAL_GRAVITY, CM_OPERATIONSKILL_TOCHARACTER)
ASB7_LEVEL_ONMSG(SK_NPC_IGNITIONBREAK, CM_OPERATIONSKILL_TOCHARACTER)
ASB7_LEVEL_ONMSG(SK_NPC_LEASH, CM_OPERATIONSKILL_TOCHARACTER)
ASB7_LEVEL_ONMSG(SK_NPC_MOVE_COORDINATE, CM_OPERATIONSKILL_TOCHARACTER)
ASB7_LEVEL_ONMSG(SK_NPC_WIDEDISPEL, CM_OPERATIONSKILL_TOCHARACTER)
ASB7_LEVEL_ONMSG(SK_NPC_WIDELEASH, CM_OPERATIONSKILL_TOCHARACTER)

// 0x46e3ac
// FOLDED: fn_03221
ASB7_LEVEL_ONMSG(SK_NPC_PHANTOMTHRUST, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER)
ASB7_LEVEL_ONMSG(SK_NPC_POISON_BUSTER, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER)

// 0x46e430
// OFFSET: 0x0046E430
// FUNCTION: fn_03222
ASB6_PLACE_GROUND_ONMSG(SK_NPC_CLOUD_KILL)

// 0x46e4c4
// OFFSET: 0x0046E4C4
// FUNCTION: fn_03223
ASB7_LEVEL_ONMSG(SK_NPC_DAMAGE_HEAL, CM_OPERATIONSKILL_TOSELF)
ASB7_LEVEL_ONMSG(SK_NPC_HALLUCINATIONWALK, CM_OPERATIONSKILL_TOSELF)
ASB7_LEVEL_ONMSG(SK_NPC_HELLJUDGEMENT2, CM_OPERATIONSKILL_TOSELF)
ASB7_LEVEL_ONMSG(SK_NPC_IMMUNE_PROPERTY, CM_OPERATIONSKILL_TOSELF)
ASB7_LEVEL_ONMSG(SK_NPC_WIDEBLEEDING2, CM_OPERATIONSKILL_TOSELF)
ASB7_LEVEL_ONMSG(SK_NPC_WIDECONFUSE2, CM_OPERATIONSKILL_TOSELF)
ASB7_LEVEL_ONMSG(SK_NPC_WIDECURSE2, CM_OPERATIONSKILL_TOSELF)
ASB7_LEVEL_ONMSG(SK_NPC_WIDEFREEZE2, CM_OPERATIONSKILL_TOSELF)
ASB7_LEVEL_ONMSG(SK_NPC_WIDESILENCE2, CM_OPERATIONSKILL_TOSELF)
ASB7_LEVEL_ONMSG(SK_NPC_WIDESLEEP2, CM_OPERATIONSKILL_TOSELF)
ASB7_LEVEL_ONMSG(SK_NPC_WIDESTONE2, CM_OPERATIONSKILL_TOSELF)
ASB7_LEVEL_ONMSG(SK_NPC_WIDESTUN2, CM_OPERATIONSKILL_TOSELF)
ASB7_LEVEL_ONMSG(SK_NPC_XXXWALK, CM_OPERATIONSKILL_TOSELF)

// 0x46e545
// the default gets the target in the place of the position too
// OFFSET: 0x0046E545
// FUNCTION: fn_03224
int SK_NPC_EVILLAND2::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4)
{
	__int64* pos = (__int64*)par3;
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data = { 0 };
		data.data1 = pos[0];
		data.data2 = pos[1];
		data.data6 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE, receiver, 0, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, targetID, MSGpar::CVar());
		break;
	}
	return 0;
}

// the series: 0x465c3d (attack), 0x465b6d (operate), 0x465bd2, 0x465ca2 (ground)
// OFFSET: 0x00465B6D
// FUNCTION: fn_02949
// OFFSET: 0x00465C3D
// FUNCTION: fn_02951
ASB7_TARGET_ONSERIESMSG(SK_SU_CN_POWDERING, CM_ASB6_JOB3_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONSERIESMSG(SK_SU_SV_STEMSPEAR, CM_ASB6_JOB3_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONSERIESMSG(SK_SU_SV_ROOTTWIST, CM_ASB6_JOB3_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONSERIESMSG(SK_SU_SCAROFTAROU, CM_ASB6_JOB3_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONSERIESMSG(SK_SU_PICKYPECK, CM_ASB6_JOB3_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONSERIESMSG(SK_SU_LUNATICCARROTBEAT, CM_ASB6_JOB3_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONSERIESMSG(SK_SU_SVG_SPIRIT, CM_ASB6_JOB3_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONSERIESMSG(SK_SU_ARCLOUSEDASH, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONSERIESMSG(SK_SU_TUNABELLY, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONSERIESMSG(SK_SU_TUNAPARTY, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONSERIESMSG(SK_SU_BUNCHOFSHRIMP, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONSERIESMSG(SK_SU_FRESHSHRIMP, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONSERIESMSG(SK_SU_POWEROFFLOCK, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONSERIESMSG(SK_SU_HISS, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONSERIESMSG(SK_SU_MEOWMEOW, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONSERIESMSG(SK_SU_CHATTERING, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONSERIESMSG(SK_SU_GROOMING, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONSERIESMSG(SK_SU_SHRIMPARTY, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONSERIESMSG(SK_SU_PURRING, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
// OFFSET: 0x00465BD2
// FUNCTION: fn_02950
ASB7_GROUND_ONSERIESMSG(SK_SU_CN_METEOR, CM_ASB6_JOB3_SKILL_TOGROUND, spCost)
// OFFSET: 0x00465CA2
// FUNCTION: fn_02952
ASB7_GROUND_ONSERIESMSG(SK_SU_NYANGGRASS, CM_ASB6_JOB3_SKILL_TOGROUND, position)


// ---- the summoner's (Doram) ----

// the levels of the series' skills without the one that gives the bonus
__forceinline int GetOceanSkillLevel(CPC* in_cpPC)
{
	int sum = in_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_SV_ROOTTWIST, 0)
		+ in_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_CN_METEOR, 0)
		+ in_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_CN_POWDERING, 0)
		+ in_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_SV_STEMSPEAR, 0);
	sum += in_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_NYANGGRASS, 0);
	sum += in_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_MEOWMEOW, 0);
	sum += in_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_SPIRITOFLAND, 0);
	sum += in_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_CHATTERING, 0);
	return sum;
}

__forceinline int GetAnimalSkillLevel(CPC* in_cpPC)
{
	int sum = in_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_LUNATICCARROTBEAT, 0)
		+ in_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_ARCLOUSEDASH, 0)
		+ in_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_PICKYPECK, 0)
		+ in_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_SCAROFTAROU, 0);
	sum += in_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_POWEROFFLOCK, 0);
	sum += in_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_SPIRITOFLIFE, 0);
	sum += in_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_SVG_SPIRIT, 0);
	sum += in_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_HISS, 0);
	return sum;
}

__forceinline int GetSeaSkillLevel(CPC* in_cpPC)
{
	int sum = in_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_FRESHSHRIMP, 0)
		+ in_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_BUNCHOFSHRIMP, 0)
		+ in_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_TUNAPARTY, 0)
		+ in_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_TUNABELLY, 0);
	sum += in_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_GROOMING, 0);
	sum += in_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_SHRIMPARTY, 0);
	sum += in_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_SPIRITOFSEA, 0);
	sum += in_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_PURRING, 0);
	return sum;
}

// 0x464b91, 0x464b85, 0x464b97, 0x464b8b, 0x465b65: the same number for every level
// FOLDED: fn_02907
int SK_SU_SPRITEMABLE::GetPlusMaxHP(int in_SKLevel) const { return 1000; }
// FOLDED: fn_02904
int SK_SU_SPRITEMABLE::GetPlusMaxSP(int in_SKLevel) const { return 100; }
// FOLDED: fn_02906
int SK_SU_POWEROFLAND::GetPlusPercent(int in_SKLevel) const { return 20; }
// FOLDED: fn_02906
int SK_SU_POWEROFLAND::GetSeriesPlusPercent(int in_SKLevel) const { return 20; }
// OFFSET: 0x00464B91
// FUNCTION: fn_02906
int SK_SU_POWEROFLIFE::GetPlusAmount(int in_SKLevel) const { return 20; }
// FOLDED: fn_02906
int SK_SU_POWEROFLIFE::GetSeriesPlusPercent(int in_SKLevel) const { return 20; }
// OFFSET: 0x00464B8B
// FUNCTION: fn_02905
int SK_SU_POWEROFSEA::GetPlusPercent(int in_SKLevel) const { return 10; }
// FOLDED: fn_02906
int SK_SU_POWEROFSEA::GetSeriesPlusPercent(int in_SKLevel) const { return 20; }
// FOLDED: fn_02948
int SK_SU_SPIRITOFSEA::GetReducePostDelay(int in_SKLevel) const { return 5000; }

// 0x466cb7
// OFFSET: 0x00466CB7
// FUNCTION: fn_02973
int SKill_Ocean_Series::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	static SK_SU_POWEROFLAND* cpSK_SU_POWEROFLAND = (SK_SU_POWEROFLAND*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SU_POWEROFLAND);
	if (receiver != SKID_SU_POWEROFLAND && MsgID == SM_LEVEL_UP)
	{
		CPC* pc = (CPC*)sender;
		const int isBonus = sender->GetInstantVar(CInstantVar::SU_POWEROFLAND_BONUS);
		const int skill = sender->GetType() == PC_TYPE ? pc->m_pcSkill.GetSkillLevel(SKID_SU_POWEROFLAND, 0) : 0;
		if (isBonus == 0 && skill > 0)
		{
			if (GetOceanSkillLevel(pc) >= 19)
			{
				sender->UpdateParameterValue(VAR_MAGICATKPERCENT, cpSK_SU_POWEROFLAND->GetSeriesPlusPercent(skill));
				sender->SetInstantVar(CInstantVar::SU_POWEROFLAND_BONUS, 1);
			}
		}
	}
	return this->OnSeriesMsg(sender, receiver, MsgID, skLevel, targetID, par3);
}

// 0x466ad7
// OFFSET: 0x00466AD7
// FUNCTION: fn_02972
int SKill_Animal_Series::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	static SK_SU_POWEROFLIFE* cpSK_SU_POWEROFLIFE = (SK_SU_POWEROFLIFE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SU_POWEROFLIFE);
	if (receiver != SKID_SU_POWEROFLIFE && MsgID == SM_LEVEL_UP)
	{
		CPC* pc = (CPC*)sender;
		const int isBonus = sender->GetInstantVar(CInstantVar::SU_POWEROFLIFE_BONUS);
		const int skill = sender->GetType() == PC_TYPE ? pc->m_pcSkill.GetSkillLevel(SKID_SU_POWEROFLIFE, 0) : 0;
		if (isBonus == 0 && skill > 0)
		{
			if (GetAnimalSkillLevel(pc) >= 19)
			{
				CITZMsg msg;
				msg.m_command = SF_AddRangeAttackDamage;
				msg.m_pad0 = 1;
				msg.m_statusID = cpSK_SU_POWEROFLIFE->GetSeriesPlusPercent(skill);
				msg.m_amount = 0;
				CCharacterMgr::GetObj()->SendCommand(sender->GetAccountID(), &msg);
				sender->SetInstantVar(CInstantVar::SU_POWEROFLIFE_BONUS, 1);
			}
		}
	}
	return this->OnSeriesMsg(sender, receiver, MsgID, skLevel, targetID, par3);
}

// 0x466e66
// OFFSET: 0x00466E66
// FUNCTION: fn_02974
int SKill_Sea_Series::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	static SK_SU_POWEROFSEA* cpSK_SU_POWEROFSEA = (SK_SU_POWEROFSEA*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SU_POWEROFSEA);
	if (SKID_SU_POWEROFSEA != receiver && MsgID == SM_LEVEL_UP)
	{
		CPC* pc = (CPC*)sender;
		const int isBonus = sender->GetInstantVar(CInstantVar::SU_POWEROFLAND_BONUS);
		const int skill = sender->GetType() == PC_TYPE ? pc->m_pcSkill.GetSkillLevel(SKID_SU_POWEROFSEA, 0) : 0;
		if (isBonus == 0 && skill > 0)
		{
			if (GetSeaSkillLevel(pc) >= 19)
			{
				CITZMsg msg;
				msg.m_command = SF_AddHealValue;
				msg.m_pad0 = cpSK_SU_POWEROFSEA->GetSeriesPlusPercent(skill);
				CCharacterMgr::GetObj()->SendCommand(sender->GetAccountID(), &msg);
				sender->UpdateParameterValue(VAR_MAXHPAMOUNT, 3000);
				sender->UpdateParameterValue(VAR_MAXSPAMOUNT, 300);
				sender->SetInstantVar(CInstantVar::SU_POWEROFLAND_BONUS, 1);
			}
		}
	}
	return this->OnSeriesMsg(sender, receiver, MsgID, skLevel, targetID, par3);
}

// 0x46647b
// FOLDED: fn_02956
int SK_SU_SPIRITOFLIFE::OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3)
{
	return CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
}

// OFFSET: 0x0046647B
// FUNCTION: fn_02956
int SK_SU_SPIRITOFLAND::OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3)
{
	return CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
}

// 0x46649b
// OFFSET: 0x0046649B
// FUNCTION: fn_02957
int SK_SU_SPIRITOFSEA::OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		CITZMsg msg;
		msg.m_command = SF_SubSkillDelay;
		msg.m_pad0 = SKID_SU_TUNABELLY;
		msg.m_statusID = this->GetReducePostDelay(skLevel);
		msg.m_amount = 0;
		CCharacterMgr::GetObj()->SendCommand(sender->GetAccountID(), &msg);
		break;
	}
	case SM_RESET_SKILL:
		if (skLevel > 0)
		{
			CITZMsg msg;
			msg.m_command = SF_AddSkillDelay;
			msg.m_pad0 = SKID_SU_TUNABELLY;
			msg.m_statusID = this->GetReducePostDelay(skLevel);
			msg.m_amount = 0;
			CCharacterMgr::GetObj()->SendCommand(sender->GetAccountID(), &msg);
		}
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// 0x465d0d
// OFFSET: 0x00465D0D
// FUNCTION: fn_02953
int SK_SU_POWEROFLAND::OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
		if (skLevel > 0)
		{
			sender->UpdateParameterValue(VAR_INTAMOUNT, this->GetPlusPercent(skLevel));
			if (sender->GetInstantVar(CInstantVar::SU_POWEROFLAND_BONUS) == 0)
			{
				if (GetOceanSkillLevel((CPC*)sender) >= 20)
				{
					sender->UpdateParameterValue(VAR_MAGICATKPERCENT, this->GetSeriesPlusPercent(skLevel));
					sender->SetInstantVar(CInstantVar::SU_POWEROFLAND_BONUS, 1);
				}
			}
		}
		break;
	case SM_RESET_SKILL:
		if (skLevel > 0)
		{
			sender->UpdateParameterValue(VAR_INTAMOUNT, -this->GetPlusPercent(skLevel));
			if (sender->GetInstantVar(CInstantVar::SU_POWEROFLAND_BONUS) > 0)
			{
				sender->UpdateParameterValue(VAR_MAGICATKPERCENT, -this->GetSeriesPlusPercent(skLevel));
				sender->SetInstantVar(CInstantVar::SU_POWEROFLAND_BONUS, 0);
			}
		}
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// 0x465e9e; 0x11 with a negative amount in ASB7 as well, where the others use the pair of commands
// OFFSET: 0x00465E9E
// FUNCTION: fn_02954
int SK_SU_POWEROFLIFE::OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3)
{
	static SK_SU_POWEROFLIFE* cpSK_SU_POWEROFLIFE = (SK_SU_POWEROFLIFE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SU_POWEROFLIFE);
	switch (MsgID)
	{
	case SM_USE_SKILL:
		if (skLevel > 0)
		{
			CITZMsg msg;
			msg.m_command = SF_AddExtParam;
			msg.m_statusID = VAR_AVOIDSUCCESSVALUE;
			msg.m_amount = cpSK_SU_POWEROFLIFE->GetPlusAmount(skLevel);
			CCharacterMgr::GetObj()->SendCommand(sender->GetAccountID(), &msg);
			msg.m_command = SF_AddExtParam;
			msg.m_statusID = VAR_CRITICALSUCCESSVALUE;
			msg.m_amount = cpSK_SU_POWEROFLIFE->GetPlusAmount(skLevel) * 10;
			CCharacterMgr::GetObj()->SendCommand(sender->GetAccountID(), &msg);
			((CActor*)sender)->NotifyStatusAmount(0xa6, cpSK_SU_POWEROFLIFE->GetPlusAmount(skLevel));
			if (sender->GetInstantVar(CInstantVar::SU_POWEROFLIFE_BONUS) == 0)
			{
				if (GetAnimalSkillLevel((CPC*)sender) >= 20)
				{
					CITZMsg bonus;
					bonus.m_command = SF_AddRangeAttackDamage;
					bonus.m_pad0 = 1;
					bonus.m_statusID = cpSK_SU_POWEROFLIFE->GetSeriesPlusPercent(skLevel);
					bonus.m_amount = 0;
					CCharacterMgr::GetObj()->SendCommand(sender->GetAccountID(), &bonus);
					sender->SetInstantVar(CInstantVar::SU_POWEROFLIFE_BONUS, 1);
				}
			}
		}
		break;
	case SM_RESET_SKILL:
		if (skLevel > 0)
		{
			CITZMsg msg;
			msg.m_command = SF_AddExtParam;
			msg.m_statusID = VAR_AVOIDSUCCESSVALUE;
			msg.m_amount = -cpSK_SU_POWEROFLIFE->GetPlusAmount(skLevel);
			CCharacterMgr::GetObj()->SendCommand(sender->GetAccountID(), &msg);
			msg.m_statusID = VAR_CRITICALSUCCESSVALUE;
			msg.m_amount = cpSK_SU_POWEROFLIFE->GetPlusAmount(skLevel) * -10;
			CCharacterMgr::GetObj()->SendCommand(sender->GetAccountID(), &msg);
			((CActor*)sender)->NotifyStatusAmount(0xa6, -cpSK_SU_POWEROFLIFE->GetPlusAmount(skLevel));
			if (sender->GetInstantVar(CInstantVar::SU_POWEROFLIFE_BONUS) > 0)
			{
				CITZMsg bonus;
				bonus.m_command = SF_AddRangeAttackDamage;
				bonus.m_pad0 = 1;
				bonus.m_statusID = -cpSK_SU_POWEROFLIFE->GetSeriesPlusPercent(skLevel);
				bonus.m_amount = 0;
				CCharacterMgr::GetObj()->SendCommand(sender->GetAccountID(), &bonus);
				sender->SetInstantVar(CInstantVar::SU_POWEROFLIFE_BONUS, 0);
			}
		}
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// 0x466221
// OFFSET: 0x00466221
// FUNCTION: fn_02955
int SK_SU_POWEROFSEA::OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
		if (skLevel > 0)
		{
			CITZMsg msg;
			msg.m_command = SF_AddHealValue;
			msg.m_pad0 = this->GetPlusPercent(skLevel);
			sender->UpdateParameterValue(VAR_MAXHPAMOUNT, 1000);
			sender->UpdateParameterValue(VAR_MAXSPAMOUNT, 100);
			if (sender->GetInstantVar(CInstantVar::SU_POWEROFLAND_BONUS) == 0)
			{
				if (GetSeaSkillLevel((CPC*)sender) >= 20)
				{
					msg.m_pad0 += this->GetSeriesPlusPercent(skLevel);
					sender->SetInstantVar(CInstantVar::SU_POWEROFLAND_BONUS, 1);
					sender->UpdateParameterValue(VAR_MAXHPAMOUNT, 3000);
					sender->UpdateParameterValue(VAR_MAXSPAMOUNT, 300);
				}
			}
			CCharacterMgr::GetObj()->SendCommand(sender->GetAccountID(), &msg);
		}
		break;
	case SM_RESET_SKILL:
		if (skLevel > 0)
		{
			CITZMsg msg;
			msg.m_command = SF_SubHealValue;
			msg.m_pad0 = this->GetPlusPercent(skLevel);
			int healing = -1000;
			int range = -100;
			if (sender->GetInstantVar(CInstantVar::SU_POWEROFLAND_BONUS) > 0)
			{
				msg.m_pad0 += this->GetSeriesPlusPercent(skLevel);
				healing = -4000;
				range = -400;
				sender->SetInstantVar(CInstantVar::SU_POWEROFLAND_BONUS, 0);
			}
			CCharacterMgr::GetObj()->SendCommand(sender->GetAccountID(), &msg);
			sender->UpdateParameterValue(VAR_MAXHPAMOUNT, healing);
			sender->UpdateParameterValue(VAR_MAXSPAMOUNT, range);
		}
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// 0x4667de
// OFFSET: 0x004667DE
// FUNCTION: fn_02966
int SK_SU_BASIC_SKILL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
		sender->SetEffective(EFST_KAFRA_STORE, 9999, 1, 0, 0, 0);
		break;
	case SM_RESET_SKILL:
		sender->ResetEffective(EFST_KAFRA_STORE, 0);
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// 0x4669d7
// OFFSET: 0x004669D7
// FUNCTION: fn_02971
int SK_SU_SPRITEMABLE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	static SK_SU_SPRITEMABLE* cpSK_SU_SPRITEMABLE = (SK_SU_SPRITEMABLE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SU_SPRITEMABLE);
	switch (MsgID)
	{
	case SM_USE_SKILL:
		sender->ResetEffective(EFST_SPRITEMABLE, 0);
		sender->SetEffective(EFST_SPRITEMABLE, 9999, cpSK_SU_SPRITEMABLE->GetPlusMaxHP(skLevel), cpSK_SU_SPRITEMABLE->GetPlusMaxSP(skLevel), 0, 0);
		break;
	case SM_RESET_SKILL:
		sender->ResetEffective(EFST_SPRITEMABLE, 0);
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// 0x466975
// OFFSET: 0x00466975
// FUNCTION: fn_02970
int SK_SU_SOULATTACK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
		sender->SetEffective(EFST_SOULATTACK, 9999, 1, 0, 0, 0);
		break;
	case SM_RESET_SKILL:
		sender->ResetEffective(EFST_SOULATTACK, 0);
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// 0x4665bc
// OFFSET: 0x004665BC
// FUNCTION: fn_02960
int SK_SU_CN_POWDERING::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CPC*)ch)->IsExistItem(11602, 1, false))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_SU_CN_POWDERING, 11602, 1);
			result = FAIL_SENT;
			return 0;
		}
		return 1;
	}
	result = 10;
	return 0;
}

// 0x46655f
// OFFSET: 0x0046655F
// FUNCTION: fn_02959
int SK_SU_BUNCHOFSHRIMP::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CPC*)ch)->IsExistItem(567, 1, false))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_SU_BUNCHOFSHRIMP, 567, 1);
			result = FAIL_SENT;
			return 0;
		}
		return 1;
	}
	result = 10;
	return 0;
}

// 0x4666d3
// OFFSET: 0x004666D3
// FUNCTION: fn_02962
int SK_SU_LUNATICCARROTBEAT::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
		return 1;
	result = 10;
	return 0;
}

// 0x466537
// OFFSET: 0x00466537
// FUNCTION: fn_02958
int SK_SU_ARCLOUSEDASH::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (target != NULL && target->GetType() != NPC_MOB_TYPE)
		return 1;
	result = FAIL_WRONG_TARGET;
	return 0;
}

// 0x4666fa
// OFFSET: 0x004666FA
// FUNCTION: fn_02964
int SK_SU_TUNABELLY::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (target != NULL && target->GetType() == PC_TYPE)
	{
		int state;
		target->GetParameterValue(VAR_STATE, state);
		if (state != 5)
		{
			if (target->GetEffectState() & EFFECTSTATE_MADOGEAR)
			{
				result = FAIL_TARGET_MADO;
				return 0;
			}
			return 1;
		}
	}
	result = FAIL_WRONG_TARGET;
	return 0;
}

// 0x466754
// OFFSET: 0x00466754
// FUNCTION: fn_02965
int SK_SU_TUNAPARTY::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (target == ch)
		return 1;
	if (target->GetType() != PC_TYPE)
	{
		result = FAIL_WRONG_TARGET;
		return 0;
	}
	if (target->GetMapRes() == NULL)
		return 0;
	int state;
	target->GetParameterValue(VAR_STATE, state);
	if (state == 5 || target->GetType() == NPC_MOB_TYPE)
	{
		result = FAIL_WRONG_TARGET;
		return 0;
	}
	if ((target->IsSiegeMode() || target->IsBattleFieldMode() || target->GetMapRes()->IsItPossible(0)) && target->IsTarget(ch, 0))
	{
		result = FAIL_WRONG_TARGET;
		return 0;
	}
	return 1;
}

// 0x466619
// OFFSET: 0x00466619
// FUNCTION: fn_02961
int SK_SU_FRESHSHRIMP::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (target == ch)
		return 1;
	if (target == NULL || target->GetMapRes() == NULL || target->GetType() != PC_TYPE)
	{
		result = FAIL_WRONG_TARGET;
		return 0;
	}
	int state;
	target->GetParameterValue(VAR_STATE, state);
	if (state == 5 || target->GetType() == NPC_MOB_TYPE)
	{
		result = FAIL_WRONG_TARGET;
		return 0;
	}
	if ((target->IsSiegeMode() || target->IsBattleFieldMode() || target->GetMapRes()->IsItPossible(0)) && target->IsTarget(ch, 0))
	{
		result = FAIL_WRONG_TARGET;
		return 0;
	}
	if (target->GetEffectState() & EFFECTSTATE_MADOGEAR)
	{
		result = FAIL_TARGET_MADO;
		return 0;
	}
	return 1;
}

// ---- the Star Emperor's: they need a stance; the strongest ones the universe stance on a map of war ----
// 0x46bfa1. ASB7 has the function once per class (the linker folds them), as the next ones.
#define ASB7_UNIVERSE_CONDITION(CLASS) \
int CLASS::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const \
{ \
	if (ch->GetEffective(EFST_UNIVERSESTANCE, 0) && (ch->IsSiegeMode() || ch->IsBattleFieldMode() || ch->IsItPossible(0))) \
		return 1; \
	return 0; \
}

// OFFSET: 0x0046BFA1
// FUNCTION: fn_03138
ASB7_UNIVERSE_CONDITION(SK_SJ_STAREMPEROR)
ASB7_UNIVERSE_CONDITION(SK_SJ_NOVAEXPLOSING)
ASB7_UNIVERSE_CONDITION(SK_SJ_GRAVITYCONTROL)
ASB7_UNIVERSE_CONDITION(SK_SJ_BOOKOFDIMENSION)
ASB7_UNIVERSE_CONDITION(SK_SJ_BOOKOFCREATINGSTAR)

// 0x46bfec (star), 0x46c08b (moon), 0x46c0c4 (sun)
#define ASB7_STANCE_CONDITION(CLASS, STANCE) \
int CLASS::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const \
{ \
	if (ch->GetEffective(STANCE, 0) || ch->GetEffective(EFST_UNIVERSESTANCE, 0)) \
		return 1; \
	return 0; \
}

// OFFSET: 0x0046BFEC
// FUNCTION: fn_03139
// OFFSET: 0x0046C08B
// FUNCTION: fn_03141
// OFFSET: 0x0046C0C4
// FUNCTION: fn_03142
ASB7_STANCE_CONDITION(SK_SJ_LIGHTOFSTAR, EFST_STARSTANCE)
ASB7_STANCE_CONDITION(SK_SJ_FLASHKICK, EFST_STARSTANCE)
ASB7_STANCE_CONDITION(SK_SJ_FALLINGSTAR, EFST_STARSTANCE)
ASB7_STANCE_CONDITION(SK_SJ_LIGHTOFMOON, EFST_LUNARSTANCE)
ASB7_STANCE_CONDITION(SK_SJ_NEWMOONKICK, EFST_LUNARSTANCE)
ASB7_STANCE_CONDITION(SK_SJ_LIGHTOFSUN, EFST_SUNSTANCE)
ASB7_STANCE_CONDITION(SK_SJ_PROMINENCEKICK, EFST_SUNSTANCE)

// 0x46c025: the first question is covered by the second one
// OFFSET: 0x0046C025
// FUNCTION: fn_03140
int SK_SJ_FULLMOONKICK::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (!ch->GetEffective(EFST_LUNARSTANCE, 0) && !ch->GetEffective(EFST_UNIVERSESTANCE, 0) && !ch->GetEffective(EFST_NEWMOON, 0))
		return 0;
	if (!ch->GetEffective(EFST_NEWMOON, 0))
		return 0;
	return 1;
}

// 0x46c0fd
// OFFSET: 0x0046C0FD
// FUNCTION: fn_03143
int SK_SJ_SOLARBURST::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (ch->GetEffective(EFST_SUNSTANCE, 0) || ch->GetEffective(EFST_UNIVERSESTANCE, 0))
		{
			if (ch->GetEffective(EFST_COMBOATTACK, 0) != 10)
			{
				SendPacket_ZC_ACK_TOUSESKILL_FAIL_COMBOSKILL((CPC*)ch, SKID_SJ_SOLARBURST, SKID_SJ_PROMINENCEKICK);
				result = FAIL_SENT;
				return 0;
			}
			return 1;
		}
	}
	return 0;
}

// 0x46c174
// OFFSET: 0x0046C174
// FUNCTION: fn_03144
int SK_SJ_PURIFY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_SG_DEVIL, SKID_SG_DEVIL, targetID,
			((CPC*)sender)->m_pcSkill.GetSkillLevel(SKID_SG_DEVIL, 0), MSGpar::CVar());
		break;
	case SM_RESET_SKILL:
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_SG_DEVIL, SKID_SG_DEVIL, targetID,
			((CPC*)sender)->m_pcSkill.GetSkillLevel(SKID_SG_DEVIL, 0), MSGpar::CVar());
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// ---- the monsters' second breaths: frozen, blind or the like by the level's chance ----
// FOLDED: fn_02893
int SK_NPC_ICEBREATH2::GetSuccessPercent(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02893
int SK_NPC_ACIDBREATH2::GetSuccessPercent(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02894
int SK_NPC_ICEBREATH2::GetHandicapTime(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02894
int SK_NPC_ACIDBREATH2::GetHandicapTime(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }

// OFFSET: 0x0046C891
// FUNCTION: fn_03160
void SK_NPC_ICEBREATH2::ApplyHandicap(CActor* in_cpActor, CCharacter* in_cpTarget, int in_SKLevel) const
{
	if (in_cpTarget->IsTarget(in_cpActor, 8))
		in_cpActor->SetHandicapState(BODY_FREEZING, in_cpTarget, GetSuccessPercent(in_SKLevel), in_cpActor->GetParameterValue64(VAR_ATTACKMT),
			GetHandicapTime(in_SKLevel), 0, 0);
}

// OFFSET: 0x0046C8E2
// FUNCTION: fn_03161
void SK_NPC_ACIDBREATH2::ApplyHandicap(CActor* in_cpActor, CCharacter* in_cpTarget, int in_SKLevel) const
{
	if (in_cpTarget->IsTarget(in_cpActor, 8))
		in_cpActor->SetHandicapState(HEALTH_POISON, in_cpTarget, GetSuccessPercent(in_SKLevel), in_cpActor->GetParameterValue64(VAR_ATTACKMT),
			GetHandicapTime(in_SKLevel), 0, 0);
}

// ---- the Soul Reaper's ----
// OFFSET: 0x0046A44C
// FUNCTION: fn_03086
// OFFSET: 0x0046A4C8
// FUNCTION: fn_03087
// OFFSET: 0x0046A544
// FUNCTION: fn_03088
// OFFSET: 0x0046A5C0
// FUNCTION: fn_03089
// OFFSET: 0x0046A63C
// FUNCTION: fn_03090
// OFFSET: 0x0046A6B8
// FUNCTION: fn_03091
// OFFSET: 0x0046A734
// FUNCTION: fn_03092
ASB7_SKILL_VALUE(SK_SP_SHA, GetNeedSoulCount, 0x2719)  // 0x46a44c
ASB7_SKILL_VALUE(SK_SP_SOULDIVISION, GetNeedSoulCount, 0x2719)  // 0x46a4c8
ASB7_SKILL_VALUE(SK_SP_SOULEXPLOSION, GetNeedSoulCount, 0x2719)  // 0x46a544
ASB7_SKILL_VALUE(SK_SP_SOULREAPER, GetNeedSoulCount, 0x2719)  // 0x46a5c0
ASB7_SKILL_VALUE(SK_SP_SOULUNITY, GetNeedSoulCount, 0x2719)  // 0x46a63c
ASB7_SKILL_VALUE(SK_SP_SPA, GetNeedSoulCount, 0x2719)  // 0x46a6b8
ASB7_SKILL_VALUE(SK_SP_SWHOO, GetNeedSoulCount, 0x2719)  // 0x46a734
// 0x464839, 0x464825
// OFFSET: 0x00464839
// FUNCTION: fn_02894
int SK_SP_SOULCURSE::GetNeedSoulCount(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02894
int SK_SP_SOULFAIRY::GetNeedSoulCount(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02894
int SK_SP_SOULFALCON::GetNeedSoulCount(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02894
int SK_SP_SOULGOLEM::GetNeedSoulCount(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02894
int SK_SP_SOULSHADOW::GetNeedSoulCount(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02893
int SK_SP_KAUTE::GetNeedSoulCount(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }

// 0x46b154
// OFFSET: 0x0046B154
// FUNCTION: fn_03108
int SK_SP_SOULENERGY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
		break;
	case SM_RESET_SKILL:
		sender->ResetEffective(EFST_SOULENERGY, 0);
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// 0x46a9a6, 0x46ae4a, 0x46b01f
#define ASB7_SOUL_CONDITION(CLASS) \
int CLASS::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const \
{ \
	if (ch->GetType() != PC_TYPE) \
		return 0; \
	if (this->GetNeedSoulCount(level) > ((CPC*)ch)->m_pcSkill.GetNumOfSouls()) \
	{ \
		result = FAIL_NO_SOULS; \
		return 0; \
	} \
	return 1; \
}

// OFFSET: 0x0046A9A6
// FUNCTION: fn_03095
// OFFSET: 0x0046AE4A
// FUNCTION: fn_03102
// OFFSET: 0x0046B01F
// FUNCTION: fn_03105
ASB7_SOUL_CONDITION(SK_SP_SHA)
ASB7_SOUL_CONDITION(SK_SP_SOULREAPER)
ASB7_SOUL_CONDITION(SK_SP_SOULUNITY)

// 0x46a9f2
// OFFSET: 0x0046A9F2
// FUNCTION: fn_03096
int SK_SP_SOULCURSE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != PC_TYPE)
		return 0;
	if (target == NULL)
	{
		result = FAIL_WRONG_TARGET;
		return 0;
	}
	if (this->GetNeedSoulCount(level) > ((CPC*)ch)->m_pcSkill.GetNumOfSouls())
	{
		result = FAIL_NO_SOULS;
		return 0;
	}
	return 1;
}

// 0x46abcb (fairy), 0x46aca0 (falcon), 0x46ad75 (golem), 0x46af4a (shadow): a soul can be given to anyone but a monster, and
// not over another one
#define ASB7_GIVE_SOUL_CONDITION(CLASS, OTHER1, OTHER2, OTHER3) \
int CLASS::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const \
{ \
	if (ch->GetType() != PC_TYPE) \
		return 0; \
	if (target == NULL || target->GetType() == NPC_MOB_TYPE) \
	{ \
		result = FAIL_WRONG_TARGET; \
		return 0; \
	} \
	if (this->GetNeedSoulCount(level) > ((CPC*)ch)->m_pcSkill.GetNumOfSouls()) \
	{ \
		result = FAIL_NO_SOULS; \
		return 0; \
	} \
	if (target->GetEffective(OTHER1, 0) || target->GetEffective(OTHER2, 0) || target->GetEffective(OTHER3, 0) \
		|| target->GetEffective(EFST_SOULLINK, 0)) \
	{ \
		result = FAIL_STATE_IN_THE_WAY; \
		return 0; \
	} \
	return 1; \
}

// OFFSET: 0x0046ABCB
// FUNCTION: fn_03099
// OFFSET: 0x0046ACA0
// FUNCTION: fn_03100
// OFFSET: 0x0046AD75
// FUNCTION: fn_03101
// OFFSET: 0x0046AF4A
// FUNCTION: fn_03104
ASB7_GIVE_SOUL_CONDITION(SK_SP_SOULFAIRY, EFST_SOULSHADOW, EFST_SOULGOLEM, EFST_SOULFALCON)
ASB7_GIVE_SOUL_CONDITION(SK_SP_SOULFALCON, EFST_SOULSHADOW, EFST_SOULGOLEM, EFST_SOULFAIRY)
ASB7_GIVE_SOUL_CONDITION(SK_SP_SOULGOLEM, EFST_SOULSHADOW, EFST_SOULFALCON, EFST_SOULFAIRY)
ASB7_GIVE_SOUL_CONDITION(SK_SP_SOULSHADOW, EFST_SOULGOLEM, EFST_SOULFALCON, EFST_SOULFAIRY)

// 0x46aa4f
// OFFSET: 0x0046AA4F
// FUNCTION: fn_03097
int SK_SP_SOULDIVISION::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != PC_TYPE)
		return 0;
	if (target->GetType() != PC_TYPE)
	{
		result = FAIL_ONLY_PLAYERS;
		return 0;
	}
	if (this->GetNeedSoulCount(level) > ((CPC*)ch)->m_pcSkill.GetNumOfSouls())
	{
		result = FAIL_NO_SOULS;
		return 0;
	}
	if (!ch->IsSiegeMode() && !ch->IsBattleFieldMode() && !ch->IsItPossible(0))
		return 0;
	return 1;
}

// 0x46aad3
// OFFSET: 0x0046AAD3
// FUNCTION: fn_03098
int SK_SP_SOULEXPLOSION::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != PC_TYPE)
		return 0;
	if (this->GetNeedSoulCount(level) > ((CPC*)ch)->m_pcSkill.GetNumOfSouls())
	{
		result = FAIL_NO_SOULS;
		return 0;
	}
	if (!ch->IsSiegeMode() && !ch->IsBattleFieldMode() && !ch->IsItPossible(0))
		return 0;
	if (!target->GetEffective(EFST_SOULSHADOW, 0) && !target->GetEffective(EFST_SOULGOLEM, 0) && !target->GetEffective(EFST_SOULFAIRY, 0)
		&& !target->GetEffective(EFST_SOULFALCON, 0) && !target->GetEffective(EFST_SOULLINK, 0))
		return 0;
	if (target->GetParameterValue64(VAR_HP) < 10)
		return 0;
	return 1;
}

// 0x46ae96
// OFFSET: 0x0046AE96
// FUNCTION: fn_03103
int SK_SP_SOULREVOLVE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != PC_TYPE)
		return 0;
	if (target->GetType() != PC_TYPE)
		return 0;
	if (ch != target && !((CPC*)ch)->IsMyPartyMember(target->GetAccountID()))
	{
		result = FAIL_WRONG_TARGET;
		return 0;
	}
	if (!target->GetEffective(EFST_SOULSHADOW, 0) && !target->GetEffective(EFST_SOULGOLEM, 0) && !target->GetEffective(EFST_SOULFAIRY, 0)
		&& !target->GetEffective(EFST_SOULFALCON, 0) && !target->GetEffective(EFST_SOULLINK, 0))
		return 0;
	return 1;
}

// 0x46b06b
// OFFSET: 0x0046B06B
// FUNCTION: fn_03106
int SK_SP_SPA::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != PC_TYPE)
		return 0;
	if (target == NULL || target->GetType() != NPC_MOB_TYPE)
	{
		result = FAIL_WRONG_TARGET;
		return 0;
	}
	if (this->GetNeedSoulCount(level) > ((CPC*)ch)->m_pcSkill.GetNumOfSouls())
	{
		result = FAIL_NO_SOULS;
		return 0;
	}
	return 1;
}

// 0x46b0d1
// OFFSET: 0x0046B0D1
// FUNCTION: fn_03107
int SK_SP_SWHOO::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != PC_TYPE)
		return 0;
	if (!ch->GetEffective(EFST_USE_SKILL_SP_SPA, 0))
	{
		result = FAIL_STATE_IN_THE_WAY;
		return 0;
	}
	if (target->GetType() == PC_TYPE)
	{
		result = FAIL_WRONG_TARGET;
		return 0;
	}
	if (this->GetNeedSoulCount(level) > ((CPC*)ch)->m_pcSkill.GetNumOfSouls())
	{
		result = FAIL_NO_SOULS;
		return 0;
	}
	return 1;
}

// 0x46a82c: to the partner, the child, a soul linker, one with a soul link or in the soul unity, or oneself; one with a
// family may give it to anyone
// OFFSET: 0x0046A82C
// FUNCTION: fn_03094
int SK_SP_KAUTE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != PC_TYPE)
		return 0;
	if (target->GetType() != PC_TYPE)
		return 0;
	CPC* pc = (CPC*)ch;
	if (this->GetNeedSoulCount(level) > pc->m_pcSkill.GetNumOfSouls())
	{
		result = FAIL_NO_SOULS;
		return 0;
	}
	double hp = (double)ch->GetParameterValue64(VAR_HP);
	if (ch->GetParameterValue64(VAR_MAXHP) * 30.0 / 100.0 > hp)
	{
		result = 2;
		return 0;
	}
	CPC* partner = CCharacterMgr::GetObj()->FindPCByGID(pc->m_marriageInfo.partnerGID);
	if (partner != NULL)
	{
		const unsigned long partnerAID = partner->GetAccountID();
		if (partnerAID == target->GetAccountID())
			return 1;
	}
	if (pc->m_familyInfo.familyIndex > 0)
	{
		CPC* baby = CCharacterMgr::GetObj()->FindPCByGID(pc->m_familyInfo.baby);
		if (baby != NULL && baby->GetAccountID() == target->GetAccountID())
			return 1;
	}
	if (pc->m_familyInfo.familyIndex < 1)
	{
		const int job = GetPureJob(((CPC*)target)->m_characterInfo.job);
		if (job != JT_LINKER && job != JT_SOUL_REAPER && !target->GetEffective(EFST_SOULLINK, 0) && !target->GetEffective(EFST_SOULUNITY, 0)
			&& target->GetAccountID() != ch->GetAccountID())
		{
			result = FAIL_WRONG_TARGET;
			return 0;
		}
	}
	return 1;
}

// ---- everyone's ----
// 0x46c6b4 (vending), 0x46c612 (buying)
#define ASB7_ASSISTANT_CONDITION(CLASS, STATE) \
int CLASS::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const \
{ \
	if (target->GetType() != PC_TYPE) \
		return 0; \
	if (ch->GetMapRes() == NULL) \
		return 0; \
	if (ch->GetMapRes()->isInstantMap() || ch->GetMapRes()->IsItPossible(0) || ch->IsSiegeMode() || ch->IsBattleFieldMode()) \
	{ \
		result = 87; \
		return 0; \
	} \
	const int endTime = ch->GetEffective(STATE, 0); \
	if (_time32(NULL) < endTime) \
	{ \
		result = 89; \
		return 0; \
	} \
	ch->ResetEffective(STATE, 0); \
	return 1; \
}

// OFFSET: 0x0046C612
// FUNCTION: fn_03155
// OFFSET: 0x0046C6B4
// FUNCTION: fn_03156
ASB7_ASSISTANT_CONDITION(SK_ALL_ASSISTANT_VENDING, EFST_ASSISTANT_VENDING)
ASB7_ASSISTANT_CONDITION(SK_ALL_ASSISTANT_BUYING, EFST_ASSISTANT_BUYING)

// 0x665f09
// OFFSET: 0x00665F09
// FUNCTION: fn_15209
int SK_AB_VITUPERATUM::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		const __int64 value = target->GetParameterValue64(VAR_BODYSTATE);
		if (value == 1 || value == 2)
		{
			result = 10;
			return 0;
		}
	}
	return 1;
}

// 0x665b15: a gemstone (717) is needed when the last parameter asks for it
// OFFSET: 0x00665B15
// FUNCTION: fn_15198
std::pair<bool, int> SK_AB_VITUPERATUM::IsSpellConditionGratify2nd(CCharacter* ch, CCharacter* target, const int level,
	const int par) const
{
	if (ch->GetType() != PC_TYPE)
		return std::pair<bool, int>(true, 0);
	if (par != 0 && !static_cast<CPC*>(ch)->IsExistItem(717, 1, true))
		return std::pair<bool, int>(false, 8);
	int result = 10;
	if (!this->IsSpellConditionGratify(ch, target, level, result))
		return std::pair<bool, int>(false, result);
	return std::pair<bool, int>(true, 0);
}

// 0x665dde
// OFFSET: 0x00665DDE
// FUNCTION: fn_15205
int SK_AB_CONVENIO::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != PC_TYPE)
	{
		result = FAIL_SENT;
		return 0;
	}
	if (static_cast<CPC*>(ch)->m_characterInfo.isGroupMaster == 0)
	{
		result = 93;
		return 0;
	}
	if (ch->GetMapRes()->IsPropertyBlockSkill(SKID_AB_CONVENIO, 0))
	{
		result = 87;
		return 0;
	}
	return 1;
}

// 0x46e27d
// OFFSET: 0x0046E27D
// FUNCTION: fn_03218
int SK_NPC_EVILLAND2::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	const __int64 value = ch->GetParameterValue64(VAR_RACE);
	if (value == 1 || value == 6)
		return 1;
	return 0;
}

// 0x46d573
// OFFSET: 0x0046D573
// FUNCTION: fn_03189
int SK_NPC_CLOUD_KILL::GetGNDRange(short level)
{
	static STRUCT_SK_INTVALUE* s_table = (STRUCT_SK_INTVALUE*)this->GetInfo(0x2719);
	return (s_table)->value.GetValue(level - 1);
}

// 0x4659cd
// OFFSET: 0x004659CD
// FUNCTION: fn_02940
int SK_SU_LOPE::GetDistance(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* s_table = (STRUCT_SK_INTVALUE*)this->GetInfo(0x2719);
	return (s_table)->value.GetValue(in_SKLevel - 1);
}

// 0x46ce87, 0x46cf03
// OFFSET: 0x0046CE87
// FUNCTION: fn_03173
short SK_NPC_LEASH::GetAttackRange(int level)
{
	static STRUCT_SK_INTVALUE* s_table = (STRUCT_SK_INTVALUE*)this->GetInfo(0x271c);
	return (s_table)->value.GetValue(level - 1);
}

// OFFSET: 0x0046CF03
// FUNCTION: fn_03174
short SK_NPC_WIDELEASH::GetAttackRange(int level)
{
	static STRUCT_SK_INTVALUE* s_table = (STRUCT_SK_INTVALUE*)this->GetInfo(0x271c);
	return (s_table)->value.GetValue(level - 1);
}

// 0x46e5e4: a player's goes to the target's attack with the SP cost, a monster's to the third jobs' attack
// OFFSET: 0x0046E5E4
// FUNCTION: fn_03226
int SK_NPC_WIDECRITICALWOUND::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		switch (sender->GetType())
		{
		case PC_TYPE:
		{
			MSG_TYPE4_FIVEDWORD data = { 0 };
			data.data4 = par3;
			data.data5 = skLevel;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
			break;
		}
		case NPC_MOB_TYPE:
		{
			MSG_TYPE4_FIVEDWORD data = { 0 };
			data.data5 = skLevel;
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
			break;
		}
		}
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// the values a skill has per level in the skill script; the names of the functions are ours
// OFFSET: 0x00464B9F
// FUNCTION: fn_02908
// OFFSET: 0x00464C1B
// FUNCTION: fn_02909
// OFFSET: 0x00464C97
// FUNCTION: fn_02910
// OFFSET: 0x00464D13
// FUNCTION: fn_02911
// OFFSET: 0x00464F03
// FUNCTION: fn_02915
// OFFSET: 0x004650F5
// FUNCTION: fn_02919
// OFFSET: 0x004655E1
// FUNCTION: fn_02930
// OFFSET: 0x0046565D
// FUNCTION: fn_02931
// OFFSET: 0x004657D1
// FUNCTION: fn_02934
// OFFSET: 0x00465853
// FUNCTION: fn_02936
ASB7_SKILL_VALUE(SK_SU_SCRATCH, GetVAL1, 0x2719)  // 0x4657d1
ASB7_SKILL_VALUE(SK_SU_SCRATCH, GetVAL2, 0x271a)  // 0x464b9f
ASB7_SKILL_VALUE(SK_SU_SV_STEMSPEAR, GetVAL1, 0x2719)  // 0x464c1b
ASB7_SKILL_VALUE(SK_SU_SV_STEMSPEAR, GetVAL2, 0x271a)  // 0x465853
ASB7_SKILL_VALUE(SK_SU_SCAROFTAROU, GetVAL1, 0x2719)  // 0x4650f5
ASB7_SKILL_VALUE(SK_SU_LUNATICCARROTBEAT, GetVAL1, 0x2719)  // 0x46565d
ASB7_SKILL_VALUE(SK_SU_CN_POWDERING, GetVAL1, 0x2719)  // 0x4655e1
ASB7_SKILL_VALUE(SK_SU_CN_POWDERING, GetVAL2, 0x271a)
ASB7_SKILL_VALUE(SK_SU_CN_METEOR, GetVAL1, 0x2719)
ASB7_SKILL_VALUE(SK_SU_CN_METEOR, GetVAL2, 0x271a)  // 0x464d13
ASB7_SKILL_VALUE(SK_SU_CN_METEOR, GetVAL3, 0x272c)  // 0x464c97
ASB7_SKILL_VALUE(SK_SU_CN_METEOR, GetVAL4, 0x272d)  // 0x465a55
// OFFSET: 0x004656D9
// FUNCTION: fn_02932
ASB7_SKILL_VALUE(SK_SU_NYANGGRASS, GetVAL1, 0x2719)
// OFFSET: 0x00464FFD
// FUNCTION: fn_02917
ASB7_SKILL_VALUE(SK_SU_NYANGGRASS, GetVAL2, 0x271a)
ASB7_SKILL_VALUE(SK_SU_SV_ROOTTWIST, GetVAL1, 0x2719)  // 0x4651f5
// OFFSET: 0x00464E87
// FUNCTION: fn_02914
ASB7_SKILL_VALUE(SK_SU_ARCLOUSEDASH, GetVAL1, 0x2719)
ASB7_SKILL_VALUE(SK_SU_ARCLOUSEDASH, GetVAL2, 0x271a)  // 0x465ad1
// OFFSET: 0x00464F7F
// FUNCTION: fn_02916
ASB7_SKILL_VALUE(SK_SU_GROOMING, GetVAL1, 0x2719)
// OFFSET: 0x00465079
// FUNCTION: fn_02918
ASB7_SKILL_VALUE(SK_SU_PURRING, GetVAL1, 0x2719)
ASB7_SKILL_VALUE(SK_SU_HISS, GetVAL1, 0x2719)  // 0x46594b
// OFFSET: 0x00464E0B
// FUNCTION: fn_02913
ASB7_SKILL_VALUE(SK_SU_HISS, GetVAL2, 0x271a)
// OFFSET: 0x00465755
// FUNCTION: fn_02933
ASB7_SKILL_VALUE(SK_SU_POWEROFFLOCK, GetVAL1, 0x2719)
// OFFSET: 0x00464D8F
// FUNCTION: fn_02912
ASB7_SKILL_VALUE(SK_SU_BUNCHOFSHRIMP, GetVAL1, 0x2719)
ASB7_SKILL_VALUE(SK_SU_FRESHSHRIMP, GetVAL1, 0x2719)  // 0x4658cf
// OFFSET: 0x00465171
// FUNCTION: fn_02920
ASB7_SKILL_VALUE(SK_SU_SHRIMPARTY, GetVAL1, 0x2719)
ASB7_SKILL_VALUE(SK_SU_TUNABELLY, GetVAL1, 0x2719)  // 0x465565
// OFFSET: 0x00469F73
// FUNCTION: fn_03076
ASB7_SKILL_VALUE(SK_SP_CURSEEXPLOSION, GetVAL1, 0x2719)
// OFFSET: 0x00469DFF
// FUNCTION: fn_03073
ASB7_SKILL_VALUE(SK_SP_CURSEEXPLOSION, GetVAL2, 0x271a)
int SK_SP_KAUTE::GetVAL2(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02893
// OFFSET: 0x00469FF0
// FUNCTION: fn_03077
// OFFSET: 0x0046A0E8
// FUNCTION: fn_03079
// OFFSET: 0x0046A3D0
// FUNCTION: fn_03085
ASB7_SKILL_VALUE(SK_SP_SHA, GetVAL2, 0x271a)  // 0x469ff0
ASB7_SKILL_VALUE(SK_SP_SHA, GetVAL3, 0x272c)  // 0x46a3d0
ASB7_SKILL_VALUE(SK_SP_SWHOO, GetVAL2, 0x271a)  // 0x46a0e8
int SK_SP_SOULCURSE::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02895
int SK_SP_SOULCURSE::GetVAL3(int in_SKLevel) const { return this->GetData(0x272c, in_SKLevel); }
// OFFSET: 0x00469E7B
// FUNCTION: fn_03074
// OFFSET: 0x00469EF7
// FUNCTION: fn_03075
// OFFSET: 0x0046A06C
// FUNCTION: fn_03078
// OFFSET: 0x0046A164
// FUNCTION: fn_03080
// OFFSET: 0x0046A1E0
// FUNCTION: fn_03081
// OFFSET: 0x0046A25C
// FUNCTION: fn_03082
// OFFSET: 0x0046A2D8
// FUNCTION: fn_03083
// OFFSET: 0x0046B765
// FUNCTION: fn_03121
// OFFSET: 0x0046B8D9
// FUNCTION: fn_03124
// OFFSET: 0x0046B955
// FUNCTION: fn_03125
ASB7_SKILL_VALUE(SK_SP_SOULDIVISION, GetVAL2, 0x271a)  // 0x46a1e0
ASB7_SKILL_VALUE(SK_SP_SOULDIVISION, GetVAL3, 0x272c)  // 0x469ef7
ASB7_SKILL_VALUE(SK_SP_SOULEXPLOSION, GetVAL2, 0x271a)  // 0x46a164
ASB7_SKILL_VALUE(SK_SP_SOULREAPER, GetVAL2, 0x271a)  // 0x46a25c
ASB7_SKILL_VALUE(SK_SP_SOULREAPER, GetVAL3, 0x272c)  // 0x469e7b
// OFFSET: 0x0046A354
// FUNCTION: fn_03084
ASB7_SKILL_VALUE(SK_SP_SOULREVOLVE, GetVAL1, 0x2719)
ASB7_SKILL_VALUE(SK_SP_SOULUNITY, GetVAL2, 0x271a)  // 0x46a06c
ASB7_SKILL_VALUE(SK_SP_SOULUNITY, GetVAL3, 0x272c)  // 0x46a2d8
ASB7_SKILL_VALUE(SK_SJ_FULLMOONKICK, GetVAL1, 0x2719)  // 0x46b8d9
ASB7_SKILL_VALUE(SK_SJ_FULLMOONKICK, GetVAL2, 0x271a)  // 0x46b765
ASB7_SKILL_VALUE(SK_SJ_NEWMOONKICK, GetVAL1, 0x2719)  // 0x46b955
// OFFSET: 0x0046B575
// FUNCTION: fn_03117
ASB7_SKILL_VALUE(SK_SJ_FLASHKICK, GetVAL1, 0x2719)
// OFFSET: 0x0046B4F9
// FUNCTION: fn_03116
ASB7_SKILL_VALUE(SK_SJ_FALLINGSTAR, GetVAL1, 0x2719)
// OFFSET: 0x0046B7E1
// FUNCTION: fn_03122
ASB7_SKILL_VALUE(SK_SJ_FALLINGSTAR, GetVAL2, 0x271a)
// OFFSET: 0x0046B9D1
// FUNCTION: fn_03126
ASB7_SKILL_VALUE(SK_SJ_PROMINENCEKICK, GetVAL1, 0x2719)
// OFFSET: 0x0046B195
// FUNCTION: fn_03109
ASB7_SKILL_VALUE(SK_SJ_PROMINENCEKICK, GetVAL2, 0x271a)
// OFFSET: 0x0046BA4D
// FUNCTION: fn_03127
ASB7_SKILL_VALUE(SK_SJ_SOLARBURST, GetVAL1, 0x2719)
// OFFSET: 0x0046BAC9
// FUNCTION: fn_03128
ASB7_SKILL_VALUE(SK_SJ_STAREMPEROR, GetVAL1, 0x2719)
// OFFSET: 0x0046BE2D
// FUNCTION: fn_03135
ASB7_SKILL_VALUE(SK_SJ_STAREMPEROR, GetVAL2, 0x271a)
// OFFSET: 0x0046BEA9
// FUNCTION: fn_03136
ASB7_SKILL_VALUE(SK_SJ_STAREMPEROR, GetVAL3, 0x272c)
// OFFSET: 0x0046BB45
// FUNCTION: fn_03129
ASB7_SKILL_VALUE(SK_SJ_STAREMPEROR, GetVAL4, 0x272d)
// OFFSET: 0x0046BBC1
// FUNCTION: fn_03130
ASB7_SKILL_VALUE(SK_SJ_NOVAEXPLOSING, GetVAL1, 0x2719)
// OFFSET: 0x0046BD35
// FUNCTION: fn_03133
ASB7_SKILL_VALUE(SK_SJ_NOVAEXPLOSING, GetVAL2, 0x271a)
// OFFSET: 0x0046BCB9
// FUNCTION: fn_03132
ASB7_SKILL_VALUE(SK_SJ_GRAVITYCONTROL, GetVAL1, 0x2719)
// OFFSET: 0x0046BC3D
// FUNCTION: fn_03131
ASB7_SKILL_VALUE(SK_SJ_BOOKOFDIMENSION, GetVAL1, 0x2719)
// OFFSET: 0x0046B85D
// FUNCTION: fn_03123
ASB7_SKILL_VALUE(SK_SJ_BOOKOFCREATINGSTAR, GetVAL1, 0x2719)
// OFFSET: 0x0046BDB1
// FUNCTION: fn_03134
ASB7_SKILL_VALUE(SK_SJ_BOOKOFCREATINGSTAR, GetVAL2, 0x271a)
ASB7_SKILL_VALUE(SK_WE_CHEERUP, GetVAL1, 0x2719)
ASB7_SKILL_VALUE(SK_WE_CHEERUP, GetVAL2, 0x271a)
int SK_AB_VITUPERATUM::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02893
// OFFSET: 0x00467215
// FUNCTION: fn_02979
// OFFSET: 0x00467E31
// FUNCTION: fn_03004
// OFFSET: 0x00468211
// FUNCTION: fn_03012
// OFFSET: 0x0046D109
// FUNCTION: fn_03179
// OFFSET: 0x0046D28B
// FUNCTION: fn_03183
ASB7_SKILL_VALUE(SK_RL_P_ALTER, GetVAL2, 0x271a)  // 0x468211
ASB7_SKILL_VALUE(SK_RL_P_ALTER, GetVAL3, 0x272c)  // 0x467e31
ASB7_SKILL_VALUE(SK_RL_FALLEN_ANGEL, GetVAL2, 0x271a)  // 0x467215
// OFFSET: 0x00467199
// FUNCTION: fn_02978
ASB7_SKILL_VALUE(SK_RL_HAMMER_OF_GOD, GetVAL1, 0x2719)
ASB7_SKILL_VALUE(SK_RL_HAMMER_OF_GOD, GetVAL4, 0x272d)  // 0x4670a1
ASB7_SKILL_VALUE(SK_NPC_ALL_STAT_DOWN, GetVAL1, 0x2719)  // 0x46d109
ASB7_SKILL_VALUE(SK_NPC_ALL_STAT_DOWN, GetVAL2, 0x271a)  // 0x46d28b
int SK_NPC_BLEEDING2::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02894
int SK_NPC_BLEEDING2::GetVAL2(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02893
// OFFSET: 0x0046D307
// FUNCTION: fn_03184
// OFFSET: 0x0046D765
// FUNCTION: fn_03193
ASB7_SKILL_VALUE(SK_NPC_CLOUD_KILL, GetVAL2, 0x271a)  // 0x46d765
ASB7_SKILL_VALUE(SK_NPC_DAMAGE_HEAL, GetVAL1, 0x2719)  // 0x46d307
// OFFSET: 0x0046D8EA
// FUNCTION: fn_03197
ASB7_SKILL_VALUE(SK_NPC_ELECTRICWALK, GetVAL3, 0x272c)
int SK_NPC_EVILLAND2::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02894
int SK_NPC_EVILLAND2::GetVAL2(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02895
int SK_NPC_EVILLAND2::GetVAL3(int in_SKLevel) const { return this->GetData(0x272c, in_SKLevel); }
// FOLDED: fn_03072
int SK_NPC_EVILLAND2::GetVAL4(int in_SKLevel) const { return this->GetData(0x272d, in_SKLevel); }
// OFFSET: 0x0046CF7F
// FUNCTION: fn_03175
int SK_NPC_EVILLAND2::GetVAL5(int in_SKLevel) const { return this->GetData(0x272e, in_SKLevel); }
// OFFSET: 0x0046E0F5
// FUNCTION: fn_03214
int SK_NPC_EVILLAND2::GetVAL6(int in_SKLevel) const { return this->GetData(0x272f, in_SKLevel); }
// FOLDED: fn_02893
// OFFSET: 0x0046D08D
// FUNCTION: fn_03178
// OFFSET: 0x0046D383
// FUNCTION: fn_03185
// OFFSET: 0x0046D6E9
// FUNCTION: fn_03192
// OFFSET: 0x0046D7E1
// FUNCTION: fn_03194
// OFFSET: 0x0046D966
// FUNCTION: fn_03198
ASB7_SKILL_VALUE(SK_NPC_GRADUAL_GRAVITY, GetVAL1, 0x2719)  // 0x46d08d
ASB7_SKILL_VALUE(SK_NPC_GRADUAL_GRAVITY, GetVAL2, 0x271a)  // 0x46d383
ASB7_SKILL_VALUE(SK_NPC_HALLUCINATIONWALK, GetVAL1, 0x2719)  // 0x46d966
ASB7_SKILL_VALUE(SK_NPC_HALLUCINATIONWALK, GetVAL2, 0x271a)  // 0x46d6e9
ASB7_SKILL_VALUE(SK_NPC_HALLUCINATIONWALK, GetVAL3, 0x272c)  // 0x46d7e1
int SK_NPC_HELLJUDGEMENT2::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02894
int SK_NPC_HELLJUDGEMENT2::GetVAL2(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02895
int SK_NPC_HELLJUDGEMENT2::GetVAL3(int in_SKLevel) const { return this->GetData(0x272c, in_SKLevel); }
// FOLDED: fn_02893
// OFFSET: 0x0046C9AF
// FUNCTION: fn_03163
// OFFSET: 0x0046CA2B
// FUNCTION: fn_03164
// OFFSET: 0x0046CAA7
// FUNCTION: fn_03165
// OFFSET: 0x0046CB23
// FUNCTION: fn_03166
// OFFSET: 0x0046D3FF
// FUNCTION: fn_03186
ASB7_SKILL_VALUE(SK_NPC_IGNITIONBREAK, GetVAL1, 0x2719)
ASB7_SKILL_VALUE(SK_NPC_IGNITIONBREAK, GetVAL2, 0x271a)
ASB7_SKILL_VALUE(SK_NPC_IGNITIONBREAK, GetVAL3, 0x272c)
ASB7_SKILL_VALUE(SK_NPC_IMMUNE_PROPERTY, GetVAL1, 0x2719)  // 0x46d3ff
ASB7_SKILL_VALUE(SK_NPC_POISON_BUSTER, GetVAL1, 0x2719)  // 0x46cb23
int SK_NPC_WIDEBLEEDING2::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02894
int SK_NPC_WIDEBLEEDING2::GetVAL2(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02895
int SK_NPC_WIDEBLEEDING2::GetVAL3(int in_SKLevel) const { return this->GetData(0x272c, in_SKLevel); }
// FOLDED: fn_02893
int SK_NPC_WIDECONFUSE2::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02894
int SK_NPC_WIDECONFUSE2::GetVAL2(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02895
int SK_NPC_WIDECONFUSE2::GetVAL3(int in_SKLevel) const { return this->GetData(0x272c, in_SKLevel); }
// FOLDED: fn_02893
// OFFSET: 0x0046D66D
// FUNCTION: fn_03191
ASB7_SKILL_VALUE(SK_NPC_WIDECRITICALWOUND, GetVAL1, 0x2719)
// OFFSET: 0x0046D47B
// FUNCTION: fn_03187
ASB7_SKILL_VALUE(SK_NPC_WIDECRITICALWOUND, GetVAL2, 0x271a)
// OFFSET: 0x0046DF05
// FUNCTION: fn_03210
ASB7_SKILL_VALUE(SK_NPC_WIDECRITICALWOUND, GetVAL3, 0x272c)
int SK_NPC_WIDECURSE2::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02894
int SK_NPC_WIDECURSE2::GetVAL2(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02895
int SK_NPC_WIDECURSE2::GetVAL3(int in_SKLevel) const { return this->GetData(0x272c, in_SKLevel); }
// FOLDED: fn_02893
int SK_NPC_WIDEFREEZE2::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02894
int SK_NPC_WIDEFREEZE2::GetVAL2(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02895
int SK_NPC_WIDEFREEZE2::GetVAL3(int in_SKLevel) const { return this->GetData(0x272c, in_SKLevel); }
// FOLDED: fn_02893
// OFFSET: 0x0046CC1B
// FUNCTION: fn_03168
ASB7_SKILL_VALUE(SK_NPC_WIDELEASH, GetVAL1, 0x2719)  // 0x46cc1b
int SK_NPC_WIDESILENCE2::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02894
int SK_NPC_WIDESILENCE2::GetVAL2(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02895
int SK_NPC_WIDESILENCE2::GetVAL3(int in_SKLevel) const { return this->GetData(0x272c, in_SKLevel); }
// FOLDED: fn_02893
int SK_NPC_WIDESLEEP2::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02894
int SK_NPC_WIDESLEEP2::GetVAL2(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02895
int SK_NPC_WIDESLEEP2::GetVAL3(int in_SKLevel) const { return this->GetData(0x272c, in_SKLevel); }
// FOLDED: fn_02893
int SK_NPC_WIDESTONE2::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02894
int SK_NPC_WIDESTONE2::GetVAL2(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02895
int SK_NPC_WIDESTONE2::GetVAL3(int in_SKLevel) const { return this->GetData(0x272c, in_SKLevel); }
// FOLDED: fn_02893
int SK_NPC_WIDESTUN2::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02894
int SK_NPC_WIDESTUN2::GetVAL2(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02895
int SK_NPC_WIDESTUN2::GetVAL3(int in_SKLevel) const { return this->GetData(0x272c, in_SKLevel); }
// FOLDED: fn_02893
int SK_SP_SOULFAIRY::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02895
int SK_SP_SOULFAIRY::GetVAL3(int in_SKLevel) const { return this->GetData(0x272c, in_SKLevel); }
// FOLDED: fn_03072
int SK_SP_SOULFAIRY::GetVAL4(int in_SKLevel) const { return this->GetData(0x272d, in_SKLevel); }
// FOLDED: fn_02893
int SK_SP_SOULFALCON::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02895
int SK_SP_SOULFALCON::GetVAL3(int in_SKLevel) const { return this->GetData(0x272c, in_SKLevel); }
// FOLDED: fn_03072
int SK_SP_SOULFALCON::GetVAL4(int in_SKLevel) const { return this->GetData(0x272d, in_SKLevel); }
// FOLDED: fn_02893
int SK_SP_SOULGOLEM::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02895
int SK_SP_SOULGOLEM::GetVAL3(int in_SKLevel) const { return this->GetData(0x272c, in_SKLevel); }
// FOLDED: fn_03072
int SK_SP_SOULGOLEM::GetVAL4(int in_SKLevel) const { return this->GetData(0x272d, in_SKLevel); }
// FOLDED: fn_02893
int SK_SP_SOULSHADOW::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02895
int SK_SP_SOULSHADOW::GetVAL3(int in_SKLevel) const { return this->GetData(0x272c, in_SKLevel); }
// FOLDED: fn_03072
int SK_SP_SOULSHADOW::GetVAL4(int in_SKLevel) const { return this->GetData(0x272d, in_SKLevel); }
// OFFSET: 0x0046A7B0
// FUNCTION: fn_03093
// OFFSET: 0x0046B211
// FUNCTION: fn_03110
// OFFSET: 0x0046B28D
// FUNCTION: fn_03111
// OFFSET: 0x0046B309
// FUNCTION: fn_03112
// OFFSET: 0x0046B385
// FUNCTION: fn_03113
// OFFSET: 0x0046B401
// FUNCTION: fn_03114
// OFFSET: 0x0046B47D
// FUNCTION: fn_03115
// OFFSET: 0x0046B5F1
// FUNCTION: fn_03118
// OFFSET: 0x0046B66D
// FUNCTION: fn_03119
// OFFSET: 0x0046B6E9
// FUNCTION: fn_03120
// OFFSET: 0x0046BF25
// FUNCTION: fn_03137
ASB7_SKILL_VALUE(SK_SP_SOULCOLLECT, GetVAL1, 0x2719)  // 0x46a7b0
ASB7_SKILL_VALUE(SK_SJ_LIGHTOFMOON, GetVAL1, 0x2719)  // 0x46b5f1
ASB7_SKILL_VALUE(SK_SJ_LIGHTOFMOON, GetVAL2, 0x271a)  // 0x46b385
ASB7_SKILL_VALUE(SK_SJ_LIGHTOFSTAR, GetVAL1, 0x2719)  // 0x46b66d
ASB7_SKILL_VALUE(SK_SJ_LIGHTOFSTAR, GetVAL2, 0x271a)  // 0x46b309
ASB7_SKILL_VALUE(SK_SJ_LIGHTOFSUN, GetVAL1, 0x2719)  // 0x46b6e9
ASB7_SKILL_VALUE(SK_SJ_LIGHTOFSUN, GetVAL2, 0x271a)  // 0x46b401
ASB7_SKILL_VALUE(SK_SJ_LUNARSTANCE, GetVAL1, 0x2719)  // 0x46b47d
ASB7_SKILL_VALUE(SK_SJ_STARSTANCE, GetVAL1, 0x2719)  // 0x46bf25
ASB7_SKILL_VALUE(SK_SJ_SUNSTANCE, GetVAL1, 0x2719)  // 0x46b28d
ASB7_SKILL_VALUE(SK_SJ_UNIVERSESTANCE, GetVAL1, 0x2719)  // 0x46b211
// OFFSET: 0x0046C933
// FUNCTION: fn_03162
ASB7_SKILL_VALUE(SK_NPC_XXXWALK, GetVAL1, 0x2719)
// OFFSET: 0x0046D011
// FUNCTION: fn_03177
ASB7_SKILL_VALUE(SK_NPC_XXXWALK, GetVAL2, 0x271a)

// OFFSET: 0x0046D185
// FUNCTION: fn_03180
int SK_NPC_CLOUD_KILL::GetPoisonTime(int in_SKLevel) const
{
	return in_SKLevel * 4000;
}

// OFFSET: 0x0046DA5E
// FUNCTION: fn_03200
int SK_NPC_IGNITIONBREAK::GetATKPercentAt(int in_xDistance, int in_yDistance, int in_SKLevel) const
{
	if (in_xDistance <= 1 && in_yDistance <= 1)
		return GetVAL1(in_SKLevel);
	if (in_xDistance <= 3 && in_yDistance <= 3)
		return GetVAL2(in_SKLevel);
	if (in_xDistance <= 5 && in_yDistance <= 5)
		return GetVAL3(in_SKLevel);
	return 0;
}
int SK_AB_ADORAMUS::GetVAL4(int in_SKLevel) const { return this->GetData(0x272d, in_SKLevel); }
// OFFSET: 0x00465271
// FUNCTION: fn_02923
// OFFSET: 0x004652ED
// FUNCTION: fn_02924
// OFFSET: 0x00465369
// FUNCTION: fn_02925
// OFFSET: 0x004653E5
// FUNCTION: fn_02926
ASB7_SKILL_VALUE(SK_SU_MEOWMEOW, GetVAL1, 0x2719)  // 0x4652ed
ASB7_SKILL_VALUE(SK_SU_MEOWMEOW, GetVAL2, 0x271a)  // 0x4653e5
ASB7_SKILL_VALUE(SK_SU_CHATTERING, GetVAL1, 0x2719)  // 0x465271
ASB7_SKILL_VALUE(SK_SU_CHATTERING, GetVAL2, 0x271a)  // 0x465369

// the Doram skills' constants; names ours
// OFFSET: 0x004651ED
// FUNCTION: fn_02921
int SK_SU_STOOP::GetLifeTime(int in_SKLevel) const { return 6000; }  // 0x4651ed
// OFFSET: 0x0046584D
// FUNCTION: fn_02935
int SK_SU_STOOP::GetPercent(int in_SKLevel) const { return 90; }  // 0x46584d
// OFFSET: 0x00465B4D
// FUNCTION: fn_02945
int SK_SU_SHRIMPARTY::GetPercent(int in_SKLevel) const { return 150; }  // 0x465b4d
// FOLDED: fn_02904
int SK_SU_GROOMING::GetPercent(int in_SKLevel) const { return 100; }
// FOLDED: fn_02947
int SK_SU_HISS::GetNoticeTime(int in_SKLevel) const { return 3000; }
// FOLDED: fn_02904
int SK_SU_HISS::GetPercent(int in_SKLevel) const { return 100; }
// FOLDED: fn_02941
int SK_SU_BUNCHOFSHRIMP::GetHealLevel(int in_SKLevel) const { return 5; }
// FOLDED: fn_02904
int SK_SU_BUNCHOFSHRIMP::GetHealPercent(int in_SKLevel) const { return 100; }
// FOLDED: fn_02939
int SK_SU_CN_POWDERING::GetSpeedPercent(int in_SKLevel) const { return 50; }
// OFFSET: 0x00464B85
// FUNCTION: fn_02904
int SK_SU_CN_POWDERING::GetPercent(int in_SKLevel) const { return 100; }
// OFFSET: 0x0046555D
// FUNCTION: fn_02928
int SK_SU_CN_METEOR::GetCurseTime(int in_SKLevel) const { return 300; }
// FOLDED: fn_02939
int SK_SU_PICKYPECK::GetHPPercent(int in_SKLevel) const { return 50; }
// FOLDED: fn_00123
bool SK_SU_PICKYPECK::IsRepeatSkill(int in_SKLevel) const { return true; }
// FOLDED: fn_00123
bool SK_SU_SCAROFTAROU::IsRepeatSkill(int in_SKLevel) const { return true; }
// FOLDED: fn_00123
bool SK_SU_SV_STEMSPEAR::IsRepeatSkill(int in_SKLevel) const { return true; }
// FOLDED: fn_02946
int SK_SU_LUNATICCARROTBEAT::GetStunTime(int in_SKLevel) const { return 200; }
// FOLDED: fn_02942
int SK_SU_SV_ROOTTWIST::GetMaxTargetCount(int in_SKLevel) const { return 3; }

// 0x465461: a cell in the square of VAL1 cells
// OFFSET: 0x00465461
// FUNCTION: fn_02927
SK_SU_CN_METEOR::SCell SK_SU_CN_METEOR::GetRandomCell(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* s_table = (STRUCT_SK_INTVALUE*)this->GetInfo(0x2719);
	const unsigned short x = GetServerRandom(0, 20000) % (s_table)->value.GetValue(in_SKLevel - 1) - (s_table)->value.GetValue(in_SKLevel - 1) / 2;
	const unsigned short y = GetServerRandom(0, 20000) % (s_table)->value.GetValue(in_SKLevel - 1) - (s_table)->value.GetValue(in_SKLevel - 1) / 2;
	SCell cell;
	cell.x = x;
	cell.y = y;
	return cell;
}

// 0x464b0c: Spirit of Life makes the animal skills stronger, by the HP that is left
// OFFSET: 0x00464B0C
// FUNCTION: fn_02902
float SK_SU_SPIRITOFLIFE::GetATKRate(CPC* in_cpPC)
{
	if (0 >= in_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_SPIRITOFLIFE, 0))
		return 1.0f;
	const int percent = in_cpPC->m_HPAmount * 100 / in_cpPC->GetMaxHP();
	if (percent < 10)
		return 1.0f;
	if (percent <= 50)
		return 1.3f;
	if (percent <= 80)
		return 1.6f;
	if (percent < 100)
		return 1.9f;
	return 2.2f;
}
// OFFSET: 0x00464B7C
// FUNCTION: fn_02903
float SKill_Animal_Series::GetATKRate(CPC* in_cpPC) { return SK_SU_SPIRITOFLIFE::GetATKRate(in_cpPC); }  // 0x464b7c
// OFFSET: 0x0046C417
// FUNCTION: fn_03150
ASB7_SKILL_VALUE(SK_ALL_ASSISTANT_VENDING, GetVAL1, 0x2719)  // 0x46c58b
ASB7_SKILL_VALUE(SK_ALL_ASSISTANT_BUYING, GetVAL1, 0x2719)  // 0x46c417
