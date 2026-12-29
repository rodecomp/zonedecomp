// CNpcElemental (NPCElemental.cpp): the elemental a sorcerer summons. It works for its owner, the PC at m_myParentAID.
#include "AegisChanges.h"
#include "GameNames.h"
#include <map>
#include "PC.h"
#include "NPCElemental.h"
#include "CharacterMgr.h"
#include "FSMMgr.h"
#include "EStateTypeInfoMgr.h"
#include "CInstantVar.h"
#include "MapRes.h"
#include "MSGpar.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfo2.h"
#include "SkillTypeInfoMgr.h"
#include "SKILLATTACK_MSG.h"
#include "ZoneProcessStuff.h"
#include "Actor.h"
#include "ZoneSkillGroupUniqueIDGenerator.h"
#include "Skills/SK_EL_FIRE_ARROW.h"
#include "Skills/SK_EL_ICE_NEEDLE.h"
#include "Skills/SK_EL_HEATER.h"
#include "Skills/SK_EL_PYROTECHNIC.h"
#include "Skills/SK_EL_TROPIC.h"
#include "Skills/SK_EL_AQUAPLAY.h"
#include "Skills/SK_EL_COOLER.h"
#include "Skills/SK_EL_CHILLY_AIR.h"
#include "Skills/SK_EL_GUST.h"
#include "Skills/SK_EL_BLAST.h"
#include "Skills/SK_EL_WILD_STORM.h"
#include "Skills/SK_EL_PETROLOGY.h"
#include "Skills/SK_EL_CURSED_SOIL.h"
#include "Skills/SK_EL_UPHEAVAL.h"
#include "Skills/SK_EL_WIND_CURTAIN.h"
#include "Skills/SK_EL_SOLID_SKIN.h"
#include "Skills/SK_EL_STONE_SHIELD.h"
#include "Skills/SK_EL_CIRCLE_OF_FIRE.h"
#include "Skills/SK_EL_FIRE_CLOAK.h"
#include "Skills/SK_EL_FIRE_MANTLE.h"
#include "Skills/SK_EL_WATER_SCREEN.h"
#include "Skills/SK_EL_WATER_DROP.h"
#include "Skills/SK_EL_WATER_BARRIER.h"
#include "Skills/SK_EL_WIND_STEP.h"
#include "Skills/SK_EL_ZEPHYR.h"
#include "Skills/SK_EL_POWER_OF_GAIA.h"
#include "NCriticalErrorLog.h"
#include "ExpParameter.h"
#include <string.h>
#include "ZoneEnums.h"

// OFFSET: 0x005866EB
// FUNCTION: fn_08269
CNpcElemental::CNpcElemental()
{
	m_type = 0xa;
}

// OFFSET: 0x00586738
// FUNCTION: fn_08270
CNpcElemental::~CNpcElemental() {}

// OFFSET: 0x00589F26
// FUNCTION: fn_08322
CPC* CNpcElemental::GetOwner() const
{
	return (CPC*)CCharacterMgr::GetObj()->FindCharacter(GetParentAID(), 0);
}

// OFFSET: 0x00589F21
// FUNCTION: fn_08321
CCharacter* CNpcElemental::GetMyOwner()
{
	return GetOwner();
}

// OFFSET: 0x00589E28
// FUNCTION: fn_08315
int CNpcElemental::GetBaseFlee()
{
	return m_baseFlee;
}

// OFFSET: 0x00589E2F
// FUNCTION: fn_08316
int CNpcElemental::GetBaseHit()
{
	return m_baseHit;
}

// OFFSET: 0x00589EDF
// FUNCTION: fn_08319
int CNpcElemental::GetMaxSP()
{
	return m_characterInfo.maxsp;
}

// OFFSET: 0x00589FC4
// FUNCTION: fn_08325
void CNpcElemental::InitCore()
{
	CNpcMob::InitCore();
	m_enemyInfo.clear();
}

