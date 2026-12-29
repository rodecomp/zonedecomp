// PC3rd1_Ranger.obj: the Ranger's trap skills, Cluster Bomb, Wug Strike, Detonator and Camouflage, with the traps' touch
// handlers and their operation functors (base build PDB). The skill pointers are function-local statics, as the base
// build has them.
#include "AegisChanges.h"
#include "GameNames.h"
#include "PC.h"
#include "ActorFormula_CommonSupport.h"
#include "ATTACK_INFO.h"
#include "NPC.h"
#include "CharacterMgr.h"
#include "MapRes.h"
#include "SectionMgr.h"
#include "MSGpar.h"
#include "PosInfo.h"
#include "ITP.h"
#include "EFFECTIVE_INFO.h"
#include "SkillID.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfo2.h"
#include "SkillTypeInfoMgr.h"
#include "SKILLATTACK_MSG.h"
#include "MSG_TYPE.h"
#include "ZoneEnums.h"
#include "ZoneProcessStuff.h"
#include "ZoneSkillGroupUniqueIDGenerator.h"
#include "CInstantVar.h"
#include "PC3rd2_WandererMinstrel.h"  // PAR_SEGREATE_INT_HIGH
#include "Skill.h"
#include "PCSkill.h"
#include "PCBattle.h"
#include "Skills/SK_RA_ELECTRICSHOCKER.h"

#include "Skills/SK_RA_MAGENTATRAP.h"
#include "Skills/SK_RA_COBALTTRAP.h"
#include "Skills/SK_RA_MAIZETRAP.h"
#include "Skills/SK_RA_VERDURETRAP.h"
#include "Skills/SK_RA_FIRINGTRAP.h"
#include "Skills/SK_RA_ICEBOUNDTRAP.h"
#include "Skills/SK_RA_CLUSTERBOMB.h"
#include "Skills/SK_RA_WUGSTRIKE.h"
#include "Skills/SK_RA_CAMOUFLAGE.h"
#include "Skills/SK_RA_DETONATOR.h"
#include "PartyBookingPacket.h"
#include <windows.h>
#include <mmsystem.h>
#include <list>
#include <vector>

#define CLEVEL m_characterInfo.clevel

namespace SkillStuff
{
const std::vector<CActor*> GetNeighborActorList(CMapRes* in_cpMapRes, int in_xPos, int in_yPos, int in_Range);
}

namespace SkillStuff
{
// the functor the skills hand to an area; the 2013 RTTI names it as the base of every *operation
class Operation_BT
{
public:
	virtual void operator()(CActor* in_cpActor) const = 0;
};
// name ours: Gravity's code walks the list that GetNeighborActorList returns in an inlined helper
inline void ForEachActor(const std::vector<CActor*>& in_List, const Operation_BT& in_Operation)
{
	for (std::vector<CActor*>::const_iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
		in_Operation(*iter);
}
}

namespace
{
#pragma pack(push, 1)
struct PACKET_ZC_NOTIFY_SKILL
{
	short PacketType;
	unsigned short SKID;
	unsigned long AID;
	unsigned long targetID;
	unsigned long startTime;
	int attackMT;
	int attackedMT;
	int damage;
	short level;
	short count;
	char action;
};
#pragma pack(pop)

// RA_ELECTRICSHOCKER: the shock slows what it touches (the reduction grows with the target's Dex and Int)
struct RA_ELECTRICSHOCKERoperation : public SkillStuff::Operation_BT
{
	// OFFSET: 0x004BD352
	// FUNCTION: fn_04622
	virtual void operator()(CActor* in_cpActor) const
	{
		if ((CActor*)m_cpCaster == in_cpActor || !in_cpActor->IsTarget(m_cpCaster, 6))
			return;
		int dex = 0;
		int intel = 0;
		in_cpActor->GetParameterValue(VAR_VIT, dex);
		in_cpActor->GetParameterValue(VAR_AGI, intel);
		int reduce = (dex + intel) * 7000 / 100;
		int time = m_BaseTime - reduce;
		if (time < 0)
			time = 0;
		in_cpActor->SetEffective(EFST_ELECTRICSHOCKER, time, m_SKLevel, 0, 0, 0);
		// base patches the target AID into the operation's own packet copy and sends it with no sender
		m_Msg.targetID = in_cpActor->GetAccountID();
		CCharacterMgr::GetObj()->SendMsg(NULL, in_cpActor, CM_SEND_DAMAGEPACKET, 0x21, (int)&m_Msg, 0, MSGpar::CVar());
	}
	__forceinline RA_ELECTRICSHOCKERoperation(CCharacter* in_cpCaster, int in_BaseTime, int in_SKLevel, const PACKET_ZC_NOTIFY_SKILL& in_Msg)
		: m_cpCaster(in_cpCaster), m_BaseTime(in_BaseTime), m_SKLevel(in_SKLevel), m_Msg(in_Msg)
	{
	}

