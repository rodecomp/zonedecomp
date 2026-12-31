// PC3rd2_Genetic.obj: the Geneticist skills of CPC, and the helpers they share (CMyRect::IsMyPoint / IsIntersection,
// SendPacket_ZC_MSG_SKILL, myKnockback). The base build's PDB names every function.
#include "AegisChanges.h"
#include "ScriptFunc.h"
#include "ExpParameter.h"
#include "GameNames.h"
#include <vector>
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
#include "Skills/SK_GN_CART_TORNADO.h"
#include "Skills/SK_GN_CARTCANNON.h"
#include "Skills/SK_GN_CARTBOOST.h"
#include "Skills/SK_GN_THORNS_TRAP.h"
#include "Skills/SK_GN_BLOOD_SUCKER.h"
#include "Skills/SK_GN_SPORE_EXPLOSION.h"
#include "Skills/SK_GN_WALLOFTHORN.h"
#include "Skills/SK_GN_CRAZYWEED.h"
#include "Skills/SK_GN_CRAZYWEED_ATK.h"
#include "Skills/SK_GN_DEMONIC_FIRE.h"
#include "Skills/SK_GN_FIRE_EXPANSION.h"
#include "Skills/SK_GN_FIRE_EXPANSION_ACID.h"
#include "Skills/SK_GN_HELLS_PLANT.h"
#include "Skills/SK_GN_MANDRAGORA.h"
#include "Skills/SK_GN_MIX_COOKING.h"
#include "Skills/SK_GN_MAKEBOMB.h"
#include "Skills/SK_GN_S_PHARMACY.h"
#include "Skills/SK_GN_SLINGITEM.h"
#include "Skills/SK_GN_SLINGITEM_RANGEMELEEATK.h"
#include "GeneticSlingItemMgr.h"
#include "ITZMsg.h"
#include "CVarLenPacketPtr.h"
#include "Genetic3rd2SkillDataMgr.h"
#include "ActorScheduler.h"
#include "SectionMgr.h"
#include "SkillTypeInfo2.h"
#include "ZoneSkillGroupUniqueIDGenerator.h"
#include "ZoneScript.h"

// --- gen52 additions --- (PCBattle.cpp, in no header)
void SendPacket_ZC_NOTIFY_ACT(CCharacter* in_cpCharacter, unsigned long in_Src, unsigned long in_Dst, unsigned long in_Tick,
	int in_A, int in_B, int in_C, short in_D, unsigned char in_E, int in_F);

// The eight directions: the opposite direction, then the step (x, y) of a knock-back.
struct AegisGenBackDir
{
	int opposite;
	int dx;
	int dy;
};
static const AegisGenBackDir backDirTbl[8] = {
	{ 4, 0, -1 }, { 5, 1, -1 }, { 6, 1, 0 }, { 7, 1, 1 }, { 0, 0, 1 }, { 1, -1, 1 }, { 2, -1, 0 }, { 3, -1, -1 },
};

// OFFSET: 0x004A3CF2
// FUNCTION: fn_04452
inline void SendPacket_ZC_MSG_SKILL(CPC* const in_pc, int in_SKID, int in_Msg)
{
	struct
	{
		short PacketType;
		short SKID;
		int Msg;
	} packet = { 0 };
	packet.PacketType = HEADER_ZC_MSG_SKILL;
	packet.SKID = (short)in_SKID;
	packet.Msg = in_Msg;
	in_pc->Send(8, (const char*)&packet);
}

// OFFSET: 0x004C86FF
// FUNCTION: fn_04782
void myKnockback(CCharacter* in_cpCh, int in_Dist, int in_Par3, bool in_Flag)
{
	CMapRes* mapRes = in_cpCh->GetMapRes();
	if (!mapRes)
		return;
	int x;
	int y;
	int dir;
	in_cpCh->GetParameterValue(VAR_CURXPOS, x);
	in_cpCh->GetParameterValue(VAR_CURYPOS, y);
	in_cpCh->GetParameterValue(VAR_CURDIR, dir);
	if (dir < 0 || dir > 7)
		dir = GetServerRandom(0, 20000) % 8;
	const int dx = backDirTbl[dir].dx;
	const int dy = backDirTbl[dir].dy;
	int newX = x;
	int newY = y;
	for (int i = 1; i <= in_Dist; ++i)
	{
		if (!mapRes->IsMovableCell(newX + dx, newY + dy))
			break;
		newX += dx;
		newY += dy;
	}
	if (x == newX && y == newY)
		return;
	CCharacterMgr::GetObj()->SendMsg((CCharacter*)NULL, in_cpCh, CM_KNOCKBACK + (in_Flag == true), newX, newY, in_Par3, MSGpar::CVar());
}

namespace
{
// Collects the targets round the caster; the three square-area skills share this body (the linker folded it).
struct GN_CART_TORNADOoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_list;
	// FOLDED: fn_04738
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->IsTarget(m_cpPC, 0) && in_cpActor != m_cpPC)
			m_list.push_back(in_cpActor);
	}
	explicit GN_CART_TORNADOoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	__forceinline void final(int in_SKLevel, int in_xPos, int in_yPos, int in_Percent, int in_KnockBack) const
	{
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_GN_CART_TORNADO;
		msg.m_Cell1 = (short)in_xPos;
		msg.m_Cell2 = (short)in_yPos;
		msg.m_HitCount = 1;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.actionType = ACTION_SPLASH;
		for (std::vector<CCharacter*>::const_iterator it = m_list.begin(); it != m_list.end(); ++it)
		{
			CCharacter* target = *it;
			msg.targetAID = target->GetAccountID();
			if (static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, in_Percent, 100, false))
				m_cpPC->KnuckBack(target, (short)in_KnockBack, 0, 1);
		}
	}
};

struct GN_CARTCANNONoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_list;
	// OFFSET: 0x004C5685
	// FUNCTION: fn_04738
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->IsTarget(m_cpPC, 0) && in_cpActor != m_cpPC)
			m_list.push_back(in_cpActor);
	}
	explicit GN_CARTCANNONoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	void final(int in_SKLevel, int in_x, int in_y, int in_Percent, int in_Extra, int in_Property) const
	{
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_GN_CARTCANNON;
		msg.msgtype = 1;
		msg.actionType = ACTION_SPLASH;
		msg.m_SKLevel = (unsigned short)in_SKLevel;
		msg.skLevel = (unsigned short)in_SKLevel;
		msg.m_HitCount = 1;
		msg.m_Cell1 = (short)in_x;
		msg.m_Cell2 = (short)in_y;
		for (std::vector<CCharacter*>::const_iterator it = m_list.begin(); it != m_list.end(); ++it)
		{
			CActor* t = (CActor*)*it;
			msg.targetAID = t->GetAccountID();
			// ASB6 0x47f3f3: the arrow's element against the target's, and the items' skill bonus on the damage itself
			int targetProperty = 0;
			t->GetParameterValue(VAR_CURRENTSTATE, targetProperty);
			const int plus = g_zoneScript.GetAttackPlusPower(targetProperty, in_Property, in_Extra);
			int attack = m_cpPC->GetNormalAttackPower((CCharacter*)t, 1, SKID_GN_CARTCANNON, (unsigned short)in_SKLevel, in_Property, 0);
			const int passive = m_cpPC->m_pcSkill.GetPassiveSkillPlusAttackPower(m_cpPC->GetITPEquipedWeapon(), (CCharacter*)t, SKID_GN_CARTCANNON) + plus;
			msg.par1 = (__int64)((double)(passive + attack + in_Extra) * ((double)in_Percent / 100.0) - (double)m_cpPC->GetModifiedTargetTotalDEF((CCharacter*)t));
			CActorFormula_CommonSupport support(m_cpPC);
			msg.par1 = (__int64)(support.GetFinalDamageATKPercent_AfterApplyTargetMDEF(t, SKID_GN_CARTCANNON) * msg.par1 / 100.0);
			msg.Property = (char)in_Property;
			msg.bSilenceSkill = true;
			m_cpPC->SkillAttack_Manual(&msg, 100, 100);
		}
	}
};
}  // namespace

