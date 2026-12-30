// ASB7 only, included by CCookingSystem.cpp: CClanSystem (0x6c2a51 to 0x6c4210, its own unit CClanSystem.cpp there). See
// CClanSystem.h for which names are Gravity's.
#include "CClanSystem.h"
#include "CharacterMgr.h"
#include "PC.h"
#include "NPC.h"
#include "EStateTypeInfoMgr.h"
#include "C2InterServerClient.h"
#include "NCriticalErrorLog.h"
#include "ClanPackets.h"
#include "PartyBookingPacket.h"
#include "ZoneEnums.h"
#include <malloc.h>

CClanSystem* CClanSystem::m_cpSelf = NULL;

namespace
{
// 0x6c2ef1: the counts, for the clan's own members
class lcBroadCastClanConnectInfo : public CBroadCastFunc
{
public:
	lcBroadCastClanConnectInfo(int in_ClanID, unsigned short in_NumConnect, unsigned short in_NumTotal)
		: m_ClanID(in_ClanID)
	{
		m_Packet.PacketType = HEADER_ZC_NOTIFY_CLAN_CONNECTINFO;
		m_Packet.NumConnect = in_NumConnect;
		m_Packet.NumTotal = in_NumTotal;
	}
	// OFFSET: 0x006C2DA1
	// FUNCTION: fn_17724
	virtual ~lcBroadCastClanConnectInfo() {}
	virtual void operator()(CPC* in_cpPC);

private:
	const int m_ClanID;
	PACKET_ZC_NOTIFY_CLAN_CONNECTINFO m_Packet;
};

// 0x6c2ebb: a clan message, for the clan's members. The sender's name is never filled in: the text has it
class lcBroadCastChatMsg : public CBroadCastFunc
{
public:
	lcBroadCastChatMsg(int in_ClanID, const char* in_Text, int in_Length)
		: m_ClanID(in_ClanID)
	{
		const int length = (unsigned int)in_Length > sizeof(m_Text) ? (int)sizeof(m_Text) : in_Length;  // unsigned: a negative length is cut too
		m_Packet.PacketType = HEADER_ZC_NOTIFY_CLAN_CHAT;
		memcpy_s(m_Text, length, in_Text, length);
		m_Packet.PacketLength = static_cast<short>(length + sizeof(m_Packet));
	}
	// OFFSET: 0x006C2D5E
	// FUNCTION: fn_17723
	virtual ~lcBroadCastChatMsg() {}
	virtual void operator()(CPC* in_cpPC);

private:
	const int m_ClanID;
	PACKET_ZC_NOTIFY_CLAN_CHAT m_Packet;
	char m_Text[232];
};
}

CClanSystem::CClanSystem()
{
	m_isOK = true;
}

// OFFSET: 0x006C2C6C
// FUNCTION: fn_17721
CClanSystem::~CClanSystem()
{
}

// 0x6c3075
// OFFSET: 0x006C3075
// FUNCTION: fn_17733
void CClanSystem::InsertClan(unsigned long in_ClanID, const ClanInfo& in_Info)
{
	m_ClanInfo[in_ClanID] = in_Info;
}

// 0x6c30a2
// OFFSET: 0x006C30A2
// FUNCTION: fn_17734
void CClanSystem::BroadCastChat(int in_ClanID, const char* in_Text, int in_Length)
{
	lcBroadCastChatMsg func(in_ClanID, in_Text, in_Length);
	CCharacterMgr::GetObj()->BroadCast(func);
}

// 0x6c3141
// OFFSET: 0x006C3141
// FUNCTION: fn_17735
bool CClanSystem::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new(std::nothrow) CClanSystem();
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->IsOK())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	if (!m_cpSelf->Init())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// 0x6c31c0
// OFFSET: 0x006C31C0
// FUNCTION: fn_17736
void CClanSystem::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// 0x6c31d8
// OFFSET: 0x006C31D8
// FUNCTION: fn_17737
CClanSystem::ClanInfo* CClanSystem::FindClanByMaster(const std::string& in_MasterName)
{
	for (std::map<int, ClanInfo>::iterator it = m_ClanInfo.begin(); it != m_ClanInfo.end(); ++it)
	{
		if (it->second.m_MasterName.compare(in_MasterName) == 0)
			return &it->second;
	}
	return NULL;
}