	CCharacter* m_cpCaster;
	int m_BaseTime;
	int m_SKLevel;
	mutable PACKET_ZC_NOTIFY_SKILL m_Msg;
};

// the colour traps (Magenta, Cobalt, Maize, Verdure) change a monster's element; the base build has one functor
// per trap with the element baked into operator()
#define RA_TRAP_OPERATION(NAME, PROPERTY)                                                                                 \
	struct NAME##operation : public SkillStuff::Operation_BT                                                                        \
	{                                                                                                                      \
		__forceinline explicit NAME##operation(CCharacter* in_cpCaster) : m_cpCaster(in_cpCaster) {}                       \
                                                                                                                           \
		virtual void operator()(CActor* in_cpActor) const                                                                  \
		{                                                                                                                  \
			if (in_cpActor->GetType() != NPC_MOB_TYPE)                                                                                \
				return;                                                                                                    \
			int v = 0;                                                                                                     \
			in_cpActor->GetParameterValue(VAR_CLASS, v);                                                                        \
			if (v != 1 && in_cpActor->IsTarget(m_cpCaster, 0))                                                             \
				in_cpActor->UpdateParameterValue(VAR_CURRENTSTATE, PROPERTY);                                                          \
		}                                                                                                                  \
                                                                                                                           \
		CCharacter* m_cpCaster;                                                                                            \
	};

// OFFSET: 0x004BD3F0
// FUNCTION: fn_04623
RA_TRAP_OPERATION(RA_MAGENTATRAP, 3)
// OFFSET: 0x004BD302
// FUNCTION: fn_04621
RA_TRAP_OPERATION(RA_COBALTTRAP, 1)
// OFFSET: 0x004BD440
// FUNCTION: fn_04624
RA_TRAP_OPERATION(RA_MAIZETRAP, 2)
// OFFSET: 0x004BD490
// FUNCTION: fn_04625
RA_TRAP_OPERATION(RA_VERDURETRAP, 4)

struct RA_CLUSTERBOMBoperation : public SkillStuff::Operation_BT
{
	// OFFSET: 0x004BD2D5
	// FUNCTION: fn_04620
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor != (CActor*)m_cpCaster && in_cpActor->IsTarget(m_cpCaster, 6))
			const_cast<std::vector<CActor*>&>(m_Targets).push_back(in_cpActor);
	}
	__forceinline explicit RA_CLUSTERBOMBoperation(CPC* in_cpCaster) : m_cpCaster(in_cpCaster) {}
	// OFFSET: 0x004BED90
	// FUNCTION: fn_04645
	void final(int in_SKLevel, int in_xPos, int in_yPos, int in_Percent, int in_BaseDamage) const
	{
		SKILLATTACK_MSG info;
		info.SKID = SKID_RA_CLUSTERBOMB;
		info.m_SKLevel = (unsigned short)in_SKLevel;
		info.skLevel = (unsigned short)in_SKLevel;
		info.m_Cell1 = (short)in_xPos;
		info.m_Cell2 = (short)in_yPos;
		info.m_HitCount = 1;
		info.msgtype = 1;
		info.actionType = ACTION_SPLASH;
		for (std::vector<CActor*>::const_iterator it = m_Targets.begin(); it != m_Targets.end(); ++it)
		{
			CActor* target = *it;
			if (!target)
				continue;
			info.targetAID = target->GetAccountID();
			// a separate ATTACK_INFO, not the message
			ATTACK_INFO attack;
			attack.target = (CCharacter*)target;
			attack.position = 2;
			attack.skillProperty = 0;
			attack.plusATTPowerPercent = in_Percent;
			info.par1 = m_cpCaster->GetAttackFinalDamage(&attack) + in_BaseDamage;
			info.par1 = (__int64)(CActorFormula_CommonSupport(m_cpCaster).GetFinalDamageATKPercent_AfterApplyTargetMDEF(target, 0x8bf) * info.par1 / 100.0);  // the target's own percent, not the caster's
			static_cast<CActor*>(m_cpCaster)->SkillAttack(&info, in_Percent, 0x64, true);
		}
	}

