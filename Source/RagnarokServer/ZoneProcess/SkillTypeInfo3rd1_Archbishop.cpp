// SkillTypeInfo3rd1_Archbishop.obj: the Archbishop's skills' cast conditions, messages and value tables (base build PDB). The getters are generated from the

#include <vector>
#include "PC.h"
#include "Actor.h"
#include "SkillTypeInfo2.h"
#include "Character.h"
#include "CharacterMgr.h"
#include "CInstantVar.h"
#include "IVItItem.h"
#include "ITP.h"
#include "ITPMgr.h"
#include "MapRes.h"
#include "MSG_TYPE.h"
#include "SectionMgr.h"
#include "Skill.h"
#include "ZoneProcessStuff.h"
#include "ZoneEnums.h"
#include "Skills/SK_AB_ADORAMUS.h"
#include "Skills/SK_AB_ANCILLA.h"
#include "Skills/SK_AB_CANTO.h"
#include "Skills/SK_AB_CHEAL.h"
#include "Skills/SK_AB_CLEARANCE.h"
#include "Skills/SK_AB_CLEMENTIA.h"
#include "Skills/SK_AB_DUPLELIGHT.h"
#include "Skills/SK_AB_DUPLELIGHT_MAGIC.h"
#include "Skills/SK_AB_DUPLELIGHT_MELEE.h"
#include "Skills/SK_AB_EPICLESIS.h"
#include "Skills/SK_AB_EUCHARISTICA.h"
#include "Skills/SK_AB_EXPIATIO.h"
#include "Skills/SK_AB_HIGHNESSHEAL.h"
#include "Skills/SK_AB_LAUDAAGNUS.h"
#include "Skills/SK_AB_LAUDARAMUS.h"
#include "Skills/SK_AB_ORATIO.h"
#include "Skills/SK_AB_PRAEFATIO.h"
#include "Skills/SK_AB_RENOVATIO.h"
#include "Skills/SK_AB_SECRAMENT.h"
#include "Skills/SK_AB_SILENTIUM.h"
#include "Skills/SK_SC_CHAOSPANIC.h"

#include "MyRect.h"
#include "SkillTypeInfoMgr.h"
#include "Skills/SK_AL_HEAL.h"
#include "Skills/SK_SC_MAELSTROM.h"
#include "Skills/SK_GN_FIRE_EXPANSION_TEAR_GAS.h"
#include "Skills/SK_GN_FIRE_EXPANSION_SMOKE_POWDER.h"
#include "Skills/SK_GN_DEMONIC_FIRE.h"
void SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(CPC* const in_cpPlayer, int in_SKID, int in_ITID, int in_Count);


// OFFSET: 0x00665DA4
// FUNCTION: fn_15204
int SK_AB_CLEMENTIA::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE && ((CPC*)ch)->m_pcSkill.GetSkillLevel(SKID_AL_BLESSING, 0) > 0)
		return 1;
	result = 10;
	return 0;
}

// OFFSET: 0x00665CC3
// FUNCTION: fn_15201
int SK_AB_CANTO::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE && ((CPC*)ch)->m_pcSkill.GetSkillLevel(SKID_AL_INCAGI, 0) > 0)
		return 1;
	result = 10;
	return 0;
}

// FOLDED: fn_15202
int SK_AB_HIGHNESSHEAL::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (((CPC*)ch)->m_pcSkill.GetSkillLevel(SKID_AL_HEAL, 0) <= 0)
		{
			result = 16;
			return 0;
		}
		return 1;
	}
	result = 10;
	return 0;
}

// OFFSET: 0x006660A1
// FUNCTION: fn_15213
int SK_AB_HIGHNESSHEAL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		static SK_AL_HEAL* cpSK_AL_HEAL = (SK_AL_HEAL*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_AL_HEAL);
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = cpSK_AL_HEAL->GetHealPercent(10);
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

