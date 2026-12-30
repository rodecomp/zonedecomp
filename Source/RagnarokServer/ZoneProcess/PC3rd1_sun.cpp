// PC3rd1_sun.obj: the Rune Knight's, Ranger's, Guillotine Cross's and Mechanic's skills (base build PDB).
// OnThirdJobSkillOperateToCharacter and the other PCThirdJob.obj dispatchers call them. The cpSK_ pointers the base
// build keeps as named globals (the SkillTypeInfo3rd1_ units read them) are globals here, set once by a guarded static
// the way the base sets them; the others are function-local statics in the base too.
#include "AegisChanges.h"
#include "GameNames.h"
#include "PC.h"
#include "TestTrace.h"
#include "NPC.h"
#include "CharacterMgr.h"
#include "MapRes.h"
#include "SectionMgr.h"
#include "MSGpar.h"
#include "PosInfo.h"
#include "ITP.h"
#include "IVItItem.h"
#include "EFFECTIVE_INFO.h"
#include "EStateTypeInfo.h"
#include "EStateTypeInfoMgr.h"
#include "NewPoisonItemInfo.h"
#include "SkillID.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfo2.h"
#include "SkillTypeInfoMgr.h"
#include "SKILLATTACK_MSG.h"
#include "MSG_TYPE.h"
#include "Skills/SK_NC_FAW.h"
#include "ZoneEnums.h"
#include "ZoneProcessStuff.h"
#include "ZoneSkillGroupUniqueIDGenerator.h"
#include "CInstantVar.h"
#include "PC3rd2_WandererMinstrel.h"  // PAR_SEGREATE_INT_HIGH
#include "Skills/SK_RK_ABUNDANCE.h"
#include "Skills/SK_GC_CROSSIMPACT.h"
#include "Skills/SK_GC_VENOMIMPRESS.h"
#include "Skills/SK_GC_POISONINGWEAPON.h"
#include "Skills/SK_GC_WEAPONBLOCKING.h"
#include "Skills/SK_GC_WEAPONCRUSH.h"
#include "Skills/SK_GC_VENOMPRESSURE.h"
#include "Skills/SK_GC_POISONSMOKE.h"
#include "Skills/SK_NC_ACCELERATION.h"
#include "Skills/SK_NC_ANALYZE.h"
#include "Skills/SK_NC_AXEBOOMERANG.h"
#include "Skills/SK_NC_AXETORNADO.h"
#include "Skills/SK_NC_BOOSTKNUCKLE.h"
#include "Skills/SK_NC_EMERGENCYCOOL.h"
#include "Skills/SK_NC_PILEBUNKER.h"
#include "Skills/SK_NC_POWERSWING.h"
#include "Skills/SK_NC_REPAIR.h"
#include "Skills/SK_NC_SELFDESTRUCTION.h"
#include "Skills/SK_NC_VULCANARM.h"
#include "Skills/SK_RA_AIMEDBOLT.h"
#include "Skills/SK_RA_FEARBREEZE.h"
#include "Skills/SK_RA_SENSITIVEKEEN.h"
#include "PartyBookingPacket.h"
#include <windows.h>
#include <mmsystem.h>
#include <list>
#include <map>
#include <vector>
#include "Skills/SK_RK_FIGHTINGSPIRIT.h"
#include "CVarLenPacketPtr.h"

struct PACKET_ZC_MAKINGARROW_LIST  // 0x1ad: the item IDs follow
{
	short PacketType;
	unsigned short PacketLength;
};

namespace SkillStuff
{
const std::vector<CActor*> GetNeighborActorList(CMapRes* in_cpMapRes, int in_xPos, int in_yPos, int in_Range);
}

// Rune Knight

// OFFSET: 0x004C2469
// FUNCTION: fn_04696
CActor::SKILL_RETURN CPC::RK_VITALITYACTIVATION(MSG_TYPE_SKILLDATA* in_pData)
{
	static CSkillTypeInfo2* skillTypeInfo = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RK_VITALITYACTIVATION);
	STRUCT_SK_INTVALUE* data1 = (STRUCT_SK_INTVALUE*)skillTypeInfo->GetInfo(10009);
	const int lifeTM = (data1)->value.GetValue(in_pData->skLevel - 1);
	this->SetEffective(EFST_VITALITYACTIVATION, lifeTM, 1, 0, 0, 1);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C232A
// FUNCTION: fn_04695
CActor::SKILL_RETURN CPC::RK_STORMBLAST(MSG_TYPE_SKILLDATA* in_pData)
{
	static CSkillTypeInfo2* skillTypeInfo = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RK_STORMBLAST);
	int xPos, yPos;
	this->GetParameterValue(VAR_CURXPOS, xPos);
	this->GetParameterValue(VAR_CURYPOS, yPos);
	int damage = (m_pcSkill.GetSkillLevel(SKID_RK_RUNEMASTERY, 0) + this->GetStrValue() / 8) * 100;
	const STRUCT_SK_INTVALUE* rangeTbl = (const STRUCT_SK_INTVALUE*)skillTypeInfo->GetInfo(10009);
	int range = (rangeTbl)->value.GetValue(in_pData->skLevel - 1);
	this->Broadcast_ZC_NOTIFY_SKILL2(this->GetAccountID(), (unsigned short)in_pData->SKID, in_pData->skLevel);
	MSG_TYPE2_THREEDWORD par(in_pData->SKID, in_pData->skLevel, 0);  // SplashAttack reads all three
	this->SplashAttack(damage, (short)xPos, (short)yPos, 1, 3, 3, this->GetAccountID(), &par, range, 1);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004BF34B
