// SkillTypeInfoUpperExt_Kagerou_Oboro.obj: the Kagerou and Oboro skills' cast conditions, messages and value tables (base build PDB). The getters are generated from the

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
#include "Skills/SK_KG_KAGEHUMI.h"
#include "Skills/SK_KG_KAGEMUSYA.h"
#include "Skills/SK_KG_KYOMU.h"
#include "Skills/SK_KO_BAKURETSU.h"
#include "Skills/SK_KO_DOHU_KOUKAI.h"
#include "Skills/SK_KO_GENWAKU.h"
#include "Skills/SK_KO_HAPPOKUNAI.h"
#include "Skills/SK_KO_HUUMARANKA.h"
#include "Skills/SK_KO_HYOUHU_HUBUKI.h"
#include "Skills/SK_KO_IZAYOI.h"
#include "Skills/SK_KO_JYUMONJIKIRI.h"
#include "Skills/SK_KO_JYUSATSU.h"
#include "Skills/SK_KO_KAHU_ENTEN.h"
#include "Skills/SK_KO_KAZEHU_SEIRAN.h"
#include "Skills/SK_KO_YAMIKUMO.h"
#include "Skills/SK_KO_SETSUDAN.h"
#include "Skills/SK_KO_KAIHOU.h"
#include "Skills/SK_KO_KYOUGAKU.h"
#include "Skills/SK_KO_LEFT.h"
#include "Skills/SK_KO_MAKIBISHI.h"
#include "Skills/SK_KO_MEIKYOUSISUI.h"
#include "Skills/SK_KO_MUCHANAGE.h"
#include "Skills/SK_KO_RIGHT.h"
#include "Skills/SK_KO_ZANZOU.h"
#include "Skills/SK_KO_ZENKAI.h"
#include "Skills/SK_OB_AKAITSUKI.h"
#include "Skills/SK_OB_OBOROGENSOU.h"
#include "Skills/SK_OB_ZANGETSU.h"

void SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(CPC* const in_cpPlayer, int in_SKID, int in_ITID, int in_Count);
void SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS(CPC* const in_cpPlayer, int in_SKID, int in_Class);
bool IsKUNAI(int in_ITID);


// OFFSET: 0x0067D464
// FUNCTION: fn_15939
int SK_KO_RIGHT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GET_PLUSATTPOWER:
		return (skLevel + 7) * 10;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_14405
int SK_KO_LEFT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GET_PLUSATTPOWER:
		return (skLevel + 5) * 10;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0067D08B
// FUNCTION: fn_15927
int SK_KO_JYUMONJIKIRI::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch && ch->GetType() == PC_TYPE)
	{
		if (((CPC*)ch)->GetEquipItem(LOCATION_LARM) && ((CPC*)ch)->GetEquipItem(LOCATION_RARM))
			return 1;
		result = 6;
	}
	return 0;
}

// OFFSET: 0x0067CE54
// FUNCTION: fn_15921
int SK_KO_BAKURETSU::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch && ch->GetType() == PC_TYPE)
	{
		if (!((CActor*)ch)->IsExistItem(0x33ee, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_KO_BAKURETSU, 0x33ee, 1);
			result = 70;
		}
		else
			return 1;
	}
	return 0;
}

// OFFSET: 0x0067CF4B
// FUNCTION: fn_15924
int SK_KO_HAPPOKUNAI::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch && ch->GetType() == PC_TYPE)
	{
		IVItItem* arrow = ((CPC*)ch)->m_pcitemInventoryMgr.GetEquipedArrow();
		if (arrow && IsKUNAI(arrow->m_ID) && arrow->GetCount() >= 8)
			return 1;
		result = 34;
	}
	return 0;
}

// OFFSET: 0x0067D38E
// FUNCTION: fn_15935
int SK_KO_MUCHANAGE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != PC_TYPE)
		return 0;
	int money = ((CPC*)ch)->m_characterInfo.money;
	if (money < GetCostZeny(level))
	{
		result = 5;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0067CF9B
// FUNCTION: fn_15925
int SK_KO_HUUMARANKA::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	IVItEquipItem* weapon = ((CPC*)ch)->m_pcitemInventoryMgr.GetEquipedItem(LOCATION_RARM);
	if (weapon)
	{
		CITP* itp = g_itpMgr.GetITP(weapon->m_ID);
		if (itp && 22 == itp->GetClass())
			return 1;
	}
	result = 70;
	SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS((CPC*)ch, SKID_KO_HUUMARANKA, WPCLASS_SYURIKEN);
	return 0;
}

