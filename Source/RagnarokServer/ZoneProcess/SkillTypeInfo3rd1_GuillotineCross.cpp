// SkillTypeInfo3rd1_GuillotineCross.obj: the Guillotine Cross skills' value tables and cast conditions (base build PDB).
// Each table is read once through the skill information found at startup (`push cpSK_X; call GetInfo`).

#include "PC.h"
#include "SkillTypeInfo2.h"
#include "CharacterMgr.h"
#include "MSG_TYPE.h"
#include "Character.h"
#include "CInstantVar.h"
#include "ZoneEnums.h"
#include "Skills/SK_GC_VENOMIMPRESS.h"
#include "Skills/SK_GC_DARKILLUSION.h"
#include "Skills/SK_GC_ANTIDOTE.h"
#include "Skills/SK_GC_POISONINGWEAPON.h"
#include "Skills/SK_GC_WEAPONBLOCKING.h"
#include "Skills/SK_GC_WEAPONCRUSH.h"
#include "Skills/SK_GC_VENOMPRESSURE.h"
#include "Skills/SK_GC_POISONSMOKE.h"
#include "Skills/SK_GC_CLOAKINGEXCEED.h"
#include "Skills/SK_GC_HALLUCINATIONWALK.h"
#include "Skills/SK_GC_ROLLINGCUTTER.h"
#include "Skills/SK_GC_CROSSRIPPERSLASHER.h"
#include "Skills/SK_GC_COUNTERSLASH.h"


// OFFSET: 0x00666942
// FUNCTION: fn_15230
int SK_GC_VENOMIMPRESS::GetPoisonResistPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* PoisonResistPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (PoisonResistPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006664E6
// FUNCTION: fn_15221
int SK_GC_VENOMIMPRESS::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_GC_VENOMIMPRESS::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x00666B91
// FUNCTION: fn_15237
int SK_GC_DARKILLUSION::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (target == NULL)
		return 0;
	if (!ch->IsDirectPath(target, 1))
	{
		result = 10;
		return 0;
	}
	return 1;
}

// OFFSET: 0x006662F6
// FUNCTION: fn_15217
int SK_GC_DARKILLUSION::GetCROSSIMPACTgenerationPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* CROSSIMPACTgenerationPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (CROSSIMPACTgenerationPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_15211
int SK_GC_DARKILLUSION::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x00666AB6
// FUNCTION: fn_15233
int SK_GC_ANTIDOTE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE && !((CPC*)ch)->IsExistItem(6128, 1, true))
		return 0;
	return 1;
}

// FOLDED: fn_03157
int SK_GC_ANTIDOTE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x0066684A
// FUNCTION: fn_15228
int SK_GC_POISONINGWEAPON::GetPoisonAppyPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* PoisonAppyPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (PoisonAppyPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006668C6
// FUNCTION: fn_15229
int SK_GC_POISONINGWEAPON::GetPoisonLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* PoisonLifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (PoisonLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00666C43
// FUNCTION: fn_15239
int SK_GC_POISONINGWEAPON::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, int level, int& result) const
{
	if (ch->GetType() == PC_TYPE && ((CPC*)ch)->GetITPEquipedWeapon() == NULL)
	{
		result = 6;
		return 0;
	}
	return 1;
}

// FOLDED: fn_03157
int SK_GC_POISONINGWEAPON::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x0066627A
// FUNCTION: fn_15216
int SK_GC_WEAPONBLOCKING::GetBlockingPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* BlockingPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (BlockingPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00666562
// FUNCTION: fn_15222
int SK_GC_WEAPONBLOCKING::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_GC_WEAPONBLOCKING::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x00666D2A
// FUNCTION: fn_15243
int SK_GC_WEAPONCRUSH::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetEffective(EFST_WEAPONBLOCKING_POSTDELAY, 0) == 0)
	{
		result = 31;
		return 0;
	}
	return 1;
}

// FOLDED: fn_03157
int SK_GC_WEAPONCRUSH::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x00666CFD
// FUNCTION: fn_15242
int SK_GC_VENOMPRESSURE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetEffective(EFST_POISONINGWEAPON, 0) == 0)
	{
		result = 32;
		return 0;
	}
	return 1;
}

