// CRoom: a chat room. Parameter and local names are the PDB's; the packets are local structs of ours.
#include "AegisChanges.h"
#include "PC.h"  // before the others: winsock2.h
#include "Room.h"
#include "ZoneEnums.h"
#include "PartyBookingPacket.h"
#include "CharacterMgr.h"
#include "Character.h"
#include <algorithm>
#include <string.h>

#pragma pack(push, 1)
struct RoomEnterPacket  // ZC_ENTER_ROOM's entry (0xdc)
{
	short header;
	short count;
	char name[24];
};

struct RoomMemberPacket  // ZC_EXIT_ROOM (0xdd; flag: the member was expelled)
{
	short header;
	short count;
	char name[24];
	unsigned char flag;
};

struct RoomRolePacket  // ZC_ROLE_CHANGE (0xe1)
{
	short header;
	unsigned long role;
	char name[24];
};

struct RoomInfoPacket  // ZC_CHANGE_CHATROOM (0xdf)
{
	short header;
	short length;
	unsigned long owner;
	unsigned long roomID;
	short maxsize;
	short count;
	unsigned char type;
};

struct RoomMemberData
{
	unsigned long role;
	char name[24];
};
#pragma pack(pop)

// OFFSET: 0x005A2AE2
// FUNCTION: fn_09022
CRoom::CRoom()
{
}

// OFFSET: 0x005A2BB9
// FUNCTION: fn_09025
CRoom::~CRoom()
{
}

// OFFSET: 0x005A317F
// FUNCTION: fn_09040
void CRoom::Init()
{
	Reset();
}

// OFFSET: 0x005A35BD
// FUNCTION: fn_09053
void CRoom::SetRoomName(const char* name)
{
	memcpy_s(m_roomName, sizeof(m_roomName), name, sizeof(m_roomName));
}

// FOLDED: fn_01408
const char* CRoom::GetRoomName()
{
	return m_roomName;
}

// OFFSET: 0x005A3184
// FUNCTION: fn_09041
int CRoom::InsertMember(const char* name, unsigned long AID, unsigned long Role)
{
	if (GetSize() >= m_maxRoomSize)
		return 0;
	MEMBER_DATA mdata;
	mdata.AID = AID;
	mdata.ROLE = Role;
	memcpy_s(mdata.charName, sizeof(mdata.charName), name, sizeof(mdata.charName));
	m_members.push_back(mdata);
	if (Role != 0)
	{
		RoomEnterPacket outpacket;
		outpacket.header = HEADER_ZC_MEMBER_NEWENTRY;
		outpacket.count = (short)GetSize();
		memcpy_s(outpacket.name, sizeof(outpacket.name), name, sizeof(outpacket.name));
		BroadCast(sizeof(outpacket), (char*)&outpacket, 0);
	}
	return 1;
}

// OFFSET: 0x005A3287
// FUNCTION: fn_09044
int CRoom::IsCorrectPasswd(const char* passwd)
{
	return strncmp(m_password, passwd, 8) == 0;
}

// OFFSET: 0x005A3168
// FUNCTION: fn_09038
int CRoom::GetSize()
{
	return (int)m_members.size();
}

// OFFSET: 0x005A3492
// FUNCTION: fn_09047
void CRoom::Reset()
{
	m_members.erase(m_members.begin(), m_members.end());
	memset(m_roomName, 0, sizeof(m_roomName));
	m_roomID = 0;
	memset(m_password, 0, sizeof(m_password));
	m_type = 1;
	m_maxRoomSize = 0;
	m_refuseList.erase(m_refuseList.begin(), m_refuseList.end());
	m_arenaInfo.lowLevel = 0;
	m_arenaInfo.highLevel = 99;
	m_arenaInfo.fee = 0;
	m_arenaInfo.m_exJob.erase(m_arenaInfo.m_exJob.begin(), m_arenaInfo.m_exJob.end());
}

// OFFSET: 0x005A324D
// FUNCTION: fn_09043
int CRoom::IsAcceptablePC(const char* name)
{
	std::list<std::string>::iterator iter = std::find(m_refuseList.begin(), m_refuseList.end(), name);
	return iter == m_refuseList.end();
}

// OFFSET: 0x005A3583
// FUNCTION: fn_09051
void CRoom::SetPasswd(const char* passwd)
{
	if (passwd[0] != '\0')
		m_type = 0;
	memcpy_s(m_password, sizeof(m_password), passwd, sizeof(m_password));
}

