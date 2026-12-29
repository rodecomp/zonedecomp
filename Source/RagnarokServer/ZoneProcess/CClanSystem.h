// CClanSystem (ASB6 only, AEGIS_ASB6): the NPC clans. Clanconfig.lua's main() calls InsertClanInfo once per clan; the inter
// server keeps the members and sends the counts. A member carries EFST_CLAN_INFO (val1 = the clan, val2 = the third Lua
// number) and the clan's own states. The singleton is made by ZsvrStartup1st (ASB6 0x860b9c, 0x30 bytes).
// CClanSystem, ClanInfo, InsertClanInfo and the class names of the broadcasts are Gravity's (strings and RTTI of ASB6 and ASB7);
// the names of the members and of the other methods are ours.
#pragma once
#include <map>
#include <string>
#include <vector>
#include "../../common/luautility/nlua.h"
#include "AegisStl.h"
#include "AegisBuilds.h"

class CPC;
class CNPC;

extern "C" int InsertClanInfo(lua_State* L);

class CClanSystem
{
public:
	struct ClanInfo  // 0xb4 bytes
	{
		// OFFSET: 0x006C2AAF
		// FUNCTION: fn_17716
		ClanInfo() : m_ClanID(0), m_EmblemID(0), m_MaxMember(0), m_NumConnect(0), m_NumTotal(0) {}  // 0x6c2aaf
		// OFFSET: 0x006C2CB8
		// FUNCTION: fn_17722
		virtual ~ClanInfo() {}

		int m_ClanID;
		std::string m_ClanName;  // +0x4
		std::string m_MasterName;  // +0x20, the NPC the scripts name a clan by (JoinClan, LeaveClan, SetClanMaster)
		int m_EmblemID;  // +0x3c, val2 of EFST_CLAN_INFO and the first number of ZC_CLANINFO; its meaning is inferred
		std::vector<int> m_BuffList;  // +0x40, the members' states
		int m_MaxMember;  // +0x50
		unsigned short m_NumConnect;  // +0x54
		unsigned short m_NumTotal;  // +0x56
		std::string m_MapName;  // +0x58
		std::vector<AEGIS_CONST_ELEM unsigned long> m_AllyClanID;  // +0x74
		std::vector<AEGIS_CONST_ELEM unsigned long> m_AntagonistClanID;  // +0x84
		std::vector<std::string> m_AllyClanName;  // +0x94, filled after the file is read
		std::vector<std::string> m_AntagonistClanName;  // +0xa4
	};
	struct ConnectInfo  // an entry of PACKET_IZ_CLAN_CONNECTINFO_ALL
	{
		unsigned long ClanID;
		unsigned short NumConnect;
		unsigned short NumTotal;
	};
	enum enumJoinResult  // what the script's JoinClan returns
	{
		JOIN_OK = 0,
		JOIN_ALREADY_CLAN = 1,
		JOIN_HAS_GUILD = 2,
		JOIN_FULL = 3,
		JOIN_UNKNOWN_CLAN = 4
	};
	enum enumLeaveResult  // LeaveClan
	{
		LEAVE_OK = 0,
		LEAVE_NO_CLAN = 1,
		LEAVE_OTHER_CLAN = 2,
		LEAVE_UNKNOWN_CLAN = 3
	};

public:
	static bool CreateInstance();
	static void DestroyInstance();
	static CClanSystem* GetObj() { return m_cpSelf; }

public:
	bool LoadLuaFile();
	bool IsOK() const { return m_isOK; }
	void InsertClan(unsigned long in_ClanID, const ClanInfo& in_Info);
	void MakeRelatedClanName();
	const std::string GetClanName(unsigned long in_ClanID);
	int ReqJoinClan(const char* in_MasterName, CPC* in_cpPC);
	int ReqLeaveClan(const char* in_MasterName, CPC* in_cpPC);
	void AckJoinClan(unsigned long in_ClanID, unsigned long in_GID);
	void AckLeaveClan(unsigned long in_ClanID, unsigned long in_GID);
	void AckUserClanInfo(unsigned long in_ClanID, CPC* in_cpPC);
	void UpdateConnectInfo(unsigned long in_ClanID, unsigned short in_NumConnect, unsigned short in_NumTotal);
	void UpdateConnectInfo(const std::vector<ConnectInfo>& in_List);
	void SendChat(CPC* in_cpPC, const char* in_Text, int in_Length);
	void BroadCastChat(int in_ClanID, const char* in_Text, int in_Length);
	 bool SetClanMaster(CNPC* in_cpNpc);

private:
	ClanInfo* FindClan(unsigned long in_ClanID);
	ClanInfo* FindClanByMaster(const std::string& in_MasterName);
	bool Init();
	void SendClanInfo(CPC* in_cpPC, const ClanInfo& in_Info);

	static CClanSystem* m_cpSelf;

	bool m_isOK;
	std::map<int, ClanInfo> m_ClanInfo;  // +0x4

private:
	CClanSystem();
	virtual ~CClanSystem();
};
