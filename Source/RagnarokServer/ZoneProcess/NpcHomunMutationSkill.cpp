// CNpcHomun, the part of NpcHomunMutationSkill.obj: the homunculus' spheres (spirits) and its attack hooks.
// moves POISON_MIST, XENO_SLASHER, SUMMON_LEGION, SILENT_BREEZE, LAVA_SLIDE and VOLCANIC_ASH in from their stand-ins.
#include "AegisChanges.h"
#include "GameNames.h"
#include "NpcHomunIncludes.h"
#include <mmsystem.h>
#include <new>
#include "EFFECTIVE_INFO.h"
#include "EStateTypeInfoMgr.h"
#include "AsyncDBWork/NAsyncDBMgr.h"
#include "AsyncDBWork/HomunSkillUpdateADBWork.h"
#include "AsyncDBWork/Effect3rd.h"
#include "AsyncDBWork/HomunDataSaveADBWork.h"
#include "PCBattle.h"
#include "PCBattleHomun.h"
#include "ZoneEnums.h"
#include "ZoneProcessStuff.h"
#include "SkillTypeInfoMgr.h"
#include "Skill.h"
#include "Skills/SK_MH_EQC.h"
#include "Skills/SK_MH_PAIN_KILLER.h"
#include "Skills/SK_MH_ANGRIFFS_MODUS.h"
#include "Skills/SK_MH_LIGHT_OF_REGENE.h"
#include "Skills/SK_MH_ERASER_CUTTER.h"
#include "Skills/SK_MH_GOLDENE_FERSE.h"
#include "Skills/SK_MH_GRANITIC_ARMOR.h"
#include "Skills/SK_MH_HEILIGE_STANGE.h"
#include "Skills/SK_MH_MAGMA_FLOW.h"
#include "Skills/SK_MH_XENO_SLASHER.h"
#include "Skills/SK_MH_SUMMON_LEGION.h"
#include "Skills/SK_MH_SILENT_BREEZE.h"
#include "Skills/SK_MH_MIDNIGHT_FRENZY.h"
#include "Skills/SK_MH_NEEDLE_OF_PARALYZE.h"
#include "Skills/SK_MH_OVERED_BOOST.h"
#include "Skills/SK_MH_PYROCLASTIC.h"
#include "Skills/SK_MH_SILVERVEIN_RUSH.h"
#include "Skills/SK_MH_STEINWAND.h"
#include "Skills/SK_MH_STAHL_HORN.h"
#include "Skills/SK_MH_LAVA_SLIDE.h"
#include "Skills/SK_MH_POISON_MIST.h"
#include "Skills/SK_MH_VOLCANIC_ASH.h"
#include "CharacterMgr.h"
#include "SkillTypeInfo2.h"
#include "SKILLATTACK_MSG.h"
#include "MSG_TYPE.h"
#include "ZoneSkillGroupUniqueIDGenerator.h"
#include "NCriticalErrorLog.h"

#pragma pack(push, 1)
struct PACKET_ZC_SPIRITS_HOMUN
{
	short PacketType;
	unsigned long AID;
	short num;
};
#pragma pack(pop)

// OFFSET: 0x00592886
// FUNCTION: fn_08531
void CNpcHomun::OnProcessEffect_Attack(CCharacter* in_cpTarget, const int in_Damage, const int in_Par2, const int in_Par3, const int in_Par4)
{
	if (in_Damage != 0)
	{
		MH_STYLE_CHANGEoperation(false);
	}
}

// OFFSET: 0x005926CD
// FUNCTION: fn_08528
void CNpcHomun::OnAttacked(const int in_Damage)
{
	if (in_Damage != 0)
	{
		MH_STYLE_CHANGEoperation(true);
		MH_MAGMA_FLOWoperation();
	}
}

// OFFSET: 0x0058FE50
// FUNCTION: fn_08489
void CNpcHomun::AddSpirits(const int in_Count)
{
	const unsigned long time = timeGetTime() + 600000;
	for (int i = 0; i < in_Count; ++i)
	{
		m_spiritsTime.insert(time);
	}
	NotifySpiritsInfo();
}

// OFFSET: 0x0059264B
// FUNCTION: fn_08526
void CNpcHomun::MinusSpirits(const int in_Count)
{
	for (int i = 0; i < in_Count; ++i)
	{
		if (!m_spiritsTime.empty())
			m_spiritsTime.erase(m_spiritsTime.begin());
	}
	NotifySpiritsInfo();
}

// OFFSET: 0x00592DF9
// FUNCTION: fn_08541
void CNpcHomun::UpdateSpiritsInfo()
{
	if (m_spiritsTime.empty())
	{
		return;
	}
	bool bChanged = false;
	unsigned long now = timeGetTime();
	SPIRITS_TIME_CONTAINER::iterator it = m_spiritsTime.begin();
	while (it != m_spiritsTime.end())
	{
		if (*it > now)
		{
			break;
		}
		it = m_spiritsTime.erase(it);
		bChanged = true;
	}
	if (bChanged)
	{
		NotifySpiritsInfo();
	}
}

// OFFSET: 0x00592687
// FUNCTION: fn_08527
void CNpcHomun::NotifySpiritsInfo()
{
	PACKET_ZC_SPIRITS_HOMUN outpacket;
	outpacket.PacketType = HEADER_ZC_SPIRITS;
	outpacket.AID = GetAccountID();
	outpacket.num = (short)m_spiritsTime.size();
	Send(8, (char*)&outpacket);
	MultiCast((char*)&outpacket, 8);
}

namespace
{
struct PACKET_ZC_SKILL_POSTDELAY_HOMUN
{
	short PacketType;
	unsigned short SKID;
	unsigned long delayTM;
};

// OFFSET: 0x00592B56
// FUNCTION: fn_08536
__declspec(noinline) void SendZC_SKILL_POSTDELAY(CPC* in_cpPlayer, unsigned short in_SKID, unsigned long in_Delay)
{
	PACKET_ZC_SKILL_POSTDELAY_HOMUN outpacket = { 0 };
	outpacket.PacketType = HEADER_ZC_SKILL_POSTDELAY;
	outpacket.SKID = in_SKID;
	outpacket.delayTM = in_Delay;
	InstanceCCharacterMgr()->SendMsg(NULL, in_cpPlayer, CM_SEND_PACKET, 8, (int)&outpacket, 0, MSGpar::CVar());
}
}

// OFFSET: 0x00592D07
// FUNCTION: fn_08539
void CNpcHomun::SetSkillSinglePostDelay(unsigned short in_SKID, unsigned long in_Delay)
{
	HO_SKINFO* skill = GetSkill(in_SKID);
	if (skill != NULL)
	{
		skill->BlockUseTM = timeGetTime() + in_Delay;
		SendZC_SKILL_POSTDELAY(GetOwner(), in_SKID, in_Delay);
	}
}

// OFFSET: 0x0059005E
// FUNCTION: fn_08493
bool CNpcHomun::IsEndPostdelaySkill(unsigned short in_SKID)
{
	HO_SKINFO* skill = GetSkill(in_SKID);
	if (skill == NULL)
	{
		return true;
	}
	return skill->BlockUseTM < timeGetTime();
}

