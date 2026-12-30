// HomunSKTypeInfo.obj: the homunculus' own skills (SK_HLIF_*, SK_HAMI_*, SK_HFLI_*, SK_HVAN_*) and the homunculus S skills
// (SK_MH_*): Init, OnMsg, value tables and cast conditions (base build PDB). Generated from the base build's code (cut

#include "AegisChanges.h"
#include "../../common/packet.h"
#include "PC.h"

#include "SkillTypeInfo.h"

#include "SkillTypeInfo2.h"

#include "SkillID.h"

#include "CharacterMgr.h"

#include "Character.h"

#include "CInstantVar.h"

#include "NpcHomun.h"

#include "MSG_TYPE.h"

#include "ZoneEnums.h"

#include "ZoneProcessStuff.h"

#include "Skills/SK_HAMI_BLOODLUST.h"

#include "Skills/SK_HAMI_CASTLE.h"

#include "Skills/SK_HAMI_DEFENCE.h"

#include "Skills/SK_HAMI_SKIN.h"

#include "Skills/SK_HFLI_FLEET.h"

#include "Skills/SK_HFLI_MOON.h"

#include "Skills/SK_HFLI_SBR44.h"

#include "Skills/SK_HFLI_SPEED.h"

#include "Skills/SK_HLIF_AVOID.h"

#include "Skills/SK_HLIF_BRAIN.h"

#include "Skills/SK_HLIF_CHANGE.h"

#include "Skills/SK_HLIF_HEAL.h"

#include "Skills/SK_HVAN_CAPRICE.h"

#include "Skills/SK_HVAN_CHAOTIC.h"

#include "Skills/SK_HVAN_EXPLOSION.h"

#include "Skills/SK_HVAN_INSTRUCT.h"

#include "Skills/SK_MH_ANGRIFFS_MODUS.h"

#include "Skills/SK_MH_CBC.h"

#include "Skills/SK_MH_EQC.h"

#include "Skills/SK_MH_ERASER_CUTTER.h"

#include "Skills/SK_MH_GOLDENE_FERSE.h"

#include "Skills/SK_MH_GRANITIC_ARMOR.h"

#include "Skills/SK_MH_HEILIGE_STANGE.h"

#include "Skills/SK_MH_LAVA_SLIDE.h"

#include "Skills/SK_MH_LIGHT_OF_REGENE.h"

#include "Skills/SK_MH_MAGMA_FLOW.h"

#include "Skills/SK_MH_MIDNIGHT_FRENZY.h"

#include "Skills/SK_MH_NEEDLE_OF_PARALYZE.h"

#include "Skills/SK_MH_OVERED_BOOST.h"

#include "Skills/SK_MH_PAIN_KILLER.h"

#include "Skills/SK_MH_POISON_MIST.h"

#include "Skills/SK_MH_PYROCLASTIC.h"

#include "Skills/SK_MH_SILENT_BREEZE.h"

#include "Skills/SK_MH_SILVERVEIN_RUSH.h"

#include "Skills/SK_MH_SONIC_CLAW.h"

#include "Skills/SK_MH_STAHL_HORN.h"

#include "Skills/SK_MH_STEINWAND.h"

#include "Skills/SK_MH_SUMMON_LEGION.h"

#include "Skills/SK_MH_TINDER_BREAKER.h"

#include "Skills/SK_MH_VOLCANIC_ASH.h"

#include "Skills/SK_MH_XENO_SLASHER.h"
#include "Skills/SK_MH_STYLE_CHANGE.h"


#define HOMUN_SPIRITS(h) ((int)static_cast<CNpcHomun*>(h)->m_spiritsTime.size())
#define HOMUN_COMBOTARGET(h) (static_cast<CNPC*>(h)->m_npcStateUpdater.m_npcStateInfo.enemyAID)

#pragma pack(push, 1)
struct AegisHomunFailPacket
{
	unsigned short PacketType;
	unsigned short SKID;
	unsigned long NUM;
	int ITID;  // 14 bytes in ASB7 (0x467054)
	unsigned char result;
	unsigned char cause;
};
#pragma pack(pop)


