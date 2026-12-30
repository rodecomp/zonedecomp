// The functions of ASB6's own skill types (Skills/SkillTypeInfoAsb6.h), included by SkillTypeInfo3rd1_Mechanic.cpp. Read
// from ASB6 (addresses at the functions).

void SendPacket_ZC_ACK_TOUSESKILL_FAIL_SPIRITS(CPC* const in_cpPlayer, int in_SKID, int in_Count);
void SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS(CPC* const, int SKID, int Class);


// 0x5ea64f, SK_WM_GLOOMYDAY's: as CAsb6OperateSkill, but par4 goes on to the character
#define ASB6_OPERATE_ONMSG(CLASS) \
int CLASS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, \
	MSGpar::CVar par4) \
{ \
	switch (MsgID) \
	{ \
	case SM_USE_SKILL: \
	{ \
		MSG_TYPE_SKILLDATA data; \
		data.SKID = receiver; \
		data.skLevel = skLevel; \
		data.spCost = par3; \
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, receiver, targetID, (int)&data, par4); \
		break; \
	} \
	default: \
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar()); \
		break; \
	} \
	return 0; \
}

// OFFSET: 0x0066AB0B
// FUNCTION: fn_15361
ASB6_OPERATE_ONMSG(SK_RA_UNLIMIT)
ASB6_OPERATE_ONMSG(SK_SC_ESCAPE)

// 0x5e7d1e (0x52cd74 with par4): a third job attack on a character. ASB6 has the function once per class (the linker folds them).
#define ASB6_ATTACK_ONMSG(CLASS, PAR4) \
int CLASS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, \
	MSGpar::CVar par4) \
{ \
	switch (MsgID) \
	{ \
	case SM_USE_SKILL: \
	{ \
		MSG_TYPE_SKILLDATA data; \
		data.SKID = receiver; \
		data.skLevel = skLevel; \
		data.spCost = par3; \
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, PAR4); \
		break; \
	} \
	default: \
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar()); \
		break; \
	} \
	return 0; \
}

// FOLDED: fn_08093
// FOLDED: fn_15211
ASB6_ATTACK_ONMSG(SK_GC_DARKCROW, MSGpar::CVar())
ASB6_ATTACK_ONMSG(SK_GN_ILLUSIONDOPING, par4)
ASB6_ATTACK_ONMSG(SK_SR_FLASHCOMBO, MSGpar::CVar())

// 0x5e1f49, SK_SR_RIDEINLIGHTNING's: a third job skill on the ground. ASB6 has the function once per class (the linker folds them).
#define ASB6_GROUND_ONMSG(CLASS) \
int CLASS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int spCost, int position, \
	MSGpar::CVar par4) \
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, receiver, 0, (int)&data, MSGpar::CVar()); \
		break; \
	} \
	default: \
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, spCost, position, MSGpar::CVar()); \
		break; \
	} \
	return 0; \
}

// FOLDED: fn_03159
ASB6_GROUND_ONMSG(SK_GM_WIDE_RESURRECTION)
ASB6_GROUND_ONMSG(SK_NC_MAGMA_ERUPTION)
ASB6_GROUND_ONMSG(SK_RK_DRAGONBREATH_WATER)

// 0x597ecc: the monster's own surroundings, only the level is filled. ASB6 has the function once per class (the linker folds them).
#define ASB6_SELF_ONMSG(CLASS) \
int CLASS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, \
	MSGpar::CVar par4) \
{ \
	switch (MsgID) \
	{ \
	case SM_USE_SKILL: \
	{ \
		MSG_TYPE4_FIVEDWORD data; \
		data.data5 = skLevel; \
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_2, receiver, targetID, (int)&data, MSGpar::CVar()); \
		break; \
	} \
	default: \
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, par4); \
		break; \
	} \
	return 0; \
}

// OFFSET: 0x006017AB
// FUNCTION: fn_12381
ASB6_SELF_ONMSG(SK_NPC_FIRESTORM)
ASB6_SELF_ONMSG(SK_NPC_REVERBERATION)
ASB6_SELF_ONMSG(SK_NPC_WIDESUCK)

// 0x42c66c. ASB6 has the function once per class (the linker folds them).
#define ASB6_NPC_ATTACK_ONMSG(CLASS) \
int CLASS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, \
	MSGpar::CVar par4) \
{ \
	switch (MsgID) \
	{ \
	case SM_USE_SKILL: \
	{ \
		MSG_TYPE4_FIVEDWORD data = { 0 }; \
		data.data5 = skLevel; \
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar()); \
		break; \
	} \
	default: \
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar()); \
		break; \
	} \
	return 0; \
}

// OFFSET: 0x0046E3AC
// FUNCTION: fn_03221
ASB6_NPC_ATTACK_ONMSG(SK_NPC_ARROWSTORM)
ASB6_NPC_ATTACK_ONMSG(SK_NPC_FATALMENACE)
ASB6_NPC_ATTACK_ONMSG(SK_NPC_VENOMIMPRESS)

// 0x42be81. ASB6 has the function once per class (the linker folds them).
#define ASB6_NPC_OPERATE_ONMSG(CLASS) \
int CLASS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, \
	MSGpar::CVar par4) \
{ \
	switch (MsgID) \
	{ \
	case SM_USE_SKILL: \
	{ \
		MSG_TYPE4_FIVEDWORD data = { 0 }; \
		data.data5 = skLevel; \
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERATIONSKILL_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar()); \
		break; \
	} \
	default: \
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar()); \
		break; \
	} \
	return 0; \
}

// FOLDED: fn_03220
ASB6_NPC_OPERATE_ONMSG(SK_NPC_CHEAL)
ASB6_NPC_OPERATE_ONMSG(SK_NPC_MANDRAGORA)
ASB6_NPC_OPERATE_ONMSG(SK_NPC_SR_CURSEDCIRCLE)

// 0x597428: on the ground under a target, only the level
// OFFSET: 0x00601818
// FUNCTION: fn_12382
int SK_NPC_FLAMECROSS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = 0;
		data.data2 = 0;
		data.data3 = 0;
		data.data4 = 0;
		data.data5 = 0;
		data.data6 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, par4);
		break;
	}
	return 0;
}

// FOLDED: fn_12382
int SK_NPC_ICEMINE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = 0;
		data.data2 = 0;
		data.data3 = 0;
		data.data4 = 0;
		data.data5 = 0;
		data.data6 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, par4);
		break;
	}
	return 0;
}

// 0x597fe8. ASB6 has the function once per class (the linker folds them).
#define ASB6_NPC_OPERATE22_ONMSG(CLASS) \
int CLASS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, \
	MSGpar::CVar par4) \
{ \
	switch (MsgID) \
	{ \
	case SM_USE_SKILL: \
	{ \
		MSG_TYPE5_SIXDWORD data; \
		data.data1 = 0; \
		data.data2 = 0; \
		data.data3 = 0; \
		data.data4 = 0; \
		data.data5 = 0; \
		data.data6 = skLevel; \
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE22_1, receiver, targetID, (int)&data, MSGpar::CVar()); \
		break; \
	} \
	default: \
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, par4); \
		break; \
	} \
	return 0; \
}

// OFFSET: 0x00601C05
// FUNCTION: fn_12389
ASB6_NPC_OPERATE22_ONMSG(SK_NPC_LEX_AETERNA)