	CPC* m_cpCaster;
	std::vector<CActor*> m_Targets;
};
}  // namespace

#define RA_TRAP_SKILL(NAME, SKID_V, OBJTYPE, ITEM, COUNTER)                                                               \
	CActor::SKILL_RETURN CPC::NAME(const MSG_TYPE_SKILLDATA& in_Data)                                                   \
	{                                                                                                                   \
		static CSkillTypeInfo* cp = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_V);                                     \
		int lifeTM = 15000;                                                                                             \
		int percent = m_mapRes->GetPropertyTrapDurationPercent(in_Data.SKID);                                           \
		if (percent != 100)                                                                                             \
			lifeTM = percent * 15000 / 100;                                                                             \
		CSkill* skill = CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(),      \
			in_Data.xPos, in_Data.yPos, m_mapRes, OBJTYPE,                                                              \
			this->GetAccountID(), timeGetTime() + lifeTM, (short)in_Data.skLevel, (unsigned short)in_Data.SKID,         \
			1, 0, 0, -1);                                                                                               \
		if (skill != NULL)                                                                                              \
		{                                                                                                               \
			this->ReduceSPByUseSkill(in_Data.spCost);                                                                   \
			this->ConsumeItemForSkill(ITEM, 1);                                                                         \
			this->ConsumeItemForSkill(0x1f04, 1);                                                                       \
			skill->SetInstantVar(CInstantVar::USED_TRAP_ITEMID, 0x1f04);                                                \
			this->SetInstantVar(CInstantVar::COUNTER, this->GetInstantVar(CInstantVar::COUNTER) + 1);                   \
			this->NotifyGroundSkillUsing((unsigned short)in_Data.SKID, (short)in_Data.skLevel, (short)in_Data.xPos,     \
				(short)in_Data.yPos, timeGetTime());                                                                    \
			return SKILL_RETURN_SUCCESS;                                                                                \
		}                                                                                                               \
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL);                                                  \
		return SKILL_RETURN_FAIL;                                                                                       \
	}

// OFFSET: 0x004BD930
// FUNCTION: fn_04629
// OFFSET: 0x004BE4FD
// FUNCTION: fn_04638
// OFFSET: 0x004BE765
// FUNCTION: fn_04640
// OFFSET: 0x004BE9CD
// FUNCTION: fn_04642
RA_TRAP_SKILL(RA_MAGENTATRAP, 0x8c9, 0xd2, 0x18d8, RA_MAGENTATRAP_INSTALL_CNT)
RA_TRAP_SKILL(RA_COBALTTRAP, 0x8ca, 0xd3, 0x18d9, RA_COBALTTRAP_INSTALL_CNT)
RA_TRAP_SKILL(RA_MAIZETRAP, 0x8cb, 0xd4, 0x18db, RA_MAIZETRAP_INSTALL_CNT)
RA_TRAP_SKILL(RA_VERDURETRAP, 0x8cc, 0xd5, 0x18da, RA_VERDURETRAP_INSTALL_CNT)

