// CRoomMgr (RoomMgr.cpp, base build PDB): the chat rooms, one global (g_roomMgr). The rooms come from a pool and are
// found by their ID, which AddRoom counts up from 1.
#pragma once
#include <map>
#include "../NetLib/MemoryMgr.h"
#include "Room.h"

class CRoomMgr
{
public:
	CRoomMgr();
	virtual ~CRoomMgr();
	void Init(int maxcount);
	void Reset();
	CRoom* SearchRoom(unsigned long roomID);
	unsigned char CreateRoom(const char* rname, const char* name, unsigned long AID, int size, unsigned long& roomID,
		char* passwd);
	int DeleteRoom(unsigned long roomID);
	unsigned char EnterRoom(unsigned long roomID, const char* name, unsigned long AID, const char* passwd);
	void GetRoomMembers(int& count, char* buf, int in_nMaxBufSize, unsigned long roomID);
	void UpdateRoom(unsigned long roomID, unsigned long AID, short size, unsigned char type, char* passwd,
		char* rname);
	void ReqChangeRole(unsigned long roomID, unsigned long AID, const char* name, unsigned long role);
	void ExpelMember(unsigned long roomID, unsigned long AID, const char* name);
	int ExitRoom(unsigned long roomID, const char* name);
	unsigned long GetOwner(unsigned long roomID);
	int GetSize(unsigned long roomID);
	int GetMaxSize(unsigned long roomID);
	unsigned char GetType(unsigned long roomID);
	const char* GetRoomName(unsigned long roomID);

private:
	unsigned long AddRoom(CRoom* room);

	CMemoryMgr<CRoom> m_roomMPool;
	std::map<unsigned long, CRoom*> m_rooms;
	unsigned long m_roomID;
};

extern CRoomMgr g_roomMgr;
