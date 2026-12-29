// CNPCStateUpdater (base build: NPCStateUpdater.obj): an NPC's state machine input and output. In two parts,
// in the cut's order: the helpers of one part are static or in a namespace of their own and
// prefixed with the part's number.
#include "AegisChanges.h"
#include "GameNames.h"
#include "stdafx.h"
#include "NPCStateUpdaterIncludes.h"
#define g_characterMgr (*CCharacterMgr::GetObj())

// part 1: ctor .. CreateItemOnPosition (cut offsets 0 to 0x1a4c)

void CopyEquipItemSlotInfo(EQUIPSLOTINFO* out_Slot, EQUIPSLOTINFO* in_Slot);  // ZoneProcessStuff.cpp, no source
#include "../../common/packet.h"
namespace
{
const int NPC1_EFFECTSTATE_BURROW = 2;

// the monster's enemy; a monster never hunts itself
__forceinline void NPC1_SetEnemy(CNPC* npc, unsigned long aid)
{
	npc->SetEnemyAID(aid);
}
}



// OFFSET: 0x0055F828
// FUNCTION: fn_07289
CNPCStateUpdater::CNPCStateUpdater()
{
}

// OFFSET: 0x0055F831
// FUNCTION: fn_07290
CNPCStateUpdater::~CNPCStateUpdater()
{
}

// OFFSET: 0x00561424
// FUNCTION: fn_07304
void CNPCStateUpdater::Init()
{
	Reset(0);
	m_fsm = NULL;
	m_npcStateInfo.waitStartTime = timeGetTime();
}

// OFFSET: 0x00562EB9
// FUNCTION: fn_07332
void CNPCStateUpdater::Reset(unsigned long time)
{
	memset(&m_npcStateInfo, 0, sizeof(NPC_STATEINFO));
	m_npcStateInfo.deadTime = time;
	m_isItemLost = 0;
	m_isZenyLost = 0;
	m_npcStateInfo.deadTime = time;
}

// OFFSET: 0x00562F1F
// FUNCTION: fn_07335
void CNPCStateUpdater::SetItemLostFlag(int lost)
{
	m_isItemLost = lost;
}

// FOLDED: fn_07307
int CNPCStateUpdater::IsItemLost()
{
	return m_isItemLost;
}

// OFFSET: 0x00560FDB
// FUNCTION: fn_07301
ITEMID CNPCStateUpdater::GetLostItem(int percent, CCharacter* const in_Who)
{
	if (percent > 0 && !IsItemLost() && GetServerRandom(0, 20000) % 100 < percent)
	{
		MONPARAMETER* monParameter = g_monParameter.GetMonParameter(m_npc->m_characterInfo.job);
		if (monParameter != NULL)
		{
			for (int i = 0; i < 7; i++)
			{
				int dropPercent = monParameter->itemInfo[i].percent;
				if (GetServerRandom(0, 20000) % 10000 < dropPercent)
				{
					SetItemLostFlag(1);
					return monParameter->itemInfo[i].ITID;
				}
			}
		}
	}
	return 0;
}

// OFFSET: 0x00562F2C
// FUNCTION: fn_07336
void CNPCStateUpdater::SetMyOwner(CNPC* npc)
{
	m_npc = npc;
}

// OFFSET: 0x00562E3B
// FUNCTION: fn_07331
int CNPCStateUpdater::ProcessInput(CCharacter* ch, unsigned long inputType, int par1)
{
	unsigned long outputType;
	unsigned long outputState;
	if (m_fsm != NULL)
	{
		CFSMState* state = m_fsm->GetFSMState(m_npc->m_currentState);
		if (state != NULL)
		{
			if (DispatchInput(ch, inputType, par1))
			{
				if (state->GetOutput(inputType, outputType, outputState))
					DispatchOutput(ch, outputType, outputState, inputType);
			}
			else if (m_npc->m_currentState == DEAD_ST)
			{
				return 0;
			}
		}
	}
	return 1;
}

// OFFSET: 0x0056143D
// FUNCTION: fn_07305
int CNPCStateUpdater::IsFSMDependent()
{
	return m_npc->m_isFSMDependent;
}

// OFFSET: 0x0055F85A
// FUNCTION: fn_07292
void CNPCStateUpdater::CheckInput()
{
	if (m_npc->m_npcType != 3 && IsFSMDependent())
	{
		CFSMState* state = m_fsm->GetFSMState(m_npc->m_currentState);
		if (state != NULL)
		{
			int count = state->m_count;
			for (int i = 0; i < count; i++)
			{
				const InputResult ret = IsInputOccured(state->m_transition[i]);
				if (ret.first == INPUT_OCCURRED)
				{
					ProcessInput(ret.second, state->m_transition[i], 0);
					break;
				}
			}
		}
	}
}