// OFFSET: 0x004C5DB1
// FUNCTION: fn_04746
CActor::SKILL_RETURN CPC::GN_CART_TORNADO(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_GN_CART_TORNADO* cpSK_GN_CART_TORNADO = (SK_GN_CART_TORNADO*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GN_CART_TORNADO);
	this->ReduceSPByUseSkill(in_Data.spCost);
	const int x = m_pathInfo.m_moveInfo.xPos;
	const int y = m_pathInfo.m_moveInfo.yPos;
	GN_CART_TORNADOoperation operation(this);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(m_mapRes, x, y, cpSK_GN_CART_TORNADO->GetApplyRadiusRange(in_Data.skLevel)), operation);
	const int weight = m_pcitemInventoryMgr.m_cartItem.GetWeight();
	const short cartLevel = m_pcSkill.GetSkillLevel(SKID_GN_REMODELING_CART, 0);
	int percent = weight / 10 / (150 - GetDefaultStrValue());
	const int skLevel = in_Data.skLevel;
	percent += (cartLevel + 2 * skLevel) * 50;  // 0x4c5db1
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_GN_CART_TORNADO;
	msg.actionType = ACTION_SPLASH;
	msg.skLevel = msg.m_SKLevel = (short)skLevel;
	msg.m_Cell1 = (short)x;
	msg.m_Cell2 = (short)y;
	msg.m_HitCount = 3;
	msg.m_Flag = 1;
	for (std::vector<CCharacter*>::const_iterator it = operation.m_list.begin(); it != operation.m_list.end(); ++it)
	{
		msg.targetAID = (*it)->GetAccountID();
		static_cast<CActor*>(operation.m_cpPC)->SkillAttack(&msg, percent, 100, false);
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C5BB1
// FUNCTION: fn_04745
CActor::SKILL_RETURN CPC::GN_CARTCANNON(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg)
{
	static SK_GN_CARTCANNON* cpSK_GN_CARTCANNON = (SK_GN_CARTCANNON*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GN_CARTCANNON);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int x = 0;
	int y = 0;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, x);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, y);
	this->NotifyUseSkill(SKID_GN_CARTCANNON, in_cpTarget->GetAccountID(), this->GetAccountID(), in_Data.skLevel, true);
	GN_CARTCANNONoperation operation(this);
	const int radius = cpSK_GN_CARTCANNON->GetApplyRadiusRange(in_Data.skLevel);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(m_mapRes, x, y, radius), operation);
	CITP* itp = NULL;
	int arrowAtk = 0;
	int property = PROPERTY_NOTHING;
	IVItItem* arrow = m_pcitemInventoryMgr.GetEquipedArrow();
	if (arrow)
	{
		itp = g_itpMgr.GetITP(arrow->GetID());
		if (itp)
		{
			itp->GetAttackValue(*(short*)&arrowAtk);
			property = itp->GetProperty();
		}
	}
	m_pcBattle.CheckConsumedArrow(this->ConsumeEquipedArrow(1));
	const short cartLevel = m_pcSkill.GetSkillLevel(SKID_GN_REMODELING_CART, 0);
	const int percent = (int)(((double)GetIntValue() / 40.0) * (double)(cartLevel * 50) + (double)(in_Data.skLevel * 60));
	operation.final(in_Data.skLevel, x, y, percent, (short)arrowAtk, property);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C5AE9
// FUNCTION: fn_04744
CActor::SKILL_RETURN CPC::GN_CARTBOOST(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_GN_CARTBOOST* cpSK_GN_CARTBOOST = (SK_GN_CARTBOOST*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GN_CARTBOOST);
	this->ReduceSPByUseSkill(in_Data.spCost);

	this->SetEffective(EFST_GN_CARTBOOST, cpSK_GN_CARTBOOST->GetLifeTM(in_Data.skLevel), in_Data.skLevel, cpSK_GN_CARTBOOST->GetMoveHastPercent(in_Data.skLevel),
		cpSK_GN_CARTBOOST->GetPlusATKAmount(in_Data.skLevel), 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C7EF0
// FUNCTION: fn_04774
CActor::SKILL_RETURN CPC::GN_THORNS_TRAP(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_GN_THORNS_TRAP* cpSK_GN_THORNS_TRAP = (SK_GN_THORNS_TRAP*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GN_THORNS_TRAP);
	if (this->GetCountInArea(in_Data.xPos, in_Data.yPos, 1, 1, 1, 0) > 0)
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, 0, USESKILL_FAIL);
		return SKILL_RETURN_FAIL_CONDITION;
	}
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(0x1842, 1, true);
	CSkill* skill = CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), in_Data.xPos, in_Data.yPos, this->GetMapRes(), 0xe5,
		this->GetAccountID(), cpSK_GN_THORNS_TRAP->GetLifeTM(in_Data.skLevel) + timeGetTime(), (short)in_Data.skLevel, (unsigned short)in_Data.SKID, 1, 0, 0, -1);
	if (skill)
		m_InstantVar(CInstantVar::GN_THORNS_TRAP_INSTALL_CNT, (int)m_InstantVar(CInstantVar::GN_THORNS_TRAP_INSTALL_CNT) + 1);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C8066
// FUNCTION: fn_04775
void CPC::GN_THORNS_TRAP_OnTouched(CCharacter* in_cpTarget, int in_SKLevel, int in_OwnerAID)
{
	static SK_GN_THORNS_TRAP* cpSK_GN_THORNS_TRAP = (SK_GN_THORNS_TRAP*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GN_THORNS_TRAP);
	if (!in_cpTarget->IsTarget(this, 0))
	{
		CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_SETINVINCIBLE, 0xbb8, SKID_GN_THORNS_TRAP, 0, MSGpar::CVar());
		return;
	}
	CCharacter* skill = CCharacterMgr::GetObj()->FindCharacter(in_OwnerAID, 3);
	if (!skill)
		return;
	const unsigned long expire = static_cast<CSkill*>(skill)->m_expireTime;
	const unsigned long tick = expire - timeGetTime();
	if (in_cpTarget->SetEffective(EFST_THORNS_TRAP, max(100, tick), in_OwnerAID, this->GetAccountID(),
		(short)this->GetIntValue() + cpSK_GN_THORNS_TRAP->GetDamagePerSec(in_SKLevel), 0))
	{
		static_cast<CSkill*>(skill)->m_trapState = TRAP_RUNNING;
		((CSkill*)skill)->NotifyUpdateSkillInfo();
	}
}

