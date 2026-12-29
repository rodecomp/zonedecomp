// PC3rd2_blreo.obj: the Shadow Chaser's Auto Shadow Spell and Strip Accessory and the Minstrel/Wanderer's Unlimited
// Humming Voice (base build PDB). OnThirdJobSkillOperateToCharacter calls them.
// The file name is part of the name of the anonymous-namespace class below (a hash of it).
#include "AegisChanges.h"
#include "GameNames.h"
#include <vector>
#include "PC.h"
#include "SkillID.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfoMgr.h"
#include "MSG_TYPE.h"
#include "CInstantVar.h"
#include "PCSkill.h"
#include "ZoneProcessStuff.h"
#include "Skills/SK_SC_AUTOSHADOWSPELL.h"
#include "Skills/SK_SC_STRIPACCESSARY.h"
#include "Skills/SK_WM_UNLIMITED_HUMMING_VOICE.h"
#include "ZoneEnums.h"
namespace SkillStuff
{
class Operation_BT
{
public:
	virtual void operator()(CActor*) const = 0;
};
const std::vector<CActor*> GetNeighborActorList(CMapRes* in_cpMapRes, int in_xPos, int in_yPos, int in_Range);
// name ours: Gravity's code walks the list that GetNeighborActorList returns in an inlined helper
inline void ForEachActor(const std::vector<CActor*>& in_List, const Operation_BT& in_Operation)
{
	for (std::vector<CActor*>::const_iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
		in_Operation(*iter);
}
}

namespace
{
class WM_UNLIMITED_HUMMING_VOICEoperation : public SkillStuff::Operation_BT
{
public:
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->GetType() == PC_TYPE)
			const_cast<std::vector<CActor*>&>(m_list).push_back(in_cpActor);
	}
	std::vector<CActor*> m_list;
};
}

// OFFSET: 0x004C5094
// FUNCTION: fn_04730
CActor::SKILL_RETURN CPC::SC_AUTOSHADOWSPELL(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SC_AUTOSHADOWSPELL* cpSC_AUTOSHADOWSPELL = (SK_SC_AUTOSHADOWSPELL*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SC_AUTOSHADOWSPELL);
	this->ReduceSPByUseSkill(in_Data.spCost);
	std::vector<int> list = cpSC_AUTOSHADOWSPELL->GetImitationSKlist(this);
	if (!(!list.empty() && m_pcSkill.SendSkillSelectList(list, PACKET_ZC_SKILL_SELECT_REQUEST::WHY_SC_AUTOSHADOWSPELL) >= 0))
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL_IMITATION_SKILL_NONE);
		return SKILL_RETURN_FAIL_CONDITION;
	}
	const int now = (int)timeGetTime();
	m_InstantVar(CInstantVar::SC_AUTOSHADOWSPELL_REQUEST_TIME, now);
	m_InstantVar(CInstantVar::SC_AUTOSHADOWSPELL_LEVEL, in_Data.skLevel);
	this->OnDisableItemMove();
	this->SetEffective(EFST_STOP, 9999, 1, 0, 0, 0);  // EFST_STOP
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C51BE
// FUNCTION: fn_04731
CActor::SKILL_RETURN CPC::SC_STRIPACCESSARY(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SC_STRIPACCESSARY* cpSK_SC_STRIPACCESSARY = (SK_SC_STRIPACCESSARY*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SC_STRIPACCESSARY);
	if (!in_cpTarget->IsTarget(this, 0))
		return SKILL_RETURN_FAIL_CONDITION;
	this->ReduceSPByUseSkill(in_Data.spCost);
	if (in_cpTarget->GetEffectState() & EFFECTSTATE_MADOGEAR)  // 0x4c51be
		return SKILL_RETURN_FAIL;
	if (static_cast<CActor*>(in_cpTarget)->GetEffective(EFST_STRIPACCESSARY, 0) != 0)  // EFST_STRIPACCESSARY
		return SKILL_RETURN_FAIL;
	int percent = cpSK_SC_STRIPACCESSARY->GetSuccessPercent(in_Data.skLevel);
	if (GetServerRandom(0, 20000) % 100 < percent)
	{
		static_cast<CActor*>(in_cpTarget)->SetEffective(EFST_STRIPACCESSARY, cpSK_SC_STRIPACCESSARY->GetLifeTM(in_Data.skLevel), in_Data.skLevel, 0, 0, 0);
		return SKILL_RETURN_SUCCESS;
	}
	return SKILL_RETURN_FAIL;
}

// OFFSET: 0x004C52DA
// FUNCTION: fn_04732
CActor::SKILL_RETURN CPC::WM_UNLIMITED_HUMMING_VOICE(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WM_UNLIMITED_HUMMING_VOICE* cpSK_WM_UNLIMITED_HUMMING_VOICE = (SK_WM_UNLIMITED_HUMMING_VOICE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WM_UNLIMITED_HUMMING_VOICE);
	std::vector<CPC*> members;
	int count = cpSK_WM_UNLIMITED_HUMMING_VOICE->GetChorusMember(this, members);
	cpSK_WM_UNLIMITED_HUMMING_VOICE->ReduceSPamount(in_Data.spCost, members);
	int life = cpSK_WM_UNLIMITED_HUMMING_VOICE->GetLifeTM(in_Data.skLevel);
	int radius = cpSK_WM_UNLIMITED_HUMMING_VOICE->GetApplyRadiusRange(in_Data.skLevel);
	const int xPos = m_pathInfo.m_moveInfo.xPos;
	const int yPos = m_pathInfo.m_moveInfo.yPos;
	WM_UNLIMITED_HUMMING_VOICEoperation operation;
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(m_mapRes, xPos, yPos, radius), operation);
	const int skLevel = in_Data.skLevel;
	const int chorus = count > 7 ? 7 : count;
	const int value = 15 - (chorus > 2 ? (chorus - 2) * 3 : 0);
	for (std::vector<CActor*>::const_iterator it = operation.m_list.begin(); it != operation.m_list.end(); ++it)
		(*it)->SetEffective(EFST_UNLIMITED_HUMMING_VOICE, life, skLevel, value, 0, 0);  // EFST_UNLIMITED_HUMMING_VOICE
	return SKILL_RETURN_SUCCESS;
}