// OFFSET: 0x0058A0BB
// FUNCTION: fn_08329
void CNpcElemental::OnDead(unsigned long in_Killer , int in_unknown1, int in_unknown2)
{
	CCharacterMgr::GetObj()->SendMsg(this, this, CM_ELEMENTAL_DELETE, 0, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x00586831
// FUNCTION: fn_08274
void CNpcElemental::ChangeHP(int in_Amount)
{
	m_characterInfo.hp += in_Amount;
	if (m_characterInfo.hp < 0)
		m_characterInfo.hp = 0;
	if (m_characterInfo.hp > GetMaxHP())
		m_characterInfo.hp = GetMaxHP();
	NotifyParameter(VAR_HP, m_characterInfo.hp);
	BroadcastHP();
}

// OFFSET: 0x00572310
// FUNCTION: fn_07727
void CNpcElemental::ChangeSP(int in_Amount)
{
	m_characterInfo.sp += in_Amount;
	if (m_characterInfo.sp < 0)
		m_characterInfo.sp = 0;
	if (m_characterInfo.sp > GetMaxSP())
		m_characterInfo.sp = GetMaxSP();
	NotifyParameter(VAR_SP, m_characterInfo.sp);
}

// OFFSET: 0x005867B4
// FUNCTION: fn_08272
void CNpcElemental::BroadcastHP()
{
	CPC* owner = GetOwner();
	if (owner)
		owner->BroadcastHP(GetAccountID(), m_characterInfo.hp, GetMaxHP());
}

inline ENEMY_INFO* CNpcElemental::SearchEnemyInfo(unsigned long in_AID)
{
	for (std::vector<ENEMY_INFO>::iterator it = m_enemyInfo.begin(); it != m_enemyInfo.end(); ++it)
	{
		if (it->AID == in_AID)
			return &*it;
	}
	return NULL;
}

// OFFSET: 0x0058A927
// FUNCTION: fn_08341
void CNpcElemental::UpdateEnemyInfo()
{
	unsigned long now = timeGetTime();
	std::vector<ENEMY_INFO>::iterator it = m_enemyInfo.begin();
	while (it != m_enemyInfo.end())
	{
		if (it->attackinglastTime + 1800 < now)
			it = m_enemyInfo.erase(it);
		else
			++it;
	}
}

// OFFSET: 0x00589FDA
// FUNCTION: fn_08326
void CNpcElemental::InsertEnemyInfo(ENEMY_INFO* in_pInfo)
{
	for (std::vector<ENEMY_INFO>::iterator iter = m_enemyInfo.begin(); iter != m_enemyInfo.end(); ++iter)
	{
		if (iter->AID == in_pInfo->AID)
		{
			iter->attackinglastTime = timeGetTime();
			UpdateEnemyInfo();
			return;
		}
	}
	in_pInfo->attackinglastTime = timeGetTime();
	m_enemyInfo.push_back(*in_pInfo);
	UpdateEnemyInfo();
}

// OFFSET: 0x00589EE6
// FUNCTION: fn_08320
int CNpcElemental::GetModifiedValueByEnemySize(int in_Value)
{
	int modified = in_Value;
	const std::vector<ENEMY_INFO>& enemies = m_enemyInfo;
	int count = (int)enemies.size();
	if (count >= 3)
	{
		if (count > 22)
			count = 22;
		modified = in_Value - (count - 2) * in_Value * 5 / 100;
	}
	return modified;
}

// OFFSET: 0x0058A739
// FUNCTION: fn_08335
void CNpcElemental::PacketSend_ZC_EL_INIT()
{
	CPC* owner = GetOwner();
	if (owner)
	{
#pragma pack(push, 1)
		struct PACKET_ZC_EL_INIT
		{
			short PacketType;
			unsigned long AID;
			int hp;
			int maxHP;
			int sp;
			int maxSP;
		};
#pragma pack(pop)
		PACKET_ZC_EL_INIT packet = { 0 };
		packet.PacketType = HEADER_ZC_EL_INIT;
		packet.AID = GetAccountID();
		packet.maxHP = GetMaxHP();
		packet.hp = m_characterInfo.hp;
		packet.maxSP = GetMaxSP();
		packet.sp = m_characterInfo.sp;
		owner->ForceSend(sizeof(packet), (char*)&packet);
	}
}

// OFFSET: 0x0058A96F
// FUNCTION: fn_08342
void CNpcElemental::UpdateParameterValue(unsigned short in_VarID, PARAMVALUE in_Value)
{
	switch (in_VarID)
	{
	case VAR_HP:
		if (in_Value > 0)
			break;
	case 0xca:
		ChangeHP(in_Value);
		break;
	case VAR_SP:
		if (in_Value > 0)
			break;
	case 0xcb:
		ChangeSP(in_Value);
		break;
	case VAR_MAXHP:
		CNPC::UpdateParameterValue(in_VarID, in_Value);
		NotifyParameter(in_VarID, GetMaxHP());
		break;
	case VAR_MAXSP:
		CNPC::UpdateParameterValue(in_VarID, in_Value);
		NotifyParameter(in_VarID, GetMaxSP());
		break;
	default:
		CNPC::UpdateParameterValue(in_VarID, in_Value);
		break;
	}
}

// ASB6 0x5215d6 (one body for the three followers): monsters pass over it under King's Grace only, hidden or not
// OFFSET: 0x00572B6D
// FUNCTION: fn_07756
int CNpcElemental::IsAvoidable(int race, int _class, int level)
{
	return m_asb6Fvar400() ? 1 : 0;
}

// OFFSET: 0x0058A030
// FUNCTION: fn_08327
int CNpcElemental::IsTarget(CCharacter* in_pCh, unsigned long in_Flag)
{
	CPC* owner = GetOwner();
	if (owner && in_pCh != (CCharacter*)owner)
		return owner->IsTarget(in_pCh, in_Flag);
	return 0;
}

// OFFSET: 0x0058A7C3
// FUNCTION: fn_08336
void CNpcElemental::Reset()
{
	m_baseFlee = 0;
	m_baseHit = 0;
	m_Kind = 1;
	m_Scale = 1;
	CNpcMob::Reset();
}

// OFFSET: 0x005867E6
// FUNCTION: fn_08273
void CNpcElemental::ChangeControlMode(int in_Mode)
{
	if (in_Mode == m_npcType)
		return;
	if (m_currentState != DEAD_ST)
		SetCurrentFSMState(0);
	m_npcType = (unsigned char)in_Mode;
	m_npcStateUpdater.SetFSM(g_fsmMgr.GetFSM(m_npcType));
}

// OFFSET: 0x00589F3A
// FUNCTION: fn_08323
int CNpcElemental::GetSpeed()
{
	CPC* owner = GetOwner();
	if (owner)
		return owner->GetSpeed();
	return CNPC::GetSpeed();
}

// OFFSET: 0x00573C8E
// FUNCTION: fn_07778
void CNpcElemental::OnSHARE_EXP(CCharacter* in_pSender, int in_Exp)
{
	if (in_Exp > 0)
		CCharacterMgr::GetObj()->SendMsg(in_pSender, GetParentAID(), CM_SHARE_EXP, in_Exp, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x00573CB9
// FUNCTION: fn_07779
void CNpcElemental::OnSHARE_JOBEXP(CCharacter* in_pSender, int in_Exp)
{
	CCharacterMgr::GetObj()->SendMsg(in_pSender, GetParentAID(), CM_SHARE_JOBEXP, in_Exp, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x00573451
// FUNCTION: fn_07766
void CNpcElemental::OnADD_EXP(CCharacter* in_pSender, int in_Exp)
{
	if (in_Exp > 0)
		CCharacterMgr::GetObj()->SendMsg(in_pSender, GetParentAID(), CM_ADD_EXP, in_Exp, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x0057347C
// FUNCTION: fn_07767
void CNpcElemental::OnADD_JOBEXP(CCharacter* in_pSender, int in_Exp, int in_Par2, int in_Par3)
{
	CCharacterMgr::GetObj()->SendMsg(in_pSender, GetParentAID(), CM_ADD_JOBEXP, in_Exp, 0, 0, MSGpar::CVar());
}

// The elemental pays skill costs out of its own SP (parameter 7), like the mercenary does.
// OFFSET: 0x0049C96D
// FUNCTION: fn_04246
void CNpcElemental::ReduceSPByUseSkill(int in_SPCost)
{
	UpdateParameterValue(VAR_SP, -in_SPCost);
}

// OFFSET: 0x0058A0D6
// FUNCTION: fn_08330
int CNpcElemental::OnGET_GRID_IFEXPSHARE(CCharacter* in_pSender, int in_A, int in_B, int in_C, MSGpar::CVar in_Var)
{
	return CCharacterMgr::GetObj()->SendMsg(in_pSender, GetParentAID(), CM_GET_GRID_IFEXPSHARE, in_A, in_B, in_C, in_Var);
}

// OFFSET: 0x0058A846
// FUNCTION: fn_08338
void CNpcElemental::SetSummaryData(const ElementalStuff::enumKind in_Kind, const ElementalStuff::enumScale in_Scale,
	const ElementalStuff::ESummaryData& in_SummaryData)
{
	m_Kind = in_Kind;
	if (in_Kind != 1 && in_Kind != 2 && in_Kind != 3 && in_Kind != 4)
		m_Kind = 1;
	m_Scale = in_Scale;
	if (in_Scale != 1 && in_Scale != 2 && in_Scale != 3)
		m_Scale = 1;
	m_characterInfo.maxhp = in_SummaryData.m_maxhp;
	m_characterInfo.hp = in_SummaryData.m_hp;
	m_characterInfo.maxsp = in_SummaryData.m_maxsp;
	m_characterInfo.sp = in_SummaryData.m_sp;
	m_characterInfo.atk2 = m_characterInfo.atk1 = in_SummaryData.m_atk;
	m_characterInfo.attackMT = (short)in_SummaryData.m_attackMT;
	m_characterInfo.def = (short)in_SummaryData.m_def;
	m_characterInfo.mdef = in_SummaryData.m_mdef;
	m_baseFlee = in_SummaryData.m_flee;
	m_baseHit = in_SummaryData.m_hit;
	m_unk874 = in_SummaryData.m_matk;
	m_InstantVar(static_cast<CInstantVar::enumVAR>(0x40), m_characterInfo.attackMT);
}

// OFFSET: 0x0058A7E5
// FUNCTION: fn_08337
void CNpcElemental::SetEfstData(const std::vector<Effect3rd::tagEffect3rdDBFmt>& in_EfstList)
{
	for (std::vector<Effect3rd::tagEffect3rdDBFmt>::const_iterator it = in_EfstList.begin(); it != in_EfstList.end();
		++it)
	{
		int time = it->TimeMS;
		if (time == 0 && EStateTypeInfoMgr::GetObj()->IsSaveInfinitTimeEfst(it->ID))
			time = 0x270f;
		SetEffective(it->ID, time, it->Data1, it->Data2, it->Data3, 0 , true, -1);
	}
}

// OFFSET: 0x00589F56
// FUNCTION: fn_08324
void CNpcElemental::GetSummaryData(ElementalStuff::ESummaryData& out_SummaryData) const
{
	out_SummaryData.m_maxhp = m_characterInfo.maxhp;
	out_SummaryData.m_hp = m_characterInfo.hp;
	out_SummaryData.m_maxsp = m_characterInfo.maxsp;
	out_SummaryData.m_sp = m_characterInfo.sp;
	out_SummaryData.m_atk = m_characterInfo.atk1;
	out_SummaryData.m_matk = m_unk874;
	out_SummaryData.m_attackMT = m_characterInfo.attackMT;
	out_SummaryData.m_def = m_characterInfo.def;
	out_SummaryData.m_mdef = m_characterInfo.mdef;
	out_SummaryData.m_flee = m_baseFlee;
	out_SummaryData.m_hit = m_baseHit;
}

// OFFSET: 0x00589E36
// FUNCTION: fn_08317
void CNpcElemental::GetEffectData(std::vector<Effect3rd::tagEffect3rdDBFmt>& out_EfstList) const
{
	const unsigned long curTime = timeGetTime();
	for (std::map<int, EFFECTIVE_INFO>::const_iterator it = m_effectiveList.begin(); it != m_effectiveList.end(); ++it)
	{
		const int EFST = it->first;
		const EFFECTIVE_INFO& info = it->second;
		if (!EStateTypeInfoMgr::GetObj()->IsSave(curTime, EFST, info))
			continue;
		int remain = (info.time == 0x270f) ? 0 : info.time - curTime;
		out_EfstList.push_back(Effect3rd::tagEffect3rdDBFmt(EFST, (remain == 0x270f) ? 0x270e : remain, info.val[0], info.val[1], info.val[2]));
	}
}

// OFFSET: 0x0058743C
// FUNCTION: fn_08285
void CNpcElemental::EL_FIRE_MANTLE_OnTouched(CCharacter* in_cpCh, int in_Level, unsigned long in_SrcAID)
{
	static CSkillTypeInfo2* cpSkill = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_FIRE_MANTLE);
	CCharacter* owner = GetOwner();
	if (!owner)
		return;
	if (!in_cpCh->IsTarget(owner, 0))
		return;
	if (owner == in_cpCh)
		return;
	int value = 0;
	in_cpCh->GetParameterValue(VAR_CLASS, value);
	if (value == 1)
		return;
	int x;
	int y;
	in_cpCh->GetParameterValue(VAR_CURXPOS, x);
	in_cpCh->GetParameterValue(VAR_CURYPOS, y);
	CCharacterMgr::GetObj()->SendMsg((CCharacter*)0, in_cpCh, CM_MOVE_STOP, x, y, 1, MSGpar::CVar());
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_EL_FIRE_MANTLE;
	msg.srcAID = in_SrcAID;
	msg.targetAID = in_cpCh->GetAccountID();
	msg.m_HitCount = 1;
	msg.actionType = ACTION_SPLASH;
	msg.m_SKLevel = (short)in_Level;
	msg.skLevel = (short)in_Level;
	msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
	int percent = cpSkill->GetATKPercent(in_Level);
	SkillAttack(&msg, percent, 0x64, false);
	myKnockback(in_cpCh, 3, 1, false);
	SetHandicapState(BODY_BURNNING, in_cpCh, 0x32, 0, 0, 0, 0);
	CCharacterMgr::GetObj()->SendMsg(this, in_SrcAID, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x0058923F
// FUNCTION: fn_08305
void CNpcElemental::EL_WATER_BARRIER_OnTouched(CCharacter* in_cpCh, int in_Level, unsigned long in_SrcAID)
{
	static CSkillTypeInfo2* cpSkill = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_WATER_BARRIER);
	CCharacterMgr::GetObj()->SendMsg(this, in_cpCh, CM_SETINVINCIBLE, 0x3e8, 0x20d6, 0, MSGpar::CVar());
	if (in_cpCh->GetEffective(EFST_WATER_BARRIER, 0) == 0)
		in_cpCh->SetEffective(EFST_WATER_BARRIER, 0x270f, 1, 0, 0, 0);
}

// OFFSET: 0x00589D38
// FUNCTION: fn_08314
void CNpcElemental::EL_ZEPHYR__OnTouched(CCharacter* in_cpCh, int in_Level, unsigned long in_SrcAID)
{
	static CSkillTypeInfo2* cpSkill = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_ZEPHYR);
	CCharacterMgr::GetObj()->SendMsg(this, in_cpCh, CM_SETINVINCIBLE, 0x3e8, 0x20d9, 0, MSGpar::CVar());
	if (in_cpCh->GetEffective(EFST_ZEPHYR, 0) != 0)
		return;
	CCharacter* owner = GetOwner();
	if (owner == NULL)
		return;
	int value = 1;
	owner->GetParameterValue(VAR_JOBLEVEL, value);
	in_cpCh->SetEffective(EFST_ZEPHYR, 0x270f, 1, value / 2, 0, 0);
}

// OFFSET: 0x00588040
// FUNCTION: fn_08293
void CNpcElemental::EL_POWER_OF_GAIA_OnTouched(CCharacter* in_cpCh, int in_Level, unsigned long in_SrcAID)
{
	static CSkillTypeInfo2* cpSkill = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_POWER_OF_GAIA);
	CCharacterMgr::GetObj()->SendMsg(this, in_cpCh, CM_SETINVINCIBLE, 0x3e8, 0x20dc, 0, MSGpar::CVar());
	if (in_cpCh->GetEffective(EFST_POWER_OF_GAIA, 0) != 0)
		return;
	CCharacter* owner = GetOwner();
	if (owner == NULL)
		return;
	int value = 1;
	owner->GetParameterValue(VAR_JOBLEVEL, value);
	in_cpCh->SetEffective(EFST_POWER_OF_GAIA, 0x270f, 1, (0x3c - value < 0) ? 0 : 0x3c - value, 0, 0);
}

// OFFSET: 0x0058A5DF
// FUNCTION: fn_08334
void CNpcElemental::OnTouchedSkillObject(int in_Par1, int in_Par2, int in_Par3)
{
	// base: par2 is the skill object's info block (CSkill sends 0x47 with par3 = 1); SKID = info->data3
	const MSG_TYPE4_FIVEDWORD* info = (const MSG_TYPE4_FIVEDWORD*)in_Par2;
	const int srcAID = (int)info->data1;
	const int level = (int)info->data2;
	const int SKID = (int)info->data3;
	CCharacter* cpCh = CCharacterMgr::GetObj()->FastFindCharacter(in_Par1);
	if (!cpCh)
		return;
	if (GetMapRes() == 0 || cpCh->GetMapRes() == 0)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("NPCElemental.cpp", 374,
			"CPC::OnTouchedSkillObject, MapRes NULL, SKID(%d)\n", SKID);
		return;
	}
	int state;
	cpCh->GetParameterValue(VAR_STATE, state);
	if (state == 5)
		return;
	if (g_skillTypeInfoMgr.GetSkillPattern((unsigned short)SKID) == 2)
	{
		int value;
		cpCh->GetParameterValue(VAR_ISMAGICIMMUNE, value);
		if (value != 0)
			return;
	}
	if (cpCh->GetType() == PC_TYPE)
	{
		int value = 0x6f;
		value = cpCh->GetEffective(value, 0);
		if (value != 0)
			return;
	}
	if (cpCh->GetEffective(EFST_HOVERING, 0) != 0 && g_skillTypeInfoMgr.IsSkillCategory((unsigned short)SKID, 7))
		return;
	switch (SKID)
	{
	case SKID_EL_FIRE_MANTLE:
		EL_FIRE_MANTLE_OnTouched(cpCh, level, srcAID);
		break;
	case SKID_EL_WATER_BARRIER:
		EL_WATER_BARRIER_OnTouched(cpCh, level, srcAID);
		break;
	case SKID_EL_ZEPHYR:
		EL_ZEPHYR__OnTouched(cpCh, level, srcAID);
		break;
	case SKID_EL_POWER_OF_GAIA:
		EL_POWER_OF_GAIA_OnTouched(cpCh, level, srcAID);
		break;
	}
}

// OFFSET: 0x0058A102
// FUNCTION: fn_08331
int CNpcElemental::OnMsg(CCharacter* sender, CCharacter* receiver, unsigned long msgID, int par1, int par2, int par3,
	MSGpar::CVar par4)
{
	if (m_mapRes == 0)
		return 0;
	switch (msgID)
	{
	case CM_ADD_EXP:
		OnADD_EXP(sender, par1);
		break;
	case CM_SHARE_EXP:
		OnSHARE_EXP(sender, par1);
		break;
	case CM_ADD_JOBEXP:
		OnADD_JOBEXP(sender, par1, par2, par3);
		break;
	case CM_SHARE_JOBEXP:
		OnSHARE_JOBEXP(sender, par1);
		break;
	case CM_TOUCHED_SKILLOBJECT:
		OnTouchedSkillObject(par1, par2, par3);
		break;
	case CM_ELEMENTAL_DELETE:
		CCharacterMgr::GetObj()->SendMsg((CCharacter*)0, GetParentAID(), CM_ELEMENTAL_DELETE, 0, 0, 0, MSGpar::CVar());
		break;
	case CM_THIRDJOB_SKILL_OPERATE_TOCHARACTER:
		OnThirdJobSkillOperateToCharacter((unsigned short)par1, par2, (MSG_TYPE_SKILLDATA*)par3, static_cast<int>(par4));
		break;
	case CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER:
		OnThirdJobSkillAttackToCharacter((unsigned short)par1, par2, (MSG_TYPE_SKILLDATA*)par3, static_cast<int>(par4));
		break;
	case CM_GET_GRID_IFEXPSHARE:
		return OnGET_GRID_IFEXPSHARE(sender, par1, par2, par3, par4);
	case CM_QUESTMISSION_HUNTINGLIST:
		CCharacterMgr::GetObj()->SendMsg((CCharacter*)0, GetParentAID(), CM_QUESTMISSION_HUNTINGLIST, par1, 0, 0, MSGpar::CVar());
		break;
	default:
		CNpcMob::OnMsg(sender, receiver, msgID, par1, par2, par3, par4);  // base drops the result
		break;
	}
	return 0;
}

// ---- elemental buff skills ----
// OFFSET: 0x00586B7C
// FUNCTION: fn_08278
CActor::SKILL_RETURN CNpcElemental::EL_CIRCLE_OF_FIRE(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_EL_CIRCLE_OF_FIRE* cpSK_EL_CIRCLE_OF_FIRE = (SK_EL_CIRCLE_OF_FIRE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_CIRCLE_OF_FIRE);
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	ReduceSPByUseSkill(in_Data.spCost);
	SetEffective(EFST_CIRCLE_OF_FIRE, cpSK_EL_CIRCLE_OF_FIRE->GetEFSTLifeTM(in_Data.skLevel), in_Data.skLevel,
		cpSK_EL_CIRCLE_OF_FIRE->GetATKPercent(in_Data.skLevel), cpSK_EL_CIRCLE_OF_FIRE->GetCostSPAmount(in_Data.skLevel), 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00587953
// FUNCTION: fn_08288
CActor::SKILL_RETURN CNpcElemental::EL_HEATER(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_EL_HEATER* cpSK_EL_HEATER = (SK_EL_HEATER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_HEATER);
	ReduceSPByUseSkill(in_Data.spCost);
	CPC* owner = GetOwner();
	if (owner == NULL)
		return SKILL_RETURN_FAIL;
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	int ownerValue = 0;
	owner->GetParameterValue(VAR_JOBLEVEL, ownerValue);
	SetEffective(EFST_HEATER, cpSK_EL_HEATER->GetEFSTLifeTM(in_Data.skLevel), 1, ownerValue,
		cpSK_EL_HEATER->GetCostSPAmount(in_Data.skLevel), 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00588132
// FUNCTION: fn_08294
CActor::SKILL_RETURN CNpcElemental::EL_PYROTECHNIC(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_EL_PYROTECHNIC* cpSK_EL_PYROTECHNIC = (SK_EL_PYROTECHNIC*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_PYROTECHNIC);
	ReduceSPByUseSkill(in_Data.spCost);
	CPC* owner = GetOwner();
	if (owner == NULL)
		return SKILL_RETURN_FAIL;
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	int ownerValue = 0;
	owner->GetParameterValue(VAR_JOBLEVEL, ownerValue);
	SetEffective(EFST_PYROTECHNIC, cpSK_EL_PYROTECHNIC->GetEFSTLifeTM(in_Data.skLevel), 1, ownerValue,
		cpSK_EL_PYROTECHNIC->GetCostSPAmount(in_Data.skLevel), 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00588C07
// FUNCTION: fn_08301
CActor::SKILL_RETURN CNpcElemental::EL_TROPIC(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_EL_TROPIC* cpSK_EL_TROPIC = (SK_EL_TROPIC*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_TROPIC);
	ReduceSPByUseSkill(in_Data.spCost);
	CPC* owner = GetOwner();
	if (owner == NULL)
		return SKILL_RETURN_FAIL;
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	int ownerValue = 0;
	owner->GetParameterValue(VAR_JOBLEVEL, ownerValue);
	SetEffective(EFST_TROPIC, cpSK_EL_TROPIC->GetEFSTLifeTM(in_Data.skLevel), GetSummonScale(), ownerValue,
		cpSK_EL_TROPIC->GetCostSPAmount(in_Data.skLevel), 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x0058688E
// FUNCTION: fn_08275
CActor::SKILL_RETURN CNpcElemental::EL_AQUAPLAY(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_EL_AQUAPLAY* cpSK_EL_AQUAPLAY = (SK_EL_AQUAPLAY*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_AQUAPLAY);
	ReduceSPByUseSkill(in_Data.spCost);
	CPC* owner = GetOwner();
	if (owner == NULL)
		return SKILL_RETURN_FAIL;
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	int ownerValue = 0;
	owner->GetParameterValue(VAR_JOBLEVEL, ownerValue);
	SetEffective(EFST_AQUAPLAY, cpSK_EL_AQUAPLAY->GetEFSTLifeTM(in_Data.skLevel), 1, ownerValue,
		cpSK_EL_AQUAPLAY->GetCostSPAmount(in_Data.skLevel), 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00586C5E
// FUNCTION: fn_08279
CActor::SKILL_RETURN CNpcElemental::EL_COOLER(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_EL_COOLER* cpSK_EL_COOLER = (SK_EL_COOLER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_COOLER);
	ReduceSPByUseSkill(in_Data.spCost);
	CPC* owner = GetOwner();
	if (owner == NULL)
		return SKILL_RETURN_FAIL;
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	int ownerValue = 0;
	owner->GetParameterValue(VAR_JOBLEVEL, ownerValue);
	SetEffective(EFST_COOLER, cpSK_EL_COOLER->GetEFSTLifeTM(in_Data.skLevel), 1, ownerValue,
		cpSK_EL_COOLER->GetCostSPAmount(in_Data.skLevel), 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00586A82
// FUNCTION: fn_08277
CActor::SKILL_RETURN CNpcElemental::EL_CHILLY_AIR(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_EL_CHILLY_AIR* cpSK_EL_CHILLY_AIR = (SK_EL_CHILLY_AIR*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_CHILLY_AIR);
	ReduceSPByUseSkill(in_Data.spCost);
	CPC* owner = GetOwner();
	if (owner == NULL)
		return SKILL_RETURN_FAIL;
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	int ownerValue = 0;
	owner->GetParameterValue(VAR_JOBLEVEL, ownerValue);
	SetEffective(EFST_CHILLY_AIR, cpSK_EL_CHILLY_AIR->GetEFSTLifeTM(in_Data.skLevel), 1, ownerValue,
		cpSK_EL_CHILLY_AIR->GetCostSPAmount(in_Data.skLevel), 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00587859
// FUNCTION: fn_08287
CActor::SKILL_RETURN CNpcElemental::EL_GUST(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_EL_GUST* cpSK_EL_GUST = (SK_EL_GUST*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_GUST);
	ReduceSPByUseSkill(in_Data.spCost);
	CPC* owner = GetOwner();
	if (owner == NULL)
		return SKILL_RETURN_FAIL;
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	int ownerValue = 0;
	owner->GetParameterValue(VAR_JOBLEVEL, ownerValue);
	SetEffective(EFST_GUST, cpSK_EL_GUST->GetEFSTLifeTM(in_Data.skLevel), 1, ownerValue,
		cpSK_EL_GUST->GetCostSPAmount(in_Data.skLevel), 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00586988
// FUNCTION: fn_08276
CActor::SKILL_RETURN CNpcElemental::EL_BLAST(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_EL_BLAST* cpSK_EL_BLAST = (SK_EL_BLAST*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_BLAST);
	ReduceSPByUseSkill(in_Data.spCost);
	CPC* owner = GetOwner();
	if (owner == NULL)
		return SKILL_RETURN_FAIL;
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	int ownerValue = 0;
	owner->GetParameterValue(VAR_JOBLEVEL, ownerValue);
	SetEffective(EFST_BLAST, cpSK_EL_BLAST->GetEFSTLifeTM(in_Data.skLevel), 1, ownerValue,
		cpSK_EL_BLAST->GetCostSPAmount(in_Data.skLevel), 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00589727
// FUNCTION: fn_08309
CActor::SKILL_RETURN CNpcElemental::EL_WILD_STORM(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_EL_WILD_STORM* cpSK_EL_WILD_STORM = (SK_EL_WILD_STORM*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_WILD_STORM);
	ReduceSPByUseSkill(in_Data.spCost);
	CPC* owner = GetOwner();
	if (owner == NULL)
		return SKILL_RETURN_FAIL;
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	int ownerValue = 0;
	owner->GetParameterValue(VAR_JOBLEVEL, ownerValue);
	SetEffective(EFST_WILD_STORM, cpSK_EL_WILD_STORM->GetEFSTLifeTM(in_Data.skLevel), 1, ownerValue,
		cpSK_EL_WILD_STORM->GetCostSPAmount(in_Data.skLevel), 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00587DE2
// FUNCTION: fn_08291
CActor::SKILL_RETURN CNpcElemental::EL_PETROLOGY(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_EL_PETROLOGY* cpSK_EL_PETROLOGY = (SK_EL_PETROLOGY*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_PETROLOGY);
	ReduceSPByUseSkill(in_Data.spCost);
	CPC* owner = GetOwner();
	if (owner == NULL)
		return SKILL_RETURN_FAIL;
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	int ownerValue = 0;
	owner->GetParameterValue(VAR_JOBLEVEL, ownerValue);
	SetEffective(EFST_PETROLOGY, cpSK_EL_PETROLOGY->GetEFSTLifeTM(in_Data.skLevel), 1, ownerValue,
		cpSK_EL_PETROLOGY->GetCostSPAmount(in_Data.skLevel), 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00586D58
// FUNCTION: fn_08280
CActor::SKILL_RETURN CNpcElemental::EL_CURSED_SOIL(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_EL_CURSED_SOIL* cpSK_EL_CURSED_SOIL = (SK_EL_CURSED_SOIL*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_CURSED_SOIL);
	ReduceSPByUseSkill(in_Data.spCost);
	CPC* owner = GetOwner();
	if (owner == NULL)
		return SKILL_RETURN_FAIL;
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	int ownerValue = 0;
	owner->GetParameterValue(VAR_JOBLEVEL, ownerValue);
	SetEffective(EFST_CURSED_SOIL, cpSK_EL_CURSED_SOIL->GetEFSTLifeTM(in_Data.skLevel), 1, ownerValue,
		cpSK_EL_CURSED_SOIL->GetCostSPAmount(in_Data.skLevel), 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00588FE2
// FUNCTION: fn_08303
CActor::SKILL_RETURN CNpcElemental::EL_UPHEAVAL(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_EL_UPHEAVAL* cpSK_EL_UPHEAVAL = (SK_EL_UPHEAVAL*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_UPHEAVAL);
	ReduceSPByUseSkill(in_Data.spCost);
	CPC* owner = GetOwner();
	if (owner == NULL)
		return SKILL_RETURN_FAIL;
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	int ownerValue = 0;
	owner->GetParameterValue(VAR_JOBLEVEL, ownerValue);
	SetEffective(EFST_UPHEAVAL, cpSK_EL_UPHEAVAL->GetEFSTLifeTM(in_Data.skLevel), 1, ownerValue,
		cpSK_EL_UPHEAVAL->GetCostSPAmount(in_Data.skLevel), 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00589821
// FUNCTION: fn_08310
CActor::SKILL_RETURN CNpcElemental::EL_WIND_CURTAIN(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_EL_WIND_CURTAIN* cpSK_EL_WIND_CURTAIN = (SK_EL_WIND_CURTAIN*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_WIND_CURTAIN);
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	ReduceSPByUseSkill(in_Data.spCost);
	SetEffective(EFST_WIND_CURTAIN, cpSK_EL_WIND_CURTAIN->GetEFSTLifeTM(in_Data.skLevel), 1, 1,
		cpSK_EL_WIND_CURTAIN->GetCostSPAmount(in_Data.skLevel), 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00588504
// FUNCTION: fn_08296
CActor::SKILL_RETURN CNpcElemental::EL_SOLID_SKIN(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_EL_SOLID_SKIN* cpSK_EL_SOLID_SKIN = (SK_EL_SOLID_SKIN*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_SOLID_SKIN);
	Broadcast_ZC_NOTIFY_SKILL2(GetParentAID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	ReduceSPByUseSkill(in_Data.spCost);
	SetEffective(EFST_SOLID_SKIN, cpSK_EL_SOLID_SKIN->GetEFSTLifeTM(in_Data.skLevel), 1, 1,
		cpSK_EL_SOLID_SKIN->GetCostSPAmount(in_Data.skLevel), 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00588994
// FUNCTION: fn_08299
CActor::SKILL_RETURN CNpcElemental::EL_STONE_SHIELD(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_EL_STONE_SHIELD* cpSK_EL_STONE_SHIELD = (SK_EL_STONE_SHIELD*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_STONE_SHIELD);
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	ReduceSPByUseSkill(in_Data.spCost);
	SetEffective(EFST_STONE_SHIELD, cpSK_EL_STONE_SHIELD->GetEFSTLifeTM(in_Data.skLevel), 1, 1,
		cpSK_EL_STONE_SHIELD->GetCostSPAmount(in_Data.skLevel), 0);
	return SKILL_RETURN_SUCCESS;
}

// ---- remaining elemental buff skills ----

// OFFSET: 0x005871E9
// FUNCTION: fn_08283
CActor::SKILL_RETURN CNpcElemental::EL_FIRE_CLOAK(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_EL_FIRE_CLOAK* cpSK_EL_FIRE_CLOAK = (SK_EL_FIRE_CLOAK*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_FIRE_CLOAK);
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	ReduceSPByUseSkill(in_Data.spCost);
	SetEffective(EFST_FIRE_CLOAK, cpSK_EL_FIRE_CLOAK->GetEFSTLifeTM(in_Data.skLevel), in_Data.skLevel, 1,
		cpSK_EL_FIRE_CLOAK->GetCostSPAmount(in_Data.skLevel), 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x005893CC
// FUNCTION: fn_08307
CActor::SKILL_RETURN CNpcElemental::EL_WATER_SCREEN(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_EL_WATER_SCREEN* cpSK_EL_WATER_SCREEN = (SK_EL_WATER_SCREEN*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_WATER_SCREEN);
	Broadcast_ZC_NOTIFY_SKILL2(GetParentAID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	ReduceSPByUseSkill(in_Data.spCost);
	SetEffective(EFST_WATER_SCREEN, cpSK_EL_WATER_SCREEN->GetEFSTLifeTM(in_Data.skLevel), 1, 1,
		cpSK_EL_WATER_SCREEN->GetCostSPAmount(in_Data.skLevel), 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x005892FD
// FUNCTION: fn_08306
CActor::SKILL_RETURN CNpcElemental::EL_WATER_DROP(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_EL_WATER_DROP* cpSK_EL_WATER_DROP = (SK_EL_WATER_DROP*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_WATER_DROP);
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	ReduceSPByUseSkill(in_Data.spCost);
	SetEffective(EFST_WATER_DROP, cpSK_EL_WATER_DROP->GetEFSTLifeTM(in_Data.skLevel), 1, 1,
		cpSK_EL_WATER_DROP->GetCostSPAmount(in_Data.skLevel), 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x005872BA
// FUNCTION: fn_08284
CActor::SKILL_RETURN CNpcElemental::EL_FIRE_MANTLE(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_EL_FIRE_MANTLE* cpSkill = (SK_EL_FIRE_MANTLE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_FIRE_MANTLE);
	ReduceSPByUseSkill(in_Data.spCost);
	CPC* owner = GetOwner();
	if (!owner)
		return SKILL_RETURN_FAIL;
	CMapRes* mapRes = owner->m_mapRes;
	if (!mapRes)
		return SKILL_RETURN_FAIL;
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	int x = 0, y = 0;
	owner->GetParameterValue(VAR_CURXPOS, x);
	owner->GetParameterValue(VAR_CURYPOS, y);
	static const int s_tbl[16] = { -1, -1, 0, -1, 1, -1, 1, 0, 1, 1, 0, -1, -1, 1, -1, 0 };
	unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	for (unsigned int i = 0; i < 8; ++i)
		CCharacterMgr::GetObj()->CreateSkill2(group, x + s_tbl[i * 2], y + s_tbl[i * 2 + 1], mapRes, 0xed,
			(unsigned long)m_characterInfo.accountID, timeGetTime() + 0x3a98, (short)in_Data.skLevel, 0x20d3, 1, 0, 0, -1);
	UpdateEffectiveTime(0x218, 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x005890DC
// FUNCTION: fn_08304
CActor::SKILL_RETURN CNpcElemental::EL_WATER_BARRIER(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_EL_WATER_BARRIER* cpSK_EL_WATER_BARRIER = (SK_EL_WATER_BARRIER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_WATER_BARRIER);
	ReduceSPByUseSkill(in_Data.spCost);
	CPC* owner = GetOwner();
	if (!owner)
		return SKILL_RETURN_FAIL;
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	int x = 0, y = 0;
	owner->GetParameterValue(VAR_CURXPOS, x);
	owner->GetParameterValue(VAR_CURYPOS, y);
	CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), x, y, m_mapRes, 0xee,
		(unsigned long)m_characterInfo.accountID, timeGetTime() + cpSK_EL_WATER_BARRIER->GetLifeTM(in_Data.skLevel), (short)in_Data.skLevel, 0x20d6, 1, 0, 0, -1);
	UpdateEffectiveTime(0x218, 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00589BD5
// FUNCTION: fn_08313
CActor::SKILL_RETURN CNpcElemental::EL_ZEPHYR(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_EL_ZEPHYR* cpSK_EL_ZEPHYR = (SK_EL_ZEPHYR*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_ZEPHYR);
	ReduceSPByUseSkill(in_Data.spCost);
	CPC* owner = GetOwner();
	if (!owner)
		return SKILL_RETURN_FAIL;
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	int x = 0, y = 0;
	owner->GetParameterValue(VAR_CURXPOS, x);
	owner->GetParameterValue(VAR_CURYPOS, y);
	CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), x, y, m_mapRes, 0xef,
		(unsigned long)m_characterInfo.accountID, timeGetTime() + cpSK_EL_ZEPHYR->GetLifeTM(in_Data.skLevel), (short)in_Data.skLevel, 0x20d9, 1, 0, 0, -1);
	UpdateEffectiveTime(0x218, 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00587EDD
// FUNCTION: fn_08292
CActor::SKILL_RETURN CNpcElemental::EL_POWER_OF_GAIA(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_EL_POWER_OF_GAIA* cpSK_EL_POWER_OF_GAIA = (SK_EL_POWER_OF_GAIA*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_POWER_OF_GAIA);
	ReduceSPByUseSkill(in_Data.spCost);
	CPC* owner = GetOwner();
	if (!owner)
		return SKILL_RETURN_FAIL;
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	int x = 0, y = 0;
	owner->GetParameterValue(VAR_CURXPOS, x);
	owner->GetParameterValue(VAR_CURYPOS, y);
	CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), x, y, m_mapRes, 0xf0,
		(unsigned long)m_characterInfo.accountID, timeGetTime() + cpSK_EL_POWER_OF_GAIA->GetEFSTLifeTM(in_Data.skLevel), (short)in_Data.skLevel, 0x20dc, 1, 0, 0, -1);
	UpdateEffectiveTime(0x218, 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00589A58
// FUNCTION: fn_08312
CActor::SKILL_RETURN CNpcElemental::EL_WIND_STEP(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_EL_WIND_STEP* cpSK_EL_WIND_STEP = (SK_EL_WIND_STEP*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_WIND_STEP);
	ReduceSPByUseSkill(in_Data.spCost);
	CPC* owner = GetOwner();
	if (owner == NULL)
		return SKILL_RETURN_FAIL;
	CMapRes* mapRes = owner->m_mapRes;
	if (mapRes == NULL)
		return SKILL_RETURN_FAIL;
	Broadcast_ZC_NOTIFY_SKILL2(owner->GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	int x = 0, y = 0;
	owner->GetParameterValue(VAR_CURXPOS, x);
	owner->GetParameterValue(VAR_CURYPOS, y);
	int newX = x, newY = y;
	if (!mapRes->GetRandomPosByRange(newX, newY, 4, 4, owner->GetAccountID()))
		return SKILL_RETURN_FAIL;
	if (!mapRes->IsDirectPath2(x, y, newX, newY, 1))
		return SKILL_RETURN_FAIL;
	CCharacterMgr::GetObj()->SendMsg(this, owner, CM_MOVE_STOP, newX, newY, 1, MSGpar::CVar());
	SetEffective(EFST_WIND_STEP, cpSK_EL_WIND_STEP->GetEFSTLifeTM(in_Data.skLevel), 1, 1,
		cpSK_EL_WIND_STEP->GetCostSPAmount(in_Data.skLevel), 0);
	return SKILL_RETURN_SUCCESS;
}

// ---- third job skill dispatch ----
// The cut carries its own copy of this check, labelled CNpcElemental; the body is the same as CPC's and uses no member.
// OFFSET: 0x00528B3B
// FUNCTION: fn_06289
bool CNpcElemental::IsEnableThirdJobSkillOperate(int in_SKID, CCharacter* in_Target, CSkillTypeInfo* in_Info)
{
	if (!in_Target)
		return false;
	if (!in_Info)
	{
		in_Info = g_skillTypeInfoMgr.SearchSkillTypeInfo(in_SKID);
		if (!in_Info)
			return false;
	}
	if (in_Info->GetType() != SKILLTYPE_TOME && in_Info->GetPattern() == 2)
	{
		int isMagicImmune = 0;
		in_Target->GetParameterValue(VAR_ISMAGICIMMUNE, isMagicImmune);
		if (isMagicImmune != 0)
			return false;
	}
	int type = in_Target->GetType();
	if (type == NPC_PET_TYPE || type == NPC_EVT_TYPE)
		return false;
	if (type == PC_TYPE && in_Target->GetEffective(EFST_BASILICA, 0) != 0)
		return false;
	int job = 0;
	in_Target->GetParameterValue(VAR_JOB, job);
	if (job == JT_EMPELIUM)
		return false;
	int _class = 0;
	in_Target->GetParameterValue(VAR_CLASS, _class);
	if (_class == 4)
		return false;
	return true;
}

// OFFSET: 0x0058A37F
// FUNCTION: fn_08333
void CNpcElemental::OnThirdJobSkillOperateToCharacter(unsigned short in_SKID, int in_Par2,
	MSG_TYPE_SKILLDATA* in_pData, int in_Par4)
{
	CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo(in_SKID);
	if (!info)
	{
		SkillUseAck(in_SKID, 0, false, USESKILL_FAIL);
		return;
	}
	CCharacter* target = CCharacterMgr::GetObj()->FastFindCharacter(in_Par2);
	if (!IsEnableThirdJobSkillOperate(in_SKID, target, info))
	{
		SkillUseAck(in_SKID, 0, false, USESKILL_FAIL);
		return;
	}
	std::pair<bool, int> r = info->IsSpellConditionGratify2nd(this, target, in_pData->skLevel, in_pData->spCost);
	if (!r.first)
	{
		SkillUseAck((unsigned short)in_pData->SKID, 0, false, (unsigned char)r.second);
		return;
	}
	CActor::SKILL_RETURN result;
	switch (in_SKID)
	{
	case SKID_EL_CIRCLE_OF_FIRE: result = EL_CIRCLE_OF_FIRE(*in_pData); break;
	case SKID_EL_FIRE_CLOAK: result = EL_FIRE_CLOAK(*in_pData); break;
	case SKID_EL_FIRE_MANTLE: result = EL_FIRE_MANTLE(*in_pData); break;
	case SKID_EL_WATER_SCREEN: result = EL_WATER_SCREEN(*in_pData); break;
	case SKID_EL_WATER_DROP: result = EL_WATER_DROP(*in_pData); break;
	case SKID_EL_WATER_BARRIER: result = EL_WATER_BARRIER(*in_pData); break;
	case SKID_EL_WIND_STEP: result = EL_WIND_STEP(*in_pData); break;
	case SKID_EL_WIND_CURTAIN: result = EL_WIND_CURTAIN(*in_pData); break;
	case SKID_EL_ZEPHYR: result = EL_ZEPHYR(*in_pData); break;
	case SKID_EL_SOLID_SKIN: result = EL_SOLID_SKIN(*in_pData); break;
	case SKID_EL_STONE_SHIELD: result = EL_STONE_SHIELD(*in_pData); break;
	case SKID_EL_POWER_OF_GAIA: result = EL_POWER_OF_GAIA(*in_pData); break;
	case SKID_EL_PYROTECHNIC: result = EL_PYROTECHNIC(*in_pData); break;
	case SKID_EL_HEATER: result = EL_HEATER(*in_pData); break;
	case SKID_EL_TROPIC: result = EL_TROPIC(*in_pData); break;
	case SKID_EL_AQUAPLAY: result = EL_AQUAPLAY(*in_pData); break;
	case SKID_EL_COOLER: result = EL_COOLER(*in_pData); break;
	case SKID_EL_CHILLY_AIR: result = EL_CHILLY_AIR(*in_pData); break;
	case SKID_EL_GUST: result = EL_GUST(*in_pData); break;
	case SKID_EL_BLAST: result = EL_BLAST(*in_pData); break;
	case SKID_EL_WILD_STORM: result = EL_WILD_STORM(*in_pData); break;
	case SKID_EL_PETROLOGY: result = EL_PETROLOGY(*in_pData); break;
	case SKID_EL_CURSED_SOIL: result = EL_CURSED_SOIL(*in_pData); break;
	case SKID_EL_UPHEAVAL: result = EL_UPHEAVAL(*in_pData); break;
	default: result = Actor_ThirdJobSkillOperateToCharacter(in_SKID, target, in_pData); break;
	}
	if (result == SKILL_RETURN_SUCCESS)
	{
		NotifyUseSkill(in_SKID, in_Par2, GetAccountID(), in_pData->skLevel, true);
		BeginSkillPostDelay(in_SKID, in_pData->skLevel);
	}
}

// ---- third job attack skills ----

// OFFSET: 0x00586E52
// FUNCTION: fn_08281
CActor::SKILL_RETURN CNpcElemental::EL_FIRE_ARROW(CCharacter* in_Target, const MSG_TYPE_SKILLDATA& in_Data)
{
	static CSkillTypeInfo2* cpSkill = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_FIRE_ARROW);
	Broadcast_ZC_NOTIFY_SKILL2(in_Target->GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	ReduceSPByUseSkill(in_Data.spCost);
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_EL_FIRE_ARROW;
	msg.srcAID = GetAccountID();
	msg.targetAID = in_Target->GetAccountID();
	msg.m_HitCount = 1;
	msg.m_SKLevel = (short)in_Data.skLevel;
	msg.skLevel = (short)in_Data.skLevel;
	msg.actionType = ACTION_SPLASH;
	msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
	int percent = cpSkill->GetATKPercent(in_Data.skLevel);
	SkillAttack(&msg, percent, 0x64, false);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00587CD2
// FUNCTION: fn_08290
CActor::SKILL_RETURN CNpcElemental::EL_ICE_NEEDLE(CCharacter* in_Target, const MSG_TYPE_SKILLDATA& in_Data)
{
	static CSkillTypeInfo2* cpSkill = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_ICE_NEEDLE);
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);  // base: the elemental's own AID
	ReduceSPByUseSkill(in_Data.spCost);
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_EL_ICE_NEEDLE;
	msg.srcAID = GetAccountID();
	msg.targetAID = in_Target->GetAccountID();
	msg.m_HitCount = 1;
	msg.m_SKLevel = (short)in_Data.skLevel;
	msg.skLevel = (short)in_Data.skLevel;
	msg.actionType = ACTION_SPLASH;
	msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
	int percent = cpSkill->GetATKPercent(in_Data.skLevel);
	SkillAttack(&msg, percent, 0x64, false);
	return SKILL_RETURN_SUCCESS;
}

namespace SkillStuff {
struct Operation_BT { virtual void operator()(CActor*) const = 0; };
const std::vector<CActor*> GetNeighborActorList(CMapRes* in_cpMapRes, int in_xPos, int in_yPos, int in_Range);
// name ours: the base walks the list that GetNeighborActorList returns in an inlined helper
inline void ForEachActor(const std::vector<CActor*>& in_List, const Operation_BT& in_Op)
{
	for (std::vector<CActor*>::const_iterator it = in_List.begin(); it != in_List.end(); ++it)
		in_Op(*it);
}
}

namespace {
class square_area_atk_operation : public SkillStuff::Operation_BT {
public:
	virtual void operator()(CActor* a) const
	{
		if (a->IsTarget((CCharacter*)m_self, 0) && a != m_self)
			m_list.push_back(a);
	}
	explicit square_area_atk_operation(CActor* self) : m_self(self) {}
	void final(SKILLATTACK_MSG& msg, int percent) const
	{
		for (std::vector<CActor*>::const_iterator it = m_list.begin(); it != m_list.end(); ++it) {
			msg.targetAID = (*it)->GetAccountID();
			m_self->SkillAttack(&msg, percent, 0x64, false);
		}
	}
	CActor* m_self;
	mutable std::vector<CActor*> m_list;
};
}

// OFFSET: 0x00586F69
// FUNCTION: fn_08282
CActor::SKILL_RETURN CNpcElemental::EL_FIRE_BOMB(CCharacter* in_Target, const MSG_TYPE_SKILLDATA& in_Data)
{
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);  // base: the elemental's own AID
	ReduceSPByUseSkill(in_Data.spCost);
	if (GetServerRandom(0, 0x4e20) % 100 < 50) {
		static CSkillTypeInfo2* cpSkill = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_FIRE_BOMB);
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_EL_FIRE_BOMB;
		msg.srcAID = GetAccountID();
		msg.targetAID = in_Target->GetAccountID();
		msg.m_HitCount = 1;
		msg.m_SKLevel = (short)in_Data.skLevel;
		msg.skLevel = (short)in_Data.skLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
		int percent = cpSkill->GetATKPercent(in_Data.skLevel);
		SkillAttack(&msg, percent, 0x64, false);
	} else {
		static CSkillTypeInfo2* cpSkill = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_FIRE_BOMB_ATK);
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_EL_FIRE_BOMB_ATK;
		msg.srcAID = GetAccountID();
		msg.targetAID = in_Target->GetAccountID();
		msg.m_HitCount = 1;
		msg.m_SKLevel = (short)in_Data.skLevel;
		msg.skLevel = (short)in_Data.skLevel;
		msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
		msg.actionType = ACTION_SPLASH;
		int x = 0, y = 0;
		in_Target->GetParameterValue(VAR_CURXPOS, x);
		in_Target->GetParameterValue(VAR_CURYPOS, y);
		square_area_atk_operation op(this);
		SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(m_mapRes, x, y, 1), op);
		op.final(msg, cpSkill->GetATKPercent(in_Data.skLevel));
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x005875D9
// FUNCTION: fn_08286
CActor::SKILL_RETURN CNpcElemental::EL_FIRE_WAVE(CCharacter* in_Target, const MSG_TYPE_SKILLDATA& in_Data)
{
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);  // base: the elemental's own AID
	ReduceSPByUseSkill(in_Data.spCost);
	if (GetServerRandom(0, 0x4e20) % 100 < 50) {
		static CSkillTypeInfo2* cpSkill = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_FIRE_WAVE);
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_EL_FIRE_WAVE;
		msg.srcAID = GetAccountID();
		msg.targetAID = in_Target->GetAccountID();
		msg.m_HitCount = 1;
		msg.m_SKLevel = (short)in_Data.skLevel;
		msg.skLevel = (short)in_Data.skLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
		int percent = cpSkill->GetATKPercent(in_Data.skLevel);
		SkillAttack(&msg, percent, 0x64, false);
	} else {
		static CSkillTypeInfo2* cpSkill = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_FIRE_WAVE_ATK);
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_EL_FIRE_WAVE_ATK;
		msg.srcAID = GetAccountID();
		msg.targetAID = in_Target->GetAccountID();
		msg.m_HitCount = 1;
		msg.m_SKLevel = (short)in_Data.skLevel;
		msg.skLevel = (short)in_Data.skLevel;
		msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
		msg.actionType = ACTION_SPLASH;
		int x = 0, y = 0;
		in_Target->GetParameterValue(VAR_CURXPOS, x);
		in_Target->GetParameterValue(VAR_CURYPOS, y);
		square_area_atk_operation op(this);
		SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(m_mapRes, x, y, 2), op);
		op.final(msg, cpSkill->GetATKPercent(in_Data.skLevel));
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00589499
// FUNCTION: fn_08308
CActor::SKILL_RETURN CNpcElemental::EL_WATER_SCREW(CCharacter* in_Target, const MSG_TYPE_SKILLDATA& in_Data)
{
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);  // base: the elemental's own AID
	ReduceSPByUseSkill(in_Data.spCost);
	if (GetServerRandom(0, 0x4e20) % 100 < 50) {
		static CSkillTypeInfo2* cpSkill = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_WATER_SCREW);
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_EL_WATER_SCREW;
		msg.srcAID = GetAccountID();
		msg.targetAID = in_Target->GetAccountID();
		msg.m_HitCount = 2;
		msg.m_SKLevel = (short)in_Data.skLevel;
		msg.skLevel = (short)in_Data.skLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_Flag = 1;
		msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
		int percent = cpSkill->GetATKPercent(in_Data.skLevel);
		SkillAttack(&msg, percent, 0x64, false);
	} else {
		static CSkillTypeInfo2* cpSkill = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_WATER_SCREW_ATK);
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_EL_WATER_SCREW_ATK;
		msg.srcAID = GetAccountID();
		msg.targetAID = in_Target->GetAccountID();
		msg.m_HitCount = 4;
		msg.m_SKLevel = (short)in_Data.skLevel;
		msg.skLevel = (short)in_Data.skLevel;
		msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
		msg.actionType = ACTION_SPLASH;
		msg.m_Flag = 1;
		int x = 0, y = 0;
		in_Target->GetParameterValue(VAR_CURXPOS, x);
		in_Target->GetParameterValue(VAR_CURYPOS, y);
		square_area_atk_operation op(this);
		SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(m_mapRes, x, y, 1), op);
		op.final(msg, cpSkill->GetATKPercent(in_Data.skLevel));
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00588A63
// FUNCTION: fn_08300
CActor::SKILL_RETURN CNpcElemental::EL_TIDAL_WEAPON(CCharacter* in_Target, const MSG_TYPE_SKILLDATA& in_Data)
{
		static CSkillTypeInfo2* cpSkill = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_TIDAL_WEAPON);
	ReduceSPByUseSkill(in_Data.spCost);
	if (GetServerRandom(0, 0x4e20) % 100 < 50) {
		CPC* owner = GetOwner();
		if (owner == NULL)
			return SKILL_RETURN_FAIL;
		Broadcast_ZC_NOTIFY_SKILL2((int)m_myParentAID, (unsigned short)in_Data.SKID, in_Data.skLevel);
		int a = 0, b = 0;
		owner->GetParameterValue(VAR_CLEVEL, a);
		owner->GetParameterValue(VAR_JOBLEVEL, b);
		SetEffective(EFST_TIDAL_WEAPON, 0x2710, 1, a / 3 + b, 0, 0);
	} else {
		Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_EL_TIDAL_WEAPON;
		msg.srcAID = GetAccountID();
		msg.targetAID = in_Target->GetAccountID();
		msg.m_HitCount = 1;
		msg.m_SKLevel = (short)in_Data.skLevel;
		msg.skLevel = (short)in_Data.skLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
		int percent = cpSkill->GetATKPercent(in_Data.skLevel);
		SkillAttack(&msg, percent, 0x64, false);
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x005898F0
// FUNCTION: fn_08311
CActor::SKILL_RETURN CNpcElemental::EL_WIND_SLASH(CCharacter* in_Target, const MSG_TYPE_SKILLDATA& in_Data)
{
	static CSkillTypeInfo2* cpSkill = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_WIND_SLASH);
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);  // base: the elemental's own AID
	ReduceSPByUseSkill(in_Data.spCost);
	CPC* owner = GetOwner();
	if (owner == NULL)
		return SKILL_RETURN_FAIL;
	int v = 0;
	owner->GetParameterValue(VAR_JOBLEVEL, v);
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_EL_WIND_SLASH;
	msg.srcAID = GetAccountID();
	msg.targetAID = in_Target->GetAccountID();
	msg.actionType = ACTION_SPLASH;
	msg.m_HitCount = 1;
	msg.m_SKLevel = (short)in_Data.skLevel;
	msg.skLevel = (short)in_Data.skLevel;
	msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
	int percent = cpSkill->GetATKPercent(in_Data.skLevel);
	SkillAttack(&msg, percent, 0x64, false);
	int dur = (v / 5) * 1000;
	if (dur < 100)
		dur = 100;
	SetHandicapState(HEALTH_BLOODING, in_Target, 0xfa, 0, dur, 0, 1);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00587A4D
// FUNCTION: fn_08289
CActor::SKILL_RETURN CNpcElemental::EL_HURRICANE(CCharacter* in_Target, const MSG_TYPE_SKILLDATA& in_Data)
{
	Broadcast_ZC_NOTIFY_SKILL2(in_Target->GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	ReduceSPByUseSkill(in_Data.spCost);
	if (GetServerRandom(0, 0x4e20) % 100 < 50) {
		static CSkillTypeInfo2* cpSK_EL_HURRICANE = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_HURRICANE);
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_EL_HURRICANE;
		msg.srcAID = GetAccountID();
		msg.targetAID = in_Target->GetAccountID();
		msg.m_HitCount = 1;
		msg.m_SKLevel = (short)in_Data.skLevel;
		msg.skLevel = (short)in_Data.skLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
		int percent = cpSK_EL_HURRICANE->GetATKPercent(in_Data.skLevel);
		SkillAttack(&msg, percent, 0x64, false);
	} else {
		static CSkillTypeInfo2* cpSK_EL_HURRICANE_ATK = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_HURRICANE_ATK);
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_EL_HURRICANE_ATK;
		msg.srcAID = GetAccountID();
		msg.targetAID = in_Target->GetAccountID();
		msg.m_HitCount = 1;
		msg.m_SKLevel = (short)in_Data.skLevel;
		msg.skLevel = (short)in_Data.skLevel;
		msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
		msg.actionType = ACTION_SPLASH;
		int x = 0, y = 0;
		in_Target->GetParameterValue(VAR_CURXPOS, x);
		in_Target->GetParameterValue(VAR_CURYPOS, y);
		square_area_atk_operation op(this);
		SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(m_mapRes, x, y, 1), op);
		op.final(msg, cpSK_EL_HURRICANE_ATK->GetATKPercent(in_Data.skLevel));
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00588D0C
// FUNCTION: fn_08302
CActor::SKILL_RETURN CNpcElemental::EL_TYPOON_MIS(CCharacter* in_Target, const MSG_TYPE_SKILLDATA& in_Data)
{
	ReduceSPByUseSkill(in_Data.spCost);
	CPC* owner = GetOwner();
	if (owner == NULL)
		return SKILL_RETURN_FAIL;
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	PosInfo myPos;
	PosInfo targetPos;
	if (GetServerRandom(0, 0x4e20) % 100 < 50) {
		static CSkillTypeInfo2* cpSK_EL_TYPOON_MIS = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_TYPOON_MIS);
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_EL_TYPOON_MIS;
		msg.srcAID = GetAccountID();
		msg.targetAID = in_Target->GetAccountID();
		msg.m_HitCount = 2;
		msg.m_SKLevel = (short)in_Data.skLevel;
		msg.skLevel = (short)in_Data.skLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_Flag = 1;
		msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
		int percent = cpSK_EL_TYPOON_MIS->GetATKPercent(in_Data.skLevel);
		SkillAttack(&msg, percent, 0x64, false);
		myPos.x = m_pathInfo.m_moveInfo.xPos;
		myPos.y = m_pathInfo.m_moveInfo.yPos;
		in_Target->GetParameterValue(VAR_CURXPOS, targetPos.x);
		in_Target->GetParameterValue(VAR_CURYPOS, targetPos.y);
		PosInfo pushed;
		GetPushedPosition(myPos, targetPos, 3, pushed);
		CCharacterMgr::GetObj()->SendMsg(this, in_Target, CM_KNOCKBACK, pushed.x, pushed.y, 1, MSGpar::CVar());
	} else {
		static CSkillTypeInfo2* cpSK_EL_TYPOON_MIS_ATK = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_TYPOON_MIS_ATK);
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_EL_TYPOON_MIS_ATK;
		msg.srcAID = GetAccountID();
		msg.targetAID = in_Target->GetAccountID();
		msg.m_HitCount = 3;
		msg.m_SKLevel = (short)in_Data.skLevel;
		msg.skLevel = (short)in_Data.skLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_Flag = 1;
		msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
		int percent = cpSK_EL_TYPOON_MIS_ATK->GetATKPercent(in_Data.skLevel);
		SkillAttack(&msg, percent, 0x64, false);
		int a = 0;
		owner->GetParameterValue(VAR_CLEVEL, a);
		int dur = (a / 10) * 1000;
		if (dur < 100)
			dur = 100;
		SetHandicapState(HEALTH_SILENCE, in_Target, 0x3e8, 0, dur, 0, 1);
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x005885D1
// FUNCTION: fn_08297
CActor::SKILL_RETURN CNpcElemental::EL_STONE_HAMMER(CCharacter* in_Target, const MSG_TYPE_SKILLDATA& in_Data)
{
	static CSkillTypeInfo2* cpSkill = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_STONE_HAMMER);
	ReduceSPByUseSkill(in_Data.spCost);
	CPC* owner = GetOwner();
	if (owner == NULL)
		return SKILL_RETURN_FAIL;
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	int v = 0;
	owner->GetParameterValue(VAR_JOBLEVEL, v);
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_EL_STONE_HAMMER;
	msg.srcAID = GetAccountID();
	msg.targetAID = in_Target->GetAccountID();
	msg.m_HitCount = 1;
	msg.m_SKLevel = (short)in_Data.skLevel;
	msg.skLevel = (short)in_Data.skLevel;
	msg.actionType = ACTION_SPLASH;
	msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
	int percent = cpSkill->GetATKPercent(in_Data.skLevel);
	SkillAttack(&msg, percent, 0x64, false);
	SetHandicapState(BODY_STUN, in_Target, 0xfa, 0, 0xbb8, 0, 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x0058822C
// FUNCTION: fn_08295
CActor::SKILL_RETURN CNpcElemental::EL_ROCK_CRUSHER(CCharacter* in_Target, const MSG_TYPE_SKILLDATA& in_Data)
{
	ReduceSPByUseSkill(in_Data.spCost);
	CPC* owner = GetOwner();
	if (owner == NULL)
		return SKILL_RETURN_FAIL;
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	if (GetServerRandom(0, 0x4e20) % 100 < 50) {
		static CSkillTypeInfo2* cpSK_EL_ROCK_CRUSHER = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_ROCK_CRUSHER);
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_EL_ROCK_CRUSHER;
		msg.srcAID = GetAccountID();
		msg.targetAID = in_Target->GetAccountID();
		msg.m_HitCount = 1;
		msg.m_SKLevel = (short)in_Data.skLevel;
		msg.skLevel = (short)in_Data.skLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
		int percent = cpSK_EL_ROCK_CRUSHER->GetATKPercent(in_Data.skLevel);
		SkillAttack(&msg, percent, 0x64, false);
		int a = 0;
		owner->GetParameterValue(VAR_CLEVEL, a);
		in_Target->SetEffective(EFST_ROCK_CRUSHER, (a / 10) * 1000, 1, 0, 0, 0);  // base: both effects are on the target
	} else {
		static CSkillTypeInfo2* cpSK_EL_ROCK_CRUSHER_ATK = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_ROCK_CRUSHER_ATK);
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_EL_ROCK_CRUSHER_ATK;
		msg.srcAID = GetAccountID();
		msg.targetAID = in_Target->GetAccountID();
		msg.m_SKLevel = (short)in_Data.skLevel;
		msg.skLevel = (short)in_Data.skLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_HitCount = 1;
		msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
		int percent = cpSK_EL_ROCK_CRUSHER_ATK->GetATKPercent(in_Data.skLevel);
		SkillAttack(&msg, percent, 0x64, false);
		int jobLevel = 0;
		int level = 0;
		owner->GetParameterValue(VAR_CLEVEL, level);
		owner->GetParameterValue(VAR_JOBLEVEL, jobLevel);
		int vit = 0;
		in_Target->GetParameterValue(VAR_CLEVEL, level);
		in_Target->GetParameterValue(VAR_VIT, vit);
		int chance = vit + jobLevel + level;
		if (chance > 0 && GetServerRandom(0, 0x4e20) % 100 < chance)
			in_Target->SetEffective(EFST_ROCK_CRUSHER_ATK, (level / 10) * 1000, 1, 0, 0, 0);
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00588725
// FUNCTION: fn_08298
CActor::SKILL_RETURN CNpcElemental::EL_STONE_RAIN(CCharacter* in_Target, const MSG_TYPE_SKILLDATA& in_Data)
{
		static CSkillTypeInfo2* cpSK_EL_STONE_RAIN = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_EL_STONE_RAIN);
	ReduceSPByUseSkill(in_Data.spCost);
	CPC* owner = GetOwner();
	if (owner == NULL)
		return SKILL_RETURN_FAIL;
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	if (GetServerRandom(0, 0x4e20) % 100 < 50) {
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_EL_STONE_RAIN;
		msg.srcAID = GetAccountID();
		msg.targetAID = in_Target->GetAccountID();
		msg.actionType = ACTION_SPLASH;
		msg.m_HitCount = 5;
		msg.m_SKLevel = (short)in_Data.skLevel;
		msg.skLevel = (short)in_Data.skLevel;
		msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
		msg.m_Flag = 1;
		int x = 0, y = 0;
		in_Target->GetParameterValue(VAR_CURXPOS, x);
		in_Target->GetParameterValue(VAR_CURYPOS, y);
		square_area_atk_operation op(this);
		SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(m_mapRes, x, y, 3), op);
		op.final(msg, 0x5dc);
	} else {
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_EL_STONE_RAIN;
		msg.srcAID = GetAccountID();
		msg.targetAID = in_Target->GetAccountID();
		msg.m_HitCount = 1;
		msg.m_SKLevel = (short)in_Data.skLevel;
		msg.skLevel = (short)in_Data.skLevel;
		msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
		msg.actionType = ACTION_SPLASH;
		SkillAttack(&msg, 0x384, 0x64, false);
		int v = 0;
		owner->GetParameterValue(VAR_JOBLEVEL, v);
		int dur = (v / 10) * 1000;
		if (dur < 100)
			dur = 100;
		SetHandicapState(BODY_STUN, in_Target, 0x1f4, 0, dur, 1, 1);
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x0058A23F
// FUNCTION: fn_08332
void CNpcElemental::OnThirdJobSkillAttackToCharacter(unsigned short in_SKID, int in_Par2, MSG_TYPE_SKILLDATA* in_pData,
	int in_Par4)
{
	CCharacter* target = CCharacterMgr::GetObj()->FastFindCharacter(in_Par2);
	if (target == NULL)
		return;
	if (g_skillTypeInfoMgr.SearchSkillTypeInfo(in_SKID) == NULL)
		return;
	switch (in_SKID)
	{
	case SKID_EL_FIRE_ARROW: EL_FIRE_ARROW(target, *in_pData); break;
	case SKID_EL_FIRE_BOMB: EL_FIRE_BOMB(target, *in_pData); break;
	case SKID_EL_FIRE_WAVE: EL_FIRE_WAVE(target, *in_pData); break;
	case SKID_EL_ICE_NEEDLE: EL_ICE_NEEDLE(target, *in_pData); break;
	case SKID_EL_WATER_SCREW: EL_WATER_SCREW(target, *in_pData); break;
	case SKID_EL_TIDAL_WEAPON: EL_TIDAL_WEAPON(target, *in_pData); break;
	case SKID_EL_WIND_SLASH: EL_WIND_SLASH(target, *in_pData); break;
	case SKID_EL_HURRICANE: EL_HURRICANE(target, *in_pData); break;
	case SKID_EL_TYPOON_MIS: EL_TYPOON_MIS(target, *in_pData); break;
	case SKID_EL_STONE_HAMMER: EL_STONE_HAMMER(target, *in_pData); break;
	case SKID_EL_ROCK_CRUSHER: EL_ROCK_CRUSHER(target, *in_pData); break;
	case SKID_EL_STONE_RAIN: EL_STONE_RAIN(target, *in_pData); break;
	default: break;
	}
}

// ---- magic attack power and parameter notify ----
// OFFSET: 0x00589ED2
// FUNCTION: fn_08318
int CNpcElemental::GetMagicAttPower()
{
	return m_unk874 + m_fvarshistory_ItemMATK_Amount.m_Value;
}

// OFFSET: 0x0058A04F
// FUNCTION: fn_08328
void CNpcElemental::NotifyParameter(unsigned short in_VarID, PARAMVALUE in_Count)
{
	CPC* owner = GetOwner();
	if (owner == NULL)
		return;
	struct { unsigned short header; unsigned short id; int count; } packet = { 0 };
	packet.header = 0x81e;
	packet.id = in_VarID;
	packet.count = in_Count;
	CCharacterMgr::GetObj()->SendMsg(NULL, owner, CM_SEND_PACKET, 8, (int)&packet.header, 0, MSGpar::CVar());
	switch (in_VarID)
	{
	case VAR_HP:
	case VAR_MAXHP:
	case 202:
		m_npcUpdater.NotifyHPBar();
		break;
	}
}

// OFFSET: 0x0058A915
// FUNCTION: fn_08339
void CNpcElemental::OnThirdJobSkillAttackToCharacter(unsigned short in_SKID, int in_Par2, MSG_TYPE_SKILLDATA* in_pData,
	MSGpar::CVar in_Var)
{
	OnThirdJobSkillAttackToCharacter(in_SKID, in_Par2, in_pData, static_cast<int>(in_Var));
}

// OFFSET: 0x0058A91E
// FUNCTION: fn_08340
void CNpcElemental::OnThirdJobSkillOperateToCharacter(unsigned short in_SKID, int in_Par2, MSG_TYPE_SKILLDATA* in_pData,
	MSGpar::CVar in_Var)
{
	OnThirdJobSkillOperateToCharacter(in_SKID, in_Par2, in_pData, static_cast<int>(in_Var));
}