// OFFSET: 0x0046C1E0
// FUNCTION: fn_03145
inline void SendPacket_ZC_ACK_TOUSESKILL_FAIL_COMBOSKILL(CPC* const in_cpPlayer, int in_SKID, int in_Num)
{
	AegisHomunFailPacket packet;
	packet.PacketType = HEADER_ZC_ACK_TOUSESKILL;
	packet.SKID = (unsigned short)in_SKID;
	packet.NUM = in_Num;
	packet.result = 0;
	packet.cause = USESKILL_FAIL_COMBOSKILL;
	in_cpPlayer->Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x005A20AB
// FUNCTION: fn_09002
inline void SendPacket_ZC_ACK_TOUSESKILL_FAIL_SPIRITS(CPC* const in_cpPlayer, int in_SKID, int in_Num)
{
	AegisHomunFailPacket packet;
	packet.PacketType = HEADER_ZC_ACK_TOUSESKILL;
	packet.SKID = (unsigned short)in_SKID;
	packet.NUM = in_Num;
	packet.result = 0;
	packet.cause = USESKILL_FAIL_SPIRITS;
	in_cpPlayer->Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x005A0D68
// FUNCTION: fn_08964
void SK_HLIF_HEAL::Init()
{
	m_SKID = SKID_HLIF_HEAL;
	this->SetType(4);
}

// OFFSET: 0x005A1A93
// FUNCTION: fn_08993
int SK_HLIF_HEAL::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 4;
		data.data2 = 0;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPSKILL_TOSELF_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GET_POSTDELAY:
		return 2000;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A0D2C
// FUNCTION: fn_08961
void SK_HLIF_AVOID::Init()
{
	m_SKID = SKID_HLIF_AVOID;
	this->SetType(4);
}

// OFFSET: 0x005A18F1
// FUNCTION: fn_08990
int SK_HLIF_AVOID::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 10;
		data.data2 = (9 - skLevel) * 5000;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPSKILL_TOSELF_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GET_POSTDELAY:
		return 35000;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A0D40
// FUNCTION: fn_08962
void SK_HLIF_BRAIN::Init()
{
	m_SKID = SKID_HLIF_BRAIN;
	this->SetType(0);
}

// OFFSET: 0x005A199B
// FUNCTION: fn_08991
int SK_HLIF_BRAIN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GETINFO_SKILL:
		return skLevel;
	case SM_GETINFO_SKILL1:
		return skLevel * 3;
	case SM_GETINFO_SKILL2:
		return skLevel * 2;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A0D54
// FUNCTION: fn_08963
void SK_HLIF_CHANGE::Init()
{
	m_SKID = SKID_HLIF_CHANGE;
	this->SetType(4);
}

// OFFSET: 0x005A19E2
// FUNCTION: fn_08992
int SK_HLIF_CHANGE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 30;
		data.data2 = skLevel * 20;
		data.data3 = (skLevel * 120000) - 60000;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPSKILL_TOSELF_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GET_POSTDELAY:
		return (skLevel + 1) * 300000;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A0C7D
// FUNCTION: fn_08954
void SK_HAMI_CASTLE::Init()
{
	m_SKID = SKID_HAMI_CASTLE;
	this->SetType(4);
}

// OFFSET: 0x005A1463
// FUNCTION: fn_08983
int SK_HAMI_CASTLE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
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
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPSKILL_TOSELF_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A0C91
// FUNCTION: fn_08955
void SK_HAMI_DEFENCE::Init()
{
	m_SKID = SKID_HAMI_DEFENCE;
	this->SetType(4);
}

// OFFSET: 0x005A14EC
// FUNCTION: fn_08984
int SK_HAMI_DEFENCE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 1) * 5;
		data.data2 = (9 - skLevel) * 5000;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPSKILL_TOSELF_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GET_POSTDELAY:
		return 30000;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A0CA5
// FUNCTION: fn_08956
void SK_HAMI_SKIN::Init()
{
	m_SKID = SKID_HAMI_SKIN;
	this->SetType(0);
}

// OFFSET: 0x005A1599
// FUNCTION: fn_08985
int SK_HAMI_SKIN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GETINFO_SKILL2:
		return skLevel * 4;
	case SM_GETINFO_SKILL1:
		return skLevel * 5;
	case SM_GETINFO_SKILL:
		return skLevel * 2;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A0C69
// FUNCTION: fn_08953
void SK_HAMI_BLOODLUST::Init()
{
	m_SKID = SKID_HAMI_BLOODLUST;
	this->SetType(4);
}

// OFFSET: 0x005A13B2
// FUNCTION: fn_08982
int SK_HAMI_BLOODLUST::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 2) * 10;
		data.data2 = skLevel * 9;
		data.data3 = (skLevel * 120000) - 60000;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPSKILL_TOSELF_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GET_POSTDELAY:
		return skLevel * 300000;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A0CCD