// FUNCTION: fn_04649
CActor::SKILL_RETURN CPC::RK_FIGHTINGSPIRIT(MSG_TYPE_SKILLDATA* in_pData)
{
	static CSkillTypeInfo2* skillTypeInfo = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RK_FIGHTINGSPIRIT);
	int count = 0;
	std::list<CCharacter*> members;
	for (std::list<unsigned long>::iterator it = m_groupMember.begin(); it != m_groupMember.end(); ++it)
	{
		CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(*it, PC_TYPE);
		if (ch != NULL && ch->m_mapRes == m_mapRes)
		{
			++count;
			members.push_back(ch);
		}
	}

	if (members.size() == 0)
		members.push_back(this);
	int lifeTM = ((SK_RK_FIGHTINGSPIRIT*)skillTypeInfo)->GetLifeTM(in_pData->skLevel);
	int atk = ((int)members.size() + 10) * 7;
	int aspd = m_pcSkill.GetSkillLevel(SKID_RK_RUNEMASTERY, 0) * 4 / 10;
	this->SetEffective(EFST_FIGHTINGSPIRIT, lifeTM, 1, atk, aspd, 1);
	for (std::list<CCharacter*>::iterator it = members.begin(); it != members.end(); ++it)
	{
		CCharacter* ch = *it;
		if (ch != this)
			ch->SetEffective(EFST_FIGHTINGSPIRIT, lifeTM, 1, atk / 2, 0, 1);
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C203D
// FUNCTION: fn_04693
CActor::SKILL_RETURN CPC::RK_ABUNDANCE(MSG_TYPE_SKILLDATA* in_pData)
{
	static SK_RK_ABUNDANCE* cpRK_ABUNDANCE = (SK_RK_ABUNDANCE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RK_ABUNDANCE);
	static STRUCT_SK_INTVALUE* data1 = (STRUCT_SK_INTVALUE*)cpRK_ABUNDANCE->GetInfo(10009);
	const int lifeTM = (data1)->value.GetValue(in_pData->skLevel - 1);
	this->SetEffective(EFST_ABUNDANCE, lifeTM, 60, 0, 0, 1);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C2133
// FUNCTION: fn_04694
CActor::SKILL_RETURN CPC::RK_PHANTOMTHRUST(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData)
{
	static CSkillTypeInfo2* skillTypeInfo = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RK_PHANTOMTHRUST);
	if (!this->IsRightWeaponItemClass(4, 5, 24))  // a spear
	{
		this->SkillUseAck((unsigned short)in_pData->SKID, 0, false, USESKILL_FAIL_THIS_WEAPON);
		return SKILL_RETURN_FAIL_CONDITION;
	}

	bool isAttack = true;
	if (in_cpTarget->GetType() == PC_TYPE)
	{
		if (this->IsMyPartyMember(in_cpTarget->GetAccountID()))
			isAttack = false;
		else if (this->IsItPossible(0) != 1)  // 0x4c21bf: where players may fight, a stranger is pulled and hit
		{
			this->SkillUseAck((unsigned short)in_pData->SKID, 0, false, USESKILL_FAIL);
			return SKILL_RETURN_FAIL_CONDITION;
		}
	}
	if (isAttack)
	{
		SKILLATTACK_MSG msg;
		msg.SKID = (unsigned short)in_pData->SKID;
		msg.targetAID = in_cpTarget->GetAccountID();
		msg.m_SKLevel = (short)in_pData->skLevel;
		msg.skLevel = (short)in_pData->skLevel;
		msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
		msg.actionType = ACTION_SKILL;
		msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
		
		const unsigned short mastery = m_pcSkill.GetSkillLevel(SKID_KN_SPEARMASTERY, 0);
		int percent = (in_pData->skLevel * 5 + (short)mastery) * 10;
		percent = (int)((float)percent * m_characterInfo.clevel / AEGIS_F7(150.0));
		this->SkillAttack(&msg, percent, 100, false);
	}

	this->ReduceSPByUseSkill(in_pData->spCost);
	PosInfo pos;
	pos.x = m_pathInfo.m_moveInfo.xPos;
	pos.y = m_pathInfo.m_moveInfo.yPos;
	PosInfo targetPos;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, targetPos.x);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, targetPos.y);
	int dir = this->GetDirection(pos, targetPos);
	PosInfo dest;
	this->GetForwardPosition(pos.x, pos.y, dir, 1, dest);
	CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_MOVE_STOP, dest.x, dest.y, 1, MSGpar::CVar());
	return SKILL_RETURN_SUCCESS;
}

// Ranger

namespace SkillStuff
{
// the functor the skills hand to an area; the 2013 RTTI names it as the base of every *operation
struct Operation_BT
{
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

struct RA_ARROWSTORMoperation : public SkillStuff::Operation_BT
{
	virtual void operator()(CActor* in_cpActor) const
	{
		if (m_cpPlayer == in_cpActor || !in_cpActor->IsTarget(m_cpPlayer, 0))
			return;

		SKILLATTACK_MSG msg;
		msg.SKID = SKID_RA_ARROWSTORM;
		msg.targetAID = in_cpActor->GetAccountID();
		msg.actionType = ACTION_SPLASH;
		msg.m_SKLevel = (short)m_SKLevel;
		msg.skLevel = (short)m_SKLevel;
		msg.m_HitCount = 3;
		msg.m_Cell1 = m_xPos;
		msg.m_Cell2 = m_yPos;
		msg.m_Flag = 1;
		static_cast<CActor*>(m_cpPlayer)->SkillAttack(&msg, m_Percent, 100, false);
	}
	RA_ARROWSTORMoperation(CPC* in_cpPlayer, int in_SKLevel, int in_Percent, int in_xPos, int in_yPos)
		: m_cpPlayer(in_cpPlayer), m_SKLevel(in_SKLevel), m_Percent(in_Percent), m_xPos((short)in_xPos),
		  m_yPos((short)in_yPos)
	{
	}
private:
	CPC* m_cpPlayer;
	int m_SKLevel;
	int m_Percent;
	short m_xPos;
	short m_yPos;
};

}  // namespace


// The original reads the count from the data section (0x7b1790); the name is ours
short g_arrowStormArrowCount = 10;

// OFFSET: 0x004C16D7
// FUNCTION: fn_04684
CActor::SKILL_RETURN CPC::RA_ARROWSTORM(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData)
{
	static CSkillTypeInfo2* skillTypeInfo = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RA_ARROWSTORM);
	this->ReduceSPByUseSkill(in_pData->spCost);
	int xPos, yPos;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, xPos);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, yPos);
	int range = skillTypeInfo->GetData(10009, in_pData->skLevel);
	int percent = in_pData->skLevel * 80 + 1000;
	percent = (int)((float)percent * ((float)m_characterInfo.clevel / 100.0f));
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpTarget->m_mapRes, xPos, yPos, range),
		RA_ARROWSTORMoperation(this, in_pData->skLevel, percent, xPos, yPos));
	m_pcBattle.CheckConsumedArrow(this->ConsumeEquipedArrow(g_arrowStormArrowCount));
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C191B
// FUNCTION: fn_04686
int CPC::RA_FEARBREEZE_AttackCount(int in_ArrowCount)
{
	static CSkillTypeInfo2* skillTypeInfo = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RA_FEARBREEZE);
	int level = this->GetEffective(EFST_FEARBREEZE, 0);
	if (level == 0)
		return 0;


	STRUCT_SK_INTVALUE* maxCount = (STRUCT_SK_INTVALUE*)skillTypeInfo->GetInfo(10010);
	STRUCT_SK_INTVALUE* percent = (STRUCT_SK_INTVALUE*)skillTypeInfo->GetInfo(10028);
	STRUCT_SK_INTVALUE* countPercent = (STRUCT_SK_INTVALUE*)skillTypeInfo->GetInfo(10029);
	int r = GetServerRandom(0, 20000) % 100;
	if (r < (percent)->value.GetValue(level - 1))
	{
		int sum = 0;
		for (int n = (maxCount)->value.GetValue(level - 1); n >= 2; --n)
		{
			sum += (countPercent)->value.GetValue(n - 1);
			if (r < sum && in_ArrowCount > n)
				return n;
		}
	}
	return 0;
}

