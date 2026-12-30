// PCUpperExtended_Kagerou_Oboro.obj: the Kagerou/Oboro skill handlers (CPCFriendClass statics) and the helpers in this unit's
// anonymous namespace. The base build's PDB names every function.
#include "AegisChanges.h"
#include "GameNames.h"
#if _MSC_VER < 1600
#include <math.h>  // fabs: VC2010 gets it with the STL headers
#endif
#include <vector>
#include <map>
#include <set>
#include "PC.h"
#include "ActorFormula_CommonSupport.h"
#include "NPC.h"
#include "Skill.h"
#include "SkillID.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfoMgr.h"
#include "MSG_TYPE.h"
#include "ZoneEnums.h"
#include "SkillOperationAsb7.h"
#include "ZoneProcessStuff.h"
#include "CharacterMgr.h"
#include "MapRes.h"
#include "MyRect.h"
#include "CMyPoint.h"
#include "SKILLATTACK_MSG.h"
#include "CInstantVar.h"
#include "PCSkill.h"
#include "ITP.h"
#include "IVItItem.h"
#include "ITPMgr.h"
#include "ActorScheduler.h"
#include "SectionMgr.h"
#include "SkillTypeInfo2.h"
#include "CPCFriendClass.h"
#include "PCItemInventoryMgr.h"
#include "PCBattle.h"
#include <algorithm>
#include <utility>
#include "ZoneSkillGroupUniqueIDGenerator.h"
#include "Skills/SK_KO_YAMIKUMO.h"
#include "Skills/SK_KO_JYUMONJIKIRI.h"
#include "Skills/SK_KO_SETSUDAN.h"
#include "Skills/SK_KO_BAKURETSU.h"
#include "Skills/SK_KO_HAPPOKUNAI.h"
#include "Skills/SK_KO_MUCHANAGE.h"
#include "Skills/SK_KO_HUUMARANKA.h"
#include "Skills/SK_KO_MAKIBISHI.h"
#include "Skills/SK_KO_MEIKYOUSISUI.h"
#include "Skills/SK_KO_ZANZOU.h"
#include "Skills/SK_KO_KYOUGAKU.h"
#include "Skills/SK_KO_GENWAKU.h"
#include "Skills/SK_KO_IZAYOI.h"
#include "Skills/SK_KO_JYUSATSU.h"
#include "Skills/SK_KO_KAHU_ENTEN.h"
#include "Skills/SK_KO_HYOUHU_HUBUKI.h"
#include "Skills/SK_KO_KAZEHU_SEIRAN.h"
#include "Skills/SK_KO_DOHU_KOUKAI.h"
#include "Skills/SK_KO_KAIHOU.h"
#include "Skills/SK_KO_ZENKAI.h"
#include "Skills/SK_KG_KAGEHUMI.h"
#include "Skills/SK_KG_KYOMU.h"
#include "Skills/SK_KG_KAGEMUSYA.h"
#include "Skills/SK_OB_ZANGETSU.h"
#include "Skills/SK_OB_OBOROGENSOU.h"
#include "Skills/SK_OB_AKAITSUKI.h"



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
// Shadow Walker's hidden state: every 2 s one SP point, and the state ends when the SP is gone.
class CTask_KO_YAMIKUMO : public ActorScheduler::CTask
{
public:
	virtual bool operator()(CActor* in_cpActor)
	{
		if (in_cpActor != NULL && in_cpActor->GetType() == PC_TYPE && in_cpActor->GetEffective(EFST_HIDING, 0) != 0)
		{
			int sp = 0;
			in_cpActor->GetParameterValue(VAR_SP, sp);
			if (sp < 1)
			{
				in_cpActor->ResetEffectState(EFFECTSTATE_BURROW);
				return true;
			}
			in_cpActor->ReduceSPByUseSkill(1);
			m_Time += 2000;
			return false;
		}
		return true;
	}
	CTask_KO_YAMIKUMO() : CTask(0x5b, timeGetTime())
	{
		m_Time = timeGetTime() + 2000;
	}
	virtual ~CTask_KO_YAMIKUMO() {}
};
}  // namespace

// OFFSET: 0x0052D767
// FUNCTION: fn_06327
CActor::SKILL_RETURN CPCFriendClass::KO_YAMIKUMO(CPC* in_cpPlayer, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_KO_YAMIKUMO* cpSK_KO_YAMIKUMO = (SK_KO_YAMIKUMO*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_KO_YAMIKUMO);
	in_cpPlayer->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPlayer->ResetEffective(EFST_HALLUCINATIONWALK, 0);
	if (in_cpPlayer->GetEffectState() & EFFECTSTATE_BURROW)
	{
		in_cpPlayer->ResetEffectState(EFFECTSTATE_BURROW);
	}
	else
	{
		in_cpPlayer->SetEffectStateTimeInfo(0x30d40, 2);
		in_cpPlayer->SetEffective(EFST_HIDING, 0x30d40, 1, 0, 0, 0);
		in_cpPlayer->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_KO_YAMIKUMO()));
	}
	return CActor::SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x0052C76F
// FUNCTION: fn_06316
CActor::SKILL_RETURN CPCFriendClass::KO_JYUMONJIKIRI(CPC* in_cpPlayer, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg)
{
	static SK_KO_JYUMONJIKIRI* cpSK_KO_JYUMONJIKIRI = (SK_KO_JYUMONJIKIRI*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_KO_JYUMONJIKIRI);
	int px = 0, py = 0, tx = 0, ty = 0;
	in_cpPlayer->GetParameterValue(VAR_CURXPOS, px);
	in_cpPlayer->GetParameterValue(VAR_CURYPOS, py);
	in_cpTarget->GetParameterValue(VAR_CURXPOS, tx);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, ty);
	int v;  // my_clevel in the PDB
	int sx = (tx - px > 0) ? -1 : 1;
	int sy = (ty - py > 0) ? -1 : 1;
	float slope = (float)(ty - py) / (tx - px);
	int x, y;
	if (fabs(slope) <= 1.0 / 3.0)
	{
		x = tx + sx;
		y = ty;
	}
	else if (fabs(slope) >= 3.0f)
	{
		x = tx;
		y = ty + sy;
	}
	else
	{
		x = tx + sx;
		y = ty + sy;
	}
	if (in_cpPlayer->GetMapRes()->IsMovableCell(x, y) && in_cpPlayer->GetMapRes()->IsDirectPath(px, py, x, y, 1))
	{
		in_cpPlayer->OnMoveStop(x, y, 0x13, false);
		in_Msg.m_HitCount = 2;
		in_Msg.m_Flag = 1;
		in_cpPlayer->ReduceSPByUseSkill(in_Data.spCost);
		v = 0;
		in_cpPlayer->GetParameterValue(VAR_CLEVEL, v);
		int dmg = (int)((double)v / 120.0 * (in_Data.skLevel * 150));
		if (in_cpTarget->GetEffective(EFST_KO_JYUMONJIKIRI, 0) != 0)
			dmg += in_Data.skLevel * v;
		else
			in_cpTarget->SetEffective(EFST_KO_JYUMONJIKIRI, 3000, 1, 0, 0, 0);
		int ret = in_cpPlayer->SkillAttack(&in_Msg, dmg, 100, false);
		return ret == 1 ? CActor::SKILL_RETURN_SUCCESS : CActor::SKILL_RETURN_FAIL;
	}
	in_cpPlayer->SkillUseAck(in_Data.SKID, 0, false, USESKILL_FAIL);
	return CActor::SKILL_RETURN_FAIL_CONDITION;
}