// OFFSET: 0x00664F1F
// FUNCTION: fn_15174
float SK_AB_HIGHNESSHEAL::GetHealPercent(int in_SKLevel)
{
	static SK_AB_HIGHNESSHEAL* cpSK_AB_HIGHNESSHEAL = (SK_AB_HIGHNESSHEAL*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_AB_HIGHNESSHEAL);
	static STRUCT_SK_INTVALUE* HealPercentTbl = (STRUCT_SK_INTVALUE*)cpSK_AB_HIGHNESSHEAL->GetInfo(10009);
	return (float)(HealPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006659AF
// FUNCTION: fn_15196
bool SK_AB_EPICLESIS::IsDUPLICATE(CPC* in_cpPC, const CMyRect& in_Rect) const
{
	int range = const_cast<SK_AB_EPICLESIS*>(this)->GetGNDRange(1);
	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	int centerY = in_Rect.m_height / 2 + in_Rect.m_y;
	int centerX = in_Rect.m_width / 2 + in_Rect.m_x;
	in_cpPC->GetMapRes()->m_sectionMgr.GetNeighborhoodSections(centerX, centerY, range, &sections);
	int skid;
	for (int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* section = sections.section[i];
		if (section == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end(); ++it)
		{
			CCharacter* other = *it;
			if (other != NULL && other->GetType() == SKILL_TYPE)
			{
				skid = 0;
				if (other->GetParameterValue(VAR_JOB, skid) && skid == SKID_NPC_DARKBREATH)
				{
					CSkill* skill = (CSkill*)other;
					CMyRect rect(skill->GetxPos() - range, skill->GetyPos() - range, range * 2, range * 2);
					if (in_Rect.IsIntersection(rect))
						return true;
				}
			}
		}
	}
	return false;
}

// OFFSET: 0x00665E3A
// FUNCTION: fn_15206
int SK_AB_EPICLESIS::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (!((CActor*)ch)->IsExistItem(0x302d, 1, true))
		{
			result = 14;
			return 0;
		}
		if (!((CActor*)ch)->IsExistItem(0x20b, 1, true))
		{
			result = 13;
			return 0;
		}
		return 1;
	}
	result = 10;
	return 0;
}

// OFFSET: 0x00665ED6
// FUNCTION: fn_15208
int SK_AB_SECRAMENT::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (target == NULL)
		return 0;
	if (ch != target && target->IsTarget(ch, 0))
	{
		result = 11;
		return 0;
	}
	return 1;
}

// OFFSET: 0x00665EA5
// FUNCTION: fn_15207
int SK_AB_EXPIATIO::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (target != NULL)
	{
		if (ch == target || !target->IsTarget(ch, 0))
			return 1;
	}
	result = 11;
	return 0;
}

// OFFSET: 0x00665AAA
// FUNCTION: fn_15197
std::pair<bool, int> SK_AB_ANCILLA::IsSpellConditionGratify2nd(CCharacter* ch, CCharacter* target, const int level,
	const int par) const
{
	int value = 0;
	ch->GetParameterValue(VAR_SP, value);
	if (value < par)
		return std::pair<bool, int>(false, 1);
	int result = 10;
	if (!IsSpellConditionGratify(ch, target, level, result))
		return std::pair<bool, int>(false, result);
	return std::pair<bool, int>(true, 0);
}

// OFFSET: 0x00665C5E
// FUNCTION: fn_15200
int SK_AB_ANCILLA::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != PC_TYPE)
	{
		result = 10;
		return 0;
	}
	if (((CPC*)ch)->GetItemCount(0x302d) >= 3)
	{
		result = 12;
		return 0;
	}
	if (!((CActor*)ch)->IsExistItem(0x2cd, 1, true))
	{
		result = 8;
		return 0;
	}
	return 1;
}