// OFFSET: 0x004C1F79
// FUNCTION: fn_04692
CActor::SKILL_RETURN CPC::RA_WUGRIDER(MSG_TYPE_SKILLDATA* in_pData)
{
	if (this->GetEffectState() & EFFECTSTATE_WUGRIDER)  // riding the warg
	{
		this->SetEffectState(EFFECTSTATE_WUG);
		this->ResetEffectState(EFFECTSTATE_WUGRIDER);
		this->ResetEffective(EFST_WUGRIDER, 0);
	}
	else if (!(this->GetEffectState() & EFFECTSTATE_WUG))  // no warg
	{
		this->SkillUseAck((unsigned short)in_pData->SKID, 0, false, USESKILL_FAIL);
		return SKILL_RETURN_FAIL_CONDITION;
	}
	else
	{
		this->ResetEffectState(EFFECTSTATE_WUG);
		this->SetEffectState(EFFECTSTATE_WUGRIDER);
		this->SetEffective(EFST_WUGRIDER, 9999, (in_pData->skLevel + 3) * 5, 0, 0, 0);
	}
	this->ReduceSPByUseSkill(in_pData->spCost);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C1D78
// FUNCTION: fn_04689
CActor::SKILL_RETURN CPC::RA_WUGDASH(MSG_TYPE_SKILLDATA* in_pData)
{
	this->ReduceSPByUseSkill(in_pData->spCost);
	if (this->GetEffective(EFST_WUGDASH, 0))
	{
		this->ResetEffective(EFST_WUGDASH, 1);
		CCharacterMgr::GetObj()->SendMsg(this, this, CM_MOVE_STOP, m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, 1,
			MSGpar::CVar());
	}
	else
	{
		int xPos = m_pathInfo.m_moveInfo.xPos;
		int yPos = m_pathInfo.m_moveInfo.yPos;
		if (this->MoveForward(m_characterInfo.accountID, xPos, yPos, (int)m_pathInfo.m_moveInfo.dir, 1, 0))
			this->SetEffective(EFST_WUGDASH, 9999, 1, 0, 0, 0);
		else
			CCharacterMgr::GetObj()->SendMsg(this, this, CM_MOVE_STOP, m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, 1,
				MSGpar::CVar());
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C1E29
// FUNCTION: fn_04690
void CPC::RA_WUGDASH_EFFECT()
{
	static CSkillTypeInfo2* skillTypeInfo = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RA_WUGDASH);
	this->Broadcast_ZC_NOTIFY_SKILL2(this->GetAccountID(), SKID_RA_WUGDASH, 1);
	int percent = skillTypeInfo->GetATKPercent(1);
	EFFECTIVE_INFO* info = this->GetEffectiveInfo(EFST_DANCE_WITH_WUG);
	if (info != NULL)
	{
		const int plusPercent = info->val[0];
		int count = PAR_SEGREATE_INT_HIGH(info->val[1]);
		if (count > 7)
			count = 7;
		percent += count * plusPercent * 10;
	}
	MSG_TYPE2_THREEDWORD par(SKID_RA_WUGDASH, 1, 0);  // SplashAttack reads all three
	this->SplashAttack(percent, (short)m_pathInfo.m_moveInfo.xPos, (short)m_pathInfo.m_moveInfo.yPos, 0, 1, 3,
		this->GetAccountID(), &par, 0, 1);
}

// OFFSET: 0x004C03DE
// FUNCTION: fn_04667
CCharacter* CPC::GetCharacterInPos(int in_xPos, int in_yPos)
{
	if (!m_mapRes->IsMovableCell(in_xPos, in_yPos))
		return NULL;

	std::vector<CCharacter*>* section = m_mapRes->GetSectionByCellPos(in_xPos, in_yPos);
	if (section == NULL)
		return NULL;

	unsigned long myAID = this->GetAccountID();
	for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end(); ++it)
	{
		CCharacter* character = *it;
		if (character == NULL)
			continue;
		if (myAID == character->GetAccountID())
			continue;

		int type = character->GetType();
		if (type == PC_TYPE)
		{
			CPC* pc = static_cast<CPC*>(character);
			int state = pc->m_pathInfo.m_moveInfo.state;
			if ((state == CHARACTER_STATE_STAND || state == CHARACTER_STATE_ENTER || state == CHARACTER_STATE_SIT)
				&& pc->m_pathInfo.m_moveInfo.xPos == in_xPos && pc->m_pathInfo.m_moveInfo.yPos == in_yPos)
				return character;
		}
		else if (type == NPC_TYPE || type == NPC_EVT_TYPE || type == NPC_MOB_TYPE || type == NPC_PET_TYPE)
		{
			CNPC* npc = static_cast<CNPC*>(character);
			if (npc->m_characterInfo.job != JT_WARPNPC /* JT_WARPNPC */ && npc->m_characterInfo.job != JT_EFFECTLAUNCHER /* JT_EFFECTLAUNCHER */)
			{
				int state = npc->m_pathInfo.m_moveInfo.state;
				if ((state == CHARACTER_STATE_STAND || state == CHARACTER_STATE_ENTER)
					&& npc->m_pathInfo.m_moveInfo.xPos == in_xPos && npc->m_pathInfo.m_moveInfo.yPos == in_yPos)
					return character;
			}
		}
	}
	return NULL;
}

// OFFSET: 0x004C1B65
// FUNCTION: fn_04688
CActor::SKILL_RETURN CPC::RA_WUGBITE(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData, SKILLATTACK_MSG* in_pMsg)
{
	static CSkillTypeInfo2* skillTypeInfo = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RA_WUGBITE);
	this->ReduceSPByUseSkill(in_pData->spCost);
	int agi = 0;
	in_cpTarget->GetParameterValue(VAR_AGI, agi);
	int successPercent = (m_pcSkill.GetSkillLevel(SKID_RA_TOOTHOFWUG, 0) * 2 - agi / 4
							 + skillTypeInfo->GetData(10010, in_pData->skLevel) < 50)
		? 50
		: m_pcSkill.GetSkillLevel(SKID_RA_TOOTHOFWUG, 0) * 2 - agi / 4 + skillTypeInfo->GetData(10010, in_pData->skLevel);
	if (GetServerRandom(0, 20000) % 100 >= successPercent)
	{
		((CNPC*)this)->NotifySkillAction(this, this, in_cpTarget, 0, in_pMsg->m_HitCount, in_pMsg->m_SKLevel,
			in_pMsg->SKID);
		return SKILL_RETURN_FAIL;
	}

	int percent = skillTypeInfo->GetATKPercent(in_pData->skLevel);
	EFFECTIVE_INFO* info = this->GetEffectiveInfo(EFST_DANCE_WITH_WUG);
	if (info != NULL)
	{
		int value = info->val[0];
		int count = PAR_SEGREATE_INT_HIGH(info->val[1]);
		if (count > 7)
			count = 7;
		percent += count * value * 10;
	}
	if (this->SkillAttack(in_pMsg, percent, 100, false))
	{
		int lifeTM = (m_pcSkill.GetSkillLevel(SKID_RA_TOOTHOFWUG, 0) + in_pData->skLevel * 2) * 500;
		if (lifeTM > 0 && !in_cpTarget->GetEffective(EFST_WUGBITE, 0))
			in_cpTarget->SetEffective(EFST_WUGBITE, lifeTM, 1, 0, 0, 0);
		return SKILL_RETURN_SUCCESS;
	}
	return SKILL_RETURN_FAIL;
}

