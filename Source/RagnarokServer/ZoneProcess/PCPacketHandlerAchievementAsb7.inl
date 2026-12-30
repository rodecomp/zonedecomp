// The achievements' packets and the name with the title (ASB7; included by PCPacketHandler.cpp behind AEGIS_ASB7).
// Names are ours.
#include "Achievement/CAchievementMgr.h"

#pragma pack(push, 1)
struct PACKET_CZ_ACHIEVEMENT  // 0xa25 take the rewards (an achievement), 0xa2e wear the title (a title, 0 none)
{
	short PacketType;
	int ID;
};
struct PACKET_ZC_CHANGE_TITLE  // 0xa2f
{
	short PacketType;
	unsigned char result;  // 0 done
	int titleID;
};
struct PACKET_ZC_ACK_REQNAMEALL_TITLE  // 0xa30: a player's names; ASB7 sends it in every case
{
	short PacketType;
	unsigned long AID;
	char CName[24];
	char PName[24];
	char GName[24];
	char RName[24];  // the position in the guild, or the clan's name
	int titleID;
};
#pragma pack(pop)
static_assert(sizeof(PACKET_ZC_ACK_REQNAMEALL_TITLE) == 106, "packet 0xa30");

// 0x5158e9: the title of an achievement whose rewards are taken; all in sight see the new name
// OFFSET: 0x005158E9
// FUNCTION: fn_05974
void CPCPacketHandler::OnChangeTitle(const PACKET_CZ_ACHIEVEMENT& in_Packet)
{
	PACKET_ZC_CHANGE_TITLE ack;
	ack.PacketType = 0xa2f;
	ack.titleID = in_Packet.ID;
	if (in_Packet.ID != 0)
	{
		const int achievementID = CAchievementMgr::GetObj()->GetTitleAchievementID(in_Packet.ID);
		if (achievementID < 0)
		{
			ack.result = 1;
			m_pc->Send(sizeof(ack), (char*)&ack);
			return;
		}
		if (!m_pc->m_achievementMgr.IsRewarded(achievementID))
		{
			ack.result = 1;
			m_pc->Send(sizeof(ack), (char*)&ack);
			return;
		}
	}
	m_pc->m_characterInfo.titleID = in_Packet.ID;
	ack.result = 0;
	m_pc->Send(sizeof(ack), (char*)&ack);

	int xPos = 0;
	NEIGHBORHOOD_SECTION sections = { NULL, NULL, NULL, NULL };
	int yPos = 0;
	m_pc->GetParameterValue(VAR_CURXPOS, xPos);
	m_pc->GetParameterValue(VAR_CURYPOS, yPos);
	CSectionMgr& sectionMgr = m_pc->m_mapRes->m_sectionMgr;
	sectionMgr.GetNeighborhoodSections(xPos, yPos, 0x12, &sections);
	int guildID = 0;
	m_pc->GetParameterValue(VAR_GDID, guildID);
	const int clanID = m_pc->GetEffective(EFST_CLAN_INFO, 0);

	PACKET_ZC_ACK_REQNAMEALL_TITLE name = { 0 };
	name.PacketType = 0xa30;
	name.AID = m_pc->GetAccountID();
	name.titleID = m_pc->m_characterInfo.titleID;
	memcpy_s(name.CName, sizeof(name.CName), m_pc->m_characterInfo.characterName, sizeof(name.CName));
	name.CName[sizeof(name.CName) - 1] = 0;
	memcpy_s(name.PName, sizeof(name.PName), m_pc->m_characterInfo.partyID, sizeof(name.PName));
	name.PName[sizeof(name.PName) - 1] = 0;
	if (guildID > 0)
	{
		CGuild* const guild = g_ZGuildMgr.SearchGuild(guildID);
		if (guild != NULL)
		{
			memcpy_s(name.GName, sizeof(name.GName), m_pc->GetGuildName(), sizeof(name.GName));
			name.GName[sizeof(name.GName) - 1] = 0;
			const char* const posName = guild->GetPosName(guild->GetGuildPosID(m_pc->GetCharacterID()));
			if (posName != NULL)
				memcpy_s(name.RName, sizeof(name.RName), posName, sizeof(name.RName));
		}
	}
	else if (clanID > 0)
	{
		const std::string clanName = CClanSystem::GetObj()->GetClanName(clanID);
		memcpy_s(name.RName, sizeof(name.RName), clanName.c_str(), clanName.size());
		name.RName[sizeof(name.RName) - 1] = 0;
	}
	for (int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* const section = sections.section[i];
		if (section == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator iter = section->begin(); iter != section->end(); ++iter)
		{
			CCharacter* const character = *iter;
			if (character == NULL)
				continue;
			if (character->GetType() == PC_TYPE && m_pc->IsMyArea(character, 0x12) == 1)
				character->Send(sizeof(name), (char*)&name);
		}
	}
}

// 0x514de6
// OFFSET: 0x00514DE6
// FUNCTION: fn_05961
void CPCPacketHandler::OnAchievementReward(const PACKET_CZ_ACHIEVEMENT& in_Packet)
{
	if (!m_pc->m_isValid)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6c74, 4, timeGetTime());
		return;
	}
	m_pc->m_achievementMgr.ReqReward(in_Packet.ID);
}

bool CPCPacketHandler::DispatchPacketAchievement(short in_Header, int in_Length)
{
	PACKET_CZ_ACHIEVEMENT packet = { 0 };
	switch (in_Header)
	{
	case 0xa25:
		m_recvQueue->GetData(sizeof(packet), (char*)&packet);
		OnAchievementReward(packet);
		return true;
	case 0xa2e:
		m_recvQueue->GetData(sizeof(packet), (char*)&packet);
		OnChangeTitle(packet);
		return true;
	}
	return false;
}
