// SkillTypeInfo2rd2_Alchemist.obj: the Alchemist's homunculus summoning skills (base build PDB). The base build's ICF
// kept one IsSpellConditionGratify for both classes, under SK_AM_CALLHOMUN's name.
#include "../shared/AegisChanges.h"
#include "GameNames.h"
#include "PC.h"
#include "SkillID.h"
#include "CharacterMgr.h"
#include "Character.h"
#include "MSG_TYPE.h"
#include "ZoneEnums.h"
#include "Skills/SK_AM_CALLHOMUN.h"
#include "Skills/SK_AM_RESURRECTHOMUN.h"

// OFFSET: 0x006644F7
// FUNCTION: fn_15153
void SK_AM_RESURRECTHOMUN::Init()
{
	m_SKID = SKID_AM_RESURRECTHOMUN;
	this->SetType(4);
}

// OFFSET: 0x00664553
// FUNCTION: fn_15155
int SK_AM_RESURRECTHOMUN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID,
	int par3, MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 20;
		data.data2 = 0;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TOSELF22_2, receiver, targetID, (int)&data,
			MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15154
int SK_AM_RESURRECTHOMUN::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level,
	int& result) const
{
	if (ch->GetType() == PC_TYPE && ch->GetEffective(EFST_GROOMY, 0))
	{
		((CPC*)ch)->SendZCMsg(MSI_NOTUSE_GROOMY);
		result = 70;
		return 0;
	}
	return 1;
}

// OFFSET: 0x006644E3
// FUNCTION: fn_15152
void SK_AM_CALLHOMUN::Init()
{
	m_SKID = SKID_AM_CALLHOMUN;
	this->SetType(4);
}

// OFFSET: 0x0066450B
// FUNCTION: fn_15154
int SK_AM_CALLHOMUN::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE && ch->GetEffective(EFST_GROOMY, 0))
	{
		((CPC*)ch)->SendZCMsg(MSI_NOTUSE_GROOMY);
		result = 70;
		return 0;
	}
	return 1;
}