// Guillotine Cross


// OFFSET: 0x004BFFAA
// FUNCTION: fn_04663
CActor::SKILL_RETURN CPC::GC_VENOMIMPRESS(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_GC_VENOMIMPRESS* cpSK_GC_VENOMIMPRESS = (SK_GC_VENOMIMPRESS*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GC_VENOMIMPRESS);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int lifeTM = cpSK_GC_VENOMIMPRESS->GetEFSTLifeTM(in_Data.skLevel);
	int targetClass = 0;
	in_cpTarget->GetParameterValue(VAR_CLASS, targetClass);
	if (targetClass == 1)  // a boss
		lifeTM /= 2;
	in_cpTarget->SetEffective(EFST_VENOMIMPRESS, lifeTM, cpSK_GC_VENOMIMPRESS->GetPoisonResistPercent(in_Data.skLevel), 0,
		0, 0);
	return SKILL_RETURN_SUCCESS;
}


// OFFSET: 0x004BFACF
// FUNCTION: fn_04659
CActor::SKILL_RETURN CPC::GC_CROSSIMPACT(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data,
	SKILLATTACK_MSG& in_Msg)
{
	static SK_GC_CROSSIMPACT* cpSK_GC_CROSSIMPACT = (SK_GC_CROSSIMPACT*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GC_CROSSIMPACT);
	this->ReduceSPByUseSkill(in_Data.spCost);
	in_Msg.m_HitCount = 7;
	in_Msg.m_Flag = 1;
	int percent = (int)(((in_Data.skLevel + 10) * 100) * (m_characterInfo.clevel / 120.0));
	return this->SkillAttack(&in_Msg, percent, 100, false) == 1 ? SKILL_RETURN_SUCCESS : SKILL_RETURN_FAIL;
}

// OFFSET: 0x004BFA63
// FUNCTION: fn_04657
CActor::SKILL_RETURN CPC::GC_ANTIDOTE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(6128, 1, true);  // an Antidote
	if (in_cpTarget->IsActor())
		static_cast<CActor*>(in_cpTarget)->ResetAllEffective(7);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004BFBAB
// FUNCTION: fn_04660
CActor::SKILL_RETURN CPC::GC_POISONINGWEAPON(const MSG_TYPE_SKILLDATA& in_Data)
{
	this->ReduceSPByUseSkill(in_Data.spCost);
	CNewPoisonItemInfo* info = CNewPoisonItemInfo::GetObj();
	CVarLenPacketPtr<PACKET_ZC_MAKINGARROW_LIST, 20 * sizeof(ITEMID)> packet;
	for (std::map<int, int>::const_iterator it = info->m_poisoningWeapon.begin(); it != info->m_poisoningWeapon.end(); ++it)
	{
		ITEMID ITID = (ITEMID)it->first;
		if (this->IsExistItem(ITID, 1, true))
			packet.add((unsigned char*)&ITID, sizeof(ITID));
	}

	const int length = packet.size();
	if ((unsigned int)length > sizeof(PACKET_ZC_MAKINGARROW_LIST))
	{
		this->SetEffective(EFST_GC_POISONINGWEAPON_OPERATOR, 9999, 1, 0, 0, 0);  // the state holds the item window
		packet->PacketType = HEADER_ZC_MAKINGARROW_LIST;
		packet->PacketLength = (unsigned short)length;
		this->Send(packet->PacketLength, packet);
		this->SetInstantVar(CInstantVar::USED_SKILL_LEVEL_GC_POISONINGWEAPON, in_Data.skLevel);
		return SKILL_RETURN_SUCCESS;
	}
	else
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL_GUILLONTINE_POISON);
		return SKILL_RETURN_FAIL_CONDITION;
	}
}


// OFFSET: 0x004BFCB8
// FUNCTION: fn_04661
void CPC::GC_POISONINGWEAPONoperation(int in_ITID)
{
	static SK_GC_POISONINGWEAPON* cpSK_GC_POISONINGWEAPON = (SK_GC_POISONINGWEAPON*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GC_POISONINGWEAPON);
	if (this->GetEffective(EFST_GC_POISONINGWEAPON_OPERATOR, 0) == 0)
	{
		this->AddErrorCnt("PC3rd1_sun.cpp", 923, 4, timeGetTime());
		return;
	}
	this->ResetEffective(EFST_GC_POISONINGWEAPON_OPERATOR, 0);
	int efstID = CNewPoisonItemInfo::GetObj()->GetEFSTid(in_ITID);
	if (efstID <= 0)
		return;

	int level = m_InstantVar(CInstantVar::USED_SKILL_LEVEL_GC_POISONINGWEAPON);
	if (level <= 0)
		return;

	this->ConsumeItemByUseSkill(in_ITID, 1, true);
	this->SetEffective(EFST_POISONINGWEAPON, cpSK_GC_POISONINGWEAPON->GetPoisonLifeTM(level), level, efstID,
		cpSK_GC_POISONINGWEAPON->GetPoisonAppyPercent(level), 0);
	ESTATE* estate = EStateTypeInfoMgr::GetObj()->GetPtr(efstID);
	if (estate != NULL && estate->IsGC_POISON())
		this->SendZCMsg((unsigned short)static_cast<ESTATE_GC_POISON*>(estate)->GetApplyWeaponMSGID());
}


