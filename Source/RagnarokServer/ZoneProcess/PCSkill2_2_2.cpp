// CPCSkill's plagiarism (Rogue's Plagiarism and Shadow Chaser's Reproduce slots) and the Alchemist's potion making
// (AM_IsMakableItemBySkill, AM_IsMakableItemByItem and AM_ManufactureItem).
#include "AegisChanges.h"
#include "GameNames.h"
#include "PCSkill.h"
#include "PC.h"
#include "PCBattle.h"
#include "ZoneEnums.h"
#include "SkillID.h"
#include "PC_SKILL_INFO.h"
#include "SKILLINFO.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfoMgr.h"
#include "ITPMgr.h"
#include "MakerRankMgr.h"
#include "CharacterMgr.h"
#include "NpcHomun.h"
#include "ZoneProcessStuff.h"
#include <windows.h>
#include <set>
#define g_characterMgr (*CCharacterMgr::GetObj())

namespace
{
	// OFFSET: 0x0070873B
	// FUNCTION: fn_19531
	std::set<int> GetImpossibleImitationSKTbl()
	{
		std::set<int> tbl;
		tbl.insert(SKID_NPC_HELLPOWER);
		tbl.insert(SKID_NPC_WIDEHELLDIGNITY);
		tbl.insert(SKID_NPC_INVINCIBLE);
		tbl.insert(SKID_NPC_INVINCIBLEOFF);
		tbl.insert(SKID_NPC_ALLHEAL);
		tbl.insert(SKID_NPC_WIDEHEALTHFEAR);
		tbl.insert(SKID_NPC_WIDEBODYBURNNING);
		tbl.insert(SKID_NPC_WIDEFROSTMISTY);
		tbl.insert(SKID_NPC_WIDECOLD);
		tbl.insert(SKID_NPC_WIDE_DEEP_SLEEP);
		tbl.insert(SKID_NPC_WIDESIREN);
		tbl.insert(SKID_NPC_DISSONANCE);
		tbl.insert(SKID_NPC_UGLYDANCE);
		tbl.insert(SKID_NPC_ASSASSINCROSS);
		tbl.insert(SKID_WL_SUMMON_ATK_FIRE);
		tbl.insert(SKID_WL_SUMMON_ATK_WIND);
		tbl.insert(SKID_WL_SUMMON_ATK_WATER);
		tbl.insert(SKID_WL_SUMMON_ATK_GROUND);
		tbl.insert(SKID_NPC_VENOMFOG);
		tbl.insert(SKID_NPC_COMET);
		tbl.insert(SKID_NPC_ICEMINE);
		tbl.insert(SKID_NPC_ICEEXPLO);
		tbl.insert(SKID_NPC_FLAMECROSS);
		tbl.insert(SKID_MER_INVINCIBLEOFF2);
		tbl.insert(SKID_NPC_PULSESTRIKE2);
		tbl.insert(SKID_NPC_DANCINGBLADE_ATK);
		tbl.insert(SKID_NPC_DARKPIERCING);
		tbl.insert(SKID_OB_OBOROGENSOU_TRANSITION_ATK);
		tbl.insert(SKID_RL_R_TRIP_PLUSATK);
		return tbl;
	}

	// OFFSET: 0x00709C17
	// FUNCTION: fn_19565
	bool IsPossibleImitationSK(const int in_SKID)
	{
		static std::set<int> ImpossibleTbl = GetImpossibleImitationSKTbl();
		return ImpossibleTbl.end() == ImpossibleTbl.find(in_SKID);
	}
}


