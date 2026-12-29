// CNpcPet: a pet. Its owner's egg hatches it; it follows the owner, gets hungry over time,
// grows fond of the owner when fed and leaves when its intimacy drops to 1. Written from the base build's cut
// (NpcPet.obj); the 2005 draft is older (other timers, no rename rollback).
#include "AegisChanges.h"
#include "PC.h"
#include "NpcPet.h"
#include "CharacterMgr.h"
#include "MapRes.h"
#include "PetDB.h"
#include "PetLog.h"
#include "PetDefaultValue.h"
#include "ZoneProcessStuff.h"
#include "ItemServer/specialitemmgr.h"
#include "PartyBookingPacket.h"
#define g_characterMgr (*CCharacterMgr::GetObj())
#include <mmsystem.h>
#include "ZoneEnums.h"
extern CPetLog g_petLog;  // PetLog.cpp
extern CSpecialItemMgr g_specialItmMgr;



#pragma pack(push, 1)
struct PACKET_ZC_ACK_REQNAME_PET  // 0x95, 30 bytes
{
	short PacketType;
	unsigned long AID;
	char CName[24];
};

struct PACKET_ZC_PROPERTY_PET  // 0x1a2, 37 bytes (2005: 35)
{
	short PacketType;
	char szName[24];
	unsigned char bModified;
	short nLevel;
	short nFullness;
	short nRelationship;
	short ITID;
	short job;
};

struct PACKET_ZC_CHANGESTATE_PET  // 0x1a4, 11 bytes
{
	short PacketType;
	unsigned char type;
	unsigned long GID;
	int data;
};

struct PACKET_ZC_PET_ACT  // 0x1aa, 10 bytes
{
	short PacketType;
	unsigned long GID;
	int data;
};
#pragma pack(pop)

typedef int PET_ACCESSORY;  // names ours: ASB7 keeps the whole item number, the packet still sends 16 bits

// OFFSET: 0x0054B5B8
// FUNCTION: fn_07042
CNpcPet::CNpcPet()
{
	m_type = 7;
}

// OFFSET: 0x0054B5EE
// FUNCTION: fn_07043
CNpcPet::~CNpcPet()
{
}

// OFFSET: 0x0054B907
// FUNCTION: fn_07053
void CNpcPet::InitCore()
{
	CNPC::InitCore();
	m_petInfo = NULL;
	m_renamed = 0;
	m_fullness = 0;
	m_relationship = 0;
	m_characterInfo.accessory = 0;
	m_dbkey = 0;
	m_fullnessGrade = 2;
	m_ownerAID = 0;
	m_timerState.m_tick = timeGetTime() + 350;
	m_timerState.m_period = 350;
}

// OFFSET: 0x0054BE6B
// FUNCTION: fn_07063
void CNpcPet::OnProcess()
{
	if (m_characterInfo.isValid)
	{
		m_npcUpdater.CheckMove();
		const unsigned long now = timeGetTime();
		if (now > m_timerState.m_tick)
		{
			m_timerState.m_tick = now + m_timerState.m_period;
			ProcessAllEffective();
		}
		OnTimerPet();
		m_npcStateUpdater.CheckInput();
	}
}

// OFFSET: 0x0054B791
// FUNCTION: fn_07047
CPC* CNpcPet::GetOwner()
{
	if (m_ownerAID == 0)
		return NULL;
	return (CPC*)g_characterMgr.FindCharacter(m_ownerAID, PC_TYPE);
}

// OFFSET: 0x0054B960
// FUNCTION: fn_07054
void CNpcPet::InitPetProperty(const PET_PROPERTY& in_Property)
{
	m_petInfo = g_petDefaultValue.GetDefaultValue(m_characterInfo.job);
	m_dbkey = in_Property.dbkey;
	UpdateParameterValue(VAR_HEAD, 100);
	m_renamed = in_Property.modified;
	m_fullness = in_Property.fullness;
	m_relationship = in_Property.relationship;
	m_characterInfo.accessory = (PET_ACCESSORY)in_Property.accessary;
	m_fullnessGrade = GetPetFG(m_fullness);
	SendPetState(0, 0);
	MultiCastPetState(5, 100);
	SendPetProperty();
	InitPetTimer(timeGetTime());
}

// OFFSET: 0x0054B9FA
// FUNCTION: fn_07055
void CNpcPet::InitPetTimer(unsigned long in_Time)
{
	m_timerFullness.Init(in_Time, 60000);
	m_timerHunger.Init(in_Time, 20000);
	m_timerDB.Init(in_Time, 900000);
}