// OFFSET: 0x004C01C5
// FUNCTION: fn_04665
CActor::SKILL_RETURN CPC::GC_WEAPONBLOCKING(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_GC_WEAPONBLOCKING* cpSK_GC_WEAPONBLOCKING = (SK_GC_WEAPONBLOCKING*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GC_WEAPONBLOCKING);
	this->ReduceSPByUseSkill(in_Data.spCost);
	if (this->GetEffective(EFST_WEAPONBLOCKING, 0))
		this->ResetEffective(EFST_WEAPONBLOCKING, 0);
	else
		this->SetEffective(EFST_WEAPONBLOCKING, cpSK_GC_WEAPONBLOCKING->GetEFSTLifeTM(in_Data.skLevel), in_Data.skLevel,
			cpSK_GC_WEAPONBLOCKING->GetBlockingPercent(in_Data.skLevel), 0, 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C02A6
// FUNCTION: fn_04666
CActor::SKILL_RETURN CPC::GC_WEAPONCRUSH(const MSG_TYPE_SKILLDATA& in_Data)
{
	unsigned long targetAID = this->GetEffective(EFST_WEAPONBLOCKING_POSTDELAY, 0);
	CCharacter* target = CCharacterMgr::GetObj()->FindCharacter(targetAID, UNKNOWN_TYPE);
	if (target == NULL || !target->IsTarget(this, 0))
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL);
		return SKILL_RETURN_FAIL_CONDITION;
	}

	this->ReduceSPByUseSkill(in_Data.spCost);
	SKILLATTACK_MSG msg;
	msg.SKID = (unsigned short)in_Data.SKID;
	msg.targetAID = targetAID;
	msg.m_SKLevel = (short)in_Data.skLevel;
	msg.skLevel = (short)in_Data.skLevel;
	msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
	msg.actionType = ACTION_SKILL;
	CActor::SKILL_RETURN result;
	if (this->SkillAttack(&msg, 100, 100, false))
	{
		COMMAND_QUEUE command;
		command.commandID = USE_AUTOSPELL_IN;
		command.executionTime = timeGetTime();
		command.sender = this->GetAccountID();
		command.par1 = 215;
		command.par2 = targetAID;
		command.par3 = in_Data.skLevel;
		command.par4 = 0;
		this->InsertCommand(&command);
		result = SKILL_RETURN_SUCCESS;
	}
	else
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL);
		result = SKILL_RETURN_FAIL;
	}
	return result;
}


// OFFSET: 0x004C008D
// FUNCTION: fn_04664
CActor::SKILL_RETURN CPC::GC_VENOMPRESSURE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data,
	SKILLATTACK_MSG& in_Msg)
{
	static SK_GC_VENOMPRESSURE* cpSK_GC_VENOMPRESSURE = (SK_GC_VENOMPRESSURE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GC_VENOMPRESSURE);
	this->ReduceSPByUseSkill(in_Data.spCost);
	if (this->SkillAttack(&in_Msg, cpSK_GC_VENOMPRESSURE->GetATKPercent(in_Data.skLevel),
			cpSK_GC_VENOMPRESSURE->GetModifyHitSuccessPercent(in_Data.skLevel), false))
	{
		int percent = cpSK_GC_VENOMPRESSURE->GetPosionApplySuccessPercent(in_Data.skLevel);
		const int random = GetServerRandom(0, 20000) % 100;
		TestTrace(this, "GC_VENOMPRESSURE, Percent = %d, Random = %d", percent, random);
		if (random < percent)
		{
			int poison = this->GetEffective(EFST_POISONINGWEAPON, 1);
			if (poison != 0 && in_cpTarget->IsActor())
				static_cast<CActor*>(in_cpTarget)->SetEffective_POISONINGWEAPON(poison, this, 0);
			this->ResetEffective(EFST_POISONINGWEAPON, 0);
		}
		return SKILL_RETURN_SUCCESS;
	}
	return SKILL_RETURN_FAIL;
}


// OFFSET: 0x004BFE0E
// FUNCTION: fn_04662
CActor::SKILL_RETURN CPC::GC_POISONSMOKE(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_GC_POISONSMOKE* cpSK_GC_POISONSMOKE = (SK_GC_POISONSMOKE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GC_POISONSMOKE);
	int poison = this->GetEffective(EFST_POISONINGWEAPON, 1);
	if (poison <= 0)
		return SKILL_RETURN_FAIL_CONDITION;

	this->ReduceSPByUseSkill(in_Data.spCost);
	int lifeTM = cpSK_GC_POISONSMOKE->GetEFSTLifeTM(in_Data.skLevel);
	unsigned long now = timeGetTime();
	this->Broadcast_ZC_NOTIFY_SKILL2(this->GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	unsigned int groupID = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	for (int dx = -2; dx <= 2; ++dx)
	{
		for (int dy = -2; dy <= 2; ++dy)
		{
			if (CCharacterMgr::GetObj()->CreateSkill2(groupID, in_Data.xPos + dx, in_Data.yPos + dy, m_mapRes, 225,
					this->GetAccountID(), now + lifeTM, (short)in_Data.skLevel, (unsigned short)in_Data.SKID, poison, 0, 0,
					-1)
				!= NULL)
				m_InstantVar(CInstantVar::GC_POISONSMOKE_CNT, (int)m_InstantVar(CInstantVar::GC_POISONSMOKE_CNT) + 1);
		}
	}
	return SKILL_RETURN_SUCCESS;
}

// Mechanic


// OFFSET: 0x004C098C
// FUNCTION: fn_04672
CActor::SKILL_RETURN CPC::NC_BOOSTKNUCKLE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data,
	SKILLATTACK_MSG& in_Msg)
{
	static SK_NC_BOOSTKNUCKLE* cpSK_NC_BOOSTKNUCKLE = (SK_NC_BOOSTKNUCKLE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_BOOSTKNUCKLE);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int percent = (int)(((in_Data.skLevel + 2) * 100 + this->GetDexValue()) * m_characterInfo.clevel / 120.0);
	return this->SkillAttack(&in_Msg, percent, 100, false) ? SKILL_RETURN_SUCCESS : SKILL_RETURN_FAIL;
}


