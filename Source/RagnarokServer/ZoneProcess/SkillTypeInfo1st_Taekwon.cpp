// The Taekwon skills' type information (SkillTypeInfo1st_Taekwon.obj): Init and OnMsg of the first one.
#include "../shared/AegisChanges.h"
#include "GameNames.h"
#include "PC.h"  // first: winsock2.h before windows.h
#include "SkillTypeInfo.h"
#include "SkillID.h"
#include "CharacterMgr.h"
#include "Character.h"
#include "MSG_TYPE.h"
#include "ZoneEnums.h"
#include "Skills/SK_TK_JUMPKICK.h"

// OFFSET: 0x006593FA
// FUNCTION: fn_14568
void SK_TK_JUMPKICK::Init()
{
	m_SKID = SKID_TK_JUMPKICK;
	this->SetType(1);
	m_attackRange = 9;
	m_pattern = 1;
}

// ASB6 0x5d2ec7: a Star Gladiator can't use it
// OFFSET: 0x00659426
// FUNCTION: fn_14569
int SK_TK_JUMPKICK::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (target == NULL)
		return 0;
	if (ch->GetType() == PC_TYPE && CPC::GetCategorySecondJob(((CPC*)ch)->m_characterInfo.job) == JT_LINKER)
	{
		((CPC*)ch)->SkillUseAck(SKID_TK_JUMPKICK, 0, false, USESKILL_FAIL_CONDITION);
		result = 70;
		return 0;
	}
	return 1;
}

// OFFSET: 0x00659481
// FUNCTION: fn_14570
int SK_TK_JUMPKICK::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 3) * 10;
		data.data2 = 100;
		data.data3 = 3;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATTSKILL_TOCHAR22_1, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}