// OFFSET: 0x004C59C8
// FUNCTION: fn_04743
CActor::SKILL_RETURN CPC::GN_BLOOD_SUCKER(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg)
{
	static SK_GN_BLOOD_SUCKER* cpSK_GN_BLOOD_SUCKER = (SK_GN_BLOOD_SUCKER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GN_BLOOD_SUCKER);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(0x1843, 1, true);
	this->NotifyUseSkill(SKID_GN_BLOOD_SUCKER, in_cpTarget->GetAccountID(), this->GetAccountID(), in_Data.skLevel, true);
	in_cpTarget->SetEffective(EFST_BLOOD_SUCKER, cpSK_GN_BLOOD_SUCKER->GetLifeTM(in_Data.skLevel), this->GetAccountID(),
		(short)this->GetIntValue() + cpSK_GN_BLOOD_SUCKER->GetBloodSuckerDamage(in_Data.skLevel),
		cpSK_GN_BLOOD_SUCKER->GetBloodSuckerPercent(in_Data.skLevel), 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C7B3A
// FUNCTION: fn_04771
CActor::SKILL_RETURN CPC::GN_SPORE_EXPLOSION(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg)
{
	static SK_GN_SPORE_EXPLOSION* cpSK_GN_SPORE_EXPLOSION = (SK_GN_SPORE_EXPLOSION*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GN_SPORE_EXPLOSION);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(0x1844, 1, true);
	this->NotifyUseSkill(SKID_GN_SPORE_EXPLOSION, in_cpTarget->GetAccountID(), this->GetAccountID(), in_Data.skLevel, true);
	int radius = cpSK_GN_SPORE_EXPLOSION->GetApplyRadius(in_Data.skLevel);
	int v = (int)((in_Data.skLevel * 150 + 200 + (short)this->GetIntValue()) * ((short)m_characterInfo.clevel / 100.0));  // 0x4c7b3a
	in_cpTarget->SetEffective(EFST_SPORE_EXPLOSION, cpSK_GN_SPORE_EXPLOSION->GetExplosionDelayTM(in_Data.skLevel), in_Data.skLevel, this->GetAccountID(), (radius << 16) ^ (v & 0xffff), 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C818F
// FUNCTION: fn_04776
CActor::SKILL_RETURN CPC::GN_WALLOFTHORN(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_GN_WALLOFTHORN* cpSK_GN_WALLOFTHORN = (SK_GN_WALLOFTHORN*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GN_WALLOFTHORN);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(0x1842, 1, true);
	int x = 0;
	int y = 0;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, x);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, y);
	int cnt = 0;
	unsigned long groupID = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	for (int i = 0; i < 16; ++i)
	{
		CCharacter* sk = CCharacterMgr::GetObj()->CreateSkill2(groupID, x + SK_GN_WALLOFTHORN::GetInstallOffsetPosX(i), y + SK_GN_WALLOFTHORN::GetInstallOffsetPosY(i), m_mapRes, 0xe6, m_characterInfo.accountID,
			cpSK_GN_WALLOFTHORN->GetLifeTM(in_Data.skLevel) + timeGetTime(), (short)in_Data.skLevel, SKID_GN_WALLOFTHORN,
			cpSK_GN_WALLOFTHORN->GetObjHP(in_Data.skLevel), 0, 0, -1);
		if (sk)
			++cnt;
	}
	if (cnt > 0)
	{
		m_InstantVar(CInstantVar::GN_WALLOFTHORN_CNT, (int)m_InstantVar(CInstantVar::GN_WALLOFTHORN_CNT) + cnt);
		m_InstantVar(CInstantVar::GN_WALLOFTHORN_INSTALL_ORIGIN_POS, (x << 16) ^ (y & 0xffff));
		m_InstantVar(CInstantVar::GN_WALLOFTHORN_FIRE, 0);
		m_InstantVar((CInstantVar::enumVAR)0x52, 0);
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C8362
// FUNCTION: fn_04777
void CPC::GN_WALLOFTHORN_OnTouched(CCharacter* in_cpTarget, int in_SKLevel, unsigned long in_OwnerAID)
{
	int v = 0;
	in_cpTarget->GetParameterValue(VAR_CLASS, v);
	if (v == 1)
		return;
	int x;
	int y;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, x);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, y);
	CCharacterMgr::GetObj()->SendMsg(NULL, in_cpTarget, CM_MOVE_STOP, x, y, 3, MSGpar::CVar());
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_GN_WALLOFTHORN;
	msg.srcAID = in_OwnerAID;
	msg.targetAID = in_cpTarget->GetAccountID();
	msg.m_HitCount = 1;
	msg.m_SKLevel = (short)in_SKLevel;
	msg.skLevel = (short)in_SKLevel;
	msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
	msg.actionType = ACTION_SPLASH;
	this->SkillAttack(&msg, (in_SKLevel + 10) * 10, 100, 0);
	myKnockback(in_cpTarget, 2, 0x13, false);
}

namespace
{
// The falling weeds: every 250 ms one more skill-use command at a random cell of the square.
class CTask_GN_CRAZYWEED : public ActorScheduler::CTask
{
public:
	int m_x;
	int m_y;
	int m_range;
	int m_count;
	int m_level;
	// OFFSET: 0x004C55BE
	// FUNCTION: fn_04737
	virtual bool operator()(CActor* in_cpActor)
	{
		int ex = GetServerRandom(0, 20000) % (2 * m_range) + m_x - m_range;
		int ey = GetServerRandom(0, 20000) % (2 * m_range) + m_y - m_range;
		COMMAND_QUEUE cmd;
		cmd.commandID = USE_AUTOSPELL_GROUND_IN;
		cmd.executionTime = timeGetTime() + 10;
		cmd.sender = in_cpActor->GetAccountID();
		cmd.par1 = SKID_GN_CRAZYWEED_ATK;
		cmd.par2 = ex;
		cmd.par3 = ey;
		cmd.par4 = m_level;
		in_cpActor->InsertCommand(&cmd);
		if (--m_count <= 0)
			return true;
		m_Time += 250;
		return false;
	}
	// OFFSET: 0x004C5553
	// FUNCTION: fn_04736
	CTask_GN_CRAZYWEED(int in_x, int in_y, int in_range, int in_count, int in_level)
		: CTask(0x1a, timeGetTime()), m_x(in_x), m_y(in_y), m_range(in_range), m_count(in_count), m_level(in_level)
	{
		m_Time = timeGetTime() + 250;
	}
	virtual ~CTask_GN_CRAZYWEED() {}
};

struct GN_CRAZYWEED_ATKoperation : public SkillStuff::Operation_BT_V2
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_list;
	// FOLDED: fn_02590
	virtual void operator()(CCharacter* in_cpActor) const
	{
		if (in_cpActor->IsTarget(m_cpPC, 0) == 0 || in_cpActor == m_cpPC)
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
	explicit GN_CRAZYWEED_ATKoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	void final(const int in_SKLevel, const int in_xPos, const int in_yPos, const int in_Percent) const
	{
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_GN_CRAZYWEED_ATK;
		msg.actionType = ACTION_SPLASH;
		msg.m_SKLevel = (unsigned short)in_SKLevel;
		msg.skLevel = (unsigned short)in_SKLevel;
		msg.m_Cell1 = (short)in_xPos;
		msg.m_Cell2 = (short)in_yPos;
		msg.m_HitCount = 1;
		for (std::vector<CCharacter*>::const_iterator it = m_list.begin(); it != m_list.end(); ++it)
		{
			msg.targetAID = (*it)->GetAccountID();
			m_cpPC->SkillAttack_Manual(&msg, in_Percent, 100);
		}
	}
};
}  // namespace

// OFFSET: 0x004C602A
// FUNCTION: fn_04749
CActor::SKILL_RETURN CPC::GN_CRAZYWEED(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_GN_CRAZYWEED* cpSK_GN_CRAZYWEED = (SK_GN_CRAZYWEED*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GN_CRAZYWEED);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(0x1842, 1, true);
	this->NotifyGroundSkillUsing((unsigned short)SKID_GN_CRAZYWEED, (short)in_Data.skLevel, (short)in_Data.xPos, (short)in_Data.yPos, timeGetTime());
	this->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(
		new (std::nothrow) CTask_GN_CRAZYWEED(in_Data.xPos, in_Data.yPos, cpSK_GN_CRAZYWEED->GetDropRadius(in_Data.skLevel),
			cpSK_GN_CRAZYWEED->GetDropCnt(in_Data.skLevel), in_Data.skLevel)));
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C6163
// FUNCTION: fn_04750
CActor::SKILL_RETURN CPC::GN_CRAZYWEED_ATK(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_GN_CRAZYWEED_ATK* cpSK_GN_CRAZYWEED_ATK = (SK_GN_CRAZYWEED_ATK*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GN_CRAZYWEED_ATK);
	GN_CRAZYWEED_ATKoperation op(this);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(m_mapRes, in_Data.xPos, in_Data.yPos, 2), op);
	op.final(in_Data.skLevel, in_Data.xPos, in_Data.yPos, cpSK_GN_CRAZYWEED_ATK->GetATKPercent(in_Data.skLevel));
	CMyRect rect(in_Data.xPos - 2, in_Data.yPos - 2, 5, 5);
	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	this->GetMapRes()->GetNeighborhoodSections(rect.centerXpos(), rect.centerYpos(), 2, &sections);
	for (int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* section = sections.section[i];
		if (section == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end(); ++it)
		{
			CCharacter* ch = *it;
			if (ch != NULL && ch->GetType() == SKILL_TYPE && rect.IsIntersection(((CSkill*)ch)->GetArea()))
				CCharacterMgr::GetObj()->SendMsg((CCharacter*)NULL, ch, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
		}
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C6363
// FUNCTION: fn_04751
CActor::SKILL_RETURN CPC::GN_DEMONIC_FIRE(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_GN_DEMONIC_FIRE* cpSK_GN_DEMONIC_FIRE = (SK_GN_DEMONIC_FIRE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GN_DEMONIC_FIRE);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(0x1bdf, 1, true);
	CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), in_Data.xPos, in_Data.yPos, this->m_mapRes, 0xe7,
		m_characterInfo.accountID, timeGetTime() + cpSK_GN_DEMONIC_FIRE->GetLifeTM(in_Data.skLevel), (short)in_Data.skLevel, (unsigned short)SKID_GN_DEMONIC_FIRE, 1, 0, 0, -1);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C6481
// FUNCTION: fn_04752
void CPC::GN_DEMONIC_FIRE_OnTouched(CCharacter* in_cpTarget, int in_SKLevel, int in_OwnerAID)
{
	static SK_GN_DEMONIC_FIRE* cpSK_GN_DEMONIC_FIRE = (SK_GN_DEMONIC_FIRE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GN_DEMONIC_FIRE);
	CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_SETINVINCIBLE, 0x3e8, SKID_GN_DEMONIC_FIRE, 0, MSGpar::CVar());
	if (in_cpTarget->GetType() == SKILL_TYPE && SKID_GN_WALLOFTHORN == ((CSkill*)(void*)in_cpTarget)->GetSKID())
	{
		((CSkill*)(void*)in_cpTarget)->GN_WALLOFTHORN_fire();
		return;
	}
	if (in_cpTarget->IsTarget(this, 0) && !in_cpTarget->GetEffective(EFST_DEMONIC_FIRE, 0))
	{
		in_cpTarget->IsActor();  // 0x4c651d: asked, but nothing is done with it
		int burn = cpSK_GN_DEMONIC_FIRE->Get2secondBURNNINGpercent(in_SKLevel);
		int matk = cpSK_GN_DEMONIC_FIRE->Get2secondMATKpercent(in_SKLevel);
		in_cpTarget->SetEffective(EFST_DEMONIC_FIRE, 0x270f, in_SKLevel, in_OwnerAID, (burn << 16) ^ (matk & 0xffff), 0);
	}
}

// ---- GN_FIRE_EXPANSION ----
namespace
{
// OFFSET: 0x004C6858
// FUNCTION: fn_04755
void GN_FIRE_EXPANSION_LEVEL1(CPC* in_cpPC, CSkill* in_cpSkill)
{
	int a = 0, b = 0;
	in_cpPC->GetParameterValue(VAR_INT, a);
	in_cpPC->GetParameterValue(VAR_JOBLEVEL, b);
	in_cpSkill->m_InstantVar((CInstantVar::enumVAR)0x27, a + b);  // on the Demonic Fire skill, not the caster
	if ((int)in_cpSkill->m_InstantVar((CInstantVar::enumVAR)0x3a) <= 0)
	{
		int leftTime = in_cpSkill->GetExpireTime() - timeGetTime();
		leftTime += 10000;
		in_cpSkill->SetExpireTime(leftTime);
		in_cpSkill->m_InstantVar((CInstantVar::enumVAR)0x3a, 10000);
	}
}

struct GN_FIRE_EXPANSION_LEVEL2operation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	int m_Amount;
	// OFFSET: 0x004C56B9
	// FUNCTION: fn_04739
	virtual void operator()(CActor* in_cpActor) const
	{
		static SK_GN_DEMONIC_FIRE* cpSK_GN_DEMONIC_FIRE = (SK_GN_DEMONIC_FIRE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GN_DEMONIC_FIRE);
		if (in_cpActor->IsTarget(m_cpPC, 0) && m_cpPC != in_cpActor)
		{
			int dmg = m_cpPC->GetMagicAttackFinalDamage(in_cpActor, m_Amount, 100, SKID_GN_DEMONIC_FIRE, cpSK_GN_DEMONIC_FIRE->GetProperty());
			if (in_cpActor->GetType() == NPC_MOB_TYPE && dmg > 1)
			{
				if (((CNPC*)in_cpActor)->IsMustDamageOne(0, 1))
					dmg = 1;
			}
			const unsigned long now = timeGetTime();
			SendPacket_ZC_NOTIFY_ACT(in_cpActor, in_cpActor->GetAccountID(), in_cpActor->GetAccountID(), now, 10, 10, dmg, 1, 0, 0);
			COMMAND_QUEUE cmd;
			cmd.commandID = ATTACKED_IN;
			cmd.executionTime = now;
			cmd.sender = m_cpPC->GetAccountID();
			cmd.par1 = dmg;
			cmd.par2 = 1;
			cmd.par6 = 3;
			in_cpActor->InsertCommand(&cmd);
		}
	}
	GN_FIRE_EXPANSION_LEVEL2operation(CPC* in_cpPC, int in_Amount) : m_cpPC(in_cpPC), m_Amount(in_Amount) {}
};

struct GN_FIRE_EXPANSION_LEVEL5operation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	int m_Amount;
	// OFFSET: 0x004C5819
	// FUNCTION: fn_04740
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->IsTarget(m_cpPC, 0) && m_cpPC != in_cpActor)
		{
			COMMAND_QUEUE cmd;
			cmd.commandID = USE_AUTOSPELL_IN;
			cmd.executionTime = timeGetTime() + m_cpPC->GetAttackMotionTime();
			cmd.sender = m_cpPC->GetAccountID();
			cmd.par1 = SKID_GN_FIRE_EXPANSION_ACID;
			cmd.par2 = in_cpActor->GetAccountID();
			cmd.par3 = m_Amount;
			cmd.par4 = 0;
			m_cpPC->InsertCommand(&cmd);
		}
	}
	GN_FIRE_EXPANSION_LEVEL5operation(CPC* in_cpPC, int in_Amount) : m_cpPC(in_cpPC), m_Amount(in_Amount) {}
};