// OFFSET: 0x00561447
// FUNCTION: fn_07306
CNPCStateUpdater::InputResult CNPCStateUpdater::IsInputOccured(unsigned long inputType)
{
	CCharacter* target = NULL;
	switch (inputType)
	{
	case TOUCHED_IN:
	{
		if (m_npc->GetEffectState() & NPC1_EFFECTSTATE_BURROW)
			break;
		CPC* const pc = m_npc->m_npcUpdater.GetTouchedPC(m_npc->m_characterInfo.xSize, m_npc->m_characterInfo.ySize);
		target = pc;
		if (pc == NULL)
			break;
		if (pc->IsTouchableState(m_npc->GetAccountID()) == 0)
			break;
		pc->AddTouchNPCList(m_npc->GetAccountID());
		return InputResult(INPUT_OCCURRED, target);
	}
	case WAIT_END_IN:
	{
		if (m_npcStateInfo.waitStartTime == 0)
		{
			m_npcStateInfo.waitStartTime = timeGetTime();
			break;
		}
		const unsigned long waitTime = GetServerRandom(0, 20000) % 5000 + 4000;
		if (timeGetTime() - m_npcStateInfo.waitStartTime > waitTime)
			return InputResult(INPUT_OCCURRED, target);
		break;
	}
	case ENEMY_OUTSIGHT_IN:
	{
		if (m_npc->m_npcStateUpdater.m_npcStateInfo.enemyAID == 0)
			break;
		if (m_npc->m_currentState == BERSERK_ST && timeGetTime() - m_npcStateInfo.reChargeTime < m_npc->m_characterInfo.reChargeTime)
			break;
		CCharacter* const enemy = CCharacterMgr::GetObj()->FastFindCharacter(m_npc->m_npcStateUpdater.m_npcStateInfo.enemyAID);
		if (enemy == NULL)
			return InputResult(INPUT_OCCURRED, target);
		const int type = m_npc->m_type;
		if (type != NPC_MOB_TYPE && type != NPC_MERSOL_TYPE)
			break;
		if (!m_npc->IsMyArea(enemy, m_npc->m_characterInfo.expelSight))
			return InputResult(INPUT_OCCURRED, target);
		if (enemy->m_fvarb_HideFromMonster())  // 0x561594
			return InputResult(INPUT_OCCURRED, target);
		break;
	}
	case ENEMY_INATTACKSIGHT_IN:
	{
		if (m_npc->m_npcStateUpdater.m_npcStateInfo.enemyAID == 0)
			break;
		CCharacter* const enemy = CCharacterMgr::GetObj()->FastFindCharacter(m_npc->m_npcStateUpdater.m_npcStateInfo.enemyAID);
		if (enemy == NULL)
			break;
		const int type = m_npc->m_type;
		if (type != NPC_MOB_TYPE && type != NPC_MERSOL_TYPE && type != NPC_ELEMENTAL_TYPE && type != NPC_ABR_TYPE)
			break;
		if (enemy->m_fvarb_HideFromMonster())
			break;
		if (m_npc->IsMyArea(enemy, m_npc->GetAttackRange()))
			return InputResult(INPUT_OCCURRED, target);
		break;
	}
	case ENEMY_FAR_INATTACKSIGHT_IN:
	{
		if (m_npc->m_npcStateUpdater.m_npcStateInfo.enemyAID == 0)
			break;
		CPC* const enemy = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_npc->m_npcStateUpdater.m_npcStateInfo.enemyAID, 0);
		if (enemy == NULL)
			break;
		if (enemy->m_fvarb_HideFromMonster())
			break;
		if (enemy->m_pcClientUpdater.IsNeighborhood(m_npc->m_pathInfo.m_moveInfo.xPos, m_npc->m_pathInfo.m_moveInfo.yPos,
			m_npc->GetAttackRange() - 2, m_npc->m_characterInfo.mapID, NULL, NULL))
			return InputResult(INPUT_OCCURRED, target);
		break;
	}
	case ENEMY_OUTATTACKSIGHT_IN:
	{
		if (m_npc->m_npcStateUpdater.m_npcStateInfo.enemyAID == 0)
			break;
		CCharacter* const enemy = CCharacterMgr::GetObj()->FastFindCharacter(m_npc->m_npcStateUpdater.m_npcStateInfo.enemyAID);
		if (enemy == NULL)
			break;
		const int type = m_npc->m_type;
		if (type != NPC_MOB_TYPE && type != NPC_MERSOL_TYPE && type != NPC_ELEMENTAL_TYPE && type != NPC_ABR_TYPE)
			break;
		if (!m_npc->IsMyArea(enemy, m_npc->GetAttackRange()))
			return InputResult(INPUT_OCCURRED, target);
		if (enemy->m_fvarb_HideFromMonster())  // 0x5616c8: the same end as case 8
			return InputResult(INPUT_OCCURRED, target);
		break;
	}
	case DESTINATION_ARRIVED_IN:
	{
		if (!m_npc->m_pathInfo.IsBackDestination())
			break;
		const int speed = m_npc->GetSpeed();
		if (speed > 450 && m_npc->GetType() != NPC_PET_TYPE)
		{
			m_npc->m_isFSMDependent = 0;
			m_npc->m_npcSkill.SetFSMReleaseTime(speed);
		}
		return InputResult(INPUT_OCCURRED, target);
	}
	case ENERGY_RECHARGED_IN:
		if (m_npc->IsRechargeTime())
			return InputResult(INPUT_OCCURRED, target);
		break;
	case DEADSTATE_TIMEOUT_IN:
	{
		if (m_npc->m_characterInfo.RegenType == 2)
			break;
		const unsigned long revivalTerm = m_npc->GetRevivalTerm();
		if (timeGetTime() - m_npcStateInfo.deadTime > revivalTerm)
		{
			m_npcStateInfo.deadTime = 0;
			return InputResult(INPUT_OCCURRED, target);
		}
		break;
	}
	case ITEM_INSIGHT_IN:
	{
		CItem* const item = CCharacterMgr::GetObj()->GetNeighborhoodItem((short)m_npc->m_pathInfo.m_moveInfo.xPos,
			(short)m_npc->m_pathInfo.m_moveInfo.yPos, 13, m_npc->m_mapRes);
		if (item == NULL)
			break;
		m_npcStateInfo.targetItemAID = item->GetAccountID();
		return InputResult(INPUT_OCCURRED, target);
	}
	case ARRIVEDAT_ITEM_IN:
	{
		CCharacter* const item = CCharacterMgr::GetObj()->FindCharacter(m_npcStateInfo.targetItemAID, 2);
		if (item != NULL)
		{
			int x = 0;
			int y = 0;
			item->GetParameterValue(VAR_CURXPOS, x);
			item->GetParameterValue(VAR_CURYPOS, y);
			if (x == m_npc->m_pathInfo.m_moveInfo.xPos && y == m_npc->m_pathInfo.m_moveInfo.yPos)
				return InputResult(INPUT_OCCURRED, target);
		}
		break;
	}
	case TARGET_ITEM_DISAPPEAR_IN:
		if (CCharacterMgr::GetObj()->FindCharacter(m_npcStateInfo.targetItemAID, 2) != NULL)
			break;
		m_npcStateInfo.targetItemAID = 0;
		return InputResult(INPUT_OCCURRED, target);
	case FRIEND_ATTACKED_IN:
	{
		CNPC* const npc = m_npc->m_npcUpdater.GetNeighborFriendNpc(11, 7);
		if (npc == NULL)
			break;
		if (!DirectPathCheck(NULL, npc))
			break;
		m_npc->SetEnemyAID(npc->m_npcStateUpdater.m_npcStateInfo.enemyAID);
		return InputResult(INPUT_OCCURRED, target);
	}
	case CHARACTER_INSIGHT_IN:
	{
		if (m_npc->m_characterInfo._class == 1
			&& !m_npc->m_mapRes->IsMovableCell(m_npc->m_pathInfo.m_moveInfo.xPos, m_npc->m_pathInfo.m_moveInfo.yPos))
			return InputResult(INPUT_NOT_OCCURRED, target);
		int as = m_npc->m_characterInfo.attackSight - m_npc->m_asDelta;
		if (as < 1)
			as = 1;
		CCharacter* enemy;
		const int type = m_npc->GetType();
		if (type != NPC_MOB_TYPE && type != NPC_ELEMENTAL_TYPE && type != NPC_ABR_TYPE)
		{
			if (CCharacterMgr::GetObj()->FindCharacter(m_npc->m_myParentAID, 0) == NULL)
				break;
			enemy = m_npc->GetTarget();
			if (enemy == NULL)
				break;
			if (!m_npc->IsMyArea(enemy, as))
				break;
		}
		else
		{
			enemy = m_npc->m_npcUpdater.GetNeighborEnemy(as);
			if (enemy == NULL)
				break;
			if (!DirectPathCheck(enemy, NULL))
				break;
		}
		m_npc->SetEnemyAID(enemy->GetAccountID());
		return InputResult(INPUT_OCCURRED, target);
	}
	case CHARACTER_INATTACKSIGHT_IN:
	{
		int as = m_npc->GetAttackRange() - m_npc->m_asDelta;
		if (as < 1)
			as = 1;
		CPC* const nearest = m_npc->m_npcUpdater.GetNeighborPc(as);
		target = nearest;
		if (target == NULL)
			break;
		if (!DirectPathCheck(target, NULL))
			break;
		m_npc->SetEnemyAID(target->GetAccountID());
		return InputResult(INPUT_OCCURRED, target);
	}
	case LOWERLEVEL_INSIGHT_IN:
	{
		CPC* const nearest = m_npc->m_npcUpdater.GetNeighborLowerLevelPc(m_npc->m_characterInfo.attackSight, 5);
		target = nearest;
		if (target == NULL)
			break;
		if (!DirectPathCheck(target, NULL))
			break;
		m_npc->SetEnemyAID(target->GetAccountID());
		return InputResult(INPUT_OCCURRED, target);
	}
	case CHARACTER_ATTACKSIGHT_IN:
	{
		CPC* const nearest = m_npc->m_npcUpdater.GetNeighborPc(m_npc->GetAttackRange());
		target = nearest;
		if (target == NULL)
			break;
		if (!DirectPathCheck(target, NULL))
			break;
		m_npc->SetEnemyAID(target->GetAccountID());
		return InputResult(INPUT_OCCURRED, target);
	}
	case FIXED_MOB_TYPE__CHARACTER_ATTACKSIGHT_IN:  // 0x5619d4: a player's monster looks for its creator's enemies
	{
		const short attackSight = m_npc->m_characterInfo.attackSight;
		const short attackRange = m_npc->GetAttackRange();
		const int sight = attackSight >= attackRange ? attackRange : attackSight;
		if (m_npc->GetMyCreatorPCAID() != 0)
		{
			CCharacter* const enemy = m_npc->m_npcUpdater.GetNeighborEnemyOfCreator(sight);
			if (enemy == NULL)
				break;
			if (enemy->GetState() == CHARACTER_STATE_DEAD)
				break;
			if (DirectPathCheck(enemy, NULL) == 0)
				break;
			m_npc->SetEnemyAID(enemy->GetAccountID());
			return InputResult(INPUT_OCCURRED, target);
		}
		CPC* const pc = m_npc->m_npcUpdater.GetNeighborPc(sight);
		if (pc == NULL)
			break;
		if (pc->GetState() == CHARACTER_STATE_DEAD)
			break;
		if (DirectPathCheck(pc, NULL) != 1)
			break;
		m_npc->SetEnemyAID(pc->GetAccountID());
		return InputResult(INPUT_OCCURRED, target);
	}
	case G_CHARACTER_INSIGHT_IN:
	{
		CPC* const nearest = m_npc->m_npcUpdater.GetNeighborPcExceptG(m_npc->m_characterInfo.attackSight);
		target = nearest;
		if (target == NULL)
			break;
		if (!DirectPathCheck(target, NULL))
			break;
		m_npc->SetEnemyAID(target->GetAccountID());
		return InputResult(INPUT_OCCURRED, target);
	}
	case G_CHARACTER_ATTACKSIGHT_IN:
	{
		CPC* const nearest = m_npc->m_npcUpdater.GetNeighborPcExceptG(m_npc->GetAttackRange());
		target = nearest;
		if (target == NULL)
			break;
		if (!DirectPathCheck(target, NULL))
			break;
		m_npc->SetEnemyAID(target->GetAccountID());
		return InputResult(INPUT_OCCURRED, target);
	}
	case ARENASTART_IN:
		if (((CNpcEvt*)m_npc)->IsArenaPossible())
			return InputResult(INPUT_OCCURRED, target);
		break;
	case MYOWNER_ATTACKED_IN:
	{
		unsigned long parentAID = m_npc->m_myParentAID;
		if (parentAID == 0)
			parentAID = m_npc->GetMyCreatorPCAID();
		CCharacter* const parent = CCharacterMgr::GetObj()->FastFindCharacter(parentAID);
		if (parent == NULL)
			break;
		if (parent->GetType() == NPC_MOB_TYPE)
		{
			const unsigned long state = ((CNPC*)parent)->m_currentState;
			if (state != 4 && state != 7)
				break;
			m_npc->SetEnemyAID(((CNPC*)parent)->m_npcStateUpdater.m_npcStateInfo.enemyAID);
			return InputResult(INPUT_OCCURRED, target);
		}
		if (parent->GetType() == PC_TYPE)
		{
			if (parent->GetState() == CHARACTER_STATE_DEAD)
				break;
			CCharacter* enemy;
			const COMMAND_QUEUE* const command = parent->SearchCommand(ATTACKED_IN);
			unsigned long sender;
			if (command != NULL && (sender = command->sender) != parent->GetAccountID())
				enemy = CCharacterMgr::GetObj()->FastFindCharacter(sender);
			else
				enemy = m_npc->m_npcUpdater.GetEnemy_AttackMyOwer(m_npc->GetAttackRange());
			if (enemy == NULL)
				break;
			if (!enemy->IsTarget(parent, 0))
				break;
			m_npc->SetEnemyAID(enemy->GetAccountID());
			return InputResult(INPUT_OCCURRED, target);
		}
		CCharacter* const enemy = m_npc->GetTarget();
		if (enemy == NULL)
			break;
		m_npc->SetEnemyAID(enemy->GetAccountID());
		return InputResult(INPUT_OCCURRED, target);
	}
	case NEAREST_CHARACTER_IN:
	{
		int curXPos;
		int curYPos;
		int length = 0;
		CCharacter* const enemy = CCharacterMgr::GetObj()->FindCharacter(m_npc->m_npcStateUpdater.m_npcStateInfo.enemyAID, 0);
		if (enemy != NULL)
		{
			enemy->GetParameterValue(VAR_CURXPOS, curXPos);
			enemy->GetParameterValue(VAR_CURYPOS, curYPos);
			length = abs(m_npc->m_pathInfo.m_moveInfo.yPos - curYPos) + abs(m_npc->m_pathInfo.m_moveInfo.xPos - curXPos);
		}
		CPC* const nearest = m_npc->m_npcUpdater.GetNearestPcMoreThanEnemy(length, m_npc->m_npcStateUpdater.m_npcStateInfo.enemyAID);
		target = nearest;
		if (target == NULL)
			break;
		if (!DirectPathCheck(target, NULL))
			break;
		m_npc->SetEnemyAID(target->GetAccountID());
		return InputResult(INPUT_OCCURRED, target);
	}
	case MYOWNER_OUTSIGNT_IN:
	{
		CCharacter* const parent = CCharacterMgr::GetObj()->FindCharacter(m_npc->m_myParentAID, 4);
		if (parent == NULL)
			break;
		int length = 2;
		switch (m_npc->GetType())
		{
		case NPC_ELEMENTAL_TYPE:
		case NPC_ABR_TYPE:
		{
			const int sight = m_npc->m_characterInfo.attackSight - m_npc->m_asDelta;
			length = sight < 1 ? 1 : sight;
			break;
		}
		case NPC_HO_TYPE:
		case NPC_MERSOL_TYPE:
			length = 4;
			break;
		}
		if (!parent->IsMyArea(m_npc, length))
			return InputResult(INPUT_OCCURRED, target);
		break;
	}
	case TOUCHEDNPC_IN:
	{
		if (m_npc->GetType() != NPC_EVT_TYPE)
			break;
		if (m_npc->GetEffectState() & NPC1_EFFECTSTATE_BURROW)
			break;
		CNPC* const nearest = m_npc->m_npcUpdater.GetNeighborNPC(m_npc->m_characterInfo.xSize, m_npc->m_characterInfo.ySize);
		target = nearest;
		if (target == NULL)
			break;
		const unsigned long targetAID = target->GetAccountID();
		if (((CNpcEvt*)m_npc)->IsTouchObject(targetAID))
			break;
		((CNpcEvt*)m_npc)->AddTouchObjects(targetAID);
		return InputResult(INPUT_OCCURRED, target);
	}
	case TOUCHED2_IN:
	{
		if (m_npc->GetType() != NPC_EVT_TYPE)
			break;
		if (m_npc->GetEffectState() & NPC1_EFFECTSTATE_BURROW)
			break;
		if (m_npc->m_characterInfo.xSize == 0 && m_npc->m_characterInfo.ySize == 0)
			break;
		std::vector<ClientCache*>& cacheList = m_npc->m_neighborCache.GetListPoint();
		for (std::vector<ClientCache*>::iterator iter = cacheList.begin(); iter != cacheList.end(); ++iter)
		{
			const ClientCache* const cache = *iter;
			CPC* const pc = CCharacterMgr::GetObj()->FindCharacterByIndex(cache->AID, 0);
			if (pc == NULL)
				continue;
			if (pc->m_eventNo != 0)
				continue;
			if (pc->m_characterTimeInfo.connectedTime != cache->ConnectedTime)
				continue;
			if (!pc->m_pcClientUpdater.IsSendable())
				continue;
			if (!m_npc->m_npcUpdater.IsMyArea(pc, m_npc->m_characterInfo.xSize, m_npc->m_characterInfo.ySize))
				continue;
			if (((CNpcEvt*)m_npc)->IsTouchObject(cache->AID))
				continue;
			((CNpcEvt*)m_npc)->AddTouchObjects(cache->AID);
			return InputResult(INPUT_OCCURRED, pc);
		}
		break;
	}
	}
	return InputResult(INPUT_NOT_OCCURRED, target);
}