// 0x6c3218
// OFFSET: 0x006C3218
// FUNCTION: fn_17738
CClanSystem::ClanInfo* CClanSystem::FindClan(unsigned long in_ClanID)
{
	std::map<int, ClanInfo>::iterator it = m_ClanInfo.find(in_ClanID);
	if (it != m_ClanInfo.end())
		return &it->second;
	return NULL;
}

// 0x6c324d
// OFFSET: 0x006C324D
// FUNCTION: fn_17739
const std::string CClanSystem::GetClanName(unsigned long in_ClanID)
{
	std::map<int, ClanInfo>::iterator it = m_ClanInfo.find(in_ClanID);
	if (it != m_ClanInfo.end())
		return it->second.m_ClanName;
	return "unknown";
}

// 0x6c32c5
// OFFSET: 0x006C32C5
// FUNCTION: fn_17740
bool CClanSystem::Init()
{
	if (!LoadLuaFile())
		return false;
	MakeRelatedClanName();
	return true;
}

// 0x6c32de
// OFFSET: 0x006C32DE
// FUNCTION: fn_17741
bool CClanSystem::LoadLuaFile()
{
	NLuaState luaState;
	if (!luaState.isOK())
		return false;

	luaL_openlibs(luaState);
	lua_register((lua_State*)luaState, "InsertClanInfo", ::InsertClanInfo);

	if (luaL_loadfile(luaState, "Clanconfig.lua") != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "CClanSystem::LoadLuaFile()", MB_OK);
		return false;
	}
	if (lua_pcall(luaState, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "CClanSystem::LoadLuaFile()", MB_OK);
		return false;
	}
	lua_getglobal(luaState, "main");
	if (lua_pcall(luaState, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "CClanSystem::LoadLuaFile()", MB_OK);
		return false;
	}
	if (!lua_isstring(luaState, -1))
	{
		MessageBoxA(NULL, "second return value is not string...", "CClanSystem::LoadLuaFile()", MB_OK);
		return false;
	}
	if (!lua_toboolean(luaState, -2))
	{
		const std::string msg = std::string("error found unknown item :") + std::string(lua_tostring(luaState, -1));
		MessageBoxA(NULL, msg.c_str(), "CClanSystem::LoadLuaFile()", MB_OK);
		return false;
	}
	return true;
}

// 0x6c344d: sent for a player without a clan too (ClanID 0)
// OFFSET: 0x006C344D
// FUNCTION: fn_17742
void CClanSystem::SendChat(CPC* in_cpPC, const char* in_Text, int in_Length)
{
	const int size = in_Length + sizeof(PACKET_ZI_CLAN_CHAT);
	PACKET_ZI_CLAN_CHAT* packet = static_cast<PACKET_ZI_CLAN_CHAT*>(_malloca(size));
	if (packet == NULL)
		return;
	packet->PacketType = HEADER_ZI_CLAN_CHAT;
	packet->PacketLength = static_cast<short>(size);
	packet->ClanID = in_cpPC->GetEffective(EFST_CLAN_INFO, 0);
	packet->AID = in_cpPC->GetAccountID();
	memcpy_s(packet + 1, in_Length, in_Text, in_Length);
	C2InterServerClient::GetObj()->Send(packet->PacketLength, (const char*)packet);
	_freea(packet);
}

// 0x6c3511: the script's JoinClan, asked at the clan's master NPC
// OFFSET: 0x006C3511
// FUNCTION: fn_17743
int CClanSystem::ReqJoinClan(const char* in_MasterName, CPC* in_cpPC)
{
	if (in_MasterName == NULL || in_cpPC == NULL)
		return JOIN_UNKNOWN_CLAN;
	if (in_cpPC->GetGDID() != 0)
		return JOIN_HAS_GUILD;
	if (in_cpPC->GetEffective(EFST_CLAN_INFO, 0) != 0)
		return JOIN_ALREADY_CLAN;
	const ClanInfo* info = FindClanByMaster(in_MasterName);
	if (info == NULL)
		return JOIN_UNKNOWN_CLAN;
	if (info->m_MaxMember <= info->m_NumTotal)
		return JOIN_FULL;

	PACKET_ZI_REQ_JOIN_CLAN packet = { 0 };
	packet.PacketType = HEADER_ZI_REQ_JOIN_CLAN;
	packet.AID = in_cpPC->GetAccountID();
	packet.ClanID = info->m_ClanID;
	packet.GID = in_cpPC->GetCharacterID();
	C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
	return JOIN_OK;
}