// OFFSET: 0x0054BABE
// FUNCTION: fn_07058
void CNpcPet::ModifyFullness(int in_Fullness)
{
	int relationship = 0;
	if (in_Fullness > 0)
	{
		switch (m_fullnessGrade)
		{
		case 0:
			relationship = (int)((float)m_petInfo->iRIWF * 0.25 + 0.5);
			break;
		case 1:
			relationship = m_petInfo->iRIWF;
			break;
		case 2:
			relationship = (int)((float)m_petInfo->iRIWF * 0.5 + 0.5);
			break;
		case 3:
			relationship = 0;
			break;
		case 4:
			relationship = m_petInfo->iRDWF;
			break;
		}
	}

	m_fullness += in_Fullness;
	int fullness = m_fullness;
	if (in_Fullness >= 0)
	{
		fullness = fullness > 100 ? 100 : fullness;
	}
	else
	{
		fullness = fullness < 1 ? 1 : fullness;
	}
	m_fullness = fullness;
	SendPetState(2, fullness);
	int grade = GetPetFG(m_fullness);
	if (m_fullnessGrade != 0 && grade == 0)
		m_timerHunger.m_tick = timeGetTime();
	m_fullnessGrade = grade;

	if (relationship != 0)
		ModifyRelationship(relationship);
	if (in_Fullness < 0 && m_fullnessGrade <= 1)
	{
		CPC* owner = GetOwner();
		if (owner != NULL)
			owner->AutoFeedPet();
	}
}

// OFFSET: 0x0054BC03
// FUNCTION: fn_07060
void CNpcPet::ModifyRelationship(int in_Relationship)
{
	CPC* owner = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_ownerAID, 0);
	if (owner == NULL || m_petInfo == NULL)
		return;

	int oldGrade = GetPetRG(m_relationship);
	int relationship = m_relationship + in_Relationship;
	if (in_Relationship >= 0)
	{
		relationship = relationship > 1000 ? 1000 : relationship;
	}
	else
	{
		relationship = relationship < 1 ? 1 : relationship;
	}
	int newGrade = GetPetRG(relationship);

	if (relationship != 1 && oldGrade != newGrade)
		g_specialItmMgr.SendMsg(m_petInfo->nPetEgg, 4, owner->GetAccountID(), 0);

	m_relationship = relationship;
	SendPetState(1, relationship);
	if (oldGrade != newGrade && newGrade == 4)
		UpdateAchievement(owner, ACHEVENT_PET_FAMILIAR, 1, m_characterInfo.job);  // 0x54bcd2

	if (m_relationship == 1)
	{
		CCharacterMgr::GetObj()->SendMsg(this, owner, CM_PET_DIE, m_dbkey, 0, 0, MSGpar::CVar());
		if (!owner->IsPetActive())
		{
			owner->SetPetAutoFeeding(false);
			CPetDB::GetObj()->Delete(m_dbkey);
			AddLog(2);
			m_ownerAID = 0;
			CCharacterMgr::GetObj()->SendMsg(this, this, CM_DISAPPEAR, 0, 0, 0, MSGpar::CVar());
		}
	}
	else if (oldGrade != newGrade)
	{
		g_specialItmMgr.SendMsg(m_petInfo->nPetEgg, 2, owner->GetAccountID(), 0);
	}
}

// OFFSET: 0x0054B8A6
// FUNCTION: fn_07050
ITEMID CNpcPet::GetPetFoodKind()
{
	return m_petInfo->nFoodID;
}

// OFFSET: 0x0054BBE9
// FUNCTION: fn_07059
void CNpcPet::ModifyLocation(int in_xPos, int in_yPos)
{
	m_npcUpdater.InitPosition(in_xPos, in_yPos, 0);
}

// OFFSET: 0x0054BEBA
// FUNCTION: fn_07064
void CNpcPet::OnRenamePet(char* in_Name)
{
	if (in_Name[0] == '\0' || m_renamed == 1)
		return;

	for (unsigned int i = 0; i < strlen(in_Name); ++i)
	{
		if (in_Name[i] == '#')
			in_Name[i] = ' ';
	}

	char oldName[24] = { 0 };
	m_renamed = 1;
	memcpy_s(oldName, sizeof(oldName), m_characterInfo.accountName, sizeof(m_characterInfo.accountName));
	memcpy_s(m_characterInfo.accountName, sizeof(m_characterInfo.accountName), in_Name, 24);

	if (!UpdateDB_WithGID())
	{
		m_renamed = 0;
		memset(m_characterInfo.accountName, 0, sizeof(m_characterInfo.accountName));
		memcpy_s(m_characterInfo.accountName, sizeof(m_characterInfo.accountName), oldName, sizeof(oldName));
		return;
	}

	PACKET_ZC_ACK_REQNAME_PET packet;
	packet.PacketType = HEADER_ZC_ACK_REQNAME;
	packet.AID = GetAccountID();
	memcpy_s(packet.CName, sizeof(packet.CName), in_Name, 24);
	packet.CName[23] = '\0';  // ASB5.5 (0x4c8632) writes it one place later, behind the packet: not copied (original-bugs.md, 219)
	MultiCast((char*)&packet, sizeof(packet));
}