// OFFSET: 0x0067D2FD
// FUNCTION: fn_15933
int SK_KO_MAKIBISHI::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != PC_TYPE)
		return 0;
	int count = GetConsumeItemMAKIBISHICnt(level);
	if (!((CActor*)ch)->IsExistItem(0x195d, count, true))
	{
		SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_KO_MAKIBISHI, 0x195d, count);
		result = 70;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0067D361
// FUNCTION: fn_15934
int SK_KO_MEIKYOUSISUI::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetEffective(EFST_MEIKYOUSISUI, 0))
	{
		result = 22;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0067D3CF
// FUNCTION: fn_15936
int SK_KO_ZANZOU::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetInstantVar(CInstantVar::KO_ZANZOU_SUMMON_CNT) > 0)
	{
		result = 19;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0067D0F3
// FUNCTION: fn_15929
int SK_KO_KAHU_ENTEN::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != PC_TYPE)
	{
		result = 35;
		return 0;
	}
	if (CPC::GetCategoryThirdJob(((CPC*)ch)->m_characterInfo.job) == JT_SOUL_REAPER)
	{
		result = 10;
		return 0;
	}
	if (!((CActor*)ch)->IsExistItem(6512, 1, true))
	{
		result = 70;
		SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_KO_KAHU_ENTEN, 6512, 1);
		return 0;
	}
	if (((CPC*)ch)->m_pcSkill.GetSpiritsType() == 3 && 10 <= ((CPC*)ch)->m_pcSkill.GetNumOfCharms())
	{
		result = 19;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0067CFF9
// FUNCTION: fn_15926
int SK_KO_HYOUHU_HUBUKI::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != PC_TYPE || CPC::GetCategoryThirdJob(((CPC*)ch)->m_characterInfo.job) == JT_SOUL_REAPER)
	{
		result = 10;
		return 0;
	}
	if (!((CActor*)ch)->IsExistItem(6513, 1, true))
	{
		result = 70;
		SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_KO_HYOUHU_HUBUKI, 6513, 1);
		return 0;
	}
	if (((CPC*)ch)->m_pcSkill.GetSpiritsType() == 1 && 10 <= ((CPC*)ch)->m_pcSkill.GetNumOfCharms())
	{
		result = 19;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0067D1CD
// FUNCTION: fn_15931
int SK_KO_KAZEHU_SEIRAN::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != PC_TYPE || CPC::GetCategoryThirdJob(((CPC*)ch)->m_characterInfo.job) == JT_SOUL_REAPER)
	{
		result = 10;
		return 0;
	}
	if (!((CActor*)ch)->IsExistItem(6514, 1, true))
	{
		result = 70;
		SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_KO_KAZEHU_SEIRAN, 6514, 1);
		return 0;
	}
	if (((CPC*)ch)->m_pcSkill.GetSpiritsType() == 4 && 10 <= ((CPC*)ch)->m_pcSkill.GetNumOfCharms())
	{
		result = 19;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0067CEAA
// FUNCTION: fn_15922
int SK_KO_DOHU_KOUKAI::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != PC_TYPE || CPC::GetCategoryThirdJob(((CPC*)ch)->m_characterInfo.job) == JT_SOUL_REAPER)  // 0x67cec5: the Soul Reaper has no charms
	{
		result = 10;
		return 0;
	}
	if (!((CActor*)ch)->IsExistItem(6515, 1, true))
	{
		result = 70;
		SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_KO_DOHU_KOUKAI, 6515, 1);
		return 0;
	}
	if (((CPC*)ch)->m_pcSkill.GetSpiritsType() == 2 && 10 <= ((CPC*)ch)->m_pcSkill.GetNumOfCharms())
	{
		result = 19;
		return 0;
	}
	return 1;
}

int SK_KO_ZENKAI::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != PC_TYPE)
	{
		result = 10;
		return 0;
	}
	if (0 < ((CPC*)ch)->m_pcSkill.GetNumOfCharms() && ((CPC*)ch)->m_pcSkill.IsSpiritsCharm())
		return 1;
	result = 20;
	return 0;
}

// OFFSET: 0x0067D25F
// FUNCTION: fn_15932
int SK_KO_KYOUGAKU::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != PC_TYPE)
		return 0;
	if (!ch->IsSiegeMode())
	{
		result = 36;
		return 0;
	}
	if (target && target->GetType() == PC_TYPE)
	{
		if (((CPC*)ch)->IsMyPartyMember(target->GetAccountID()))
		{
			result = 11;
			return 0;
		}
		if (target->GetEffective(EFST_KYOUGAKU, 0) || target->GetEffective(EFST_MONSTER_TRANSFORM, 0))
		{
			result = 11;
			return 0;
		}
		return 1;
	}
	result = 35;
	return 0;
}