// OFFSET: 0x0058FE9B
// FUNCTION: fn_08490
void CNpcHomun::GetEffectData(std::vector<Effect3rd::tagEffect3rdDBFmt>& out_List)
{
	out_List.clear();
	SetEffectiveSpiritsSaveInfo();
	unsigned long curTime = timeGetTime();
	for (std::map<int, EFFECTIVE_INFO>::const_iterator it = m_effectiveList.begin(); it != m_effectiveList.end(); ++it)
	{
		const int EFST = it->first;
		const EFFECTIVE_INFO& info = it->second;
		if (!EStateTypeInfoMgr::GetObj()->IsSave(curTime, EFST, info))
		{
			continue;
		}
		int remain = (info.time == 0x270f) ? 0 : info.time - curTime;
		out_List.push_back(Effect3rd::tagEffect3rdDBFmt(EFST, (remain == 0x270f) ? 0x270e : remain, info.val[0], info.val[1], info.val[2]));
	}
}

// OFFSET: 0x00592B8F
// FUNCTION: fn_08537
void CNpcHomun::SetEffectData(const std::vector<Effect3rd::tagEffect3rdDBFmt>& in_List)
{
	for (std::vector<Effect3rd::tagEffect3rdDBFmt>::const_iterator it = in_List.begin(); it != in_List.end(); ++it)
	{
		int time = it->TimeMS;
		if (time == 0 && EStateTypeInfoMgr::GetObj()->IsSaveInfinitTimeEfst(it->ID))
		{
			time = 0x270f;
		}
		SetEffective(it->ID, time, it->Data1, it->Data2, it->Data3, 0 , true, -1);
	}
	ParseSpiritsSaveInfo();
}

// OFFSET: 0x0058FF47
// FUNCTION: fn_08491
void CNpcHomun::GetSkillData(std::map<unsigned short, HO_SKINFO>& out_Skill) const
{
	out_Skill.clear();
	unsigned long curTime = timeGetTime();
	for (std::map<unsigned short, HO_SKINFO>::const_iterator it = m_skill.begin(); it != m_skill.end(); ++it)
	{
		const int SKID = it->first;
		HO_SKINFO info = it->second;
		if (info.BlockUseTM != 0)
		{
			info.bDBupdateWhenLogout = true;
		}
		info.BlockUseTM = (info.BlockUseTM > curTime) ? info.BlockUseTM - curTime : 0;
		const unsigned short key = (unsigned short)SKID;
		out_Skill[key] = info;
	}
}

// OFFSET: 0x00590085
// FUNCTION: fn_08494
void CNpcHomun::LoadSkill(const std::map<unsigned short, HO_SKINFO>& in_Skill)
{
	m_skill.clear();
	for (std::map<unsigned short, HO_SKINFO>::const_iterator it = in_Skill.begin(); it != in_Skill.end(); ++it)
	{
		HO_SKINFO info = it->second;
		if (info.BlockUseTM != 0)
		{
			info.bDBupdateWhenLogout = true;
			info.BlockUseTM += timeGetTime();
		}
		info.type = 0;
		AddSkill(it->first, &info, false, 0);
	}
	NotifyAllSKInfo();
	for (std::map<unsigned short, HO_SKINFO>::const_iterator it = in_Skill.begin(); it != in_Skill.end(); ++it)
	{
		if (it->second.BlockUseTM != 0)
		{
			SendZC_SKILL_POSTDELAY(GetOwner(), it->first, it->second.BlockUseTM);
		}
	}
}

// OFFSET: 0x00592D44
// FUNCTION: fn_08540
void CNpcHomun::UpdateSkillDB(unsigned short in_SKID, HO_SKINFO& in_Info)
{
	CPC* owner = GetOwner();
	if (owner != NULL)
	{
		CHomunSkillUpdateADBWork* work = new (std::nothrow) CHomunSkillUpdateADBWork(owner->GetAccountID(), owner->GetCharacterID());
		if (work != NULL)
		{
			// TODO(npc43): the cut passes only the id, level and remaining time to Init; Attr/Data are unconfirmed.
			// The original also reads the clock once before and drops that value.
			const int remain = (in_Info.BlockUseTM != 0 && in_Info.BlockUseTM - timeGetTime() >= 0 && in_Info.BlockUseTM != 0) ? in_Info.BlockUseTM - timeGetTime() : 0;
			work->Init(in_SKID, in_Info.level, remain, 0, 0);
			if (NAsyncDBMgr::GetObj()->RequestWork(work))
				return;
			delete work;
		}
	}
	in_Info.bDBupdateWhenLogout = true;
}

// OFFSET: 0x00592AC8
// FUNCTION: fn_08535
void CNpcHomun::SaveHomunData()
{
	CPC* owner = GetOwner();
	if (owner != NULL)
	{
		CHomunDataSaveADBWork* work = new (std::nothrow) CHomunDataSaveADBWork(owner->GetAccountID(), owner->GetCharacterID());
		if (work != NULL)
		{
			owner->m_pcBattle.GetHomunDBFmt(work->m_HomunData);
			if (!NAsyncDBMgr::GetObj()->RequestWork(work))
				delete work;
		}
	}
}

// OFFSET: 0x005929E4
// FUNCTION: fn_08533
void CNpcHomun::ParseSpiritsSaveInfo()
{
	m_spiritsTime.clear();
	const int ids[2] = { 0x261, 0x262 };
	unsigned long curTime = timeGetTime();
	for (int i = 0; i < 2; ++i)
	{
		EFFECTIVE_INFO* info = GetEffectiveInfo(ids[i]);
		if (info == NULL)
		{
			continue;
		}
		for (int v = 0; v < 3; ++v)
		{
			for (int shift = 0; shift < 30; shift += 10)
			{
				int sec = ((info->val[v] >> shift) & 0x3ff) * 1000;
				if (sec > 0)
				{
					m_spiritsTime.insert(curTime + sec);
				}
			}
		}
		ResetEffective(ids[i], 0);
	}
	if (!m_spiritsTime.empty())
	{
		NotifySpiritsInfo();
	}
}

// OFFSET: 0x00592BF4
// FUNCTION: fn_08538
void CNpcHomun::SetEffectiveSpiritsSaveInfo()
{
	if (m_spiritsTime.empty())
	{
		return;
	}
	const int ids[2] = { 0x261, 0x262 };
	ResetEffective(ids[0], 0);
	ResetEffective(ids[1], 0);
	unsigned long curTime = timeGetTime();
	SPIRITS_TIME_CONTAINER::iterator it = m_spiritsTime.begin();
	for (int i = 0; i < 2; ++i)
	{
		EFFECTIVE_INFO info;
		memset(&info, 0, sizeof(info));
		bool any = false;
		for (int v = 0; v < 3; ++v)
		{
			for (int shift = 0; shift < 30; shift += 10)
			{
				if (it == m_spiritsTime.end())
				{
					if (any)
					{
						SetEffective(ids[i], 100, info.val[0], info.val[1], info.val[2], 0);
					}
					return;
				}
				int sec = (*it - curTime) / 1000;
				if (sec > 0)
				{
					info.val[v] |= sec << shift;
				}
				++it;
				any = true;
			}
		}
		SetEffective(ids[i], 100, info.val[0], info.val[1], info.val[2], 0);
	}
}