// 0x6c35e7: LeaveClan
// OFFSET: 0x006C35E7
// FUNCTION: fn_17744
int CClanSystem::ReqLeaveClan(const char* in_MasterName, CPC* in_cpPC)
{
	if (in_MasterName == NULL || in_cpPC == NULL)
		return LEAVE_UNKNOWN_CLAN;
	const int clanID = in_cpPC->GetEffective(EFST_CLAN_INFO, 0);
	if (clanID == 0)
		return LEAVE_NO_CLAN;
	const ClanInfo* info = FindClanByMaster(in_MasterName);
	if (info == NULL)
		return LEAVE_UNKNOWN_CLAN;
	if (info->m_ClanID != clanID)
		return LEAVE_OTHER_CLAN;

	PACKET_ZI_REQ_LEAVE_CLAN packet = { 0 };
	packet.PacketType = HEADER_ZI_REQ_LEAVE_CLAN;
	packet.AID = in_cpPC->GetAccountID();
	packet.ClanID = clanID;
	packet.GID = in_cpPC->GetCharacterID();
	C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
	return LEAVE_OK;
}

// 0x6c36a6
// OFFSET: 0x006C36A6
// FUNCTION: fn_17745
void CClanSystem::AckJoinClan(unsigned long in_ClanID, unsigned long in_GID)
{
	const ClanInfo* info = FindClan(in_ClanID);
	if (info == NULL)
		return;
	CPC* pc = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (pc == NULL)
		return;
	pc->SetEffective(EFST_CLAN_INFO, 9999, in_ClanID, info->m_EmblemID, 0, 0, 0);
	for (std::vector<int>::const_iterator it = info->m_BuffList.begin(); it != info->m_BuffList.end(); ++it)
		pc->SetEffective(*it, 9999, 1, 0, 0, 0, 0);
	SendClanInfo(pc, *info);
	UpdateAchievement(pc, ACHEVENT_JOIN_CLAN, 1);
}

// 0x6c3748
// OFFSET: 0x006C3748
// FUNCTION: fn_17746
void CClanSystem::AckLeaveClan(unsigned long in_ClanID, unsigned long in_GID)
{
	const ClanInfo* info = FindClan(in_ClanID);
	if (info == NULL)
		return;
	CPC* pc = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (pc == NULL)
		return;
	if (in_ClanID != pc->GetEffective(EFST_CLAN_INFO, 0))
		return;
	pc->ResetEffective(EFST_CLAN_INFO, 0);
	for (std::vector<int>::const_iterator it = info->m_BuffList.begin(); it != info->m_BuffList.end(); ++it)
		pc->ResetEffective(*it, 0);
	PACKET_ZC_ACK_CLAN_LEAVE packet;
	packet.PacketType = HEADER_ZC_ACK_CLAN_LEAVE;
	pc->Send(sizeof(packet), (const char*)&packet);
}

// 0x6c37cc
// OFFSET: 0x006C37CC
// FUNCTION: fn_17747
void CClanSystem::SendClanInfo(CPC* in_cpPC, const ClanInfo& in_Info)
{
	const int size = sizeof(PACKET_ZC_CLANINFO) + 24 * (in_Info.m_AllyClanName.size() + in_Info.m_AntagonistClanName.size());
	PACKET_ZC_CLANINFO* packet = static_cast<PACKET_ZC_CLANINFO*>(_malloca(size));
	if (packet == NULL)
		return;
	packet->PacketType = HEADER_ZC_CLANINFO;
	packet->PacketLength = static_cast<short>(size);
	packet->EmblemID = in_Info.m_EmblemID;
	packet->NumAlly = static_cast<unsigned char>(in_Info.m_AllyClanName.size());
	packet->NumAntagonist = static_cast<unsigned char>(in_Info.m_AntagonistClanName.size());
	strcpy_s(packet->ClanName, sizeof(packet->ClanName), in_Info.m_ClanName.c_str());
	strcpy_s(packet->MasterName, sizeof(packet->MasterName), in_Info.m_MasterName.c_str());
	strcpy_s(packet->MapName, sizeof(packet->MapName), in_Info.m_MapName.c_str());
	char* name = reinterpret_cast<char*>(packet + 1);
	std::for_each(in_Info.m_AllyClanName.begin(), in_Info.m_AllyClanName.end(), [&name](const std::string& in_Name)
	{
		strcpy_s(name, 24, in_Name.c_str());
		name += 24;
	});
	std::for_each(in_Info.m_AntagonistClanName.begin(), in_Info.m_AntagonistClanName.end(), [&name](const std::string& in_Name)
	{
		strcpy_s(name, 24, in_Name.c_str());
		name += 24;
	});
	in_cpPC->Send(packet->PacketLength, (const char*)packet);
	_freea(packet);
}

