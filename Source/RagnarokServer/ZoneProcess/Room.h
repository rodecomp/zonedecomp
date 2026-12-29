// CRoom (Room.cpp, base build PDB): a chat room (and the arena's waiting room): its members (the first with role 0
// owns it), the names it refuses, and the arena's level range, fee and refused jobs. CRoomMgr (RoomMgr.h) keeps them.
#pragma once
#include <list>
#include <string>
#include <vector>

struct MEMBER_DATA
{
	unsigned long AID;
	unsigned long ROLE;
	char charName[24];
};

struct ARENA_ROOM_INFO
{
	int fee;
	int lowLevel;
	int highLevel;
	std::list<int> m_exJob;
};

class CRoom
{
public:
	CRoom();
	virtual ~CRoom();
	void Init();
	const char* GetRoomName();
	void SetRoomName(const char* name);
	int InsertMember(const char* name, unsigned long AID, unsigned long Role);
	void SetRoomType(unsigned char flag);
	int IsCorrectPasswd(const char* passwd);
	int GetSize();
	int IsAcceptablePC(const char* name);
	void Reset();
	void SetPasswd(const char* passwd);
	void SetMaxSize(int maxsize);
	void GetRoomMembers(int& count, char* buf, int in_nMaxBufSize);
	void BroadCast(int len, char* buf, unsigned long AID);
	void UpdateRoom(short size, unsigned char type, char* passwd, char* rname);
	unsigned long GetOwner();
	void MemberRoleChange(unsigned long AID, const char* name, unsigned long role);
	void OwnerChange(unsigned long AID, const char* name);
	void ExpelMember(const char* name);
	int ExitRoom(const char* name);
	int ExitRoom(unsigned long AID);
	int GetMaxSize();
	unsigned char GetType();
	void SetRoomID(unsigned long roomID);
	unsigned long GetFirstMemberAID();
	int GetAcceptableType(unsigned long AID);
	void UpdateFullRoomAchievement();  // 0x5a35ea, name ours
	void SetLevel(int low, int high);
	void SetFee(int zeny);
	void AddExJob(int job);
	int GetFee();
private:
	int IsAcceptableJob(int job);

	char m_roomName[128];
	unsigned long m_roomID;
	int m_maxRoomSize;
	ARENA_ROOM_INFO m_arenaInfo;
	char m_password[8];
	unsigned char m_type;
	std::vector<MEMBER_DATA> m_members;
	std::list<std::string> m_refuseList;
};
