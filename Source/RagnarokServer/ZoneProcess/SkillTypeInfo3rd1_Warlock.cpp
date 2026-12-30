// SkillTypeInfo3rd1_Warlock.obj: the Warlock's skills' value tables (read once from the skill script, tokens 10009...),
// cast conditions, the spell book table and a few splash attack callbacks (base build PDB). The cpSK_WL_X globals, the
// skills' Init and OnMsg (other units).

#include "AegisChanges.h"
#include "GameNames.h"
#include <math.h>
#include <stdlib.h>
#include <new>
#include <map>
#include <vector>
#include "PC.h"
#include "Actor.h"
#include "SkillTypeInfo2.h"
#include "MSG_TYPE.h"
#include "SkillTypeInfoMgr.h"
#include "Character.h"
#include "CharacterMgr.h"
#include "CInstantVar.h"
#include "MapRes.h"
#include "CMyPoint.h"
#include "SectionMgr.h"
#include "SKILLATTACK_MSG.h"
#include "ESTATE_SPELLBOOK.h"
#include "ESTATE_FROSTMISTY.h"
#include "CSKCastingApplyObjMgr.h"
#include "SKcastingTMvar.h"
#include "ZoneProcessStuff.h"
#include "ZoneEnums.h"
#include "Skills/SK_WL_CHAINLIGHTNING.h"
#include "Skills/SK_WL_CHAINLIGHTNING_ATK.h"
#include "Skills/SK_WL_COMET.h"
#include "Skills/SK_WL_EARTHSTRAIN.h"
#include "Skills/SK_WL_FREEZE_SP.h"
#include "Skills/SK_WL_FROSTMISTY.h"
#include "Skills/SK_WL_HELLINFERNO.h"
#include "Skills/SK_WL_JACKFROST.h"
#include "Skills/SK_WL_MARSHOFABYSS.h"
#include "Skills/SK_WL_RADIUS.h"
#include "Skills/SK_WL_READING_SB.h"
#include "Skills/SK_WL_RECOGNIZEDSPELL.h"
#include "Skills/SK_WL_RELEASE.h"
#include "Skills/SK_WL_SIENNAEXECRATE.h"
#include "Skills/SK_WL_SOULEXPANSION.h"
#include "Skills/SK_WL_STASIS.h"
#include "Skills/SK_WL_SUMMON.h"
#include "Skills/SK_WL_SUMMONBL.h"
#include "Skills/SK_WL_SUMMONFB.h"
#include "Skills/SK_WL_SUMMONSTONE.h"
#include "Skills/SK_WL_SUMMONWB.h"
#include "Skills/SK_WL_TETRAVORTEX.h"
#include "Skills/SK_WL_WHITEIMPRISON.h"
#include "Skills/SK_WL_CRIMSONROCK.h"
#include "Skills/SK_WL_DRAINLIFE.h"
#include "Skills/SK_WL_SUMMON_ATK_FIRE.h"
#include "Skills/SK_WL_SUMMON_ATK_GROUND.h"
#include "Skills/SK_WL_SUMMON_ATK_WATER.h"
#include "Skills/SK_WL_SUMMON_ATK_WIND.h"

using SKcastingTMvarStuff::CIdentity;
using SKcastingTMvarStuff::IDENTITY_SKILL;

void SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(CPC* const in_cpPlayer, int in_SKID, int in_ITID, int in_Count);
void SendPacket_ZC_NOTIFY_ACT(CCharacter* in_cpCharacter, unsigned long in_Src, unsigned long in_Dst,
	unsigned long in_Tick, int in_A, int in_B, int in_C, short in_D, unsigned char in_E, int in_F);

// ---- the spell book table (SK_WL_READING_SB) ----

namespace
{
// OFFSET: 0x0066C9AD
// FUNCTION: fn_15429
int MakeSpellBookTbl(int in_SKID, int in_Point)
{
	return (in_SKID << 16) ^ (in_Point & 0xffff);
}
}

