// LTCG passes the player in eax to every function here.
#include <stdlib.h>
#include "PC.h"
#include "CPCFriendClass.h"
#include "MapRes.h"
#include "NPC.h"
#include "ZoneEnums.h"
#include "CharacterMgr.h"
#include "NPC.h"

// OFFSET: 0x0047BB05
// FUNCTION: fn_03642
void CPCFriendClass::SPRecoveryProhibitionSet(CPC* in_cpPlayer)
{
	in_cpPlayer->m_SPAmount.RecoveryProhibitionSet();
}

// OFFSET: 0x0047BAF3
// FUNCTION: fn_03641
void CPCFriendClass::SPRecoveryProhibitionReset(CPC* in_cpPlayer)
{
	in_cpPlayer->m_SPAmount.RecoveryProhibitionReset();
}

// OFFSET: 0x0047B9DE
// FUNCTION: fn_03637
void CPCFriendClass::HPRecoveryProhibitionSet(CPC* in_cpPlayer)
{
	in_cpPlayer->m_HPAmount.RecoveryProhibitionSet();
}

// OFFSET: 0x0047BA19
// FUNCTION: fn_03639
void PurchaseMarketItem(CPC* in_cpPlayer, const std::vector<CPCItemInventoryMgr::CZ_MARKET_ITEM>& in_items)
{
	in_cpPlayer->m_pcitemInventoryMgr.PurchaseMarketItem(in_items);
}

// OFFSET: 0x0047B9CC
// FUNCTION: fn_03636
void CPCFriendClass::HPRecoveryProhibitionReset(CPC* in_cpPlayer)
{
	in_cpPlayer->m_HPAmount.RecoveryProhibitionReset();
}

// OFFSET: 0x0047BB17
// FUNCTION: fn_03643
void CPCFriendClass::SetPERSONAL_INFOMATION(CPC* in_cpPlayer, bool in_isPCBang, int in_PayType,
	int in_ConnectionArea, int in_ConnectionState, int in_EventNum, unsigned long in_ConnectionTime,
	short in_PremiumType, short in_PremiumType2, int in_MaxStoreCnt, int in_ExpFactor, int in_DeathFactor,
	int in_DropFactor, const PACKET_ZC_PERSONAL_INFOMATION::DETAIL_EXP_INFO& in_PCBang,
	const PACKET_ZC_PERSONAL_INFOMATION::DETAIL_EXP_INFO& in_Premium,
	const PACKET_ZC_PERSONAL_INFOMATION::DETAIL_EXP_INFO& in_Tplus)
{
	in_cpPlayer->m_PersonalInfo.isPCBang = in_isPCBang;
	in_cpPlayer->m_PersonalInfo.PayType = in_PayType;
	in_cpPlayer->m_PersonalInfo.ConnectionArea = in_ConnectionArea;
	in_cpPlayer->m_PersonalInfo.ConnectionState = in_ConnectionState;
	in_cpPlayer->m_PersonalInfo.EventNum = in_EventNum;
	in_cpPlayer->m_PersonalInfo.ConnectionTime = in_ConnectionTime;
	in_cpPlayer->m_PersonalInfo.PremiumType = in_PremiumType;
	in_cpPlayer->m_PersonalInfo.PremiumType2 = in_PremiumType2;
	in_cpPlayer->m_PersonalInfo.MaxStoreCnt = in_MaxStoreCnt;
	// the servers send percent; CGVar::GetDenominatorData is 100000
	in_cpPlayer->m_PersonalInfo.ExpFactor = in_ExpFactor * 1000;
	in_cpPlayer->m_PersonalInfo.DeathFactor = in_DeathFactor * 1000;
	in_cpPlayer->m_PersonalInfo.DropFactor = in_DropFactor * 1000;
	in_cpPlayer->m_PersonalInfo.m_PCBangFactor.m_nExp = in_PCBang.Exp * 1000;
	in_cpPlayer->m_PersonalInfo.m_PCBangFactor.m_nDeath = in_PCBang.Death * 1000;
	in_cpPlayer->m_PersonalInfo.m_PCBangFactor.m_nDrop = in_PCBang.Drop * 1000;
	in_cpPlayer->m_PersonalInfo.m_PremiumFactor.m_nExp = in_Premium.Exp * 1000;
	in_cpPlayer->m_PersonalInfo.m_PremiumFactor.m_nDeath = in_Premium.Death * 1000;
	in_cpPlayer->m_PersonalInfo.m_PremiumFactor.m_nDrop = in_Premium.Drop * 1000;
	in_cpPlayer->m_PersonalInfo.m_Tplus.m_nExp = in_Tplus.Exp * 1000;
	in_cpPlayer->m_PersonalInfo.m_Tplus.m_nDeath = in_Tplus.Death * 1000;
	in_cpPlayer->m_PersonalInfo.m_Tplus.m_nDrop = in_Tplus.Drop * 1000;
}