// the damage traps (Firing, Icebound) take no item of their own
#define RA_DAMAGETRAP_SKILL(NAME, OBJTYPE, COUNTER)                                                                       \
	CActor::SKILL_RETURN CPC::NAME(const MSG_TYPE_SKILLDATA& in_Data)                                                   \
	{                                                                                                                   \
		int lifeTM = 15000;                                                                                             \
		int percent = m_mapRes->GetPropertyTrapDurationPercent(in_Data.SKID);                                           \
		if (percent != 100)                                                                                             \
			lifeTM = percent * 15000 / 100;                                                                             \
		CSkill* skill = CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(),      \
			in_Data.xPos, in_Data.yPos, m_mapRes, OBJTYPE,                                                              \
			this->GetAccountID(), timeGetTime() + lifeTM, (short)in_Data.skLevel, (unsigned short)in_Data.SKID,         \
			1, 0, 0, -1);                                                                                               \
		if (skill != NULL)                                                                                              \
		{                                                                                                               \
			this->ReduceSPByUseSkill(in_Data.spCost);                                                                   \
			this->ConsumeItemForSkill(0x1f04, 1);                                                                       \
			skill->SetInstantVar(CInstantVar::USED_TRAP_ITEMID, 0x1f04);                                                \
			this->SetInstantVar(CInstantVar::COUNTER, this->GetInstantVar(CInstantVar::COUNTER) + 1);                   \
			this->NotifyGroundSkillUsing((unsigned short)in_Data.SKID, (short)in_Data.skLevel, (short)in_Data.xPos,     \
				(short)in_Data.yPos, timeGetTime());                                                                    \
			return SKILL_RETURN_SUCCESS;                                                                                \
		}                                                                                                               \
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL);                                                  \
		return SKILL_RETURN_FAIL;                                                                                       \
	}

// OFFSET: 0x004BE043
// FUNCTION: fn_04634
// OFFSET: 0x004BE29E
// FUNCTION: fn_04636
RA_DAMAGETRAP_SKILL(RA_FIRINGTRAP, 0xd6, RA_FIRINGTRAP_INSTALL_CNT)
RA_DAMAGETRAP_SKILL(RA_ICEBOUNDTRAP, 0xd7, RA_ICEBOUNDTRAP_INSTALL_CNT)

// OFFSET: 0x004BDD6B
// FUNCTION: fn_04632
CActor::SKILL_RETURN CPC::RA_ELECTRICSHOCKER(const MSG_TYPE_SKILLDATA& in_Data)
{
	int lifeTM = 15000;
	int percent = m_mapRes->GetPropertyTrapDurationPercent(in_Data.SKID);
	if (percent != 100)
		lifeTM = (int)((double)(percent * 15000) / 100.0);
	CSkill* skill = CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(),
		in_Data.xPos, in_Data.yPos, m_mapRes, 0xd8,
		this->GetAccountID(), timeGetTime() + lifeTM, (short)in_Data.skLevel, (unsigned short)in_Data.SKID, 1, 0,
		0, -1);
	if (skill != NULL)
	{
		this->ConsumeItemForSkill(0x1f04, 1);
		skill->SetInstantVar(CInstantVar::USED_TRAP_ITEMID, 0x1f04);
		this->ReduceSPByUseSkill(in_Data.spCost);
		this->SetInstantVar(CInstantVar::RA_ELECTRICSHOCKER_INSTALL_CNT,
			this->GetInstantVar(CInstantVar::RA_ELECTRICSHOCKER_INSTALL_CNT) + 1);
		this->NotifyGroundSkillUsing((unsigned short)in_Data.SKID, (short)in_Data.skLevel, (short)in_Data.xPos,
			(short)in_Data.yPos, timeGetTime());
		return SKILL_RETURN_SUCCESS;
	}
	this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL);
	return SKILL_RETURN_FAIL;
}

// OFFSET: 0x004BD612
// FUNCTION: fn_04627
CActor::SKILL_RETURN CPC::RA_CLUSTERBOMB(const MSG_TYPE_SKILLDATA& in_Data)
{
	this->ReduceSPByUseSkill(in_Data.spCost);
	int lifeTM = 15000;
	int percent = m_mapRes->GetPropertyTrapDurationPercent(in_Data.SKID);
	if (percent != 100)
		lifeTM = percent * 15000 / 100;
	CSkill* skill = CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(),
		in_Data.xPos, in_Data.yPos, m_mapRes, 0xd9,
		this->GetAccountID(), timeGetTime() + lifeTM, (short)in_Data.skLevel, (unsigned short)in_Data.SKID, 1, 0,
		0, -1);
	if (skill != NULL)
	{
		m_pcSkill.SetLimitedSkill(SKID_RA_CLUSTERBOMB, 1);
		this->ConsumeItemForSkill(0x1f04, 1);
		skill->SetInstantVar(CInstantVar::USED_TRAP_ITEMID, 0x1f04);
		this->NotifyGroundSkillUsing((unsigned short)in_Data.SKID, (short)in_Data.skLevel, (short)in_Data.xPos,
			(short)in_Data.yPos, timeGetTime());
		return SKILL_RETURN_SUCCESS;
	}
	this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL);
	return SKILL_RETURN_FAIL;
}