// OFFSET: 0x0066AFF8
// FUNCTION: fn_15375
SK_WL_READING_SB::SK_WL_READING_SB()
{
	m_SpellBooks.insert(std::make_pair(0x182d, MakeSpellBookTbl(SKID_MG_FIREBOLT, 7)));
	m_SpellBooks.insert(std::make_pair(0x182e, MakeSpellBookTbl(SKID_MG_COLDBOLT, 7)));
	m_SpellBooks.insert(std::make_pair(0x182f, MakeSpellBookTbl(SKID_MG_LIGHTNINGBOLT, 7)));
	m_SpellBooks.insert(std::make_pair(0x1830, MakeSpellBookTbl(SKID_WZ_STORMGUST, 10)));
	m_SpellBooks.insert(std::make_pair(0x1831, MakeSpellBookTbl(SKID_WZ_VERMILION, 10)));
	m_SpellBooks.insert(std::make_pair(0x1832, MakeSpellBookTbl(SKID_WZ_METEOR, 10)));
	m_SpellBooks.insert(std::make_pair(0x1833, MakeSpellBookTbl(SKID_WL_COMET, 22)));
	m_SpellBooks.insert(std::make_pair(0x1834, MakeSpellBookTbl(SKID_WL_TETRAVORTEX, 22)));
	m_SpellBooks.insert(std::make_pair(0x1835, MakeSpellBookTbl(SKID_MG_THUNDERSTORM, 9)));
	m_SpellBooks.insert(std::make_pair(0x1836, MakeSpellBookTbl(SKID_WZ_JUPITEL, 9)));
	m_SpellBooks.insert(std::make_pair(0x1837, MakeSpellBookTbl(SKID_WZ_WATERBALL, 9)));
	m_SpellBooks.insert(std::make_pair(0x1838, MakeSpellBookTbl(SKID_WZ_HEAVENDRIVE, 9)));
	m_SpellBooks.insert(std::make_pair(0x1839, MakeSpellBookTbl(SKID_WZ_EARTHSPIKE, 8)));
	m_SpellBooks.insert(std::make_pair(0x183a, MakeSpellBookTbl(SKID_WL_EARTHSTRAIN, 12)));
	m_SpellBooks.insert(std::make_pair(0x183b, MakeSpellBookTbl(SKID_WL_CHAINLIGHTNING, 12)));
	m_SpellBooks.insert(std::make_pair(0x183c, MakeSpellBookTbl(SKID_WL_CRIMSONROCK, 12)));
	m_SpellBooks.insert(std::make_pair(0x183d, MakeSpellBookTbl(SKID_WL_DRAINLIFE, 8)));
}

// OFFSET: 0x0066C5A3
// FUNCTION: fn_15416
bool SK_WL_READING_SB::GetSKIDandPOINT(int in_Key, int& out_SKID, int& out_Point) const
{
	std::map<int, int>::const_iterator it = this->m_SpellBooks.find(in_Key);
	if (it == this->m_SpellBooks.end())
		return false;
	out_SKID = (it->second >> 16) & 0xffff;
	out_Point = it->second & 0xffff;
	return true;
}

// FOLDED: fn_03157
int SK_WL_READING_SB::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// ---- Release ----

// OFFSET: 0x0066B9FA
// FUNCTION: fn_15390
int SK_WL_RELEASE::GetEFST(CCharacter* in_cpPlayer) const
{
	for (int i = 0; i < 5; ++i)
	{
		if (in_cpPlayer->GetEffective(SK_WL_SUMMON::m_EFSTList[i], 0) > 0)
			return SK_WL_SUMMON::m_EFSTList[i];
	}
	return 0;
}

// OFFSET: 0x0066C814
// FUNCTION: fn_15423
int SK_WL_RELEASE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (!ch->IsActor())
		return 0;
	if (ESTATE_SPELLBOOK::GetRandomPreservationSKEfstID((CActor*)ch) != 0 || GetEFST(ch) > 0)
		return 1;
	result = 20;
	return 0;
}

// FOLDED: fn_15211
int SK_WL_RELEASE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// ---- Freeze SP ----