// OFFSET: 0x005A3552
// FUNCTION: fn_09050
void CRoom::SetMaxSize(int size)
{
	if (size < 2 || size > 20)
	{
		m_maxRoomSize = 20;
		return;
	}
	int maxsize = m_members.size();
	if (size < maxsize)
		m_maxRoomSize = m_members.size();
	else
		m_maxRoomSize = size;
}

// OFFSET: 0x005A30C7
// FUNCTION: fn_09035
int CRoom::GetMaxSize()
{
	return m_maxRoomSize;
}

// OFFSET: 0x005A30EF
// FUNCTION: fn_09037
void CRoom::GetRoomMembers(int& count, char* buf, int in_nMaxBufSize)
{
	count = 0;
	for (std::vector<MEMBER_DATA>::iterator iter = m_members.begin(); iter != m_members.end(); ++iter)
	{
		RoomMemberData data;
		memcpy_s(data.name, sizeof(data.name), iter->charName, sizeof(data.name));
		data.role = iter->ROLE;
		memcpy_s(buf + count, in_nMaxBufSize - count, &data, sizeof(data));
		count += sizeof(data);
	}
}

// OFFSET: 0x005A2C6D
// FUNCTION: fn_09028
void CRoom::BroadCast(int len, char* buf, unsigned long AID)
{
	for (std::vector<MEMBER_DATA>::iterator iter = m_members.begin(); iter != m_members.end(); ++iter)
	{
		if (iter->AID != AID)
			InstanceCCharacterMgr()->SendMsg(NULL, iter->AID, CM_SEND_PACKET, len, (int)buf, 0, MSGpar::CVar());
	}
}

// OFFSET: 0x005A35DA
// FUNCTION: fn_09054
void CRoom::SetRoomType(unsigned char flag)
{
	m_type = flag;
}

// OFFSET: 0x005A3178
// FUNCTION: fn_09039
unsigned char CRoom::GetType()
{
	return m_type;
}

// OFFSET: 0x005A30CE
// FUNCTION: fn_09036
unsigned long CRoom::GetOwner()
{
	for (std::vector<MEMBER_DATA>::iterator iter = m_members.begin(); iter != m_members.end(); ++iter)
	{
		if (iter->ROLE == 0)
			return iter->AID;
	}
	return 0;
}

// OFFSET: 0x005A364F
// FUNCTION: fn_09056
void CRoom::UpdateRoom(short size, unsigned char type, char* passwd, char* rname)
{
	SetRoomName(rname);
	if (type == 0)
		SetPasswd(passwd);
	else
		SetRoomType(1);
	SetMaxSize(size);
	RoomInfoPacket outpacket;
	char buf[128];
	outpacket.header = HEADER_ZC_CHANGE_CHATROOM;
	outpacket.owner = GetOwner();
	outpacket.count = (short)GetSize();
	outpacket.maxsize = (short)m_maxRoomSize;
	outpacket.roomID = m_roomID;
	outpacket.type = m_type;
	memcpy_s(buf, sizeof(buf), GetRoomName(), sizeof(buf));
	buf[127] = '\0';
	outpacket.length = (short)(strlen(buf) + sizeof(outpacket));
	BroadCast(sizeof(outpacket), (char*)&outpacket, 0);
	BroadCast(strlen(buf), buf, 0);
	InstanceCCharacterMgr()->SendMsg(NULL, GetOwner(), CM_MULTICAST_ROOM_NEWENTRY, m_roomID, 0, 0 , MSGpar::CVar());
}

// OFFSET: 0x005A32A7
// FUNCTION: fn_09045
void CRoom::MemberRoleChange(unsigned long AID, const char* name, unsigned long role)
{
	if (role == 0)
	{
		OwnerChange(AID, name);
		return;
	}
	for (std::vector<MEMBER_DATA>::iterator iter = m_members.begin(); iter != m_members.end(); ++iter)
	{
		if (strncmp(iter->charName, name, 24) == 0)
		{
			iter->ROLE = role;
			RoomRolePacket outpacket;
			outpacket.header = HEADER_ZC_ROLE_CHANGE;
			outpacket.role = role;
			memcpy_s(outpacket.name, sizeof(outpacket.name), name, sizeof(outpacket.name));
			BroadCast(sizeof(outpacket), (char*)&outpacket, 0);
		}
	}
}