// OFFSET: 0x0055FB48
// FUNCTION: fn_07295
void CNPCStateUpdater::Disappear(int type, unsigned long killer , int in_unknown1, int in_unknown2)
{
	if (m_npc->GetEffective(EFST_BLOOD_SUCKER, 0))
		m_npc->ResetEffective(EFST_BLOOD_SUCKER, 0);
	m_npc->m_npcUpdater.SetValidate(0);
#pragma pack(push, 1)
	struct
	{
		short header;
		unsigned long AID;
		char type;
	} packet;
#pragma pack(pop)
	packet.header = 0x80;
	packet.AID = m_npc->GetAccountID();
	packet.type = (char)type;
	m_npc->MultiCast((char*)&packet, 7 , 25);
	m_npc->OnResetMyMob();
	if (m_npc->GetEffective(EFST_BLADESTOP, 0))
		m_npc->ResetEffective(EFST_BLADESTOP, 0);
	if (m_npc->GetMyCreatorPCAID() != 0)
	{
		CCharacter* creator = CCharacterMgr::GetObj()->FindCharacter(m_npc->GetMyCreatorPCAID(), 0);
		if (creator != NULL)
			((CPC*)creator)->UpdateCreatedMobCount(m_npc->m_characterInfo.job, -1);
	}
	m_npc->ResetEffective(EFST_CURSEDCIRCLE_ATKER, 0);  // 0x55fc19
	m_npc->ResetEffectOfTargets(EFST_CURSEDCIRCLE_TARGET);
	m_npc->ResetEffective(EFST_CURSEDCIRCLE_TARGET, 0);
	m_npc->ResetEffective(EFST_FLASHKICK, 0);
	if (m_npc->GetEffective(EFST_STOP, 0))
		m_npc->ResetEffective(EFST_STOP, 0);
	if (m_npc->GetEffective(EFST_KG_KAGEHUMI, 0))
		m_npc->ResetEffective(EFST_KG_KAGEHUMI, 0);
	m_npc->ResetEffective(EFST_C_MARKER, 0);  // 0x509bb5, ASB7 0x55fc99
	m_npc->ResetEffective(EFST_H_MINE, 0);
	if (type == 1)
	{
		unsigned long parentAID;
		switch (m_npc->GetType())
		{
		case NPC_HO_TYPE:
			((CNpcHomun*)m_npc)->SetModifiedState(4);
			break;
		case NPC_MERSOL_TYPE:
		case NPC_ELEMENTAL_TYPE:
		case NPC_ABR_TYPE:  // 0x55fce7
			break;
		default:
			if (killer == 0)
				break;
			m_npc->m_npcUpdater.GiveExpToPC();
			if (m_npc->m_npcSkill.m_isRebirth == 0)
				DropItem(killer , in_unknown1, in_unknown2);
			parentAID = m_npc->GetParentAID();
			if (parentAID != 0)
				CCharacterMgr::GetObj()->SendMsg(m_npc, parentAID, CM_MYMONSTER_DEAD, m_npc->GetAccountID(), killer, 0,
					MSGpar::CVar());
			m_npc->m_npcUpdater.AddBossHuntingLog(killer);  // 0x55fd57
			CCharacterMgr::GetObj()->SendMsg(m_npc, m_npc->m_npcUpdater.GetMVP(), CM_HUNTINGLIST, m_npc->m_characterInfo.job, 0, 0,
				MSGpar::CVar());
			CCharacterMgr::GetObj()->SendMsg(m_npc, killer, CM_QUESTMISSION_HUNTINGLIST, m_npc->m_characterInfo.job, 0, 0,
				MSGpar::CVar());
			if (CPC* const killerPC = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(killer, PC_TYPE)))
				UpdateAchievement(killerPC, ACHEVENT_HUNT, 1, m_npc->m_characterInfo.job);  // 0x55fdcd
		}
	}
	m_npc->m_npcUpdater.RemoveSectionMgr();
	int job = m_npc->m_characterInfo.job;
	switch (job)
	{
	case JT_OBJ_NEUTRAL:
	case JT_OBJ_FLAG_A:
	case JT_OBJ_FLAG_B:
		if (DisappearBattleFieldMonster(killer) == true)
			return;
		break;
	case JT_KO_KAGE:
		CCharacterMgr::GetObj()->SendMsg(m_npc, m_npc->GetMyCreatorPCAID(), CM_INSTANTVAR_ADD, 0x4c, -1, 0 , MSGpar::CVar());
		break;
	case 20269:  // a guild's flag, 0x55fe56
		if (CMapRes* const mapRes = m_npc->m_mapRes)
		{
			mapRes->RemoveGuildFlag((int)m_npc->GetParameterValue64(VAR_GDID), m_npc->GetAccountID());
	}
		break;
	}
	if (m_npc->m_characterInfo.IsRegen != 0)
	{
		m_npc->Reset();
	}
	else
	{
		if (m_npc->GetType() == NPC_PET_TYPE)
		{
			((CNpcPet*)m_npc)->ModifyRelationship(0);
			((CNpcPet*)m_npc)->UpdateDB();
		}
		m_npc->SetCurrentFSMState(0xb);
		m_npc->AddErrorCnt("NPCStateUpdater.cpp", 1151, 4, timeGetTime());
	}
}

// OFFSET: 0x0055FEE9
// FUNCTION: fn_07296
bool CNPCStateUpdater::DisappearBattleFieldMonster(unsigned long killer)
{
	if (!m_npc->IsBattleFieldMode())
		return false;
	if (killer == 0)
		return false;
	char campID;
	unsigned long parentGID;
	campID = 0;
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(killer, 4);
	if (ch != NULL)
		campID = ch->GetCampID();
	CCharacter* mob = NULL;
	if (campID == 'A')
		mob = m_npc->AddMonster(0x778, 0, 0);
	else if (campID == 'B')
		mob = m_npc->AddMonster(0x779, 0, 0);
	if (mob == NULL)
	{
		m_npc->Reset();
		m_npc->m_characterInfo.revivalXPos = m_npc->m_pathInfo.m_moveInfo.xPos;
		m_npc->m_characterInfo.revivalYPos = m_npc->m_pathInfo.m_moveInfo.yPos;
		return true;
	}
	mob->SetCampID(campID);
	unsigned long parentAID = m_npc->m_myParentAID;
	((CNPC*)mob)->m_myParentAID = parentAID;
	parentGID = m_npc->m_myParentGID;
	dynamic_cast<CNPC*>(mob)->m_myParentGID = parentGID;
	CCharacterMgr::GetObj()->SendMsg(mob, parentAID, CM_ADD_MYMOB, mob->GetAccountID(), 0, 0, MSGpar::CVar());
	((CBattleFieldMapRes*)m_npc->m_mapRes)->UpdateRespawnPoint2ByNPC(campID);
	m_npc->SetCurrentFSMState(0xb);
	m_npc->AddErrorCnt("NPCStateUpdater.cpp", 1198, 4, timeGetTime());
	return true;
}

// OFFSET: 0x00561F62
// FUNCTION: fn_07310
void CNPCStateUpdater::OnAttacked(int damage)
{
	if (m_npc->m_characterPInfo.effectState & EFFECTSTATE_BURROW)
		m_npc->ResetEffectState(EFFECTSTATE_BURROW);
	if (m_npc->m_characterPInfo.effectState & EFFECTSTATE_HIDING)
	{
		if (!m_npc->GetEffective(EFST_INVISIBLE, 0))
		{
			int count = m_npc->GetEffective(EFST_CLOAKINGEXCEED, 0);
			if (count > 0)
			{
				if (count == 1)
					m_npc->ResetEffective(EFST_CLOAKINGEXCEED, 0);
				else
					m_npc->UpdateEffective(EFST_CLOAKINGEXCEED, -1, 0);
			}
			else
			{
				m_npc->ResetEffectState(EFFECTSTATE_HIDING);
			}
		}
	}
	if (m_npc->GetEffective(EFST_NOACTION, 0) == 2 || m_npc->GetEffective(EFST_NOACTION, 0) == 3)
		m_npc->ResetEffective(EFST_NOACTION, 0);
	m_npc->ResetEffective(EFST_SIEGEMODE, 0);
	if (damage >= 1)
	{
		m_npc->ResetEffective(EFST_SIREN, 0);
		m_npc->ResetHandicapState(m_npc, HANDICAPSTATE_DEEPSLEEP);
		if (m_npc->GetType() == NPC_HO_TYPE)
			((CNpcHomun*)m_npc)->OnAttacked(damage);
	}
}

