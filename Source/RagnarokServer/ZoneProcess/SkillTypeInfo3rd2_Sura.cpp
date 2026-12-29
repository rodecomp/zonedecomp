// SkillTypeInfo3rd2_Sura.obj: the Sura skills' value tables and cast conditions (base build PDB). Each table is read
// once through the skill information found at startup (`push cpSK_X; call GetInfo`).

#include "AegisChanges.h"
#include "GameNames.h"
#include "PC.h"
#include "ZoneProcessStuff.h"
#include "SkillTypeInfo2.h"
#include "CharacterMgr.h"
#include "MSG_TYPE.h"
#include "Character.h"
#include "ZoneEnums.h"
#include "Skills/SK_SR_DRAGONCOMBO.h"
#include "Skills/SK_SR_SKYNETBLOW.h"
#include "Skills/SK_SR_EARTHSHAKER.h"
#include "Skills/SK_SR_RAMPAGEBLASTER.h"
#include "Skills/SK_SR_KNUCKLEARROW.h"
#include "Skills/SK_SR_FALLENEMPIRE.h"
#include "Skills/SK_SR_TIGERCANNON.h"
#include "Skills/SK_SR_GATEOFHELL.h"
#include "Skills/SK_SR_CRESCENTELBOW.h"
#include "Skills/SK_SR_CRESCENTELBOW_AUTOSPELL.h"
#include "Skills/SK_SR_WINDMILL.h"
#include "Skills/SK_SR_CURSEDCIRCLE.h"
#include "Skills/SK_SR_LIGHTNINGWALK.h"
#include "Skills/SK_SR_RAISINGDRAGON.h"
#include "Skills/SK_SR_GENTLETOUCH_QUIET.h"
#include "Skills/SK_SR_GENTLETOUCH_CURE.h"
#include "Skills/SK_SR_GENTLETOUCH_ENERGYGAIN.h"
#include "Skills/SK_SR_GENTLETOUCH_CHANGE.h"
#include "Skills/SK_SR_GENTLETOUCH_REVITALIZE.h"
#include "Skills/SK_SR_ASSIMILATEPOWER.h"
#include "Skills/SK_SR_POWERVELOCITY.h"
#include "Skills/SK_SR_HOWLINGOFLION.h"
#include "Skills/SK_SR_RIDEINLIGHTNING.h"

void SendPacket_ZC_ACK_TOUSESKILL_FAIL_SPIRITS(CPC* const in_cpPlayer, int in_SKID, int in_Count);
void SendPacket_ZC_ACK_TOUSESKILL_FAIL_COMBOSKILL(CPC* const in_cpPlayer, int in_SKID, int in_PrevSKID);


// OFFSET: 0x00675C7B
// FUNCTION: fn_15725
int SK_SR_DRAGONCOMBO::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	int effective = ch->GetEffective(EFST_COMBOATTACK, 0);
	if (effective != 0 && effective != 2)
	{
		SendPacket_ZC_ACK_TOUSESKILL_FAIL_COMBOSKILL((CPC*)ch, SKID_SR_FALLENEMPIRE, 263);
		result = 70;
		return 0;
	}
	return 1;
}