// OFFSET: 0x0067CF3C
// FUNCTION: fn_15923
int SK_KO_GENWAKU::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	return target != NULL;
}

// OFFSET: 0x0067CDF5
// FUNCTION: fn_15920
int SK_KG_KYOMU::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != PC_TYPE)
	{
		result = 35;
		return 0;
	}
	if (!((CActor*)ch)->IsExistItem(0x1d64, 1, true))
	{
		SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_KG_KYOMU, 0x1d64, 1);
		result = 70;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0067D440
// FUNCTION: fn_15938
bool SK_KG_KYOMU::IsSuccessCastingSkill(int in_SKLevel) const
{
	return GetServerRandom(0, 20000) % 100 < in_SKLevel * 5 ? true : false;
}

// OFFSET: 0x0067CD88
// FUNCTION: fn_15919
int SK_KG_KAGEMUSYA::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != PC_TYPE)
		return 0;
	if (!((CActor*)ch)->IsExistItem(0x1d64, 1, true))
	{
		SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_KG_KAGEMUSYA, 0x1d64, 1);
		result = 70;
		return 0;
	}
	if (target->GetType() != PC_TYPE)
	{
		result = 35;
		return 0;
	}
	return 1;
}

// FOLDED: fn_15928
int SK_OB_OBOROGENSOU::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (target->GetType() != PC_TYPE)
	{
		result = 35;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0067D3FA
// FUNCTION: fn_15937
int SK_OB_AKAITSUKI::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	int v = 0;
	target->GetParameterValue(VAR_CLASS, v);
	if (v == 1 || ((CPC*)ch)->IsMyPartyMember(target->GetAccountID()))
	{
		result = 11;
		return 0;
	}
	return 1;
}

// FOLDED: fn_03064
int SK_OB_AKAITSUKI::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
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
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_UPPEREXTENDEDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00469B82
// FUNCTION: fn_03065
int SK_KG_KAGEHUMI::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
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
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03067
int SK_KO_ZENKAI::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA data;
		data.SKID = receiver;
		data.skLevel = skLevel;
		data.spCost = targetID;
		data.xPos = ((__int64*)par3)[0];
		data.yPos = ((__int64*)par3)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_UPPEREXTENDEDJOB_SKILL_TOGROUND, receiver, 0, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0067C4D0
