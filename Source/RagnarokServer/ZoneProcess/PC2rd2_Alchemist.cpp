// PC2rd2_Alchemist.obj: the Alchemist's Call Homunculus (base build PDB).
#include "PC.h"
#include "NpcHomun.h"
#include "MonParameterMgr.h"
#include "ZoneProcessStuff.h"
#include "ZoneEnums.h"
#include "AsyncDBWork/FamilyHomunADBWorks.h"

void SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(CPC* const in_cpPlayer, int in_SKID, int in_ITID, int in_Count);

// OFFSET: 0x004B7CCC
// FUNCTION: fn_04541
int CPC::AM_CALLHOMUN(int in_SPCost, const __int64 in_Level)
{
	short callable = m_pcBattle.IsCallableHomun();
	if (callable != 0)
	{
		if (callable == 1)
		{
			if (ConsumeItem(7142, 1, 0, 0) == 0)
			{
				SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(this, SKID_AM_CALLHOMUN, 7142, 1);
				return 0;
			}
			unsigned long monsterID = GetServerRandom(1, 8) + 6000;
			CNPC* homun = CallMonster(monsterID, m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos,
				m_characterInfo.mapName, g_monParameter.GetMonsterName(monsterID), GetAccountID(), GetCharacterID(), 34);
			if (homun == 0)
				return 0;
			UpdateParameterValue(VAR_SP, -in_SPCost);
			static_cast<CNpcHomun*>(homun)->InitProperty();
			homun->SetSpeed(GetSpeed());
			m_pcBattle.m_myHomunID = homun->GetAccountID();
			HOMUN_DBINFO info;
			static_cast<CNpcHomun*>(homun)->UpdateHomunDBInfo(&info);
			{
				NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::InsertHomun);
				if (work.Get() != NULL)
				{
					static_cast<CInsertHomunADBWork*>(work.Get())->Init(GetAccountID(), GetCharacterID(), &info);
					CAsyncWorkMgr::GetObj()->Request(work);
				}
			}
			UpdateAchievement(this, ACHEVENT_CREATOR, 1);
			return 1;
		}
		else
		{
			CNpcHomun* called = m_pcBattle.CallHomun(1);
			if (called == NULL)
				return 0;
			UpdateParameterValue(VAR_SP, -in_SPCost);
			called->UpdateParameterValue(VAR_HP, called->GetMaxHP());
			UpdateAchievement(this, ACHEVENT_CREATOR, 1);
			return 1;
		}
	}
	return 0;
}