// 0x42c44b: on the ground at a place. ASB6 has the function once per class (the linker folds them).
#define ASB6_PLACE_GROUND_ONMSG(CLASS) \
int CLASS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, \
	MSGpar::CVar par4) \
{ \
	AEGIS_POSINT* pos = (AEGIS_POSINT*)par3; \
	switch (MsgID) \
	{ \
	case SM_USE_SKILL: \
	{ \
		MSG_TYPE5_SIXDWORD data = { 0 }; \
		data.data1 = pos[0]; \
		data.data2 = pos[1]; \
		data.data6 = skLevel; \
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE, receiver, 0, (int)&data, MSGpar::CVar()); \
		break; \
	} \
	default: \
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar()); \
		break; \
	} \
	return 0; \
}

// FOLDED: fn_03222
ASB6_PLACE_GROUND_ONMSG(SK_NPC_DRAGONBREATH)
ASB6_PLACE_GROUND_ONMSG(SK_NPC_MAGMA_ERUPTION)
ASB6_PLACE_GROUND_ONMSG(SK_NPC_PSYCHIC_WAVE)
ASB6_PLACE_GROUND_ONMSG(SK_NPC_RAYOFGENESIS)

// 0x42c4ea
// OFFSET: 0x0046D5F0
// FUNCTION: fn_03190
int SK_NPC_PSYCHIC_WAVE::GetGNDRange(short level)
{
	static STRUCT_SK_INTVALUE* GNDRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (GNDRangeTbl)->value.GetValue(level - 1);
}

// 0x5d29e9
// OFFSET: 0x006591E9
// FUNCTION: fn_14565
int SK_ECLAGE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA data;
		data.SKID = receiver;
		data.skLevel = 1;
		data.spCost = 0;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// 0x5d2a85
// OFFSET: 0x006590C1
// FUNCTION: fn_14562
int SK_ECLAGE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch != NULL && ch->IsActor() && target != NULL && target->IsActor())
		return 1;
	result = 11;
	return 0;
}

// 0x5d2abc
// OFFSET: 0x00659184
// FUNCTION: fn_14564
int SK_ALL_RAY_OF_PROTECTION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo2::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// 0x42bdda
// FOLDED: fn_03154
void SK_GM_WIDE_RESURRECTION::Init()
{
	m_attackRange = 18;
}

// OFFSET: 0x0046C607
// FUNCTION: fn_03154
void SK_GM_FORCE_TRANSFER::Init()
{
	m_attackRange = 18;
}

// 0x42bd35
// OFFSET: 0x0046C7BB
// FUNCTION: fn_03158
int SK_GM_FORCE_TRANSFER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA data;
		data.SKID = receiver;
		data.skLevel = 1;
		data.spCost = 0;
		data.xPos = ((__int64*)par3)[0];
		data.yPos = ((__int64*)par3)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, receiver, 0, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// 0x51e32c
// OFFSET: 0x00571513
// FUNCTION: fn_07698
void SK_MER_INVINCIBLEOFF2::Init()
{
	m_attackRange = 1;
	m_SKID = SKID_MER_INVINCIBLEOFF2;
	SetType(1);
	m_pattern = 0;
	for (int i = 0; i < 10; ++i)
		m_globalPostDelay[i] = 30000;
}

// 0x51e361
// OFFSET: 0x005718E5
// FUNCTION: fn_07708
int SK_MER_INVINCIBLEOFF2::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTACKSKILL_TOCHARACTER_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case 17:
		return m_globalPostDelay[0];
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// 0x59754f
// OFFSET: 0x006003A6
// FUNCTION: fn_12309
void SK_NPC_ICEEXPLO::Init()
{
	m_SKID = SKID_NPC_ICEEXPLO;
	m_pattern = 2;
}

// 0x42c30e
// FOLDED: fn_03225
int SK_NPC_MAGMA_ERUPTION_DOTDAMAGE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID,
	int par3, MSGpar::CVar par4)
{
	return 0;
}

// 0x597199
// OFFSET: 0x00601E61
// FUNCTION: fn_12393
int SK_NPC_MILLENNIUMSHIELD::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data = { 0 };
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_2, SKID_NPC_MILLENNIUMSHIELD, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, par4);
		break;
	}
	return 0;
}

// 0x597814
// FOLDED: fn_12388
int SK_NPC_MAXPAIN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data = { 0 };
		data.data1 = 0;
		data.data2 = 0;
		data.data3 = 0;
		data.data4 = 0;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_2, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, par4);
		break;
	}
	return 0;
}

#include "SKILLATTACK_MSG.h"
// OFFSET: 0x00602813
// FUNCTION: fn_12410
bool SK_NPC_JACKFROST::OperationSplashAttackCheckup(CNPC* in_cpNPC, CCharacter* in_cpTarget, SKILLATTACK_MSG* io_cpMsg, int* out_cpPercent)
{
	if (!in_cpTarget->IsTarget(in_cpNPC, 0))
		return false;
	int clevel = 0;
	in_cpNPC->GetParameterValue(VAR_CLEVEL, clevel);
	if (in_cpTarget->GetEffective(EFST_FROSTMISTY, 0) != 0)
		*out_cpPercent = (int)((io_cpMsg->m_SKLevel * 300 + 1000) * (clevel / 100.0));
	else
		*out_cpPercent = (int)((io_cpMsg->m_SKLevel + 5) * 100 * (clevel / 150.0));
	io_cpMsg->m_Flag = 1;
	return true;
}

// OFFSET: 0x006028AB
// FUNCTION: fn_12411
void SK_NPC_JACKFROST::OperationSplashAttackComplete(int in_SKLevel, CNPC* in_cpNPC, CCharacter* in_cpTarget)
{
	static SK_NPC_JACKFROST* cpSK_NPC_JACKFROST = static_cast<SK_NPC_JACKFROST*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_JACKFROST));
	if (in_cpNPC->IsActor() == true)
	{
		const int attackMT = in_cpNPC->GetAttackMotionTime();
		in_cpNPC->SetHandicapState(BODY_FREEZING, in_cpTarget, 2000, attackMT, cpSK_NPC_JACKFROST->GetData(0x271a, in_SKLevel), 1, 0);
	}
}

// 0x597a4a
// OFFSET: 0x00601B81
// FUNCTION: fn_12388
int SK_NPC_JACKFROST::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 0;
		data.data2 = 0;
		data.data3 = 0;
		data.data4 = 0;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_2, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, par4);
		break;
	}
	return 0;
}

// 0x597bd9
// FOLDED: fn_12388
int SK_NPC_WIDEWEB::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data = { 0 };
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_2, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, par4);
		break;
	}
	return 0;
}

// 0x5976b4: the level is not sent
// OFFSET: 0x00602019
// FUNCTION: fn_12396
int SK_NPC_PULSESTRIKE2::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 0;
		data.data2 = 0;
		data.data3 = 0;
		data.data4 = 0;
		data.data5 = 0;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_2, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, par4);
		break;
	}
	return 0;
}

// 0x597d7e
// OFFSET: 0x00602321
// FUNCTION: fn_12401
int SK_NPC_STORMGUST2::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	__int64* pos = (__int64*)par3;
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data = { 0 };
		data.data1 = pos[0];
		data.data2 = pos[1];
		data.data3 = 1;
		data.data4 = timeGetTime() + 4500;
		data.data5 = targetID;
		data.data6 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, par4);
		break;
	}
	return 0;
}

// 0x5963c4, SK_NPC_GRANDDARKNESS's
// OFFSET: 0x0060136C
// FUNCTION: fn_12374
int SK_NPC_COMET::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, par4);
		break;
	}
	return 0;
}