// OFFSET: 0x0052D57B
// FUNCTION: fn_06326
CActor::SKILL_RETURN CPCFriendClass::KO_SETSUDAN(CPC* in_cpPlayer, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg)
{
	static SK_KO_SETSUDAN* cpSK_KO_SETSUDAN = (SK_KO_SETSUDAN*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_KO_SETSUDAN);
	in_cpPlayer->ReduceSPByUseSkill(in_Data.spCost);
	int v = 0;
	in_cpPlayer->GetParameterValue(VAR_CLEVEL, v);
	int dmg = (int)((in_Data.skLevel * v * 100) / 100.0);
	if (in_cpTarget->GetEffective(EFST_SOULLINK, 0) != 0)
		dmg += 200 * in_cpTarget->GetEffective(EFST_SOULLINK, 1);
	else if (in_cpTarget->GetEffective(EFST_SOULSHADOW, 0) != 0)  // 0x52d57b: a Soul Reaper's soul counts alone
		dmg = 200 * in_cpTarget->GetEffective(EFST_SOULSHADOW, 1);
	else if (in_cpTarget->GetEffective(EFST_SOULFAIRY, 0) != 0)
		dmg = 200 * in_cpTarget->GetEffective(EFST_SOULFAIRY, 1);
	else if (in_cpTarget->GetEffective(EFST_SOULFALCON, 0) != 0)
		dmg = 200 * in_cpTarget->GetEffective(EFST_SOULFALCON, 1);
	else if (in_cpTarget->GetEffective(EFST_SOULGOLEM, 0) != 0)
		dmg = 200 * in_cpTarget->GetEffective(EFST_SOULGOLEM, 1);
	in_Msg.Property = (char)in_cpPlayer->GetWeaponProperty(2, 0);
	int ret = in_cpPlayer->SkillAttack(&in_Msg, dmg, 100, false);
	if (ret == 1)
	{
		in_cpTarget->ResetEffective(EFST_SOULLINK, 0);
		in_cpTarget->ResetEffective(EFST_SOULSHADOW, 0);
		in_cpTarget->ResetEffective(EFST_SOULFAIRY, 0);
		in_cpTarget->ResetEffective(EFST_SOULFALCON, 0);
		in_cpTarget->ResetEffective(EFST_SOULGOLEM, 0);
		return CActor::SKILL_RETURN_SUCCESS;
	}
	return CActor::SKILL_RETURN_FAIL;
}

namespace
{
struct KO_BAKURETSUoperation : public SkillStuff::OperationCharacter_BT
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_list;
	virtual void operator()(CCharacter* in_cpActor) const
	{
		if (in_cpActor->IsTarget(m_cpPC, 0) && in_cpActor != m_cpPC && ((in_cpActor)->GetType() == SKILL_TYPE  	? SKID_WZ_ICEWALL == reinterpret_cast<CSkill*>(in_cpActor)->GetSKID() : (in_cpActor)->IsActor() != 0))
			m_list.push_back(in_cpActor);
	}
	void final(int in_SKLevel, int in_Percent, int in_Property, int in_x, int in_y) const
	{
		if (m_list.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_KO_BAKURETSU;
		msg.actionType = ACTION_SPLASH;
		msg.msgtype = 1;
		msg.m_SKLevel = (unsigned short)in_SKLevel;
		msg.skLevel = (unsigned short)in_SKLevel;
		msg.m_HitCount = 1;
		msg.m_Cell1 = (short)in_x;
		msg.m_Cell2 = (short)in_y;
		msg.Property = 0;
		msg.srcAID = m_cpPC->GetAccountID();  // 0x52e061: with a source the damage lands at once (InsertSkillAttackCommandQueue)
		for (std::vector<CCharacter*>::const_iterator it = m_list.begin(); it != m_list.end(); ++it)
		{
			CCharacter* t = *it;
			int attack = m_cpPC->GetNormalAttackPower(t, 1, SKID_KO_BAKURETSU, (unsigned short)in_SKLevel, 0, 1);
			double tmp = (double)(attack * in_Percent) / 100.0;
			msg.par1 = (__int64)(tmp - (double)m_cpPC->GetModifiedTargetTotalDEF(t));
			msg.par1 = (__int64)(CActorFormula_CommonSupport(m_cpPC).GetFinalDamageATKPercent_AfterApplyTargetMDEF(t, SKID_KO_BAKURETSU) * msg.par1 / 100.0);
			msg.targetAID = t->GetAccountID();
			static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, 100, 100, false);
		}
	}
	explicit KO_BAKURETSUoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
};
}  // namespace

// OFFSET: 0x0052BF38
// FUNCTION: fn_06309
CActor::SKILL_RETURN CPCFriendClass::KO_BAKURETSU(CPC* in_cpPlayer, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_KO_BAKURETSU* cpSK_KO_BAKURETSU = (SK_KO_BAKURETSU*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_KO_BAKURETSU);
	if (!in_cpPlayer->ConsumeItemForSkill(0x33ee, 1))
		return CActor::SKILL_RETURN_FAIL;
	CITP* itp = g_itpMgr.GetITP(0x33ee);
	if (itp == NULL)
		return CActor::SKILL_RETURN_FAIL;
	in_cpPlayer->ReduceSPByUseSkill(in_Data.spCost);
	short atk = 0;
	itp->GetAttackValue(atk);
	int v = 0;
	in_cpPlayer->GetParameterValue(VAR_DEX, v);
	short lvl = in_cpPlayer->m_pcSkill.GetSkillLevel(SKID_NJ_TOBIDOUGU, 0);
	int damage = (int)((float)(((v / 4 + atk) * in_Data.skLevel) * (lvl * 0.4f) * ((double)in_cpPlayer->m_characterInfo.clevel / 120.0)) + in_cpPlayer->m_characterInfo.joblevel * 10);
	KO_BAKURETSUoperation operation(in_cpPlayer);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(in_cpPlayer->GetMapRes(), in_Data.xPos, in_Data.yPos,
		cpSK_KO_BAKURETSU->GetApplyRadiusRange(in_Data.skLevel)), operation);
	operation.final(in_Data.skLevel, damage, itp->GetProperty(), in_Data.xPos, in_Data.yPos);
	return CActor::SKILL_RETURN_SUCCESS;
}