// FUNCTION: fn_08958
void SK_HFLI_MOON::Init()
{
	m_SKID = SKID_HFLI_MOON;
	this->SetType(1);
	m_attackRange = 1;
	m_pattern = 1;
}

// OFFSET: 0x005A16B8
// FUNCTION: fn_08987
int SK_HFLI_MOON::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		short tbl[5] = { 1, 2, 2, 2, 3 };
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 1) * 110;
		data.data2 = 100;
		data.data3 = tbl[skLevel - 1];
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATKSKILL_TOCHAR_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GET_POSTDELAY:
		return 2000;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A0CB9
// FUNCTION: fn_08957
void SK_HFLI_FLEET::Init()
{
	m_SKID = SKID_HFLI_FLEET;
	this->SetType(4);
}

// OFFSET: 0x005A15E3
// FUNCTION: fn_08986
int SK_HFLI_FLEET::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 3;
		data.data2 = (skLevel + 1) * 5;
		data.data3 = (13 - skLevel) * 5000;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPSKILL_TOSELF_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GET_POSTDELAY:
		{
			short tbl[5] = { 60, 70, 80, 90, 120 };
			return tbl[skLevel];
		}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A0D18
// FUNCTION: fn_08960
void SK_HFLI_SPEED::Init()
{
	m_SKID = SKID_HFLI_SPEED;
	this->SetType(4);
}

// OFFSET: 0x005A1816
// FUNCTION: fn_08989
int SK_HFLI_SPEED::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = (skLevel + 1) * 10;
		data.data2 = (13 - skLevel) * 5000;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPSKILL_TOSELF_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GET_POSTDELAY:
		if (skLevel > 0)
		{
			short tbl[5] = { 60, 70, 80, 90, 120 };
			return tbl[skLevel];
		}
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A0CF6
// FUNCTION: fn_08959
void SK_HFLI_SBR44::Init()
{
	m_SKID = SKID_HFLI_SBR44;
	this->SetType(1);
	m_attackRange = 9;
}

// OFFSET: 0x005A177E
// FUNCTION: fn_08988
int SK_HFLI_SBR44::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = skLevel * 100;
		data.data2 = 5000;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATKSKILL_TOCHAR_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A0D7C
// FUNCTION: fn_08965
void SK_HVAN_CAPRICE::Init()
{
	m_SKID = SKID_HVAN_CAPRICE;
	this->SetType(1);
	m_attackRange = 9;
}

// OFFSET: 0x005A1B31
// FUNCTION: fn_08994
int SK_HVAN_CAPRICE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		unsigned short tbl[4] = { 19, 14, 20, 90 };
		MSG_TYPE4_FIVEDWORD data = { 0 };
		data.data1 = tbl[GetServerRandom(0, 3)];
		data.data2 = 0;
		data.data3 = skLevel;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATKSKILL_TOCHAR_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GET_POSTDELAY:
		return (skLevel + 9) * 200;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A1C14
// FUNCTION: fn_08995
int SK_HVAN_CHAOTIC::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		short tblA[5] = { 20, 50, 25, 50, 34 };
		short tblB[5] = { 30, 10, 50, 4, 33 };
		MSG_TYPE4_FIVEDWORD data = { 0 };
		data.data1 = GetServerRandom(1, skLevel);
		data.data2 = tblA[skLevel - 1];
		data.data3 = tblB[skLevel - 1];
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPSKILL_TOSELF_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	case SM_GETINFO_SKILL:
		return 3000;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A0D9E
// FUNCTION: fn_08966
void SK_HVAN_CHAOTIC::Init()
{
	m_SKID = SKID_HVAN_CHAOTIC;
	this->SetType(4);
}

// OFFSET: 0x005A0DC6
// FUNCTION: fn_08968
void SK_HVAN_INSTRUCT::Init()
{
	m_SKID = SKID_HVAN_INSTRUCT;
	this->SetType(0);
}