// OFFSET: 0x00560647
// FUNCTION: fn_07298
void CNPCStateUpdater::DispatchOutput(CCharacter* ch, unsigned long outputType, unsigned long outputState, unsigned long inputType)
{
	switch (outputType)
	{
	case CALL_TOUCHEVENT_OUT:
		OnCallTouchEvent((CPC*)ch, outputState);
		break;
	case CALL_CLICKEVENT_OUT:
		OnCallClickEvent((CPC*)ch, outputState);
		break;
	case MOVE_RANDOM_START_OUT:
		OnStartRandomMove(outputState);
		break;
	case WAIT_START_OUT:
		OnStartWait(outputState);
		break;
	case EXPEL_OUT:
		OnExpelEnemy(ch, outputState, inputType);
		break;
	case SEARCH_OUT:
		OnSearchEnemy(outputState);
		break;
	case REVENGE_ENEMY_OUT:
		RevengeEnemy(ch, outputState);
		break;
	case TRY_REVIVAL_OUT:
		OnRevival(outputState);
		break;
	case MOVETO_ITEM_OUT:
		OnMoveToItem(NULL, outputState);
		break;
	case PICKUP_ITEM_OUT:
		OnPickUpItem(NULL, outputState);
		break;
	case STOP_MOVE_OUT:
		OnStopMove(NULL, outputState);
		break;
	case TRADE_START_OUT:
		OnTradeStart((CPC*)ch, outputState);
		break;
	case CHANGE_ENEMY_OUT:
		OnChangeEnemy((CPC*)ch, outputState);
		break;
	case CHANGE_NORMALST_OUT:
		OnStartWait(outputState);
		break;
	case CALL_ARENASTART_OUT:
		OnCallArenaStart(outputState);
		break;
	case MOVETO_MYOWNER_OUT:
		OnMoveToMyOwner(outputState);
		break;
	case REVENGE_RANDOM_OUT:
		OnRevengeRandom(outputState);
		break;
	case CALL_TOUCHNPCEVENT_OUT:
		OnCallTouchNpcEvent((CNPC*)ch, outputState);
		break;
	case CALL_TOUCHEVENT2_OUT:
		OnCallTouchEvent2((CPC*)ch, outputState);
		break;
	case NONE_OUT:
		m_npc->SetCurrentFSMState(outputState);
		break;
	case CLICK_EVENT_MOB_TOMB_OUT:
		OnClickMobTombEvent((CPC*)ch, outputState);
		break;
	}
}

// OFFSET: 0x0056205F
// FUNCTION: fn_07311
void CNPCStateUpdater::OnCallArenaStart(unsigned long outputState)
{
	CZNPC2Msg msg;
	msg.SetMsgID(ZNPC2MSG_CALLEVENT);
	msg.par1 = 7;
	g_npcSvr.SendMsg(0, m_npc->GetAccountID(), &msg);
	m_npc->SetCurrentFSMState(outputState);
}

// OFFSET: 0x005621D6
// FUNCTION: fn_07314
void CNPCStateUpdater::OnCallTouchEvent(CPC* pc, unsigned long outputState)
{
	if (pc != NULL && m_npc->IsCinematic() && !pc->IsNpcShown(m_npc))  // 0x5621ee
		return;
	if (pc != NULL && g_npcSvr.IsExistScriptEvent(m_npc->GetAccountID(), 3))
	{
		if (pc->m_eventNo != 0)
			g_npcSvr.CancelEvent(pc->m_eventNo);
		CZNPC2Msg msg;
		msg.SetMsgID(ZNPC2MSG_CALLEVENT);
		msg.par1 = 3;
		int eventNo = g_npcSvr.SendMsg(pc->GetAccountID(), m_npc->GetAccountID(), &msg);
		if (eventNo != 0)
			pc->m_eventNo = eventNo;
		pc->m_dynamicNpc.SetInUse(m_npc->GetAccountID());
		m_npc->SetCurrentFSMState(outputState);
	}
}

// OFFSET: 0x005620A3
// FUNCTION: fn_07312
void CNPCStateUpdater::OnCallClickEvent(CPC* pc, unsigned long outputState)
{
	if (pc != NULL)
	{
		CZNPC2Msg msg;
		msg.SetMsgID(ZNPC2MSG_CALLEVENT);
		msg.par1 = 2;
		int eventNo = g_npcSvr.SendMsg(pc->GetAccountID(), m_npc->GetAccountID(), &msg);
		if (eventNo != 0)
			pc->m_eventNo = eventNo;
		pc->m_dynamicNpc.SetInUse(m_npc->GetAccountID());
		m_npc->SetCurrentFSMState(outputState);
	}
}

// OFFSET: 0x005623A1
// FUNCTION: fn_07318
void CNPCStateUpdater::OnClickMobTombEvent(CPC* pc, unsigned long outputState)
{
	if (pc != NULL)
	{
		CMsg msg;
		msg.SetMsgID(ZNPC2ZMSG_CLICK_MOBTOMB);
		msg.par1 = 0;
		CCharacterMgr::GetObj()->SendMsgFromNPCServer(pc->GetAccountID(), m_npc->GetAccountID(), &msg, 0, 0);
		m_npc->SetCurrentFSMState(outputState);
	}
}

// OFFSET: 0x00562CDB
// FUNCTION: fn_07327
void CNPCStateUpdater::OnStartRandomMove(unsigned long outputState)
{
	int xPos = m_npc->m_pathInfo.m_moveInfo.xPos;
	int yPos = m_npc->m_pathInfo.m_moveInfo.yPos;
	m_npc->SetEnemyAID(0);
	m_npc->m_mapRes->GetRandomPos(xPos, yPos, 0, 8, m_npc->GetAccountID());
	if (xPos != m_npc->m_pathInfo.m_moveInfo.xPos || yPos != m_npc->m_pathInfo.m_moveInfo.yPos)
	{
		PACKET_CZ_REQUEST_MOVE move;
		move.dest[0] = (unsigned char)(xPos >> 2);
		move.dest[1] = (unsigned char)((xPos << 6) | ((yPos >> 4) & 0x3f));
		move.dest[2] = (unsigned char)(yPos << 4);
		if (m_npc->OnMove(&move))
			m_npc->SetCurrentFSMState(outputState);
	}
}

// OFFSET: 0x00562D8E
// FUNCTION: fn_07328
void CNPCStateUpdater::OnStartWait(unsigned long outputState)
{
	m_npc->SetCurrentFSMState(outputState);
}

// OFFSET: 0x005623FA
// FUNCTION: fn_07319
void CNPCStateUpdater::OnExpelEnemy(CCharacter* ch, unsigned long outputState, unsigned long inputType)
{
	if (ch == NULL)
	{
		ch = CCharacterMgr::GetObj()->FastFindCharacter(m_npc->m_npcStateUpdater.m_npcStateInfo.enemyAID);
	}
	if (ch == NULL
		|| ch->m_fvarb_HideFromMonster()  // 0x562436
		|| ch->IsAvoidable(m_npc->m_characterInfo.race, m_npc->m_characterInfo._class, m_npc->m_characterInfo.clevel)
		|| ch->IsInitingState())
	{
		m_npc->SetCurrentFSMState(0);
		return;
	}
	if (ch->GetEffective(EFST_STEALTHFIELD, 0))
		return;
	NPC1_SetEnemy(m_npc, ch->GetAccountID());
	int tarX;
	int tarY;
	int dx = 0;
	int dy = 0;
	int isNear;
	ch->GetParameterValue(VAR_CURXPOS, tarX);
	ch->GetParameterValue(VAR_CURYPOS, tarY);
	if (ch->GetType() == PC_TYPE)
	{
		isNear = ((CPC*)ch)->m_pcClientUpdater.IsNeighborhood(m_npc->m_pathInfo.m_moveInfo.xPos, m_npc->m_pathInfo.m_moveInfo.yPos,
			m_npc->GetAttackRange(), m_npc->m_characterInfo.mapID, &dx, &dy);
	}
	else
	{
		isNear = m_npc->IsMyArea(ch, m_npc->GetAttackRange());
		if (!isNear)
		{
			dx = tarX;
			dy = tarY;
			if (!m_npc->m_mapRes->GetRandomPosByRange(dx, dy, 3, 3, m_npc->GetAccountID()))
			{
				dx = m_npc->m_pathInfo.m_moveInfo.xPos;
				dy = m_npc->m_pathInfo.m_moveInfo.yPos;
			}
		}
	}
	if (isNear)
	{
		if (m_npc->GetAttackRange() >= 2
			&& !m_npc->m_mapRes->IsDirectPath(m_npc->m_pathInfo.m_moveInfo.xPos, m_npc->m_pathInfo.m_moveInfo.yPos, tarX, tarY, 0))
		{
			m_npc->m_asDelta++;
			m_npc->SetCurrentFSMState(0);
			return;
		}
		m_npc->SetCurrentFSMState(4);
		ProcessInput(ch, 0xb, 0);
		return;
	}
	if (dx == m_npc->m_pathInfo.m_moveInfo.xPos && dy == m_npc->m_pathInfo.m_moveInfo.yPos)
	{
		m_npc->SetCurrentFSMState(outputState);
		return;
	}
	{
		PACKET_CZ_REQUEST_MOVE move;
		move.dest[0] = (unsigned char)(dx >> 2);
		move.dest[1] = (unsigned char)((dx << 6) | ((dy >> 4) & 0x3f));
		move.dest[2] = (unsigned char)(dy << 4);
		if (m_npc->OnMove(&move))
		{
			m_npc->SetCurrentFSMState(outputState);
			return;
		}
	}
	if (inputType == 6)
		m_npc->SetRudeAttacked(true, m_npc->m_npcStateUpdater.m_npcStateInfo.enemyAID);
	m_npc->m_asDelta++;
	m_npc->SetCurrentFSMState(0);
}

// OFFSET: 0x00562C48
// FUNCTION: fn_07326
void CNPCStateUpdater::OnSearchEnemy(unsigned long outputState)
{
	CCharacter* ch = CCharacterMgr::GetObj()->FastFindCharacter(m_npc->m_npcStateUpdater.m_npcStateInfo.enemyAID);
	if (ch == NULL
		|| ch->m_fvarb_HideFromMonster()  // 0x562c69
		|| ch->IsAvoidable(m_npc->m_characterInfo.race, m_npc->m_characterInfo._class, m_npc->m_characterInfo.clevel))
	{
		m_npc->SetCurrentFSMState(0);
		return;
	}
	if (m_npc->IsMyArea(ch, m_npc->GetAttackRange()) == 1)
	{
		m_npc->SetCurrentFSMState(4);
		ProcessInput(ch, 0xb, 0);
	}
	else
	{
		m_npc->SetCurrentFSMState(outputState);
	}
}

// OFFSET: 0x00562EE2
// FUNCTION: fn_07333
int CNPCStateUpdater::RevengeEnemy(CCharacter* ch, unsigned long outputState)
{
	if (OnRevengeEnemy(ch))
	{
		m_npc->SetCurrentFSMState(outputState);
		return 1;
	}
	m_npc->SetCurrentFSMState(0);
	return 0;
}