// OFFSET: 0x004C0DA2
// FUNCTION: fn_04678
CActor::SKILL_RETURN CPC::NC_PILEBUNKER(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data,
	SKILLATTACK_MSG& in_Msg)
{
	static SK_NC_PILEBUNKER* cpSK_NC_PILEBUNKER = (SK_NC_PILEBUNKER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_PILEBUNKER);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int percent = (int)((this->GetStrValue() + (in_Data.skLevel + 3) * 100) * m_characterInfo.clevel / 100.0);
	if (this->SkillAttack(&in_Msg, percent, 100, false))
	{
		const int resetPercent = cpSK_NC_PILEBUNKER->GetResetBuffPercent(in_Data.skLevel);
		if (GetServerRandom(0, 20000) % 100 < resetPercent)
		{
			in_cpTarget->ResetEffective(EFST_KYRIE, 0);
			in_cpTarget->ResetEffective(EFST_ASSUMPTIO, 0);
			in_cpTarget->ResetEffective(EFST_STEELBODY, 0);
			in_cpTarget->ResetEffective(EFST_AUTOGUARD, 0);
			in_cpTarget->ResetEffective(EFST_GENTLETOUCH_CHANGE, 0);
			in_cpTarget->ResetEffective(EFST_GENTLETOUCH_REVITALIZE, 0);
			in_cpTarget->ResetEffective(EFST_REFLECTSHIELD, 0);
			in_cpTarget->ResetEffective(EFST_DEFENDER, 0);
			in_cpTarget->ResetEffective(EFST_LG_REFLECTDAMAGE, 0);
			in_cpTarget->ResetEffective(EFST_PRESTIGE, 0);
			in_cpTarget->ResetEffective(EFST_BANDING, 0);
			if (in_cpTarget->GetType() == PC_TYPE)
				static_cast<CPC*>(in_cpTarget)->m_pcSkill.ResetMillenniumShield();
		}
		return SKILL_RETURN_SUCCESS;
	}
	return SKILL_RETURN_FAIL;
}


// OFFSET: 0x004C13C6
// FUNCTION: fn_04682
CActor::SKILL_RETURN CPC::NC_VULCANARM(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg)
{
	static SK_NC_VULCANARM* cpSK_NC_VULCANARM = (SK_NC_VULCANARM*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_VULCANARM);
	this->ConsumeItemByUseSkill(6145, 1, true);  // a Vulcan Bullet
	this->ReduceSPByUseSkill(in_Data.spCost);
	int percent = (int)((this->GetDexValue() + in_Data.skLevel * 70) * m_characterInfo.clevel / 120.0);
	if (in_cpTarget == NULL)
		return SKILL_RETURN_FAIL;

	PosInfo posinfo;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, posinfo.x);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, posinfo.y);
	MSG_TYPE2_THREEDWORD msgData(SKID_NC_VULCANARM, 0, 0);
	msgData.data2 = in_Data.skLevel;
	return (0 > this->SplashAttack(percent, (short)posinfo.x, (short)posinfo.y, 0, 1, 1, this->GetAccountID(), &msgData, 0, 1))
		? SKILL_RETURN_SUCCESS : SKILL_RETURN_FAIL;  // as the base build compares it
}

// OFFSET: 0x004BFAAC
// FUNCTION: fn_04658
CActor::SKILL_RETURN CPC::GC_CREATENEWPOISON(const MSG_TYPE_SKILLDATA& in_Data)
{
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->OnNotifyMakableNewPoisonList();
	return SKILL_RETURN_SUCCESS;
}