// OFFSET: 0x00591EA2
// FUNCTION: fn_08519
CActor::SKILL_RETURN CNpcHomun::MH_STYLE_CHANGE()
{
	// toggles the style (EFST_STYLE_CHANGE): on if off, off if on
	if (GetEffective(EFST_STYLE_CHANGE, 0) != 0)
	{
		ResetEffective(EFST_STYLE_CHANGE, 0);
	}
	else
	{
		SetEffective(EFST_STYLE_CHANGE, 0x270f, 1, 0, 0, 0);
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00591EE5
// FUNCTION: fn_08520
void CNpcHomun::MH_STYLE_CHANGEoperation(const bool in_bFighter)
{
	if (GetEffective(EFST_STYLE_CHANGE, 0) != 1 || (int)m_spiritsTime.size() >= 10)
	{
		return;
	}
	const int chance = in_bFighter ? m_characterInfo.clevel / 2 : 20 + m_characterInfo.clevel / 5;
	if (GetServerRandom(0, 20000) % 100 < chance)
	{
		AddSpirits(1);
	}
}

// OFFSET: 0x005912E4
// FUNCTION: fn_08510
CActor::SKILL_RETURN CNpcHomun::MH_PAIN_KILLER(CCharacter* in_cpTarget, const int in_Level)
{
	static SK_MH_PAIN_KILLER* cpSK_MH_PAIN_KILLER = (SK_MH_PAIN_KILLER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MH_PAIN_KILLER);
	in_cpTarget->SetEffective(EFST_PAIN_KILLER, cpSK_MH_PAIN_KILLER->GetDelayTime(in_Level), -10 * in_Level, m_characterInfo.clevel * in_Level * 200 / 150, 0, 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00590143
// FUNCTION: fn_08495
CActor::SKILL_RETURN CNpcHomun::MH_ANGRIFFS_MODUS(const int in_Level)
{
	static SK_MH_ANGRIFFS_MODUS* cpSK_MH_ANGRIFFS_MODUS = (SK_MH_ANGRIFFS_MODUS*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MH_ANGRIFFS_MODUS);
	SetEffective(EFST_ANGRIFFS_MODUS, cpSK_MH_ANGRIFFS_MODUS->GetDelayTime(in_Level), in_Level, 0, 0, 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00590C1B
// FUNCTION: fn_08504
CActor::SKILL_RETURN CNpcHomun::MH_LIGHT_OF_REGENE(CPC* in_cpOwner, const int in_Level)
{
	static SK_MH_LIGHT_OF_REGENE* cpSK_MH_LIGHT_OF_REGENE = (SK_MH_LIGHT_OF_REGENE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MH_LIGHT_OF_REGENE);
	in_cpOwner->SetEffective(EFST_LIGHT_OF_REGENE, cpSK_MH_LIGHT_OF_REGENE->GetDelayTime(in_Level), in_Level, 0, 0, 0);
	m_relation = (float)GetServerRandom(0x2ef, 0x352);
	ModifyRelationship(0.0f);
	return SKILL_RETURN_SUCCESS;
}

namespace SkillStuff
{
	const std::vector<CActor*> GetNeighborActorList(CMapRes* in_cpMapRes, int in_X, int in_Y, int in_Range);
}

// OFFSET: 0x005905E4
// FUNCTION: fn_08498
CActor::SKILL_RETURN CNpcHomun::MH_ERASER_CUTTER(CCharacter* in_cpTarget, SKILLATTACK_MSG& io_Msg)
{
	static SK_MH_ERASER_CUTTER* cpSK_MH_ERASER_CUTTER = (SK_MH_ERASER_CUTTER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MH_ERASER_CUTTER);
	io_Msg.m_HitCount = 6;
	io_Msg.m_Flag = 1;
	io_Msg.Property = (char)cpSK_MH_ERASER_CUTTER->GetSkillProperty(io_Msg.m_SKLevel);
	return SkillAttack(&io_Msg, cpSK_MH_ERASER_CUTTER->GetATKPercent(io_Msg.m_SKLevel), 0x64, false) ? SKILL_RETURN_SUCCESS : SKILL_RETURN_FAIL;
}

// OFFSET: 0x00591091
// FUNCTION: fn_08508
CActor::SKILL_RETURN CNpcHomun::MH_NEEDLE_OF_PARALYZE(CCharacter* in_cpTarget, SKILLATTACK_MSG& io_Msg)
{
	static SK_MH_NEEDLE_OF_PARALYZE* cpSK_MH_NEEDLE_OF_PARALYZE = (SK_MH_NEEDLE_OF_PARALYZE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MH_NEEDLE_OF_PARALYZE);
	if (SkillAttack(&io_Msg, cpSK_MH_NEEDLE_OF_PARALYZE->GetATKPercent(io_Msg.skLevel), 0x64, false))
	{
		int b;
		int a;
		in_cpTarget->GetParameterValue(VAR_STANDARD_VIT, a);
		in_cpTarget->GetParameterValue(VAR_STANDARD_LUK, b);
		const int percent = cpSK_MH_NEEDLE_OF_PARALYZE->GetParalyzePercent(io_Msg.skLevel) - (a + b) / 20;
		GetOwner();
		if (GetServerRandom(0, 20000) % 100 < percent)
		{
			in_cpTarget->SetEffective(EFST_NEEDLE_OF_PARALYZE, max(5000, (io_Msg.skLevel * 5 - a / 10) * 1000), io_Msg.skLevel, 0, 0, 0);
		}
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x005911CF
// FUNCTION: fn_08509
CActor::SKILL_RETURN CNpcHomun::MH_OVERED_BOOST(CPC* in_cpOwner, const int in_Level)
{
	static SK_MH_OVERED_BOOST* cpSK_MH_OVERED_BOOST = (SK_MH_OVERED_BOOST*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MH_OVERED_BOOST);
	if (in_cpOwner == NULL)
		return SKILL_RETURN_FAIL_CONDITION;
	if (in_cpOwner->GetState() == CHARACTER_STATE_DEAD)
		return SKILL_RETURN_FAIL_CONDITION;
	in_cpOwner->SetEffective(EFST_OVERED_BOOST, cpSK_MH_OVERED_BOOST->GetDelayTime(in_Level), cpSK_MH_OVERED_BOOST->GetFleeValue(in_Level), cpSK_MH_OVERED_BOOST->GetASPDValue(in_Level), 0, 0);
	SetEffective(EFST_OVERED_BOOST, cpSK_MH_OVERED_BOOST->GetDelayTime(in_Level), cpSK_MH_OVERED_BOOST->GetFleeValue(in_Level), cpSK_MH_OVERED_BOOST->GetASPDValue(in_Level), 0, 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00591A07
// FUNCTION: fn_08516
CActor::SKILL_RETURN CNpcHomun::MH_SONIC_CLAW(CCharacter* in_cpTarget, SKILLATTACK_MSG& io_Msg)
{
	static CSkillTypeInfo* cp = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MH_SONIC_CLAW);
	if (in_cpTarget == this)
	{
		if (!GetEffective(EFST_MIDNIGHT_FRENZY_POSTDELAY, 0))
			return SKILL_RETURN_FAIL_CONDITION;
		const unsigned long ownerAID = m_npcStateUpdater.m_npcStateInfo.enemyAID;
		if (ownerAID == 0)
			return SKILL_RETURN_FAIL_CONDITION;
		CCharacter* cpOwner = CCharacterMgr::GetObj()->FindCharacter(ownerAID, 4);
		if (!cpOwner || !IsMyArea(cpOwner, 1))
			return SKILL_RETURN_FAIL_CONDITION;
		io_Msg.targetAID = cpOwner->GetAccountID();
		ResetEffective(EFST_MIDNIGHT_FRENZY_POSTDELAY, 0);
	}
	io_Msg.m_HitCount = (short)(int)m_spiritsTime.size();
	const int percent = m_characterInfo.clevel * io_Msg.skLevel * 0x28 / 0x96;
	if (SkillAttack(&io_Msg, percent, 0x64, false))
	{
		SetEffective(EFST_SONIC_CLAW_POSTDELAY, 0x7d0, 1, 0, 0, 0);
		return SKILL_RETURN_SUCCESS;
	}
	return SKILL_RETURN_FAIL;
}

// OFFSET: 0x005918A4
// FUNCTION: fn_08515
CActor::SKILL_RETURN CNpcHomun::MH_SILVERVEIN_RUSH(const int in_Level)
{
	static SK_MH_SILVERVEIN_RUSH* cpSK_MH_SILVERVEIN_RUSH = (SK_MH_SILVERVEIN_RUSH*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MH_SILVERVEIN_RUSH);
	MinusSpirits(1);
	ResetEffective(EFST_SONIC_CLAW_POSTDELAY, 0);
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_MH_SILVERVEIN_RUSH;
	msg.targetAID = m_npcStateUpdater.m_npcStateInfo.enemyAID;
	msg.m_SKLevel = (short)in_Level;
	msg.skLevel = (short)in_Level;
	msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
	msg.actionType = ACTION_SKILL;
	msg.m_HitCount = 1;
	const int percent = m_characterInfo.clevel * in_Level * 150 / 100;
	SKILL_RETURN result;
	if (SkillAttack(&msg, percent, 0x64, false))
	{
		CCharacter* cpTarget = CCharacterMgr::GetObj()->FindCharacter(msg.targetAID, 4);
		if (cpTarget)
			SetHandicapState(BODY_STUN, cpTarget, cpSK_MH_SILVERVEIN_RUSH->GetStunPercent(in_Level) * 10, 0, 0, 0, 0);
		SetEffective(EFST_SILVERVEIN_RUSH_POSTDELAY, 0x7d0, 1, 0, 0, 0);
		result = SKILL_RETURN_SUCCESS;
	}
	else
		result = SKILL_RETURN_FAIL;
	return result;
}

// OFFSET: 0x00590EDB
// FUNCTION: fn_08507
CActor::SKILL_RETURN CNpcHomun::MH_MIDNIGHT_FRENZY(const int in_Level)
{
	static SK_MH_MIDNIGHT_FRENZY* cpSK_MH_MIDNIGHT_FRENZY = (SK_MH_MIDNIGHT_FRENZY*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MH_MIDNIGHT_FRENZY);
	const int spirits = (int)m_spiritsTime.size();
	SKILL_RETURN result = SKILL_RETURN_FAIL;
	MinusSpirits(2);
	ResetEffective(EFST_SILVERVEIN_RUSH_POSTDELAY, 0);
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_MH_SONIC_CLAW + 1;
	msg.targetAID = m_npcStateUpdater.m_npcStateInfo.enemyAID;
	msg.m_HitCount = 8;
	msg.m_SKLevel = (short)in_Level;
	msg.skLevel = (short)in_Level;
	msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
	msg.actionType = ACTION_SKILL;
	msg.m_Flag = 1;
	const int percent = m_characterInfo.clevel * in_Level * 300 / 150;
	if (SkillAttack(&msg, percent, 0x64, false))
	{
		CCharacter* cpTarget = CCharacterMgr::GetObj()->FindCharacter(msg.targetAID, 4);
		if (cpTarget)
			SetHandicapState(HEALTH_FEAR, cpTarget, cpSK_MH_MIDNIGHT_FRENZY->GetFearPercent(in_Level) * spirits * 10, 0, 0, 0, 0);
		std::map<unsigned short, HO_SKINFO>::iterator it = m_skill.find(SKID_MH_SONIC_CLAW);
		if (it != m_skill.end())
		{
			const short jobType = GetJobType();
			const int& level = it->second.level;
			SetEffective(EFST_MIDNIGHT_FRENZY_POSTDELAY, 0x7d0, level, g_skillTypeInfoMgr.IsNextLevelUpgradable(SKID_MH_SONIC_CLAW, (unsigned short)level, jobType), 0, 0);
		}
		result = SKILL_RETURN_SUCCESS;
	}
	return result;
}

// OFFSET: 0x00591B45
// FUNCTION: fn_08517
CActor::SKILL_RETURN CNpcHomun::MH_STAHL_HORN(CCharacter* in_cpTarget, SKILLATTACK_MSG& io_Msg)
{
	static SK_MH_STAHL_HORN* cpSK_MH_STAHL_HORN = (SK_MH_STAHL_HORN*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MH_STAHL_HORN);
	io_Msg.Property = (char)(GetEffective(EFST_GOLDENE_FERSE, 0) ? 6 : cpSK_MH_STAHL_HORN->GetProperty());
	const int percent = m_characterInfo.clevel * (io_Msg.skLevel + 5) * 100 / 100;
	if (SkillAttack(&io_Msg, percent, 0x64, false))
	{
		KnockBack(in_cpTarget, cpSK_MH_STAHL_HORN->GetKnockbackDistance(io_Msg.skLevel));
		SetHandicapState(BODY_STUN, in_cpTarget, cpSK_MH_STAHL_HORN->GetStunPercent(io_Msg.skLevel) * 10, 0, 0, 0, 0);
		return SKILL_RETURN_SUCCESS;
	}
	return SKILL_RETURN_FAIL;
}

// OFFSET: 0x005906A0
// FUNCTION: fn_08499
CActor::SKILL_RETURN CNpcHomun::MH_GOLDENE_FERSE(const int in_Level)
{
	static SK_MH_GOLDENE_FERSE* cpSK_MH_GOLDENE_FERSE = (SK_MH_GOLDENE_FERSE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MH_GOLDENE_FERSE);
	SetEffective(EFST_GOLDENE_FERSE, cpSK_MH_GOLDENE_FERSE->GetDelayTime(in_Level), cpSK_MH_GOLDENE_FERSE->GetFleeValue(in_Level), cpSK_MH_GOLDENE_FERSE->GetAspdPercent(in_Level), cpSK_MH_GOLDENE_FERSE->GetPROPERTY_SAINTPercent(in_Level), 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00590840
// FUNCTION: fn_08501
CActor::SKILL_RETURN CNpcHomun::MH_HEILIGE_STANGE(CCharacter* in_cpTarget, SKILLATTACK_MSG& in_Msg)
{
	static SK_MH_HEILIGE_STANGE* cpSK_MH_HEILIGE_STANGE = (SK_MH_HEILIGE_STANGE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MH_HEILIGE_STANGE);
	const int range = cpSK_MH_HEILIGE_STANGE->GetSplashRange(in_Msg.skLevel);
	const int percent = (in_Msg.skLevel + 2) * m_characterInfo.clevel * 250 / 150;
	int x;
	int y;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, x);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, y);
	MSG_TYPE2_THREEDWORD args((unsigned short)in_Msg.SKID, (short)in_Msg.skLevel, 0);  // 0x5908cc: SplashAttack reads all three
	SplashAttack(percent, (short)x, (short)y, 0, range, range, m_myParentAID, &args, percent, 1);
	NotifyUseSkill((unsigned short)in_Msg.SKID, in_cpTarget->GetAccountID(), GetAccountID(), in_Msg.skLevel, true);
	return SKILL_RETURN_SUCCESS;
}

namespace
{
// OFFSET: 0x0058FFE5
// FUNCTION: fn_08492
bool IsEnableCreate_MH_STEINWAND(CMapRes* in_cpMap, int in_X, int in_Y)
{
	std::vector<CSkill*> list;
	CCharacterMgr::GetObj()->GetSkillList(in_X, in_Y, list, NULL, in_cpMap);
	for (std::vector<CSkill*>::iterator it = list.begin(); it != list.end(); ++it)
	{
		CSkill* skill = *it;
		const int job = skill->m_jobByte;  // 0x53cd62: by the ground object's job, Safety Wall or Pneuma of any skill
		if (job == JT_SAFETYWALL || job == JT_PNEUMA || skill->GetSKID() == SKID_MH_STEINWAND)
			return false;
	}
	return true;
}
}

// OFFSET: 0x00591C59
// FUNCTION: fn_08518
CActor::SKILL_RETURN CNpcHomun::MH_STEINWAND(const int in_Level)
{
	static SK_MH_STEINWAND* cpSK_MH_STEINWAND = (SK_MH_STEINWAND*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MH_STEINWAND);
	const int hp = GetMaxSP() + ((short)m_characterInfo.clevel + m_characterInfo.Int) * 0x41 + in_Level * 0x12c;
	const int defCount = cpSK_MH_STEINWAND->GetDefenceCount(in_Level);
	int created = 0;
	const unsigned long uid = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	if (IsEnableCreate_MH_STEINWAND(GetMapRes(), m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos))
	{
		if (CCharacterMgr::GetObj()->CreateSkill2(uid, m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, GetMapRes(),
			0x7e, GetAccountID(), cpSK_MH_STEINWAND->GetDelayTime(in_Level) + timeGetTime(), (short)in_Level, SKID_MH_STEINWAND,
			defCount, hp, 0, -1))  // base: job 0x7e, SKID 0x1f61, par1 defCount, par2 hp, cellflag 0, radius -1
			created = 1;
	}
	CPC* owner = GetOwner();
	if (owner != NULL)
	{
		int x = 0;
		int y = 0;
		owner->GetParameterValue(VAR_CURXPOS, x);
		owner->GetParameterValue(VAR_CURYPOS, y);
		if (IsEnableCreate_MH_STEINWAND(GetMapRes(), x, y))
		{
			if (CCharacterMgr::GetObj()->CreateSkill2(uid, x, y, GetMapRes(), 0x7e, GetAccountID(),
				cpSK_MH_STEINWAND->GetDelayTime(in_Level) + timeGetTime(), (short)in_Level, SKID_MH_STEINWAND, defCount, hp, 0, -1))
				++created;
		}
	}
	SetInstantVar((CInstantVar::enumVAR)0x42, created);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x0059216A
// FUNCTION: fn_08522
CActor::SKILL_RETURN CNpcHomun::MH_TINDER_BREAKER(CCharacter* in_cpTarget, SKILLATTACK_MSG& in_Msg)
{
	static CSkillTypeInfo* cp = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MH_TINDER_BREAKER);
	MinusSpirits(1);
	PosInfo a;
	PosInfo b;
	a.x = m_pathInfo.m_moveInfo.xPos;
	a.y = m_pathInfo.m_moveInfo.yPos;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, b.x);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, b.y);
	const int dir = GetDirection(b, a);
	PosInfo dest;
	GetForwardPosition(b.x, b.y, dir, 1, dest);
	CCharacterMgr::GetObj()->SendMsg(this, this, CM_MOVE_STOP, dest.x, dest.y, 1, MSGpar::CVar());
	const int percent = (GetStrValue() * 3 + in_Msg.skLevel * 100) * m_characterInfo.clevel / 0x78;
	if (SkillAttack(&in_Msg, percent, 0x64, false))
		SetEffective(EFST_TINDER_BREAKER_POSTDELAY, 0x7d0, in_cpTarget->GetAccountID(), 0, 0, 0);
	int v;
	in_cpTarget->GetParameterValue(VAR_STR, v);
	int dur = (GetStrValue() / 7 - v / 10) * 1000;
	if (dur <= 0)
		dur = in_Msg.skLevel * 1000;
	SetEffective(EFST_TINDER_BREAKER, dur, in_cpTarget->GetAccountID(), 0, 0, 0);
	in_cpTarget->SetEffective(EFST_TINDER_BREAKER, dur, GetAccountID(), 0, 0, 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x005901DA
// FUNCTION: fn_08496
CActor::SKILL_RETURN CNpcHomun::MH_CBC(const int in_Level)
{
	static CSkillTypeInfo* cp = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MH_CBC);
	const unsigned long targetAID = GetEffective(EFST_TINDER_BREAKER_POSTDELAY, 0);
	CCharacter* tgt = CCharacterMgr::GetObj()->FindCharacter(targetAID, 4);
	if (tgt == NULL)
	{
		SkillUseAck(SKID_MH_CBC, 0, false, USESKILL_FAIL_TOTARGET);
		return SKILL_RETURN_FAIL_CONDITION;
	}
	MinusSpirits(1);
	ResetEffective(EFST_TINDER_BREAKER_POSTDELAY, 0);
	int v = 0;
	tgt->GetParameterValue(VAR_STR, v);
	int dur = (GetStrValue() / 7 - v / 10) * 1000;
	if (dur <= 0)
		dur = in_Level * 1000;
	const int val1 = (in_Level * 100 + (short)m_characterInfo.clevel) * 4;
	const int val2 = (short)GetDexValue() / 10 + (short)m_characterInfo.clevel / 5 + in_Level * 10;
	tgt->SetEffective(EFST_CBC, dur, val1, val2, 0, 0);
	SetEffective(EFST_CBC_POSTDELAY, 0x7d0, tgt->GetAccountID(), 0, 0, 0);
	SetEffective(EFST_TINDER_BREAKER, dur, tgt->GetAccountID(), 0, 0, 0);
	tgt->SetEffective(EFST_TINDER_BREAKER, dur, GetAccountID(), 0, 0, 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x005903AD
// FUNCTION: fn_08497
CActor::SKILL_RETURN CNpcHomun::MH_EQC(const int in_Level)
{
	static SK_MH_EQC* cpSK_MH_EQC = (SK_MH_EQC*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MH_EQC);
	const unsigned long targetAID = GetEffective(EFST_CBC_POSTDELAY, 0);
	CCharacter* tgt = CCharacterMgr::GetObj()->FindCharacter(targetAID, 4);
	if (tgt == NULL)
	{
		SkillUseAck(SKID_MH_CBC + 1, 0, false, USESKILL_FAIL_TOTARGET);
		return SKILL_RETURN_FAIL_CONDITION;
	}
	int classType = 0;
	tgt->GetParameterValue(VAR_CLASS, classType);
	if (classType == 1)
	{
		SkillUseAck(SKID_MH_CBC, 0, false, USESKILL_FAIL_TOTARGET);
		return SKILL_RETURN_FAIL_CONDITION;
	}
	MinusSpirits(2);
	ResetEffective(EFST_CBC_POSTDELAY, 0);
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_MH_CBC + 1;
	msg.targetAID = tgt->GetAccountID();
	msg.m_HitCount = 1;
	msg.m_SKLevel = (short)in_Level;
	msg.skLevel = (short)in_Level;
	msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
	msg.actionType = ACTION_SKILL;
	int hp = 0;
	tgt->GetParameterValue(VAR_HP, hp);
	msg.par1 = hp - m_characterInfo.hp;
	if (msg.par1 <= 0)
		msg.par1 = GetMaxHP();
	msg.msgtype = 1;
	if (SkillAttack(&msg, 100, 100, false))
	{
		const int dur = (int)((float)(short)m_characterInfo.clevel / AEGIS_F7(50.0) + (float)(short)msg.skLevel * AEGIS_F7(0.5)) * 1000;
		// base: called on the target (esi), this is the source
		SetHandicapState(BODY_STUN, tgt, 1000, 0, dur, 0, 0);
		UpdateEffectiveTime(0x258, 1000);
		if (tgt->IsActor())
			static_cast<CActor*>(tgt)->UpdateEffectiveTime(0x258, 1000);
		tgt->SetEffective(EFST_EQC, (short)msg.skLevel * 2000, (short)msg.skLevel, 0, 0, 0);
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x0059234B
// FUNCTION: fn_08523
CActor::SKILL_RETURN CNpcHomun::MH_VOLCANIC_ASH(const int in_X, const int in_Y, const int in_Level)
{
	static SK_MH_VOLCANIC_ASH* cp = (SK_MH_VOLCANIC_ASH*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MH_VOLCANIC_ASH);
	const unsigned long uid = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	if (CCharacterMgr::GetObj()->CreateSkill2(uid, in_X, in_Y, GetMapRes(), 0xf7, GetAccountID(),
		cp->GetDelayTime(in_Level) + timeGetTime(), (short)in_Level, SKID_MH_VOLCANIC_ASH, 1, 0, 0, -1))
		SetInstantVar((CInstantVar::enumVAR)0x45, GetInstantVar((CInstantVar::enumVAR)0x45) + 1);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x0059246A
// FUNCTION: fn_08524
void CNpcHomun::MH_VOLCANIC_ASH_OnTouched(CCharacter* in_cpTarget, const unsigned long in_SkillObjAID, const int in_Level, const int in_Par, const short in_Par2)
{
	if (!in_cpTarget->IsTarget(this, 0))  // 0x53dc95
		return;
	static SK_MH_VOLCANIC_ASH* cp = (SK_MH_VOLCANIC_ASH*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MH_VOLCANIC_ASH);
	if (in_cpTarget->GetEffective(EFST_VOLCANIC_ASH, 0))
		CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_SETINVINCIBLE, 0x1f4, 0x1f54, 0, MSGpar::CVar());
	else
		in_cpTarget->SetEffective(EFST_VOLCANIC_ASH, in_Par2 * 8000, 1, 0, 0, 0);  // 0x5924da
}

// OFFSET: 0x0059097C
// FUNCTION: fn_08502
CActor::SKILL_RETURN CNpcHomun::MH_LAVA_SLIDE(const int in_X, const int in_Y, const int in_Level)
{
	static SK_MH_LAVA_SLIDE* cp = (SK_MH_LAVA_SLIDE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MH_LAVA_SLIDE);
	const unsigned long group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	const int radius = cp->GetSplashRange(in_Level);
	if (CCharacterMgr::GetObj()->CreateSkill3(0xf6, GetMapRes(), in_X, in_Y, group, (char)radius, GetAccountID(),
		cp->GetDelayTime(in_Level) + timeGetTime(), (short)in_Level, 0x1f69, 5, 0, 0))
		SetInstantVar((CInstantVar::enumVAR)0x44, 1);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00590AA1
// FUNCTION: fn_08503
void CNpcHomun::MH_LAVA_SLIDE_OnTouched(CCharacter* in_cpTarget, const unsigned long in_SkillObjAID, const int in_Par, const int in_Par2, const short in_Level)
{
	static SK_MH_LAVA_SLIDE* cp = (SK_MH_LAVA_SLIDE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MH_LAVA_SLIDE);
	if (in_cpTarget->IsTarget(this, 0))
	{
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_MH_LAVA_SLIDE;
		msg.targetAID = in_cpTarget->GetAccountID();  // base: the touched character
		msg.m_SKLevel = in_Level;
		msg.skLevel = in_Level;
		msg.m_HitCount = 1;
		msg.srcAID = in_SkillObjAID;
		msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
		const int stat = m_characterInfo.clevel;
		msg.actionType = ACTION_SPLASH;
		const int percent = (in_Level * 10 + stat) * stat * 2 / 100;
		if (SkillAttack(&msg, percent, 0x64, false))
		{
			int state = 0;
			in_cpTarget->GetParameterValue(VAR_BODYSTATE, state);
			if (!(state & 0x1e))
				SetHandicapState(BODY_BURNNING, in_cpTarget, in_Level * 100, 0, 0, 0, 0);
		}
		CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_SETINVINCIBLE, 0x7d0, 0x1f69, 0, MSGpar::CVar());
		CCharacterMgr::GetObj()->SendMsg(this, in_SkillObjAID, CM_SKILLOBJ_DECLIFECOUNT, 0, 0, 0, MSGpar::CVar());
	}
}

// OFFSET: 0x0059139C
// FUNCTION: fn_08511
CActor::SKILL_RETURN CNpcHomun::MH_POISON_MIST(const int in_X, const int in_Y, const int in_Level)
{
	static SK_MH_POISON_MIST* cp = (SK_MH_POISON_MIST*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MH_POISON_MIST);
	const unsigned long group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	if (CCharacterMgr::GetObj()->CreateSkill3(0xf5, GetMapRes(), in_X, in_Y, group, (char)cp->GetGNDRange((short)in_Level),
		GetAccountID(), cp->GetMistDelayTime(in_Level) + timeGetTime(), (short)in_Level, 0x1f54, 1, 0, 0))
		SetInstantVar((CInstantVar::enumVAR)0x3f, GetInstantVar((CInstantVar::enumVAR)0x3f) + 1);
	return SKILL_RETURN_SUCCESS;
}
// OFFSET: 0x005914CB
// FUNCTION: fn_08512
void CNpcHomun::MH_POISON_MIST_OnTouched(CCharacter* in_cpTarget, const unsigned long in_SkillObjAID, const int in_Par, const int in_Par2, const short in_Level)
{
	static SK_MH_POISON_MIST* cp = (SK_MH_POISON_MIST*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MH_POISON_MIST);
	if (in_cpTarget->IsTarget(this, 0))
	{
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_MH_POISON_MIST;
		msg.targetAID = in_cpTarget->GetAccountID();  // base: the touched character
		msg.m_SKLevel = in_Level;
		msg.skLevel = in_Level;
		msg.m_HitCount = 1;
		msg.srcAID = in_SkillObjAID;
		msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
		const int level = in_Level;
		msg.actionType = ACTION_SPLASH;
		if (SkillAttack(&msg, m_characterInfo.clevel * level * 40 / 100, 0x64, false))
		{
			int state;
			in_cpTarget->GetParameterValue(VAR_HEALTHSTATE, state);
			if (!(state & 0x10))
				SetHandicapState(HEALTH_BLIND, in_cpTarget, cp->GetBlindPercent(level), 0,
					cp->GetBlindDelayTime(level), 0, 0);
		}
		CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_SETINVINCIBLE, cp->GetInvinsibleTime(level), SKID_MH_POISON_MIST, 0, MSGpar::CVar());
	}
}

// OFFSET: 0x00590CE5
// FUNCTION: fn_08505
CActor::SKILL_RETURN CNpcHomun::MH_MAGMA_FLOW(const int in_Level)
{
	static SK_MH_MAGMA_FLOW* cpSK_MH_MAGMA_FLOW = (SK_MH_MAGMA_FLOW*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MH_MAGMA_FLOW);
	SetEffective(EFST_MAGMA_FLOW, cpSK_MH_MAGMA_FLOW->GetDelayTime(in_Level), cpSK_MH_MAGMA_FLOW->GetOperatePercent(in_Level), in_Level, 0, 0);
	return SKILL_RETURN_SUCCESS;
}

namespace SkillStuff
{
const std::vector<CActor*> GetNeighborActorList(CMapRes* in_cpMapRes, int in_X, int in_Y, int in_Range);
}

namespace SkillStuff
{
// the functor the skills hand to an area; the 2013 RTTI names it as the base of every *operation
class Operation_BT
{
public:
	virtual void operator()(CActor* in_cpActor) const = 0;
};
// name ours: the base walks the list that GetNeighborActorList returns in an inlined helper
inline void ForEachActor(const std::vector<CActor*>& in_List, const Operation_BT& in_Op)
{
	for (std::vector<CActor*>::const_iterator it = in_List.begin(); it != in_List.end(); ++it)
		in_Op(*it);
}
}

namespace
{
class MH_MAGMA_FLOWSplashOperation : public SkillStuff::Operation_BT
{
public:
	// OFFSET: 0x0058FCE2
	// FUNCTION: fn_08486
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor == m_self)
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_MH_MAGMA_FLOW;
		msg.targetAID = in_cpActor->GetAccountID();
		msg.m_Flag = 0;
		msg.m_HitCount = 1;
		msg.m_SKLevel = -1;
		msg.skLevel = (short)m_level;
		msg.actionType = ACTION_SPLASH;
		msg.m_Cell1 = (short)m_x;
		msg.m_Cell2 = (short)m_y;
		static_cast<CActor*>(m_self)->SkillAttack(&msg, m_percent, 100, false);
	}
	MH_MAGMA_FLOWSplashOperation(CNpcHomun* self, int level, int x, int y, int percent)
		: m_self(self), m_level(level), m_x(x), m_y(y), m_percent(percent) {}
	CNpcHomun* m_self;
	int m_level;
	int m_x;
	int m_y;
	int m_percent;
};
}

// OFFSET: 0x00590D8A
// FUNCTION: fn_08506
void CNpcHomun::MH_MAGMA_FLOWoperation()
{
	static SK_MH_MAGMA_FLOW* cpSK_MH_MAGMA_FLOW = (SK_MH_MAGMA_FLOW*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MH_MAGMA_FLOW);
	const int chance = GetEffective(EFST_MAGMA_FLOW, 0);
	if (chance == 0)
		return;
	if (GetServerRandom(0, 0x4e20) % 100 < chance)
	{
		const int lvl = GetEffective(EFST_MAGMA_FLOW, 1);
		SkillStuff::ForEachActor(
			SkillStuff::GetNeighborActorList(GetMapRes(), m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, cpSK_MH_MAGMA_FLOW->GetSplashRange(lvl)),
			MH_MAGMA_FLOWSplashOperation(this, lvl, m_pathInfo.GetXPos(), m_pathInfo.GetYPos(),
				((short)m_characterInfo.clevel * 3 + lvl * 100) * (short)m_characterInfo.clevel / 0x78));
	}
}

namespace
{
class MH_XENO_SLASHEROperation : public SkillStuff::Operation_BT
{
public:
	// OFFSET: 0x0058FD59
	// FUNCTION: fn_08487
	virtual void operator()(CActor* in_cpActor) const
	{
		if (m_self == in_cpActor)
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_MH_XENO_SLASHER;
		msg.targetAID = in_cpActor->GetAccountID();
		msg.m_HitCount = 6;
		msg.m_SKLevel = -1;
		msg.skLevel = (short)m_level;
		msg.m_Cell1 = (short)m_x;
		msg.m_Cell2 = (short)m_y;
		msg.actionType = ACTION_SPLASH;
		msg.Property = (unsigned char)m_property;
		msg.m_Flag = 1;
		const int percent = m_percent;
		if (static_cast<CActor*>(m_self)->SkillAttack(&msg, percent, 100, false))
			m_self->SetHandicapState(HEALTH_BLOODING, in_cpActor, m_level * 10, 0, 0, 0, 0);
	}
	MH_XENO_SLASHEROperation(CNpcHomun* self, int level, int x, int y, int property, int percent)
		: m_self(self), m_level(level), m_x(x), m_y(y), m_property(property), m_percent(percent) {}
	CNpcHomun* m_self;
	int m_level;
	int m_x;
	int m_y;
	int m_property;
	int m_percent;
};
}

// OFFSET: 0x00592543
// FUNCTION: fn_08525
CActor::SKILL_RETURN CNpcHomun::MH_XENO_SLASHER(const int in_X, const int in_Y, const int in_Level)
{
	static SK_MH_XENO_SLASHER* cp = (SK_MH_XENO_SLASHER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MH_XENO_SLASHER);
	const int ATKPercent = cp->GetATKPercent(in_Level);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(GetMapRes(), in_X, in_Y, cp->GetSplashRange(in_Level)),
		MH_XENO_SLASHEROperation(this, in_Level, in_X, in_Y, cp->GetSkillProperty(in_Level), ATKPercent));
	return SKILL_RETURN_SUCCESS;
}

namespace {
// the summoned legion monster: after the delay it receives message 0x55
class CTask_MH_SUMMON_LEGION : public ActorScheduler::CTask {
public:
	// OFFSET: 0x0058FCC2
	// FUNCTION: fn_08485
	virtual bool operator()(CActor* in_cpActor) {
		CCharacterMgr::GetObj()->SendMsg(NULL, in_cpActor, CM_DISAPPEAR, 0, 0, 0, MSGpar::CVar());
		return true;
	}
	CTask_MH_SUMMON_LEGION(int in_Delay) : CTask(0x4b, timeGetTime()) {
		m_Time = timeGetTime() + in_Delay;
	}
	virtual ~CTask_MH_SUMMON_LEGION() {}
};
}

// OFFSET: 0x00591F4E
// FUNCTION: fn_08521
CActor::SKILL_RETURN CNpcHomun::MH_SUMMON_LEGION(CCharacter* in_cpTarget, const int in_Level)
{
	static SK_MH_SUMMON_LEGION* cp = (SK_MH_SUMMON_LEGION*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MH_SUMMON_LEGION);
	for (std::list<MYMOBDATA>::iterator it = m_myMobList.begin(); it != m_myMobList.end(); ++it)
		CCharacterMgr::GetObj()->SendMsg(this, it->AID, CM_DISAPPEAR, 0, 0, 0, MSGpar::CVar());
	m_myMobList.clear();
	int job = cp->GetSummonLegionJob(in_Level);
	int count = cp->GetMaxSummonCount(in_Level);
	int delay = cp->GetSummonLegionDelayTime(in_Level);
	for (int i = 0; i < count; ++i) {
		CNPC* mob = static_cast<CNPC*>(AddMonster(job, 1, 1));
		if (!mob)
			continue;
		mob->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_MH_SUMMON_LEGION(delay)));
		mob->SetEnemyAID(in_cpTarget->GetAccountID());
		mob->m_characterInfo.atk1 = (in_Level + 5) / 2 * 100;
		mob->m_characterInfo.def = (short)((in_Level + 1) * 40);
		const int hp = ((in_Level + 2) * 100 + m_characterInfo.clevel) * 10;
		mob->m_characterInfo.maxhp = hp;
		mob->m_characterInfo.hp = hp;
		mob->SetInstantVar((CInstantVar::enumVAR)0x40, max(100, ((20 - in_Level) * 2 - m_characterInfo.clevel / 10) * 10));
		mob->UpdateParameterValue(VAR_ASPD, 0);
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00591725
// FUNCTION: fn_08514
CActor::SKILL_RETURN CNpcHomun::MH_SILENT_BREEZE(CCharacter* in_cpTarget, const int in_Level)
{
	static SK_MH_SILENT_BREEZE* cp = (SK_MH_SILENT_BREEZE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MH_SILENT_BREEZE);
	int heal = (m_characterInfo.clevel + m_fullness) * 5;
	in_cpTarget->UpdateParameterValue(VAR_HP, heal);
	NotifyUseSkill(SKID_AL_HEAL, in_cpTarget->GetAccountID(), GetAccountID(), (AEGIS_USESKILL_LEVEL)heal, true);
	{
	in_cpTarget->ResetEffective(EFST_MANDRAGORA, 0);
	in_cpTarget->ResetEffective(EFST_HARMONIZE, 0);
	if (in_cpTarget->IsActor())
		static_cast<CActor*>(in_cpTarget)->ResetHandicapState(static_cast<CActor*>(in_cpTarget), HANDICAPSTATE_DEEPSLEEP);
	in_cpTarget->ResetEffective(EFST_SIREN, 0);
	in_cpTarget->ResetEffective(EFST_ILLUSION, 0);
	int value;
	in_cpTarget->GetParameterValue(VAR_BODYSTATE, value);
	if (value == 4)
		CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_TIME_BODYSTATE, 0, 0, 0, MSGpar::CVar());
	int value2;
	in_cpTarget->GetParameterValue(VAR_HEALTHSTATE, value2);
	if (value2 == 8)
		CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_TIME_HEALTHSTATE, 0, 0, 8, MSGpar::CVar());
	SetHandicapState(HEALTH_SILENCE, in_cpTarget, 10000, 0, cp->GetDelayTime(in_Level), 0, 0);  // 0x53c679
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x0059075E
// FUNCTION: fn_08500
CActor::SKILL_RETURN CNpcHomun::MH_GRANITIC_ARMOR(const int in_Level)
{
	static SK_MH_GRANITIC_ARMOR* cpSK_MH_GRANITIC_ARMOR = (SK_MH_GRANITIC_ARMOR*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MH_GRANITIC_ARMOR);
	const int delay = cpSK_MH_GRANITIC_ARMOR->GetDelayTime(in_Level);
	const int a = in_Level * 5;
	const int b = delay / 1000 * in_Level / 10;
	SetEffective(EFST_GRANITIC_ARMOR, delay, a, b, 0, 0);
	CPC* owner = GetOwner();
	if (owner != NULL)
		owner->SetEffective(EFST_GRANITIC_ARMOR, delay, a, b, 0, 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x0059164C
// FUNCTION: fn_08513
CActor::SKILL_RETURN CNpcHomun::MH_PYROCLASTIC(const int in_Level)
{
	static SK_MH_PYROCLASTIC* cpSK_MH_PYROCLASTIC = (SK_MH_PYROCLASTIC*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MH_PYROCLASTIC);
	const int delay = cpSK_MH_PYROCLASTIC->GetDelayTime(in_Level);
	const int v1 = in_Level * 2;
	const int v2 = m_characterInfo.clevel + in_Level * 10;
	SetEffective(EFST_PYROCLASTIC, delay, v1, v2, in_Level, 0);
	CPC* owner = GetOwner();
	if (owner != NULL)
		owner->SetEffective(EFST_PYROCLASTIC, delay, v1, v2, in_Level, 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x005926EC
// FUNCTION: fn_08529
void CNpcHomun::OnOpSkillToCharacterMER(const unsigned short in_SKID, const int in_Level, MSG_TYPE4_FIVEDWORD* in_pMsg)
{
	const int a = in_pMsg->data4;  // base +0xc: SP cost (SK_MH_*::OnMsg data4 = par3)
	const int b = in_pMsg->data5;  // base +0x10: skill level (data5 = skLevel)
	CCharacter* tgt = CCharacterMgr::GetObj()->FindCharacter((unsigned long)in_Level, 4);
	if (tgt == NULL)
		return;
	CSkillTypeInfo* ti = g_skillTypeInfoMgr.SearchSkillTypeInfo(in_SKID);
	if (ti == NULL)
	{
		SkillUseAck(in_SKID, 0, 0, USESKILL_FAIL);
		return;
	}
	const std::pair<bool, int> res = ti->IsSpellConditionGratify2nd(this, tgt, b, a);
	if (!res.first)
	{
		SkillUseAck(in_SKID, 0, 0, res.second);
		return;
	}
	SKILL_RETURN ret;
	switch (in_SKID)
	{
	case SKID_MH_SUMMON_LEGION:
		ret = MH_SUMMON_LEGION(tgt, b);
		break;
	case SKID_MH_PAIN_KILLER:
		ret = MH_PAIN_KILLER(tgt, b);
		break;
	case SKID_MH_SILENT_BREEZE:
		ret = MH_SILENT_BREEZE(tgt, b);
		break;
	default:
		return;
	}
	if (ret == SKILL_RETURN_SUCCESS)
	{
		UpdateParameterValue(VAR_SP, -a);
		BeginSkillPostDelay(in_SKID, b);
		NotifyUseSkill(in_SKID, (unsigned long)in_Level, GetAccountID(), b, true);
	}
}

// OFFSET: 0x005927DB
// FUNCTION: fn_08530
void CNpcHomun::OnOpSkillToGroundMER(const unsigned short in_SKID, const int in_Level, MSG_TYPE5_SIXDWORD* in_pMsg)
{
	const int x = in_pMsg->data1;
	const int y = in_pMsg->data2;
	const int cost = in_pMsg->data5;
	const int level = in_pMsg->data6;
	SKILL_RETURN ret;
	switch (in_SKID)
	{
	case SKID_MH_VOLCANIC_ASH:
		ret = MH_VOLCANIC_ASH(x, y, level);
		break;
	case SKID_MH_LAVA_SLIDE:
		ret = MH_LAVA_SLIDE(x, y, level);
		break;
	case SKID_MH_XENO_SLASHER:
		ret = MH_XENO_SLASHER(x, y, level);
		break;
	case SKID_MH_POISON_MIST:
		ret = MH_POISON_MIST(x, y, level);
		break;
	default:
		return;
	}
	if (ret != SKILL_RETURN_SUCCESS)
		return;
	UpdateParameterValue(VAR_SP, -cost);
	BeginSkillPostDelay(in_SKID, level);
	NotifyGroundSkillUsing(in_SKID, (short)level, (short)x, (short)y, timeGetTime());
}

// OFFSET: 0x0059289A
// FUNCTION: fn_08532
void CNpcHomun::OnTouchedSkillObjectMER(int par1, int par2, int par3)
{
	// 0x59289a: the 64-bit message; the fourth value holds the two coordinates
	const MSG_TYPE4_FIVEDWORD* data = (const MSG_TYPE4_FIVEDWORD*)par2;
	const unsigned long aid = (unsigned long)data->data1;
	const int level = (int)data->data2;
	const int skid = (int)data->data3;
	const int pos1 = (int)(data->data4 >> 16);
	const int pos2 = (unsigned short)data->data4;
#define TOUCH_SKID skid
#define TOUCH_ARGS_A aid, pos1, pos2, level
#define TOUCH_ARGS_B aid, pos1, pos2, level
	CCharacter* tgt = CCharacterMgr::GetObj()->FastFindCharacter((unsigned long)par1);
	if (tgt == NULL)
		return;
	if (GetMapRes() == 0 || tgt->GetMapRes() == 0)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("NpcHomunMutationSkill.cpp", 135,
			"CNpcHomun::OnTouchedSkillObjectMER, MapRes NULL, SKID(%d)\n", TOUCH_SKID);
		return;
	}
	int value;
	if (g_skillTypeInfoMgr.GetSkillPattern((unsigned short)TOUCH_SKID) == 2)
	{
		tgt->GetParameterValue(VAR_ISMAGICIMMUNE, value);
		if (value != 0)
			return;
	}
	if (tgt->GetEffective(EFST_BASILICA, 0) != 0)
		return;
	if (tgt->GetEffective(EFST_HOVERING, 0) != 0 && g_skillTypeInfoMgr.IsSkillCategory((unsigned short)TOUCH_SKID, 7))
		return;
	switch (TOUCH_SKID)
	{
	case 0x1f54:
		MH_POISON_MIST_OnTouched(tgt, TOUCH_ARGS_A);
		break;
	case 0x1f69:
		MH_LAVA_SLIDE_OnTouched(tgt, TOUCH_ARGS_A);
		break;
	case 0x1f6b:
		MH_VOLCANIC_ASH_OnTouched(tgt, TOUCH_ARGS_B);
		break;
	}
}