// OFFSET: 0x00562B10
// FUNCTION: fn_07323
int CNPCStateUpdater::OnRevengeEnemy(CCharacter* ch)
{
	return m_npc->ProcessRevengeEnemy(ch);
}

// OFFSET: 0x00562B7A
// FUNCTION: fn_07325
void CNPCStateUpdater::OnRevival(unsigned long outputState)
{
	int xPos;
	int yPos;
	m_npc->m_characterInfo.virtue = 0;
	if (m_npc->m_characterInfo.revivalXPos == 0 && m_npc->m_characterInfo.revivalYPos == 0)
	{
		if (!m_npc->m_mapRes->GetRandomPos(xPos, yPos))
			return;
	}
	else
	{
		xPos = m_npc->m_characterInfo.revivalXPos;
		yPos = m_npc->m_characterInfo.revivalYPos;
		if (!m_npc->m_mapRes->GetRandomPosByRange(xPos, yPos, m_npc->m_characterInfo.revivalXRange,
			m_npc->m_characterInfo.revivalYRange, m_npc->GetAccountID()))
		{
			if (!m_npc->m_mapRes->GetRandomPos(xPos, yPos))
				return;
		}
	}
	if (m_npc->m_npcUpdater.InitPosition(xPos, yPos, 0))
	{
		m_npc->m_npcUpdater.SetValidate(1);
		m_npc->SpawnMyMob(m_npc->m_characterInfo.job);
		m_npcStateInfo.deadTime = 0;
		m_npc->SetCurrentFSMState(outputState);
		m_npc->InitSkill();
	}
}

// OFFSET: 0x0055F8D9
// FUNCTION: fn_07293
CItem* CNPCStateUpdater::CreateItemOnPosition(ITEMID itmID, int count, std::string in_OptGroup)
{
	if (m_npc->m_mapRes == NULL)
		return NULL;
	ITEM_INFO itmInfo;
	itmInfo.count = 1;
	itmInfo.IsDamaged = false;
	itmInfo.RefiningLevel = 0;
	itmInfo.mapRes = m_npc->m_mapRes;
	memcpy_s(itmInfo.DropMonsterName, 24, m_npc->GetNamePtr(), 24);
	CopyEquipItemSlotInfo(&itmInfo.slot, NULL);
	itmInfo.dropMonsterJob = m_npc->m_characterInfo.job;
	CITP* itp = g_itpMgr.GetITP(itmID);
	if (itp == NULL)
		return NULL;
	itmInfo.IsIdentified = itp->IsApparel() == 0;
	if (g_itpMgr.GetInventoryItemType(itmID) == 3)  // 0x55f9a4: equipment
	{
		CItemRandomOptMgr::lcItemOption option = CItemRandomOptMgr::GetObj()->MakeItemOption(in_OptGroup);
		if (option.m_bOK == true)
		{
			itmInfo.hasOption = true;
			*reinterpret_cast<ITEM_RANDOM_OPTIONS*>(itmInfo.option) = *reinterpret_cast<const ITEM_RANDOM_OPTIONS*>(option.m_Option);
		}
	}
	CItem* item;
	if (count == 1)
	{
		itmInfo.xPos = m_npc->m_pathInfo.m_moveInfo.xPos;
		itmInfo.yPos = m_npc->m_pathInfo.m_moveInfo.yPos;
		item = CCharacterMgr::GetObj()->CreateItem(itp, &itmInfo);
	}
	else
	{
		int x = m_npc->m_pathInfo.m_moveInfo.xPos - 1 + count % 3;
		int y = m_npc->m_pathInfo.m_moveInfo.yPos - 1 + (count + 1) % 3;
		m_npc->m_mapRes->GetEmptyPosition(m_npc->GetAccountID(), x, y);
		itmInfo.xPos = x;
		itmInfo.yPos = y;
		item = CCharacterMgr::GetObj()->CreateItem(itp, &itmInfo);
	}
	switch (itp->GetType())
	{
	case TYPE_ARMOR:
	case TYPE_WEAPON:
	case TYPE_BOW:
	case TYPE_BOTHHAND:
	case TYPE_ARMORTM:
	case TYPE_ARMORTB:
	case TYPE_ARMORMB:
	case TYPE_ARMORTMB:
	case TYPE_CASH_POINT_ITEM:
		if (item != NULL)
			item->UniqueID() = CUIDGenerator::GetObj()->Get();  // the item's unique identity number
		break;
	}
	return item;
}

// part 2: DropItem .. GiveQuestDropItem (cut offsets 0x1a4c on)
#include <list>
#include <map>
#include <tuple>
#include "CharacterMgr.h"
#include "CZNPC2Msg.h"
#include "Item.h"
#include "MapRes.h"
#include "NLuaMonsterAIMgr.h"
#include "NpcMob.h"
#include "NpcSvr.h"
#include "PC.h"
#include "QuestEventMgr.h"
#include "GVar.h"
#include "LevelPenaltyMgr.h"
#include "MonParameterMgr.h"
#include "ITEM_INFO.h"
#include "ITPMgr.h"
#include "SkillID.h"
#include "ZoneScript.h"
#include "ZoneProcessStuff.h"
#include "../../common/packet.h"
#include "PCPacketHandlerPackets.h"

void CopyEquipItemSlotInfo(EQUIPSLOTINFO* out_Slot, EQUIPSLOTINFO* in_Slot);  // ZoneProcessStuff.cpp, no source
extern int g_SimpleCashShop;  // ZoneProcess.cpp, no source
extern int g_cashShopPasswordCheck;  // ZoneProcess.cpp, no source

// CPC's private GetCashPoint and OnCM_NOTIFY_CASHITEM: PC.h (another unit's) has no friend for this unit; the
// friend struct AegisPc39Calls is borrowed (only static functions are added) until PC.h says
// "friend class CNPCStateUpdater;"
struct AegisPc39Calls
{
	static void P2_GetCashPoint(CPC* pc, unsigned long npcId) { pc->GetCashPoint(npcId); }
	static void P2_NotifyCashItem(CPC* pc) { pc->OnCM_NOTIFY_CASHITEM(); }
};

// a player's quests (CPCQuestEvent +0x58 in CPC +0x1e94): the quest ID and its state; the state's +0x14 is set when done
struct P2_QUEST_INFO
{
	char m_unknown0[0x14];
	bool m_isFinished;
};
typedef std::map<unsigned long, P2_QUEST_INFO*> P2_QUEST_MAP;


static __forceinline P2_QUEST_MAP& P2_QuestMap(CPC* pc)
{
	return reinterpret_cast<P2_QUEST_MAP&>(pc->m_questEvent.GetMap());
}