namespace
{
struct KO_HAPPOKUNAIoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_list;
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->IsTarget(m_cpPC, 0) && in_cpActor != m_cpPC)
			m_list.push_back(in_cpActor);
	}
	void final(int in_SKLevel, int in_Extra, int in_Property, int in_x, int in_y) const
	{
		if (m_list.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_KO_HAPPOKUNAI;
		msg.actionType = ACTION_SPLASH;
		msg.msgtype = 1;
		msg.m_SKLevel = (unsigned short)in_SKLevel;
		msg.skLevel = (unsigned short)in_SKLevel;
		msg.m_HitCount = 1;
		msg.m_Cell1 = (short)in_x;
		msg.m_Cell2 = (short)in_y;
		msg.Property = (char)in_Property;
		msg.srcAID = m_cpPC->GetAccountID();  // 0x52e1a0: with a source the damage lands at once (InsertSkillAttackCommandQueue)
		for (std::vector<CActor*>::const_iterator it = m_list.begin(); it != m_list.end(); ++it)
		{
			CCharacter* t = (CCharacter*)*it;
			msg.targetAID = t->GetAccountID();
			int a = m_cpPC->GetNormalAttackPower(t, 1, 0x20c, 1, 0, 0);
			a = (a + in_Extra) * 3;
			double tmp = a * ((float)(in_SKLevel + 5) / 5.0);
			msg.par1 = (__int64)(tmp - (double)m_cpPC->GetModifiedTargetTotalDEF(t));
			msg.par1 = (__int64)(CActorFormula_CommonSupport(m_cpPC).GetFinalDamageATKPercent_AfterApplyTargetMDEF(t, SKID_KO_HAPPOKUNAI) * msg.par1 / 100.0);
			m_cpPC->SkillAttack_Manual(&msg, 100, 100);
		}
	}
	explicit KO_HAPPOKUNAIoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
};
}  // namespace

// OFFSET: 0x0052C313
// FUNCTION: fn_06312
CActor::SKILL_RETURN CPCFriendClass::KO_HAPPOKUNAI(CPC* in_cpPlayer, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_KO_HAPPOKUNAI* cpSK_KO_HAPPOKUNAI = (SK_KO_HAPPOKUNAI*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_KO_HAPPOKUNAI);
	IVItItem* arrow = in_cpPlayer->m_pcitemInventoryMgr.GetEquipedArrow();
	if (arrow == NULL)
		return CActor::SKILL_RETURN_FAIL;
	CITP* itp = g_itpMgr.GetITP(arrow->GetID());
	if (itp == NULL)
		return CActor::SKILL_RETURN_FAIL;
	in_cpPlayer->ReduceSPByUseSkill(in_Data.spCost);
	int p1 = 0;
	int p2 = 0;
	in_cpPlayer->GetParameterValue(VAR_CURXPOS, p1);
	in_cpPlayer->GetParameterValue(VAR_CURYPOS, p2);
	short z = 0;
	itp->GetAttackValue(z);
	KO_HAPPOKUNAIoperation operation(in_cpPlayer);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpPlayer->GetMapRes(), p1, p2, cpSK_KO_HAPPOKUNAI->GetApplyRadiusRange(in_Data.skLevel)), operation);
	operation.final(in_Data.skLevel, z, itp->GetProperty(), p1, p2);
	in_cpPlayer->m_pcBattle.CheckConsumedArrow(in_cpPlayer->ConsumeEquipedArrow(8));
	return CActor::SKILL_RETURN_SUCCESS;
}

namespace
{
struct KO_MUCHANAGEoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_list;
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->IsTarget(m_cpPC, 0) && in_cpActor != m_cpPC)
			m_list.push_back(in_cpActor);
	}
	void final(int in_SKLevel, int in_Total, int in_Chance, int in_x, int in_y) const
	{
		if (m_list.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.msgtype = 1;
		msg.SKID = SKID_KO_MUCHANAGE;
		msg.m_HitCount = 10;
		msg.par1 = (int)((unsigned int)in_Total / (unsigned int)m_list.size());
		msg.actionType = ACTION_SPLASH;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.m_Flag = 1;
		msg.m_Cell1 = (short)in_x;
		msg.m_Cell2 = (short)in_y;
		for (std::vector<CActor*>::const_iterator it = m_list.begin(); it != m_list.end(); ++it)
		{
			if (GetServerRandom(0, 20000) % 100 >= in_Chance)
				continue;
			CCharacter* t = (CCharacter*)*it;
			msg.targetAID = t->GetAccountID();
			int v = 0;
			t->GetParameterValue(VAR_CLASS, v);
			if (v == 1)
				msg.par1 /= 2;
			static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, 100, 100, false);
		}
	}
	explicit KO_MUCHANAGEoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
};
}  // namespace

// OFFSET: 0x0052D375
// FUNCTION: fn_06325
CActor::SKILL_RETURN CPCFriendClass::KO_MUCHANAGE(CPC* in_cpPlayer, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_KO_MUCHANAGE* cpSK_KO_MUCHANAGE = (SK_KO_MUCHANAGE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_KO_MUCHANAGE);
	int zeny = cpSK_KO_MUCHANAGE->GetCostZeny(in_Data.skLevel);
	in_cpPlayer->UpdateParameterValue(VAR_MONEY, -zeny);
	in_cpPlayer->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPlayer->NotifyGroundSkillUsing(in_Data.SKID, (short)in_Data.skLevel, (short)in_Data.xPos, (short)in_Data.yPos, timeGetTime());
	KO_MUCHANAGEoperation operation(in_cpPlayer);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpPlayer->GetMapRes(), in_Data.xPos, in_Data.yPos, cpSK_KO_MUCHANAGE->GetApplyRadiusRange(in_Data.skLevel)), operation);
	int r = GetServerRandom(0x32, 0x64);
	int p1 = 0;
	int p2 = 0;
	in_cpPlayer->GetParameterValue(VAR_DEX, p1);
	in_cpPlayer->GetParameterValue(VAR_LUK, p2);
	// 0x52d375
	int chance = (int)((10.0 - 1.0 / (p1 + p2 < 1 ? 1 : p1 + p2) * 500.0) * (in_Data.skLevel + 5));
	double thrown = 0;
	if (0 < in_cpPlayer->m_pcSkill.GetSkillLevel(SKID_NJ_TOBIDOUGU, 0))
		thrown = r * zeny / 100.0;
	else
		thrown = r * zeny / 100.0 * 0.5;
	operation.final(in_Data.skLevel, (int)thrown, chance, in_Data.xPos, in_Data.yPos);
	return CActor::SKILL_RETURN_SUCCESS;
}