// OFFSET: 0x004C68DE
// FUNCTION: fn_04756
void GN_FIRE_EXPANSION_LEVEL2(CPC* in_cpPC, CSkill* in_cpSkill)
{
	static SK_GN_DEMONIC_FIRE* cpSK_GN_DEMONIC_FIRE = (SK_GN_DEMONIC_FIRE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GN_DEMONIC_FIRE);
	const int lvl = in_cpSkill->m_level;
	const int bonus = in_cpSkill->m_InstantVar((CInstantVar::enumVAR)0x27);
	const int amount = bonus + cpSK_GN_DEMONIC_FIRE->Get2secondMATKpercent(lvl) + in_cpPC->GetIntValue() * 10;
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpPC->GetMapRes(), in_cpSkill->GetxPos(), in_cpSkill->GetyPos(), cpSK_GN_DEMONIC_FIRE->GetGNDRange(1)),
		GN_FIRE_EXPANSION_LEVEL2operation(in_cpPC, amount));
	in_cpSkill->SetExpireTime(0);
}

// OFFSET: 0x004C69F5
// FUNCTION: fn_04757
void GN_FIRE_EXPANSION_LEVEL3(CPC* in_cpPC, CSkill* in_cpSkill)
{
	CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), in_cpSkill->GetxPos(), in_cpSkill->GetyPos(), in_cpPC->GetMapRes(),
		0xe8, in_cpPC->GetAccountID(), timeGetTime() + (in_cpSkill->GetLevel() + 1) * 4000, in_cpSkill->GetLevel(), (unsigned short)SKID_GN_FIRE_EXPANSION_SMOKE_POWDER, 1, 0, 0, -1);
	in_cpSkill->SetExpireTime(0);
}