// OFFSET: 0x005607D7
// FUNCTION: fn_07299
void CNPCStateUpdater::DropItem(unsigned long killer , int in_unknown1, int in_unknown2)
{
	MONPARAMETER* const mon = g_monParameter.GetMonParameter(m_npc->m_characterInfo.job);
	if (mon == NULL)
		return;
	int count = 1;
	SORTED_PCLIST sortedList;
	memset(&sortedList, 0, sizeof(sortedList));
	sortedList.pc[0].limitTime = 0;
	sortedList.pc[1].limitTime = 3000;
	sortedList.pc[2].limitTime = 5000;
	if (m_npc->m_characterInfo._class == 1)
	{
		sortedList.pc[1].limitTime = 10000;
		sortedList.pc[2].limitTime = 20000;
	}
	m_npc->m_npcUpdater.GetPickableSortList(&sortedList);
	CPC* const killerPC = (CPC*)CCharacterMgr::GetObj()->FindCharacter(killer, 0);
	// 0x560885: a monster with attribute 0x80 and one with a parent leave only their own drops
	const bool isExtraDrop = (m_npc->m_characterInfo.attr & 0x80) == 0;
	if (killerPC != NULL && m_npc->m_myParentAID == 0 && isExtraDrop)
	{
		CPCBattle& pcBattle = killerPC->m_pcBattle;
		std::map<ITEMID, int> dropItemMap = pcBattle.GetDropItemOfRace_KILL(m_npc->m_characterInfo.race);
		for (std::map<ITEMID, int>::iterator iter = dropItemMap.begin(); iter != dropItemMap.end(); ++iter)
		{
			const ITEMID ITID = iter->first;
			const int rate = iter->second;
			if (rate > GetServerRandom(0, 20000) % 10000)
			{
				CItem* const item = CreateItemOnPosition(ITID, count);
				if (item != NULL)
				{
					NotifyPickupablePCToItem(item, &sortedList);
					count++;
				}
			}
		}
		std::map<ITEMID, int> dropList;
		if (pcBattle.GetDropItemOfMonster_Kill(m_npc->m_characterInfo.job, dropList) == true)
		{
			for (std::map<ITEMID, int>::iterator iter = dropList.begin(); iter != dropList.end(); ++iter)
			{
				const ITEMID ITID = iter->first;
				const int rate = iter->second;
				if (rate > GetServerRandom(0, 20000) % 1000)
				{
					CItem* const item = CreateItemOnPosition(ITID, count);
					if (item != NULL)
					{
						NotifyPickupablePCToItem(item, &sortedList);
						count++;
					}
				}
			}
		}
		for (int i = 1; i < 6; i++)
		{
			if (killerPC->m_pcBattle.m_optionInfo.receiveITMGROUP_ID[i] == true)
			{
				const ITEMID ITID = (ITEMID)g_zoneScript.GetITMFromGroupID(i);
				CItem* const item = CreateItemOnPosition(ITID, count);
				if (item != NULL)
				{
					NotifyPickupablePCToItem(item, &sortedList);
					count++;
				}
			}
		}
	}
	CPC* const pFirstPc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(sortedList.pc[0].AID, 0);
	int cashItemPlusDrop = 0;
	const int dropLevelRatio = (int)(pFirstPc != NULL
		? (float)(CGVar::GetObj()->GetWorldDrop() + pFirstPc->m_PersonalInfo.DropFactor) / CGVar::GetObj()->GetDenominatorData()
		: 0.0f);
	if (pFirstPc != NULL)
	{
		int plusDrop = pFirstPc->GetEffective(EFST_CASH_RECEIVEITEM, 0);
		plusDrop += pFirstPc->m_pcBattle.m_optionInfo.receiveItem_Equip;
		plusDrop += pFirstPc->GetEffective(EFST_PERIOD_RECEIVEITEM, 0);
		plusDrop += pFirstPc->GetEffective(0x43c, 0);
		cashItemPlusDrop = plusDrop;
	}
	int levelPercent = 100;
	if (m_npc->m_characterInfo._class != 5 && pFirstPc != NULL)
	{
		int atkerLv;
		pFirstPc->GetParameterValue(VAR_CLEVEL, atkerLv);
		levelPercent = CLevelPenaltyMgr::GetObj()->GetItemDropPercent(atkerLv, m_npc);
	}
	for (int i = 0; i < 8; i++)
	{
		short srand = (unsigned short)(GetServerRandom(0, 20000) % 10000);
		const int rate = mon->itemInfo[i].percent;
		if (rate == 0 && mon->itemInfo[i].ITID == 512)
			srand = 10000;
		int chance = rate;
		if (levelPercent != 100)
			chance = levelPercent * chance / 100;
		if (chance < 9000)
		{
			chance *= dropLevelRatio;
			if (chance > 9000)
				chance = 9000;
			if (cashItemPlusDrop != 0)
			{
				chance += cashItemPlusDrop * rate / 100;
				if (chance > 9000)
					chance = 9000;
			}
		}
		if (srand <= chance)
		{
			CItem* const item = CreateItemOnPosition(mon->itemInfo[i].ITID, count, mon->itemInfo[i].optGroup);
			if (item != NULL)
			{
				NotifyPickupablePCToItem(item, &sortedList);
				count++;
			}
		}
	}
	if (pFirstPc != NULL && CPC::GetCategorySecondJob(pFirstPc->m_characterInfo.job) == JT_BLACKSMITH
		&& pFirstPc->m_pcSkill.GetSkillLevel(SKID_BS_FINDINGORE, 0) >= 1
		&& m_npc->m_myParentAID == 0 && isExtraDrop)
	{
		const ITEMID ITID = (ITEMID)g_zoneScript.GetITMFromGroupID(1);
		CItem* const item = CreateItemOnPosition(ITID, count);
		if (item != NULL)
			NotifyPickupablePCToItem(item, &sortedList);
	}
	int eatingCount = 1;
	std::list<EATING_ITEM_INVENTORY*>::iterator iter = m_npc->m_eatingItem.begin();
	while (iter != m_npc->m_eatingItem.end())
	{
		ITEM_INFO itemInfo;
		int x = m_npc->m_pathInfo.m_moveInfo.xPos - 1 + eatingCount % 3;
		int y = m_npc->m_pathInfo.m_moveInfo.yPos - 1 + (eatingCount + 1) % 3;
		m_npc->m_mapRes->GetEmptyPosition(m_npc->GetAccountID(), x, y);
		itemInfo.xPos = x;
		itemInfo.yPos = y;
		itemInfo.mapRes = m_npc->m_mapRes;
		itemInfo.count = (*iter)->count;
		*(unsigned char*)&itemInfo.IsIdentified = (*iter)->isStack;
		itemInfo.unique_identity_numberV2 = *(__int64*)&(*iter)->serial;
		itemInfo.hire_expire_date = (*iter)->m_unknown10;
		*(unsigned char*)&itemInfo.IsDamaged = (*iter)->m_c;
		itemInfo.RefiningLevel = (*iter)->m_d;
		CopyEquipItemSlotInfo(&itemInfo.slot, (EQUIPSLOTINFO*)(*iter)->slot);
		if ((*iter)->dropMonsterName[0] != 0)
			memcpy_s(itemInfo.DropMonsterName, 0x18, m_npc->GetNamePtr(), 0x18);
		// 0x560ed1: the random options of the item, and this monster as the one that drops it
		itemInfo.hasOption = (*iter)->hasOption;
		*reinterpret_cast<ITEM_RANDOM_OPTIONS*>(itemInfo.option) = *reinterpret_cast<const ITEM_RANDOM_OPTIONS*>((*iter)->option);
		if ((*iter)->dropMonsterJob >= 0)
			itemInfo.dropMonsterJob = m_npc->m_characterInfo.job;
		CITP* const itp = g_itpMgr.GetITP((*iter)->item);
		CItem* const item = CCharacterMgr::GetObj()->CreateItem(itp, &itemInfo);
		if (item != NULL)
		{
			NotifyPickupablePCToItem(item, &sortedList);
			eatingCount++;
		}
		m_npc->m_eatingItemMPool.Free(*iter);
		iter = m_npc->m_eatingItem.erase(iter);
	}
	if (killerPC == NULL)
		return;
	if (g_questEventMgr.IsDropItemMonster(m_npc->m_characterInfo.job) == true)
		GiveQuestDropItem(killerPC);
	if (m_npc->m_myParentAID == 0 && isExtraDrop)
		GiveAllMonsterQuestDropItem(killerPC);
}

// CItem's members are not known by name (Item.h): the ones these functions read, by offset
static __forceinline unsigned long& P2_ItemPickupTime(CItem* item)
{
	return item->PickupTime();
}

// OFFSET: 0x00561F07
// FUNCTION: fn_07309
void CNPCStateUpdater::NotifyPickupablePCToItem(CItem* item, SORTED_PCLIST* sortedPCList)
{
	if (item == NULL)
		return;
	P2_ItemPickupTime(item) = m_npc->m_characterInfo._class != 1 ? 7000 : 22000;
	for (int i = 0; i < 3; i++)
		CCharacterMgr::GetObj()->SendMsg(NULL, sortedPCList->pc[i].AID, CM_AUTHORIZE_ITEM, (int)item,
			sortedPCList->pc[i].limitTime, 0, MSGpar::CVar());
}

// OFFSET: 0x00562638
// FUNCTION: fn_07320
void CNPCStateUpdater::OnMoveToItem(CPC* pc, unsigned long outputState)
{
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_npcStateInfo.targetItemAID, 2);
	if (ch != NULL)
	{
		int xPos = 0;
		int yPos = 0;
		ch->GetParameterValue(VAR_CURXPOS, xPos);
		ch->GetParameterValue(VAR_CURYPOS, yPos);
		if (xPos == m_npc->m_pathInfo.m_moveInfo.xPos && yPos == m_npc->m_pathInfo.m_moveInfo.yPos)
		{
			m_npc->SetCurrentFSMState(outputState);
			return;
		}
		PACKET_CZ_REQUEST_MOVE move;
		move.dest[0] = (unsigned char)(xPos >> 2);
		move.dest[1] = (unsigned char)(((yPos >> 4) & 0x3f) | (xPos << 6));
		move.dest[2] = (unsigned char)(yPos << 4);
		if (m_npc->OnMove(&move))
		{
			m_npc->SetCurrentFSMState(outputState);
			return;
		}
	}
	m_npc->SetCurrentFSMState(0);
}

// OFFSET: 0x0056297C
// FUNCTION: fn_07322
void CNPCStateUpdater::OnPickUpItem(CPC* pc, unsigned long outputState)
{
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(m_npcStateInfo.targetItemAID, 2);
	if (ch != NULL)
	{
		EATING_ITEM_INVENTORY* eating = m_npc->m_eatingItemMPool.Alloc();
		if (eating != NULL)
		{
			int ITID = 0;
			int count = 0;
			int isdamaged;
			int isidentified;
			int refininglevel;
			int slot1;
			int slot2;
			int slot3;
			int slot4;
			ch->GetParameterValue(VAR_ITEM_ITID, ITID);
			ch->GetParameterValue(VAR_ITEM_COUNT, count);
			ch->GetParameterValue(VAR_ISDAMAGED, isdamaged);
			ch->GetParameterValue(VAR_ISIDENTIFIED, isidentified);
			ch->GetParameterValue(VAR_REFININGLEVEL, refininglevel);
			ch->GetParameterValue(VAR_ITEM_SLOT1, slot1);
			ch->GetParameterValue(VAR_ITEM_SLOT2, slot2);
			ch->GetParameterValue(VAR_ITEM_SLOT3, slot3);
			ch->GetParameterValue(VAR_ITEM_SLOT4, slot4);
			eating->item = (ITEMID)ITID;
			eating->count = (unsigned short)count;
			*reinterpret_cast<__int64*>(&eating->serial) = static_cast<CItem*>(ch)->UniqueID();
			eating->m_unknown10 = static_cast<CItem*>(ch)->GetHireExpireDate();
			eating->m_c = isdamaged != 0;
			eating->isStack = isidentified != 0;
			eating->m_d = (unsigned char)refininglevel;
			eating->slot[0] = (ITEMID)slot1;
			eating->slot[1] = (ITEMID)slot2;
			eating->slot[2] = (ITEMID)slot3;
			eating->slot[3] = (ITEMID)slot4;
			memcpy_s(eating->dropMonsterName, 0x18, static_cast<CItem*>(ch)->GetDropMonsterName(), 0x18);
			// 0x562a9c: the flag comes from the first option, not from the item's own
			const CItem* eaten = static_cast<const CItem*>(ch);
			eating->hasOption = 0 != eaten->GetOption()[0].index;
			*reinterpret_cast<ITEM_RANDOM_OPTIONS*>(eating->option) = *reinterpret_cast<const ITEM_RANDOM_OPTIONS*>(eaten->GetOption());
			eating->dropMonsterJob = eaten->GetDropMonsterJob();
			m_npc->m_eatingItem.push_back(eating);
		}
		CCharacterMgr::GetObj()->RemoveCharacter(ch);
	}
	m_npc->SetCurrentFSMState(0);
}

// OFFSET: 0x00562D9A
// FUNCTION: fn_07329
void CNPCStateUpdater::OnStopMove(CPC* pc, unsigned long outputState)
{
	m_npc->m_npcUpdater.StopMoveSlowly();
	OnStartWait(0);
}

// OFFSET: 0x00562DB8
// FUNCTION: fn_07330
void CNPCStateUpdater::OnTradeStart(CPC* pc, unsigned long outputState)
{
	if (pc == NULL)
		return;
	if (g_SimpleCashShop == 1 && pc->m_open_simpleCashShop == 1)
		return;
	if (pc->GetEffective(EFST_OPEN_NPC_MARKET, 0) != 0)
		return;
#pragma pack(push, 1)
	struct
	{
		short header;
		unsigned long AID;
	} outpacket;
#pragma pack(pop)
	outpacket.header = HEADER_ZC_SELECT_DEALTYPE;
	outpacket.AID = m_npc->GetAccountID();
	pc->m_InstantVar(CInstantVar::TRADE_NUMBER, 0);
	pc->m_dynamicNpc.SetInUse(m_npc->GetAccountID());
	pc->Send(6, (const char*)&outpacket);
}

