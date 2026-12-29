// CRoomMgr: the chat rooms. Parameter and local names are the PDB's; the packets are local structs of ours.
#include "AegisChanges.h"
#include "ZoneEnums.h"
#include "RoomMgr.h"
#include "CharacterMgr.h"
#include "ZoneEnums.h"

#pragma pack(push, 1)
struct RoomRefusePacket  // ZC_REFUSE_ENTER_ROOM (0xda)
{
	short header;
	unsigned char result;
};

struct RoomEnterReplyPacket  // ZC_ENTER_ROOM (0xdb); the members follow
{
	short header;
	short length;
	unsigned long roomID;
};
#pragma pack(pop)

// OFFSET: 0x005A3951
// FUNCTION: fn_09066
CRoomMgr::CRoomMgr()
{
}

// OFFSET: 0x005A3A36
// FUNCTION: fn_09069
CRoomMgr::~CRoomMgr()
{
}

// OFFSET: 0x005A4007
// FUNCTION: fn_09087
void CRoomMgr::Init(int maxcount)
{
	Reset();
	m_roomMPool.Init(maxcount);
}

// OFFSET: 0x005A4055
// FUNCTION: fn_09089
void CRoomMgr::Reset()
{
	m_roomID = 1;
}

// OFFSET: 0x005A405D
// FUNCTION: fn_09090
CRoom* CRoomMgr::SearchRoom(unsigned long roomID)
{
	std::map<unsigned long, CRoom*>::iterator iter;
	iter = m_rooms.find(roomID);
	if (iter != m_rooms.end())
		return iter->second;
	return NULL;
}

// OFFSET: 0x005A3B86
// FUNCTION: fn_09075
unsigned char CRoomMgr::CreateRoom(const char* rname, const char* name, unsigned long AID, int size,
	unsigned long& roomID, char* passwd)
{
	CRoom* room = m_roomMPool.Alloc();
	if (room != NULL)
	{
		room->Init();
		room->SetRoomName(rname);
		room->SetMaxSize(size);
		room->SetPasswd(passwd);
		room->InsertMember(name, AID, 0);
		roomID = AddRoom(room);
		room->SetRoomID(roomID);
		return 0;
	}
	return 1;
}

// OFFSET: 0x005A3B5E
// FUNCTION: fn_09074
unsigned long CRoomMgr::AddRoom(CRoom* room)
{
	m_rooms[++m_roomID] = room;
	return m_roomID;
}

// OFFSET: 0x005A3BF0
// FUNCTION: fn_09076
int CRoomMgr::DeleteRoom(unsigned long roomID)
{
	std::map<unsigned long, CRoom*>::iterator iter;
	iter = m_rooms.find(roomID);
	if (iter != m_rooms.end())
	{
		iter->second->Reset();
		m_roomMPool.Free(iter->second);
		m_rooms.erase(iter);
		return 1;
	}
	return 0;
}

// OFFSET: 0x005A3C47
// FUNCTION: fn_09077
unsigned char CRoomMgr::EnterRoom(unsigned long roomID, const char* name, unsigned long AID, const char* passwd)
{
	CRoom* room = SearchRoom(roomID);
	if (room == NULL)
		return 0xff;
	unsigned char result;
	if (!room->IsAcceptablePC(name))
	{
		result = 2;
	}
	else
	{
		int acceptable = 1;
		switch (room->GetType())
		{
		case 0:
			acceptable = room->IsCorrectPasswd(passwd);
			if (!acceptable)
				result = 1;
			break;
		case 2:
			result = (unsigned char)room->GetAcceptableType(AID);
			acceptable = result == 3;
			break;
		}
		if (acceptable)
		{
			if (room->InsertMember(name, AID, 1))
				result = 3;
			else
				result = 0;
		}
	}
	if (result != 3)
	{
		RoomRefusePacket outpacket;
		outpacket.header = 0xda;
		outpacket.result = result;
		InstanceCCharacterMgr()->SendMsg(NULL, AID, CM_SEND_PACKET, 3, (int)&outpacket, 0, MSGpar::CVar());
		return result;
	}
	char buf[0x400];
	RoomEnterReplyPacket packet;
	RoomEnterReplyPacket* outpacket = &packet;
	outpacket->header = 0xdb;
	outpacket->roomID = roomID;
	outpacket->length = 8;
	int count = 0;
	g_roomMgr.GetRoomMembers(count, buf, sizeof(buf), roomID);
	outpacket->length += (short)count;
	InstanceCCharacterMgr()->SendMsg(NULL, AID, CM_SEND_PACKET, 8, (int)outpacket, 0, MSGpar::CVar());
	InstanceCCharacterMgr()->SendMsg(NULL, AID, CM_SEND_PACKET, count, (int)buf, 0, MSGpar::CVar());
	return 3;
}

