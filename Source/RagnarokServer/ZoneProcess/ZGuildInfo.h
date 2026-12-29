// CZGuildInfo (ZGuildInfo.cpp, base build PDB): a guild on the zone server: a CGuild with the guild skills (+0xf9c) and
// the packet dispatcher that hands it the inter server's packets. 0xfbc bytes.
#pragma once
#include "Guild.h"
#include "ZGuildPacketDispatcher.h"
#include <map>
class CCharacter;

// the client's member entry (ZC_MEMBERMGR_INFO): ConvertGuildMInfo and GetGuildMInfo copy 0x68 bytes per member
#pragma pack(push, 1)
struct GUILD_MEMBER_INFO
{
	int AID;
	int GID;
	short head;
	short headPalette;
	short sex;
	short job;
	short level;
	int exp;
	int status;
	int positionID;
	char memo[50];
};
#pragma pack(pop)

class CZGuildInfo : public CGuild
{
public:
	// --- pc35 additions ---
	friend class CPC;  // GD_EMERGENCYCALL and OPSkillToGuild walk m_guildMInfo
	void LoadEmblem();
	CZGuildInfo();
	virtual ~CZGuildInfo();
	virtual void Init();
	void OnAddExp(char* packet);
	void OnGetMemberFrag(char* packet);
	void DeleteRelatedGuild(char* packet);
	int GetGuildMInfo(char* buf, int);
	int ConvertGuildMInfo(GUILDMINFO info, GUILD_MEMBER_INFO& out);
	void GuildMemberAdd(char* packet);
	void SendGuildNotice(unsigned long AID);
	void GetGuildNotice(char* packet);
	void GetGuildPosition(char* packet, unsigned short size);
	void ChangeMemberPosition(char* packet, unsigned short size);
	void DisOrganizeGuild(char* packet);
	void SendGuildChat(char* text, int size);
	void SetCompressedEmblemImage(const char* image, unsigned long size, int version, int flag);
	void BroadCast(int size, char* packet);
	void DeleteMember(unsigned long GID);
	void BanMember(char* packet);
	void OnZenyUpdateAll(char* packet);
	void NotifySkillInfo(unsigned long AID);
	void OnNotifySkillData(char* packet, unsigned short size);
	void UpgradeSkillLevel(unsigned short skillID);
	int GetSkillLevel(unsigned short skillID);
	void MapChange(unsigned long id, char* mapName);
	void NotifyPositionToGuild(unsigned long id, short x, short y, int flag);
	int GetJoinGID() { return m_JoinGID; }
	void NotifyEmblem();
	void NotifyEmblem(CCharacter* in_pCharacter, int in_GDID, int in_version);
	void NotifyPositionName(unsigned long in_AID);

private:
	int IsEnableSkill(unsigned short skillID);
public:
	std::map<unsigned short, unsigned short> m_skill;  // +0xf9c (0x10 bytes)
	unsigned long MemberFragNum;  // +0xfac
	CZGuildInfoPacketDispatcher m_packetDispatcher;  // +0xfb0
	int m_JoinGID;  // +0xfb8
	int m_learnedSkillCount;  // +0x38c, name ours: the skills with a level in the inter server's list (0x694985)
};

// the cut's layout: the dispatcher at 0xfb0 (CZGuildMgr::SendPacket), the join GID at 0xfb8