// OFFSET: 0x004BDEBA
// FUNCTION: fn_04633
void CPC::RA_ELECTRICSHOCKER_OnTouched(CCharacter* in_cpTarget, unsigned long in_ObjID, int in_xPos, int in_yPos,
	short in_Level)
{
	static SK_RA_ELECTRICSHOCKER* cp = (SK_RA_ELECTRICSHOCKER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RA_ELECTRICSHOCKER);
	if (!in_cpTarget->IsTarget(this, 6))
		return;
	CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_MOVE_STOP, in_xPos, in_yPos, 1, MSGpar::CVar());
	PACKET_ZC_NOTIFY_SKILL msg;
	msg.PacketType = HEADER_ZC_NOTIFY_SKILL2;
	msg.SKID = SKID_RA_ELECTRICSHOCKER;
	msg.AID = in_ObjID;
	msg.targetID = in_cpTarget->GetAccountID();
	msg.startTime = timeGetTime();
	msg.attackMT = 0;
	msg.attackedMT = 0;
	msg.damage = -30000;
	msg.level = in_Level;
	msg.count = 1;
	msg.action = ACTION_SKILL;
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(m_mapRes, in_xPos, in_yPos, 2),
		RA_ELECTRICSHOCKERoperation(this, cp->GetLifeTM(in_Level), cp->GetReduceSPpercentPerSEC(in_Level), msg));
	CCharacterMgr::GetObj()->SendMsg(this, in_ObjID, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
}

#define RA_TRAP_ONTOUCHED(NAME, OP)                                                                                 \
	void CPC::NAME(CCharacter* in_cpTarget, unsigned long in_ObjID, int in_xPos, int in_yPos, short in_Level)             \
	{                                                                                                                      \
		if (in_cpTarget->GetType() != NPC_MOB_TYPE)                                                                                   \
			return;                                                                                                        \
		int v = 0;                                                                                                         \
		in_cpTarget->GetParameterValue(VAR_CLASS, v);                                                                           \
		if (v == 1 || !in_cpTarget->IsTarget(this, 0))                                                                     \
			return;                                                                                                        \
		SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(m_mapRes, in_xPos, in_yPos, 2), OP##operation(this));      \
		CCharacterMgr::GetObj()->SendMsg(this, in_ObjID, AEGIS_CM(0x6f, CM_SKILL_UPDATEPARAMETER), 0x13, 0x8c, 0, MSGpar::CVar());                             \
		CCharacterMgr::GetObj()->SendMsg(this, in_ObjID, AEGIS_CM(0x6e, CM_SKILL_EXPIRETIME), 0x5dc, 0, 0, MSGpar::CVar());                               \
	}

// OFFSET: 0x004BE6A7
// FUNCTION: fn_04639
RA_TRAP_ONTOUCHED(RA_MAGENTATRAP_OnTouched, RA_MAGENTATRAP)
// OFFSET: 0x004BDADA
// FUNCTION: fn_04630
RA_TRAP_ONTOUCHED(RA_COBALTTRAP_OnTouched, RA_COBALTTRAP)
// OFFSET: 0x004BE90F
// FUNCTION: fn_04641
RA_TRAP_ONTOUCHED(RA_MAIZETRAP_OnTouched, RA_MAIZETRAP)
// OFFSET: 0x004BEB77
// FUNCTION: fn_04643
RA_TRAP_ONTOUCHED(RA_VERDURETRAP_OnTouched, RA_VERDURETRAP)