// OFFSET: 0x004C6AA6
// FUNCTION: fn_04758
void GN_FIRE_EXPANSION_LEVEL4(CPC* in_cpPC, CSkill* in_cpSkill)
{
	CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), in_cpSkill->GetxPos(), in_cpSkill->GetyPos(), in_cpPC->GetMapRes(),
		0xe9, in_cpPC->GetAccountID(), timeGetTime() + (in_cpSkill->GetLevel() + 1) * 5000, in_cpSkill->GetLevel(), (unsigned short)SKID_GN_FIRE_EXPANSION_TEAR_GAS, 1, 0, 0, -1);
	in_cpSkill->SetExpireTime(0);
}

// OFFSET: 0x004C6B57
// FUNCTION: fn_04759
void GN_FIRE_EXPANSION_LEVEL5(CPC* in_cpPC, CSkill* in_cpSkill)
{
	static SK_GN_DEMONIC_FIRE* cpSK_GN_DEMONIC_FIRE = (SK_GN_DEMONIC_FIRE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GN_DEMONIC_FIRE);
	int lvl = in_cpPC->m_pcSkill.GetSkillLevel(SKID_CR_ACIDDEMONSTRATION, 0);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpPC->GetMapRes(), in_cpSkill->GetxPos(), in_cpSkill->GetyPos(), cpSK_GN_DEMONIC_FIRE->GetGNDRange(1)),
		GN_FIRE_EXPANSION_LEVEL5operation(in_cpPC, max(5, lvl)));
	in_cpSkill->SetExpireTime(0);
}
}  // namespace

// OFFSET: 0x004C6C53
// FUNCTION: fn_04760
void CPC::GN_FIRE_EXPANSION_SMOKE_POWDER_OnTouched(CCharacter* in_cpTarget, int in_Owner)
{
	if (!in_cpTarget->GetEffective(EFST_FIRE_EXPANSION_SMOKE_POWDER, 0))
	{
		in_cpTarget->SetEffective(EFST_FIRE_EXPANSION_SMOKE_POWDER, 0x270f, in_Owner, 0, 0, 0);
		CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_SETINVINCIBLE, 0x3e8, SKID_GN_FIRE_EXPANSION_SMOKE_POWDER, 0, MSGpar::CVar());
	}
}

// OFFSET: 0x004C6CB6
// FUNCTION: fn_04761
void CPC::GN_FIRE_EXPANSION_TEAR_GAS_OnTouched(CCharacter* in_cpTarget, int in_Owner)
{
	if (in_cpTarget->GetType() == NPC_MOB_TYPE && static_cast<CNPC*>(static_cast<CCharacter*>(in_cpTarget))->IsMustDamageOne(0, 0))  // 0x4c6cb6
	{
		CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_SETINVINCIBLE, 0x3e8, SKID_GN_FIRE_EXPANSION_TEAR_GAS, 0, MSGpar::CVar());
		return;
	}
	int v = 0;
	in_cpTarget->GetParameterValue(VAR_CLASS, v);
	if (v == 1)
		return;
	if (!in_cpTarget->GetEffective(EFST_FIRE_EXPANSION_TEAR_GAS, 0))
	{
		in_cpTarget->SetEffective(EFST_FIRE_EXPANSION_TEAR_GAS, 0x270f, in_Owner, 0, 0, 0);
		CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_SETINVINCIBLE, 0x3e8, SKID_GN_FIRE_EXPANSION_TEAR_GAS, 0, MSGpar::CVar());
	}
}

int AcidDemonstrationDamageAsb7(CPC* in_cpPC, CCharacter* in_cpTarget, int in_SKLevel);  // PC2rd2_Creator.cpp

// OFFSET: 0x004C66DF
// FUNCTION: fn_04754
CActor::SKILL_RETURN CPC::GN_FIRE_EXPANSION_ACID(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg)
{
	static SK_GN_FIRE_EXPANSION_ACID* cpSK_GN_FIRE_EXPANSION_ACID = (SK_GN_FIRE_EXPANSION_ACID*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GN_FIRE_EXPANSION_ACID);
	// the base has the target in ebx and the caster at [ebp+8]: position, account, VIT, effects, type and broken items are the target's
	int p3d = 0, p3e = 0;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, p3d);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, p3e);
	SKILLATTACK_MSG m;
	m.SKID = SKID_GN_FIRE_EXPANSION_ACID;
	m.targetAID = in_cpTarget->GetAccountID();
	m.actionType = ACTION_SPLASH;
	m.m_HitCount = (short)cpSK_GN_FIRE_EXPANSION_ACID->GetATKCnt(in_Data.skLevel);
	m.m_SKLevel = (short)in_Data.skLevel;
	m.skLevel = (short)in_Data.skLevel;
	m.m_Cell1 = (short)p3d;
	m.m_Cell2 = (short)p3e;
	m.par1 = AcidDemonstrationDamageAsb7(this, in_cpTarget, in_Data.skLevel);
	m.msgtype = 1;
	m.m_Flag = 1;
	if (static_cast<CActor*>(this)->SkillAttack(&m, 100, 100, true))
	{
		int pct = cpSK_GN_FIRE_EXPANSION_ACID->GetDestructionItemPercent(in_Data.skLevel);
		if (GetServerRandom(0, 20000) % 100 < pct)
		{
			CCharacterMgr::GetObj()->SendMsg((CCharacter*)NULL, in_cpTarget, CM_DAMAGE_WEAPON, 0, 0, 0, MSGpar::CVar());
			CCharacterMgr::GetObj()->SendMsg((CCharacter*)NULL, in_cpTarget, CM_DAMAGE_ARMOR, 0, 0, 0, MSGpar::CVar());
		}
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C65AD
// FUNCTION: fn_04753
CActor::SKILL_RETURN CPC::GN_FIRE_EXPANSION(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_GN_FIRE_EXPANSION* cpSK_GN_FIRE_EXPANSION = (SK_GN_FIRE_EXPANSION*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GN_FIRE_EXPANSION);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int lvl = in_Data.skLevel;
	if (SK_GN_FIRE_EXPANSION::NeedItemCount(lvl) > 0)
		this->ConsumeItemByUseSkill(SK_GN_FIRE_EXPANSION::NeedItemID(lvl), SK_GN_FIRE_EXPANSION::NeedItemCount(lvl), true);
	CSkill* sk = CCharacterMgr::GetObj()->GetSkill(SKID_GN_DEMONIC_FIRE, in_Data.xPos, in_Data.yPos, this->m_mapRes);
	if (sk)
	{
		switch (in_Data.skLevel)
		{
		case 1: GN_FIRE_EXPANSION_LEVEL1(this, sk); break;
		case 2: GN_FIRE_EXPANSION_LEVEL2(this, sk); break;
		case 3: GN_FIRE_EXPANSION_LEVEL3(this, sk); break;
		case 4: GN_FIRE_EXPANSION_LEVEL4(this, sk); break;
		case 5: GN_FIRE_EXPANSION_LEVEL5(this, sk); break;
		}
	}
	return SKILL_RETURN_SUCCESS;
}

// ---- GN_HELLS_PLANT ----
// OFFSET: 0x004C6D48
// FUNCTION: fn_04762
CActor::SKILL_RETURN CPC::GN_HELLS_PLANT(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_GN_HELLS_PLANT* cpSK_GN_HELLS_PLANT = (SK_GN_HELLS_PLANT*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GN_HELLS_PLANT);
	CSkill* skill = CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), in_Data.xPos, in_Data.yPos,
		this->GetMapRes(), 0xea, this->GetAccountID(), timeGetTime() + cpSK_GN_HELLS_PLANT->GetLifeTM(in_Data.skLevel), (short)in_Data.skLevel,
		(unsigned short)in_Data.SKID, 1, 0, 0, -1);
	if (!skill)
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, 0, USESKILL_FAIL);
		return SKILL_RETURN_FAIL_CONDITION;
	}
	m_InstantVar((CInstantVar::enumVAR)0x29, (int)m_InstantVar((CInstantVar::enumVAR)0x29) + 1);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(0x1be1, 1, true);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C6EA4