// OFFSET: 0x005622EB
// FUNCTION: fn_07316
void CNPCStateUpdater::OnCashTradeStart(CPC* pc, unsigned long outputState, unsigned long npcId)
{
	if (pc == NULL)
		return;
	if (g_SimpleCashShop == 1 && pc->m_open_simpleCashShop == 1)
		return;
	if (pc->GetEffective(EFST_OPEN_NPC_MARKET, 0) != 0)
		return;
	pc->m_Open_SeSimpleCashShop = false;
	if (g_cashShopPasswordCheck == 0)
		AegisPc39Calls::P2_GetCashPoint(pc, outputState);
	else
		AegisPc39Calls::P2_NotifyCashItem(pc);
	pc->m_dynamicNpc.SetInUse(m_npc->GetAccountID());
}

// OFFSET: 0x00562359
// FUNCTION: fn_07317
void CNPCStateUpdater::OnChangeEnemy(CPC* pc, unsigned long outputState)
{
	if (pc == NULL)
		return;
	if (m_npc->GetEnemyAID() != pc->GetAccountID())
	{
		m_npc->SetEnemyAID(pc->GetAccountID());
	}
	OnExpelEnemy(NULL, outputState, 0);
}

// the message ProcessInput hands to DispatchInput: five parameters from +0xc (+0x20 for the sixth)
struct P2_INPUT_MSG
{
	char m_unknown0[0xc];
	int p0;
	int p1;
	int p2;
	int p3;
	int p4;
	int p5;
	int m_unknown24;
	int m_unknown28;  // +0x28 and +0x2c: handed on with a death (0x5603d1)
	int m_unknown2c;
};


// from 0x24 on the later zones' inputs and commands are two higher than 2005's
#define INPUT_NO(n) AEGIS_INPUT(n)
// OFFSET: 0x0056004D
// FUNCTION: fn_07297
int CNPCStateUpdater::DispatchInput(CCharacter* ch, unsigned long& inputType, PARAMVALUE par1)
{
	P2_INPUT_MSG* msg = (P2_INPUT_MSG*)par1;
	switch (inputType)
	{
	case ATTACKED_IN:
	case MILLI_ATTACKED_IN:
	case INPUT_NO(0x26):
	case 0x28:  // an input the other zones do not have
		{
			m_npc->m_npcSkill.CancelSkill(0);
			if (m_npc->m_currentState == DEAD_ST)
				return 0;
			OnAttacked(msg->p0);
			m_npc->SetAttackedSkillID(msg->p4);
			const int oldHP = m_npc->m_characterInfo.hp;
			if (m_npc->GetType() == NPC_ELEMENTAL_TYPE)
				m_npc->UpdateParameterValue(VAR_HP, -msg->p0);
			else
				m_npc->m_characterInfo.hp -= msg->p0;
			if (m_npc->GetType() == NPC_MOB_TYPE && ((CNpcMob*)m_npc)->m_SvrScriptAppID != 0)
				NLuaMonsterAIMgr::GetObj()->InsertMSG_ATTACKED(((CNpcMob*)m_npc)->GetSvrScriptAppID(),
					ch != NULL ? ch->GetAccountID() : 0, msg->p0);
			switch ((unsigned long)msg->p5 % 10)
			{
			case 2:
				m_npc->ResetEffective(EFST_MAGNETICFIELD, 0);
				break;
			case 3:
				m_npc->ResetEffective(EFST_COLD, 0);
				m_npc->ResetEffective(EFST_THORNS_TRAP, 0);
				break;
			}
			m_npc->m_attackedEvent.Call(m_npc);  // 0x50b4a1
			if (msg->p4 == 0)
				m_npc->m_normalAttackedEvent.Call(m_npc);  // 0x5601c1
			unsigned long attacker = 0;
			if (ch != NULL)
			{
				if (m_npc->m_npcType == 11)
				{
					m_npc->SetEnemyAID(ch->GetAccountID());
				}
				attacker = ch->GetAccountID();
				if (m_npc->GetMyCreatorPCAID() != 0)
				{
					CCharacter* creator = CCharacterMgr::GetObj()->FindCharacter(m_npc->GetMyCreatorPCAID(), 0);
					if (m_npc->GetMyCreatorPCAID() == attacker || (creator != NULL && creator->IsTarget(ch, 0) == 0))
						attacker = 0;
				}
				else
				{
					m_npc->m_npcUpdater.AddEnemy(ch, msg->p0, 0);
				}
				// 0x560280: what the monster's skills with IF_GROUNDATTACKCHECK and IF_HEAVYDAMAGE wait for
				CSkillTypeInfo* const skillType = g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)msg->p4);
				if (skillType != NULL && skillType->GetType() == SKILLTYPE_TOGROUND)
					m_npc->m_npcSkill.SetTrigger(CNPCSkill::TRIGGER_GROUNDATTACK, attacker, 0);
				if (msg->p0 != 0)
					m_npc->m_npcSkill.SetTrigger(CNPCSkill::TRIGGER_HEAVYDAMAGE, attacker, msg->p0);
				CCharacterMgr::GetObj()->SendMsg(m_npc, attacker, CM_PROCESSEFFECT_ATTACK, msg->p0, msg->p3, msg->p2,
					MSGpar::CVar());
			}
			if (m_npc->m_characterInfo.hp <= 0)
			{
				CCharacterMgr::GetObj()->SendMsg(NULL, attacker, CM_PROCESSEFFECT_KILL, (int)m_npc, msg->p3, msg->p4,
					MSGpar::CVar());
				if (m_npc->GetType() == NPC_MOB_TYPE && ((CNpcMob*)m_npc)->m_SvrScriptAppID != 0)
					NLuaMonsterAIMgr::GetObj()->InsertMSG_DEAD(((CNpcMob*)m_npc)->m_SvrScriptAppID,
						ch != NULL ? ch->GetAccountID() : 0);
				if (ch != NULL && ch->GetType() == PC_TYPE && (unsigned long)msg->p4 > 0)  // 0x560356
				{
					CPC* const killerPC = static_cast<CPC*>(ch);
					UpdateAchievement(killerPC, ACHEVENT_KILL_BY_SKILL, 1, msg->p4);
					int maxHP = 0;
					m_npc->GetParameterValue(VAR_MAXHP, maxHP);
					if (maxHP <= oldHP && (unsigned long)oldHP <= (unsigned long)msg->p0)
					{
						UpdateAchievement(killerPC, ACHEVENT_KILL_BY_SKILL_AT_ONCE, 1);
						UpdateAchievement(killerPC, ACHEVENT_KILL_BY_SKILL_MONSTER_AT_ONCE, 1, m_npc->m_characterInfo.job);
					}
				}
				m_npc->OnDead(attacker , msg->m_unknown28, msg->m_unknown2c);  // 0x50b609: after the monster AI is told
				return 0;
			}
			if (m_npc->m_currentState != BERSERK_ST && m_npc->IsDamageMotionPossible() && ch != NULL)
				m_npc->m_npcUpdater.Stop();
			m_npc->UpdateParameterValue(VAR_HP, 0);
			int bodyState = m_npc->GetBodyState();
			if (bodyState == BODYSTATE_FREEZING || bodyState == BODYSTATE_STONECURSE || bodyState == BODYSTATE_SLEEP)
				CCharacterMgr::GetObj()->SendMsg(NULL, m_npc, CM_TIME_BODYSTATE, 0, 0, 0 , MSGpar::CVar());
			else if (m_npc->m_currentState == ABNORMAL_ST)
				m_npc->SetCurrentFSMState(0);
			COMMAND_QUEUE command;
			if (inputType == 7)
				command.commandID = INPUT_NO(0x25);
			else
				command.commandID = INPUT_NO(0x24);
			if (inputType == INPUT_NO(0x26))
			{
				if ((unsigned long)msg->p1 < 2 || (unsigned long)msg->p1 > 10)
					msg->p1 = 2;
				command.executionTime = m_npc->GetAttackedMotionTime() + timeGetTime() + (msg->p1 - 1) * 200;
			}
			else
			{
				command.executionTime = m_npc->GetAttackedMotionTime() + timeGetTime();
			}
			command.sender = attacker;
			m_npc->InsertCommand(&command);
			return 0;
		}
	case INPUT_NO(0x24):
		inputType = 6;
		return 1;
	case INPUT_NO(0x25):
		inputType = 7;
		return 1;
	case INPUT_NO(0x28):
		m_npc->UpdateParameterValue(VAR_SPEEDAMOUNT, (unsigned long)msg->p0);
		return 0;
	case INPUT_NO(0x2b):
		if (m_npc->m_currentState == DEAD_ST)
			return 0;
		CCharacterMgr::GetObj()->SendMsg(m_npc, m_npc, CM_HEAL_HP, msg->p0, 0, 0 , MSGpar::CVar());
		m_npc->NotifyUseSkill(SKID_AL_HEAL, m_npc->GetAccountID(), 0, (AEGIS_USESKILL_LEVEL)msg->p0, true);
		return 0;
	case INPUT_NO(0x2d):
		if (m_npc->IsFailStartUseSkill() == true)
		{
			m_npc->m_npcSkill.EndUseSkill((unsigned short)msg->p0);
			return 0;
		}
		if (m_npc->m_currentState == DEAD_ST)
			return 0;
		m_npc->OnUseSkill((unsigned short)msg->p0, msg->p2, msg->p1, msg->p3, msg->p4);
		return 0;
	case INPUT_NO(0x2e):
		if (m_npc->IsFailStartUseSkill() == true)
		{
			m_npc->m_npcSkill.EndUseSkill((unsigned short)msg->p0);
			return 0;
		}
		if (m_npc->m_currentState == DEAD_ST)
			return 0;
		{
			m_npc->OnUseGroundSkill(msg->p0, msg->p1, msg->p2, msg->p3, msg->p4);
		}
		return 0;
	case INPUT_NO(0x30):
		{
			struct
			{
				int par;
				short x;
				short y;
				char mapName[16];
			} outpar;
			strncpy(outpar.mapName, (const char*)msg->p0, 16);
			outpar.x = (short)msg->p1;
			outpar.y = (short)msg->p2;
			outpar.par = msg->p3;
			CCharacterMgr::GetObj()->SendMsg(NULL, m_npc, CM_MAPMOVE, (int)&outpar, 3, 0 , MSGpar::CVar());
			return 0;
		}
	default:
		return 1;
	}
}

// OFFSET: 0x00562F12
// FUNCTION: fn_07334
void CNPCStateUpdater::SetFSM(CFSM* fsm)
{
	m_fsm = fsm;
}