// FUNCTION: fn_15901
int SK_KO_BAKURETSU::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadiusRange = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyRadiusRange)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067C54C
// FUNCTION: fn_15902
int SK_KO_HAPPOKUNAI::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadiusRange = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyRadiusRange)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067CAA0
// FUNCTION: fn_15913
int SK_KO_MUCHANAGE::GetCostZeny(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* GetCostZeny = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (GetCostZeny)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067C5C8
// FUNCTION: fn_15903
int SK_KO_MUCHANAGE::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadiusRange = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ApplyRadiusRange)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067CC90
// FUNCTION: fn_15917
int SK_KO_MAKIBISHI::GetMAKIBISHICnt(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* CntTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (CntTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067CB98
// FUNCTION: fn_15915
int SK_KO_MAKIBISHI::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067C644
// FUNCTION: fn_15904
int SK_KO_MAKIBISHI::GetConsumeItemMAKIBISHICnt(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ConsumeItemMAKIBISHICntTbl = (STRUCT_SK_INTVALUE*)GetInfo(10028);
	return (ConsumeItemMAKIBISHICntTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067CC14
// FUNCTION: fn_15916
int SK_KO_MEIKYOUSISUI::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067CB1C
// FUNCTION: fn_15914
int SK_KO_ZANZOU::GetDOPPELGANGERLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* DOPPELGANGERLifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (DOPPELGANGERLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067CD0C
// FUNCTION: fn_15918
int SK_KO_JYUSATSU::GetPreDelayTime(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* pPreDelayTime = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (pPreDelayTime)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067C2E0
// FUNCTION: fn_15897
int SK_KO_JYUSATSU::GetApplyPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* pApplyPercent = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (pApplyPercent)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067C8B0
// FUNCTION: fn_15909
int SK_KO_KYOUGAKU::GetContinuousTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ContinuousTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ContinuousTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067C35C
// FUNCTION: fn_15898
int SK_KO_KYOUGAKU::GetApplyPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ApplyPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067C264
// FUNCTION: fn_15896
int SK_KO_GENWAKU::GetApplyPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067C834
// FUNCTION: fn_15908
int SK_KO_IZAYOI::GetContinuousTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ContinuousTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ContinuousTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067C454
// FUNCTION: fn_15900
int SK_KG_KAGEHUMI::GetApplyRadius(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadius = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyRadius)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067C6C0
// FUNCTION: fn_15905
int SK_KG_KAGEHUMI::GetContinuousTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ContinuousTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ContinuousTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067C7B8
// FUNCTION: fn_15907
int SK_KG_KYOMU::GetContinuousTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ContinuousTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ContinuousTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067C73C
// FUNCTION: fn_15906
int SK_KG_KAGEMUSYA::GetContinuousTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ContinuousTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ContinuousTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067CA24
// FUNCTION: fn_15912
int SK_OB_ZANGETSU::GetContinuousTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ContinuousTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ContinuousTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067C9A8
// FUNCTION: fn_15911
int SK_OB_OBOROGENSOU::GetContinuousTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ContinuousTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ContinuousTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067C3D8
// FUNCTION: fn_15899
int SK_OB_OBOROGENSOU::GetApplyPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ContinuousTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ContinuousTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067C92C
// FUNCTION: fn_15910
int SK_OB_AKAITSUKI::GetContinuousTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ContinuousTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ContinuousTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00469B1D
// FUNCTION: fn_03064
int SK_KG_KYOMU::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_UPPEREXTENDEDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03064
int SK_KO_GENWAKU::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_UPPEREXTENDEDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03064
int SK_KO_JYUMONJIKIRI::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_UPPEREXTENDEDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03064
int SK_KO_JYUSATSU::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_UPPEREXTENDEDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03064
int SK_KO_KAIHOU::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_UPPEREXTENDEDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03064
int SK_KO_KYOUGAKU::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_UPPEREXTENDEDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03064
int SK_KO_SETSUDAN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_UPPEREXTENDEDJOB_SKILL_ATTACK_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}




// OFFSET: 0x00469C54
// FUNCTION: fn_03067
int SK_KO_BAKURETSU::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA data;
		data.SKID = receiver;
		data.skLevel = skLevel;
		data.spCost = targetID;
		data.xPos = ((__int64*)par3)[0];
		data.yPos = ((__int64*)par3)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_UPPEREXTENDEDJOB_SKILL_TOGROUND, receiver, 0, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03067
int SK_KO_HUUMARANKA::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA data;
		data.SKID = receiver;
		data.skLevel = skLevel;
		data.spCost = targetID;
		data.xPos = ((__int64*)par3)[0];
		data.yPos = ((__int64*)par3)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_UPPEREXTENDEDJOB_SKILL_TOGROUND, receiver, 0, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03067
int SK_KO_MUCHANAGE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_SKILLDATA data;
		data.SKID = receiver;
		data.skLevel = skLevel;
		data.spCost = targetID;
		data.xPos = ((__int64*)par3)[0];
		data.yPos = ((__int64*)par3)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_UPPEREXTENDEDJOB_SKILL_TOGROUND, receiver, 0, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03065
int SK_KO_IZAYOI::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03065
int SK_KO_DOHU_KOUKAI::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03065
int SK_KO_KAZEHU_SEIRAN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03065
int SK_KO_HYOUHU_HUBUKI::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03065
int SK_KO_KAHU_ENTEN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03065
int SK_KO_ZANZOU::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03065
int SK_KO_MEIKYOUSISUI::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03065
int SK_KO_MAKIBISHI::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03065
int SK_KO_HAPPOKUNAI::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_03065
int SK_KO_YAMIKUMO::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_UPPEREXTENDEDJOB_SKILL_OPERATE_TOCHARACTER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x0067D0D0
// FUNCTION: fn_15928
int SK_KO_JYUSATSU::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (target->GetType() != PC_TYPE)
	{
		result = 35;
		return 0;
	}
	return 1;
}

// FOLDED: fn_15928
int SK_OB_ZANGETSU::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (target->GetType() != PC_TYPE)
	{
		result = 35;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0067D192
// FUNCTION: fn_15930
int SK_KO_KAIHOU::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != PC_TYPE)
	{
		result = 10;
		return 0;
	}
	if (0 < ((CPC*)ch)->m_pcSkill.GetNumOfCharms())
		return 1;
	result = 20;
	return 0;
}