// FUNCTION: fn_04763
void CPC::GN_HELLS_PLANT_OnTouched(CCharacter* in_cpTarget, int in_SKLevel, int in_OwnerAID)
{
	static SK_GN_HELLS_PLANT* cpSK_GN_HELLS_PLANT = (SK_GN_HELLS_PLANT*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GN_HELLS_PLANT);
	int p3d = 0, p3e = 0;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, p3d);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, p3e);
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_GN_HELLS_PLANT_ATK;
	msg.msgtype = 1;
	msg.targetAID = in_cpTarget->GetAccountID();
	msg.m_HitCount = 1;
	msg.m_SKLevel = (unsigned short)in_SKLevel;
	msg.skLevel = (unsigned short)in_SKLevel;
	msg.m_Cell1 = (short)p3d;
	msg.m_Cell2 = (short)p3e;
	msg.actionType = ACTION_SKILL;
	msg.m_Flag = 0;
	int v0b = 0, v37 = 0;
	in_cpTarget->GetParameterValue(VAR_CLEVEL, v0b);
	this->GetParameterValue(VAR_JOBLEVEL, v37);
	const double cannibalize = max(1.0, 10.0 - m_pcSkill.GetSkillLevel(SKID_AM_CANNIBALIZE, 0));
	msg.par1 = (__int64)(this->GetIntValue() * 7 / 2 * (v37 / 4 + 0x12) * (5.0 / cannibalize) + v0b * in_SKLevel * 10);
	CActorFormula_CommonSupport support(this);
	msg.par1 = (__int64)(support.GetFinalDamageATKPercent_AfterApplyTargetMDEF(in_cpTarget, SKID_GN_HELLS_PLANT) * msg.par1 / 100.0);  // 0x9ba, not the attack's own 0x9bb
	if (this->SkillAttack(&msg, 100, 100, true))
	{
		SetHandicapState(HEALTH_BLOODING, in_cpTarget, cpSK_GN_HELLS_PLANT->GetBLOODINGpercent(in_SKLevel) * 10, 0, 0x4e20, 0, 0);
		SetHandicapState(BODY_STUN, in_cpTarget, cpSK_GN_HELLS_PLANT->GetSTUNpercent(in_SKLevel) * 10, 0, 0x4e20, 0, 0);
	}
	CCharacterMgr::GetObj()->SendMsg(this, in_OwnerAID, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
}

// ---- GN_MANDRAGORA ----
namespace
{
// Every valid target around the caster may lose SP, INT and get the EFST_MANDRAGORA state.
struct GN_MANDRAGORAoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	int m_SKLevel;
	int m_LifeTM;
	int m_SuccessPercent;
	int m_ReduceINT;
	int m_ReduceSP;
	// OFFSET: 0x004C58AE
	// FUNCTION: fn_04741
	virtual void operator()(CActor* in_cpActor) const
	{
		if (!in_cpActor->IsTarget(m_cpPC, 0) || m_cpPC == in_cpActor)
			return;
		int vInt = 0;
		int vStat = 0;
		in_cpActor->GetParameterValue(VAR_VIT, vInt);
		in_cpActor->GetParameterValue(VAR_LUK, vStat);
		double chance = max(10.0, (double)m_SuccessPercent - (double)(vStat + vInt) / 5.0);
		if (GetServerRandom(0, 20000) % 100 < (int)chance)
			in_cpActor->SetEffective(EFST_MANDRAGORA, m_LifeTM, m_SKLevel, m_ReduceINT, m_ReduceSP, 0);
	}
	GN_MANDRAGORAoperation(CPC* in_cpPC, int in_SKLevel, int in_SuccessPercent, int in_LifeTM, int in_ReduceINT, int in_ReduceSP)
		: m_cpPC(in_cpPC), m_SKLevel(in_SKLevel), m_LifeTM(in_LifeTM), m_SuccessPercent(in_SuccessPercent), m_ReduceINT(in_ReduceINT), m_ReduceSP(in_ReduceSP)
	{
	}
};
}  // namespace

// OFFSET: 0x004C7374
// FUNCTION: fn_04766
CActor::SKILL_RETURN CPC::GN_MANDRAGORA(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_GN_MANDRAGORA* cpSK_GN_MANDRAGORA = (SK_GN_MANDRAGORA*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GN_MANDRAGORA);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(0x1849, 1, true);
	const int x = m_pathInfo.m_moveInfo.xPos;
	const int y = m_pathInfo.m_moveInfo.yPos;
	SkillStuff::ForEachActor(
		SkillStuff::GetNeighborActorList(m_mapRes, x, y, cpSK_GN_MANDRAGORA->GetApplyRadiusRange(in_Data.skLevel)),
		GN_MANDRAGORAoperation(this, in_Data.skLevel, cpSK_GN_MANDRAGORA->GetApplySuccessPercent(in_Data.skLevel),
			cpSK_GN_MANDRAGORA->GetLifeTM(in_Data.skLevel), cpSK_GN_MANDRAGORA->GetReduceINTAmount(in_Data.skLevel),
			cpSK_GN_MANDRAGORA->GetReduceSPPercent(in_Data.skLevel)));
	return SKILL_RETURN_SUCCESS;
}

// ---- GN_CHANGEMATERIAL ----
// OFFSET: 0x004C5FCA
// FUNCTION: fn_04748
void CPC::GN_CHANGEMATERIAL_operation(bool in_IsCancel, const std::vector<std::pair<int, int> >& in_Materials)
{
	if (!in_IsCancel)
		m_pcitemInventoryMgr.ChangeMaterial(in_Materials);
	// ASB6 0x48127c: the state holds the item window and the use count
	if (this->GetEffective(EFST_GN_CHANGEMATERIAL_OPERATOR, 0) == 0)
	{
		this->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc3rd2_genetic.cpp", 1658, 4, timeGetTime());
		return;
	}
	this->ResetEffective(EFST_GN_CHANGEMATERIAL_OPERATOR, 0);
}

// OFFSET: 0x004C5F70
// FUNCTION: fn_04747
CActor::SKILL_RETURN CPC::GN_CHANGEMATERIAL(const MSG_TYPE_SKILLDATA& in_Data)
{
	this->ReduceSPByUseSkill(in_Data.spCost);
#pragma pack(push, 1)
	struct { unsigned short id; int val; } pkt = { 0 };
#pragma pack(pop)
	pkt.id = 0x7e3;
	pkt.val = 0;
	this->Send(6, (const char*)&pkt);
	this->SetEffective(EFST_GN_CHANGEMATERIAL_OPERATOR, 9999, 1, 0, 0, 0);
	return SKILL_RETURN_SUCCESS;
}

