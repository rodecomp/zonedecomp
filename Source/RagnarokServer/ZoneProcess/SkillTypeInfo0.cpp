// The skills of no class (SkillTypeInfo0.obj): the buying store's type information.
#include "PC.h"
#include "SkillTypeInfo.h"
#include "SkillID.h"
#include "CharacterMgr.h"
#include "Character.h"
#include "CPCFriendClass.h"
#include "MSG_TYPE.h"
#include "ZoneEnums.h"
#include "Skills/SK_ALL_BUYING_STORE.h"

// (PCPacketSend.cpp, no source)
void SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(CPC* const in_cpPlayer, int in_SKID, int in_ITID, int in_Count);

// OFFSET: 0x00658FCF
// FUNCTION: fn_14559
void SK_ALL_BUYING_STORE::Init()
{
	m_attackRange = 1;
	m_SKID = SKID_ALL_BUYING_STORE;
	this->SetType(4);
	m_isEventSkill = 1;
}

// OFFSET: 0x00658FF9
// FUNCTION: fn_14560
int SK_ALL_BUYING_STORE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (CPCFriendClass::CheckNPCAround((CPC*)ch) == true)
		{
			result = 83;
			return 0;
		}
		else if (level > 1 && !((CPC*)ch)->IsExistItem(6377, 1, false))  // ASB6 0x5d28c5
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_ALL_BUYING_STORE, 6377, 1);
			result = 70;
			return 0;
		}
		else
		{
			return 1;
		}
	}
	else
	{
		result = 10;
	}
	return 0;
}

// OFFSET: 0x006590F8
// FUNCTION: fn_14563
int SK_ALL_BUYING_STORE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE_VENDING data;
		data.data1 = skLevel > 1 ? 5 : 2;
		data.data2 = par3;
		data.data3 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SKILL_BUYING_STORE, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}