// OFFSET: 0x005A1DAD
// FUNCTION: fn_08997
int SK_HVAN_INSTRUCT::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GETINFO_SKILL2:
		return skLevel * 10;
	case SM_GETINFO_SKILL1:
		if (skLevel > 0)
		{
			short tbl[5] = { 1, 1, 3, 4, 4 };
			return tbl[skLevel - 1];
		}
		break;
	case SM_GETINFO_SKILL:
		if (skLevel > 0)
		{
			short tbl[5] = { 1, 2, 2, 4, 5 };
			return tbl[skLevel - 1];
		}
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A0DB2
// FUNCTION: fn_08967
void SK_HVAN_EXPLOSION::Init()
{
	m_SKID = SKID_HVAN_EXPLOSION;
	this->SetType(4);
}

// OFFSET: 0x005A1D14
// FUNCTION: fn_08996
int SK_HVAN_EXPLOSION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 5;
		data.data2 = (skLevel + 1) * 50;
		data.data3 = 0;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPSKILL_TOSELF_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A0BED
// FUNCTION: fn_08952
int SK_MH_SUMMON_LEGION::GetSummonLegionJob(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* cpSummonLegionJobTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (cpSummonLegionJobTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005A0525
// FUNCTION: fn_08938
int SK_MH_SUMMON_LEGION::GetMaxSummonCount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* cpSummonCountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (cpSummonCountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005A0B71
// FUNCTION: fn_08951
int SK_MH_SUMMON_LEGION::GetSummonLegionDelayTime(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* cpDelayTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (cpDelayTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_09001
int SK_MH_SUMMON_LEGION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPSKILL_TOCHAR_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// FOLDED: fn_08971
int SK_MH_SUMMON_LEGION::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, int level, int& result) const
{
	if (target != NULL && target->IsTarget(ch, 0))
		return 1;
	result = 11;
	return 0;
}

// FOLDED: fn_08999
int SK_MH_TINDER_BREAKER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATKSKILL_TOCHAR_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A0715
// FUNCTION: fn_08942
const int SK_MH_NEEDLE_OF_PARALYZE::GetParalyzePercent(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* cpParalyzePercentTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (cpParalyzePercentTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_08999
int SK_MH_NEEDLE_OF_PARALYZE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATKSKILL_TOCHAR_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A10E7
// FUNCTION: fn_08976
int SK_MH_POISON_MIST::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetInstantVar(CInstantVar::MH_POISON_MIST_CNT) != 0)
	{
		result = 19;
		return 0;
	}
	return 1;
}

// OFFSET: 0x005A0333
// FUNCTION: fn_08934
int SK_MH_POISON_MIST::GetGNDRange(short in_SKLevel)
{
	static STRUCT_SK_INTVALUE* cpRangeTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (cpRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005A05A1
// FUNCTION: fn_08939
const int SK_MH_POISON_MIST::GetMistDelayTime(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* cpMistDelayTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (cpMistDelayTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0059F9FF
// FUNCTION: fn_08915
const int SK_MH_POISON_MIST::GetBlindPercent(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* cpBlindPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10030);
	return (cpBlindPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0059F983
// FUNCTION: fn_08914
const int SK_MH_POISON_MIST::GetBlindDelayTime(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* cpBlindDelayTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10029);
	return (cpBlindDelayTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005A042D
// FUNCTION: fn_08936
const int SK_MH_POISON_MIST::GetInvinsibleTime(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* cpInvinsibleTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (cpInvinsibleTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_09000
int SK_MH_POISON_MIST::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 0;
		data.data4 = 1;
		data.data5 = targetID;
		data.data6 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPSKILL_TOGROUND_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// FOLDED: fn_09001
int SK_MH_SILENT_BREEZE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPSKILL_TOCHAR_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A1099
// FUNCTION: fn_08975
int SK_MH_PAIN_KILLER::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (target == NULL)
		return 0;
	if (ch->GetType() == NPC_HO_TYPE && target != ((CNpcHomun*)ch)->GetOwner() && target->IsTarget(ch, 0))
	{
		result = 11;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0059FED7
// FUNCTION: fn_08925
const int SK_MH_PAIN_KILLER::GetDelayTime(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* cpDelayTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (cpDelayTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005A201B
// FUNCTION: fn_09001
int SK_MH_PAIN_KILLER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPSKILL_TOCHAR_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// FOLDED: fn_08998
int SK_MH_PYROCLASTIC::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPSKILL_TOSELF_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A0F5F
// FUNCTION: fn_08973
int SK_MH_LIGHT_OF_REGENE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == NPC_HO_TYPE)
	{
		CNpcHomun* homun = (CNpcHomun*)ch;
		CPC* owner = homun->GetOwner();
		if (owner == NULL || owner->GetState() == CHARACTER_STATE_DEAD)
		{
			result = 11;
			return 0;
		}
		if (4 == homun->GetRelationGrade((long)homun->m_relation))
			return 1;
		result = 80;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0059FD63
// FUNCTION: fn_08922
const int SK_MH_LIGHT_OF_REGENE::GetDelayTime(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* cpDelayTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (cpDelayTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_08998
int SK_MH_LIGHT_OF_REGENE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPSKILL_TOSELF_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A02B7
// FUNCTION: fn_08933
int SK_MH_OVERED_BOOST::GetFleeValue(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* cpFleeTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (cpFleeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0059F80F
// FUNCTION: fn_08911
int SK_MH_OVERED_BOOST::GetASPDValue(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* cpASPDTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (cpASPDTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0059FE5B
// FUNCTION: fn_08924
int SK_MH_OVERED_BOOST::GetDelayTime(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* cpDelayTimeTbl = (STRUCT_SK_INTVALUE*)GetInfo(10028);
	return (cpDelayTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_08998
int SK_MH_OVERED_BOOST::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPSKILL_TOSELF_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A0791
// FUNCTION: fn_08943
const int SK_MH_ERASER_CUTTER::GetSkillProperty(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* cpPropertyTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (cpPropertyTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005A1EEA
// FUNCTION: fn_08999
int SK_MH_ERASER_CUTTER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATKSKILL_TOCHAR_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A09FD
// FUNCTION: fn_08948
int SK_MH_XENO_SLASHER::GetSplashRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* cpSplashRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (cpSplashRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005A080D
// FUNCTION: fn_08944
int SK_MH_XENO_SLASHER::GetSkillProperty(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* cpPropertyTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (cpPropertyTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_09000
int SK_MH_XENO_SLASHER::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 0;
		data.data4 = 1;
		data.data5 = targetID;
		data.data6 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPSKILL_TOGROUND_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x0059FFCF
// FUNCTION: fn_08927
const int SK_MH_SILENT_BREEZE::GetDelayTime(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* cpDelayTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (cpDelayTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005A11EA
// FUNCTION: fn_08978
int SK_MH_SONIC_CLAW::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (target == NULL)
		return 0;
	if (ch->GetEffective(EFST_STYLE_CHANGE, 0) != 1)
	{
		result = 81;
		return 0;
	}
	if (ch->GetType() == NPC_HO_TYPE)
	{
		CNpcHomun* homun = (CNpcHomun*)ch;
		if (HOMUN_SPIRITS(homun) < 1)
		{
			CPC* owner = homun->GetOwner();
			if (owner != NULL)
				SendPacket_ZC_ACK_TOUSESKILL_FAIL_SPIRITS(owner, SKID_MH_SONIC_CLAW, 1);
			result = 70;
			return 0;
		}
		if (target == ch)
		{
			if (ch->GetEffective(EFST_MIDNIGHT_FRENZY_POSTDELAY, 0) == 0)
			{
				CPC* owner = homun->GetOwner();
				if (owner != NULL)
					SendPacket_ZC_ACK_TOUSESKILL_FAIL_COMBOSKILL(owner, SKID_MH_SONIC_CLAW, 8030);
				result = 70;
				return 0;
			}
			unsigned long comboTarget = HOMUN_COMBOTARGET(homun);
			if (comboTarget == 0)
				return 0;
			CCharacter* other = CCharacterMgr::GetObj()->FindCharacter(comboTarget, 4);
			if (other == NULL)
				return 0;
			if (!ch->IsMyArea(other, 1))
				return 0;
		}
	}
	return 1;
}

// FOLDED: fn_08999
int SK_MH_SONIC_CLAW::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATKSKILL_TOCHAR_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A1112
// FUNCTION: fn_08977
int SK_MH_SILVERVEIN_RUSH::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetEffective(EFST_STYLE_CHANGE, 0) != 1)
	{
		result = 81;
		return 0;
	}
	if (ch->GetType() == NPC_HO_TYPE)
	{
		CNpcHomun* homun = (CNpcHomun*)ch;
		if (HOMUN_SPIRITS(homun) < 1)
		{
			CPC* owner = homun->GetOwner();
			if (owner != NULL)
				SendPacket_ZC_ACK_TOUSESKILL_FAIL_SPIRITS(owner, SKID_MH_SILVERVEIN_RUSH, 1);
			result = 70;
			return 0;
		}
		if (ch->GetEffective(EFST_SONIC_CLAW_POSTDELAY, 0) == 0)
		{
			CPC* owner = homun->GetOwner();
			if (owner != NULL)
				SendPacket_ZC_ACK_TOUSESKILL_FAIL_COMBOSKILL(owner, SKID_MH_SILVERVEIN_RUSH, 8028);
			result = 70;
			return 0;
		}
		unsigned long comboTarget = HOMUN_COMBOTARGET(homun);
		if (comboTarget == 0)
			return 0;
		CCharacter* other = CCharacterMgr::GetObj()->FindCharacter(comboTarget, 4);
		if (other == NULL)
			return 0;
		if (!ch->IsMyArea(other, 1))
			return 0;
	}
	return 1;
}

// OFFSET: 0x005A0A79
// FUNCTION: fn_08949
const int SK_MH_SILVERVEIN_RUSH::GetStunPercent(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* cpStunPercentTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (cpStunPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_08998
int SK_MH_SILVERVEIN_RUSH::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPSKILL_TOSELF_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A0FC1
// FUNCTION: fn_08974
int SK_MH_MIDNIGHT_FRENZY::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetEffective(EFST_STYLE_CHANGE, 0) != 1)
	{
		result = 81;
		return 0;
	}
	if (ch->GetType() == NPC_HO_TYPE)
	{
		CNpcHomun* homun = (CNpcHomun*)ch;
		if (HOMUN_SPIRITS(homun) < 2)
		{
			CPC* owner = homun->GetOwner();
			if (owner != NULL)
				SendPacket_ZC_ACK_TOUSESKILL_FAIL_SPIRITS(owner, SKID_MH_MIDNIGHT_FRENZY, 2);
			result = 70;
			return 0;
		}
		if (ch->GetEffective(EFST_SILVERVEIN_RUSH_POSTDELAY, 0) == 0)
		{
			CPC* owner = homun->GetOwner();
			if (owner != NULL)
				SendPacket_ZC_ACK_TOUSESKILL_FAIL_COMBOSKILL(owner, SKID_MH_MIDNIGHT_FRENZY, 8029);
			result = 70;
			return 0;
		}
		unsigned long comboTarget = HOMUN_COMBOTARGET(homun);
		if (comboTarget == 0)
			return 0;
		CCharacter* other = CCharacterMgr::GetObj()->FindCharacter(comboTarget, 4);
		if (other == NULL)
			return 0;
		if (!ch->IsMyArea(other, 1))
			return 0;
	}
	return 1;
}

// OFFSET: 0x005A0143
// FUNCTION: fn_08930
const int SK_MH_MIDNIGHT_FRENZY::GetFearPercent(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* cpFearPercentTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (cpFearPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_08998
int SK_MH_MIDNIGHT_FRENZY::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPSKILL_TOSELF_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A0F08
// FUNCTION: fn_08971
int SK_MH_HEILIGE_STANGE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (target != NULL && target->IsTarget(ch, 0))
		return 1;
	result = 11;
	return 0;
}

// OFFSET: 0x005A04A9
// FUNCTION: fn_08937
int SK_MH_STAHL_HORN::GetKnockbackDistance(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* cpDistanceTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (cpDistanceTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005A0AF5
// FUNCTION: fn_08950
int SK_MH_STAHL_HORN::GetStunPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* cpStunPercentTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (cpStunPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_08999
int SK_MH_STAHL_HORN::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATKSKILL_TOCHAR_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// FOLDED: fn_08971
int SK_MH_STAHL_HORN::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, int level, int& result) const
{
	if (target != NULL && target->IsTarget(ch, 0))
		return 1;
	result = 11;
	return 0;
}

// OFFSET: 0x005A023B
// FUNCTION: fn_08932
const int SK_MH_GOLDENE_FERSE::GetFleeValue(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* cpFleeValueTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (cpFleeValueTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0059F907
// FUNCTION: fn_08913
const int SK_MH_GOLDENE_FERSE::GetAspdPercent(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* cpAspdPercentTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (cpAspdPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005A0699
// FUNCTION: fn_08941
const int SK_MH_GOLDENE_FERSE::GetPROPERTY_SAINTPercent(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* cpPROPERTY_SAINTPercentTbl = (STRUCT_SK_INTVALUE*)GetInfo(10028);
	return (cpPROPERTY_SAINTPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0059FBEF
// FUNCTION: fn_08919
const int SK_MH_GOLDENE_FERSE::GetDelayTime(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* cpDelayTimeTbl = (STRUCT_SK_INTVALUE*)GetInfo(10029);
	return (cpDelayTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_08998
int SK_MH_GOLDENE_FERSE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPSKILL_TOSELF_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A12D1
// FUNCTION: fn_08979
int SK_MH_STEINWAND::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetInstantVar(CInstantVar::MH_STEINWAND_CNT) != 0)
	{
		result = 19;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0059FAF7
// FUNCTION: fn_08917
int SK_MH_STEINWAND::GetDefenceCount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* cpDefenceCountTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (cpDefenceCountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005A004B
// FUNCTION: fn_08928
int SK_MH_STEINWAND::GetDelayTime(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* cpDelayTimeTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (cpDelayTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_08998
int SK_MH_STEINWAND::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPSKILL_TOSELF_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A0889
// FUNCTION: fn_08945
const int SK_MH_HEILIGE_STANGE::GetSplashRange(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* cpSplashRangeTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (cpSplashRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_08999
int SK_MH_HEILIGE_STANGE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_ATKSKILL_TOCHAR_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x0059F88B
// FUNCTION: fn_08912
const int SK_MH_ANGRIFFS_MODUS::GetATKValue(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* cpATKValueTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (cpATKValueTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0059FA7B
// FUNCTION: fn_08916
const int SK_MH_ANGRIFFS_MODUS::GetDEFValue(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* cpDEFValueTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (cpDEFValueTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005A01BF
// FUNCTION: fn_08931
const int SK_MH_ANGRIFFS_MODUS::GetFleeValue(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* cpFleeValueTbl = (STRUCT_SK_INTVALUE*)GetInfo(10028);
	return (cpFleeValueTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0059FB73
// FUNCTION: fn_08918
const int SK_MH_ANGRIFFS_MODUS::GetDelayTime(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* cpDelayTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10029);
	return (cpDelayTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005A1E59
// FUNCTION: fn_08998
int SK_MH_ANGRIFFS_MODUS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPSKILL_TOSELF_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A12FC
// FUNCTION: fn_08980
int SK_MH_TINDER_BREAKER::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetEffective(EFST_STYLE_CHANGE, 0) != 0)
	{
		result = 82;
		return 0;
	}
	if (target != NULL && target->IsTarget(ch, 0))
	{
		if (ch->GetType() == NPC_HO_TYPE)
		{
			CPC* owner = ((CNpcHomun*)ch)->GetOwner();
			if (owner == NULL)
				return 0;
			if (HOMUN_SPIRITS(ch) < 1)
			{
				SendPacket_ZC_ACK_TOUSESKILL_FAIL_SPIRITS(owner, SKID_MH_TINDER_BREAKER, 1);
				result = 70;
				return 0;
			}
		}
		return 1;
	}
	result = 11;
	return 0;
}

// FOLDED: fn_08998
int SK_MH_EQC::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data = { 0 };
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPSKILL_TOSELF_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A0DDA
// FUNCTION: fn_08969
int SK_MH_CBC::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != NPC_HO_TYPE)
		return 0;
	CNpcHomun* homun = (CNpcHomun*)ch;
	CPC* owner = homun->GetOwner();
	if (owner == NULL)
		return 0;
	if (ch->GetEffective(EFST_STYLE_CHANGE, 0) != 0)
	{
		result = 82;
		return 0;
	}
	if (HOMUN_SPIRITS(homun) < 1)
	{
		SendPacket_ZC_ACK_TOUSESKILL_FAIL_SPIRITS(owner, SKID_MH_CBC, 1);
		result = 70;
		return 0;
	}
	if (ch->GetEffective(EFST_TINDER_BREAKER_POSTDELAY, 0) == 0)
	{
		SendPacket_ZC_ACK_TOUSESKILL_FAIL_COMBOSKILL(owner, SKID_MH_CBC, 8036);
		result = 70;
		return 0;
	}
	return 1;
}

// FOLDED: fn_08998
int SK_MH_CBC::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPSKILL_TOSELF_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A0E71
// FUNCTION: fn_08970
int SK_MH_EQC::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() != NPC_HO_TYPE)
		return 0;
	CNpcHomun* homun = (CNpcHomun*)ch;
	CPC* owner = homun->GetOwner();
	if (owner == NULL)
		return 0;
	if (ch->GetEffective(EFST_STYLE_CHANGE, 0) != 0)
	{
		result = 82;
		return 0;
	}
	if (HOMUN_SPIRITS(homun) < 2)
	{
		SendPacket_ZC_ACK_TOUSESKILL_FAIL_SPIRITS(owner, SKID_MH_EQC, 2);
		result = 70;
		return 0;
	}
	if (ch->GetEffective(EFST_CBC_POSTDELAY, 0) == 0)
	{
		SendPacket_ZC_ACK_TOUSESKILL_FAIL_COMBOSKILL(owner, SKID_MH_EQC, 8037);
		result = 70;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0059FDDF
// FUNCTION: fn_08923
const int SK_MH_MAGMA_FLOW::GetDelayTime(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* cpDelayTimeTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (cpDelayTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005A061D
// FUNCTION: fn_08940
const int SK_MH_MAGMA_FLOW::GetOperatePercent(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* cpOperatePercentTbl = (STRUCT_SK_INTVALUE*)GetInfo(10010);
	return (cpOperatePercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005A0981
// FUNCTION: fn_08947
const int SK_MH_MAGMA_FLOW::GetSplashRange(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* cpSplashRangeTbl = (STRUCT_SK_INTVALUE*)GetInfo(10028);
	return (cpSplashRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_08998
int SK_MH_MAGMA_FLOW::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPSKILL_TOSELF_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x0059FC6B
// FUNCTION: fn_08920
const int SK_MH_GRANITIC_ARMOR::GetDelayTime(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* cpDelayTimeTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (cpDelayTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// FOLDED: fn_08998
int SK_MH_GRANITIC_ARMOR::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPSKILL_TOSELF_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// FOLDED: fn_09000
int SK_MH_VOLCANIC_ASH::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 0;
		data.data4 = 1;
		data.data5 = targetID;
		data.data6 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPSKILL_TOGROUND_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x005A0F34
// FUNCTION: fn_08972
int SK_MH_LAVA_SLIDE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetInstantVar(CInstantVar::MH_LAVA_SLIDE_CNT) != 0)
	{
		result = 19;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0059FCE7
// FUNCTION: fn_08921
int SK_MH_LAVA_SLIDE::GetDelayTime(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* cpDelayTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (cpDelayTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005A0905
// FUNCTION: fn_08946
int SK_MH_LAVA_SLIDE::GetSplashRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* cpRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (cpRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005A1F7A
// FUNCTION: fn_09000
int SK_MH_LAVA_SLIDE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE5_SIXDWORD data;
		data.data1 = ((__int64*)par3)[0];
		data.data2 = ((__int64*)par3)[1];
		data.data3 = 0;
		data.data4 = 1;
		data.data5 = targetID;
		data.data6 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPSKILL_TOGROUND_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}

// OFFSET: 0x0059FF53
// FUNCTION: fn_08926
const int SK_MH_PYROCLASTIC::GetDelayTime(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* cpDelayTimeTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (cpDelayTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005A03B0
// FUNCTION: fn_08935
int SK_MH_VOLCANIC_ASH::GetGNDRange(short in_SKLevel)
{
	static STRUCT_SK_INTVALUE* cpRangeTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (cpRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005A00C7
// FUNCTION: fn_08929
const int SK_MH_VOLCANIC_ASH::GetDelayTime(int in_SKLevel)
{
	static STRUCT_SK_INTVALUE* cpDelayTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (cpDelayTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x005A1386
// FUNCTION: fn_08981
int SK_MH_VOLCANIC_ASH::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetInstantVar(CInstantVar::MH_VOLCANIC_ASH_CNT) >= 3)
	{
		result = 19;
		return 0;
	}
	return 1;
}

// ICF twins of SK_MH_PYROCLASTIC::OnMsg (one body at 0x528fd1 in the base build; npcevent69)
// FOLDED: fn_08998
int SK_MH_STYLE_CHANGE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_USE_SKILL:
	{
		MSG_TYPE4_FIVEDWORD data;
		data.data1 = 100;
		data.data2 = 100;
		data.data3 = 1;
		data.data4 = par3;
		data.data5 = skLevel;
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_OPSKILL_TOSELF_MER, receiver, targetID, (int)&data, MSGpar::CVar());
		break;
	}
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3 , par4);
		break;
	}
	return 0;
}