// OFFSET: 0x0066CAE7
// FUNCTION: fn_15432
int SK_WL_FREEZE_SP::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
		if (sender->GetType() == PC_TYPE)
		{
			if (sender->GetInstantVar(CInstantVar::PassivePreLV_WL_FREEZE_SP) > 0)
				((CActor*)sender)->ResetEffective(EFST_FREEZE_SP, 0);
			((CActor*)sender)->SetEffective(EFST_FREEZE_SP, 9999, GetReduceSPper10sec(skLevel), 0, 0, 0);
			sender->SetInstantVar(CInstantVar::PassivePreLV_WL_FREEZE_SP, skLevel);
		}
		break;
	case SM_RESET_SKILL:
		if (sender->GetType() == PC_TYPE)
		{
			if (sender->GetInstantVar(CInstantVar::PassivePreLV_WL_FREEZE_SP) > 0)
			{
				((CActor*)sender)->ResetEffective(EFST_FREEZE_SP, 0);
				sender->SetInstantVar(CInstantVar::PassivePreLV_WL_FREEZE_SP, 0);
			}
		}
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0066C385
// FUNCTION: fn_15412
int SK_WL_FREEZE_SP::GetMaxPreservationPoint(CPC* in_cpPlayer, int in_SKLevel) const
{
	int level = 0;
	int jobLevel = 0;
	in_cpPlayer->GetParameterValue(VAR_CLEVEL, level);
	in_cpPlayer->GetParameterValue(VAR_INT, jobLevel);
	return jobLevel / 10 + level / 10 + in_SKLevel * 4;
}

// OFFSET: 0x0066C4AB
// FUNCTION: fn_15414
int SK_WL_FREEZE_SP::GetReduceSPper10sec(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceSPper10secTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (ReduceSPper10secTbl)->value.GetValue(in_SKLevel - 1);
}

// ---- White Imprison ----