// FOLDED: fn_12374
int SK_NPC_VENOMFOG::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, par4);
		break;
	}
	return 0;
}

// 0x5978a8
// OFFSET: 0x00600462
// FUNCTION: fn_12316
void SK_NPC_MAXPAIN_ATK::Init()
{
	m_SKID = SKID_NPC_MAXPAIN_ATK;
	this->SetType(4);
	m_pattern = 1;
}

// 0x5978c9
// OFFSET: 0x00601D2A
// FUNCTION: fn_12391
int SK_NPC_MAXPAIN_ATK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	__int64* damage = (__int64*)par3;
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data = { 0 };
		data.data1 = *damage;
		data.data2 = 0;
		data.data3 = 0;
		data.data4 = 0;
		data.data5 = 0;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_2, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, par4);
		break;
	}
	return 0;
}

// 0x59795d
// OFFSET: 0x00600314
// FUNCTION: fn_12305
void SK_NPC_HELLBURNING::Init()
{
	this->AddFlag(0x100);
	m_pattern = 2;
}

// 0x5979b7: with the time it lasts
// OFFSET: 0x00601A73
// FUNCTION: fn_12386
int SK_NPC_HELLBURNING::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data = { 0 };
		data.data3 = this->GetLifeTM();
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_2, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005FF92E
// FUNCTION: fn_12258
int SK_NPC_VENOMFOG::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