// ---- GN_MIX_COOKING ----
// the client's list of dishes (header 0x25a); the entries are item IDs
struct PACKET_ZC_MAKINGITEM_LIST
{
	short PacketType;
	short PacketLength;
};

// OFFSET: 0x004C76C6
// FUNCTION: fn_04768
void CPC::GN_MIX_COOKING_operation(int in_Choice)
{
	if (static_cast<int>(m_InstantVar((CInstantVar::enumVAR)0x34)) <= 0)
	{
		this->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc3rd2_genetic.cpp", 1713, 4, timeGetTime());
		return;
	}
	if (in_Choice > 0)
		m_pcitemInventoryMgr.GN_MIX_COOKING_operation(in_Choice);
	if (this->GetEffective(EFST_GN_MIX_COOKING_OPERATOR, 0) == 0)
	{
		this->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc3rd2_genetic.cpp", 1734, 4, timeGetTime());
		return;
	}
	this->ResetEffective(EFST_GN_MIX_COOKING_OPERATOR, 0);
}

// OFFSET: 0x004C74D0
// FUNCTION: fn_04767
CActor::SKILL_RETURN CPC::GN_MIX_COOKING(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_GN_MIX_COOKING* cpSK_GN_MIX_COOKING = (SK_GN_MIX_COOKING*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GN_MIX_COOKING);

	this->ReduceSPByUseSkill(in_Data.spCost);
	int factor = cpSK_GN_MIX_COOKING->GetMultiplyFactor(in_Data.skLevel);
	CVarLenPacketPtr<PACKET_ZC_MAKINGITEM_LIST, 0x2a> pkt;
	pkt->PacketType = HEADER_ZC_MAKINGITEM_LIST;
	unsigned short listType = 4;
	pkt.add((unsigned char*)&listType, 2);
	const CGenetic3rd2SkillDataMgr::MIXCOOKING_BOOK& book = InstanceCGenetic3rd2SkillDataMgr()->GetMixCookingBook();
	for (CGenetic3rd2SkillDataMgr::MIXCOOKING_BOOK::const_iterator it = book.begin(); it != book.end(); ++it)
	{
		const CGenetic3rd2SkillDataMgrStuff::lcMixCookingRecipe& recipe = it->second;
		IVItItem* item = m_pcitemInventoryMgr.SearchItemByID(0, (ITEMID)recipe.m_Manual.m_ID);
		if (!item || item->GetCount() < recipe.m_Manual.m_Cnt)
			continue;
		bool enough = true;
		for (std::vector<CGenetic3rd2SkillDataMgrStuff::lcItem>::const_iterator m = recipe.m_Materials.begin();
			m != recipe.m_Materials.end(); ++m)
		{
			IVItItem* mat = m_pcitemInventoryMgr.SearchItemByID(0, (ITEMID)m->m_ID);
			if (!mat || mat->GetCount() < m->m_Cnt * factor)
			{
				enough = false;
				break;
			}
		}
		ITEMID product = (ITEMID)recipe.m_Product.m_ID;
		if (enough)
			pkt.add((unsigned char*)&product, sizeof(product));
	}
	const unsigned int size = pkt.size();
	if (size > 6)
	{
		pkt->PacketLength = (short)size;
		this->Send((unsigned short)pkt->PacketLength, pkt);
		this->SetEffective(EFST_GN_MIX_COOKING_OPERATOR, 9999, in_Data.skLevel, 0, 0, 0);
	}
	else
	{
		m_InstantVar((CInstantVar::enumVAR)0x34, 0);
		SendPacket_ZC_MSG_SKILL(this, SKID_GN_MIX_COOKING, MSI_SKILL_MATERIAL_FAIL);
	}
	return SKILL_RETURN_SUCCESS;
}

// ---- GN_MAKEBOMB ----

// OFFSET: 0x004C72E7
// FUNCTION: fn_04765
void CPC::GN_MAKEBOMB_operation(int in_Choice)
{
	if ((int)m_InstantVar((CInstantVar::enumVAR)0x35) <= 0)
	{
		this->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc3rd2_genetic.cpp", 1810, 4, timeGetTime());
		return;
	}
	if (in_Choice > 0)
		m_pcitemInventoryMgr.GN_MAKEBOMB_operation(in_Choice);
	if (this->GetEffective(EFST_GN_MAKEBOMB_OPERATOR, 0) == 0)
	{
		this->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc3rd2_genetic.cpp", 1831, 4, timeGetTime());
		return;
	}
	this->ResetEffective(EFST_GN_MAKEBOMB_OPERATOR, 0);
}

// OFFSET: 0x004C70F1
// FUNCTION: fn_04764
CActor::SKILL_RETURN CPC::GN_MAKEBOMB(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_GN_MAKEBOMB* cpSK_GN_MAKEBOMB = (SK_GN_MAKEBOMB*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GN_MAKEBOMB);

	this->ReduceSPByUseSkill(in_Data.spCost);
	int factor = cpSK_GN_MAKEBOMB->GetMultiplyFactor(in_Data.skLevel);
	CVarLenPacketPtr<PACKET_ZC_MAKINGITEM_LIST, 0x16> pkt;
	pkt->PacketType = HEADER_ZC_MAKINGITEM_LIST;
	unsigned short listType = 5;
	pkt.add((unsigned char*)&listType, 2);
	const CGenetic3rd2SkillDataMgr::BOMB_BOOK& book = InstanceCGenetic3rd2SkillDataMgr()->GetBombBook();
	for (CGenetic3rd2SkillDataMgr::BOMB_BOOK::const_iterator it = book.begin(); it != book.end(); ++it)
	{
		const CGenetic3rd2SkillDataMgrStuff::lcBombRecipe& recipe = it->second;
		IVItItem* item = m_pcitemInventoryMgr.SearchItemByID(0, (ITEMID)recipe.m_Manual.m_ID);
		if (!item || item->GetCount() < recipe.m_Manual.m_Cnt)
			continue;
		bool enough = true;
		for (std::vector<CGenetic3rd2SkillDataMgrStuff::lcItem>::const_iterator m = recipe.m_Materials.begin();
			m != recipe.m_Materials.end(); ++m)
		{
			IVItItem* mat = m_pcitemInventoryMgr.SearchItemByID(0, (ITEMID)m->m_ID);
			if (!mat || mat->GetCount() < m->m_Cnt * factor)
			{
				enough = false;
				break;
			}
		}
		ITEMID product = (ITEMID)recipe.m_Product.m_ID;
		if (enough)
			pkt.add((unsigned char*)&product, sizeof(product));
	}
	const unsigned int size = pkt.size();
	if (size > 6)
	{
		pkt->PacketLength = (short)size;
		this->Send((unsigned short)pkt->PacketLength, pkt);
		this->SetEffective(EFST_GN_MAKEBOMB_OPERATOR, 9999, in_Data.skLevel, 0, 0, 0);
	}
	else
	{
		m_InstantVar((CInstantVar::enumVAR)0x35, 0);
		SendPacket_ZC_MSG_SKILL(this, SKID_GN_MAKEBOMB, MSI_SKILL_MATERIAL_FAIL);
	}
	return SKILL_RETURN_SUCCESS;
}

// ---- GN_S_PHARMACY ----

// OFFSET: 0x004C7E63
// FUNCTION: fn_04773
void CPC::GN_S_PHARMACY_operation(int in_Choice)
{
	if ((int)m_InstantVar((CInstantVar::enumVAR)0x36) <= 0)
	{
		this->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc3rd2_genetic.cpp", 1906, 4, timeGetTime());
		return;
	}
	if (in_Choice > 0)
		m_pcitemInventoryMgr.GN_S_PHARMACY_operation(in_Choice);
	if (this->GetEffective(EFST_GN_S_PHARMACY_OPERATOR, 0) == 0)
	{
		this->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc3rd2_genetic.cpp", 1926, 4, timeGetTime());
		return;
	}
	this->ResetEffective(EFST_GN_S_PHARMACY_OPERATOR, 0);
}