// OFFSET: 0x0066C943
// FUNCTION: fn_15428
int SK_WL_WHITEIMPRISON::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (target == NULL)
		return 0;
	int type = target->GetType();
	if (type == PC_TYPE)
	{
		if (ch != target && !target->IsTarget(ch, 0))
		{
			result = 11;
			return 0;
		}
	}
	else if (type == NPC_MOB_TYPE)
	{
		int value = 0;
		target->GetParameterValue(VAR_CLASS, value);
		if (value == 1 || !target->IsTarget(ch, 0))
		{
			result = 11;
			return 0;
		}
	}
	else
	{
		result = 11;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0066BFE2
// FUNCTION: fn_15403
int SK_WL_WHITEIMPRISON::GetLifeTM_when_targetISplayer_and_exclusionOneself(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTM_when_targetISplayer_and_exclusionOneselfTbl =
		(STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (LifeTM_when_targetISplayer_and_exclusionOneselfTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066D399
// FUNCTION: fn_15439
void SK_WL_WHITEIMPRISON::TimeOutProc_BODYSTATE_IMPRISON(CCharacter* in_cpCharacter, CCharacter* in_cpSource)
{
	// ASB6 0x5e532b: a factor of at least 100 percent, in whole hundreds
	const int factor = in_cpCharacter->m_asb6Fvar418(SKID_WL_WHITEIMPRISON) < 100 ? 100 :
		in_cpCharacter->m_asb6Fvar418(SKID_WL_WHITEIMPRISON);
	int level = in_cpCharacter->GetInstantVar(CInstantVar::WL_WHITEIMPRISON_SPELL_LEVEL);
	int time = level * (factor / 100) * 400;
	int spellActorAID = in_cpCharacter->GetInstantVar(CInstantVar::WL_WHITEIMPRISON_SPELL_SPELL_ACTORAID);
	COMMAND_QUEUE command;
	command.commandID = ATTACKED_IN;
	command.executionTime = timeGetTime();
	command.sender = spellActorAID;
	command.par1 = time;
	command.par2 = 1;
	in_cpCharacter->InsertCommand(&command);
	SendPacket_ZC_NOTIFY_ACT(in_cpCharacter, in_cpCharacter->GetAccountID(), in_cpCharacter->GetAccountID(),
		timeGetTime(), 0, 0, time, 1, 0, 0);
	in_cpCharacter->SetInstantVar(CInstantVar::WL_WHITEIMPRISON_SPELL_LEVEL, 0);
	in_cpCharacter->SetInstantVar(CInstantVar::WL_WHITEIMPRISON_SPELL_SPELL_ACTORAID, 0);
}

// OFFSET: 0x0066C9BE
// FUNCTION: fn_15430
int SK_WL_WHITEIMPRISON::ModifyDamageATKED(CCharacter* in_cpCharacter, CCharacter* in_cpAttacker, int& io_Damage,
	int in_SKID)
{
	int value = 0;
	in_cpCharacter->GetParameterValue(VAR_BODYSTATE, value);
	if (value == 8)
	{
		switch (in_SKID)
		{
		case SKID_MG_NAPALMBEAT:
		case SKID_MG_SOULSTRIKE:
		case SKID_HW_NAPALMVULCAN:
		case SKID_WL_SOULEXPANSION:
			CCharacterMgr::GetObj()->SendMsg((CCharacter*)NULL, in_cpCharacter, CM_TIME_BODYSTATE, 0, 0, 0, MSGpar::CVar());
			TimeOutProc_BODYSTATE_IMPRISON(in_cpCharacter, in_cpAttacker);  // 0x66ca14
			break;
		default:
			io_Damage = 0;
			break;
		}
	}
	return io_Damage;
}

// FOLDED: fn_03157
int SK_WL_WHITEIMPRISON::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// ---- Sienna Execrate ----

// OFFSET: 0x0066C858
// FUNCTION: fn_15424
int SK_WL_SIENNAEXECRATE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (target != NULL && target->IsTarget(ch, 0))
	{
		if (ch->GetType() == PC_TYPE && !((CActor*)ch)->IsExistItem(716, 2, true))
		{
			result = 7;
			return 0;
		}
		return 1;
	}
	result = 11;
	return 0;
}

// OFFSET: 0x0066B4A6
// FUNCTION: fn_15379
int SK_WL_SIENNAEXECRATE::GetApplyEFSTrange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyEFSTrangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyEFSTrangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066C5E9
// FUNCTION: fn_15417
int SK_WL_SIENNAEXECRATE::GetSTONECURSElifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* STONECURSElifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (STONECURSElifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_15211
int SK_WL_SIENNAEXECRATE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// ---- Radius ----

// OFFSET: 0x0066CBD0
// FUNCTION: fn_15433
int SK_WL_RADIUS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
		if (sender->GetType() == PC_TYPE)
		{
			int currentLevel = sender->GetInstantVar(CInstantVar::PassivePreLV_WL_RADIUS);
			if (currentLevel > 0)
			{
				((CActor*)sender)->FixedSKcastingTMPropertyPermillRemove(CIdentity(IDENTITY_SKILL, 2208));
				sender->UpdateParameterValue(VAR_PLUSATTRANGE, -GetAddSkillRange(currentLevel));
			}
			{
				SKcastingTMvarStuff::CItem* newItem = new (std::nothrow) SKcastingTMvarStuff::CItem(CIdentity(IDENTITY_SKILL, 2208),
					CSKCastingApplyObjMgr::GetObj()->GetApplyer(1), GetReduceSpellFixedCastingPercent(skLevel) * -10);
				((CActor*)sender)->FixedSKcastingTMPropertyPermillAdd(std::tr1::shared_ptr<SKcastingTMvarStuff::CItem>(newItem));
			}
			sender->UpdateParameterValue(VAR_PLUSATTRANGE, GetAddSkillRange(skLevel));
			sender->SetInstantVar(CInstantVar::PassivePreLV_WL_RADIUS, skLevel);
		}
		break;
	case SM_RESET_SKILL:
		if (sender->GetType() == PC_TYPE)
		{
			const int currentLevel = sender->GetInstantVar(CInstantVar::PassivePreLV_WL_RADIUS);
			if (currentLevel > 0)
			{
				((CActor*)sender)->FixedSKcastingTMPropertyPermillRemove(CIdentity(IDENTITY_SKILL, 2208));
				sender->UpdateParameterValue(VAR_PLUSATTRANGE, -GetAddSkillRange(currentLevel));
				sender->SetInstantVar(CInstantVar::PassivePreLV_WL_RADIUS, 0);
			}
		}
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0066B42A
// FUNCTION: fn_15378
int SK_WL_RADIUS::GetAddSkillRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* AddSkillRangeTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (AddSkillRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066C527
// FUNCTION: fn_15415
int SK_WL_RADIUS::GetReduceSpellFixedCastingPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceSpellCastingPercentTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (ReduceSpellCastingPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// ---- Stasis ----

// OFFSET: 0x0066C665
// FUNCTION: fn_15418
int SK_WL_STASIS::GetStaticLifeTimeByLevel(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* StaticLifeTimeByLevelTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (StaticLifeTimeByLevelTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066B522
// FUNCTION: fn_15380
int SK_WL_STASIS::GetApplyRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ApplyRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_WL_STASIS::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// ---- Comet ----

// OFFSET: 0x0066C798
// FUNCTION: fn_15422
int SK_WL_COMET::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (GetHelper((CPC*)ch, const_cast<SK_WL_COMET*>(this)->GetSPCost((short)level) / 2) == NULL
			&& !((CActor*)ch)->IsExistItem(716, 2, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_WL_COMET, 716, 2);
			result = 70;
			return 0;
		}
		return 1;
	}
	result = 10;
	return 0;
}

// OFFSET: 0x0066BAF7
// FUNCTION: fn_15393
CPC* SK_WL_COMET::GetHelper(CPC* in_cpCaster, int in_SPCost) const
{
	for (std::list<unsigned long>::iterator it = in_cpCaster->m_groupMember.begin();
		it != in_cpCaster->m_groupMember.end(); ++it)
	{
		CPC* member = (CPC*)CCharacterMgr::GetObj()->FindCharacter(*it, 0);
		if (member != NULL && member != in_cpCaster && !member->IsDeadState() && member->GetCategoryThirdJob() == JT_WARLOCK
			&& member->GetMapRes() == in_cpCaster->GetMapRes() && in_cpCaster->IsMyArea(member, 3)
			&& member->GetSP() >= in_SPCost)
			return member;
	}
	return NULL;
}

// OFFSET: 0x0066C110
// FUNCTION: fn_15406
int SK_WL_COMET::GetMATKPercentArea1(int in_SKLevel) const
{
	return GetATKPercent(in_SKLevel);
}

// OFFSET: 0x0066C119
// FUNCTION: fn_15407
int SK_WL_COMET::GetMATKPercentArea2(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* MATKPercentArea2Tbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (MATKPercentArea2Tbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066C195
// FUNCTION: fn_15408
int SK_WL_COMET::GetMATKPercentArea3(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* MATKPercentArea3Tbl = (STRUCT_SK_INTVALUE*)GetInfo(10028);
	return (MATKPercentArea3Tbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066C211
// FUNCTION: fn_15409
int SK_WL_COMET::GetMATKPercentArea4(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* MATKPercentArea4Tbl = (STRUCT_SK_INTVALUE*)GetInfo(10029);
	return (MATKPercentArea4Tbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066C0DA
// FUNCTION: fn_15405
int SK_WL_COMET::GetMATKPercent(int in_SKLevel, int in_Area) const
{
	if (in_Area == 1)
		return this->GetMATKPercentArea1(in_SKLevel);
	if (in_Area == 2)
		return this->GetMATKPercentArea2(in_SKLevel);
	if (in_Area == 3)
		return this->GetMATKPercentArea3(in_SKLevel);
	return this->GetMATKPercentArea4(in_SKLevel);
}

// FOLDED: fn_03159
int SK_WL_COMET::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int spCost, int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		skilldata.xPos = ((__int64*)postionData)[0];
		skilldata.yPos = ((__int64*)postionData)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// ---- Chain Lightning ----

// OFFSET: 0x0066C714
// FUNCTION: fn_15420
int SK_WL_CHAINLIGHTNING::GetTransitionATKNum(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* TransitionATKNumTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (TransitionATKNumTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_15211
int SK_WL_CHAINLIGHTNING::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x0066D1F2
// FUNCTION: fn_15438
CCharacter* SK_WL_CHAINLIGHTNING_ATK::SelectTarget(CPC* in_cpCaster, CCharacter* in_cpTarget)
{
	int lastX = in_cpCaster->m_pathInfo.m_moveInfo.xPos;
	int lastY = in_cpCaster->m_pathInfo.m_moveInfo.yPos;
	int x = 0;
	int y = 0;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, x);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, y);
	std::vector<CActor*> candidates;
	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	CMapRes* mapRes = in_cpCaster->GetMapRes();
	if (mapRes == NULL)
		return NULL;
	mapRes->m_sectionMgr.GetNeighborhoodSections(x, y, 3, &sections);
	for (int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* section = sections.section[i];
		if (section == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end(); ++it)
		{
			CCharacter* other = *it;
			if (other == NULL || in_cpTarget == other || in_cpCaster == other)
				continue;
			if (!other->IsTarget(in_cpCaster, 0) || !other->IsActor())
				continue;
			int otherX = 0;
			int otherY = 0;
			other->GetParameterValue(VAR_CURXPOS, otherX);
			other->GetParameterValue(VAR_CURYPOS, otherY);
			if (abs(x - otherX) > 3 || abs(y - otherY) > 3 || abs(lastX - otherX) >= 15 || abs(lastY - otherY) >= 15)
				continue;
			candidates.push_back(static_cast<CActor*>(other));
		}
	}
	int count = (int)candidates.size();
	if (count <= 0)
		return NULL;
	return candidates[GetServerRandom(0, 20000) % count];
}

// FOLDED: fn_08093
int SK_WL_CHAINLIGHTNING_ATK::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int targetID,
	int spCost, MSGpar::CVar par4)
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
			(int)&skilldata, par4);
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}

// ---- Tetra Vortex ----

// OFFSET: 0x0066C6E1
// FUNCTION: fn_15419
int SK_WL_TETRAVORTEX::GetSplashRange(int in_SKLevel) const
{
	int range;
	if (in_SKLevel == 6 || in_SKLevel == 7)
		return 1;
	else if (in_SKLevel == 8 || in_SKLevel == 9)
		range = 2;
	else if (in_SKLevel == 10)
		range = 3;
	else
		return 0;
	return range;
}

// OFFSET: 0x0066C8F4
// FUNCTION: fn_15427
int SK_WL_TETRAVORTEX::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	int count = 0;
	for (int i = 0; i < 5; ++i)
	{
		unsigned int effective = ch->GetEffective(SK_WL_SUMMON::m_EFSTList[i], 0);
		if (((effective >> 2) & 0xf) > 0)
		{
			const int property = effective & 3;
			if (property >= 0 && property <= 3)
				++count;
		}
	}
	if (count < 4)
	{
		result = 23;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0066CDD5
// FUNCTION: fn_15434
int SK_WL_TETRAVORTEX::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int targetID,
	int spCost, MSGpar::CVar par4)
{
	if (MsgID != SM_USE_SKILL)
	{
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		return 0;
	}
	if (sender->GetType() == PC_TYPE)
	{
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = SKID;
		skilldata.skLevel = skLevel;
		skilldata.spCost = spCost;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, SKID, targetID,
			(int)&skilldata, MSGpar::CVar());
	}
	else
	{
		// what CNPC::OnThirdJobSkillToCharacter reads
		MSG_TYPE4_FIVEDWORD data = { 0, 0, 0, spCost, skLevel };
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, SKID, targetID,
			(int)&data, MSGpar::CVar());
	}
	return 0;
}

// ---- Earth Strain ----

int SK_WL_EARTHSTRAIN::GetMaxMoveCellCnt(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* MaxMoveCellCntTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (MaxMoveCellCntTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066B696
// FUNCTION: fn_15383
int SK_WL_EARTHSTRAIN::GetContinueAtkCnt(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ContinueAtkCntTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (ContinueAtkCntTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00468401
// FUNCTION: fn_03016
int SK_WL_EARTHSTRAIN::GetDirection(const CMyPoint& in_Pos, const CMyPoint& in_Target) const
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

// OFFSET: 0x0066CA28
// FUNCTION: fn_15431
int SK_WL_EARTHSTRAIN::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int spCost, int postionData, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		// ASB6 0x5e5d9b: monsters use it as a ground skill
		if (sender->GetType() == PC_TYPE)
		{
			MSG_TYPE_SKILLDATA skilldata;
			skilldata.SKID = SKID;
			skilldata.skLevel = skLevel;
			skilldata.spCost = spCost;
			skilldata.xPos = ((__int64*)postionData)[0];
			skilldata.yPos = ((__int64*)postionData)[1];
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, SKID, 0, (int)&skilldata,
				MSGpar::CVar());
		}
		else
		{
			MSG_TYPE5_SIXDWORD ground = { 0, 0, 0, 0, 0, skLevel };
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE, SKID_WL_EARTHSTRAIN, 0, (int)&ground,
				MSGpar::CVar());
		}
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, spCost, postionData, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15421
void SK_WL_EARTHSTRAIN::Init()
{
	m_GNDRange = 0;
}

// ---- Soul Expansion, Frost Misty, Jack Frost ----

// OFFSET: 0x0066B886
// FUNCTION: fn_15387
int SK_WL_SOULEXPANSION::GetDamageRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DamageRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (DamageRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_15211
int SK_WL_SOULEXPANSION::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x0066B78E
// FUNCTION: fn_15385
int SK_WL_FROSTMISTY::GetDamageRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DamageRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (DamageRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066B712
// FUNCTION: fn_15384
int SK_WL_FROSTMISTY::GetContinueAtkCnt(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ContinueAtkCntTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (ContinueAtkCntTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066CE87
// FUNCTION: fn_15435
bool SK_WL_FROSTMISTY::OperationSplashAttack(int in_SKLevel, CCharacter* in_cpCaster, CCharacter* in_cpTarget,
	SKILLATTACK_MSG& io_Msg)
{
	static SK_WL_FROSTMISTY* cpSK_WL_FROSTMISTY = (SK_WL_FROSTMISTY*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_FROSTMISTY);
	if (in_cpTarget->IsTarget(in_cpCaster, 0))
	{
		struct SplashLocal { int value; CMyPoint pos; } local;
		local.pos.m_x = 0;
		local.pos.m_y = 0;
		in_cpTarget->GetParameterValue(VAR_CURXPOS, local.pos.m_x);
		in_cpTarget->GetParameterValue(VAR_CURYPOS, local.pos.m_y);
		CMapRes* mapRes = in_cpCaster->GetMapRes();
		if (mapRes != NULL)
		{
			if (io_Msg.m_Kind == 1 && !mapRes->IsDirectPath(io_Msg.m_Cell1, io_Msg.m_Cell2, local.pos.m_x, local.pos.m_y, 0))
				return false;
			if (((CActor*)in_cpTarget)->GetEffective(EFST_FROSTMISTY, 0) != 0)
				return false;
			if (((CActor*)in_cpTarget)->GetEffective(EFST_ONAIR, 0) != 0)  // 0x66cf40
				return false;
			local.value = 0;
			in_cpTarget->GetParameterValue(VAR_ISMAGICIMMUNE, local.value);
			if (local.value == 0)
			{
				if (GetServerRandom(0, 20000) % 100 < (in_SKLevel + 5) * 5)
					((CActor*)in_cpTarget)->SetEffective(EFST_FROSTMISTY, ESTATE_FROSTMISTY::GetDefaultLifeTM(in_cpTarget),
						in_SKLevel, 0, 0, 0);
			}
			io_Msg.m_HitCount = (short)cpSK_WL_FROSTMISTY->GetContinueAtkCnt(in_SKLevel);
			io_Msg.m_Flag = 1;
			return true;
		}
	}
	return false;
}

// FOLDED: fn_03157
int SK_WL_FROSTMISTY::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x0066B80A
// FUNCTION: fn_15386
int SK_WL_JACKFROST::GetDamageRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DamageRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (DamageRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066BA7B
// FUNCTION: fn_15392
int SK_WL_JACKFROST::GetFREEZINGtime(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* FREEZINGtimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (FREEZINGtimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066D00D
// FUNCTION: fn_15436
bool SK_WL_JACKFROST::OperationSplashAttackCheckup(CCharacter* in_cpCaster, CCharacter* in_cpTarget,  // 0x66d00d: the caster is first
	SKILLATTACK_MSG& io_Msg, __int64& out_Damage)
{
	static SK_WL_JACKFROST* cpSK_WL_JACKFROST = (SK_WL_JACKFROST*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_JACKFROST);
	if (!in_cpTarget->IsTarget(in_cpCaster, 0))
		return false;
	int baseLevel = 0;
	in_cpCaster->GetParameterValue(VAR_CLEVEL, baseLevel);
	if (((CActor*)in_cpTarget)->GetEffective(EFST_FROSTMISTY, 0) != 0)
		out_Damage = (__int64)((io_Msg.m_SKLevel * 300 + 1000) * (baseLevel / 100.0));
	else
		out_Damage = (__int64)(((io_Msg.m_SKLevel + 5) * 100) * (baseLevel / 150.0));
	if (((CActor*)in_cpCaster)->GetEffective(EFST_WATER_INSIGNIA, 0) == 3)
		out_Damage += 25;
	io_Msg.m_HitCount = 5;
	io_Msg.m_Flag = 1;
	return true;
}

// OFFSET: 0x0066D13A
// FUNCTION: fn_15437
void SK_WL_JACKFROST::OperationSplashAttackComplete(int in_SKLevel, CCharacter* in_cpCaster, CCharacter* in_cpTarget)
{
	static SK_WL_JACKFROST* cpSK_WL_JACKFROST = (SK_WL_JACKFROST*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_JACKFROST);
	if (in_cpCaster->IsActor())
	{
		int delay = in_cpCaster->GetType() == PC_TYPE ? ((CPC*)in_cpCaster)->GetAttackMotionTime() + 20 : 11;
		((CActor*)in_cpCaster)->SetHandicapState(BODY_FREEZING, in_cpTarget, 2000, delay, cpSK_WL_JACKFROST->GetFREEZINGtime(in_SKLevel),
			1, 0);
	}
}

// FOLDED: fn_03157
int SK_WL_JACKFROST::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// ---- Marsh of Abyss, Recognized Spell, Hell Inferno ----

// OFFSET: 0x0066C3CE
// FUNCTION: fn_15413
int SK_WL_MARSHOFABYSS::GetMoveSlowPercent(int in_SKLevel)
{
	static SK_WL_MARSHOFABYSS* cpSK_WL_MARSHOFABYSS = (SK_WL_MARSHOFABYSS*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_MARSHOFABYSS);
	static STRUCT_SK_INTVALUE* MoveSlowPercentTbl = (STRUCT_SK_INTVALUE*)cpSK_WL_MARSHOFABYSS->GetInfo(10009);
	if (in_SKLevel < 1 || in_SKLevel > 10)
		return 0;
	return (int)(float)(MoveSlowPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_15211
int SK_WL_MARSHOFABYSS::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x0066C05E
// FUNCTION: fn_15404
int SK_WL_RECOGNIZEDSPELL::GetLiveTime(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LiveTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LiveTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_03157
int SK_WL_RECOGNIZEDSPELL::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x0066B61A
// FUNCTION: fn_15382
int SK_WL_HELLINFERNO::GetBURNNINGSuccessPermil(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* BURNNINGSuccessPermilTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (BURNNINGSuccessPermilTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066B59E
// FUNCTION: fn_15381
int SK_WL_HELLINFERNO::GetBURNNINGLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* BURNNINGLifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (BURNNINGLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_15211
int SK_WL_HELLINFERNO::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// ---- the summon skills ----

// OFFSET: 0x0066BA32
// FUNCTION: fn_15391
int SK_WL_SUMMON::GetEmptyEFST(CCharacter* in_cpPlayer, int in_SKLevel)
{
	int used = 0;
	int empty = 0;
	for (int i = 0; i < 5; ++i)
	{
		if (in_cpPlayer->GetEffective(m_EFSTList[i], 0) > 0)
			++used;
		else
			empty = m_EFSTList[i];
	}
	if (used >= GetMaxSummonNum(in_SKLevel))
		return 0;
	return empty;
}

// OFFSET: 0x0066C8B4
// FUNCTION: fn_15425
int SK_WL_SUMMON::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (GetEmptyEFST(ch, level) <= 0)
	{
		result = 19;
		return 0;
	}
	return 1;
}

// FOLDED: fn_03157
int SK_WL_SUMMON::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// OFFSET: 0x0066BC01
// FUNCTION: fn_15395
int SK_WL_SUMMONFB::GetLifeSupportSPCost(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* LifeSupportSPCostTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (LifeSupportSPCostTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066BDF1
// FUNCTION: fn_15399
int SK_WL_SUMMONFB::GetLifeTM(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066BB85
// FUNCTION: fn_15394
int SK_WL_SUMMONBL::GetLifeSupportSPCost(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* LifeSupportSPCostTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (LifeSupportSPCostTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066BD75
// FUNCTION: fn_15398
int SK_WL_SUMMONBL::GetLifeTM(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066BCF9
// FUNCTION: fn_15397
int SK_WL_SUMMONWB::GetLifeSupportSPCost(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* LifeSupportSPCostTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (LifeSupportSPCostTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066BEE9
// FUNCTION: fn_15401
int SK_WL_SUMMONWB::GetLifeTM(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066BC7D
// FUNCTION: fn_15396
int SK_WL_SUMMONSTONE::GetLifeSupportSPCost(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* LifeSupportSPCostTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (LifeSupportSPCostTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066BE6D
// FUNCTION: fn_15400
int SK_WL_SUMMONSTONE::GetLifeTM(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_15211
int SK_WL_DRAINLIFE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// FOLDED: fn_15211
int SK_WL_CRIMSONROCK::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// FOLDED: fn_15211
int SK_WL_SUMMON_ATK_FIRE::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// FOLDED: fn_15211
int SK_WL_SUMMON_ATK_WIND::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// FOLDED: fn_15211
int SK_WL_SUMMON_ATK_WATER::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// FOLDED: fn_15211
int SK_WL_SUMMON_ATK_GROUND::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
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

// the summon effects (linker/CIL.obj, the base build's values)
int SK_WL_SUMMON::m_EFSTList[5] = { 363, 364, 365, 366, 367 };
