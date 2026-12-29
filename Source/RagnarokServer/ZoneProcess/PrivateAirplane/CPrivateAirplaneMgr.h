// CPrivateAirplaneMgr: the private airplane (ASB7): an item takes the player from some maps to a map of their choice.
// PrivateAirplane.lua lists the maps and the items. ASB7 only. The class name and the Lua functions are Gravity's (RTTI,
// strings); the others are ours, and so is the file's name.
// Packet 0xa49 calls it (PCPacketHandlerMiscAsb7.inc).
#pragma once
#include "../AegisBuilds.h"

#include <set>
#include <string>

class CPC;

class CPrivateAirplaneMgr  // 0x20 bytes
{
public:
	enum enumResult  // of packet 0xa4a
	{
		RESULT_OK = 0,
		RESULT_NO_ITEM = 2,
		RESULT_BAD_DESTINATION = 3,
		RESULT_BAD_START = 4,
		RESULT_BUSY = 5
	};

	static bool CreateInstance();  // 0x70de87
	static void DestroyInstance();  // 0x70df06
	static CPrivateAirplaneMgr* GetObj() { return m_cpSelf; }

	void InsertStartableMap(std::string in_MapName);  // 0x70df80
	void InsertEndableMap(std::string in_MapName);  // 0x70df29
	void InsertNeedItem(int in_ITID);  // 0x70df62

	void Use(CPC* in_pPC, std::string in_MapName, int in_ITID);  // 0x70dc73

private:
	CPrivateAirplaneMgr();  // 0x70db8c
	// OFFSET: 0x0070DBD7
	// FUNCTION: fn_19651
	virtual ~CPrivateAirplaneMgr() {}
	bool Init();  // 0x70df1e
	bool LoadLuaFile();  // 0x70e061
	bool IsStartableMap(std::string in_MapName) const;  // 0x70e022
	bool IsEndableMap(std::string in_MapName) const;  // 0x70dfb9
	bool IsNeedItem(int in_ITID) const;  // 0x70dff8
	static void SendResult(CPC* in_pPC, int in_Result);  // 0x70e1af

private:
	static CPrivateAirplaneMgr* m_cpSelf;  // 0x97f868

	bool m_bOK;  // +0x4
	std::set<std::string> m_StartableMap;  // +0x8
	std::set<std::string> m_EndableMap;  // +0x10
	std::set<int> m_NeedItem;  // +0x18
};