// OFFSET: 0x004C04E8
// FUNCTION: fn_04668
CActor::SKILL_RETURN CPC::NC_ACCELERATION(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_NC_ACCELERATION* cpSK_NC_ACCELERATION = (SK_NC_ACCELERATION*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_ACCELERATION);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(6146, 1, true);  // a Magic Gear Fuel
	this->SetEffective(EFST_ACCELERATION, cpSK_NC_ACCELERATION->GetLifeTM(in_Data.skLevel), in_Data.skLevel, 0, 0, 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C0CD2
// FUNCTION: fn_04676
CActor::SKILL_RETURN CPC::NC_F_SIDESLIDE(const MSG_TYPE_SKILLDATA& in_Data)
{
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(6146, 1, true);
	PosInfo pos;
	this->GetForwardPosition(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, (int)m_pathInfo.m_moveInfo.dir, 7,
		pos);
	this->OnMoveStop(pos.x, pos.y, 3, false);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C0A59
// FUNCTION: fn_04673
CActor::SKILL_RETURN CPC::NC_B_SIDESLIDE(const MSG_TYPE_SKILLDATA& in_Data)
{
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(6146, 1, true);
	PosInfo pos;
	this->GetPushedPosition2(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, (int)m_pathInfo.m_moveInfo.dir, 7,
		pos);
	this->OnMoveStop(pos.x, pos.y, 3, false);
	return SKILL_RETURN_SUCCESS;
}


// OFFSET: 0x004C0B92
// FUNCTION: fn_04675
CActor::SKILL_RETURN CPC::NC_EMERGENCYCOOL(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_NC_EMERGENCYCOOL* cpSK_NC_EMERGENCYCOOL = (SK_NC_EMERGENCYCOOL*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_EMERGENCYCOOL);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(6146, 1, true);
	int amount = cpSK_NC_EMERGENCYCOOL->GetDecOverHeatLimitPointAmount(this);
	int point = this->GetEffective(EFST_OVERHEAT_LIMITPOINT, 1);
	if (point <= 0)
		return SKILL_RETURN_SUCCESS;

	if (point - amount < 0)
		amount = point;
	this->UpdateEffective(EFST_OVERHEAT_LIMITPOINT, -amount, 1);
	if (this->GetEffective(EFST_OVERHEAT, 0) != 0)
	{
		ZC_OVERHEAT_POINT packet = { 0 };
		packet.PacketType = HEADER_ZC_MSG_STATE_CHANGE3;
		packet.index = EFST_OVERHEAT;
		packet.TotalMS = 9999;
		packet.RemainMS = 9999;
		packet.AID = this->GetAccountID();
		packet.state = true;
		packet.val[0] = point - amount;
		packet.val[1] = 0;
		packet.val[2] = 0;
		this->Send(sizeof(packet), (char*)&packet);
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C0D4A
// FUNCTION: fn_04677
CActor::SKILL_RETURN CPC::NC_INFRAREDSCAN(const MSG_TYPE_SKILLDATA& in_Data)
{
	this->ReduceSPByUseSkill(in_Data.spCost);
	SKILLATTACK_MSG msg;
	msg.SKID = (unsigned short)in_Data.SKID;
	this->Broadcast_ZC_NOTIFY_SKILL2(this->GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	this->DetectHidingCharacter(7, &msg, 0, 0, 0);
	return SKILL_RETURN_SUCCESS;
}


// OFFSET: 0x004C05A6
// FUNCTION: fn_04669
CActor::SKILL_RETURN CPC::NC_ANALYZE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_NC_ANALYZE* cpSK_NC_ANALYZE = (SK_NC_ANALYZE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_ANALYZE);
	if (!in_cpTarget->IsTarget(this, 0))
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL);
		return SKILL_RETURN_FAIL_CONDITION;
	}

	this->ConsumeItemByUseSkill(6146, 1, true);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->Broadcast_ZC_NOTIFY_SKILL2(in_cpTarget->GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	if (GetServerRandom(0, 20000) % 100 < cpSK_NC_ANALYZE->GetApplySuccessPercent(in_Data.skLevel))
	{
		in_cpTarget->SetEffective(EFST_ANALYZE, cpSK_NC_ANALYZE->GetLifeTM(in_Data.skLevel), in_Data.skLevel,
			cpSK_NC_ANALYZE->GetDecDEForMDEFpercent(in_Data.skLevel), 0, 0);
		return SKILL_RETURN_SUCCESS;
	}
	return SKILL_RETURN_FAIL;
}


// OFFSET: 0x004C1131
// FUNCTION: fn_04680
CActor::SKILL_RETURN CPC::NC_REPAIR(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_NC_REPAIR* cpSK_NC_REPAIR = (SK_NC_REPAIR*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_REPAIR);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(cpSK_NC_REPAIR->GetMustHaveItem(in_Data.skLevel), 1, true);
	int percent = cpSK_NC_REPAIR->GetRecoveryHPpercent(in_Data.skLevel);
	int maxHP = 0;
	in_cpTarget->GetParameterValue(VAR_MAXHP, maxHP);
	int amount = maxHP * percent / 100;
	CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_HEAL_HP, amount, 0, 0, MSGpar::CVar());
	this->NotifyUseSkill(SKID_AL_HEAL, in_cpTarget->GetAccountID(), this->GetAccountID(), (AEGIS_USESKILL_LEVEL)amount, true);
	return SKILL_RETURN_SUCCESS;
}

// the job level (+0x872); see EStateTypeInfo.cpp


// OFFSET: 0x004C0F61
// FUNCTION: fn_04679
CActor::SKILL_RETURN CPC::NC_POWERSWING(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg)
{
	static SK_NC_POWERSWING* cpSK_NC_POWERSWING = (SK_NC_POWERSWING*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_POWERSWING);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int atkPercent = cpSK_NC_POWERSWING->GetATKPercent(in_Data.skLevel);
	int damagePercent = (int)((double)((this->GetStrValue() + this->GetDexValue()) * ((CPC*)(this))->m_characterInfo.clevel) / 100.0 + atkPercent);
	if (this->SkillAttack(&in_Msg, damagePercent, 100, 0))
	{
		SetHandicapState(BODY_STUN, in_cpTarget, 100, 0, 2000, 0, 1);
		if (this->IsRightWeaponItemClass(6, 7, 24))
		{
			int axeLevel = m_pcSkill.GetSkillLevel(SKID_NC_AXEBOOMERANG, 0);
			if (axeLevel > 0)
			{
				const int percent = in_Data.skLevel * 5;
				if (GetServerRandom(0, 20000) % 100 < percent)
				{
					COMMAND_QUEUE command;
					command.commandID = USE_AUTOSPELL_IN;
					command.executionTime = this->GetAttackMotionTime() + timeGetTime();
					command.sender = this->GetAccountID();
					command.par1 = SKID_NC_AXEBOOMERANG;
					command.par2 = in_cpTarget->GetAccountID();
					command.par3 = axeLevel;
					command.par4 = 0;
					this->InsertCommand(&command);
				}
			}
		}
		return SKILL_RETURN_SUCCESS;
	}
	return SKILL_RETURN_FAIL;
}


// OFFSET: 0x004C06E8
// FUNCTION: fn_04670
CActor::SKILL_RETURN CPC::NC_AXEBOOMERANG(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data,
	SKILLATTACK_MSG& in_Msg)
{
	static SK_NC_AXEBOOMERANG* cpSK_NC_AXEBOOMERANG = (SK_NC_AXEBOOMERANG*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_AXEBOOMERANG);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int weight = 0;
	CITP* weapon = this->GetITPEquipedWeapon();
	if (weapon != NULL)
		weight = weapon->m_weight / 10;
	int percent = (int)(((in_Data.skLevel + 5) * 50 + weight) * m_characterInfo.clevel / 100.0f);
	if (this->SkillAttack(&in_Msg, percent, 100, false))
	{
		this->KnockBack(in_cpTarget, cpSK_NC_AXEBOOMERANG->GetKnockBackRange(in_Data.skLevel));
		return SKILL_RETURN_SUCCESS;
	}
	return SKILL_RETURN_FAIL;
}


// OFFSET: 0x004C07E5
// FUNCTION: fn_04671
CActor::SKILL_RETURN CPC::NC_AXETORNADO(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_NC_AXETORNADO* cpSK_NC_AXETORNADO = (SK_NC_AXETORNADO*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_AXETORNADO);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->UpdateParameterValue(VAR_HP, -cpSK_NC_AXETORNADO->GetReduceHPamount(in_Data.skLevel));
	int percent = (int)((double)((this->GetVitValue() + (in_Data.skLevel + 2) * 100) * ((CPC*)(this))->m_characterInfo.clevel) / 100.0);
	int property = this->GetWeaponProperty(2, 0);
	if (property == PROPERTY_NOTHING)
		m_pcitemInventoryMgr.GetBlacksmithWeaponProperty(2, property);
	if (property == PROPERTY_WIND)
		percent = percent * 125 / 100;

	int xPos = 0;
	int yPos = 0;
	this->GetParameterValue(VAR_CURXPOS, xPos);
	this->GetParameterValue(VAR_CURYPOS, yPos);
	int range = cpSK_NC_AXETORNADO->GetApplyRadiusRange(in_Data.skLevel);
	this->Broadcast_ZC_NOTIFY_SKILL2(this->GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	MSG_TYPE2_THREEDWORD data(in_Data.SKID, in_Data.skLevel, 0);
	this->SplashAttack(percent, (short)xPos, (short)yPos, 0, range, 2, this->GetAccountID(), &data, percent * 3 / 4, 1);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C0AD1
// FUNCTION: fn_04674
CActor::SKILL_RETURN CPC::NC_DISJOINT(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(6186, 1, true);
	if (!SK_NC_FAW::IsMyFAW(this, in_cpTarget))
	{
		int percent = 50;
		unsigned long ownerAID = static_cast<CNPC*>(in_cpTarget)->GetMyCreatorPCAID();
		CCharacter* owner = CCharacterMgr::GetObj()->FindCharacter(ownerAID, PC_TYPE);
		if (owner != NULL)
		{
			int ownerLevel = 0;
			owner->GetParameterValue(VAR_CLEVEL, ownerLevel);
			percent += m_characterInfo.clevel - ownerLevel;
			if (percent <= 0)
				percent = 0;
		}
		if (GetServerRandom(0, 20000) % 100 < percent)
			CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget->GetAccountID(), CM_DISAPPEAR, 1, 0, 0, MSGpar::CVar());
		else
			return SKILL_RETURN_FAIL;
	}
	else
		CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget->GetAccountID(), CM_DISAPPEAR, 1, 0, 0, MSGpar::CVar());
	return SKILL_RETURN_SUCCESS;
}


// OFFSET: 0x004C123B
// FUNCTION: fn_04681
CActor::SKILL_RETURN CPC::NC_SELFDESTRUCTION(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_NC_SELFDESTRUCTION* cpSK_NC_SELFDESTRUCTION = (SK_NC_SELFDESTRUCTION*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_SELFDESTRUCTION);
	int sp = this->GetSP();
	this->ReduceSPByUseSkill(sp);
	this->ConsumeItemByUseSkill(6146, 3, true);
	int damage = (int)((int)m_HPAmount + (m_pcSkill.GetSkillLevel(SKID_NC_MAINFRAME, 0) + 8) * (this->GetVitValue() + sp)
		* (m_characterInfo.clevel * (in_Data.skLevel + 1)) / 100.0);
	int range = cpSK_NC_SELFDESTRUCTION->GetApplyRadiusRange(in_Data.skLevel);
	this->Broadcast_ZC_NOTIFY_SKILL2(this->GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	MSG_TYPE2_THREEDWORD data(in_Data.SKID, in_Data.skLevel, 0);
	this->SplashAttack(damage, (short)m_pathInfo.m_moveInfo.xPos, (short)m_pathInfo.m_moveInfo.yPos, 0, range, range,
		this->GetAccountID(), &data, 0, 1);
	this->ResetEffectState(EFFECTSTATE_MADOGEAR);
	return SKILL_RETURN_SUCCESS;
}

// Ranger


// OFFSET: 0x004C183C
// FUNCTION: fn_04685
CActor::SKILL_RETURN CPC::RA_FEARBREEZE(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_RA_FEARBREEZE* cpSK_RA_FEARBREEZE = (SK_RA_FEARBREEZE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RA_FEARBREEZE);
	std::pair<bool, int> result = cpSK_RA_FEARBREEZE->IsSpellConditionGratify2nd(this, NULL, 0, in_Data.spCost);
	if (!result.first)
	{
		this->SkillUseAck(SKID_RA_FEARBREEZE, 0, false, (unsigned char)result.second);
		return SKILL_RETURN_FAIL;
	}
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->SetEffective(EFST_FEARBREEZE, cpSK_RA_FEARBREEZE->GetLifeTM(in_Data.skLevel), in_Data.skLevel, 0, 0, 0);
	return SKILL_RETURN_SUCCESS;
}


// OFFSET: 0x004C1505
// FUNCTION: fn_04683
CActor::SKILL_RETURN CPC::RA_AIMEDBOLT(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg)
{
	static CSkillTypeInfo2* cpSK_RA_AIMEDBOLT = (CSkillTypeInfo2*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RA_AIMEDBOLT);
	int hitCount = 1;
	{
		int size = 0;
		in_cpTarget->GetParameterValue(VAR_SCALE, size);
		int percent = cpSK_RA_AIMEDBOLT->GetData(10009, size * 2 + 1);
		if (GetServerRandom(1, 100) <= percent)
			hitCount = size + 2;
		else
			hitCount = size + 3;
	}

	IVItItem* arrow = m_pcitemInventoryMgr.GetEquipedArrow();
	if (arrow == NULL || arrow->GetCount() < hitCount)
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL);
		return SKILL_RETURN_FAIL_CONDITION;
	}
	if (11 != m_pcitemInventoryMgr.GetEquipedWeaponType())  // a bow
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL_THIS_WEAPON);
		return SKILL_RETURN_FAIL_CONDITION;
	}

	this->ReduceSPByUseSkill(in_Data.spCost);
	in_Msg.m_HitCount = (short)hitCount;
	in_Msg.m_Flag = 1;
	int percent = (int)(cpSK_RA_AIMEDBOLT->GetATKPercent(in_Data.skLevel) * (((CPC*)(this))->m_characterInfo.clevel / 100.0) * in_Msg.m_HitCount);
	if (this->SkillAttack(&in_Msg, percent, 100, false))
	{
		m_pcBattle.CheckConsumedArrow(this->ConsumeEquipedArrow((short)hitCount));
		return SKILL_RETURN_SUCCESS;
	}
	m_pcBattle.CheckConsumedArrow(this->ConsumeEquipedArrow((short)hitCount));
	return SKILL_RETURN_FAIL;
}