// 0x6c3992
// OFFSET: 0x006C3992
// FUNCTION: fn_17748
void CClanSystem::UpdateConnectInfo(unsigned long in_ClanID, unsigned short in_NumConnect, unsigned short in_NumTotal)
{
	std::map<int, ClanInfo>::iterator it = m_ClanInfo.find(in_ClanID);
	if (it == m_ClanInfo.end())
		return;
	it->second.m_NumConnect = in_NumConnect;
	it->second.m_NumTotal = in_NumTotal;
	lcBroadCastClanConnectInfo func(in_ClanID, in_NumConnect, in_NumTotal);
	CCharacterMgr::GetObj()->BroadCast(func);
}

// 0x6c3a27
// OFFSET: 0x006C3A27
// FUNCTION: fn_17749
void CClanSystem::UpdateConnectInfo(const std::vector<ConnectInfo>& in_List)
{
	for (std::vector<ConnectInfo>::const_iterator it = in_List.begin(); it != in_List.end(); ++it)
		UpdateConnectInfo(it->ClanID, it->NumConnect, it->NumTotal);
}

// 0x6c3a58: the script's SetClanMaster marks its NPC with the clan it is the master of
// OFFSET: 0x006C3A58
// FUNCTION: fn_17750
bool CClanSystem::SetClanMaster(CNPC* in_cpNpc)
{
	const ClanInfo* info = m_cpSelf->FindClanByMaster(in_cpNpc->GetNamePtr());
	if (info != NULL && info->m_ClanID != 0)
	{
		in_cpNpc->SetEffective(EFST_CLAN_INFO, 9999, info->m_ClanID, info->m_EmblemID, 0, 0, 0);
		return true;
	}
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cclansystem.cpp", 198,
		" [SetClanMaster  func] check Npc Name!! not equal  clanconfig.lua");
	return false;
}

// 0x6c3aec: the names of each clan's allies and antagonists; an unknown id is left out
// OFFSET: 0x006C3AEC
// FUNCTION: fn_17751
void CClanSystem::MakeRelatedClanName()
{
	for (std::map<int, ClanInfo>::iterator it = m_ClanInfo.begin(); it != m_ClanInfo.end(); ++it)
	{
		ClanInfo& info = it->second;
		for (std::vector<unsigned long>::const_iterator id = info.m_AllyClanID.begin(); id != info.m_AllyClanID.end(); ++id)
		{
			const ClanInfo* other = FindClan(*id);
			if (other != NULL)
				info.m_AllyClanName.push_back(other->m_ClanName);
		}
		for (std::vector<unsigned long>::const_iterator id = info.m_AntagonistClanID.begin(); id != info.m_AntagonistClanID.end(); ++id)
		{
			const ClanInfo* other = FindClan(*id);
			if (other != NULL)
				info.m_AntagonistClanName.push_back(other->m_ClanName);
		}
	}
}

// 0x6c3b71: the answer to the question CAmpOnActorInit asks when a player enters the zone
// OFFSET: 0x006C3B71
// FUNCTION: fn_17752
void CClanSystem::AckUserClanInfo(unsigned long in_ClanID, CPC* in_cpPC)
{
	if (in_cpPC->GetGDID() <= 0)
	{
		const ClanInfo* info = FindClan(in_ClanID);
		if (info == NULL)
			return;
		in_cpPC->SetEffective(EFST_CLAN_INFO, 9999, info->m_ClanID, info->m_EmblemID, 0, 0, 0);
		std::vector<int>::const_iterator it = info->m_BuffList.begin();
		while (it != info->m_BuffList.end())
		{
			in_cpPC->SetEffective(*it, 9999, 1, 0, 0, 0, 0);
			++it;
		}
		SendClanInfo(in_cpPC, *info);

		{
			PACKET_ZC_NOTIFY_CLAN_CONNECTINFO packet;
			packet.PacketType = HEADER_ZC_NOTIFY_CLAN_CONNECTINFO;
			packet.NumConnect = info->m_NumConnect;
			packet.NumTotal = info->m_NumTotal;
			in_cpPC->Send(sizeof(packet), (const char*)&packet);
		}
	}
}