// OFFSET: 0x00675A34
// FUNCTION: fn_15720
int SK_SR_DRAGONCOMBO::GetStunPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* StunPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (StunPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_15211
int SK_SR_DRAGONCOMBO::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x006751F8
// FUNCTION: fn_15703
int SK_SR_SKYNETBLOW::GetRadisRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* RadisRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (RadisRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00674848
// FUNCTION: fn_15683
int SK_SR_SKYNETBLOW::GetAtkCount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* AtkCountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (AtkCountTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_SR_SKYNETBLOW::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// FOLDED: fn_02963
int SK_SR_SKYNETBLOW::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	return 1;
}

// OFFSET: 0x00675CC1
// FUNCTION: fn_15726
int SK_SR_EARTHSHAKER::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		if (pc->m_pcSkill.GetNumOfSpirits() < 1)
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_SPIRITS(pc, SKID_SR_FALLENEMPIRE, 1);
			result = 70;
			return 0;
		}
		int effective = ch->GetEffective(EFST_COMBOATTACK, 0);
		if (effective != 0 && effective != 7)
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_COMBOSKILL(pc, SKID_SR_FALLENEMPIRE, 2326);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x00675100
// FUNCTION: fn_15701
int SK_SR_EARTHSHAKER::GetRadisRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* RadisRangeTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (RadisRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006759B8
// FUNCTION: fn_15719
int SK_SR_EARTHSHAKER::GetStunDelayTime(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* StunDelayTimeTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (StunDelayTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00675AB0
// FUNCTION: fn_15721
int SK_SR_EARTHSHAKER::GetStunPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* StunPercentTbl = (STRUCT_SK_INTVALUE*)GetInfo(10028);
	return (StunPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_SR_EARTHSHAKER::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x0067626A
// FUNCTION: fn_15737
int SK_SR_RAMPAGEBLASTER::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		if (pc->m_pcSkill.GetNumOfSpirits() < 1)
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_SPIRITS(pc, SKID_SR_RAMPAGEBLASTER, 0);  // 0x67628a
			result = 70;
			return 0;
		}
		int effective = ch->GetEffective(EFST_COMBOATTACK, 0);
		if (effective != 0 && effective != 8)
			return 0;
	}
	return 1;
}

// OFFSET: 0x0067517C
// FUNCTION: fn_15702
int SK_SR_RAMPAGEBLASTER::GetRadisRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* RadisRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (RadisRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_SR_RAMPAGEBLASTER::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x006761B3
// FUNCTION: fn_15735
int SK_SR_KNUCKLEARROW::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		if (pc->m_pcSkill.GetNumOfSpirits() < GetNeedSpiritCount(level))  // 0x6764dc
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_SPIRITS(pc, SKID_SR_KNUCKLEARROW, 1);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x006764DC
// FUNCTION: fn_15741
int SK_SR_KNUCKLEARROW::GetNeedSpiritCount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* s_needSpiritCountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (s_needSpiritCountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00674C28
// FUNCTION: fn_15691
int SK_SR_KNUCKLEARROW::GetKnockbackDistance(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* KnockbackDistanceTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (KnockbackDistanceTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_15211
int SK_SR_KNUCKLEARROW::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00676460
// FUNCTION: fn_15740
int SK_SR_FALLENEMPIRE::GetSpiritCount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* s_table = (STRUCT_SK_INTVALUE*)this->GetInfo(0x271a);
	return (s_table)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00675D2D
// FUNCTION: fn_15727
int SK_SR_FALLENEMPIRE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;

		if (pc->m_pcSkill.GetNumOfSpirits() < GetSpiritCount(level))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_SPIRITS(pc, SKID_SR_FALLENEMPIRE, GetSpiritCount(level));
			result = 70;
			return 0;
		}
		if (pc->GetEffective(EFST_COMBOATTACK, 0) != 7)
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_COMBOSKILL(pc, SKID_SR_FALLENEMPIRE, 0x916);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x006758C0
// FUNCTION: fn_15717
int SK_SR_FALLENEMPIRE::GetRigidityTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* RigidityTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (RigidityTMTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_15211
int SK_SR_FALLENEMPIRE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0067631F
// FUNCTION: fn_15739
int SK_SR_TIGERCANNON::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		if (pc->m_pcSkill.GetNumOfSpirits() < 2)
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_SPIRITS(pc, SKID_SR_FALLENEMPIRE, 2);
			result = 70;
			return 0;
		}
		if (ch->GetEffective(EFST_EXPLOSIONSPIRITS, 0) == 0)
		{
			result = 75;
			return 0;
		}
		int hp = 0;
		int maxHP = 0;
		ch->GetParameterValue(VAR_HP, hp);
		ch->GetParameterValue(VAR_MAXHP, maxHP);
		if ((int)((double)(GetReduceHPpercent(level) * maxHP) / 100.0) > hp)
		{
			result = 2;
			return 0;
		}
		int sp = 0;
		int maxSP = 0;
		ch->GetParameterValue(VAR_SP, sp);
		ch->GetParameterValue(VAR_MAXSP, maxSP);
		if ((int)((double)(GetReduceSPpercent(level) * maxSP) / 100.0) > sp)
		{
			result = 1;
			return 0;
		}
		int effective = ch->GetEffective(EFST_COMBOATTACK, 0);
		if (effective != 0 && effective != 9)
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_COMBOSKILL(pc, SKID_SR_TIGERCANNON, 2329);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x006756D0
// FUNCTION: fn_15713
int SK_SR_TIGERCANNON::GetReduceHPpercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceHPpercentTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (ReduceHPpercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067574C
// FUNCTION: fn_15714
int SK_SR_TIGERCANNON::GetReduceSPpercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceSPpercentTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (ReduceSPpercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00675274
// FUNCTION: fn_15704
int SK_SR_TIGERCANNON::GetRadisRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceSPpercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (ReduceSPpercentTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_15211
int SK_SR_TIGERCANNON::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00675E65
// FUNCTION: fn_15729
int SK_SR_GATEOFHELL::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		int sp = 0;
		int maxSP = 0;
		int percent = 30;
		ch->GetParameterValue(VAR_SP, sp);
		ch->GetParameterValue(VAR_MAXSP, maxSP);
		int effective = ch->GetEffective(EFST_COMBOATTACK, 0);
		if (effective == 9)
			percent = 20;
		if (sp < percent * maxSP / 100)
		{
			result = 1;
			return 0;
		}
		if (pc->m_pcSkill.GetNumOfSpirits() < 5)
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_SPIRITS(pc, SKID_SR_FALLENEMPIRE, 0);
			result = 70;
			return 0;
		}
		if (effective != 0 && effective != 9)
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_COMBOSKILL(pc, SKID_SR_GATEOFHELL, 2329);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x006748C4
// FUNCTION: fn_15684
int SK_SR_GATEOFHELL::GetDamageAmplifyFactor(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DamageAmplifyFactorTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (DamageAmplifyFactorTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_15211
int SK_SR_GATEOFHELL::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00675B2C
// FUNCTION: fn_15722
int SK_SR_CRESCENTELBOW::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		if (ch->GetEffective(EFST_CRESCENTELBOW, 0) != 0)
		{
			result = 22;
			return 0;
		}
		if (pc->m_pcSkill.GetNumOfSpirits() < 2)
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_SPIRITS(pc, SKID_SR_CRESCENTELBOW, 2);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x00674CA4
// FUNCTION: fn_15692
int SK_SR_CRESCENTELBOW::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00674750
// FUNCTION: fn_15681
int SK_SR_CRESCENTELBOW::GetApplyPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ApplyPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_SR_CRESCENTELBOW::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x00675B8E
// FUNCTION: fn_15723
int SK_SR_CRESCENTELBOW_AUTOSPELL::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	int value;
	if (target == NULL || !target->IsTarget(ch, 0) || (value = 0, target->GetParameterValue(VAR_CLASS, value), value == 1))
	{
		result = 11;
		return 0;
	}
	return 1;
}

// OFFSET: 0x00674BAC
// FUNCTION: fn_15690
int SK_SR_CRESCENTELBOW_AUTOSPELL::GetKnockbackAddDamagePercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* KnockbackAddDamagePercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (KnockbackAddDamagePercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006754E0
// FUNCTION: fn_15709
int SK_SR_WINDMILL::GetRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* RadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (RadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_SR_WINDMILL::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x00675BD2
// FUNCTION: fn_15724
int SK_SR_CURSEDCIRCLE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		if (pc->m_pcSkill.GetNumOfSpirits() < 1)
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_SPIRITS(pc, SKID_SR_CURSEDCIRCLE, 1);
			result = 70;
			return 0;
		}
		int hp = 0;
		int maxHP = 0;
		ch->GetParameterValue(VAR_HP, hp);
		ch->GetParameterValue(VAR_MAXHP, maxHP);
		if ((int)(GetReduceHPpercent(level) / 100.0 * maxHP) > hp)
		{
			result = 2;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x0067555C
// FUNCTION: fn_15710
int SK_SR_CURSEDCIRCLE::GetReduceHPpercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceHPpercentTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (ReduceHPpercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067536C
// FUNCTION: fn_15706
int SK_SR_CURSEDCIRCLE::GetRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* RadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (RadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00674D20
// FUNCTION: fn_15693
int SK_SR_CURSEDCIRCLE::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_SR_CURSEDCIRCLE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x006747CC
// FUNCTION: fn_15682
int SK_SR_LIGHTNINGWALK::GetApplyPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00674F8C
// FUNCTION: fn_15698
int SK_SR_LIGHTNINGWALK::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_SR_LIGHTNINGWALK::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x00675008
// FUNCTION: fn_15699
int SK_SR_RAISINGDRAGON::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00675084
// FUNCTION: fn_15700
int SK_SR_RAISINGDRAGON::GetMaxSpiritsNum(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* MaxSpiritsNumTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (MaxSpiritsNumTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00674AB4
// FUNCTION: fn_15688
int SK_SR_RAISINGDRAGON::GetIncMHPandMSPpercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* IncMHPandMSPpercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (IncMHPandMSPpercentTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_SR_RAISINGDRAGON::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x0067593C
// FUNCTION: fn_15718
int SK_SR_GENTLETOUCH_QUIET::GetSilenceTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* SilenceTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (SilenceTMTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_15211
int SK_SR_GENTLETOUCH_QUIET::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00675FDA
// FUNCTION: fn_15731
int SK_SR_GENTLETOUCH_CURE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (target != NULL)  // 0x675fda
	{
		int targetClass = 0;
		target->GetParameterValue(VAR_CLASS, targetClass);
		if (targetClass == 1 || targetClass == 2 || targetClass == 4)
		{
			result = 11;  // wrong target
			return 0;
		}
		if (target->GetEffectState() & EFFECTSTATE_MADOGEAR)
		{
			result = 50;
			return 0;
		}
	}
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		if (pc->m_pcSkill.GetNumOfSpirits() < level)
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_SPIRITS(pc, SKID_SR_GENTLETOUCH_CURE, level);
			result = 70;
			return 0;
		}
	}
	return 1;
}

// FOLDED: fn_03157
int SK_SR_GENTLETOUCH_CURE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x0067606F
// FUNCTION: fn_15732
int SK_SR_GENTLETOUCH_ENERGYGAIN::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		int hp = 0;
		int maxHP = 0;
		ch->GetParameterValue(VAR_HP, hp);
		ch->GetParameterValue(VAR_MAXHP, maxHP);
		if ((double)hp < GetReduceHPpercent(level) / 100.0 * maxHP)
		{
			result = 2;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x00675654
// FUNCTION: fn_15712
int SK_SR_GENTLETOUCH_ENERGYGAIN::GetReduceHPpercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceHPpercentTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (ReduceHPpercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00674940
// FUNCTION: fn_15685
int SK_SR_GENTLETOUCH_ENERGYGAIN::GetGainPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* GainPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (GainPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00674E94
// FUNCTION: fn_15696
int SK_SR_GENTLETOUCH_ENERGYGAIN::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_SR_GENTLETOUCH_ENERGYGAIN::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x00675F22
// FUNCTION: fn_15730
int SK_SR_GENTLETOUCH_CHANGE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		if (pc->m_pcSkill.GetNumOfSpirits() < level)
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_SPIRITS(pc, SKID_SR_GENTLETOUCH_CHANGE, level);
			result = 70;
			return 0;
		}
		int hp = 0;
		int maxHP = 0;
		ch->GetParameterValue(VAR_HP, hp);
		ch->GetParameterValue(VAR_MAXHP, maxHP);
		if ((double)hp < GetReduceHPpercent(level) / 100.0 * maxHP)
		{
			result = 2;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x006755D8
// FUNCTION: fn_15711
int SK_SR_GENTLETOUCH_CHANGE::GetReduceHPpercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceHPpercentTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (ReduceHPpercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00674E18
// FUNCTION: fn_15695
int SK_SR_GENTLETOUCH_CHANGE::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_SR_GENTLETOUCH_CHANGE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x006760F9
// FUNCTION: fn_15733
int SK_SR_GENTLETOUCH_REVITALIZE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		if (pc->m_pcSkill.GetNumOfSpirits() < level)
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_SPIRITS(pc, SKID_SR_GENTLETOUCH_REVITALIZE, level);
			result = 70;
			return 0;
		}
	}
	if (target == NULL || target->GetType() != PC_TYPE)
	{
		result = 11;
		return 0;
	}
	return 1;
}

// OFFSET: 0x00674F10
// FUNCTION: fn_15697
int SK_SR_GENTLETOUCH_REVITALIZE::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_SR_GENTLETOUCH_REVITALIZE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x00674B30
// FUNCTION: fn_15689
int SK_SR_ASSIMILATEPOWER::GetIncSPpercentPerSprits(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* IncSPpercentPerSpritsTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (IncSPpercentPerSpritsTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006752F0
// FUNCTION: fn_15705
int SK_SR_ASSIMILATEPOWER::GetRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* RadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (RadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_SR_ASSIMILATEPOWER::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x00676207
// FUNCTION: fn_15736
int SK_SR_POWERVELOCITY::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (target == NULL || ch == target || target->GetType() != PC_TYPE)
	{
		result = 11;
		return 0;
	}
	if (IsSpiritJobOfItsOwn(static_cast<CPC*>(target)->m_characterInfo.job))
	{
		result = 10;
		return 0;
	}
	return 1;
}

// FOLDED: fn_03157
int SK_SR_POWERVELOCITY::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x00676156
// FUNCTION: fn_15734
int SK_SR_HOWLINGOFLION::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		if (pc->m_pcSkill.GetNumOfSpirits() < level)
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_SPIRITS(pc, SKID_SR_HOWLINGOFLION, level);
			result = 70;
			return 0;
		}
	}
	if (target == NULL || target->GetType() != PC_TYPE)
	{
		result = 11;
		return 0;
	}
	return 1;
}

// OFFSET: 0x006753E8
// FUNCTION: fn_15707
int SK_SR_HOWLINGOFLION::GetRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* RadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (RadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006746D4
// FUNCTION: fn_15680
int SK_SR_HOWLINGOFLION::GetApplyFEARpercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyFEARpercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ApplyFEARpercentTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_SR_HOWLINGOFLION::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x006762C2
// FUNCTION: fn_15738
int SK_SR_RIDEINLIGHTNING::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CPC* pc = (CPC*)ch;
		if (pc->m_pcSkill.GetNumOfSpirits() < GetReduceSpiritsCnt(level))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_SPIRITS(pc, SKID_SR_RIDEINLIGHTNING, GetReduceSpiritsCnt(level));
			result = 70;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x00675464
// FUNCTION: fn_15708
int SK_SR_RIDEINLIGHTNING::GetRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* RadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (RadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00675844
// FUNCTION: fn_15716
int SK_SR_RIDEINLIGHTNING::GetReduceSpiritsCnt(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceSpiritsCntTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (ReduceSpiritsCntTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006749BC
// FUNCTION: fn_15686
int SK_SR_RIDEINLIGHTNING::GetIncATKpercentWhenWINDpropertyWeapon(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* IncATKpercentWhenWINDpropertyWeaponTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (IncATKpercentWhenWINDpropertyWeaponTbl)->value.GetValue(in_SKLevel - 1);
}