// OFFSET: 0x00664D4C
// FUNCTION: fn_15172
CPC* SK_AB_ADORAMUS::GetHELPERPtr(CPC* in_cpPC, int in_Level)
{
	int x = 0;
	int y = 0;
	in_cpPC->GetParameterValue(VAR_CURXPOS, x);
	in_cpPC->GetParameterValue(VAR_CURYPOS, y);
	CMapRes* mapRes = in_cpPC->GetMapRes();
	if (mapRes != NULL)
	{
		NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
		mapRes->m_sectionMgr.GetNeighborhoodSections(x, y, 1, &sections);
		for (int i = 0; i < 4; ++i)
		{
			std::vector<CCharacter*>* section = sections.section[i];
			if (section == NULL)
				continue;
			for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end(); ++it)
			{
				CCharacter* other = *it;
				if (other == NULL || other->GetType() != PC_TYPE || other == in_cpPC)
					continue;
				int job = CPC::GetCategorySecondJob(((CPC*)other)->m_characterInfo.job);
				if (job == JT_ACOLYTE || job == JT_ACOLYTE_H || job == JT_PRIEST || job == JT_PRIEST_H || job == JT_MONK || job == JT_MONK_H)
				{
					int otherX = 0;
					int otherY = 0;
					other->GetParameterValue(VAR_CURXPOS, otherX);
					other->GetParameterValue(VAR_CURYPOS, otherY);
					if (abs(x - otherX) <= 1 && abs(y - otherY) <= 1)
					{
						int level = 0;
						other->GetParameterValue(VAR_SP, level);
						if (level >= in_Level)
							return (CPC*)other;
					}
				}
			}
		}
	}
	return NULL;
}

