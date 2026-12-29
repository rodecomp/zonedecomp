// CZGuildInfoPacketDispatcher (ZGuildPacketDispatcher.cpp, base build PDB): hands the inter server's guild packets to
// the CZGuildInfo that holds it (the older decompilation's names, the base build's cut decides what exists: the
// emblem, zeny and the empty handlers are folded or inlined there).
#pragma once

class CZGuildInfo;

class CZGuildInfoPacketDispatcher
{
public:
	CZGuildInfoPacketDispatcher();
	virtual ~CZGuildInfoPacketDispatcher();
	void OnGetMemberInfoFrag(unsigned long a, short cmd, unsigned short len, char* p);
	void OnAddExp(unsigned long a, short cmd, unsigned short len, char* p);
	void OnGuildChat(unsigned long a, short cmd, unsigned short len, char* p);
	void OnDeleteRelatedGuild(unsigned long a, short cmd, unsigned short len, char* p);
	void OnGuildMemberAdd(unsigned long a, short cmd, unsigned short len, char* p);
	void OnGuildNotice(unsigned long a, short cmd, unsigned short len, char* p);
	void OnAckChangeMemberPos(unsigned long a, short cmd, unsigned short len, char* p);
	void OnAckGuildPosition(unsigned long a, short cmd, unsigned short len, char* p);
	void OnDisOrganizeGuildResult(unsigned long a, short cmd, unsigned short len, char* p);
	void OnAddAllyGuild(unsigned long a, short cmd, unsigned short len, char* p);
	void OnAddHostileGuild(unsigned long a, short cmd, unsigned short len, char* p);
	void OnUpdateCharStat(unsigned long a, short cmd, unsigned short len, char* p);
	void OnZenyUpdateAll(unsigned long a, short cmd, unsigned short len, char* p);
	void OnChangeMaxUser(unsigned long a, short cmd, unsigned short len, char* p);
	void OnFreeGuild(unsigned long a, short cmd, unsigned short len, char* p);
	void OnAckLeaveGuild(unsigned long a, short cmd, unsigned short len, char* p);
	void OnAckBanGuild(unsigned long a, short cmd, unsigned short len, char* p);
	void GetGuildBanishInfo(unsigned long a, short cmd, unsigned short len, char* p);
	void GetGuildMPosition(unsigned long a, short cmd, unsigned short len, char* p);
	void GetGuildInfo(unsigned long a, short cmd, unsigned short len, char* p);
	void GetGuildMInfo(unsigned long a, short cmd, unsigned short len, char* p);
	void GetGuildAllyInfo(unsigned long a, short cmd, unsigned short len, char* p);
	void OnMapChange(unsigned long a, short cmd, unsigned short len, char* p);
	int OnProcess();
	int DispatchPacket(unsigned long a, short cmd, unsigned short len, char* p);
	void OnChangeEmblem(unsigned long GDID, unsigned short len, char* p);  // name ours

	CZGuildInfo* m_guildInfo;  // +4
};