// OFFSET: 0x004C1F37
// FUNCTION: fn_04691
CActor::SKILL_RETURN CPC::RA_WUGMASTERY(const MSG_TYPE_SKILLDATA& in_Data)
{
	this->ReduceSPByUseSkill(in_Data.spCost);
	if (this->GetEffectState() & EFFECTSTATE_WUG)  // a warg
		this->ResetEffectState(EFFECTSTATE_WUG);
	else
		this->SetEffectState(EFFECTSTATE_WUG);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004C1A4F
// FUNCTION: fn_04687
CActor::SKILL_RETURN CPC::RA_SENSITIVEKEEN(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_RA_SENSITIVEKEEN* cpSK_RA_SENSITIVEKEEN =
		(SK_RA_SENSITIVEKEEN*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RA_SENSITIVEKEEN);
	this->ReduceSPByUseSkill(in_Data.spCost);
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_RA_SENSITIVEKEEN;
	msg.m_SKLevel = (short)in_Data.skLevel;
	msg.skLevel = (short)in_Data.skLevel;
	msg.m_HitCount = 1;
	msg.actionType = ACTION_SKILL;
	msg.srcAID = this->GetAccountID();
	msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
	this->Broadcast_ZC_NOTIFY_SKILL2(this->GetAccountID(), SKID_RA_SENSITIVEKEEN, in_Data.skLevel);
	this->DetectHidingCharacter(cpSK_RA_SENSITIVEKEEN->GetDetectRadiusRange(in_Data.skLevel), &msg,
		cpSK_RA_SENSITIVEKEEN->GetATKPercent(in_Data.skLevel), 0, 0);
	return SKILL_RETURN_SUCCESS;
}
