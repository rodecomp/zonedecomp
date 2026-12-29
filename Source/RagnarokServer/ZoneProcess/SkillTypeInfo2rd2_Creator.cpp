// The Creator's skills' type information (SkillTypeInfo2rd2_Creator.obj): Init and OnMsg of the first one.
#include "PC.h"  // first: winsock2.h before windows.h
#include "SkillTypeInfo.h"
#include "SkillID.h"
#include "CharacterMgr.h"
#include "Character.h"
#include "MSG_TYPE.h"
#include "ZoneEnums.h"
#include "Skills/SK_CR_CULTIVATION.h"

// OFFSET: 0x006645DF
// FUNCTION: fn_15156
void SK_CR_CULTIVATION::Init()
{
	m_SKID = SKID_CR_CULTIVATION;
	this->SetType(2);
	m_attackRange = 1;
}

// (PCPacketSend.cpp, no source)
void SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(CPC* const in_cpPlayer, int in_SKID, int in_ITID, int in_Count);

// ASB6 0x5dfa6e: the plant's item has to be there before the cast
// OFFSET: 0x00664601
// FUNCTION: fn_15157
int SK_CR_CULTIVATION::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != PC_TYPE)
		return 0;
	if (level == 1)
	{
		const int itemID = 0x399;
		if (!((CPC*)ch)->IsExistItem(itemID, 1, false))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_CR_CULTIVATION, itemID, 1);
			result = 70;
			return 0;
		}
	}
	else if (level == 2)
	{
		const int itemID = 0x389;
		if (!((CPC*)ch)->IsExistItem(itemID, 1, false))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_CR_CULTIVATION, itemID, 1);
			result = 70;
			return 0;
		}
	}
	else
		return 0;
	return 1;
}

// OFFSET: 0x00664667
// FUNCTION: fn_15158
int SK_CR_CULTIVATION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 0;
		data.data4 = 0;
		data.data5 = targetID;
		data.data6 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_GROUNDTYPE22_2, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}