// OFFSET: 0x007075CC
// FUNCTION: fn_19511
void CPCSkill::AddSkillImitation3rd(unsigned short in_SKID, int in_Level, unsigned short in_ImitSKID)
{
	int level = in_Level;
	union SKILLDATA  // SK_RG_PLAGIARISM::DATA and SK_SC_REPRODUCE::DATA in the base build
	{
		int value;
		struct
		{
			short SKID;
			char level;
			char reserved;
		};
	};
	switch (in_SKID)
	{
	case SKID_RK_CRUSHSTRIKE:
	case SKID_RK_STORMBLAST:
		return;
	case SKID_AB_DUPLELIGHT_MELEE:
	case SKID_AB_DUPLELIGHT_MAGIC:
		in_SKID = SKID_AB_DUPLELIGHT;
		break;
	case SKID_WL_CHAINLIGHTNING_ATK:
		in_SKID = SKID_WL_CHAINLIGHTNING;
		break;
	case SKID_SR_CRESCENTELBOW_AUTOSPELL:
		in_SKID = SKID_SR_CRESCENTELBOW;
		break;
	case SKID_WM_REVERBERATION_MELEE:
	case SKID_WM_REVERBERATION_MAGIC:
		in_SKID = SKID_WM_REVERBERATION;
		break;
	case SKID_GN_CRAZYWEED_ATK:
		in_SKID = SKID_GN_CRAZYWEED;
		break;
	case SKID_GN_FIRE_EXPANSION_SMOKE_POWDER:
	case SKID_GN_FIRE_EXPANSION_TEAR_GAS:
	case SKID_GN_FIRE_EXPANSION_ACID:
		in_SKID = SKID_GN_FIRE_EXPANSION;
		break;
	case SKID_GN_HELLS_PLANT_ATK:
		in_SKID = SKID_GN_HELLS_PLANT;
		break;
	case SKID_GN_SLINGITEM_RANGEMELEEATK:
		in_SKID = SKID_GN_SLINGITEM;
		break;
	case SKID_WM_SEVERE_RAINSTORM_MELEE:
		in_SKID = SKID_WM_SEVERE_RAINSTORM;
		break;
	case SKID_LG_OVERBRAND_BRANDISH:
	case SKID_LG_OVERBRAND_PLUSATK:
		in_SKID = SKID_LG_OVERBRAND;
		break;
	}

	if ((in_SKID >= 0x163 && in_SKID <= 0x197) || (in_SKID >= 0x1db && in_SKID <= 0x1eb) || (in_SKID >= 0x9e && in_SKID <= 0xd1)
		|| (in_SKID >= 0x152 && in_SKID <= 0x162) || (in_SKID >= 0x1f40 && in_SKID <= 0x1f6d) || (in_SKID >= 0x2008 && in_SKID <= 0x2032)
		|| (in_SKID >= 0x20d0 && in_SKID <= 0x210a) || (in_SKID >= 0x28d && in_SKID <= 0x2a8) || (in_SKID >= 0x2cc && in_SKID <= 0x308))
		return;
	if (in_SKID > 0x1399 && in_SKID < 0x13c2)
		return;
	if (!IsPossibleImitationSK(in_SKID))
		return;
	if (m_pc->GetEffective(EFST_PRESERVE, 0) != 0 && in_ImitSKID == SKID_RG_PLAGIARISM)
		return;

	CSkillTypeInfo* const info = g_skillTypeInfoMgr.SearchSkillTypeInfo(in_SKID);
	if (info == NULL)
		return;

	if (in_ImitSKID == SKID_RG_PLAGIARISM)
	{
		if (g_skillTypeInfoMgr.IsThirdSkill(in_SKID) == true)  // ASB6 0x4d7a85: also 5001 to 5015
			return;
		PC_SKILL_INFO* plagiarism = GetSkill(SKID_RG_PLAGIARISM, 0);
		if (plagiarism == NULL)
			return;
		PC_SKILL_INFO* reproduce = GetSkill(SKID_SC_REPRODUCE, 0);
		if (reproduce != NULL)
		{
			if (static_cast<short>(reproduce->Data) == in_SKID)
				return;
		}
		PC_SKILL_INFO* own = GetSkill(in_SKID, 0);
		if (own != NULL)
		{
			if (own->type == 0)
			{
				if (level <= own->level)
					return;
			}
			else if (own->type == 1)
			{
				if (level <= own->disposableLevel)
					return;
			}
		}
		SKILLDATA oldData;
		oldData.value = plagiarism->Data;
		PC_SKILL_INFO* oldSkill = GetSkill(static_cast<unsigned short>(oldData.SKID), 0);
		if (oldSkill != NULL && oldSkill->type == 4)
		{
			DeleteSkill(static_cast<unsigned short>(oldData.SKID), 0);
			NotifySkillInfoDelete(oldData.SKID);
			SKILLDATA newData;
			newData.SKID = 0;
			newData.level = 0;
			newData.reserved = 0;
			plagiarism->Data = newData.value;
			plagiarism->bDBupdateWhenLogout = true;
		}
		if (level > plagiarism->level)
			level = plagiarism->level;
	}
	else if (in_ImitSKID == SKID_SC_REPRODUCE)
	{
		PC_SKILL_INFO* reproduce = GetSkill(SKID_SC_REPRODUCE, 0);
		if (reproduce == NULL)
			return;
		PC_SKILL_INFO* plagiarism = GetSkill(SKID_RG_PLAGIARISM, 0);
		if (plagiarism != NULL)
		{
			if (static_cast<short>(plagiarism->Data) == in_SKID)
				return;
		}
		SKILLDATA oldData;
		oldData.value = reproduce->Data;
		PC_SKILL_INFO* oldSkill = GetSkill(static_cast<unsigned short>(oldData.SKID), 0);
		if (oldSkill != NULL && oldSkill->type == 4)
		{
			DeleteSkill(static_cast<unsigned short>(oldData.SKID), 0);
			const int oldSKID = oldData.SKID;
			NotifySkillInfoDelete(oldSKID);
			SKILLDATA newData;
			newData.SKID = 0;
			newData.level = 0;
			newData.reserved = 0;
			reproduce->Data = newData.value;
			reproduce->bDBupdateWhenLogout = true;
			m_pc->m_fvarindminhistory_UseSkill_SPcost_Percent.Reset(oldSKID, SKID_SC_REPRODUCE);
		}
		if ((level & 0xff00) != 0xff00)
			level = __max(1, m_pc->GetEffective(EFST_REPRODUCE, 0));
		else
			level &= 0xff;
		level = __min(info->GetMaxLevel(), level);
	}

	PC_SKILL_INFO pcInfo;
	pcInfo.imitationLevel = level;
	pcInfo.type = 4;

	SKILLINFO skillInfo;
	skillInfo.SKID = in_SKID;
	skillInfo.level = static_cast<short>(level);
	memcpy_s(skillInfo.skillName, sizeof(skillInfo.skillName), info->GetName(), sizeof(skillInfo.skillName));

	PC_SKILL_INFO* known = GetSkill(in_SKID, 0);
	if (known != NULL)
	{
		const int type = known->type;
		if (type == 0)
		{
			if (known->level >= level)
				return;
		}
		else if (type == 1)
		{
			if (known->disposableLevel >= level)
				return;
		}
		pcInfo.level = known->level;
		pcInfo.orgDispLevel = known->orgDispLevel;
		pcInfo.disposableLevel = known->disposableLevel;
		pcInfo.typeBefore = type;
		pcInfo.count = known->count;
	}

	skillInfo.spcost = info->GetSPCost(skillInfo.level);
	skillInfo.upgradable = false;
	skillInfo.type = info->GetType();
	skillInfo.attackRange = static_cast<short>(info->GetAttackRange(skillInfo.level));
	switch (in_SKID)
	{
	case SKID_AC_DOUBLE:
	case SKID_AC_SHOWER:
	case SKID_HT_BLITZBEAT:
	case SKID_AC_CHARGEARROW:
	case SKID_BA_MUSICALSTRIKE:
	case SKID_DC_THROWARROW:
	case SKID_CG_ARROWVULCAN:
	case SKID_HT_POWER:
		skillInfo.attackRange += static_cast<short>(m_pc->m_characterInfo.plusAttRange);
		break;
	}

	if (!AddSkill(in_SKID, &pcInfo, &skillInfo, false))
		return;

	if (in_ImitSKID == SKID_RG_PLAGIARISM)
	{
		PC_SKILL_INFO* plagiarism = GetSkill(SKID_RG_PLAGIARISM, 0);
		if (plagiarism == NULL)
			return;
		SKILLDATA oldData;
		oldData.value = plagiarism->Data;
		if (oldData.SKID == in_SKID && ((oldData.value << 8) >> 24) == level)
			return;
		SKILLDATA newData;
		newData.SKID = in_SKID;
		newData.level = static_cast<char>(level);
		newData.reserved = 0;
		plagiarism->Data = newData.value;
		plagiarism->bDBupdateWhenLogout = false;
		Skill3rd::Update(m_pc, static_cast<CSkill3rdUpdateADBWork::enumAferAction>(0), SKID_RG_PLAGIARISM, plagiarism);
	}
	else if (in_ImitSKID == SKID_SC_REPRODUCE)
	{
		PC_SKILL_INFO* reproduce = GetSkill(SKID_SC_REPRODUCE, 0);
		if (reproduce == NULL)
			return;
		SKILLDATA oldData;
		oldData.value = reproduce->Data;
		if (oldData.SKID != in_SKID || ((oldData.value << 8) >> 24) != level)
		{
			SKILLDATA newData;
			newData.SKID = in_SKID;
			newData.level = static_cast<char>(level);
			newData.reserved = 0;
			reproduce->Data = newData.value;
			reproduce->bDBupdateWhenLogout = false;
			Skill3rd::Update(m_pc, static_cast<CSkill3rdUpdateADBWork::enumAferAction>(0), SKID_SC_REPRODUCE, reproduce);
			m_pc->m_fvarindminhistory_UseSkill_SPcost_Percent.Reset(oldData.SKID, SKID_SC_REPRODUCE);
		}
		m_pc->m_fvarindminhistory_UseSkill_SPcost_Percent.Set(in_SKID, SKID_SC_REPRODUCE,
			30);  // 0x707be5
	}
}