// 0x48d3c5: a cell is within a distance of the area of one of the map's warps
// OFFSET: 0x0048D3C5
// FUNCTION: fn_04040
bool CPCFriendClass::IsWarpNPCAround(int in_xPos, int in_yPos, int in_Range, CMapRes* in_cpMapRes)
{
	const std::vector<CNPC*> warps = CCharacterMgr::GetObj()->GetWarpNpcList(in_cpMapRes);
	for (std::vector<CNPC*>::const_iterator it = warps.begin(); it != warps.end(); ++it)
	{
		CNPC* npc = *it;
		struct
		{
			int x;
			int y;
			int xSize;
			int ySize;
		} info;
		npc->GetParameterValue(VAR_CURXPOS, info.x);
		npc->GetParameterValue(VAR_CURYPOS, info.y);
		npc->GetParameterValue(VAR_NPCXSIZE, info.xSize);
		npc->GetParameterValue(VAR_NPCYSIZE, info.ySize);
		if (abs(info.x - in_xPos) <= in_Range + info.xSize && abs(info.y - in_yPos) <= in_Range + info.ySize)
			return true;
	}
	return false;
}

// OFFSET: 0x0047B491
// FUNCTION: fn_03629
bool CPCFriendClass::CheckNPCAround(int in_xPos, int in_yPos, CMapRes* in_cpMapRes, int in_Range)
{
	NEIGHBORHOOD_SECTION result = { NULL, NULL, NULL, NULL };
	in_cpMapRes->m_sectionMgr.GetNeighborhoodSections(in_xPos, in_yPos, in_Range, &result);

	for (int i = 0; i < 4; ++i)
	{
		if (result.section[i] == NULL)
			continue;

		std::vector<CCharacter*>& section = *result.section[i];
		for (std::vector<CCharacter*>::iterator iter = section.begin(); iter != section.end(); ++iter)
		{
			CCharacter* ch = *iter;
			if (ch == NULL)
				continue;

			if (ch->GetType() == NPC_EVT_TYPE || ch->GetType() == NPC_TYPE)
			{
				int x = 0;
				int y = 0;
				ch->GetParameterValue(VAR_CURXPOS, x);
				ch->GetParameterValue(VAR_CURYPOS, y);
				if (abs(in_xPos - x) <= in_Range && abs(in_yPos - y) <= in_Range && !static_cast<CNPC*>(ch)->m_isDynamic)
					return true;
			}
		}
	}

	return false;
}

// OFFSET: 0x0047B563
// FUNCTION: fn_03630
bool CPCFriendClass::CheckNPCAround(CPC* in_cpPlayer)
{
	if (in_cpPlayer == NULL)
		return false;

	CMapRes* mapRes = in_cpPlayer->GetMapRes();
	if (mapRes == NULL)
		return false;

	return CheckNPCAround(in_cpPlayer->m_pathInfo.m_moveInfo.xPos, in_cpPlayer->m_pathInfo.m_moveInfo.yPos, mapRes, 3);
}
