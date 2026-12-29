// PC2rd2_Monk.obj: the Monk's Triple Attack, Extremity Fist and Body Relocation (base build PDB; the MO_ functions
// are not in the 2005 reference, so the logic is read from the cut). The three are private (AAE) in the base. The
// base compiles them with LTCG register conventions (this in esi or ebx); the C++ signatures are the mangled ones.
#include "../shared/AegisChanges.h"
#include "../../common/packet.h"
#include "GameNames.h"
#include "PC.h"
#include "ActorFormula_CommonSupport.h"
#include "SkillID.h"
#include "CharacterMgr.h"
#include "MapRes.h"
#include "PosInfo.h"
#include "CITP.h"
#include "SKILLATTACK_MSG.h"
#include "MSG_TYPE.h"
#include "ZoneEnums.h"

// the eight-way direction code from a position step (the base inlines it into MO_EXTREMITYFIST)
static __forceinline int AegisMonkDirection(int dx, int dy)
{
	if (dx == 0)
		return dy >= 0 ? 4 : 0;
	if (dx > 0)
	{
		if (dy < 0)
			return 1;
		return dy == 0 ? 2 : 3;
	}
	if (dy < 0)
		return 7;
	return dy == 0 ? 6 : 5;
}

#pragma pack(push, 1)
struct PACKET_ZC_COMBODELAY
{
	short PacketType;
	unsigned long AID;
	unsigned long delayTime;
};
#pragma pack(pop)

// OFFSET: 0x004B88DF
// FUNCTION: fn_04549
void CPC::MO_TRIPLEATTACK(int in_TargetAID, SKILLATTACK_MSG& in_msg, MSG_TYPE4_FIVEDWORD* in_data)
{
	CITP* weapon = GetITPEquipedWeapon();
	if (weapon != NULL && (8 == (short)weapon->GetType() || 15 == (short)weapon->GetType()))
		m_pcBattle.CheckConsumedArrow(ConsumeEquipedArrow(3));

	int agi;
	int dex;
	GetParameterValue(VAR_AGI, agi);
	GetParameterValue(VAR_DEX, dex);
	int time = ((250 - agi) * 2 - dex) * 2;

	PACKET_ZC_COMBODELAY packet;
	packet.PacketType = HEADER_ZC_COMBODELAY;
	packet.AID = GetAccountID();
	packet.delayTime = time;
	bool chain = false;
	if (m_pcSkill.GetSkillLevel(SKID_MO_CHAINCOMBO, 0) != 0)
		chain = true;
	if (m_pcSkill.GetSkillLevel(SKID_SR_DRAGONCOMBO, 0) != 0)
	{
		chain = true;
		m_pcSkill.NotifySkillInfo_FakeType(SKID_SR_DRAGONCOMBO, 4);
	}
	if (chain == true)
	{
		SetEffective(EFST_COMBOATTACK, time, in_data->data2 + 100, 0, 0, 0);
		SetTargetAID(in_TargetAID);
		packet.delayTime += 300;
	}
	else
	{
		SetEffective(EFST_COMBOATTACK, time, 100, 0, 0, 0);
	}
	Send(sizeof(packet), (char*)&packet);
	MultiCast((char*)&packet, sizeof(packet));
	in_msg.m_Flag = 1;
	SkillAttack(&in_msg, in_data->data1, 100, false);  // the cut passes data1 as the percent and false as silence
}

// OFFSET: 0x004B84CA
// FUNCTION: fn_04547
int CPC::MO_EXTREMITYFIST(CCharacter* in_cpTarget, int in_SKLevel, int in_HitCount, int in_Bonus)
{
	CCharacter* target = in_cpTarget;
	int comboState = GetEffective(EFST_COMBOATTACK, 0);
	if (comboState == 4 || comboState == 6)
	{
		target = CCharacterMgr::GetObj()->FindCharacter(GetTargetAID(), 4);
		if (target == NULL)
			return 0;
		ResetEffective(EFST_COMBOATTACK, 0);
	}
	else
	{
		int blade = GetEffective(EFST_BLADESTOP, 0);
		if (blade > 0)
		{
			if (blade != target->GetAccountID())
				return 0;
			ResetEffective(EFST_BLADESTOP, 0);
		}
	}

	SKILLATTACK_MSG msg;
	msg.SKID = SKID_MO_EXTREMITYFIST;
	msg.targetAID = target->GetAccountID();
	msg.m_HitCount = (short)in_HitCount;
	msg.m_SKLevel = (short)in_SKLevel;
	msg.skLevel = (short)in_SKLevel;
	msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
	msg.actionType = ACTION_SKILL;
	int sp = 0;
	GetParameterValue(VAR_SP, sp);
	const __int64 power = GetNormalAttackPower(target, 1, SKID_MO_EXTREMITYFIST, 0, 0, 0);
	msg.par1 = power * 8 + in_Bonus + sp * power * 10 / 100;
	if (m_pcSkill.GetNumOfSpirits() >= 6)
		msg.par1 *= 2;
	CActorFormula_CommonSupport formula(this);
	msg.par1 = (__int64)((double)(formula.GetFinalDamageATKPercent_AfterApplyTargetMDEF(target, SKID_MO_EXTREMITYFIST) * msg.par1) / 100.0);
	msg.par1 -= GetModifiedTargetTotalDEF(target);
	msg.msgtype = 1;
	int result = SkillAttack(&msg, 100, 100, 0);

	UpdateParameterValue(VAR_SP, -sp);
	ResetEffective(EFST_EXPLOSIONSPIRITS, 0);
	SetEffective(EFST_EXTREMITYFIST, 3000, 1, 0, 0, 0);
	m_pcSkill.ResetSpirits();

	{
	int tx = 0;
	int ty = 0;
	target->GetParameterValue(VAR_CURXPOS, tx);
	target->GetParameterValue(VAR_CURYPOS, ty);
	int xPos = m_pathInfo.m_moveInfo.xPos;
	int dx = tx - xPos;
	int yPos = m_pathInfo.m_moveInfo.yPos;
	int dy = ty - yPos;
	int dir = AegisMonkDirection(dx, dy);
	PosInfo pos = { 0 };
	GetPushedPosition2(xPos, yPos, dir, 3, pos);
	CCharacterMgr::GetObj()->SendMsg(this, this, CM_MOVE_STOP, pos.x, pos.y, 3, MSGpar::CVar());
	}
	return result;
}

// 0x4b840c: the SP only when the way is free; the player looks where the client says
// OFFSET: 0x004B840C
// FUNCTION: fn_04546
void CPC::MO_BODYRELOCATION(int in_SPCost, int in_xPos, int in_yPos, int in_Dir)
{
	if (!m_mapRes->IsDirectPath2(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, in_xPos, in_yPos, 1))
	{
		SkillUseAck(SKID_MO_BODYRELOCATION, 0, false, USESKILL_FAIL_POS);
		return;
	}
	ReduceSPByUseSkill(in_SPCost);
	if ((unsigned int)in_Dir <= 7)
	{
		OnMoveFast(in_xPos, in_yPos, in_Dir);
		SetEffective(EFST_NOT_EXTREMITYFIST, 2000, 1, 0, 0, 0);
		if (GetEffective(EFST_EXPLOSIONSPIRITS, 0) == 0)
			m_pcSkill.MinusSpirits(1);
	}
	else
	{
		AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc2rd2_monk.cpp", 397, 4, timeGetTime());
	}
}