namespace
{
std::vector<std::pair<int, int> > GetKO_MAKIBISHITbl()
{
	std::vector<std::pair<int, int> > tbl;
	tbl.push_back(std::make_pair(-1, -1));
	tbl.push_back(std::make_pair(0, -1));
	tbl.push_back(std::make_pair(1, -1));
	tbl.push_back(std::make_pair(-1, 0));
	tbl.push_back(std::make_pair(0, 0));
	tbl.push_back(std::make_pair(1, 0));
	tbl.push_back(std::make_pair(-1, 1));
	tbl.push_back(std::make_pair(0, 1));
	tbl.push_back(std::make_pair(1, 1));
	return tbl;
}
}  // namespace

// OFFSET: 0x0052CE37
// FUNCTION: fn_06322
CActor::SKILL_RETURN CPCFriendClass::KO_MAKIBISHI(CPC* in_cpPlayer, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_KO_MAKIBISHI* cpSK_KO_MAKIBISHI = (SK_KO_MAKIBISHI*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_KO_MAKIBISHI);
	in_cpPlayer->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPlayer->ConsumeItemForSkill(0x195d, cpSK_KO_MAKIBISHI->GetConsumeItemMAKIBISHICnt(in_Data.skLevel));
	in_cpPlayer->NotifyGroundSkillUsing(in_Data.SKID, in_Data.skLevel, in_Data.xPos, in_Data.yPos, timeGetTime());
	static std::vector<std::pair<int, int> > tbl = GetKO_MAKIBISHITbl();
		std::random_shuffle(tbl.begin(), tbl.end());
	unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	int cnt = cpSK_KO_MAKIBISHI->GetMAKIBISHICnt(in_Data.skLevel);
	int life = cpSK_KO_MAKIBISHI->GetLifeTM(in_Data.skLevel);
	DWORD now = timeGetTime();
	int created = 0;
	for (std::vector<std::pair<int, int> >::iterator it = tbl.begin(); it != tbl.end(); it++)
	{
		int cx = in_Data.xPos + it->first;
		int cy = in_Data.yPos + it->second;
		if (cx == in_cpPlayer->m_pathInfo.m_moveInfo.xPos && cy == in_cpPlayer->m_pathInfo.m_moveInfo.yPos)
			continue;
		CSkill* skill = CCharacterMgr::GetObj()->CreateSkill2(group, cx, cy, in_cpPlayer->GetMapRes(), 0xfc,
			in_cpPlayer->GetAccountID(), now + life, (short)in_Data.skLevel, (unsigned short)in_Data.SKID, 1, 0, 0, -1);
		if (skill != NULL)
			created++;
		if (created >= cnt)
			break;
	}
	return CActor::SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x0052D06A
// FUNCTION: fn_06323
void CPCFriendClass::KO_MAKIBISHI_OnTouched(CPC* in_cpPlayer, CCharacter* in_cpTarget, int in_SKLevel,
	unsigned long in_SkillAID, int in_x, int in_y)
{
	int dur = (in_SKLevel / 2 + 2) * 1000;
	if (in_cpTarget->IsTarget((CActor*)in_cpPlayer, 0))
	{
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_KO_MAKIBISHI;
		msg.targetAID = in_cpTarget->GetAccountID();
		msg.srcAID = in_SkillAID;
		msg.m_SKLevel = in_SKLevel;
		msg.skLevel = in_SKLevel;
		msg.m_HitCount = 1;
		msg.m_Cell1 = (short)in_x;
		msg.m_Cell2 = (short)in_y;
		msg.msgtype = 0;
		msg.actionType = ACTION_SPLASH;
		static_cast<CActor*>(in_cpPlayer)->SkillAttack(&msg, in_SKLevel * 20, 100, false);
		in_cpPlayer->SetHandicapState(BODY_STUN, in_cpTarget, in_SKLevel * 100, 0, dur, 0, 1);
	}
	CCharacterMgr::GetObj()->SendMsg((CCharacter*)in_cpPlayer, in_cpTarget, CM_SETINVINCIBLE, dur + 3000, 0xbc2, 0, MSGpar::CVar());
}

// OFFSET: 0x0052D145
// FUNCTION: fn_06324
CActor::SKILL_RETURN CPCFriendClass::KO_MEIKYOUSISUI(CPC* in_cpPlayer, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_KO_MEIKYOUSISUI* cpSK_KO_MEIKYOUSISUI = (SK_KO_MEIKYOUSISUI*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_KO_MEIKYOUSISUI);
	in_cpPlayer->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPlayer->SetEffective(EFST_MEIKYOUSISUI, cpSK_KO_MEIKYOUSISUI->GetLifeTM(in_Data.skLevel), in_Data.skLevel, 0, 0, 0);
	std::vector<int> list;
	if (in_cpPlayer->IsHandicapState(BODY_BURNNING)) list.push_back(0);
	if (in_cpPlayer->IsHandicapState(HANDICAPSTATE_FROSTMISTY)) list.push_back(1);
	if (in_cpPlayer->IsHandicapState(HANDICAPSTATE_COLD)) list.push_back(2);
	if (in_cpPlayer->IsHandicapState(HEALTH_FEAR)) list.push_back(3);  // 0x52d218
	if (in_cpPlayer->IsHandicapState(HEALTH_CURSE)) list.push_back(4);
	if (in_cpPlayer->IsHandicapState(HEALTH_POISON)) list.push_back(5);
	if (in_cpPlayer->IsHandicapState(HEALTH_BLIND)) list.push_back(6);
	if (in_cpPlayer->IsHandicapState(HEALTH_SILENCE)) list.push_back(7);
	if (!list.empty())
	{
		std::random_shuffle(list.begin(), list.end());
		switch (list[0])
		{
		case 0: in_cpPlayer->ResetHandicapState(in_cpPlayer, BODY_BURNNING); break;
		case 1: in_cpPlayer->ResetHandicapState(in_cpPlayer, HANDICAPSTATE_FROSTMISTY); break;
		case 2: in_cpPlayer->ResetHandicapState(in_cpPlayer, HANDICAPSTATE_COLD); break;
		case 3: in_cpPlayer->ResetHandicapState(in_cpPlayer, HEALTH_FEAR); break;
		case 4: in_cpPlayer->ResetHandicapState(in_cpPlayer, HEALTH_CURSE); break;
		case 5: in_cpPlayer->ResetHandicapState(in_cpPlayer, HEALTH_POISON); break;
		case 6: in_cpPlayer->ResetHandicapState(in_cpPlayer, HEALTH_BLIND); break;
		case 7: in_cpPlayer->ResetHandicapState(in_cpPlayer, HEALTH_SILENCE); break;
		}
	}
	return CActor::SKILL_RETURN_SUCCESS;
}

namespace
{
struct KO_HUUMARANKAoperation : public SkillStuff::OperationCharacter_BT
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_list;
	// FOLDED: fn_02740
	virtual void operator()(CCharacter* in_cpActor) const
	{
		if (!in_cpActor->IsTarget(m_cpPC, 0) || m_cpPC == in_cpActor)
			return;
		if (in_cpActor->GetType() == SKILL_TYPE)
		{
			if (SKID_WZ_ICEWALL != static_cast<CSkill*>(in_cpActor)->GetSKID())
				return;
		}
		else if (!in_cpActor->IsActor())
			return;
		m_list.push_back(in_cpActor);
	}
	// OFFSET: 0x0052E286
	// FUNCTION: fn_06336
	void final(int in_SKLevel, int in_Damage, int in_Property, int in_x, int in_y) const
	{
		if (m_list.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.msgtype = 0;
		msg.SKID = SKID_KO_HUUMARANKA;
		msg.actionType = ACTION_SPLASH;
		msg.m_SKLevel = (unsigned short)in_SKLevel;
		msg.skLevel = (unsigned short)in_SKLevel;
		msg.m_HitCount = 5;
		msg.m_Cell1 = (short)in_x;
		msg.m_Cell2 = (short)in_y;
		msg.Property = (char)in_Property;
		msg.m_Flag = 1;
		msg.srcAID = m_cpPC->GetAccountID();  // 0x52e2ee: with a source the damage lands at once (InsertSkillAttackCommandQueue)
		for (std::vector<CCharacter*>::const_iterator it = m_list.begin(); it != m_list.end(); ++it)
		{
			msg.targetAID = (*it)->GetAccountID();
			static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, in_Damage, 100, false);
		}
	}
	explicit KO_HUUMARANKAoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
};
}  // namespace