// OFFSET: 0x007062F7
// FUNCTION: fn_19503
int CPCSkill::AM_IsMakableItemBySkill(const int in_ITID)
{
	switch (in_ITID)
	{
	case 501:
	case 503:
	case 504:
	case 505:
	case 545:
	case 546:
	case 547:
	case 605:
	case 606:
	case 970:
	case 7135:
	case 7136:
	case 7137:
	case 7138:
	case 7139:
	case 12118:
	case 12119:
	case 12120:
	case 12121:
		if (GetSkillLevel(SKID_AM_LEARNINGPOTION, 0) >= 1 && GetSkillLevel(SKID_AM_PHARMACY, 0) >= 1)
			return 1;
		break;
	case 7142:
		if (GetSkillLevel(SKID_AM_BIOETHICS, 0) >= 1 && GetSkillLevel(SKID_AM_PHARMACY, 0) >= 1)
			return 1;
		break;
	}
	return 0;
}

#define HAS_ITEM(id) m_pc->GetItemCount(id) >= 1

// OFFSET: 0x00706225
// FUNCTION: fn_19502
int CPCSkill::AM_IsMakableItemByItem(const int in_ITID)
{
	switch (in_ITID)
	{
	case 501:
	case 503:
	case 504:
	case 505:
	case 605:
	case 606:
		if (HAS_ITEM(7144))
			return 1;
		break;
	case 545:
	case 546:
	case 547:
		if (HAS_ITEM(7133))
			return 1;
		break;
	case 970:
		if (HAS_ITEM(7127))
			return 1;
		break;
	case 7135:
		if (HAS_ITEM(7128))
			return 1;
		break;
	case 7136:
		if (HAS_ITEM(7129))
			return 1;
		break;
	case 7137:
		if (HAS_ITEM(7130))
			return 1;
		break;
	case 7138:
		if (HAS_ITEM(7131))
			return 1;
		break;
	case 7139:
		if (HAS_ITEM(7132))
			return 1;
		break;
	case 7142:
		if (HAS_ITEM(7144))
			return 1;
		break;
	case 12118:
	case 12119:
	case 12120:
	case 12121:
		if (HAS_ITEM(7434))
			return 1;
		break;
	}
	return 0;
}

