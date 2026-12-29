// The guild skills' type information (GuildSkillTypeInfo.obj): Init and OnMsg of each.
#include "SkillTypeInfo.h"
#include "SkillID.h"
#include "CharacterMgr.h"
#include "Character.h"
#include "MSG_TYPE.h"
#include "ZoneEnums.h"
#include "Skills/SK_GD_APPROVAL.h"
#include "STRUCT_SK_INTVALUE.h"
#include "Skills/SK_GD_KAFRACONTRACT.h"
#include "Skills/SK_GD_GUARDRESEARCH.h"
#include "Skills/SK_GD_GUARDUP.h"
#include "Skills/SK_GD_EXTENSION.h"
#include "Skills/SK_GD_LEADERSHIP.h"
#include "Skills/SK_GD_GLORYWOUNDS.h"
#include "Skills/SK_GD_SOULCOLD.h"
#include "Skills/SK_GD_HAWKEYES.h"
#include "Skills/SK_GD_BATTLEORDER.h"
#include "Skills/SK_GD_REGENERATION.h"
#include "Skills/SK_GD_RESTORE.h"
#include "Skills/SK_GD_EMERGENCYCALL.h"
#include "Skills/SK_GD_DEVELOPMENT.h"
#include "Skills/SK_GD_ITEMEMERGENCYCALL.h"

#include "AegisChanges.h"

// OFFSET: 0x006E6D00
// FUNCTION: fn_18763
void SK_GD_APPROVAL::Init()
{
	m_SKID = SKID_GD_APPROVAL;
	this->SetType(0);
}

// OFFSET: 0x006E6F30
// FUNCTION: fn_18782
int SK_GD_APPROVAL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
	return 0;
}

// OFFSET: 0x006E6DDC
// FUNCTION: fn_18774
void SK_GD_KAFRACONTRACT::Init()
{
	m_SKID = SKID_GD_KAFRACONTRACT;
	this->SetType(0);
}

// FOLDED: fn_18782
int SK_GD_KAFRACONTRACT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
	return 0;
}

// FOLDED: fn_18782
int SK_GD_GUARDRESEARCH::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
	return 0;
}

// OFFSET: 0x006E6D78
// FUNCTION: fn_18769
void SK_GD_GUARDRESEARCH::Init()
{
	m_SKID = SKID_GD_GUARDRESEARCH;
	this->SetType(0);
}

// OFFSET: 0x006E6D8C
// FUNCTION: fn_18770
void SK_GD_GUARDUP::Init()
{
	m_SKID = SKID_GD_GUARDUP;
	this->SetType(0);
}

// OFFSET: 0x006E7152
// FUNCTION: fn_18790
int SK_GD_GUARDUP::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	if (skLevel <= 0)
		return 0;
	switch (MsgID)
	{
	case SM_GETINFO_SKILL:
		return skLevel * 2 + 8;
	case SM_GETINFO_SKILL1:
		return skLevel * 2 + 3;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x006E6D50
// FUNCTION: fn_18767
void SK_GD_EXTENSION::Init()
{
	m_SKID = SKID_GD_EXTENSION;
	this->SetType(0);
}

// OFFSET: 0x006E711A
// FUNCTION: fn_18788
int SK_GD_EXTENSION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GETINFO_SKILL:
		return skLevel * 6 + 16;
	default:
		return 0;
	}
}

// OFFSET: 0x006E6DF0
// FUNCTION: fn_18775
void SK_GD_LEADERSHIP::Init()
{
	m_SKID = SKID_GD_LEADERSHIP;
	this->SetType(0);
}

// OFFSET: 0x006E71D4
// FUNCTION: fn_18793
int SK_GD_LEADERSHIP::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GETINFO_SKILL:
		return 13;
	case SM_GETINFO_SKILL1:
		return skLevel;
	default:
		return 0;
	}
}