// OFFSET: 0x004C7C8A
// FUNCTION: fn_04772
CActor::SKILL_RETURN CPC::GN_S_PHARMACY(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_GN_S_PHARMACY* cpSK_GN_S_PHARMACY = (SK_GN_S_PHARMACY*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GN_S_PHARMACY);

	this->ReduceSPByUseSkill(in_Data.spCost);
	CVarLenPacketPtr<PACKET_ZC_MAKINGITEM_LIST, 0x2a> pkt;
	pkt->PacketType = HEADER_ZC_MAKINGITEM_LIST;
	unsigned short listType = 6;
	pkt.add((unsigned char*)&listType, 2);
	const CGenetic3rd2SkillDataMgr::PHARMACY_BOOK& book = InstanceCGenetic3rd2SkillDataMgr()->GetPharmacyBook();
	for (CGenetic3rd2SkillDataMgr::PHARMACY_BOOK::const_iterator it = book.begin(); it != book.end(); ++it)
	{
		const CGenetic3rd2SkillDataMgrStuff::lcPharmacyRecipe& recipe = it->second;
		IVItItem* item = m_pcitemInventoryMgr.SearchItemByID(0, (ITEMID)recipe.m_Manual.m_ID);
		if (!item || item->GetCount() < recipe.m_Manual.m_Cnt)
			continue;
		bool enough = true;
		for (std::vector<CGenetic3rd2SkillDataMgrStuff::lcItem>::const_iterator m = recipe.m_Materials.begin();
			m != recipe.m_Materials.end(); ++m)
		{
			IVItItem* mat = m_pcitemInventoryMgr.SearchItemByID(0, (ITEMID)m->m_ID);
			if (!mat || mat->GetCount() < m->m_Cnt)
			{
				enough = false;
				break;
			}
		}
		ITEMID product = (ITEMID)recipe.m_Product.m_ID;
		if (enough)
			pkt.add((unsigned char*)&product, sizeof(product));
	}
	const unsigned int size = pkt.size();
	if (size > 6)
	{
		pkt->PacketLength = (short)size;
		this->Send((unsigned short)pkt->PacketLength, pkt);
		this->SetEffective(EFST_GN_S_PHARMACY_OPERATOR, 9999, in_Data.skLevel, 0, 0, 0);
	}
	else
	{
		m_InstantVar((CInstantVar::enumVAR)0x36, 0);
		SendPacket_ZC_MSG_SKILL(this, SKID_GN_S_PHARMACY, MSI_SKILL_MATERIAL_FAIL);
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C7753
// FUNCTION: fn_04769
CActor::SKILL_RETURN CPC::GN_SLINGITEM(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	this->ReduceSPByUseSkill(in_Data.spCost);
	IVItItem* arrow = m_pcitemInventoryMgr.GetEquipedArrow();
	if (!arrow)
		return SKILL_RETURN_FAIL_CONDITION;
	switch ((int)arrow->GetID())
	{
	case 0x33cc:
	case 0x33cd:
	case 0x33ce:
	case 0x33cf:
	case 0x33d0:
	case 0x33d1:
	case 0x33d2:
	case 0x33d3:
	case 0x33d4:
	case 0x33ea:
		if (!this->IsTarget(in_cpTarget, 0))
		{
			this->NotifyUseSkill(SKID_GN_SLINGITEM, in_cpTarget->GetAccountID(), this->GetAccountID(), in_Data.skLevel, false);
			return SKILL_RETURN_FAIL_CONDITION;
		}
		break;
	}
	if (in_cpTarget->IsActor())
		CGeneticSlingItemMgr::GetObj()->OnThrow(arrow->GetID(), this, (CActor*)in_cpTarget);
	this->NotifyUseSkill(SKID_GN_SLINGITEM, in_cpTarget->GetAccountID(), this->GetAccountID(), in_Data.skLevel, true);
	m_pcBattle.CheckConsumedArrow(this->ConsumeEquipedArrow(1));  // 0x4c7815: the last thing, as the item goes with its last piece
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C7834
// FUNCTION: fn_04770
CActor::SKILL_RETURN CPC::GN_SLINGITEM_RANGEMELEEATK(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg, int in_Percent)
{
	const MSGpar::INTS sling = MSGpar::GetInts(in_Percent);
	const int percent = sling.first;
	const int itemID = sling.second;
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_GN_SLINGITEM_RANGEMELEEATK;
	msg.targetAID = in_cpTarget->GetAccountID();
	msg.m_HitCount = 1;
	msg.actionType = ACTION_SKILL;
	msg.m_SKLevel = in_Msg.skLevel;
	msg.skLevel = in_Msg.skLevel;
	msg.m_Cell1 = in_Msg.m_Cell1;
	msg.m_Cell2 = in_Msg.m_Cell2;
	CActor::SKILL_RETURN result;
	if (static_cast<CActor*>(this)->SkillAttack(&msg, percent, 100, true))
	{
		if (itemID == 0x33d0)
		{
			int dex = 0;
			int level = 0;
			int jobLevel = 0;
			GetParameterValue(VAR_DEX, dex);
			GetParameterValue(VAR_CLEVEL, level);
			GetParameterValue(VAR_JOBLEVEL, jobLevel);
			int targetLevel = 0;
			int targetAgi = 0;
			int targetLuk = 0;
			in_cpTarget->GetParameterValue(VAR_CLEVEL, targetLevel);
			in_cpTarget->GetParameterValue(VAR_AGI, targetAgi);
			in_cpTarget->GetParameterValue(VAR_LUK, targetLuk);
			int chance = dex / 6 - targetAgi / 4 - targetLuk / 5 - targetLevel + jobLevel + level;
			if (chance < 7)
				chance = 7;
			if (GetServerRandom(0, 20000) % 100 < chance)
				in_cpTarget->SetEffective(EFST_BANANA_BOMB_SITDOWN_POSTDELAY, 1000, (jobLevel / 4) * 1000, 0, 0, 0);
			in_cpTarget->SetEffective(EFST_BANANA_BOMB, 77000, 1, 0, 0, 0);
		}
		if (itemID == 0x33cd)
		{
			int level = 0;
			int jobLevel = 0;
			GetParameterValue(VAR_CLEVEL, level);
			GetParameterValue(VAR_JOBLEVEL, jobLevel);
			{
				CITZMsg command(0, SF_Condition);
				command.m_pad0 = 3;
				command.m_statusID = jobLevel / 3;
				command.m_amount = (jobLevel / 2 + 5) * 10;
				CCharacterMgr::GetObj()->SendCommand(in_cpTarget->GetAccountID(), &command);
			}
			{
				CITZMsg command(0, SF_Condition);
				command.m_pad0 = 0xc;
				command.m_statusID = jobLevel / 3 + level / 4;
				command.m_amount = (jobLevel / 2 + 3) * 10;
				CCharacterMgr::GetObj()->SendCommand(in_cpTarget->GetAccountID(), &command);
			}
		}
		if (itemID == 0x33ce)
		{
			int level = 0;
			int jobLevel = 0;
			GetParameterValue(VAR_CLEVEL, level);
			GetParameterValue(VAR_JOBLEVEL, jobLevel);
			in_cpTarget->SetEffective(EFST_MELON_BOMB, (level / 4) * 1000, 1, -20 - jobLevel, -10 - jobLevel / 2, 0);
		}
		result = SKILL_RETURN_SUCCESS;
	}
	else
	{
		result = SKILL_RETURN_FAIL;
	}
	return result;
}