// OFFSET: 0x0052C49E
// FUNCTION: fn_06313
CActor::SKILL_RETURN CPCFriendClass::KO_HUUMARANKA(CPC* in_cpPlayer, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_KO_HUUMARANKA* cpSK_KO_HUUMARANKA = (SK_KO_HUUMARANKA*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_KO_HUUMARANKA);
	in_cpPlayer->ReduceSPByUseSkill(in_Data.spCost);
	int p0xe, p0x11;
	IVItEquipItem* item = in_cpPlayer->m_pcitemInventoryMgr.GetEquipedItem(LOCATION_RARM);
	if (item == NULL)
		return CActor::SKILL_RETURN_FAIL;
	CITP* itp = g_itpMgr.GetITP(item->m_ID);
	if (itp == NULL || 0x16 != itp->GetClass())
		return CActor::SKILL_RETURN_FAIL;
			in_cpPlayer->NotifyGroundSkillUsing(in_Data.SKID, (short)in_Data.skLevel, (short)in_Data.xPos, (short)in_Data.yPos, timeGetTime());
			p0xe = 0;
			p0x11 = 0;
			int lvl = in_cpPlayer->m_pcSkill.GetSkillLevel(SKID_NJ_HUUMA, 0);
			in_cpPlayer->GetParameterValue(VAR_AGI, p0xe);
			in_cpPlayer->GetParameterValue(VAR_DEX, p0x11);
			int dmg = lvl * 100 + in_Data.skLevel * 150 + p0x11 + p0xe;
			KO_HUUMARANKAoperation operation(in_cpPlayer);
			SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(in_cpPlayer->GetMapRes(), in_Data.xPos, in_Data.yPos, 3), operation);
			operation.final(in_Data.skLevel, dmg, itp->GetProperty(), in_Data.xPos, in_Data.yPos);
			return CActor::SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x0052C9D9