int SK_NPC_VENOMFOG::GetPoisonPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* PoisonPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (PoisonPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005FF9E0
// FUNCTION: fn_12260
int SK_NPC_COMET::GetATKPercent1(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ATKPercent1Tbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ATKPercent1Tbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005FFA5C
// FUNCTION: fn_12261
int SK_NPC_COMET::GetATKPercent2(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ATKPercent2Tbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ATKPercent2Tbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005FFAD8
// FUNCTION: fn_12262
int SK_NPC_COMET::GetATKPercent3(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ATKPercent3Tbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (ATKPercent3Tbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005FFB54
// FUNCTION: fn_12263
int SK_NPC_COMET::GetATKPercent4(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ATKPercent4Tbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10029);
	return (ATKPercent4Tbl)->value.GetValue(in_SKLevel - 1);
}

// 0x597351: the nearer the harder
// OFFSET: 0x005FF9AA
// FUNCTION: fn_12259
int SK_NPC_COMET::GetATKPercentByStep(int in_SKLevel, int in_Step) const
{
	if (in_Step == 1)
		return this->GetATKPercent1(in_SKLevel);
	else if (in_Step == 2)
		return this->GetATKPercent2(in_SKLevel);
	else if (in_Step == 3)
		return this->GetATKPercent3(in_SKLevel);
	return this->GetATKPercent4(in_SKLevel);
}

// OFFSET: 0x005FF11B
// FUNCTION: fn_12242
int SK_NPC_ICEMINE::GetATKRate(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ATKRateTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ATKRateTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005FF8B2
// FUNCTION: fn_12257
int SK_NPC_ICEMINE::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005FF09F
// FUNCTION: fn_12241
int SK_NPC_FLAMECROSS::GetATKRate(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ATKRateTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ATKRateTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005FF836
// FUNCTION: fn_12256
int SK_NPC_FLAMECROSS::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// 0x597602: a cross with arms of two cells
// OFFSET: 0x005FF5E9
// FUNCTION: fn_12252
std::vector<SKILL_CELL_POS> SK_NPC_FLAMECROSS::GetSkillCells(int in_xPos, int in_yPos , int in_Range) const
{
	std::vector<SKILL_CELL_POS> cells;
	for (int i = 1; i <= in_Range; ++i)
	{
		SKILL_CELL_POS right;
		right.xPos = (short)(i + in_xPos);
		right.yPos = (short)in_yPos;
		cells.push_back(right);
		SKILL_CELL_POS left;
		left.xPos = (short)(-i + in_xPos);
		left.yPos = (short)in_yPos;
		if (left.xPos > 0)
			cells.push_back(left);
		SKILL_CELL_POS up;
		up.xPos = (short)in_xPos;
		up.yPos = (short)(i + in_yPos);
		cells.push_back(up);
		SKILL_CELL_POS down;
		down.xPos = (short)in_xPos;
		down.yPos = (short)(-i + in_yPos);
		if (down.yPos > 0)
			cells.push_back(down);
	}
	SKILL_CELL_POS center;
	center.xPos = (short)in_xPos;
	center.yPos = (short)in_yPos;
	cells.push_back(center);
	return cells;
}

// OFFSET: 0x005FF28F
// FUNCTION: fn_12245
int SK_NPC_PULSESTRIKE2::GetIntervalTM() const
{
	static STRUCT_SK_INTVALUE* IntervalTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (IntervalTMTbl)->value.GetValue(0);
}

// OFFSET: 0x005FFC47
// FUNCTION: fn_12265
int SK_NPC_PULSESTRIKE2::GetAttackCount() const
{
	static STRUCT_SK_INTVALUE* AttackCountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (AttackCountTbl)->value.GetValue(0);
}

// OFFSET: 0x005FF213
// FUNCTION: fn_12244
int SK_NPC_MAXPAIN::GetApplyPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005FF306
// FUNCTION: fn_12246
int SK_NPC_HELLBURNING::GetLifeTM() const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(0);
}

// OFFSET: 0x005FFD3A
// FUNCTION: fn_12267
int SK_NPC_WIDEWEB::GetApplyRange() const
{
	static STRUCT_SK_INTVALUE* ApplyRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyRangeTbl)->value.GetValue(0);
}

// OFFSET: 0x005FEFAC
// FUNCTION: fn_12239
int SK_NPC_WIDESUCK::GetApplyRange() const
{
	static STRUCT_SK_INTVALUE* ApplyRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyRangeTbl)->value.GetValue(0);
}

// OFFSET: 0x005FFBD0
// FUNCTION: fn_12264
int SK_NPC_WIDESUCK::GetSuckPercent() const
{
	static STRUCT_SK_INTVALUE* SuckPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (SuckPercentTbl)->value.GetValue(0);
}

// OFFSET: 0x005FFDB1
// FUNCTION: fn_12268
int SK_NPC_WIDESUCK::GetSuckCount() const
{
	static STRUCT_SK_INTVALUE* SuckCountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (SuckCountTbl)->value.GetValue(0);
}

// OFFSET: 0x005FF4F1
// FUNCTION: fn_12250
int SK_NPC_STORMGUST2::GetApplyRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005FF37D
// FUNCTION: fn_12247
int SK_NPC_STORMGUST2::GetFreezingPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* FreezingPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (FreezingPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005FF3F9
// FUNCTION: fn_12248
int SK_NPC_FIRESTORM::GetApplyRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005FF56D
// FUNCTION: fn_12251
int SK_NPC_FIRESTORM::GetAttackCount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* AttackCountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (AttackCountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005FF475
// FUNCTION: fn_12249
int SK_NPC_LEX_AETERNA::GetApplyRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046DB25
// FUNCTION: fn_03202
int SK_NPC_ARROWSTORM::GetApplyRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046CC97
// FUNCTION: fn_03169
int SK_NPC_ARROWSTORM::GetAttackCount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* AttackCountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (AttackCountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046DBA1
// FUNCTION: fn_03203
int SK_NPC_CHEAL::GetApplyRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046DE89
// FUNCTION: fn_03209
int SK_NPC_SR_CURSEDCIRCLE::GetApplyRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046D86E
// FUNCTION: fn_03196
int SK_NPC_SR_CURSEDCIRCLE::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046E079
// FUNCTION: fn_03213
int SK_NPC_SR_CURSEDCIRCLE::GetStonePercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* StonePercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (StonePercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046DC1D
// FUNCTION: fn_03204
int SK_NPC_DRAGONBREATH::GetApplyRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046D20F
// FUNCTION: fn_03182
int SK_NPC_DRAGONBREATH::GetStatePercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* StatePercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (StatePercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046DAA9
// FUNCTION: fn_03201
int SK_NPC_DRAGONBREATH::GetATKProperty(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ATKPropertyTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (ATKPropertyTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046DC99
// FUNCTION: fn_03205
int SK_NPC_FATALMENACE::GetApplyRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046E201
// FUNCTION: fn_03217
int SK_NPC_FATALMENACE::GetWarpPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* WarpPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (WarpPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046E109
// FUNCTION: fn_03215
int SK_NPC_MAGMA_ERUPTION::GetStunPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* StunPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (StunPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046DD15
// FUNCTION: fn_03206
int SK_NPC_MAGMA_ERUPTION::GetApplyRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ApplyRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046CD13
// FUNCTION: fn_03170
int SK_NPC_MAGMA_ERUPTION::GetAttackCount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* AttackCountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (AttackCountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046D4F7
// FUNCTION: fn_03188
int SK_NPC_MAGMA_ERUPTION::GetDotDamage(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DotDamageTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10029);
	return (DotDamageTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046E185
// FUNCTION: fn_03216
int SK_NPC_MANDRAGORA::GetSuccessPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* SuccessPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (SuccessPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046DD91
// FUNCTION: fn_03207
int SK_NPC_MANDRAGORA::GetApplyRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ApplyRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046DFFD
// FUNCTION: fn_03212
int SK_NPC_MANDRAGORA::GetEFSTVal3(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTVal3Tbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (EFSTVal3Tbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046DF81
// FUNCTION: fn_03211
int SK_NPC_MANDRAGORA::GetEFSTVal2(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTVal2Tbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10029);
	return (EFSTVal2Tbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03195
int SK_NPC_MANDRAGORA::GetLifeTM(int in_SKLevel) const
{
	return (in_SKLevel + 1) * 5000;
}

// OFFSET: 0x0046CD8F
// FUNCTION: fn_03171
int SK_NPC_PSYCHIC_WAVE::GetAttackCount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* AttackCountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (AttackCountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046DE0D
// FUNCTION: fn_03208
int SK_NPC_RAYOFGENESIS::GetApplyRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046CF95
// FUNCTION: fn_03176
int SK_NPC_RAYOFGENESIS::GetStatePercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* StatePercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (StatePercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046CE0B
// FUNCTION: fn_03172
int SK_NPC_RAYOFGENESIS::GetAttackCount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* AttackCountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (AttackCountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046D9E2
// FUNCTION: fn_03199
int SK_NPC_VENOMIMPRESS::GetReducePercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReducePercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ReducePercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046D193
// FUNCTION: fn_03181
int SK_NPC_VENOMIMPRESS::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046CB9F
// FUNCTION: fn_03167
int SK_NPC_VENOMIMPRESS::GetApplyRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (ApplyRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006663EE
// FUNCTION: fn_15219
int SK_GC_DARKCROW::GetApplyPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00669C99
// FUNCTION: fn_15331
int SK_RA_UNLIMIT::GetApplyPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066D604
// FUNCTION: fn_15443
int SK_GN_ILLUSIONDOPING::GetSuccessPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* SuccessPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (SuccessPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066D7F4
// FUNCTION: fn_15447
int SK_GN_ILLUSIONDOPING::GetSplashRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* SplashRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (SplashRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066AC8C
// FUNCTION: fn_15365
int SK_RK_DRAGONBREATH_WATER::GetSplashRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* SplashRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (SplashRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00666DCD
// FUNCTION: fn_15245
int SK_NC_MAGMA_ERUPTION::GetInstallATKPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* InstallATKPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (InstallATKPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066773F
// FUNCTION: fn_15264
int SK_NC_MAGMA_ERUPTION::GetDamageValue(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DamageValueTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (DamageValueTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006673A5
// FUNCTION: fn_15257
int SK_NC_MAGMA_ERUPTION::GetSuccessPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* SuccessPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (SuccessPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00676BA4
// FUNCTION: fn_15755
int SK_WM_FRIGG_SONG::GetApplyRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006767C4
// FUNCTION: fn_15747
int SK_WM_FRIGG_SONG::GetPlusMaxHPPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* PlusMaxHPPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (PlusMaxHPPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00676748
// FUNCTION: fn_15746
int SK_WM_FRIGG_SONG::GetRecoveryHPValue(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* RecoveryHPValueTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (RecoveryHPValueTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00672C52
// FUNCTION: fn_15623
int SK_SO_ELEMENTAL_SHIELD::GetDefenceCount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DefenceCountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (DefenceCountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00673909
// FUNCTION: fn_15649
int SK_SO_ELEMENTAL_SHIELD::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

int SK_SO_ELEMENTAL_SHIELD::GetShieldHP(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ShieldHPTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (ShieldHPTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00674D9C
// FUNCTION: fn_15694
int SK_SR_FLASHCOMBO::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006757C8
// FUNCTION: fn_15715
int SK_SR_FLASHCOMBO::GetNeedSpiritCount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* NeedSpiritCountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (NeedSpiritCountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00674A38
// FUNCTION: fn_15687
int SK_SR_FLASHCOMBO::GetPlusATK(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* PlusATKTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (PlusATKTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067064F
// FUNCTION: fn_15549
int SK_SC_ESCAPE::GetMoveDistance(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* MoveDistanceTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (MoveDistanceTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00665738
// FUNCTION: fn_15190
int SK_AB_OFFERTORIUM::GetPlusHealPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* PlusHealPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (PlusHealPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00665070
// FUNCTION: fn_15176
int SK_AB_OFFERTORIUM::GetPlusSPCostPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* PlusSPCostPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (PlusSPCostPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00665358
// FUNCTION: fn_15182
int SK_AB_OFFERTORIUM::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066BF65
// FUNCTION: fn_15402
int SK_WL_TELEKINESIS_INTENSE::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066C28D
// FUNCTION: fn_15410
int SK_WL_TELEKINESIS_INTENSE::GetPlusMATKPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* PlusMATKPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (PlusMATKPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066B97E
// FUNCTION: fn_15389
int SK_WL_TELEKINESIS_INTENSE::GetReduceCastingPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceCastingPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (ReduceCastingPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066B902
// FUNCTION: fn_15388
int SK_WL_TELEKINESIS_INTENSE::GetReduceSPCostPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceSPCostPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10029);
	return (ReduceSPCostPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066F5FD
// FUNCTION: fn_15512
int SK_LG_KINGS_GRACE::GetRecoveryHPPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* RecoveryHPPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (RecoveryHPPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00658F53
// FUNCTION: fn_14558
int SK_ALL_FULL_THROTTLE::GetRecoverySPPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* RecoverySPPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (RecoverySPPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00658ED7
// FUNCTION: fn_14557
int SK_ALL_FULL_THROTTLE::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00468AF7
// FUNCTION: fn_03030
int SK_RL_RICHS_COIN::GetNeedZeny(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* NeedZenyTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (NeedZenyTbl)->value.GetValue(in_SKLevel - 1);
}

int SK_RL_MASS_SPIRAL::GetNeedCoinCount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* NeedCoinCountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (NeedCoinCountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00468793
// FUNCTION: fn_03023
int SK_RL_MASS_SPIRAL::GetBleedingPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* BleedingPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (BleedingPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046880F
// FUNCTION: fn_03024
int SK_RL_BANISHING_BUSTER::GetNeedCoinCount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* NeedCoinCountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (NeedCoinCountTbl)->value.GetValue(in_SKLevel - 1);
}

int SK_RL_BANISHING_BUSTER::GetSplashRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* SplashRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (SplashRangeTbl)->value.GetValue(in_SKLevel - 1);
}

int SK_RL_BANISHING_BUSTER::GetResetEFSTCount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ResetEFSTCountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (ResetEFSTCountTbl)->value.GetValue(in_SKLevel - 1);
}

int SK_RL_B_TRAP::GetNeedCoinCount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* NeedCoinCountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (NeedCoinCountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x004684AB
// FUNCTION: fn_03017
int SK_RL_B_TRAP::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00467ACD
// FUNCTION: fn_02997
int SK_RL_B_TRAP::GetSplashRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* SplashRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (SplashRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00467C41
// FUNCTION: fn_03000
int SK_RL_FLICKER::GetApplyRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00467DB5
// FUNCTION: fn_03003
int SK_RL_S_STORM::GetNeedCoinCount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* NeedCoinCountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (NeedCoinCountTbl)->value.GetValue(in_SKLevel - 1);
}

int SK_RL_S_STORM::GetSplashRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* SplashRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (SplashRangeTbl)->value.GetValue(in_SKLevel - 1);
}

int SK_RL_S_STORM::GetBreakEquipCount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* BreakEquipCountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (BreakEquipCountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046869B
// FUNCTION: fn_03021
int SK_RL_E_CHAIN::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046809D
// FUNCTION: fn_03009
int SK_RL_E_CHAIN::GetNeedCoinCount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* NeedCoinCountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (NeedCoinCountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00467CBD
// FUNCTION: fn_03001
int SK_RL_QD_SHOT::GetSplashRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* SplashRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (SplashRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00468021
// FUNCTION: fn_03008
int SK_RL_C_MARKER::GetNeedCoinCount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* NeedCoinCountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (NeedCoinCountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x004678DD
// FUNCTION: fn_02993
int SK_RL_C_MARKER::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x004674FD
// FUNCTION: fn_02985
int SK_RL_C_MARKER::GetReduceAvoidance(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceAvoidanceTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (ReduceAvoidanceTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00467BC5
// FUNCTION: fn_02999
int SK_RL_FIREDANCE::GetSplashRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* SplashRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (SplashRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00467EAD
// FUNCTION: fn_03005
int SK_RL_FIREDANCE::GetNeedBulletCount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* NeedBulletCountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (NeedBulletCountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046711D
// FUNCTION: fn_02977
int SK_RL_FIREDANCE::GetNeedCoinCount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* NeedCoinCountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (NeedCoinCountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00468527
// FUNCTION: fn_03018
int SK_RL_H_MINE::GetDamagePercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* damagePercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(0x271a);
	return (damagePercentTbl)->value.GetValue(in_SKLevel - 1);
}

int SK_RL_H_MINE::GetNeedCoinCount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* NeedCoinCountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (NeedCoinCountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x004689FF
// FUNCTION: fn_03028
int SK_RL_P_ALTER::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00468119
// FUNCTION: fn_03010
int SK_RL_FALLEN_ANGEL::GetNeedCoinCount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* NeedCoinCountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (NeedCoinCountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00467D39
// FUNCTION: fn_03002
int SK_RL_R_TRIP::GetSplashRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* SplashRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (SplashRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046861F
// FUNCTION: fn_03020
int SK_RL_R_TRIP::GetPushDistance(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* PushDistanceTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (PushDistanceTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00467B49
// FUNCTION: fn_02998
int SK_RL_D_TAIL::GetApplyRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046888B
// FUNCTION: fn_03025
int SK_RL_FIRE_RAIN::GetNeedCoinCount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* NeedCoinCountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (NeedCoinCountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0046828D
// FUNCTION: fn_03013
int SK_RL_HEAT_BARREL::GetPlusASPDPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* PlusASPDPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (PlusASPDPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00467291
// FUNCTION: fn_02980
int SK_RL_HEAT_BARREL::GetPlusATKPerCoin(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* PlusATKPerCoinTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (PlusATKPerCoinTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00467959
// FUNCTION: fn_02994
int SK_RL_HEAT_BARREL::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00467671
// FUNCTION: fn_02988
int SK_RL_AM_BLAST::GetNeedCoinCount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* NeedCoinCountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (NeedCoinCountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00467861
// FUNCTION: fn_02992
int SK_RL_AM_BLAST::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00468385
// FUNCTION: fn_03015
int SK_RL_AM_BLAST::GetReduceDEFPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceDEFPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (ReduceDEFPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00468717
// FUNCTION: fn_03022
int SK_RL_SLUGSHOT::GetNeedCoinCount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* NeedCoinCountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (NeedCoinCountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00468309
// FUNCTION: fn_03014
int SK_RL_SLUGSHOT::GetReduceHitPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceHitPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ReduceHitPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00467405
// FUNCTION: fn_02983
int SK_RL_HAMMER_OF_GOD::GetSplashRange(int in_SKLevel) const
{
	// GLOBAL: gl_03863
	static STRUCT_SK_INTVALUE* SplashRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (SplashRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00468A7B
// FUNCTION: fn_03029
int SK_RL_HAMMER_OF_GOD::GetStunTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* StunTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (StunTMTbl)->value.GetValue(in_SKLevel - 1);
}

// 0x5d2bf8
// OFFSET: 0x00659072
// FUNCTION: fn_14561
int SK_ALL_FULL_THROTTLE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != PC_TYPE)
		return 0;
	if (ch->GetEffective(EFST_FULL_THROTTLE, 0) || ch->GetEffective(EFST_REBOUND, 0))
	{
		result = 22;
		return 0;
	}
	return 1;
}

// 0x5e7c7d
// OFFSET: 0x0066EB69
// FUNCTION: fn_15489
int SK_GN_ILLUSIONDOPING::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE && !((CActor*)ch)->IsExistItem(970, 1, true))
	{
		SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_GN_ILLUSIONDOPING, 970, 1);
		result = 70;
		return 0;
	}
	return 1;
}

// 0x5e3b79
// OFFSET: 0x0066921B
// FUNCTION: fn_15314
int SK_NC_MAGMA_ERUPTION::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != PC_TYPE)
		return 0;
	if (ch->GetInstantVar(CInstantVar::MAGMA_INSTALL_CNT) >= 3)
	{
		result = 19;
		return 0;
	}
	return 1;
}

// 0x5e4a4b
// FOLDED: fn_15293
void SK_RK_DRAGONBREATH_WATER::Init()
{
	this->AddFlag(0x100);
}

// 0x5e4aa4
// OFFSET: 0x0066AD38
// FUNCTION: fn_15367
int SK_RK_DRAGONBREATH_WATER::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		if (!DragonStuff::IsMount(pc->GetEffectState(), DragonStuff::KINDMASK_ALL))
		{
			result = 25;
			return 0;
		}
		if (2 > pc->m_pcSkill.GetSkillLevel(SKID_RK_DRAGONTRAINING, 0))
		{
			result = 16;
			return 0;
		}
	}
	return 1;
}

// 0x5ea6e9
// OFFSET: 0x00671CF5
// FUNCTION: fn_15596
int SK_SC_ESCAPE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE && !((CActor*)ch)->IsExistItem(1065, 1, true) && !((CActor*)ch)->IsExistItem(7940, 1, true))
	{
		SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_SC_ESCAPE, 7940, 1);
		result = 70;
		return 0;
	}
	return 1;
}

// 0x5ebd7b
// OFFSET: 0x00674073
// FUNCTION: fn_15665
int SK_SO_ELEMENTAL_SHIELD::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (((CPC*)ch)->GetNpcElemental() == NULL)
		{
			result = 79;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(717, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_SO_ELEMENTAL_SHIELD, 717, 1);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// 0x5ed256: the spirit spheres, then the four skills of the combo
// OFFSET: 0x00675DAF
// FUNCTION: fn_15728
int SK_SR_FLASHCOMBO::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		int spirits = this->GetNeedSpiritCount(level);
		if (spirits > pc->m_pcSkill.GetNumOfSpirits())
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_SPIRITS(pc, SKID_SR_FLASHCOMBO, spirits);
			result = 70;
			return 0;
		}
		if (0 >= pc->m_pcSkill.GetSkillLevel(SKID_SR_DRAGONCOMBO, 0) || 0 >= pc->m_pcSkill.GetSkillLevel(SKID_SR_FALLENEMPIRE, 0)
			|| 0 >= pc->m_pcSkill.GetSkillLevel(SKID_SR_TIGERCANNON, 0) || 0 >= pc->m_pcSkill.GetSkillLevel(SKID_SR_SKYNETBLOW, 0))
		{
			result = 16;
			return 0;
		}
	}
	return 1;
}

// 0x5e68a7
// OFFSET: 0x0066C8DC
// FUNCTION: fn_15426
int SK_WL_TELEKINESIS_INTENSE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	return ch->IsActor() ? 1 : 0;
}

// 0x5ef597
// OFFSET: 0x006789F9
// FUNCTION: fn_15818
int SK_WM_FRIGG_SONG::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != PC_TYPE)
		return 0;
	CPC* pc = (CPC*)ch;
	CITP* weapon = pc->GetITPEquipedWeapon();
	if (weapon != NULL && (13 == weapon->GetClass() || 14 == weapon->GetClass()))
	{
		if (!pc->IsExistItem(6144, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(pc, SKID_WM_FRIGG_SONG, 6144, 1);
			return 0;
		}
		return 1;
	}
	SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS(pc, SKID_WM_FRIGG_SONG, WEAPONTYPE_INSTRUMENT);
	result = 70;
	return 0;
}


// ---- the Rebellion ----
namespace
{
enum
{
	WEAPON_REVOLVER = 17,
	WEAPON_RIFLE = 18,
	WEAPON_GATLING = 19,
	WEAPON_SHOTGUN = 20,
	WEAPON_GRENADE = 21,
	FAIL_NO_BULLET = 84,
	FAIL_SENT = 70  // the function has sent its own packet
};
}  // namespace

#pragma pack(push, 1)
struct PACKET_ZC_ACK_TOUSESKILL_ASB6
{
	short PacketType;
	unsigned short SKID;
	unsigned long NUM;
	int ITID;  // 14 bytes in ASB7 (0x469cbf)
	unsigned char result;
	unsigned char cause;
};
#pragma pack(pop)

// 0x42a534: cause 85, the number of coins
// OFFSET: 0x00469CBF
// FUNCTION: fn_03068
void SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_COIN(CPC* const in_cpPlayer, int in_SKID, int in_Count)
{
	PACKET_ZC_ACK_TOUSESKILL_ASB6 packet = { 0 };
	packet.PacketType = HEADER_ZC_ACK_TOUSESKILL;
	packet.SKID = (unsigned short)in_SKID;
	packet.NUM = in_Count;
	packet.result = 0;
	packet.cause = USESKILL_FAIL_COINS;
	in_cpPlayer->Send(sizeof(packet), (char*)&packet);
}

// 0x42a581: cause 86, another skill's state is in the way
// OFFSET: 0x00469D0A
// FUNCTION: fn_03069
void SendPacket_ZC_ACK_TOUSESKILL_FAIL_OTHER_SKILL(CPC* const in_cpPlayer, int in_SKID, int in_OtherSKID)
{
	PACKET_ZC_ACK_TOUSESKILL_ASB6 packet = { 0 };
	packet.PacketType = HEADER_ZC_ACK_TOUSESKILL;
	packet.SKID = (unsigned short)in_SKID;
	packet.NUM = in_OtherSKID;
	packet.result = 0;
	packet.cause = USESKILL_FAIL_MSG;
	in_cpPlayer->Send(sizeof(packet), (char*)&packet);
}

// 0x469da0: cause 90, the number of bullets; name ours
// OFFSET: 0x00469DA0
// FUNCTION: fn_03071
void SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_MORE_BULLET(CPC* const in_cpPlayer, int in_SKID, int in_Count)
{
	PACKET_ZC_ACK_TOUSESKILL_ASB6 packet = { 0 };
	packet.PacketType = HEADER_ZC_ACK_TOUSESKILL;
	packet.SKID = (unsigned short)in_SKID;
	packet.NUM = in_Count;
	packet.result = 0;
	packet.cause = 90;
	in_cpPlayer->Send(sizeof(packet), (char*)&packet);
}



// OFFSET: 0x00469BE7
// FUNCTION: fn_03066
int SK_RL_FALLEN_ANGEL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int spCost, int position,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA data;
		data.SKID = receiver;
		data.skLevel = skLevel;
		data.spCost = spCost;
		data.xPos = ((__int64*)position)[0];
		data.yPos = ((__int64*)position)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_UPPEREXTENDEDJOB_SKILL_TOGROUND, receiver, 0, (int)&data, par4);  // the direction
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, spCost, position, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03067
int SK_RL_FIRE_RAIN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int spCost, int position,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA data;
		data.SKID = receiver;
		data.skLevel = skLevel;
		data.spCost = spCost;
		data.xPos = ((__int64*)position)[0];
		data.yPos = ((__int64*)position)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_UPPEREXTENDEDJOB_SKILL_TOGROUND, receiver, 0, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, spCost, position, MSGpar::CVar());
		break;
	}
	return 0;
}

// 0x42a666
// OFFSET: 0x00469828
// FUNCTION: fn_03057
int SK_RL_RICHS_COIN::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		if (CPC::GetCategoryThirdJob(pc->m_characterInfo.job) == 4240)  // 0x46984b: the Soul Reaper's souls take the coins' place
		{
			result = 10;
			return 0;
		}
		const int zeny = pc->m_characterInfo.money;
		if (zeny < this->GetNeedZeny(level))
		{
			result = 5;
			return 0;
		}
		if (10 <= pc->m_pcSkill.GetNumOfSpirits())
		{
			result = 19;
			return 0;
		}
	}
	return 1;
}

// 0x42a756
// OFFSET: 0x00469680
// FUNCTION: fn_03054
int SK_RL_MASS_SPIRAL::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		CITP* weapon = pc->GetITPEquipedWeapon();
		if (weapon != NULL && weapon->GetClass() == WEAPON_RIFLE)
		{
			if (!pc->IsExistItem(7663, 1, false))
			{
				result = FAIL_SENT;
				SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(pc, SKID_RL_MASS_SPIRAL, 7663, 1);
			}
			else
				return 1;
		}
		else
		{
			result = 6;
		}
		return 0;
	}
	return 1;
}

// 0x42a8d8: ASB6 names the skill 2565 in the packet
// OFFSET: 0x0046912A
// FUNCTION: fn_03043
int SK_RL_BANISHING_BUSTER::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		CITP* weapon = pc->GetITPEquipedWeapon();
		IVItItem* arrow = pc->m_pcitemInventoryMgr.GetEquipedArrow();
		if (arrow == NULL)
		{
			result = FAIL_NO_BULLET;
			return 0;
		}
		if (weapon != NULL && weapon->GetClass() == WEAPON_SHOTGUN)
		{
		}
		else
		{
			SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS(pc, 2554, WEAPON_SHOTGUN);
			result = FAIL_SENT;
			return 0;
		}
	}
	return 1;
}

// 0x42aa4a
// OFFSET: 0x0046919A
// FUNCTION: fn_03044
int SK_RL_B_TRAP::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		if (!pc->IsExistItem(7940, 1, false))
		{
			result = FAIL_SENT;
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(pc, SKID_RL_B_TRAP, 7940, 1);
			return 0;
		}
	}
	return 1;
}

// 0x464839
// OFFSET: 0x00468195
// FUNCTION: fn_03011
int SK_RL_FLICKER::GetNeedCoinCount(int in_SKLevel) const  // 0x468195
{
	static STRUCT_SK_INTVALUE* s_table = (STRUCT_SK_INTVALUE*)this->GetInfo(0x271a);
	return (s_table)->value.GetValue(in_SKLevel - 1);
}

// ASB7 0x469480: takes coins; the skill 2557 in the packet
// OFFSET: 0x00469480
// FUNCTION: fn_03050
int SK_RL_FLICKER::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		if (this->GetNeedCoinCount(level) > pc->m_pcSkill.GetNumOfSpirits())
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_COIN(pc, SKID_RL_S_STORM, this->GetNeedCoinCount(level));
			result = FAIL_SENT;
			return 0;
		}
	}
	return 1;
}

// 0x42abf7: the skill 2565 in the packet, as above
// OFFSET: 0x004699AF
// FUNCTION: fn_03060
int SK_RL_S_STORM::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		CITP* weapon = pc->GetITPEquipedWeapon();
		if (weapon == NULL || weapon->GetClass() != WEAPON_SHOTGUN)
		{
			SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS(pc, 2557, WEAPON_SHOTGUN);
			result = FAIL_SENT;
			return 0;
		}
		if (pc->m_pcitemInventoryMgr.GetEquipedArrow() == NULL)
		{
			result = FAIL_NO_BULLET;
			return 0;
		}
	}
	return 1;
}

// 0x42ad2d: ASB6 names the skill 2557 in the packet
// OFFSET: 0x004692A0
// FUNCTION: fn_03046
int SK_RL_E_CHAIN::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		if (0 >= pc->m_pcSkill.GetNumOfSpirits())
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_COIN(pc, SKID_RL_S_STORM, this->GetNeedCoinCount(level));
			result = FAIL_SENT;
			return 0;
		}
	}
	return 1;
}

// 0x42adc7: state 754 holds the target
// OFFSET: 0x004697D2
// FUNCTION: fn_03056
int SK_RL_QD_SHOT::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		if (pc->m_pcitemInventoryMgr.GetEquipedArrow() == NULL)
		{
			result = FAIL_NO_BULLET;
			return 0;
		}
		if (pc->GetEffective(754, 0) == 0)
		{
			result = 23;
			return 0;
		}
	}
	return 1;
}

// 0x42af04: three markers at most
// OFFSET: 0x004691EC
// FUNCTION: fn_03045
int SK_RL_C_MARKER::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		if (this->GetNeedCoinCount(level) > pc->m_pcSkill.GetNumOfSpirits())
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_COIN(pc, SKID_RL_C_MARKER, this->GetNeedCoinCount(level));
			result = FAIL_SENT;
			return 0;
		}
		if (pc->GetInstantVar(CInstantVar::RL_C_MARKER_SET_CNT) >= 3)
		{
			result = 60;
			return 0;
		}
		if (target->IsTarget(pc, 0) == 0)
		{
			result = 11;
			return 0;
		}
		int job = 0;
		target->GetParameterValue(VAR_JOB, job);
		if (job == JT_EMPELIUM)
		{
			result = 11;
			return 0;
		}
	}
	return 1;
}

// 0x42b07b
// OFFSET: 0x00469372
// FUNCTION: fn_03048
int SK_RL_FIREDANCE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		CITP* weapon = pc->GetITPEquipedWeapon();
		if (weapon == NULL || weapon->GetClass() != WEAPON_REVOLVER)
		{
			SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS(pc, SKID_RL_FIREDANCE, WEAPON_REVOLVER);
			result = FAIL_SENT;
			return 0;
		}
		IVItItem* arrow = pc->m_pcitemInventoryMgr.GetEquipedArrow();
		if (arrow == NULL || this->GetNeedBulletCount(level) > (short)arrow->GetCount())
		{
			result = FAIL_NO_BULLET;
			return 0;
		}
	}
	return 1;
}

// 0x42b17b: five mines at most
// OFFSET: 0x004695D9
// FUNCTION: fn_03053
int SK_RL_H_MINE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		CITP* weapon = pc->GetITPEquipedWeapon();
		if (weapon == NULL || WEAPON_GRENADE != weapon->GetClass())
		{
			SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS(pc, SKID_RL_H_MINE, WEAPON_GRENADE);
			result = FAIL_SENT;
			return 0;
		}
		if (pc->GetInstantVar(CInstantVar::RL_H_MINE_INSTALL_CNT) >= 5)
		{
			result = 60;
			return 0;
		}
		if (!pc->IsExistItem(7664, 1, false))
		{
			result = FAIL_SENT;
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(pc, SKID_RL_H_MINE, 7664, 1);
			return 0;
		}
	}
	return 1;
}

// 0x42b2ad: with holy bullets only
// OFFSET: 0x004696F5
// FUNCTION: fn_03055
int SK_RL_P_ALTER::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		if (0 >= pc->m_pcSkill.GetNumOfSpirits())
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_COIN(pc, SKID_RL_P_ALTER, 0);
			result = FAIL_SENT;
			return 0;
		}
		if (pc->GetEffective(EFST_GS_MADNESSCANCEL, 0) != 0 || pc->GetEffective(EFST_HEAT_BARREL, 0) != 0)
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_OTHER_SKILL(pc, SKID_RL_P_ALTER, 2562);
			result = FAIL_SENT;
			return 0;
		}
		IVItItem* arrow = pc->m_pcitemInventoryMgr.GetEquipedArrow();
		if (arrow == NULL)
		{
			result = FAIL_NO_BULLET;
			return 0;
		}
		CITP* itp = g_itpMgr.GetITP(arrow->GetID());
		if (itp == NULL || 16 != itp->GetType())
		{
			result = FAIL_NO_BULLET;
			return 0;
		}
		if (itp->GetProperty() % 20 != 6)
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_OTHER_SKILL(pc, SKID_RL_P_ALTER, 2558);
			result = FAIL_SENT;
			return 0;
		}
	}
	return 1;
}

// 0x42b47a
// OFFSET: 0x004698A0
// FUNCTION: fn_03058
int SK_RL_R_TRIP::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		CITP* weapon = pc->GetITPEquipedWeapon();
		if (weapon == NULL || weapon->GetClass() != WEAPON_GATLING)
		{
			SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS(pc, SKID_RL_R_TRIP, WEAPON_GATLING);
			result = FAIL_SENT;
			return 0;
		}
		IVItItem* arrow = pc->m_pcitemInventoryMgr.GetEquipedArrow();
		if (arrow == NULL || 5 > (short)arrow->GetCount())
		{
			result = FAIL_NO_BULLET;
			return 0;
		}
		if (arrow->GetCount() == 5)  // one bullet more than it takes
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_MORE_BULLET(pc, SKID_RL_R_TRIP, 6);
			result = FAIL_SENT;
			return 0;
		}
	}
	return 1;
}

// 0x42b3ce
// OFFSET: 0x004692ED
// FUNCTION: fn_03047
int SK_RL_FALLEN_ANGEL::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		CITP* weapon = pc->GetITPEquipedWeapon();
		if (weapon == NULL || weapon->GetClass() != WEAPON_REVOLVER)
		{
			SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS(pc, SKID_RL_FALLEN_ANGEL, WEAPON_REVOLVER);
			result = FAIL_SENT;
			return 0;
		}
		if (this->GetNeedCoinCount(level) > pc->m_pcSkill.GetNumOfSpirits())
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_COIN(pc, SKID_RL_FALLEN_ANGEL, this->GetNeedCoinCount(level));
			result = FAIL_SENT;
			return 0;
		}
	}
	return 1;
}

// 0x42b5f0
// 0x468b7e: in ASB7 the question before the cast (without a cost) only looks at the weapon
// OFFSET: 0x00468B7E
// FUNCTION: fn_03032
std::pair<bool, int> SK_RL_D_TAIL::IsSpellConditionGratify2nd(CCharacter* ch, CCharacter* target, const int level, const int par) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		CITP* weapon = pc->GetITPEquipedWeapon();
		if (weapon == NULL || WEAPON_GRENADE != weapon->GetClass())
			return std::pair<bool, int>(false, 6);
		if (par != 0 && !pc->IsExistItem(7665, 1, false))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(pc, SKID_RL_D_TAIL, 7665, 1);
			return std::pair<bool, int>(false, FAIL_SENT);
		}
	}
	return std::pair<bool, int>(true, 0);
}

// 0x42b6b3: SK_WL_EARTHSTRAIN's
// FOLDED: fn_03016
int SK_RL_FIRE_RAIN::GetDirection(const CMyPoint& in_Pos, const CMyPoint& in_Target) const
{
	// slope |dy / dx| (dy alone when dx is 0) against 1/3 and 3.0: shallow means east/west, steep north/south
	int dx = in_Target.x() - in_Pos.x();
	int dy = in_Target.y() - in_Pos.y();
	float slope = (float)fabs(dy / (dx != 0 ? (float)dx : 1.0));
	if (slope <= 1.0 / 3.0)
	{
		if (dx > 0)
			return 6;
		if (dx < 0)
			return 2;
	}
	else if (slope >= 3.0f)
	{
		if (dy > 0)
			return 0;
		if (dy < 0)
			return 4;
	}
	if (abs(dx) > abs(dy))
	{
		if (dx < 0)
			return 2;
		return 6;
	}
	if (dy > 0)
		return 0;
	return 4;
}

// 0x42b750
// OFFSET: 0x004693F7
// FUNCTION: fn_03049
int SK_RL_FIRE_RAIN::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		CITP* weapon = pc->GetITPEquipedWeapon();
		if (weapon == NULL || weapon->GetClass() != WEAPON_GATLING)
		{
			SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS(pc, SKID_RL_FIRE_RAIN, WEAPON_GATLING);
			result = FAIL_SENT;
			return 0;
		}
		IVItItem* arrow = pc->m_pcitemInventoryMgr.GetEquipedArrow();
		if (arrow == NULL || 10 > (short)arrow->GetCount())
		{
			result = FAIL_NO_BULLET;
			return 0;
		}
		if (arrow->GetCount() == 10)  // one bullet more than it takes
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_MORE_BULLET(pc, SKID_RL_FIRE_RAIN, 11);
			result = FAIL_SENT;
			return 0;
		}
	}
	return 1;
}

// 0x42b8e4
// OFFSET: 0x00469548
// FUNCTION: fn_03052
int SK_RL_HEAT_BARREL::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		if (pc->GetITPEquipedWeapon() == NULL)
		{
			result = 6;
			return 0;
		}
		if (0 >= pc->m_pcSkill.GetNumOfSpirits())
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_COIN(pc, SKID_RL_HEAT_BARREL, 0);
			result = FAIL_SENT;
			return 0;
		}
		if (pc->GetEffective(EFST_GS_MADNESSCANCEL, 0) != 0)
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_OTHER_SKILL(pc, SKID_RL_HEAT_BARREL, 2562);
			result = FAIL_SENT;
			return 0;
		}
		if (pc->GetEffective(EFST_P_ALTER, 0) != 0)
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_OTHER_SKILL(pc, SKID_RL_HEAT_BARREL, 2562);
			result = FAIL_SENT;
			return 0;
		}
	}
	return 1;
}

