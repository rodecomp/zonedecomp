// SkillTypeInfo3rd1_sun.obj: the Rune Knight's dragon skills and the Ranger's warg skills (base build PDB).

#include "../shared/AegisChanges.h"
#include "GameNames.h"
#include "PC.h"
#include "SkillTypeInfo2.h"
#include "SkillID.h"
#include "CharacterMgr.h"
#include "Character.h"
#include "PCStuff.h"
#include "MSG_TYPE.h"
#include "ZoneEnums.h"
#include "SkillTypeInfoMgr.h"
#include "Skills/SK_RK_FIGHTINGSPIRIT.h"
#include "Skills/SK_RK_DRAGONTRAINING.h"
#include "Skills/SK_RK_DRAGONHOWLING.h"
#include "Skills/SK_RA_WUGDASH.h"
#include "Skills/SK_RA_WUGBITE.h"
#include "Skills/SK_RA_TOOTHOFWUG.h"

// OFFSET: 0x0066AF5C
// FUNCTION: fn_15374
int SK_RK_DRAGONTRAINING::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID,
	int par3, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	case SM_RESET_SKILL:
	{
		sender->UpdateParameterValue(VAR_ASPD, 0);
		if (DragonStuff::IsMount(sender->GetEffectState(), DragonStuff::KINDMASK_ALL))
		{
			STRUCT_SK_INTVALUE* tbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
			int value = MsgID == SM_RESET_SKILL ? 0 : (tbl)->value.GetValue(skLevel - 1);
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_INCCARRY, 0, 0, value * 10, MSGpar::CVar());
		}
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0066AF37
// FUNCTION: fn_15373
int SK_RK_DRAGONHOWLING::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level,
	int& result) const
{
	return DragonStuff::IsMount(ch->GetEffectState(), DragonStuff::KINDMASK_ALL) ? 1 : 0;
}

// OFFSET: 0x0066AF1F
// FUNCTION: fn_15372
int SK_RA_WUGDASH::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	return ((unsigned int)ch->GetEffectState() >> 21) & 1;
}

// OFFSET: 0x0066AEE5
// FUNCTION: fn_15371
int SK_RA_WUGBITE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (target == NULL)
		return 0;
	if (!(ch->GetEffectState() & EFFECTSTATE_WUG))
		return 0;
	if (ch->IsDirectPath(target, 1))
		return 1;
	return 0;
}

// OFFSET: 0x0066AE1C
// FUNCTION: fn_15370
int SK_RA_TOOTHOFWUG::GetPlusATKAmount(int in_SKLevel)
{
	static SK_RA_TOOTHOFWUG* cpSK_RA_TOOTHOFWUG = (SK_RA_TOOTHOFWUG*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RA_TOOTHOFWUG);
	static STRUCT_SK_INTVALUE* PlusATKAmountTbl = (STRUCT_SK_INTVALUE*)cpSK_RA_TOOTHOFWUG->GetInfo(10009);
	return (PlusATKAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066AB94
// FUNCTION: fn_15363
int SK_RK_FIGHTINGSPIRIT::GetLifeTM(int in_SKLevel) const  // 0x66ab94, name ours
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}