// OFFSET: 0x006E6D64
// FUNCTION: fn_18768
void SK_GD_GLORYWOUNDS::Init()
{
	m_SKID = SKID_GD_GLORYWOUNDS;
	this->SetType(0);
}

// OFFSET: 0x006E7132
// FUNCTION: fn_18789
int SK_GD_GLORYWOUNDS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GETINFO_SKILL:
		return 15;
	case SM_GETINFO_SKILL1:
		return skLevel;
	default:
		return 0;
	}
}

// OFFSET: 0x006E6E2C
// FUNCTION: fn_18778
void SK_GD_SOULCOLD::Init()
{
	m_SKID = SKID_GD_SOULCOLD;
	this->SetType(0);
}

// OFFSET: 0x006E72DA
// FUNCTION: fn_18796
int SK_GD_SOULCOLD::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GETINFO_SKILL:
		return 14;
	case SM_GETINFO_SKILL1:
		return skLevel;
	default:
		return 0;
	}
}

// OFFSET: 0x006E6DB4
// FUNCTION: fn_18772
void SK_GD_HAWKEYES::Init()
{
	m_SKID = SKID_GD_HAWKEYES;
	this->SetType(0);
}

// OFFSET: 0x006E71B4
// FUNCTION: fn_18792
int SK_GD_HAWKEYES::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GETINFO_SKILL:
		return 17;
	case SM_GETINFO_SKILL1:
		return skLevel;
	default:
		return 0;
	}
}

// OFFSET: 0x006E6D14
// FUNCTION: fn_18764
void SK_GD_BATTLEORDER::Init()
{
	m_SKID = SKID_GD_BATTLEORDER;
	this->SetType(4);
}

// OFFSET: 0x006E6F53
// FUNCTION: fn_18783
int SK_GD_BATTLEORDER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 5;
		data.data2 = 0x2bf20;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TO_RANGEGUILD, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	}
	return 0;
}

// OFFSET: 0x006E6E04
// FUNCTION: fn_18776
void SK_GD_REGENERATION::Init()
{
	m_SKID = SKID_GD_REGENERATION;
	this->SetType(4);
}

// OFFSET: 0x006E71F4
// FUNCTION: fn_18794
int SK_GD_REGENERATION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 0;
		data.data2 = 0;
		data.data3 = 0x493e0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TO_RANGEGUILD, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	}
	return 0;
}

// OFFSET: 0x006E6E18
// FUNCTION: fn_18777
void SK_GD_RESTORE::Init()
{
	m_SKID = SKID_GD_RESTORE;
	this->SetType(4);
}

// OFFSET: 0x006E7267
// FUNCTION: fn_18795
int SK_GD_RESTORE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 0x5a;
		data.data2 = 0;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TO_RANGEGUILD, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	}
	return 0;
}

// OFFSET: 0x006E6D3C
// FUNCTION: fn_18766
void SK_GD_EMERGENCYCALL::Init()
{
	m_SKID = SKID_GD_EMERGENCYCALL;
	this->SetType(4);
}

// OFFSET: 0x006E7062
// FUNCTION: fn_18786
int SK_GD_EMERGENCYCALL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data4 = par3;
		data.data1 = 0;
		data.data2 = 0;
		data.data3 = 0;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TO_GUILD, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	}
	return 0;
}

// FOLDED: fn_18786
int SK_GD_ITEMEMERGENCYCALL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 0;
		data.data2 = 0;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TO_GUILD, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	}
	return 0;
}

// OFFSET: 0x006E6D28
// FUNCTION: fn_18765
void SK_GD_DEVELOPMENT::Init()
{
	m_SKID = SKID_GD_DEVELOPMENT;
	this->SetType(0);
}

// OFFSET: 0x006E6DC8
// FUNCTION: fn_18773
void SK_GD_ITEMEMERGENCYCALL::Init()
{
	m_SKID = SKID_GD_ITEMEMERGENCYCALL;
	this->SetType(4);
}

