// CDynamicNpcMgr (ASB7): the script NPCs a player can call to a place next to him (DynamicNPC.lua gives each its call
// name; the NPC itself is an ordinary one of the scripts, which serves as the template). The Lua file and its function
// are Gravity's names (strings), the class names are RTTI's; the other names are ours. ASB7 only.
#pragma once
#include "AegisBuilds.h"

#include <map>
#include <string>
#include <hash_map>
#include "NpcObj.h"

class CPC;
struct lua_State;

#pragma pack(push, 1)
struct PACKET_DYNAMICNPC_RESULT  // 0xa17, name ours: 1 not now, 2 no such NPC, 3 called already
{
	short PacketType;
	int result;
};
#pragma pack(pop)

class CDynamicNpcMgr  // 0x74 bytes
{
public:
	static bool CreateInstance();  // 0x6ff00c
	static void DestroyInstance();  // 0x6ff08b
	static CDynamicNpcMgr* GetObj() { return m_cpSelf; }

	std::pair<bool, std::string> GetNpcName(const std::string& in_CallName) const;  // 0x6ff0a3
	std::pair<bool, NpcSvrNpcInfo> GetInfo(const std::string& in_NpcName) const;  // 0x6ff111
	unsigned long GetTemplateAID(const std::string& in_NpcName) const;  // 0x6ff1dc, 0 when there is none
	bool InsertName(std::string in_CallName, std::string in_NpcName);  // 0x6ff205
	bool InsertInfo(const std::string in_NpcName, const unsigned long in_AID, const NpcSvrNpcInfo in_Info);  // 0x6ff26d
	bool IsDynamic(const std::string& in_NpcName) const;  // 0x6ff7eb

private:
	CDynamicNpcMgr();
	// OFFSET: 0x006FEF70
	// FUNCTION: fn_19226
	virtual ~CDynamicNpcMgr() {}
	bool LoadLuaFile();  // 0x6ff338

private:
	static CDynamicNpcMgr* m_cpSelf;  // 0x97efcc

	bool m_bOK;  // +0x4
	stdext::hash_map<std::string, std::string> m_names;  // +0x8, call name -> NPC name
	stdext::hash_map<std::string, NpcSvrNpcInfo> m_infos;  // +0x2c, by NPC name
	stdext::hash_map<std::string, unsigned long> m_templateAIDs;  // +0x50, by NPC name
};

// the NPCs one player has called (CPC +0x1b60)
class CPCDynamicNpc
{
public:
	enum enumRESULT
	{
		RESULT_OK = 0,
		RESULT_NOT_DYNAMIC = 1,
		RESULT_TOO_MANY = 2,
		RESULT_ALREADY_CALLED = 3,
		RESULT_FAIL = 4,
	};

	// OFFSET: 0x006FD926
	// FUNCTION: fn_19177
	CPCDynamicNpc() : m_owner(NULL) {}
	~CPCDynamicNpc();
	void Clear();  // 0x6fe3c0
	void Init(CPC* in_owner) { Clear(); m_owner = in_owner; }
	void SetMyOwner(CPC* in_owner) { m_owner = in_owner; }
	int Call(std::string in_NpcName);  // 0x6fdd7a
	bool IsMine(unsigned long in_AID) const;  // 0x6fe3c9
	bool IsCalled(std::string in_NpcName) const;  // 0x6fe3f0
	void Erase(unsigned long in_AID);  // 0x6fe136
	bool SetInUse(unsigned long in_AID);  // 0x6fdc10
	bool ClearInUse(unsigned long in_AID);  // 0x6fe45a

private:
	struct PLACE
	{
		// INLINED
		PLACE() {}
		// INLINED
		PLACE(int in_xPos, int in_yPos) : xPos(in_xPos), yPos(in_yPos) {}
		int xPos;
		int yPos;
		bool operator==(const PLACE& in_other) const { return xPos == in_other.xPos && yPos == in_other.yPos; }
	};
	PLACE GetPlace(int in_xPos, int in_yPos);  // 0x6fe168

private:
	std::map<unsigned long, std::string> m_npcs;  // +0x0, NPC name by AID
	CPC* m_owner;  // +0x8
};
