// PC2rd2_Bard.obj: the Bard's Dissonance and Apple of Idun (base build PDB).
#include "PC.h"
#include "CharacterMgr.h"
#include "MSG_TYPE.h"
#include "Skill.h"
#include "SkillTypeInfoMgr.h"
#include "ZoneSkillGroupUniqueIDGenerator.h"
#include "ZoneEnums.h"
#include <mmsystem.h>

void AKAITSUKIOperation(CCharacter* in_cpCharacter, __int64 in_Amount, int in_a, int in_b);  // CharSkill / Kagerou, no source

// CPC's members not declared in PC.h yet: the last playing skill (in CPCSkill's tail) and its time

void CPC::BA_DISSONANCE(MSG_TYPE4_FIVEDWORD* in_Data, int in_Unused)
{
	UpdateParameterValue(VAR_SP, -in_Data->data4);
	int created = 0;
	unsigned int groupID = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	for (int dx = -3; dx <= 3; dx++)
	{
		for (int dy = -3; dy <= 3; dy++)
		{
			CSkill* skill = CCharacterMgr::GetObj()->CreateSkill2(groupID, m_pathInfo.m_moveInfo.xPos + dx,
				m_pathInfo.m_moveInfo.yPos + dy, m_mapRes, in_Data->data2, m_characterInfo.accountID,
				timeGetTime() + in_Data->data1, (unsigned short)in_Data->data5, SKID_BA_DISSONANCE, 1, 0, 1, -1);
			if (skill)
			{
				m_pcSkill.AddPlayingSkill(skill->GetAccountID(), dx, dy);
				created++;
			}
		}
	}
	m_InstantVar(CInstantVar::enumVAR(65), m_InstantVar(CInstantVar::enumVAR(65)) + created);
	int job = GetCategorySecondJob(m_characterInfo.job);
	int level;
	if (job == JT_BARD)
		level = m_pcSkill.GetSkillLevel(SKID_BA_MUSICALLESSON, 1);
	else
		level = m_pcSkill.GetSkillLevel(SKID_DC_DANCINGLESSON, 1);
	if (GetEffective(EFST_SOULLINK, 0) == 19)
		SetEffective(EFST_BDPLAYING, in_Data->data1, in_Data->data3, (level - 10) * 50, 317, 0);
	else
		SetEffective(EFST_BDPLAYING, in_Data->data1, in_Data->data3, level * 40 - 500, 317, 0);
	(static_cast<CPC*>(this)->m_pcSkill.m_playStartedTime) = timeGetTime();
	(static_cast<CPC*>(this)->m_pcSkill.m_encoreSKID) = 317;
	(static_cast<CPC*>(this)->m_pcSkill.m_encoreSkLevel) = (short)in_Data->data5;
}

void CPC::BA_APPLEIDUN_OnTouched(CCharacter* in_cpTouched, int in_a, int in_b, int in_c)
{
	int effect = g_skillTypeInfoMgr.SendMsg(NULL, in_a, 14, in_b, 1, 0, MSGpar::CVar());
	int heal = (int)(m_pcSkill.GetSkillLevel(SKID_BA_MUSICALLESSON, 0) * 0.5 + GetVitValue() / 10 + effect);
	CCharacterMgr::GetObj()->SendMsg(NULL, in_cpTouched, CM_SETEFFECTIVE, 73, 9999, heal, MSGpar::CVar());
	if (in_cpTouched->GetEffective(EFST_BERSERK, 0) <= 0)
	{
		int base = g_skillTypeInfoMgr.SendMsg(NULL, in_a, 14, in_b, 2, 0, MSGpar::CVar());
		int amount = base + m_pcSkill.GetSkillLevel(SKID_BA_MUSICALLESSON, 0) * 5 + GetVitValue() / 2;
		if (in_cpTouched->GetEffective(EFST_AKAITSUKI, 0) != 0)
		{
			AKAITSUKIOperation(in_cpTouched, amount, in_a, in_b);
		}
		else
		{
			int sp = 0;
			int maxSP = 0;
			in_cpTouched->GetParameterValue(VAR_HP, sp);
			in_cpTouched->GetParameterValue(VAR_MAXHP, maxSP);
			if (sp < maxSP)
			{
				in_cpTouched->UpdateParameterValue(VAR_HP, amount);
				NotifyUseSkill(SKID_AL_HEAL, in_cpTouched->GetAccountID(), in_c, (AEGIS_USESKILL_LEVEL)amount, true);
			}
		}
	}
	CCharacterMgr::GetObj()->SendMsg(this, in_cpTouched, CM_SETINVINCIBLE, 5000, in_a, 0, MSGpar::CVar());
}