// OFFSET: 0x006669BE
// FUNCTION: fn_15231
int SK_GC_VENOMPRESSURE::GetPosionApplySuccessPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* PosionApplySuccessPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (PosionApplySuccessPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006666D6
// FUNCTION: fn_15225
int SK_GC_VENOMPRESSURE::GetModifyHitSuccessPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ModifyHitSuccessPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ModifyHitSuccessPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_15211
int SK_GC_VENOMPRESSURE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x00666C75
// FUNCTION: fn_15240
int SK_GC_POISONSMOKE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetEffective(EFST_POISONINGWEAPON, 0) == 0)
	{
		result = 32;
		return 0;
	}
	if (ch->GetInstantVar(CInstantVar::GC_POISONSMOKE_CNT) > 0)
	{
		result = 22;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0066646A
// FUNCTION: fn_15220
int SK_GC_POISONSMOKE::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00666AEB
// FUNCTION: fn_15234
int SK_GC_CLOAKINGEXCEED::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	return ch->GetEffective(EFST_WUGBITE, 0) == 0;
}

// OFFSET: 0x00666182
// FUNCTION: fn_15214
int SK_GC_CLOAKINGEXCEED::GetAddReduceSPamount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* AddReduceSPamountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (AddReduceSPamountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00666372
// FUNCTION: fn_15218
int SK_GC_CLOAKINGEXCEED::GetDEFCnt(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DEFCntTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (DEFCntTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00666752
// FUNCTION: fn_15226
int SK_GC_CLOAKINGEXCEED::GetMoveHastPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* MoveHastPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (MoveHastPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_GC_CLOAKINGEXCEED::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x00666BC1
// FUNCTION: fn_15238
int SK_GC_HALLUCINATIONWALK::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		int hp = 0;
		int maxHP = 0;
		ch->GetParameterValue(VAR_HP, hp);
		ch->GetParameterValue(VAR_MAXHP, maxHP);
		int percent = GetReduceHPpercent(level);
		if ((double)hp <= percent / 100.0 * maxHP)
		{
			result = 2;
			return 0;
		}
	}
	return 1;
}

// OFFSET: 0x006667CE
// FUNCTION: fn_15227
int SK_GC_HALLUCINATIONWALK::GetPlusAVOIDamount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* PlusAVOIDamountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (PlusAVOIDamountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006665DE
// FUNCTION: fn_15223
int SK_GC_HALLUCINATIONWALK::GetImmuneMagicPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ImmuneMagicPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ImmuneMagicPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066665A
// FUNCTION: fn_15224
int SK_GC_HALLUCINATIONWALK::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00666A3A
// FUNCTION: fn_15232
int SK_GC_HALLUCINATIONWALK::GetReduceHPpercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceHPpercentTbl = (STRUCT_SK_INTVALUE*)GetInfo(10029);
	return (ReduceHPpercentTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_GC_HALLUCINATIONWALK::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x00666CC2
// FUNCTION: fn_15241
int SK_GC_ROLLINGCUTTER::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE && !((CPC*)ch)->IsRightWeaponItemClass(16, 24, 24))
	{
		result = 6;
		return 0;
	}
	return 1;
}

// OFFSET: 0x006661FE
// FUNCTION: fn_15215
int SK_GC_ROLLINGCUTTER::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EffectRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (EffectRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_GC_ROLLINGCUTTER::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x00666B36
// FUNCTION: fn_15236
int SK_GC_CROSSRIPPERSLASHER::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE && !((CPC*)ch)->IsRightWeaponItemClass(16, 24, 24))
	{
		result = 6;
		return 0;
	}
	if (ch->GetEffective(EFST_ROLLINGCUTTER, 0) == 0)
	{
		result = 23;
		return 0;
	}
	return 1;
}

// FOLDED: fn_15211
int SK_GC_CROSSRIPPERSLASHER::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// ICF twins of SK_GC_WEAPONCRUSH::IsSpellConditionGratify (one body at 0x5af049 in the base build; npcevent69)
// OFFSET: 0x00666B09
// FUNCTION: fn_15235
int SK_GC_COUNTERSLASH::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetEffective(EFST_WEAPONBLOCK_ON, 0) == 0)  // 0x666b09
	{
		result = 97;
		return 0;
	}
	return 1;
}