// OFFSET: 0x005626ED
// FUNCTION: fn_07321
void CNPCStateUpdater::OnMoveToMyOwner(unsigned long outputState)
{
	const unsigned int myType = m_npc->GetType();
	int checkDistance;
	unsigned long findType;
	switch (myType)
	{
	case 7:
		checkDistance = 9;
		findType = 0;
		break;
	case 8:
	case 9:
	case 10:
	case 13:
		checkDistance = 0x12;
		findType = 0;
		break;
	default:
		findType = 1;
		checkDistance = 9;
		break;
	}
	const unsigned long parentAID = m_npc->m_myParentAID;
	CCharacter* owner = CCharacterMgr::GetObj()->FindCharacter(parentAID, findType);
	if (owner != NULL)
	{
		int xPos;
		int yPos;
		owner->GetParameterValue(VAR_CURXPOS, xPos);
		owner->GetParameterValue(VAR_CURYPOS, yPos);
		if ((myType == 7 || myType == 10 || myType == 13) && m_npc->IsMyArea(owner, checkDistance) == 0)
		{
			m_npc->m_npcUpdater.RemoveSectionMgr();
#pragma pack(push, 1)
			struct PACKET_ZC_NOTIFY_VANISH
			{
				short PacketType;
				unsigned long GID;
				unsigned char type;
			} packet;
#pragma pack(pop)
			packet.PacketType = HEADER_ZC_NOTIFY_VANISH;
			packet.GID = m_npc->GetAccountID();
			packet.type = 0;
			m_npc->MultiCast((char*)&packet, sizeof(packet) , 25);
			if (owner->m_mapRes != NULL && owner->m_mapRes != m_npc->m_mapRes)
			{
				memcpy_s(m_npc->m_characterInfo.mapName, 16, owner->m_mapRes->m_mapName, 16);
				m_npc->m_characterInfo.mapID = owner->m_mapRes->GetID();
				CMapRes* mapRes = owner->m_mapRes;
				m_npc->m_mapRes = mapRes;
			}
			if (m_npc->m_npcUpdater.InitPosition(xPos, yPos, 0) == 0)
				CCharacterMgr::GetObj()->SendMsg(NULL, m_npc, CM_DISAPPEAR, 0, 0, 0, MSGpar::CVar());
			return;
		}
		m_npc->m_mapRes->GetRandomPos(xPos, yPos, 1, 3, m_npc->GetAccountID());
		if (xPos == m_npc->m_pathInfo.m_moveInfo.xPos && yPos == m_npc->m_pathInfo.m_moveInfo.yPos)
			return;
		if (myType == 8 || myType == 9)
		{
			int myX;
			int myY;
			m_npc->GetParameterValue(VAR_CURXPOS, myX);
			m_npc->GetParameterValue(VAR_CURYPOS, myY);
			int dx = abs(xPos - myX);
			int dy = abs(yPos - myY);
			if (dx + dy > 0x18)
			{
				dx = dx * 0x18 / (dx + dy);
				int scaledY = dy * 0x18 / (dy + dx);
				xPos = xPos >= myX ? myX + dx : myX - scaledY;
				yPos = yPos >= myY ? myY + scaledY : myY - scaledY;
			}
		}
		PACKET_CZ_REQUEST_MOVE packet;
		packet.dest[0] = (unsigned char)(xPos >> 2);
		packet.dest[1] = (unsigned char)(((yPos >> 4) & 0x3f) | (xPos << 6));
		packet.dest[2] = (unsigned char)(yPos << 4);
		if (m_npc->OnMove(&packet))
			m_npc->SetCurrentFSMState(outputState);
	}
	else
		Disappear(0, 0);
}

// OFFSET: 0x0055FB04
// FUNCTION: fn_07294
int CNPCStateUpdater::DirectPathCheck(CCharacter* target, CNPC* npc)
{
	if (target == NULL)
	{
		if (npc == NULL)
			return 0;
		target = CCharacterMgr::GetObj()->FastFindCharacter(npc->m_npcStateUpdater.m_npcStateInfo.enemyAID);
		if (target == NULL)
			return 0;
	}
	if (m_npc->IsDirectPath(target, 0) == 0)
		return 0;
	return 1;
}

// OFFSET: 0x00562B1C
// FUNCTION: fn_07324
void CNPCStateUpdater::OnRevengeRandom(unsigned long outputState)
{
	CCharacter* enemy = m_npc->m_npcUpdater.GetNeighborEnemy(max(1, m_npc->GetAttackRange() - m_npc->m_asDelta));
	if (enemy != NULL && DirectPathCheck(enemy, NULL) == 1)
		RevengeEnemy(enemy, outputState);
	else
		m_npc->SetCurrentFSMState(0);  // 0x50bbdb
}

// OFFSET: 0x00562298
// FUNCTION: fn_07315
void CNPCStateUpdater::OnCallTouchNpcEvent(CNPC* npc, unsigned long outputState)
{
	if (npc == NULL)
		return;
	CZNPC2Msg msg;
	msg.SetMsgID(ZNPC2MSG_CALLEVENT);
	msg.par1 = 8;
	g_npcSvr.SendMsg(npc->GetAccountID(), m_npc->GetAccountID(), &msg);
	m_npc->SetCurrentFSMState(outputState);
}

// OFFSET: 0x00562114
// FUNCTION: fn_07313
void CNPCStateUpdater::OnCallTouchEvent2(CPC* pc, unsigned long outputState)
{
	if (pc != NULL && m_npc->IsCinematic() && !pc->IsNpcShown(m_npc))  // 0x56212c
		return;
	if (pc == NULL)
		return;
	if (!g_npcSvr.IsExistScriptEvent(m_npc->GetAccountID(), 9))
		return;
	if (pc->m_eventNo != 0)
		g_npcSvr.CancelEvent(pc->m_eventNo);
	CZNPC2Msg msg;
	msg.SetMsgID(ZNPC2MSG_CALLEVENT);
	msg.par1 = 9;
	int eventNo = g_npcSvr.SendMsg(pc->GetAccountID(), m_npc->GetAccountID(), &msg);
	if (eventNo != 0)
	{
		pc->m_eventNo = eventNo;
		pc->m_dynamicNpc.SetInUse(m_npc->GetAccountID());  // 0x5621bf
	}
	m_npc->SetCurrentFSMState(outputState);
}

// how a quest's item is given (OnAddItem's last parameter)
#define QUESTDROP_HIRETYPE 2
// OFFSET: 0x00561078
// FUNCTION: fn_07302
void CNPCStateUpdater::GiveQuestDropItem(CPC* in_cpKiller)
{
	if (in_cpKiller->m_characterInfo.GroupID == 0)
	{
		P2_QUEST_MAP& quests = P2_QuestMap(in_cpKiller);
		for (P2_QUEST_MAP::iterator iter = quests.begin(); iter != quests.end(); ++iter)
		{
			const bool isFinished = iter->second->m_isFinished;
			if (isFinished == true)
				continue;
			std::tr1::tuple<bool, int, ITEMID> ret =
				g_questEventMgr.FindDropItem(m_npc->m_characterInfo.job, iter->first);
			if (!std::tr1::get<0>(ret))
				continue;
			if (std::tr1::get<1>(ret) > GetServerRandom(0, 20000) % 100)
				in_cpKiller->OnAddItem(std::tr1::get<2>(ret), 0, 1, 0, false, QUESTDROP_HIRETYPE);
		}
		return;
	}
	for (std::list<unsigned long>::iterator iter = in_cpKiller->m_groupMember.begin();
		iter != in_cpKiller->m_groupMember.end(); ++iter)
	{
		CPC* member = (CPC*)CCharacterMgr::GetObj()->FindCharacter(*iter, 0);
		if (member == NULL || in_cpKiller->IsMyArea(member, 18) != 1 || member->GetState() == CHARACTER_STATE_DEAD)
			continue;
		P2_QUEST_MAP& quests = P2_QuestMap(member);
		for (P2_QUEST_MAP::iterator iter2ND = quests.begin(); iter2ND != quests.end(); ++iter2ND)
		{
			const bool isFinished = iter2ND->second->m_isFinished;
			if (isFinished == true)
				continue;
			std::tr1::tuple<bool, int, ITEMID> ret =
				g_questEventMgr.FindDropItem(m_npc->m_characterInfo.job, iter2ND->first);
			if (!std::tr1::get<0>(ret))
				continue;
			if (std::tr1::get<1>(ret) > GetServerRandom(0, 20000) % 100)
				member->OnAddItem(std::tr1::get<2>(ret), 0, 1, 0, false, QUESTDROP_HIRETYPE);
		}
	}
}

// 0x56124a: the quests whose item every monster drops
// OFFSET: 0x0056124A
// FUNCTION: fn_07303
void CNPCStateUpdater::GiveAllMonsterQuestDropItem(CPC* in_cpKiller)
{
	if (in_cpKiller->m_characterInfo.GroupID == 0)
	{
		P2_QUEST_MAP& quests = P2_QuestMap(in_cpKiller);
		for (P2_QUEST_MAP::iterator iter = quests.begin(); iter != quests.end(); ++iter)
		{
			if (g_questEventMgr.IsDropItemAllMonster(iter->first) == false)
				continue;
			const bool isFinished = iter->second->m_isFinished;
			if (isFinished == true)
				continue;
			const std::tr1::tuple<bool, int, ITEMID> ret = g_questEventMgr.FindDropItemAllMonster(iter->first);
			if (!std::tr1::get<0>(ret))
				continue;
			if (std::tr1::get<1>(ret) > GetServerRandom(0, 20000) % 100)
				in_cpKiller->OnAddItem(std::tr1::get<2>(ret), 0, 1, 0, false, QUESTDROP_HIRETYPE);
		}
		return;
	}
	for (std::list<unsigned long>::iterator iter = in_cpKiller->m_groupMember.begin();
		iter != in_cpKiller->m_groupMember.end(); ++iter)
	{
		CPC* member = (CPC*)CCharacterMgr::GetObj()->FindCharacter(*iter, 0);
		if (member == NULL || in_cpKiller->IsMyArea(member, 18) != 1 || member->GetState() == CHARACTER_STATE_DEAD)
			continue;
		P2_QUEST_MAP& quests = P2_QuestMap(member);
		for (P2_QUEST_MAP::iterator iter2ND = quests.begin(); iter2ND != quests.end(); ++iter2ND)
		{
			if (g_questEventMgr.IsDropItemAllMonster(iter2ND->first) == false)
				continue;
			const bool isFinished = iter2ND->second->m_isFinished;
			if (isFinished == true)
				continue;
			const std::tr1::tuple<bool, int, ITEMID> ret = g_questEventMgr.FindDropItemAllMonster(iter2ND->first);
			if (!std::tr1::get<0>(ret))
				continue;
			if (std::tr1::get<1>(ret) > GetServerRandom(0, 20000) % 100)
				member->OnAddItem(std::tr1::get<2>(ret), 0, 1, 0, false, QUESTDROP_HIRETYPE);
		}
	}
}

// folded in the base build into CFTToken::GetLine (a getter of +0x24); body = stub's, read
CFSM* CNPCStateUpdater::GetFSM()
{
	return m_fsm;
}