#define AEGIS_TRAPINFO(NAME, SKID, LEVEL) MSG_TYPE2_THREEDWORD NAME(SKID, LEVEL, 0)  // SplashAttack reads all three
#define RA_DAMAGETRAP_ONTOUCHED(NAME, SKID_V, LASTP1)                                                                     \
	void CPC::NAME(CCharacter* in_cpTarget, unsigned long in_ObjID, int in_xPos, int in_yPos, short in_Level)             \
	{                                                                                                                      \
		if (in_cpTarget->GetAccountID() != in_ObjID && !in_cpTarget->IsTarget(this, 6))                                    \
			return;                                                                                                        \
		short level = in_Level;                                                                                            \
		AEGIS_NOT7(AEGIS_TRAPINFO(info, SKID_V, level);)                                                                                  \
		float atk = (float)(this->GetDexValue() * level + this->GetIntValue() * 5);                                        \
		float f2 = (float)(CLEVEL / AEGIS_F7(100.0) + AEGIS_F7(1.5));                                                                          \
		float f3 = (float)(m_pcSkill.GetSkillLevel(SKID_RA_RESEARCHTRAP, 0) * 20 / AEGIS_F7(100.0));                                                  \
		AEGIS_ONLY7(AEGIS_TRAPINFO(info, SKID_V, level);)                                                                                  \
		int dmg = (int)(f2 * atk * f3);                                                                                    \
		this->SplashAttack(100, (short)in_xPos, (short)in_yPos, 0, 2, 2, in_ObjID, &info, dmg, 1);                         \
		CCharacterMgr::GetObj()->SendMsg(this, in_ObjID, AEGIS_CM(0x6f, CM_SKILL_UPDATEPARAMETER), 0x13, 0x8c, 0, MSGpar::CVar());                             \
		CCharacterMgr::GetObj()->SendMsg(this, in_ObjID, AEGIS_CM(0x6e, CM_SKILL_EXPIRETIME), LASTP1, 0, 0, MSGpar::CVar());                              \
	}

// OFFSET: 0x004BE17C
// FUNCTION: fn_04635
// OFFSET: 0x004BE3D7
// FUNCTION: fn_04637
RA_DAMAGETRAP_ONTOUCHED(RA_FIRINGTRAP_OnTouched, 0x8cd, 0)
RA_DAMAGETRAP_ONTOUCHED(RA_ICEBOUNDTRAP_OnTouched, 0x8ce, 0x5dc)