// OFFSET: 0x00665F48
// FUNCTION: fn_15210
int SK_AB_ADORAMUS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		return GetSPCost(skLevel);
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00665B9E
// FUNCTION: fn_15199
int SK_AB_ADORAMUS::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != PC_TYPE)
	{
		result = 10;
		return 0;
	}
	int need = level * 2;
	CPC* helper = GetHELPERPtr((CPC*)ch, need);
	if (helper != NULL && !helper->IsDeadState())
		return 1;
	if (!((CActor*)ch)->IsExistItem(0x2cd, 1, true))
	{
		SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_AB_ADORAMUS, 0x2cd, 1);
		result = 70;
		return 0;
	}
	int baseLevel = 0;
	ch->GetParameterValue(VAR_SP, baseLevel);
	if (baseLevel < level * 2 + g_skillTypeInfoMgr.SendMsg(NULL, SKID_AB_ADORAMUS, SM_GETINFO_SKILL, level, 0, 0, MSGpar::CVar()))
	{
		result = 1;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0046E5DF
// FUNCTION: fn_03225
int SK_AB_EUCHARISTICA::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID,
	int par3, MSGpar::CVar par4)
{
	return 0;  // 0x46e5df: ASB7's does nothing
	switch (MsgID)
	{
	case SM_USE_SKILL:
		if (sender->GetType() == PC_TYPE)
		{
			CActor* actor = (CActor*)sender;
			int count = sender->GetInstantVar((CInstantVar::enumVAR)0);
			if (count > 0)
			{
				actor->UpdateResistByProperty(PROPERTY_UNDEAD, -GetResistProperty(count));
				actor->UpdateResistByProperty(PROPERTY_DARKNESS, -GetResistProperty(count));
			}
			actor->UpdateResistByProperty(PROPERTY_UNDEAD, GetResistProperty(skLevel));
			actor->UpdateResistByProperty(PROPERTY_DARKNESS, GetResistProperty(skLevel));
			sender->SetInstantVar((CInstantVar::enumVAR)0, skLevel);
		}
		break;
	case SM_RESET_SKILL:
		if (sender->GetType() == PC_TYPE)
		{
			CActor* actor = (CActor*)sender;
			int count = sender->GetInstantVar((CInstantVar::enumVAR)0);
			if (count > 0)
			{
				actor->UpdateResistByProperty(PROPERTY_UNDEAD, -GetResistProperty(count));
				actor->UpdateResistByProperty(PROPERTY_DARKNESS, -GetResistProperty(count));
				sender->SetInstantVar((CInstantVar::enumVAR)0, 0);
			}
		}
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00665D42
// FUNCTION: fn_15203
int SK_AB_CLEARANCE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (target == NULL)
		return 0;
	if (target->GetType() == PC_TYPE)
	{
		if (ch->GetType() != PC_TYPE || (!((CPC*)ch)->IsMyPartyMember(target->GetAccountID()) && ch != target))
		{
			result = 11;
			return 0;
		}
	}
	else if (target->GetType() != NPC_MOB_TYPE)
	{
		result = 11;
		return 0;
	}
	return 1;
}

// OFFSET: 0x006647F8
// FUNCTION: fn_15161
int SK_AB_CLEMENTIA::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EffectLengthTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (EffectLengthTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00665168
// FUNCTION: fn_15178
int SK_AB_CLEMENTIA::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00664700
// FUNCTION: fn_15159
int SK_AB_CANTO::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EffectLengthTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (EffectLengthTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006650EC
// FUNCTION: fn_15177
int SK_AB_CANTO::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066477C
// FUNCTION: fn_15160
int SK_AB_CHEAL::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EffectLengthTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (EffectLengthTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00665450
// FUNCTION: fn_15184
int SK_AB_PRAEFATIO::GetLifeTime(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (LifeTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00664BD8
// FUNCTION: fn_15169
int SK_AB_PRAEFATIO::GetDefenceNum(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DefenceNumTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (DefenceNumTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00664C54
// FUNCTION: fn_15170
int SK_AB_PRAEFATIO::GetDefencePercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DefencePercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (DefencePercentTbl)->value.GetValue(in_SKLevel - 1);
}

// the base build keeps this Init under SK_SC_CHAOSPANIC's name (ICF with the identical Init of another skill)
// FOLDED: fn_15195
void SK_SC_CHAOSPANIC::Init()
{
	m_GNDRange = 2;
}

// OFFSET: 0x00665640
// FUNCTION: fn_15188
int SK_AB_EPICLESIS::GetMAXHPPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* MAXHPPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10029);
	return (MAXHPPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006657B4
// FUNCTION: fn_15191
int SK_AB_EPICLESIS::GetRecoverySPpercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* RecovertySPMountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (RecovertySPMountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006656BC
// FUNCTION: fn_15189
int SK_AB_EPICLESIS::GetRecoveryHPpercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* RecovertyHPMountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (RecovertyHPMountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00665260
// FUNCTION: fn_15180
int SK_AB_EPICLESIS::GetLifeTime(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006654CC
// FUNCTION: fn_15185
int SK_AB_RENOVATIO::GetLifeTime(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (LifeTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_02895
int SK_AB_RENOVATIO::GetApplyRange(int in_SKLevel) const  // 0x46484d, name ours
{
	return GetData(0x272c, in_SKLevel);
}

// OFFSET: 0x00664EA3
// FUNCTION: fn_15173
int SK_AB_RENOVATIO::GetHPRecoveryPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* HPRecoveryAmountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (HPRecoveryAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00665548
// FUNCTION: fn_15186
int SK_AB_SECRAMENT::GetLifeTime(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00664CD0
// FUNCTION: fn_15171
int SK_AB_SECRAMENT::GetFixedCastingReducePercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* FixedCastingReducePercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (FixedCastingReducePercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006652DC
// FUNCTION: fn_15181
int SK_AB_EXPIATIO::GetLifeTime(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTimeTbl)->value.GetValue(in_SKLevel - 1);
}

int SK_AB_EXPIATIO::GetIgnoreDEFPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* IgnoreDEFPercentTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (IgnoreDEFPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_02895
int SK_AB_EXPIATIO::GetIgnoreMDEFPercent(int in_SKLevel) const
{
	return this->GetData(0x272c, in_SKLevel);
}

// OFFSET: 0x00664AE0
// FUNCTION: fn_15167
int SK_AB_LAUDAAGNUS::GetDeBuffApplyPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DeBuffApplyPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (DeBuffApplyPercentTbl)->value.GetValue(in_SKLevel - 1);
}

int SK_AB_LAUDAAGNUS::GetVITplusTime(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* VITplusTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (VITplusTimeTbl)->value.GetValue(in_SKLevel - 1);
}

int SK_AB_LAUDAAGNUS::GetVITplusValue(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* VITplusValueTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (VITplusValueTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00664B5C
// FUNCTION: fn_15168
int SK_AB_LAUDARAMUS::GetDeBuffApplyPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DeBuffApplyPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (DeBuffApplyPercentTbl)->value.GetValue(in_SKLevel - 1);
}

int SK_AB_LAUDARAMUS::GetLUKplusTime(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LUKplusTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (LUKplusTimeTbl)->value.GetValue(in_SKLevel - 1);
}

int SK_AB_LAUDARAMUS::GetLUKplusValue(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LUKplusValueTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (LUKplusValueTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0066496C
// FUNCTION: fn_15164
int SK_AB_ADORAMUS::GetBLINDLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* BLINDLifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (BLINDLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00664A64
// FUNCTION: fn_15166
int SK_AB_ADORAMUS::GetDECAGILifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DECAGILifeTMTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (DECAGILifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006649E8
// FUNCTION: fn_15165
int SK_AB_ADORAMUS::GetDECAGIAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DECAGIAmountTbl = (STRUCT_SK_INTVALUE*)GetInfo(10028);
	return (DECAGIAmountTbl)->value.GetValue(in_SKLevel - 1);
}

int SK_AB_ORATIO::GetLifeTime(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (LifeTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00665830
// FUNCTION: fn_15192
int SK_AB_ORATIO::GetSaintPropertyResistDecPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* SaintPropertyResistDecPercentTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (SaintPropertyResistDecPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006648F0
// FUNCTION: fn_15163
int SK_AB_ORATIO::GetApplyRatio(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* AppyRatioTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (AppyRatioTbl)->value.GetValue(in_SKLevel - 1);
}

int SK_AB_EUCHARISTICA::GetPlusAtkPercentPhysics(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* PlusAtkPercentPhysicsTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (PlusAtkPercentPhysicsTbl)->value.GetValue(in_SKLevel - 1);
}

int SK_AB_EUCHARISTICA::GetPlusAtkPercentMagic(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* PlusAtkPercentMagicTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (PlusAtkPercentMagicTbl)->value.GetValue(in_SKLevel - 1);
}

int SK_AB_EUCHARISTICA::GetResistProperty(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ResistPropertyTbl = (STRUCT_SK_INTVALUE*)GetInfo(10028);
	return (ResistPropertyTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00664874
// FUNCTION: fn_15162
int SK_AB_CLEARANCE::GetApplyRatio(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* AppyRatioTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (AppyRatioTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006651E4
// FUNCTION: fn_15179
int SK_AB_DUPLELIGHT::GetLifeTime(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00665928
// FUNCTION: fn_15194
int SK_AB_DUPLELIGHT_MELEE::GetSpellPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* SpellPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (SpellPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006658AC
// FUNCTION: fn_15193
int SK_AB_DUPLELIGHT_MAGIC::GetSpellPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* SpellPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (SpellPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006655C4
// FUNCTION: fn_15187
int SK_AB_SILENTIUM::GetLifeTime(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// ICF twins of SK_AB_HIGHNESSHEAL::IsSpellConditionGratify (one body at 0x5ada84 in the base build; npcevent69)
// OFFSET: 0x00665CFD
// FUNCTION: fn_15202
int SK_AB_CHEAL::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (((CPC*)ch)->m_pcSkill.GetSkillLevel(SKID_AL_HEAL, 0) <= 0)
		{
			result = 16;
			return 0;
		}
		return 1;
	}
	result = 10;
	return 0;
}

// ICF twins of SK_SC_CHAOSPANIC::Init (one body at 0x5add46 in the base build; npcevent69)
// FOLDED: fn_15195
void SK_SC_MAELSTROM::Init()
{
	m_GNDRange = 2;
}

// FOLDED: fn_15195
void SK_GN_FIRE_EXPANSION_TEAR_GAS::Init()
{
	m_GNDRange = 2;
}

// FOLDED: fn_15195
void SK_GN_FIRE_EXPANSION_SMOKE_POWDER::Init()
{
	m_GNDRange = 2;
}

// FOLDED: fn_15195
void SK_GN_DEMONIC_FIRE::Init()
{
	m_GNDRange = 2;
}

// OFFSET: 0x006659A4
// FUNCTION: fn_15195
void SK_AB_EPICLESIS::Init()
{
	m_GNDRange = 2;
}