// OFFSET: 0x0070639E
// FUNCTION: fn_19504
int CPCSkill::AM_ManufactureItem(const int in_ITID, unsigned long type, int in_Count, MAKABLEITEM_INFO* in_pInfo)
{
	if (g_itpMgr.GetITP(in_ITID) == NULL)
		return 0;

	int jobLevel;
	m_pc->GetParameterValue(VAR_JOBLEVEL, jobLevel);
	int rate = (GetSkillLevel(SKID_AM_PHARMACY, 0) * 6 + GetSkillLevel(SKID_AM_LEARNINGPOTION, 0)) * 5 + m_pc->GetIntValue() / 2 + m_pc->GetDexValue() + m_pc->GetLukValue() + jobLevel * 2;

	CNpcHomun* const homun = m_pc->m_pcBattle.GetMyHomun();
	if (homun != NULL)
		rate += g_skillTypeInfoMgr.SendMsg(NULL, SKID_HVAN_INSTRUCT, SM_GETINFO_SKILL2, homun->GetSKLevel(0x1f4f), 0, 0 , MSGpar::CVar());

	struct MATERIAL
	{
		ITEMID ITID;
		unsigned short count;
	};
	struct RECIPE
	{
		ITEMID ITID;
		unsigned short kinds;
		MATERIAL material[4];
	};
	RECIPE recipes[20] = {
		{ 0x1f5, 2, { { 0x1fb, 1 }, { 0x445, 1 } } },
		{ 0x1f7, 2, { { 0x1fc, 1 }, { 0x445, 1 } } },
		{ 0x1f8, 2, { { 0x1fd, 1 }, { 0x445, 1 } } },
		{ 0x1f9, 3, { { 0x1fe, 1 }, { 0x38f, 1 }, { 0x445, 1 } } },
		{ 0x221, 3, { { 0x1f5, 1 }, { 0x444, 1 }, { 0x3b8, 1 } } },
		{ 0x222, 3, { { 0x1f7, 1 }, { 0x444, 1 }, { 0x3f9, 1 } } },
		{ 0x223, 3, { { 0x1f8, 1 }, { 0x444, 1 }, { 0x425, 1 } } },
		{ 0x3ca, 4, { { 0x389, 5 }, { 0x2c9, 1 }, { 0x1b79, 5 }, { 0x444, 1 } } },
		{ 0x1bdf, 3, { { 0x3ca, 1 }, { 0x423, 1 }, { 0x2c9, 1 } } },
		{ 0x1be0, 2, { { 0x3a1, 1 }, { 0x2c9, 1 } } },
		{ 0x1be1, 2, { { 0x408, 2 }, { 0x2c9, 1 } } },
		{ 0x1be2, 3, { { 0x41b, 1 }, { 0x41a, 1 }, { 0x2c9, 1 } } },
		{ 0x1be3, 4, { { 0x3ca, 1 }, { 0x414, 1 }, { 0x3b6, 1 }, { 0x2c9, 1 } } },
		{ 0x25d, 3, { { 0x2c4, 1 }, { 0x3ca, 1 }, { 0x2c9, 1 } } },
		{ 0x25e, 3, { { 0x2c0, 1 }, { 0x206, 1 }, { 0x2c9, 1 } } },
		{ 0x1be6, 3, { { 0x1be4, 1 }, { 0x1be5, 1 }, { 0x1be7, 1 } } },
		{ 0x2f56, 3, { { 0x3f4, 2 }, { 0x2cc, 1 }, { 0x445, 1 } } },
		{ 0x2f57, 3, { { 0x3b6, 3 }, { 0x2cd, 1 }, { 0x445, 1 } } },
		{ 0x2f58, 3, { { 0x1bd6, 2 }, { 0x2cb, 1 }, { 0x445, 1 } } },
		{ 0x2f59, 3, { { 0x421, 3 }, { 0x2cd, 1 }, { 0x445, 1 } } },
	};

	for (int i = 0; i < 20; ++i)
	{
		if (in_ITID != recipes[i].ITID)
			continue;
		int k;
		for (k = 0; k < recipes[i].kinds; ++k)
		{
			const MATERIAL& material = recipes[i].material[k];
			if (m_pc->GetItemCount(material.ITID) < material.count * in_Count)
				return 0;
		}
		for (k = 0; k < recipes[i].kinds; ++k)
			m_pc->ConsumeItem(recipes[i].material[k].ITID, recipes[i].material[k].count * in_Count, NULL, 0);
		break;
	}

	switch (in_ITID)
	{
	case 0x1f5:
	case 0x1f7:
	case 0x1f8:
		rate += 200 + GetServerRandom(1, 100);
		break;
	case 0x222:
		rate -= GetServerRandom(1, 50);
		break;
	case 0x223:
	case 0x1be3:
		rate -= GetServerRandom(1, 100);
		break;
	case 0x3ca:
		rate += 100 + GetServerRandom(1, 100);
		break;
	case 0x1bdf:
	case 0x1be0:
	case 0x1be1:
	case 0x1be2:
		rate += GetServerRandom(1, 100);
		break;
	}


	int success = 0;
	int bonus = 0;
	for (int n = 0; n < in_Count; ++n)
	{
		if (rate > GetServerRandom(0, 20000) % 1000)
		{
			++success;
			if (in_ITID >= 0x221 && in_ITID <= 0x223)  // condensed potions 545-547 only
			{
				++m_pc->m_makerAMPoint;
				if (in_Count == 200)
				{
					if (m_pc->m_makerAMPoint == 3)
						bonus += 1;
					else if (m_pc->m_makerAMPoint == 5)
						bonus += 3;
					else if (m_pc->m_makerAMPoint == 7)
						bonus += 10;
					else if (m_pc->m_makerAMPoint == 10)
					{
						bonus += 50;
						m_pc->m_makerAMPoint = 0;
					}
				}
				else
				{
					(*CMakerRankMgr::GetObj()).UpdateMakerRank(m_pc, ALCHEMIST_VERSION, m_pc->m_makerAMPoint, m_pc->m_makerRankPoint);
					if (m_pc->m_makerAMPoint == 10)
						m_pc->m_makerAMPoint = 0;
				}
			}
		}
		else if (in_ITID >= 0x221 && in_ITID <= 0x223)
		{
			m_pc->m_makerAMPoint = 0;
		}
	}

	if (success > 0)
	{
		if (in_Count == 200 && bonus > 0)
			(*CMakerRankMgr::GetObj()).UpdateMakerRank(m_pc, ALCHEMIST_VERSION, bonus + 100, m_pc->m_makerRankPoint);
		g_characterMgr.SendMsg(NULL, m_pc, CM_CREATE_ITEMOFMYGID, in_ITID, success, 0 , MSGpar::CVar());
		return 1;
	}
	return 0;
}