// The guild skills whose numbers come from the skill script
#include "Skills/SK_GD_EMERGENCY_MOVE.h"
#include "Skills/SK_GD_CHARGESHOUT_FLAG.h"
#include "Skills/SK_GD_CHARGESHOUT_BEATING.h"
#include "MSG_TYPE.h"
#include "MapRes.h"

// OFFSET: 0x006E6FCC
// FUNCTION: fn_18784
int SK_GD_CHARGESHOUT_BEATING::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4)  // 0x6e6fcc
{
	if (MsgID == SM_USE_SKILL)
	{
		MSG_TYPE_SKILLDATA data;
		data.SKID = SKID_GD_CHARGESHOUT_BEATING;
		data.skLevel = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TO_GUILD2, receiver, targetID, (int)&data, MSGpar::CVar());
	}
	return 0;
}

// OFFSET: 0x006E6E40
// FUNCTION: fn_18779
int SK_GD_CHARGESHOUT_BEATING::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const  // 0x6e6e40
{
	if (ch->IsSiegeMode() == 0)
	{
		result = 0x24;
		return 0;
	}
	return 1;
}

// OFFSET: 0x006E7017
// FUNCTION: fn_18785
int SK_GD_CHARGESHOUT_FLAG::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4)  // 0x6e7017
{
	if (MsgID == SM_USE_SKILL)
	{
		MSG_TYPE_SKILLDATA data;
		data.SKID = SKID_GD_CHARGESHOUT_FLAG;
		data.skLevel = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TO_GUILD2, receiver, targetID, (int)&data, MSGpar::CVar());
	}
	return 0;
}

// OFFSET: 0x006E6E63
// FUNCTION: fn_18780
int SK_GD_CHARGESHOUT_FLAG::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const  // 0x6e6e63
{
	// 0x6e6e63: during a siege, on a place with free cells all around for the flag
	if (ch->IsSiegeMode() == 0)
	{
		result = 0x24;
		return 0;
	}
	CMapRes* mapRes = ch->m_mapRes;
	if (mapRes != NULL)
	{
		const int x = (int)ch->GetParameterValue64(VAR_CURXPOS);
		const int y = (int)ch->GetParameterValue64(VAR_CURYPOS);
		for (int i = -1; i <= 1; ++i)
		{
			for (int j = -1; j <= 1; ++j)
			{
				if (mapRes->IsMovableCell(x + i, y + j) == 0 || mapRes->IsArrowCrossCell(x + i, y + j) == 0)
				{
					result = 0x46;
					return 0;
				}
			}
		}
		return 1;
	}
	result = 0x46;
	return 0;
}

// OFFSET: 0x006E70CF
// FUNCTION: fn_18787
int SK_GD_EMERGENCY_MOVE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4)  // 0x6e70cf
{
	if (MsgID == SM_USE_SKILL)
	{
		MSG_TYPE_SKILLDATA data;
		data.SKID = SKID_GD_EMERGENCY_MOVE;
		data.skLevel = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPERSKILL_TO_GUILD2, receiver, targetID, (int)&data, MSGpar::CVar());
	}
	return 0;
}

// OFFSET: 0x006E6F03
// FUNCTION: fn_18781
int SK_GD_EMERGENCY_MOVE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const  // 0x6e6f03
{
	if (ch->m_mapRes != NULL && ch->m_mapRes->IsAgit())
		return 1;
	result = 0x57;
	return 0;
}

int SK_GD_EMERGENCY_MOVE::GetRange(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* info = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (info)->value.GetValue(in_SKLevel - 1);
}

int SK_GD_EMERGENCY_MOVE::GetLifeTM(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* info = (STRUCT_SK_INTVALUE*)GetInfo(10028);
	return (info)->value.GetValue(in_SKLevel - 1);
}

int SK_GD_EMERGENCY_MOVE::GetSpeed(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* info = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (info)->value.GetValue(in_SKLevel - 1);
}