// OFFSET: 0x0054C05E
// FUNCTION: fn_07066
void CNpcPet::SendPetProperty()
{
	CPC* owner = GetOwner();
	if (owner == NULL)
		return;

	PACKET_ZC_PROPERTY_PET packet;
	packet.PacketType = HEADER_ZC_PROPERTY_PET;
	memcpy_s(packet.szName, sizeof(packet.szName), m_characterInfo.accountName, sizeof(m_characterInfo.accountName));
	packet.bModified = (unsigned char)m_renamed;
	packet.nLevel = m_characterInfo.clevel;
	packet.nFullness = (short)m_fullness;
	packet.nRelationship = (short)m_relationship;
	packet.ITID = m_characterInfo.accessory;
	packet.job = m_characterInfo.job;
	owner->Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x0054BDC5
// FUNCTION: fn_07062
void CNpcPet::OnPetMsg(CPC* in_cpOwner, int in_Msg, int in_Par)
{
	switch (in_Msg)
	{
	case 0:
		SendPetProperty();
		break;
	case 1:
		ModifyFullness(m_petInfo->iSIWF);
		break;
	case 2:
	{
		int no = GetPerformanceNo(m_relationship);
		if (no != 0)
			MultiCastPetState(4, no);
		break;
	}
	case 3:
		ModifyRelationship(m_petInfo->iRDWD);
		break;
	case 4:
	{
		PACKET_ZC_PET_ACT packet;
		packet.PacketType = HEADER_ZC_PET_ACT;
		packet.GID = GetAccountID();
		packet.data = in_Par;
		MultiCast((char*)&packet, sizeof(packet));
		break;
	}
	}
}

// OFFSET: 0x0054BD77
// FUNCTION: fn_07061
void CNpcPet::MultiCastPetState(char in_Type, int in_Value)
{
	PACKET_ZC_CHANGESTATE_PET packet;
	packet.PacketType = HEADER_ZC_CHANGESTATE_PET;
	packet.type = in_Type;
	packet.GID = GetAccountID();
	packet.data = in_Value;
	MultiCast((char*)&packet, sizeof(packet));
}

// OFFSET: 0x0054C0F8
// FUNCTION: fn_07067
void CNpcPet::SendPetState(char in_Type, int in_Value)
{
	CPC* owner = GetOwner();
	if (owner == NULL)
		return;

	PACKET_ZC_CHANGESTATE_PET packet;
	packet.PacketType = HEADER_ZC_CHANGESTATE_PET;
	packet.type = in_Type;
	packet.GID = GetAccountID();
	packet.data = in_Value;
	owner->Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x0054BA62
// FUNCTION: fn_07057
void CNpcPet::ModifyAccessary(int in_ITID)
{
	int oldITID = m_characterInfo.accessory;
	m_characterInfo.accessory = (PET_ACCESSORY)in_ITID;
	if (m_dbkey == 0 || !UpdateDB_WithGID())
		return;

	if (oldITID != 0)
		g_characterMgr.SendMsg(this, GetOwnerAID(), CM_ADD_ITEM, oldITID, 3, 1, MSGpar::CVar());
	MultiCastPetState(3, in_ITID);
}

// OFFSET: 0x0054B8B0
// FUNCTION: fn_07051
int CNpcPet::GetPetRG(int in_Relationship)
{
	if (in_Relationship <= 100)
		return 0;
	if (in_Relationship <= 250)
		return 1;
	if (in_Relationship <= 750)
		return 2;
	return (in_Relationship > 900) + 3;
}

// ICF-folded with CNpcHomun::GetFullnessGrade: the base build keeps that name for this unit's copy.
// FOLDED: fn_07049
int CNpcPet::GetPetFG(int in_Fullness)
{
	if (in_Fullness <= 10)
		return 0;
	if (in_Fullness <= 25)
		return 1;
	if (in_Fullness <= 75)
		return 2;
	return (in_Fullness > 90) + 3;
}

// OFFSET: 0x0054B7AB
// FUNCTION: fn_07048
int CNpcPet::GetPerformanceNo(int in_Relationship)
{
	int no = 0;
	if (m_fullnessGrade == 0 || m_fullnessGrade == 1)
		return 0;

	int rand = GetServerRandom(0, 20000) % 100;
	switch (GetPetRG(in_Relationship))
	{
	case 0:
		no = rand >= 80;
		break;
	case 1:
		if (rand >= 50)
			no = rand < 90 ? 1 : 2;
		break;
	case 2:
		if (rand >= 20)
			no = rand < 80 ? 1 : 2;
		break;
	case 3:
		if (rand < 50)
			no = 1;
		else
			no = rand < 90 ? 2 : 3;
		break;
	case 4:
		if (rand < 20)
			no = 1;
		else if (rand < 50)
			no = 2;
		else if (rand < 90)
			no = 3;
		else
			no = (m_petInfo->bSpecialON != 0) + 3;
		break;
	}
	return no;
}

// OFFSET: 0x0054BFB8
// FUNCTION: fn_07065
void CNpcPet::OnTimerPet()
{
	if (m_petInfo == NULL || m_relationship == 1)
		return;

	unsigned long now = timeGetTime();
	if (m_timerFullness.CheckTimeout(now))
	{
		ModifyFullness(m_petInfo->iSD);
	}

	if (m_fullnessGrade == 0 && m_timerHunger.CheckTimeout(now))
	{
		ModifyRelationship(m_petInfo->iRD);
		if (m_relationship == 1)
			return;
	}

	if (m_timerDB.CheckTimeout(now))
	{
		UpdateDB_WithGID();
	}
}

// OFFSET: 0x0054BA46
// FUNCTION: fn_07056
int CNpcPet::IsWearable(ITEMID in_ITID)
{
	return g_petDefaultValue.IsWearableItem(in_ITID, m_characterInfo.job);
}

// OFFSET: 0x0054B8EB
// FUNCTION: fn_07052
int CNpcPet::GetSpeed()
{
	CPC* owner = GetOwner();
	if (owner != NULL)
		return owner->GetSpeed();
	return CNPC::GetSpeed();
}

// OFFSET: 0x0054C153
// FUNCTION: fn_07068
void CNpcPet::UpdateDB()
{
	if (m_dbkey != 0)
		UpdateDB_WithGID();
}

// OFFSET: 0x0054B720
// FUNCTION: fn_07046
void CNpcPet::ConvertInto_PET_PROPERTY(PET_PROPERTY& out_Property)
{
	memset(&out_Property, 0, sizeof(out_Property));
	out_Property.dbkey = m_dbkey;
	memcpy_s(out_Property.name, sizeof(out_Property.name), m_characterInfo.accountName,
		sizeof(m_characterInfo.accountName));
	out_Property.modified = m_renamed;
	out_Property.spriteType = m_characterInfo.job;
	out_Property.level = m_characterInfo.clevel;
	out_Property.fullness = m_fullness;
	out_Property.relationship = m_relationship;
	out_Property.accessary = m_characterInfo.accessory;
}

// OFFSET: 0x0054C161
// FUNCTION: fn_07069
bool CNpcPet::UpdateDB_WithGID()
{
	PET_PROPERTY property;
	ConvertInto_PET_PROPERTY(property);
	CPC* owner = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_ownerAID, 0);
	unsigned long GID = owner != NULL ? owner->GetCharacterID() : 0;
	return InstanceCPetDB()->Update_WithGID(&property, GID) ? true : false;
}

// OFFSET: 0x0054B655
// FUNCTION: fn_07045
void CNpcPet::AddLog(int in_Type)
{
	PET_PROPERTY property;
	ConvertInto_PET_PROPERTY(property);
	unsigned long GID = 0;
	const char* mapName = NULL;
	CPC* owner = GetOwner();
	if (owner != NULL)
		GID = owner->GetCharacterID();
	CMapRes* mapRes = GetMapRes();
	if (mapRes != NULL)
		mapName = mapRes->GetName();
	CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CPetLogDB"));
	CPetLogDB* petLogDB = static_cast<CPetLogDB*>(logWork.get());
	if (petLogDB != NULL)
	{
		petLogDB->SetPetLog(GID, property, mapName, in_Type);
		CAdvancedDBLogMgr::GetObj()->Request(logWork);
	}
}