// OFFSET: 0x005A3E6F
// FUNCTION: fn_09082
void CRoomMgr::GetRoomMembers(int& count, char* buf, int in_nMaxBufSize, unsigned long roomID)
{
	CRoom* room = SearchRoom(roomID);
	if (room != NULL)
		room->GetRoomMembers(count, buf, in_nMaxBufSize);
	else
		count = 0;
}

// OFFSET: 0x005A408F
// FUNCTION: fn_09091
void CRoomMgr::UpdateRoom(unsigned long roomID, unsigned long AID, short size, unsigned char type, char* passwd,
	char* rname)
{
	CRoom* room = SearchRoom(roomID);
	if (room != NULL && AID == room->GetOwner())
		room->UpdateRoom(size, type, passwd, rname);
}

// OFFSET: 0x005A4022
// FUNCTION: fn_09088
void CRoomMgr::ReqChangeRole(unsigned long roomID, unsigned long AID, const char* name, unsigned long role)
{
	CRoom* room = SearchRoom(roomID);
	if (room != NULL && AID == room->GetOwner())
		room->MemberRoleChange(AID, name, role);
}

// OFFSET: 0x005A3E06
// FUNCTION: fn_09079
void CRoomMgr::ExpelMember(unsigned long roomID, unsigned long AID, const char* name)
{
	CRoom* room = SearchRoom(roomID);
	if (room != NULL && AID == room->GetOwner())
		room->ExpelMember(name);
}

// OFFSET: 0x005A3DD0
// FUNCTION: fn_09078
int CRoomMgr::ExitRoom(unsigned long roomID, const char* name)
{
	CRoom* room = SearchRoom(roomID);
	if (room != NULL)
	{
		if (room->ExitRoom(name) <= 0)
			DeleteRoom(roomID);
		else
			return 1;
	}
	return 0;
}

// OFFSET: 0x005A3E51
// FUNCTION: fn_09081
unsigned long CRoomMgr::GetOwner(unsigned long roomID)
{
	CRoom* room = SearchRoom(roomID);
	if (room != NULL)
		return room->GetOwner();
	return 0;
}

// OFFSET: 0x005A3EB8
// FUNCTION: fn_09084
int CRoomMgr::GetSize(unsigned long roomID)
{
	CRoom* room = SearchRoom(roomID);
	if (room != NULL)
		return room->GetSize();
	return 0;
}

// OFFSET: 0x005A3E33
// FUNCTION: fn_09080
int CRoomMgr::GetMaxSize(unsigned long roomID)
{
	CRoom* room = SearchRoom(roomID);
	if (room != NULL)
		return room->GetMaxSize();
	return 0;
}

// OFFSET: 0x005A3ED6
// FUNCTION: fn_09085
unsigned char CRoomMgr::GetType(unsigned long roomID)
{
	CRoom* room = SearchRoom(roomID);
	if (room != NULL)
		return room->GetType();
	return 0xff;
}

// OFFSET: 0x005A3E9A
// FUNCTION: fn_09083
const char* CRoomMgr::GetRoomName(unsigned long roomID)
{
	CRoom* room = SearchRoom(roomID);
	if (room != NULL)
		return room->GetRoomName();
	return NULL;
}