// OFFSET: 0x005A3339
// FUNCTION: fn_09046
void CRoom::OwnerChange(unsigned long AID, const char* name)
{
	RoomRolePacket oldOwner;
	RoomRolePacket newOwner;
	oldOwner.header = HEADER_ZC_ROLE_CHANGE;
	oldOwner.role = 1;
	newOwner.header = HEADER_ZC_ROLE_CHANGE;
	newOwner.role = 0;
	std::vector<MEMBER_DATA>::iterator iter;
	for (iter = m_members.begin(); iter != m_members.end(); ++iter)
	{
		if (iter->AID == AID && iter->ROLE == 0)
		{
			memcpy_s(oldOwner.name, sizeof(oldOwner.name), iter->charName, sizeof(oldOwner.name));
			InstanceCCharacterMgr()->SendMsg(NULL, AID, CM_MULTICAST_DESTROY_ROOM, 0, 0, 0, MSGpar::CVar());
			iter->ROLE = 1;
			BroadCast(sizeof(oldOwner), (char*)&oldOwner, 0);
			break;
		}
	}
	for (iter = m_members.begin(); iter != m_members.end(); ++iter)
	{
		if (strncmp(iter->charName, name, 24) == 0)
		{
			iter->ROLE = 0;
			memcpy_s(newOwner.name, sizeof(newOwner.name), iter->charName, sizeof(newOwner.name));
			BroadCast(sizeof(newOwner), (char*)&newOwner, 0);
			return;
		}
	}
	for (iter = m_members.begin(); iter != m_members.end(); ++iter)
	{
		if (iter->AID != AID)
		{
			iter->ROLE = 0;
			memcpy_s(newOwner.name, sizeof(newOwner.name), iter->charName, sizeof(newOwner.name));
			InstanceCCharacterMgr()->SendMsg(NULL, iter->AID, CM_MULTICAST_ROOM_NEWENTRY, m_roomID, 0, 0, MSGpar::CVar());
			BroadCast(sizeof(newOwner), (char*)&newOwner, 0);
			return;
		}
	}
}

// OFFSET: 0x005A2F04
// FUNCTION: fn_09031
void CRoom::ExpelMember(const char* name)
{
	RoomMemberPacket outpacket;
	outpacket.header = HEADER_ZC_MEMBER_EXIT;
	std::vector<MEMBER_DATA>::iterator iter = m_members.begin();
	while (iter != m_members.end())
	{
		if (strncmp(iter->charName, name, 24) == 0)
		{
			if (iter->ROLE == 0)
				return;
			m_refuseList.push_back(name);
			memcpy_s(outpacket.name, sizeof(outpacket.name), name, sizeof(outpacket.name));
			outpacket.flag = 1;
			outpacket.count = (short)(GetSize() - 1);
			BroadCast(sizeof(outpacket), (char*)&outpacket, 0);
			InstanceCCharacterMgr()->SendMsg(NULL, iter->AID, CM_SET_ROOMID, 0, 0, 0 , MSGpar::CVar());
			unsigned long AID = iter->AID;
			iter = m_members.erase(iter);
			InstanceCCharacterMgr()->SendMsg(NULL, AID, CM_ROOM_NEWENTRY, m_roomID, 0, 0 , MSGpar::CVar());
		}
		else
			++iter;
	}
}

// OFFSET: 0x005A2DCF
// FUNCTION: fn_09030
int CRoom::ExitRoom(const char* name)
{
	RoomMemberPacket outpacket;
	outpacket.header = HEADER_ZC_MEMBER_EXIT;
	std::vector<MEMBER_DATA>::iterator iter = m_members.begin();
	if (GetType() == 2)
	{
		if (iter == m_members.end())
			return GetSize();
		iter++;
	}
	while (iter != m_members.end())
	{
		if (strncmp(iter->charName, name, 24) == 0)
		{
			if (GetSize() <= 1)
			{
				InstanceCCharacterMgr()->SendMsg(NULL, iter->AID, CM_MULTICAST_DESTROY_ROOM, 0, 0, 0, MSGpar::CVar());
				memcpy_s(outpacket.name, sizeof(outpacket.name), name, sizeof(outpacket.name));
				outpacket.flag = 0;
				outpacket.count = (short)(GetSize() - 1);
				BroadCast(sizeof(outpacket), (char*)&outpacket, 0);
				m_members.erase(iter);
				return 0;
			}
			if (iter->ROLE == 0)
				OwnerChange(iter->AID, "");
			memcpy_s(outpacket.name, sizeof(outpacket.name), name, sizeof(outpacket.name));
			outpacket.flag = 0;
			outpacket.count = (short)(GetSize() - 1);
			BroadCast(sizeof(outpacket), (char*)&outpacket, 0);
			m_members.erase(iter);
			break;
		}
		++iter;
	}
	return GetSize();
}