// 0x42ba5d
// OFFSET: 0x004690BE
// FUNCTION: fn_03042
int SK_RL_AM_BLAST::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		CITP* weapon = pc->GetITPEquipedWeapon();
		if (weapon == NULL || weapon->GetClass() != WEAPON_RIFLE)
		{
			SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS(pc, SKID_RL_AM_BLAST, WEAPON_RIFLE);
			result = FAIL_SENT;
			return 0;
		}
		if (pc->m_pcitemInventoryMgr.GetEquipedArrow() == NULL)
		{
			result = FAIL_NO_BULLET;
			return 0;
		}
	}
	return 1;
}

// 0x42bb93: the skill 2565 in the packet
// OFFSET: 0x00469929
// FUNCTION: fn_03059
int SK_RL_SLUGSHOT::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	// 0x469929: a slug and the shotgun
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		if (!pc->IsExistItem(25187, 1, true))
		{
			result = FAIL_SENT;
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(pc, SKID_RL_SLUGSHOT, 25187, 1);
			return 0;
		}
		CITP* weapon = pc->GetITPEquipedWeapon();
		if (weapon == NULL || weapon->GetClass() != WEAPON_SHOTGUN)
		{
			SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS(pc, SKID_RL_R_TRIP, WEAPON_SHOTGUN);
			result = FAIL_SENT;
			return 0;
		}
	}
	return 1;
}

// 0x42bccc
// OFFSET: 0x004694DD
// FUNCTION: fn_03051
int SK_RL_HAMMER_OF_GOD::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		CITP* weapon = pc->GetITPEquipedWeapon();
		if (weapon != NULL && weapon->GetClass() == WEAPON_RIFLE)
		{
			if (0 >= pc->m_pcSkill.GetNumOfSpirits())
			{
				SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_COIN(pc, SKID_RL_HAMMER_OF_GOD, 0);
				result = FAIL_SENT;
			}
			else
				return 1;
		}
		else
		{
			SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS(pc, SKID_RL_HAMMER_OF_GOD, WEAPON_RIFLE);
			result = FAIL_SENT;
		}
		return 0;
	}
	return 1;
}