// 0x6c3e40: InsertClanInfo(name, id, emblem, master NPC, map, max members, {allies}, {antagonists}, {states})
#define AEGIS_CLAN_ARG(in_Test, in_Text) \
	if (!(in_Test)) \
	{ \
		lua_pushboolean(L, false); \
		lua_pushstring(L, ThreadText(in_Text)); \
		return 2; \
	}
// OFFSET: 0x006C3E40
// FUNCTION: fn_17762
extern "C" int InsertClanInfo(lua_State* L)
{
	AEGIS_CLAN_ARG(lua_isstring(L, -9), "argment 1st is must string")
	AEGIS_CLAN_ARG(lua_isnumber(L, -8), "argment 2nd is must number")
	AEGIS_CLAN_ARG(lua_isnumber(L, -7), "argment 3rd is must number")
	AEGIS_CLAN_ARG(lua_isstring(L, -6), "argment 4th is must string")
	AEGIS_CLAN_ARG(lua_isstring(L, -5), "argment 5th is must string")
	AEGIS_CLAN_ARG(lua_isnumber(L, -4), "argment 6th is must number")
	AEGIS_CLAN_ARG(lua_istable(L, -3), "argment 7th is must table")
	AEGIS_CLAN_ARG(lua_istable(L, -2), "argment 8th is must table")
	AEGIS_CLAN_ARG(lua_istable(L, -1), "argment 9th is must table")

	CClanSystem::ClanInfo info;

	int index = 1;
	lua_pushinteger(L, index);
	lua_gettable(L, -2);
	while (lua_type(L, -1) != LUA_TNIL)
	{
		info.m_BuffList.push_back(EStateTypeInfoMgr::GetObj()->GetEStateID(lua_tostring(L, -1)));
		lua_pop(L, 1);
		++index;
		lua_pushinteger(L, index);
		lua_gettable(L, -2);
	}
	lua_pop(L, 2);

	index = 1;
	lua_pushinteger(L, index);
	lua_gettable(L, -2);
	while (lua_type(L, -1) != LUA_TNIL)
	{
		info.m_AntagonistClanID.push_back(static_cast<unsigned long>(lua_tonumber(L, -1)));
		lua_pop(L, 1);
		++index;
		lua_pushinteger(L, index);
		lua_gettable(L, -2);
	}
	lua_pop(L, 2);

	index = 1;
	lua_pushinteger(L, index);
	lua_gettable(L, -2);
	while (lua_type(L, -1) != LUA_TNIL)
	{
		info.m_AllyClanID.push_back(static_cast<unsigned long>(lua_tonumber(L, -1)));
		lua_pop(L, 1);
		++index;
		lua_pushinteger(L, index);
		lua_gettable(L, -2);
	}
	lua_pop(L, 2);

	info.m_MaxMember = static_cast<int>(lua_tonumber(L, -1));
	lua_pop(L, 1);
	info.m_MapName = lua_tostring(L, -1);
	lua_pop(L, 1);
	info.m_MasterName = lua_tostring(L, -1);
	lua_pop(L, 1);
	info.m_EmblemID = static_cast<int>(lua_tonumber(L, -1));
	lua_pop(L, 1);
	const unsigned long clanID = static_cast<unsigned long>(lua_tonumber(L, -1));
	info.m_ClanID = clanID;
	lua_pop(L, 1);
	info.m_ClanName = lua_tostring(L, -1);
	lua_pop(L, 1);

	lua_pushboolean(L, true);
	lua_pushstring(L, ThreadText("good"));
	CClanSystem::GetObj()->InsertClan(clanID, info);
	return 2;
}
#undef AEGIS_CLAN_ARG