// OFFSET: 0x005A2CB7
// FUNCTION: fn_09029
int CRoom::ExitRoom(unsigned long AID)
{
	RoomMemberPacket outpacket;
	outpacket.header = HEADER_ZC_MEMBER_EXIT;
	std::vector<MEMBER_DATA>::iterator iter = m_members.begin();
	while (iter != m_members.end())
	{
		if (iter->AID == AID)
		{
			if (GetSize() <= 1)
			{
				InstanceCCharacterMgr()->SendMsg(NULL, iter->AID, CM_MULTICAST_DESTROY_ROOM, 0, 0, 0, MSGpar::CVar());
				memcpy_s(outpacket.name, sizeof(outpacket.name), iter->charName, sizeof(outpacket.name));
				outpacket.flag = 0;
				outpacket.count = (short)(GetSize() - 1);
				BroadCast(sizeof(outpacket), (char*)&outpacket, 0);
				m_members.erase(iter);
				return 0;
			}
			if (iter->ROLE == 0)
				OwnerChange(iter->AID, "");
			memcpy_s(outpacket.name, sizeof(outpacket.name), iter->charName, sizeof(outpacket.name));
			outpacket.flag = 0;
			outpacket.count = (short)(GetSize() - 1);
			BroadCast(sizeof(outpacket), (char*)&outpacket, 0);
			m_members.erase(iter);
			break;
		}
		++iter;
	}
	return GetSize();
}

// OFFSET: 0x005A30B0
// FUNCTION: fn_09034
unsigned long CRoom::GetFirstMemberAID()
{
	std::vector<MEMBER_DATA>::iterator iter = m_members.begin() + 1;
	if (iter != m_members.end())
		return iter->AID;
	return 0;
}

// OFFSET: 0x005A35AD
// FUNCTION: fn_09052
void CRoom::SetRoomID(unsigned long roomID)
{
	m_roomID = roomID;
}

// OFFSET: 0x005A3539
// FUNCTION: fn_09049
void CRoom::SetLevel(int low, int high)
{
	m_arenaInfo.lowLevel = low;
	m_arenaInfo.highLevel = high;
}

// OFFSET: 0x005A3529
// FUNCTION: fn_09048
void CRoom::SetFee(int zeny)
{
	m_arenaInfo.fee = zeny;
}

// OFFSET: 0x005A30A9
// FUNCTION: fn_09033
int CRoom::GetFee()
{
	return m_arenaInfo.fee;
}

// OFFSET: 0x005A2C55
// FUNCTION: fn_09027
void CRoom::AddExJob(int job)
{
	m_arenaInfo.m_exJob.push_back(job);
}

// OFFSET: 0x005A3225
// FUNCTION: fn_09042
int CRoom::IsAcceptableJob(int job)
{
	for (std::list<int>::iterator iter = m_arenaInfo.m_exJob.begin(); iter != m_arenaInfo.m_exJob.end(); ++iter)
	{
		if (*iter == job)
			return 0;
	}
	return 1;
}

// OFFSET: 0x005A3005
// FUNCTION: fn_09032
int CRoom::GetAcceptableType(unsigned long AID)
{
	CCharacter* ch = InstanceCCharacterMgr()->FindCharacter(AID, 0);
	if (ch != NULL)
	{
		int zeny, level, job;
		ch->GetParameterValue(VAR_MONEY, zeny);
		ch->GetParameterValue(VAR_CLEVEL, level);
		ch->GetParameterValue(VAR_JOB, job);
		if (GetSize() >= m_maxRoomSize)
			return 0;
		if (level < m_arenaInfo.lowLevel)
			return 5;
		if (level > m_arenaInfo.highLevel)
			return 6;
		if (!IsAcceptableJob(job))
			return 7;
		return (zeny < GetFee()) + 3;
	}
	return -1;
}

// 0x5a35ea
// OFFSET: 0x005A35EA
// FUNCTION: fn_09055
void CRoom::UpdateFullRoomAchievement()
{
	for (std::vector<MEMBER_DATA>::iterator it = m_members.begin(); it != m_members.end(); ++it)
	{
		MEMBER_DATA member = *it;
		CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(member.AID, 0);
		if (pc != NULL)
			UpdateAchievement(pc, ACHEVENT_FULL_CHATROOM, 1);
	}
}