// OFFSET: 0x004BD740
// FUNCTION: fn_04628
void CPC::RA_CLUSTERBOMB_OnTouched(CCharacter* in_cpTarget, unsigned long in_ObjID, int in_xPos, int in_yPos,
	short in_Level)
{
	static CSkillTypeInfo2* cp = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RA_CLUSTERBOMB);
	if (in_cpTarget->GetAccountID() != in_ObjID && !in_cpTarget->IsTarget(this, 6))
		return;
	const short level = in_Level;
	const int dex = this->GetDexValue();
	const int intValue = this->GetIntValue();
	int atk = (int)((dex * in_Level + intValue * 5) * (CLEVEL / 100.0 + 1.5));
	const float& f3 = (float)(m_pcSkill.GetSkillLevel(SKID_RA_RESEARCHTRAP, 0) * 20 / 50.0);
	int dmg = (int)(atk * f3);
	dmg += this->GetInstantVar((CInstantVar::enumVAR)0xd);

	RA_CLUSTERBOMBoperation operation(this);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(m_mapRes, in_xPos, in_yPos, 3), operation);
	operation.final(level, in_xPos, in_yPos, cp->GetATKPercent(level), dmg);
	CCharacterMgr::GetObj()->SendMsg(this, in_ObjID, CM_SKILL_UPDATEPARAMETER, 0x13, 0x8c, 0, MSGpar::CVar());
	CCharacterMgr::GetObj()->SendMsg(this, in_ObjID, CM_SKILL_EXPIRETIME, 0x5dc, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x004BD4E0
// FUNCTION: fn_04626
CActor::SKILL_RETURN CPC::RA_CAMOUFLAGE(MSG_TYPE_SKILLDATA* in_pData)
{
	static CSkillTypeInfo2* cp = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RA_CAMOUFLAGE);
	if (this->GetEffective(EFST_KG_KAGEHUMI, 0))
		return SKILL_RETURN_FAIL;
	if (this->GetEffective(EFST_CAMOUFLAGE, 0))
	{
		this->ResetEffective(EFST_CAMOUFLAGE, 0);
	}
	else
	{
		if (in_pData->skLevel <= 2 && this->IsMovableAround(1))
		{
			this->SkillUseAck((unsigned short)in_pData->SKID, 0, false, USESKILL_FAIL_NEER_WALL);
			return SKILL_RETURN_FAIL_CONDITION;
		}
		const STRUCT_SK_INTVALUE* info = (STRUCT_SK_INTVALUE*)cp->GetInfo(0x2719);
		this->SetEffective(EFST_CAMOUFLAGE, 0x270f, in_pData->skLevel, (info)->value.GetValue(in_pData->skLevel - 1), 0, 0);
	}
	this->ReduceSPByUseSkill(in_pData->spCost);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004BDB98
// FUNCTION: fn_04631
CActor::SKILL_RETURN CPC::RA_DETONATOR(MSG_TYPE_SKILLDATA* in_pData)
{
	this->ReduceSPByUseSkill(in_pData->spCost);
	this->Broadcast_ZC_NOTIFY_SKILL2(this->GetAccountID(), (unsigned short)in_pData->SKID, in_pData->skLevel);
	int xPos = in_pData->xPos;
	int yPos = in_pData->yPos;
	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	m_mapRes->GetNeighborhoodSections(xPos, yPos, 3, &sections);
	std::vector<CCharacter*> targets;  // the original makes it and never fills it
	for (int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* section = sections.section[i];
		if (section == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end();)
		{
			CCharacter* ch = *it++;
			if (ch == NULL)
				continue;
			if (ch->GetType() != SKILL_TYPE)
				continue;
			int px;
			int py;
			ch->GetParameterValue(VAR_CURXPOS, px);
			ch->GetParameterValue(VAR_CURYPOS, py);
			if (abs(px - xPos) > 3 || abs(py - yPos) > 3)
				continue;
			CSkill* skill = (CSkill*)ch;
			if (this != skill->GetMasterCharacter())
				continue;
			if (ch->GetState() == CHARACTER_STATE_EXIT || ch->GetState() == CHARACTER_STATE_ENTER)
				continue;
			{
				int v = 0;
				ch->GetParameterValue(VAR_JOB, v);
				if (v == 0x8c)
					continue;
			}
			if (g_skillTypeInfoMgr.IsSkillCategory(skill->GetSKID(), 8) != 1)
				continue;
			COMMAND_QUEUE cmd;
			cmd.commandID = TRAP_TOUCHED_IN;
			cmd.executionTime = timeGetTime();
			cmd.sender = this->GetAccountID();
			cmd.par1 = px;
			cmd.par2 = py;
			ch->InsertCommand(&cmd);
		}
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004BEC35
// FUNCTION: fn_04644
CActor::SKILL_RETURN CPC::RA_WUGSTRIKE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg)
{
	static CSkillTypeInfo2* cp = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RA_WUGSTRIKE);
	this->ReduceSPByUseSkill(in_Data.spCost);
	if (this->GetEffectState() & EFFECTSTATE_WUGRIDER)
	{
		PosInfo pos;
		pos.x = m_pathInfo.m_moveInfo.xPos;
		pos.y = m_pathInfo.m_moveInfo.yPos;
		PosInfo targetPos;
		in_cpTarget->GetParameterValue(VAR_CURXPOS, targetPos.x);
		in_cpTarget->GetParameterValue(VAR_CURYPOS, targetPos.y);
		int dir = this->GetDirection(targetPos, pos);
		PosInfo dest;
		this->GetForwardPosition(targetPos.x, targetPos.y, dir, 1, dest);
		this->OnMoveStop(dest.x, dest.y, 1, false);
	}
	int percent = cp->GetATKPercent(in_Data.skLevel);
	EFFECTIVE_INFO* effective = this->GetEffectiveInfo(0x1b9);
	if (effective != NULL)
	{
		const int level = effective->val[0];
		int n = PAR_SEGREATE_INT_HIGH(effective->val[1]);
		if (n > 7)
			n = 7;
		percent += level * n * 10;
	}
	return this->SkillAttack(&in_Msg, percent, 0x64, false) ? SKILL_RETURN_SUCCESS : SKILL_RETURN_FAIL;
}