// FUNCTION: fn_06317
CActor::SKILL_RETURN CPCFriendClass::KO_JYUSATSU(CPC* in_cpPlayer, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_KO_JYUSATSU* cpSK_KO_JYUSATSU = (SK_KO_JYUSATSU*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_KO_JYUSATSU);
	in_cpPlayer->ReduceSPByUseSkill(in_Data.spCost);
	int a = 0;
	int tl = 0;
	int pl = 0;
	in_cpTarget->GetParameterValue(VAR_INT, a);
	in_cpTarget->GetParameterValue(VAR_CLEVEL, tl);
	in_cpPlayer->GetParameterValue(VAR_CLEVEL, pl);
	int chance = max(50, (cpSK_KO_JYUSATSU->GetApplyPercent(in_Data.skLevel) + (in_Data.skLevel * 5 - a / 2)) * 10);
	if (in_cpPlayer->SetHandicapState(HEALTH_CURSE, in_cpTarget, chance, in_cpPlayer->GetAttackMotionTime(), cpSK_KO_JYUSATSU->GetPreDelayTime(in_Data.skLevel), 0, (1)))
	{
		int v = 0;
		in_cpTarget->GetParameterValue(VAR_HP, v);
		int d = (int)((double)(in_Data.skLevel * v * 5) / 100.0);
		if (d > 0)
			in_cpTarget->UpdateParameterValue(VAR_HP, -d);
	}
	if (pl >= tl)
	{
		const int deathPermil = in_Data.skLevel;
		if (GetServerRandom(0, 20000) % 1000 < deathPermil)
		{
			int v5 = 0;
			int v7 = 0;
			in_cpTarget->GetParameterValue(VAR_HP, v5);
			in_cpTarget->GetParameterValue(VAR_SP, v7);
			in_cpTarget->UpdateParameterValue(VAR_HP, 1 - v5);
			in_cpTarget->UpdateParameterValue(VAR_SP, 1 - v7);
		}
	}
	return CActor::SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x0052CBCB
// FUNCTION: fn_06318
CActor::SKILL_RETURN CPCFriendClass::KO_KAHU_ENTEN(CPC* in_cpPlayer, const MSG_TYPE_SKILLDATA& in_Data)
{
	in_cpPlayer->ConsumeItemForSkill(0x1970, 1);
	in_cpPlayer->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPlayer->m_pcSkill.AddSpirits(1, 3);
	return CActor::SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x0052C656
// FUNCTION: fn_06314
CActor::SKILL_RETURN CPCFriendClass::KO_HYOUHU_HUBUKI(CPC* in_cpPlayer, const MSG_TYPE_SKILLDATA& in_Data)
{
	in_cpPlayer->ConsumeItemForSkill(0x1971, 1);
	in_cpPlayer->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPlayer->m_pcSkill.AddSpirits(1, 1);
	return CActor::SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x0052CC8C
// FUNCTION: fn_06320
CActor::SKILL_RETURN CPCFriendClass::KO_KAZEHU_SEIRAN(CPC* in_cpPlayer, const MSG_TYPE_SKILLDATA& in_Data)
{
	in_cpPlayer->ConsumeItemForSkill(0x1972, 1);
	in_cpPlayer->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPlayer->m_pcSkill.AddSpirits(1, 4);
	return CActor::SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x0052C11E
// FUNCTION: fn_06310
CActor::SKILL_RETURN CPCFriendClass::KO_DOHU_KOUKAI(CPC* in_cpPlayer, const MSG_TYPE_SKILLDATA& in_Data)
{
	in_cpPlayer->ConsumeItemForSkill(0x1973, 1);
	in_cpPlayer->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPlayer->m_pcSkill.AddSpirits(1, 2);
	return CActor::SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x0052CC05
// FUNCTION: fn_06319
CActor::SKILL_RETURN CPCFriendClass::KO_KAIHOU(CPC* in_cpPlayer, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg)
{
	in_cpPlayer->ReduceSPByUseSkill(in_Data.spCost);
	int v = 0;
	in_cpPlayer->GetParameterValue(VAR_CLEVEL, v);
	int dmg = (int)((double)(in_cpPlayer->m_pcSkill.GetNumOfCharms() * 200) * ((double)v / 100.0));
	in_Msg.Property = (char)in_cpPlayer->m_pcSkill.m_spiritsType;
	in_cpPlayer->m_pcSkill.ResetCharms();
	if (in_cpPlayer->SkillAttack_Manual(&in_Msg, dmg, 100) == 1)
		return CActor::SKILL_RETURN_SUCCESS;
	return CActor::SKILL_RETURN_FAIL;
}

namespace
{
struct KO_ZANZOUoperation : public SkillStuff::Operation_BT {
  unsigned long m_pcAID;
  unsigned long m_npcAID;
  virtual void operator()(CActor* a) const {
    if (a->GetType() == NPC_MOB_TYPE && m_pcAID == static_cast<CNPC*>(a)->GetEnemyAID()) {
      static_cast<CNPC*>(a)->SetEnemyAID(m_npcAID);
    }
  }
  KO_ZANZOUoperation(unsigned long pcAID, unsigned long npcAID) : m_pcAID(pcAID), m_npcAID(npcAID) {}
};
}  // namespace

// OFFSET: 0x0052D8C0
// FUNCTION: fn_06328
CActor::SKILL_RETURN CPCFriendClass::KO_ZANZOU(CPC* in_cpPlayer, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_KO_ZANZOU* cpSK_KO_ZANZOU = (SK_KO_ZANZOU*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_KO_ZANZOU);
	in_cpPlayer->ReduceSPByUseSkill(in_Data.spCost);
	CMapRes* map = in_cpPlayer->m_mapRes;
	if (!map)
	{
		in_cpPlayer->SkillUseAck(in_Data.SKID, 0, 0, USESKILL_FAIL);
		return CActor::SKILL_RETURN_FAIL_CONDITION;
	}
	int x = 0;
	int y = 0;
	in_cpPlayer->GetParameterValue(VAR_CURXPOS, x);
	in_cpPlayer->GetParameterValue(VAR_CURYPOS, y);
	if (!map->IsMovableCell(x, y))
	{
		in_cpPlayer->SkillUseAck(in_Data.SKID, 0, 0, USESKILL_FAIL);
		return CActor::SKILL_RETURN_FAIL_CONDITION;
	}
	int life = cpSK_KO_ZANZOU->GetDOPPELGANGERLifeTM(in_Data.skLevel);
	const int hp = in_cpPlayer->GetMaxSP() + (in_Data.skLevel + 1) * 3000;
	CNPC* npc = in_cpPlayer->SummonMobBySkill(0x904, hp, life, x, y);
	if (npc)
	{
		SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(map, x, y, 10),
			KO_ZANZOUoperation(in_cpPlayer->GetAccountID(), npc->GetAccountID()));
		myKnockback(in_cpPlayer, in_Data.skLevel + 2, 9, true);
		in_cpPlayer->m_InstantVar((CInstantVar::enumVAR)0x4c, (int)in_cpPlayer->m_InstantVar((CInstantVar::enumVAR)0x4c) + 1);
	}
	return CActor::SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x0052DA71
// FUNCTION: fn_06329
CActor::SKILL_RETURN CPCFriendClass::KO_ZENKAI(CPC* in_cpPlayer, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_KO_ZENKAI* cpSK_KO_ZENKAI = (SK_KO_ZENKAI*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_KO_ZENKAI);
	in_cpPlayer->ReduceSPByUseSkill(in_Data.spCost);
	unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	unsigned long life = timeGetTime() + in_cpPlayer->m_pcSkill.GetNumOfCharms() * 6000;
	int base = in_cpPlayer->m_pcSkill.GetSpiritsType() + 0xf7;
	in_cpPlayer->m_pcSkill.ResetCharms();
	in_cpPlayer->NotifyGroundSkillUsing(in_Data.SKID, in_Data.skLevel, in_Data.xPos, in_Data.yPos, timeGetTime());
	CSkill* r = CCharacterMgr::GetObj()->CreateSkill3(base, in_cpPlayer->GetMapRes(), in_Data.xPos, in_Data.yPos, group,
		(char)cpSK_KO_ZENKAI->GetGNDRange(1), in_cpPlayer->GetAccountID(), life, (short)in_Data.skLevel, 0xbcc, 1, 0, 0);
	return r != 0 ? CActor::SKILL_RETURN_SUCCESS : CActor::SKILL_RETURN_FAIL;
}

namespace
{
std::map<int, std::vector<int> > GetRndHandicapsList()
{
	std::map<int, std::vector<int> > RndHandicapsList;
	RndHandicapsList[1].push_back(2);
	RndHandicapsList[1].push_back(0x21);
	RndHandicapsList[1].push_back(0x22);
	RndHandicapsList[2].push_back(6);
	RndHandicapsList[2].push_back(1);
	RndHandicapsList[3].push_back(0x1e);
	RndHandicapsList[4].push_back(8);
	RndHandicapsList[4].push_back(4);
	RndHandicapsList[4].push_back(0x20);
	return RndHandicapsList;
}
}

// OFFSET: 0x0052DBD0
// FUNCTION: fn_06330
void CPCFriendClass::KO_ZENKAI_OnTouched(CPC* in_cpPlayer, CCharacter* in_cpTarget, unsigned long in_SkillAID)
{
	static std::map<int, std::vector<int> > RndHandicapsList = GetRndHandicapsList();
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(in_SkillAID, 3);
	if (!ch)
		return;
	if (!in_cpTarget->IsActor())
		return;
	if (!in_cpTarget->IsTarget(in_cpPlayer, 0))
		return;
	int v = 0;
	ch->GetParameterValue(VAR_JOB, v);
	int key = v - 0xf7;
	std::vector<int>& vec = RndHandicapsList[key];
	if (vec.empty())
		return;
	if (vec.size() > 1)
		std::random_shuffle(vec.begin(), vec.end());
	in_cpPlayer->SetHandicapState(vec[0], in_cpTarget, 0x3e8, 0, 0, 0, 0);
	if (key == in_cpPlayer->GetWeaponProperty(2, 0))
	{
		int x = (short)in_cpPlayer->m_characterInfo.clevel + in_cpPlayer->m_characterInfo.joblevel;
		in_cpPlayer->SetEffective(EFST_ZENKAI, 0x7d0, in_SkillAID, x, 0, 0);
	}
}

// OFFSET: 0x0052CCC6
// FUNCTION: fn_06321
CActor::SKILL_RETURN CPCFriendClass::KO_KYOUGAKU(CPC* in_cpPlayer, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_KO_KYOUGAKU* cpSK_KO_KYOUGAKU = (SK_KO_KYOUGAKU*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_KO_KYOUGAKU);
	if (!in_cpTarget)
		return CActor::SKILL_RETURN_FAIL_CONDITION;
	in_cpPlayer->ReduceSPByUseSkill(in_Data.spCost);
	int v = 0;
	in_cpTarget->GetParameterValue(VAR_INT, v);
	int p = max(5, cpSK_KO_KYOUGAKU->GetApplyPercent(in_Data.skLevel) - v / 10);
	if (GetServerRandom(0, 20000) % 100 < p)
	{
		int t = max(1000, cpSK_KO_KYOUGAKU->GetContinuousTM(in_Data.skLevel) - (v / 20) * 1000);
		if (static_cast<CActor*>(in_cpTarget)->SetEffective(EFST_KYOUGAKU, t, 0x3ea, in_Data.skLevel, 0, 0))
			return CActor::SKILL_RETURN_SUCCESS;
	}
	return CActor::SKILL_RETURN_FAIL;
}

// OFFSET: 0x0052C158
// FUNCTION: fn_06311
CActor::SKILL_RETURN CPCFriendClass::KO_GENWAKU(CPC* in_cpPlayer, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_KO_GENWAKU* cpSK_KO_GENWAKU = (SK_KO_GENWAKU*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_KO_GENWAKU);
	in_cpPlayer->ReduceSPByUseSkill(in_Data.spCost);
	int v = 0;
	in_cpTarget->GetParameterValue(VAR_INT, v);
	const int p = max(5, cpSK_KO_GENWAKU->GetApplyPercent(in_Data.skLevel) - v / 10);
	if (GetServerRandom(0, 20000) % 100 < p)
	{
		int tx = 0, ty = 0;
		in_cpTarget->GetParameterValue(VAR_CURXPOS, tx);
		in_cpTarget->GetParameterValue(VAR_CURYPOS, ty);
		int px = 0, py = 0;
		in_cpPlayer->GetParameterValue(VAR_CURXPOS, px);
		in_cpPlayer->GetParameterValue(VAR_CURYPOS, py);
		if (in_cpPlayer->m_mapRes->IsDirectPath(px, py, tx, ty, 1))
		{
			CCharacterMgr::GetObj()->SendMsg(NULL, in_cpPlayer, CM_KNOCKBACK_FORCE, tx, ty, 9, MSGpar::CVar());
			in_cpPlayer->SetHandicapState(HEALTH_CONFUSION, in_cpPlayer, 0xfa, 0, 0, 0, 0);
			CCharacterMgr::GetObj()->SendMsg(NULL, in_cpTarget, CM_KNOCKBACK_FORCE, px, py, 9, MSGpar::CVar());
			in_cpPlayer->SetHandicapState(HEALTH_CONFUSION, in_cpTarget, 0x2ee, 0, 0, 0, 0);
			return CActor::SKILL_RETURN_SUCCESS;
		}
	}
	return CActor::SKILL_RETURN_FAIL;
}

// OFFSET: 0x0052C690
// FUNCTION: fn_06315
CActor::SKILL_RETURN CPCFriendClass::KO_IZAYOI(CPC* in_cpPlayer, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_KO_IZAYOI* cpSK_KO_IZAYOI = (SK_KO_IZAYOI*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_KO_IZAYOI);
	in_cpPlayer->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPlayer->Broadcast_ZC_NOTIFY_SKILL2(in_cpPlayer->GetAccountID(), in_Data.SKID, in_Data.skLevel);
	int v = 0;
	in_cpPlayer->GetParameterValue(VAR_JOBLEVEL, v);
	const int bonus = (v / 2) * in_Data.skLevel;
	static_cast<CActor*>(in_cpPlayer)->SetEffective(EFST_IZAYOI, cpSK_KO_IZAYOI->GetContinuousTM(in_Data.skLevel), bonus, 0, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

namespace
{
struct KG_KAGEHUMIoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_list;
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->IsTarget(m_cpPC, 0))
			m_list.push_back(in_cpActor);
	}
	bool IsApplyTarget(CActor* in_cpActor)
	{
		static int EfstArray[] = {0x14d, 0x18a, 0x1bc, 0x168, 0x79, 0x7a};
		static std::set<int> setApplyEfst(EfstArray, EfstArray + 6);
		bool r = false;
		if (in_cpActor->GetEffective(EFST_HIDING, 0))
		{
			in_cpActor->ResetEffectState(EFFECTSTATE_BURROW);
			r = true;
		}
		if (in_cpActor->GetEffective(EFST_CLOAKING, 0))
		{
			in_cpActor->ResetEffectState(EFFECTSTATE_HIDING);
			r = true;
		}
		for (std::set<int>::iterator it = setApplyEfst.begin(); it != setApplyEfst.end(); ++it)
		{
			if (in_cpActor->GetEffective(*it, 0))
			{
				in_cpActor->ResetEffective(*it, 0);
				r = true;
			}
		}
		return r;
	}
	explicit KG_KAGEHUMIoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
};
}

// OFFSET: 0x0052BC0C
// FUNCTION: fn_06306
CActor::SKILL_RETURN CPCFriendClass::KG_KAGEHUMI(CPC* in_cpPlayer, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_KG_KAGEHUMI* cpSK_KG_KAGEHUMI = (SK_KG_KAGEHUMI*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_KG_KAGEHUMI);
	in_cpPlayer->ReduceSPByUseSkill(in_Data.spCost);
	int x = 0, y = 0;
	in_cpPlayer->GetParameterValue(VAR_CURXPOS, x);
	in_cpPlayer->GetParameterValue(VAR_CURYPOS, y);
	in_cpPlayer->Broadcast_ZC_NOTIFY_SKILL2(in_cpPlayer->GetAccountID(), in_Data.SKID, in_Data.skLevel);
	KG_KAGEHUMIoperation operation(in_cpPlayer);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpPlayer->GetMapRes(), x, y, cpSK_KG_KAGEHUMI->GetApplyRadius(in_Data.skLevel)), operation);
	int tm = cpSK_KG_KAGEHUMI->GetContinuousTM(in_Data.skLevel);
	if (!operation.m_list.empty())
	{
		for (std::vector<CActor*>::iterator it = operation.m_list.begin(); it != operation.m_list.end(); ++it)
		{
			CActor* a = *it;
			if (a->GetType() != PC_TYPE)
				continue;
			if (operation.IsApplyTarget(a) == true)
				a->SetEffective(EFST_KG_KAGEHUMI, tm, 1, 0, 0, 0);
		}
	}
	return CActor::SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x0052BE63
// FUNCTION: fn_06308
CActor::SKILL_RETURN CPCFriendClass::KG_KYOMU(CPC* in_cpPlayer, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_KG_KYOMU* cpSK_KG_KYOMU = (SK_KG_KYOMU*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_KG_KYOMU);
	in_cpPlayer->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPlayer->ConsumeItemForSkill(0x1d64, 1);
	in_cpPlayer->Broadcast_ZC_NOTIFY_SKILL2(in_cpTarget->GetAccountID(), in_Data.SKID, in_Data.skLevel);
	static_cast<CActor*>(in_cpTarget)->SetEffective(EFST_KYOMU, cpSK_KG_KYOMU->GetContinuousTM(in_Data.skLevel), in_Data.skLevel, 0, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x0052BD8C
// FUNCTION: fn_06307
CActor::SKILL_RETURN CPCFriendClass::KG_KAGEMUSYA(CPC* in_cpPlayer, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_KG_KAGEMUSYA* cpSK_KG_KAGEMUSYA = (SK_KG_KAGEMUSYA*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_KG_KAGEMUSYA);
	in_cpPlayer->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPlayer->ConsumeItemForSkill(0x1d64, 1);
	in_cpPlayer->Broadcast_ZC_NOTIFY_SKILL2(in_cpTarget->GetAccountID(), in_Data.SKID, in_Data.skLevel);
	static_cast<CActor*>(in_cpTarget)->SetEffective(EFST_KAGEMUSYA, cpSK_KG_KAGEMUSYA->GetContinuousTM(in_Data.skLevel), in_Data.skLevel * 2, 0, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x0052DF36
// FUNCTION: fn_06333
CActor::SKILL_RETURN CPCFriendClass::OB_ZANGETSU(CPC* in_cpPlayer, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_OB_ZANGETSU* cpSK_OB_ZANGETSU = (SK_OB_ZANGETSU*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_OB_ZANGETSU);
	in_cpPlayer->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPlayer->Broadcast_ZC_NOTIFY_SKILL2(in_cpTarget->GetAccountID(), in_Data.SKID, in_Data.skLevel);
	static_cast<CActor*>(in_cpTarget)->SetEffective(EFST_ZANGETSU, cpSK_OB_ZANGETSU->GetContinuousTM(in_Data.skLevel), in_Data.skLevel, (short)in_cpPlayer->m_characterInfo.clevel, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x0052DDF1
// FUNCTION: fn_06332
CActor::SKILL_RETURN CPCFriendClass::OB_OBOROGENSOU(CPC* in_cpPlayer, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_OB_OBOROGENSOU* cpSK_OB_OBOROGENSOU = (SK_OB_OBOROGENSOU*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_OB_OBOROGENSOU);
	in_cpPlayer->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPlayer->Broadcast_ZC_NOTIFY_SKILL2(in_cpTarget->GetAccountID(), in_Data.SKID, in_Data.skLevel);
	int v = 0;
	in_cpTarget->GetParameterValue(VAR_INT, v);
	const int p = max(5, cpSK_OB_OBOROGENSOU->GetApplyPercent(in_Data.skLevel) + (in_Data.skLevel * 5 - v / 2));
	if (GetServerRandom(0, 20000) % 100 < p)
	{
		static_cast<CActor*>(in_cpTarget)->SetEffective(EFST_GENSOU, cpSK_OB_OBOROGENSOU->GetContinuousTM(in_Data.skLevel), in_Data.skLevel, 0, 0, 0);
		return CActor::SKILL_RETURN_SUCCESS;
	}
	return CActor::SKILL_RETURN_FAIL;
}

// OFFSET: 0x0052DD2E
// FUNCTION: fn_06331
CActor::SKILL_RETURN CPCFriendClass::OB_AKAITSUKI(CPC* in_cpPlayer, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_OB_AKAITSUKI* cpSK_OB_AKAITSUKI = (SK_OB_AKAITSUKI*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_OB_AKAITSUKI);
	in_cpPlayer->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPlayer->Broadcast_ZC_NOTIFY_SKILL2(in_cpTarget->GetAccountID(), in_Data.SKID, in_Data.skLevel);
	static_cast<CActor*>(in_cpTarget)->SetEffective(EFST_AKAITSUKI, cpSK_OB_AKAITSUKI->GetContinuousTM(in_Data.skLevel), in_Data.skLevel, 0, 0, 0);
	return CActor::SKILL_RETURN_FAIL;
}
