#include "AegisChanges.h"
#include "GameNames.h"
#define _USE_32BIT_TIME_T  // time_t as the zone has it
#include "PC.h"
#include "PCPacketHandler.h"
#include "ZoneProcessStuff.h"
#include "AmpOnActorInit.h"
#include "PCPacketHandlerPackets.h"
#include "MAKABLEITEM_INFO.h"
#include "PartyJoinReqAckPacket.h"
#include "ExpParameter.h"
#include "CharacterMgr.h"
#include "Room.h"
#include "SkillTypeInfo.h"
#include "CVarLenPacketPtr.h"
#include "ZoneScript.h"
#include "MapRes.h"
#include "ZGuildInfo.h"
#include "ZGuildMgr.h"
#include "ZoneEnums.h"
#include "SkillID.h"
#include "MakerRankMgr.h"
#include "NpcPet.h"
#include "IVItItem.h"
#include "MAKABLEITEM_INFO.h"
#include "CommonItemInfo.h"
#include "Player/Inventory/CItemDBFmtBuffer.h"
#include "ITP.h"
#include "StatusLog.h"
void TransformFloatPosCellPos(float in_Pos, int& out_Cell, int& out_Sub);  // PC.cpp
#include "Client/C2StreamObject.h"
#include "PacketLengthExMgr.h"
#include "NCriticalErrorLog.h"
#include "CDisconnectLog.h"
#include "MSGpar.h"
#include "SkillTypeInfoMgr.h"
#include "Skills/SK_SA_AUTOSPELL.h"
#include "MapResMgr.h"
#include "RoomMgr.h"
#include "MonParameterMgr.h"
#include "ScriptEventMgr.h"
#include "ITPMgr.h"
#include "AgitMapRes.h"
#include "SiegeTimeAsb6.h"
extern CITPMgr g_itpMgr;
int IsSetting(unsigned int in_Kind);  // ZoneProcess.cpp, no source
extern int g_cashShopPasswordCheck;  // ZoneProcess.cpp, no source
#define Trace(...) ((void)0)
#include "NpcHomun.h"
#include "NPCMercenaryV2.h"
#include "HuntingList.h"
#include "PC_SKILL_INFO.h"
#include "CharacterNameDictionary.h"
#include "ZGuildInfo.h"
void MakeLower(char* in_pStr);  // below
extern int SPEEDHACK_DETECTETIME;  // ZoneProcess.cpp, no source
extern int g_reqUserCount;  // ZoneProcess.cpp, no source
extern int g_AMTterm;  // ZoneProcess.cpp, no source
extern int g_isGuildDelete;  // ZoneProcess.cpp, no source
extern int g_ForeignCode;  // ZoneProcess.cpp, no source
extern int g_SimpleCashShop;  // ZoneProcess.cpp, no source
extern int g_isSendMailOn;  // ZoneProcess.cpp, no source
extern int g_isAddMailItem;  // idem
#include "GVar.h"
#include "CPCFriendClass.h"
#include <stdarg.h>
#include <time.h>
#include "NpcMob.h"
#include "ItemLog.h"
extern CItemLog g_itemLog;  // ItemLog.cpp
#include "CAuctionCtrl.h"
#include "CUserBlockMgr.h"
#include "BattleFieldMapRes.h"
#include "CUnhandledExceptionZsvrLog.h"
#include "CDumpAnalysisHelper.h"
#include "PathFinder.h"
#include "PosDir.h"
#include "UIDGenerator.h"
extern int g_storePasswordCheck;  // ZoneProcess.cpp, no source
#define abs(x) (::abs((int)(x)))
#include "ErrorLog.h"
#include "ServerInfo.h"
#define g_characterMgr (*InstanceCCharacterMgr())
#include <ctype.h>
#include <mmsystem.h>
#include <math.h>
#include "CBigMonster.h"
#include "Skills/SK_MC_CARTDECORATE.h"
#include "AsyncDBWork/SaveAllADBWork.h"
#include "AsyncDBWork/NAsyncDBMgr.h"
#include "ObjectRecycleMgr.h"
#include "SSIMgr.h"
#include "PCItemInventory.h"
#include "Skills/SK_SC_AUTOSHADOWSPELL.h"
#include "Skills/SkillTypeInfoAsb7.h"
#include "PartyBookingSystemMgr.h"
#include "PetDB.h"
#include "PCProperty.h"
#include "PetLog.h"
#include "PetDefaultValue.h"
#include "Inventory.h"
#include "CharInfoDB.h"
#include "C2InterServerClient.h"
#include "CClanSystem.h"
#include "ClanPackets.h"
#include <algorithm>
#include "CCreateLog.h"
#include "SimpleCashItemShopScript.h"
#include "AsyncDBWork/BargainSaleADBWorks.h"
#include "PCPacketHandlerBargainSaleAsb6.inl"
#include "PCPacketHandlerEntryQueueAsb6.inl"
#include "PCPacketHandlerAsb7.inl"
#include "PCPacketHandlerRodexAsb7.inl"
#include "PCPacketHandlerAchievementAsb7.inl"
#include "PCPacketHandlerBankingAsb7.inl"
#include "PCPacketHandlerBoxAsb7.inl"
#include "PCPacketHandlerMiscAsb7.inl"

// what keeps a store open: a player, or in ASB7 also an assistant, whose account ID is an NPC's; name ours

namespace
{
bool GM_RegenBoss(CPC* in_pc, const char* in_pCmd);
bool GM_OneKillMonster(CPC* in_pc, const char* in_pCmd);
bool GM_BossInfo(CPC* in_pc, const char* in_pCmd);
bool GM_TryCaptureMonster(CPC* in_pc, const char* in_pCmd);
bool GM_ReSetAgitInvest(CPC* in_pc, const char* in_pCmd);
bool GM_Agit(CPC* in_pc, const char* in_pCmd);
bool GM_Pet(CPC* in_pc, const char* in_pCmd);
bool GM_Aspd(CPC* in_pc, const char* in_pCmd);
}

extern CPetLog g_petLog;  // PetLog.cpp
extern std::map<int, int> g_packetLenMap;
extern CStatusLog g_statusLog;


#pragma pack(push, 1)
struct PACKET_CZ_STATUS_CHANGE
{
	short PacketType;
	unsigned short statusID;
	unsigned char changeAmount;
};

struct PACKET_ZC_STATUS_CHANGE_ACK
{
	short PacketType;
	unsigned short statusID;
	unsigned char result;
	unsigned char value;
};

struct PACKET_ZC_STATUS_CHANGE
{
	short PacketType;
	unsigned short statusID;
	unsigned char value;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct PACKET_ZC_NOTIFY_PLAYERMOVE
{
	short PacketType;
	unsigned long moveStartTime;
	unsigned char MoveData[6];
};
#pragma pack(pop)

struct PACKET_ZC_NOTIFY_CHAT
{
	short PacketType;
	unsigned short PacketLength;
	unsigned long GID;
};

#pragma pack(push, 1)
struct PACKET_CZ_USE_SKILL
{
	short PacketType;
	short selectedLevel;
	unsigned short SKID;
	unsigned long targetID;
};

struct PACKET_CZ_REQ_MAKINGARROW
{
	short PacketType;
	ITEMID id;
};

struct PACKET_CZ_REQ_CHANGECART
{
	short PacketType;
	short num;
};

struct PACKET_CZ_REQ_ITEMREPAIR
{
	short PacketType;
	short index;
};

struct PACKET_CZ_REQMAKINGHOMUN
{
	short PacketType;
	unsigned char result;
};

struct PACKET_ZH_REQ_REMAINTIME
{
	short PacketType;
	unsigned long AID;
};

struct PACKET_CZ_REQ_ACCOUNTNAME
{
	short PacketType;
	unsigned long AID;
};

struct PACKET_ZC_ACK_ACCOUNTNAME
{
	short PacketType;
	unsigned long AID;
	char name[24];
};

struct PACKET_CZ_REQ_COUPLE
{
	short PacketType;
	unsigned long AID;
};

struct PACKET_ZC_REQ_COUPLE
{
	short PacketType;
	unsigned long AID;
	unsigned long GID;
	char name[24];
};

struct PACKET_CZ_JOIN_COUPLE
{
	short PacketType;
	unsigned long AID;
	unsigned long GID;
	int answer;
};

struct PACKET_CZ_REQ_JOIN_BABY
{
	short PacketType;
	unsigned long AID;
};

struct PACKET_ZC_BABYMSG
{
	short PacketType;
	unsigned long MsgNo;
};

struct PACKET_ZC_REQ_BABY
{
	short PacketType;
	unsigned long AID;
	unsigned long GID;
	char name[24];
};

struct PACKET_CZ_JOIN_BABY
{
	short PacketType;
	unsigned long AID;
	unsigned long GID;
	int answer;
};

struct PACKET_CZ_REQ_WEAPONREFINE
{
	short PacketType;
	unsigned long Index;
};

struct PACKET_CZ_AGREE_STARPLACE
{
	short PacketType;
	char which;
};

struct PACKET_XX_2911
{
	short PacketType;
	short value;
};
#pragma pack(pop)
#pragma pack(push, 1)
struct PACKET_CZ_ENTER
{
	short PacketType;
	unsigned long AID;
	unsigned long GID;
	int AuthCode;
	unsigned long clientTime;
	unsigned char Sex;
};

struct PACKET_ZH_MOVE_PVPWORLD_ENTER
{
	short PacketType;
	unsigned long AID;
	unsigned long GID;
	int AuthCode;
	int curPlayChar;
	unsigned char reserved;  // +0x12: the base zeroes it and sends 0x13 bytes; never set here
};

#pragma pack(pop)

#pragma pack(push, 1)
struct PACKET_CZ_REQUEST_TIME
{
	short PacketType;
	unsigned long clientTime;
};

struct PACKET_ZC_NOTIFY_TIME
{
	short PacketType;
	unsigned long time;
};
#pragma pack(pop)

struct PACKET_ZC_NOTIFY_MAPPROPERTY2
{
	short PacketType;
	short type;
};

struct PACKET_ZC_NOTIFY_MAPPROPERTY
{
	short PacketType;
	short type;
};

#pragma pack(push, 1)
struct PACKET_CZ_CONTACTNPC
{
	short PacketType;
	unsigned long NAID;
	unsigned char type;
};

struct PACKET_ZC_FAIL_CONTACTNPC
{
	short PacketType;
};

struct PACKET_CZ_REQNAME
{
	short PacketType;
	unsigned long AID;
};

struct PACKET_ZC_ACK_REQNAME
{
	short PacketType;
	unsigned long AID;
	char CName[24];
};

struct PACKET_ZC_ACK_REQNAMEALL
{
	short PacketType;
	unsigned long AID;
	char CName[24];
	char PName[24];
	char GName[24];
	char RName[24];
};
#pragma pack(pop)

#pragma pack(push, 1)
struct PACKET_CZ_WHISPER
{
	short PacketType;
	short PacketLength;
	char receiver[24];
};

struct PACKET_ZI_WHISPER
{
	short PacketType;
	short PacketLength;
	unsigned long senderAID;
	char sender[24];
	char receiver[24];
	char senderAccount[24];
};

#pragma pack(pop)
#pragma pack(push, 1)
struct PACKET_CZ_CREATE_CHATROOM
{
	short PacketType;
	short PacketLength;
	short size;
	unsigned char type;
	char passwd[8];
};

struct PACKET_ZC_ACK_CREATE_CHATROOM
{
	short PacketType;
	unsigned char result;
};
#pragma pack(pop)
struct PACKET_CZ_UPGRADE_SKILLLEVEL
{
	short PacketType;
	unsigned short SKID;
};

#pragma pack(push, 1)
struct PACKET_ZC_SKILLINFO_UPDATE
{
	short PacketType;
	unsigned short SKID;
	short level;
	short spcost;
	short attackRange;
	bool upgradable;
};
#pragma pack(pop)
#pragma pack(push, 1)

struct PACKET_ZC_USESKILL_ACK
{
	short PacketType;
	unsigned long AID;
	unsigned long targetID;
	short xPos;
	short yPos;
	unsigned short SKID;
	unsigned long property;
	unsigned long delayTime;
};
#pragma pack(pop)
// ASB7: the Doram's basic skill stands in for the novice's
struct PACKET_CZ_USE_SKILL_TOGROUND
{
	short PacketType;
	short selectedLevel;
	unsigned short SKID;
	short xPos;
	short yPos;
};
#pragma pack(push, 1)
struct PACKET_CZ_ITEM_CREATE
{
	short PacketType;
	char itemName[24];
};
struct PACKET_CZ_ITEM_CREATE_EX
{
	/* 0000 */ short PacketType;
	/* 0002 */ char itemName[100];
};
#pragma pack(pop)
// NOTE: this block defines PACKET_ZC_ACK_GIVE_MANNER_POINT {short; int}. Delete the copy src already has (before OnGiveMannerPointByName).
#pragma pack(push, 1)
struct PACKET_ZC_ACK_GUILD_MENUINTERFACE
{
	short PacketType;
	int guildMemuFlag;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct PACKET_CZ_REQ_GUILD_MENU
{
	short PacketType;
	int Type;
};
struct PACKET_ZC_GUILD_INFO2
{
	short PacketType;
	int GDID;
	int level;
	int userNum;
	int maxUserNum;
	int userAverageLevel;
	int exp;
	int maxExp;
	int point;
	int honor;
	int virtue;
	int emblemVersion;
	char guildname[24];
	char manageLand[16];
	int zeny;
	int masterGID;
};
struct PACKET_GUILD_LIST_HEADER
{
	short PacketType;
	short PacketLength;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct PACKET_CZ_REQ_GUILD_EMBLEM_IMG
{
	short PacketType;
	unsigned long GDID;
};
struct PACKET_ZC_GUILD_EMBLEM_IMG
{
	short PacketType;
	short PacketLength;
	unsigned long GDID;
	int emblemVersion;
};
struct PACKET_ZI_GUILD_HEADER
{
	short PacketType;
	short PacketLength;
	unsigned long GDID;
	unsigned long AID;
};
struct PACKET_ZI_GUILD_HEADER_GID
{
	short PacketType;
	short PacketLength;
	unsigned long GDID;
	unsigned long AID;
	unsigned long GID;
};
struct PACKET_CZ_REQ_LEAVE_GUILD
{
	short PacketType;
	unsigned long GDID;
	unsigned long AID;
	unsigned long GID;
	char reasonDesc[40];
};
struct PACKET_ZI_REQ_LEAVE_GUILD
{
	short PacketType;
	unsigned long GDID;
	unsigned long AID;
	unsigned long GID;
	char reasonDesc[40];
};
struct PACKET_CZ_REQ_BAN_GUILD
{
	short PacketType;
	unsigned long GDID;
	unsigned long AID;
	unsigned long GID;
	char reasonDesc[40];
};
struct PACKET_ZI_REQ_BAN_GUILD
{
	short PacketType;
	unsigned long GDID;
	unsigned long AID;
	unsigned long GID;
	unsigned long MyGID;
	char AccountName[24];
	char reasonDesc[40];
};
struct PACKET_CZ_REQ_DISORGANIZE_GUILD
{
	short PacketType;
	char key[40];
};
struct PACKET_ZI_REQ_DISORGANIZE_GUILD
{
	short PacketType;
	unsigned long GDID;
	unsigned long AID;
	unsigned long GID;
	char key[40];
};
struct GUILD_REG_POSITION_INFO
{
	int positionID;
	int right;
	int ranking;
	int payRate;
	char posName[24];
};
struct PACKET_CZ_REQ_MAKE_GUILD
{
	short PacketType;
	unsigned long GID;
	char GName[24];
};
struct PACKET_ZC_RESULT_MAKE_GUILD
{
	short PacketType;
	unsigned char result;
};
struct PACKET_ZI_REQ_MAKE_GUILD
{
	short PacketType;
	unsigned long GID;
	unsigned long AID;
	char GName[24];
};
#pragma pack(pop)

#pragma pack(push, 1)
struct PACKET_CZ_REQ_JOIN_GUILD
{
	short PacketType;
	unsigned long AID;
	unsigned long MyAID;
	unsigned long MyGID;
};
struct PACKET_ZI_REQ_JOIN_GUILD
{
	short PacketType;
	unsigned long AID;
	unsigned long MyGID;
	unsigned long MyAID;
	unsigned long GID;
};
struct PACKET_CZ_JOIN_GUILD
{
	short PacketType;
	unsigned long GDID;
	int answer;
};
struct PACKET_ZI_JOIN_GUILD
{
	short PacketType;
	unsigned long GDID;
	unsigned long AID;
	unsigned long GID;
	int answer;
};
struct PACKET_CZ_REQ_GIVE_MANNER_POINT
{
	short PacketType;
	unsigned long otherAID;
	char type;
	short point;
};
struct PACKET_ZC_ACK_GIVE_MANNER_POINT
{
	short PacketType;
	int result;
};
struct PACKET_CZ_GUILD_NOTICE
{
	short PacketType;
	unsigned long GDID;
	char subject[60];
	char notice[120];
};
struct PACKET_ZI_GUILD_NOTICE
{
	short PacketType;
	unsigned long GDID;
	char subject[60];
	char notice[120];
};
struct PACKET_ZI_GUILD_CHAT
{
	short PacketType;
	short PacketLength;
	unsigned long GDID;
};
struct PACKET_CZ_REQ_ALLY_GUILD
{
	short PacketType;
	unsigned long AID;
	unsigned long MyAID;
	unsigned long MyGID;
};
struct PACKET_ZC_REQ_ALLY_GUILD
{
	short PacketType;
	unsigned long otherAID;
	char guildName[24];
};
struct PACKET_CZ_ALLY_GUILD
{
	short PacketType;
	unsigned long otherAID;
	int answer;
};
struct PACKET_ZI_ALLY_GUILD
{
	short PacketType;
	unsigned long myGDID;
	unsigned long otherGDID;
	unsigned long myAID;
	unsigned long myGID;
	unsigned long otherAID;
	unsigned long otherGID;
	int answer;
};
#pragma pack(pop)


inline int GetCharacterGID(CCharacter *ch)
{
	int gid = 0;
	ch->GetParameterValue(VAR_CHARACTERID, gid);
	return gid;
}
#pragma pack(push, 1)
struct PACKET_CZ_REQ_HOSTILE_GUILD
{
	short PacketType;
	unsigned long AID;
};
struct PACKET_ZI_REQ_HOSTILE_GUILD
{
	short PacketType;
	unsigned long GDID;
	unsigned long OtherGDID;
	unsigned long AID;
};
#pragma pack(pop)
#pragma pack(push, 1)
struct PACKET_CZ_REQ_DELETE_RELATED_GUILD
{
	short PacketType;
	unsigned long OpponentGDID;
	int Relation;
};
struct PACKET_ZI_REQ_DELETE_RELATED_GUILD
{
	short PacketType;
	unsigned long GDID;
	unsigned long OpponentGDID;
	int Relation;
};
#pragma pack(pop)
#pragma pack(push, 1)
struct PACKET_CZ_REQ_GUILD_MEMBER_INFO
{
	short PacketType;
	unsigned long GID;
};
struct PACKET_ZC_ACK_GUILD_MEMBER_INFO
{
	short PacketType;
	GUILD_MEMBER_INFO Info;
};

#pragma pack(pop)

#pragma pack(push, 1)
struct PACKET_CZ_GM_TARGET
{
	short PacketType;
	char name[24];
};

struct PACKET_ZI_GM_MOVE
{
	short PacketType;
	int type;
	unsigned long AID;
	int xPos;
	int yPos;
	char name[24];
};
#pragma pack(pop)

struct GM_WARP_MSG
{
	int type;
	short xPos;
	short yPos;
	char mapName[16];
};
#pragma pack(push, 1)
struct PACKET_CZ_REQ_GIVE_MANNER_BYNAME
{
	short PacketType;
	char CharName[24];
};

struct PACKET_ZC_MAKER_RANK
{
	short PacketType;
	char CharName[10][24];
	int point[10];
};
#pragma pack(pop)


#pragma pack(push, 1)
struct PACKET_CZ_INVENTORY_TAB
{
	short PacketType;
	unsigned short index;
	unsigned char tab;
};
struct PACKET_CZ_REQ_RANKING
{
	short PacketType;
	short rankingType;
};
#pragma pack(pop)

// ---- MakeLower (free function of the unit)
// OFFSET: 0x00511E7E
// FUNCTION: fn_05889
void MakeLower(char* in_pStr)
{
	int len = (int)strlen(in_pStr);
	for (int i = 0; i < len; i++)
		if (in_pStr[i] > 0 && isupper(in_pStr[i]))  // base: chars <= 0 (high bytes) are skipped
			in_pStr[i] = (char)(in_pStr[i] + 0x20);
}

// ---- ctor (written)
CPCPacketHandler::CPCPacketHandler()
{
}

CPCPacketHandler::~CPCPacketHandler()
{
}

void CPCPacketHandler::OnRecvOverflow(int)
{
}

void CPCPacketHandler::OnRecv(int)
{
}

// ---- Init (written)
// OFFSET: 0x00511B85
// FUNCTION: fn_05882
void CPCPacketHandler::Init()
{
	m_pc = 0;
	m_RequestNpcTime = 0;
	m_bLockCashPoint = 0;
}

// ---- AddSendBytes (written)
void CPCPacketHandler::AddSendBytes(int in_Bytes)
{
	m_pc->m_characterInfo.sendBytes += in_Bytes;
}

// ---- OnClose (written)
// OFFSET: 0x005190EB
// FUNCTION: fn_06030
void CPCPacketHandler::OnClose()
{
	if (m_pc->IsDisconnectable() != 0 || m_pc->m_pcClientUpdater.m_disconnectType == 1)
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 360, 0xffff, timeGetTime() - 4000);
	else
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 362, 0xffff, timeGetTime());
}

// OFFSET: 0x0051B66E
// FUNCTION: fn_06080
int CPCPacketHandler::OnProcess()
{
	return OnReadPacket();
}

// OFFSET: 0x0051B8B7
// FUNCTION: fn_06083
int CPCPacketHandler::OnReadPacket()
{
	const int size = m_recvQueue->GetSize();
	if (size < 2)
		return -1;
	unsigned short header = 0;
	m_recvQueue->PeekData(2, (char*)&header);
	header ^= m_pc->m_packetHeaderKey.Get();
	const std::pair<CPacketLengthExMgr::enumFixedPacketRet, int> ret = g_packetLenMapEx.IsFixedPacket(header);
	unsigned short packetSize;
	if (ret.first == CPacketLengthExMgr::FIXED)
	{
		packetSize = (unsigned short)ret.second;
	}
	else if (ret.first == CPacketLengthExMgr::VARIABLE)
	{
		if (m_recvQueue->GetSize() < 4)
			return -1;
		unsigned long word = 0;
		m_recvQueue->PeekData(4, (char*)&word);
		packetSize = HIWORD(word);
		if (packetSize < ret.second)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 1348,
				"variable packet size minimum guarantee. header(%d) packetSize(%d) min(%d) AID(%d),GID(%d)",
				header, packetSize, ret.second, m_pc->GetAccountID(), m_pc->GetCharacterID());
			m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 1354, 4, timeGetTime());
			return 0;
		}
	}
	else
	{
		if (m_pc->GetErrorCount() < 4)
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x558, "unknown packet receive header(%d) AID(%d) GID(%d)",
				header, m_pc->GetAccountID(), m_pc->GetCharacterID());
		return 0;
	}
	if (packetSize < 3000)
	{
		if (size >= packetSize)
		{
			if (header == 0x112 && m_pc->GetEffective(EFST_NOACTION_WAIT, 0) != 0)
				return -1;
			m_pc->m_characterInfo.recvBytes += packetSize;
			const int result = DispatchPacket(header, packetSize);
			if (result != -1)
				return result;
			m_pc->m_packetHeaderKey.Next();
		}
	}
	else
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 1376, "Packet Size %d OnProcess", packetSize);
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 1377, 4, timeGetTime());
		return 0;
	}
	return -1;
}

// ---- OnCZ_PARTY_JOIN_REQ
#pragma pack(push, 1)

// OFFSET: 0x00523CE4
// FUNCTION: fn_06187
void Sned_PACKET_ZC_PARTY_JOIN_REQ_ACK(CPC* const in_pPC, const char* in_pName, PACKET_ZC_PARTY_JOIN_REQ_ACK::enumAnswer in_Answer)
{
	PACKET_ZC_PARTY_JOIN_REQ_ACK packet = {0};
	packet.PacketType = HEADER_ZC_PARTY_JOIN_REQ_ACK;
	memcpy_s(packet.characterName, 24, in_pName, 24);
	packet.answer = in_Answer;
	in_pPC->Send(0x1e, (char *)&packet);
}


// OFFSET: 0x0051434C
// FUNCTION: fn_05951
void CPCPacketHandler::OnCZ_PARTY_JOIN_REQ(const PACKET_CZ_PARTY_JOIN_REQ& in_packet)
{
	if (m_pc->m_characterInfo.GroupID == 0)
		return;
	if (m_pc->m_characterInfo.isGroupMaster == 0)
		return;
	char name[24] = {0};
	memcpy_s(name, 24, in_packet.characterName, 24);
	name[23] = 0;
	if (m_pc->IsItPossible(0x16) == 1)
	{
		Sned_PACKET_ZC_PARTY_JOIN_REQ_ACK(m_pc, name, PACKET_ZC_PARTY_JOIN_REQ_ACK::ANSWER_REQUESTING);
		return;
	}
	CPC *target = g_characterMgr.FindCharacter(name);
	if (target != 0)
	{
		if ((target->m_characterInfo.Party & 1) != 0)
		{
			Sned_PACKET_ZC_PARTY_JOIN_REQ_ACK(m_pc, name, PACKET_ZC_PARTY_JOIN_REQ_ACK::ANSWER_JOIN_REFUSED);
			return;
		}
		if (target->m_characterInfo.GroupID != 0)
		{
			Sned_PACKET_ZC_PARTY_JOIN_REQ_ACK(m_pc, name, PACKET_ZC_PARTY_JOIN_REQ_ACK::ANSWER_ALREADY_JOINED);
			return;
		}
		if (target->IsItPossible(0x12) == 1 || target->IsItPossible(0x16) == 1)
		{
			Sned_PACKET_ZC_PARTY_JOIN_REQ_ACK(m_pc, name, PACKET_ZC_PARTY_JOIN_REQ_ACK::ANSWER_BUSY);
			return;
		}
	}
	struct
	{
		short PacketType;
		unsigned long AID;
		unsigned long GroupID;
		char name[24];
	} request = {0};
	request.PacketType = HEADER_ZI_PARTY_JOIN_REQ;
	request.AID = m_pc->GetAccountID();
	request.GroupID = m_pc->m_characterInfo.GroupID;
	memcpy_s(request.name, 24, name, 24);
	g_characterMgr.SendToIServer(sizeof(request), (char *)&request);
}
#pragma pack(pop)

// ---- OnCZ_MEMORIALDUNGEON_COMMAND
#pragma pack(push, 1)
// OFFSET: 0x005140D7
// FUNCTION: fn_05945
void CPCPacketHandler::OnCZ_MEMORIALDUNGEON_COMMAND(const PACKET_CZ_MEMORIALDUNGEON_COMMAND& in_packet)
{
	if (in_packet.Command == 3)  // the client's button: the party's leader ends the dungeon
	{
		if (m_pc->m_characterInfo.isGroupMaster == 0)
			return;
		struct
		{
			short PacketType;
			unsigned long GID;
			unsigned long AID;
			char partyName[24];
			int command;
		} destroy = { 0 };
		destroy.PacketType = HEADER_ZI_MEMORIALDUNGEON_COMMAND;
		destroy.AID = m_pc->GetAccountID();
		destroy.GID = m_pc->GetCharacterID();
		destroy.command = 2;
		strncpy_s(destroy.partyName, sizeof(destroy.partyName), m_pc->m_characterInfo.partyID, _TRUNCATE);

		C2InterServerClient::GetObj()->Send(sizeof(destroy), (const char *)&destroy);
		return;
	}
	if (in_packet.Command == PACKET_CZ_MEMORIALDUNGEON_COMMAND::COMMAND_MEMORIALDUNGEON_DESTROY_FORCE
	 || in_packet.Command == PACKET_CZ_MEMORIALDUNGEON_COMMAND::COMMAND_SUBSCRIPTION_CANCEL
	 || in_packet.Command == PACKET_CZ_MEMORIALDUNGEON_COMMAND::COMMAND_MEMORIALDUNGEON_DESTROY)
		return;
	struct
	{
		short PacketType;
		unsigned long GID;
		unsigned long AID;
		char reserved[24];
		int command;
	} request = {0};
	request.PacketType = HEADER_ZI_MEMORIALDUNGEON_COMMAND;
	request.AID = m_pc->GetAccountID();
	request.GID = m_pc->GetCharacterID();
	request.command = in_packet.Command;
	C2InterServerClient::GetObj()->Send(38, (const char *)&request);
}
#pragma pack(pop)

// ---- OnCZ_EQUIPWIN_MICROSCOPE
#pragma pack(push, 1)
struct PACKET_ZC_EQUIPWIN_MICROSCOPE
{
	short PacketType;
	short Length;
	char characterName[0x18];
	short job;
	short head;
	short accessory;
	short accessory2;
	short accessory3;
	short robe;
	short headpalette;
	short bodypalette;
	short bodyStyle;
	unsigned char sex;
};
#pragma pack(pop)

// OFFSET: 0x0050A9FF
// FUNCTION: fn_05778
template<>
CVarLenPacketPtr<PACKET_ZC_EQUIPWIN_MICROSCOPE, 38500>::CVarLenPacketPtr()
	: m_Vector(sizeof(PACKET_ZC_EQUIPWIN_MICROSCOPE))
{
	m_Vector.reserve(sizeof(PACKET_ZC_EQUIPWIN_MICROSCOPE) + 38500);
}

// OFFSET: 0x005137F8
// FUNCTION: fn_05928
void CPCPacketHandler::OnCZ_EQUIPWIN_MICROSCOPE(const PACKET_CZ_EQUIPWIN_MICROSCOPE& in_packet)
{
	CPC *target = (CPC *)CCharacterMgr::m_cpSelf->FindCharacter(in_packet.AID, 0);
	if (target == 0)
		return;
	if (target->m_characterInfo.bOpenEquipmentWin == false)
	{
		struct { short PacketType; short msg; } deny;
		deny.PacketType = HEADER_ZC_MSG;
		deny.msg = 0x54d;
		m_pc->Send(4, (char *)&deny);
		return;
	}
	if (m_pc->m_mapRes != target->m_mapRes)
		return;
	CVarLenPacketPtr<PACKET_ZC_EQUIPWIN_MICROSCOPE, 38500> packet;
	packet->PacketType = 0xb03;
	memcpy_s(packet->characterName, 0x18, target->m_characterInfo.characterName, 0x18);
	packet->job = target->m_characterInfo.job;
	packet->head = target->m_characterInfo.head;
	packet->accessory = target->m_characterInfo.accessory;
	packet->accessory2 = target->m_characterInfo.accessory2;
	packet->accessory3 = target->m_characterInfo.accessory3;
	packet->robe = target->m_characterInfo.robe;
	packet->headpalette = target->m_characterInfo.headpalette;
	packet->bodypalette = target->m_characterInfo.bodypalette;
	packet->bodyStyle = target->m_characterInfo.bodyStyle;
	packet->sex = target->m_characterInfo.sex;
	target->m_pcitemInventoryMgr.m_equipedItem.GetAllEquipedItemInfoWithBinaryFormat3(packet.GetVector());
	packet->Length = (short)packet.size();
	m_pc->Send(packet->Length, packet);
}

// ---- OnCZ_ITEMLISTWIN_RES
// OFFSET: 0x00513E04
// FUNCTION: fn_05937
void CPCPacketHandler::OnCZ_ITEMLISTWIN_RES(const unsigned char* in_pPacket, int in_Length)
{
	const int listLength = in_Length - 12;
	if (in_Length < 12 || listLength % 4 != 0)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 2915,
			"%s AID(%d) GID(%d)", "CPCPacketHandler::OnCZ_ITEMLISTWIN_RES",
			m_pc->GetAccountID(), m_pc->GetCharacterID());
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 2916, 4, timeGetTime());
		return;
	}
	const int count = listLength / 4;
	struct ITEM { short ITID; short count; };
	const ITEM* const list = (const ITEM*)(in_pPacket + 12);
	std::vector<std::pair<int, int> > items;
	for (int i = 0; i < count; i++)
		items.push_back(std::pair<int, int>(list[i].ITID, list[i].count));
	switch (*(int *)(in_pPacket + 4))
	{
	case 0:
		m_pc->GN_CHANGEMATERIAL_operation(*(int *)(in_pPacket + 8) == 0, items);
		break;
	case 1:
		m_pc->SO_EL_ANALYSIS_DISASSEMBLY(*(int *)(in_pPacket + 8) == 0, items);
		break;
	case 2:
		m_pc->SO_EL_ANALYSIS_COMBINATION(*(int *)(in_pPacket + 8) == 0, items);
		break;
	}
}

// ---- OnCZ_GM_FULLSTRIP
// OFFSET: 0x00513956
// FUNCTION: fn_05929
void CPCPacketHandler::OnCZ_GM_FULLSTRIP(const PACKET_CZ_GM_FULLSTRIP& in_packet)
{
	if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), 0xb) == 0)
		return;
	CPC *target = (CPC *)g_characterMgr.FindCharacter(in_packet.TargetAID, 0);
	if (target == 0)
		return;
	target->m_pcitemInventoryMgr.TakeOffEquip(LOCATION_RARM);
	target->m_pcitemInventoryMgr.TakeOffEquip(LOCATION_BODY);
	target->m_pcitemInventoryMgr.TakeOffEquip(LOCATION_LARM);
	target->m_pcitemInventoryMgr.TakeOffEquip(LOCATION_HEAD_TMB);
	target->m_pcitemInventoryMgr.TakeOffEquip(LOCATION_ACCESSORY1);
	target->m_pcitemInventoryMgr.TakeOffEquip(LOCATION_ACCESSORY2);
	target->CheckWeaponState();
	target->SetEffective(EFST_NOEQUIPWEAPON, 60000, 1, 0, 0, 0);
	target->SetEffective(EFST_NOEQUIPARMOR, 60000, 1, 0, 0, 0);
	target->SetEffective(EFST_NOEQUIPSHIELD, 60000, 1, 0, 0, 0);
	target->SetEffective(EFST_NOEQUIPHELM, 60000, 1, 0, 0, 0);
	target->SetEffective(EFST_NOEQUIPACCESSARY, 60000, 1, 0, 0, 0);
}

// ---- OnCZ_SKILL_SELECT_RESPONSE
// OFFSET: 0x005180EE
// FUNCTION: fn_06010
inline void CPCPacketHandler::OnCZ_SKILL_SELECT_RESPONSE(const PACKET_CZ_SKILL_SELECT_RESPONSE& in_packet)
{
	if (in_packet.why != PACKET_CZ_SKILL_SELECT_RESPONSE::WHY_SC_AUTOSHADOWSPELL)
		return;
	m_pc->OnEnableItemMove(0);
	m_pc->ResetEffective(EFST_STOP, 0);
	static const SK_SC_AUTOSHADOWSPELL *cpSC_AUTOSHADOWSPELLTypeInfo = (const SK_SC_AUTOSHADOWSPELL *)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SC_AUTOSHADOWSPELL);
	PC_SKILL_INFO *skillInfo = m_pc->m_pcSkill.GetSkill(SKID_SC_AUTOSHADOWSPELL, 0);
	if (skillInfo == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0xbc0, 4, timeGetTime());
		return;
	}
	int requestTime = m_pc->GetInstantVar((CInstantVar::enumVAR)2);
	int level = m_pc->GetInstantVar((CInstantVar::enumVAR)3);
	if (skillInfo->level < level)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0xbc7, 4, timeGetTime());
		return;
	}
	if (requestTime != 0 && (unsigned long)(requestTime + 10000) >= timeGetTime())
	{
#define AEGIS_SELECTED_SKID in_packet.SKID
		if (!cpSC_AUTOSHADOWSPELLTypeInfo->IsAllowSkill(m_pc, AEGIS_SELECTED_SKID))
		{
			m_pc->SkillUseAck(SKID_SC_AUTOSHADOWSPELL, 0, false, USESKILL_FAIL);
			return;
		}
		PC_SKILL_INFO *targetInfo = m_pc->m_pcSkill.GetSkill(AEGIS_SELECTED_SKID, 0);
#undef AEGIS_SELECTED_SKID
		if (targetInfo == 0)
			return;
		if (m_pc->GetEffective(EFST_AUTOSHADOWSPELL, 0) != 0)
			m_pc->ResetEffective(EFST_AUTOSHADOWSPELL, 0);
		m_pc->SetEffective(EFST_AUTOSHADOWSPELL, cpSC_AUTOSHADOWSPELLTypeInfo->GetLifeTM(level), in_packet.SKID,
			cpSC_AUTOSHADOWSPELLTypeInfo->GetAutoSpellLevel(level, targetInfo->imitationLevel),
			cpSC_AUTOSHADOWSPELLTypeInfo->GetAutoSpellMiliPercent(level), 0);
		return;
	}
	m_pc->SkillUseAck(SKID_SC_AUTOSHADOWSPELL, 0, false, USESKILL_FAIL);
}


// ---- OnCZ_CONFIG (written)
// 0x51335a
// OFFSET: 0x0051335A
// FUNCTION: fn_05924
void CPCPacketHandler::OnCZ_CONFIG(const PACKET_CZ_CONFIG& in_packet)
{
	switch (in_packet.Config)
	{
	case PACKET_CZ_CONFIG::CONFIG_OPEN_EQUIPMENT_WINDOW:
		{
			m_pc->m_characterInfo.bOpenEquipmentWin = in_packet.Value != 0;
			PACKET_ZC_CONFIG packet = { 0 };
			packet.PacketType = 0x2d9;
			packet.Config = PACKET_CZ_CONFIG::CONFIG_OPEN_EQUIPMENT_WINDOW;
			packet.Value = m_pc->m_characterInfo.bOpenEquipmentWin;
			m_pc->Send(sizeof(packet), (char*)&packet);
		}
		break;
	case 1:
		{
			m_pc->m_characterInfo.bCallConfig = in_packet.Value != 0;
			PACKET_ZC_CONFIG packet = { 0 };
			packet.PacketType = 0x2d9;
			packet.Config = 1;
			packet.Value = m_pc->m_characterInfo.bCallConfig;
			m_pc->Send(sizeof(packet), (char*)&packet);
		}
		break;
	case 2:
		m_pc->SetPetAutoFeeding(in_packet.Value != 0);
		break;
	case 3:
		m_pc->SetHomunAutoFeeding(in_packet.Value != 0);
		break;
	}
}

// ASB6 0x4ce1e5 (name ours)
// OFFSET: 0x0051A72C
// FUNCTION: fn_06061
void CPCPacketHandler::OnCZ_MOVE_ITEM_FROM_GUILDSTORE_TO_CART(const PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_STORE& in_packet)
{
	if (m_pc->IsItPossible(40) == 0)  // MAPPROPERTY_USECART
		return;
	if (m_pc->IsEnableCart() == 0)
		return;
	if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), 0x10) == 1)
		return;
	if (!m_pc->m_isGuildStoreOpen || m_pc->m_isGuildStoreUsable)
		m_pc->MoveItem(9, in_packet.index, in_packet.count);
}

// OFFSET: 0x0050CD60
// FUNCTION: fn_05872
#pragma pack(push, 1)
int CPCPacketHandler::DispatchPacket(short header, int len)
{
	if (((m_pc->m_isMapLoading != 0
		&& ((header != 0x7d && header != 0x21d && header != 0x1c0
				&& header != 0x90 && header != 0x9b && header != 0x361 && header != 0xaba
				&& header != 0x2c0 && header != 0x2be && header != 0x2af)
			|| header == 0x7e))
		|| (m_pc->m_isMapLoading != 0 && header == 0x360))
		&& header != 0x234)
	{
		m_pc->m_invalidPacket++;
		if (m_pc->m_invalidPacket > 10)
		{
			m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0xda4, 4, timeGetTime());
			CDisconnectLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0xda5,
				"AID(%d) invalid packet recv when not ready map header:%d", m_pc->GetAccountID(), header);
		}
	}
	if (m_pc->m_isValid == 0
		&& header != 0x72 && header != 0x436 && header != 0x7e && header != 0x360 && header != 0x85 && header != 0x35f
		&& header != 0x94 && header != 0x368 && header != 0x151 && header != 0x8c && header != 0x7d && header != 0xb2
		&& header != 0x1c6 && header != 0x2c0 && header != 0x2be && header != 0x2af && header != 0x2e5 && header != 0xaee)
		return 0;
	if (m_pc->m_isValid != 0 && (header == 0x72 || header == 0x436))
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 3526, "Dispatch Packet Fail Second");
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 3527, 4, timeGetTime());
		return 0;
	}
	if ((m_pc->m_pcClientUpdater.m_disconnectType == 1 || m_pc->m_pcClientUpdater.m_disconnectType == 2)
		&& header != 0x7e && header != 0x360 && header != 0x85 && header != 0x35f && header != 0x94 && header != 0x368
		&& header != 0x151 && header != 0x9b && header != 0x361 && header != 0x2e5)
	{
		if (header == 0x140)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 3545,
				"Dispatch Packet Fail : Name :%s, disconnectType  %d", m_pc->m_characterInfo.characterName, m_pc->m_pcClientUpdater.m_disconnectType);
		}
		else
		{
			return m_pc->GetEffective(EFST_NOACTION_WAIT, 0) != 0 ? -1 : 0;
		}
	}
	m_pc->m_characterTimeInfo.lastPacketArrivedTime = timeGetTime();
	if (m_pc->GetErrorCount() >= 4)
		return 0;
	CDumpAnalysisHelper::GetObj()->SetClientPacket(m_pc->GetAccountID(), m_pc->GetCharacterID(), header);
	switch (header)
	{
	case HEADER_CZ_CONFIG:
		{
			PACKET_CZ_CONFIG packet = { 0 };
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			OnCZ_CONFIG(packet);
		}
		break;
	case HEADER_CZ_EQUIPWIN_MICROSCOPE:
		{
			PACKET_CZ_EQUIPWIN_MICROSCOPE packet = { 0 };
			m_recvQueue->GetData(6, (char*)&packet);
			OnCZ_EQUIPWIN_MICROSCOPE(packet);
		}
		break;
	case HEADER_CZ_MEMORIALDUNGEON_COMMAND:
		{
			PACKET_CZ_MEMORIALDUNGEON_COMMAND packet = { 0 };
			m_recvQueue->GetData(6, (char*)&packet);
			OnCZ_MEMORIALDUNGEON_COMMAND(packet);
		}
		break;
	case HEADER_CZ_PARTY_JOIN_REQ_ACK:
		{
			struct { short PacketType; unsigned long requesterAID; unsigned char accept; } packet = { 0 };
			m_recvQueue->GetData(7, (char*)&packet);
			OnCZ_PARTY_JOIN_REQ_ACK((const char*)&packet);
		}
		break;
	case HEADER_CZ_PARTY_CONFIG:
		{
			struct { short PacketType; unsigned char flag; } packet = { 0 };
			m_recvQueue->GetData(3, (char*)&packet);
			OnCZ_PARTY_CONFIG((const char*)&packet);
		}
		break;
	case HEADER_CZ_PARTY_JOIN_REQ:
		{
			PACKET_CZ_PARTY_JOIN_REQ packet = { 0 };
			m_recvQueue->GetData(26, (char*)&packet);
			OnCZ_PARTY_JOIN_REQ(packet);
		}
		break;
	case HEADER_CZ_MER_COMMAND:
		{
			PACKET_CZ_MER_COMMAND packet = { 0 };
			m_recvQueue->GetData(3, (char*)&packet);
			OnMercenary_Command(&packet);
		}
		break;
	case 0x9fb:
		{
			char* buf = (char*)_malloca(len);
			m_recvQueue->GetData(len, buf);
			OnCZ_PET_EVOLUTION(buf, len);
			_freea(buf);
		}
		break;
	case HEADER_CZ_REQUEST_CHAT:
		{
			char* buf = (char*)_malloca(len);
			m_recvQueue->GetData(len, buf);
			OnChat((PACKET_CZ_REQUEST_CHAT*)buf);
			_freea(buf);
		}
		break;
	case HEADER_CZ_ENTER2:
		{
			struct { short PacketType; unsigned long AID; unsigned long GID; unsigned long AuthCode; unsigned long clientTime; unsigned char Sex; } packet = { 0 };
			m_recvQueue->GetData(19, (char*)&packet);
			OnEnter(packet.AID, packet.GID, packet.AuthCode, packet.clientTime, packet.Sex);
		}
		break;
	case HEADER_CZ_ENTER:
		{
			struct { short PacketType; unsigned long AID; unsigned long GID; unsigned long AuthCode; unsigned long clientTime; unsigned char Sex; } packet;
			m_recvQueue->GetData(19, (char*)&packet);
			OnEnter(packet.AID, packet.GID, packet.AuthCode, packet.clientTime, packet.Sex);
		}
		break;
	case HEADER_CZ_CONTACTNPC:
		{
			PACKET_CZ_CONTACTNPC packet;
			m_recvQueue->GetData(7, (char*)&packet);
			OnCZ_CONTACTNPC(packet);
		}
		break;
	case HEADER_CZ_WHISPER:
		{
			char* const buf = (char*)_malloca(len);
			if (buf == NULL)
				break;
			m_recvQueue->GetData(len, buf);
			OnWhisper(buf);
			_freea(buf);
		}
		break;
	case HEADER_CZ_REQUEST_TIME2:
		{
			struct { short PacketType; unsigned long clientTime; } packet;
			m_recvQueue->GetData(6, (char*)&packet);
			OnRequestTime(packet.clientTime);
		}
		break;
	case HEADER_CZ_REQUEST_TIME:
		{
			struct { short PacketType; unsigned long clientTime; } packet;
			m_recvQueue->GetData(6, (char*)&packet);
			m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 4030, 4, timeGetTime());
			OnRequestTime(packet.clientTime);
		}
		break;
	case HEADER_CZ_NOTIFY_ACTORINIT:
		OnActorInit();
		break;
	case HEADER_CZ_REQNAME2:
		{
			struct { short PacketType; unsigned long AID; } packet;
			m_recvQueue->GetData(6, (char*)&packet);
			OnReqName(packet.AID);
		}
		break;
	case HEADER_CZ_REQNAME:
		{
			struct { short PacketType; unsigned long AID; } packet;
			m_recvQueue->GetData(6, (char*)&packet);
			m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 4054, 4, timeGetTime());
			OnReqName(packet.AID);
		}
		break;
	case HEADER_CZ_BROADCAST:
		OnBroadCast(len);
		break;
	case HEADER_CZ_LOCALBROADCAST:
		OnLocalBroadCast(len);
		break;
	case HEADER_CZ_CHANGE_DIRECTION2:
		{
			struct { short PacketType; short headDir; unsigned char dir; } packet;
			m_recvQueue->GetData(5, (char*)&packet);
			OnChangeDir(packet.headDir, packet.dir);
		}
		break;
	case HEADER_CZ_CHANGE_DIRECTION:
		{
			struct { short PacketType; short headDir; unsigned char dir; } packet;
			m_recvQueue->GetData(5, (char*)&packet);
			m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 4079, 4, timeGetTime());
			OnChangeDir(packet.headDir, packet.dir);
		}
		break;
	case HEADER_CZ_DISCONNECT_CHARACTER:
		OnDisconnectCharacter();
		break;
	case HEADER_CZ_DISCONNECT_ALL_CHARACTER:
		OnDisconnectAllCharacter();
		break;
	case HEADER_CZ_REQUEST_ACT:
		OnReqAct1(len, 0);
		break;
	case HEADER_CZ_ITEM_THROW2:
		{
			struct { short PacketType; unsigned short Index; short count; } packet;
			m_recvQueue->GetData(6, (char*)&packet);
			OnThrowItem(packet.Index, packet.count);
		}
		break;
	case HEADER_CZ_ITEM_THROW:
		{
			struct { short PacketType; unsigned short Index; short count; } packet;
			m_recvQueue->GetData(6, (char*)&packet);
			m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 4139, 4, timeGetTime());
			OnThrowItem(packet.Index, packet.count);
		}
		break;
	case HEADER_CZ_USE_ITEM:
		OnUseItem(len);
		break;
	case HEADER_CZ_REQ_TAKEOFF_EQUIP:
		OnTakeOffEquip();
		break;
	case HEADER_CZ_REQ_ITEM_EXPLANATION_BYNAME:
		OnItemExplanationByName();
		break;
	case HEADER_CZ_CHOOSE_MENU:
		{
			PACKET_CZ_CHOOSE_MENU packet;
			m_recvQueue->GetData(len, (char*)&packet);
			OnChooseMenu(packet);
		}
		break;
	case HEADER_CZ_REQ_NEXT_SCRIPT:
		{
			PACKET_CZ_REQ_NEXT_SCRIPT packet;
			m_recvQueue->GetData(len, (char*)&packet);
			OnReqNextScript(packet);
		}
		break;
	case HEADER_CZ_RESTART:
		OnRestart(len);
		break;
	case HEADER_CZ_STATUS_CHANGE:
		{
			PACKET_CZ_STATUS_CHANGE packet;
			m_recvQueue->GetData(5, (char*)&packet);
			OnStatusChange(packet);
		}
		break;
	case HEADER_CZ_REQ_EMOTION:
		OnReqEmotion();
		break;
	case HEADER_CZ_REQ_USER_COUNT:
		OnReqUserCount();
		break;
	case HEADER_CZ_ACK_SELECT_DEALTYPE:
		OnSelectDealType();
		break;
	case HEADER_CZ_PC_PURCHASE_ITEMLIST:
		OnPurchaseItem(len);
		break;
	case HEADER_CZ_PC_SELL_ITEMLIST:
		{
			if ((unsigned int)len >= 0x204)
			{
				m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 4255, 4, timeGetTime());
				break;
			}
			char* buf = (char*)_malloca(len);
			m_recvQueue->GetData(len, buf);
			OnCZ_PC_SELL_ITEMLIST((const PACKET_CZ_PC_SELL_ITEMLIST*)buf);
			_freea(buf);
		}
		break;
	case HEADER_CZ_SETTING_WHISPER_PC:
		OnSettingWhisperPC();
		break;
	case HEADER_CZ_SETTING_WHISPER_STATE:
		OnSettingWhisperState();
		break;
	case HEADER_CZ_REQ_WHISPER_LIST:
		OnReqWhisperList();
		break;
	case HEADER_CZ_CREATE_CHATROOM:
		OnCreateChatRoom(len);
		break;
	case HEADER_CZ_REQ_ENTER_ROOM:
		OnReqEnterRoom();
		break;
	case HEADER_CZ_CHANGE_CHATROOM:
		OnChangeChatRoom(len);
		break;
	case HEADER_CZ_REQ_ROLE_CHANGE:
		OnReqChangeRole();
		break;
	case HEADER_CZ_REQ_EXPEL_MEMBER:
		OnReqExpelMember();
		break;
	case HEADER_CZ_EXIT_ROOM:
		OnExitRoom();
		break;
	case HEADER_CZ_REQ_EXCHANGE_ITEM:
		OnReqExchangeItem();
		break;
	case HEADER_CZ_ACK_EXCHANGE_ITEM:
		OnAckReqExchangeItem();
		break;
	case HEADER_CZ_EXEC_EXCHANGE_ITEM:
		OnExecExchangeItem();
		break;
	case HEADER_CZ_ADD_EXCHANGE_ITEM:
		OnAddExchangeItem();
		break;
	case HEADER_CZ_CONCLUDE_EXCHANGE_ITEM:
		OnConcludeExchangeItem();
		break;
	case HEADER_CZ_CANCEL_EXCHANGE_ITEM:
		OnCancelExchangeItem();
		break;
	case HEADER_CZ_MOVE_ITEM_FROM_BODY_TO_STORE2:
		{
			PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_STORE packet;
			m_recvQueue->GetData(8, (char*)&packet);
			OnMoveItemFromBodyToStore(packet.index, packet.count);
		}
		break;
	case HEADER_CZ_MOVE_ITEM_FROM_BODY_TO_STORE:
		{
			PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_STORE packet;
			m_recvQueue->GetData(8, (char*)&packet);
			m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x10f2, 4, timeGetTime());
			OnMoveItemFromBodyToStore(packet.index, packet.count);
		}
		break;
	case HEADER_CZ_MOVE_ITEM_FROM_STORE_TO_BODY2:
		{
			PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_STORE packet;
			m_recvQueue->GetData(8, (char*)&packet);
			OnMoveItemFromStoreToBody(packet.index, packet.count);
		}
		break;
	case HEADER_CZ_MOVE_ITEM_FROM_STORE_TO_BODY:
		{
			PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_STORE packet;
			m_recvQueue->GetData(8, (char*)&packet);
			m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x1107, 4, timeGetTime());
			OnMoveItemFromStoreToBody(packet.index, packet.count);
		}
		break;
	case HEADER_CZ_MOVE_ITEM_FROM_BODY_TO_CART:
		OnMoveItemFromBodyToCart();
		break;
	case HEADER_CZ_MOVE_ITEM_FROM_CART_TO_BODY:
		OnMoveItemFromCartToBody();
		break;
	case HEADER_CZ_MOVE_ITEM_FROM_STORE_TO_CART:
		OnMoveItemFromStoreToCart();
		break;
	case HEADER_CZ_MOVE_ITEM_FROM_CART_TO_STORE:
		OnMoveItemFromCartToStore();
		break;
	case HEADER_CZ_CLOSE_STORE:
		OnCloseStore();
		break;
	case HEADER_CZ_MAKE_GROUP:
	case HEADER_CZ_MAKE_GROUP2:
		OnMakeGroup();
		break;
	case HEADER_CZ_REQ_JOIN_GROUP:
		OnReqJoinGroup();
		break;
	case HEADER_CZ_JOIN_GROUP:
		OnJoinGroup();
		break;
	case HEADER_CZ_REQ_LEAVE_GROUP:
		{
			PACKET_CZ_REQ_LEAVE_GROUP packet = { 0 };
			m_recvQueue->GetData(2, (char*)&packet);
			OnCZ_REQ_LEAVE_GROUP(packet);
		}
		break;
	case HEADER_CZ_REQ_EXPEL_GROUP_MEMBER:
		OnReqExpelGroupMember();
		break;
	case HEADER_CZ_REQUEST_CHAT_PARTY:
		{
			char* buf = (char*)_malloca(len);
			if (buf == NULL)
				break;
			m_recvQueue->GetData(len, buf);
			OnChatParty(buf);
			_freea(buf);
		}
		break;
	case HEADER_CZ_UPGRADE_SKILLLEVEL:
		OnUpgradeSkillLevel();
		break;
	case HEADER_CZ_CANCEL_LOCKON:
		OnCancelLockOn();
		break;
	case HEADER_CZ_SELECT_WARPPOINT:
		OnSelectWarpPoint();
		break;
	case HEADER_CZ_REMEMBER_WARPPOINT:
		OnRememberWarpPoint();
		break;
	case HEADER_CZ_REQ_CARTOFF:
		OnCartOff();
		break;
	case HEADER_CZ_REQ_CLOSESTORE:
		OnReqCloseMCStore();
		break;
	case HEADER_CZ_REQ_OPENSTORE:
		OnReqOpenMCStore(len);
		break;
	case HEADER_CZ_REQ_OPENSTORE2:
		OnReqOpenMCStore2(len);
		break;
	case HEADER_CZ_PC_PURCHASE_ITEMLIST_FROMMC:
		PurchaseItemFromMCStore(len);
		break;
	case HEADER_CZ_REQ_BUY_FROMMC:
		OnReqItemListFromMCStore();
		break;
	case HEADER_CZ_PKMODE_CHANGE:
		OnPKModeChange();
		break;
	case HEADER_CZ_ITEM_CREATE:
		{
			PACKET_CZ_ITEM_CREATE packet;
			m_recvQueue->GetData(sizeof(PACKET_CZ_ITEM_CREATE), (char*)&packet);
			packet.itemName[23] = 0;
			OnItemCreateText((const char*)&packet);
		}
		break;
	case HEADER_CZ_MOVETO_MAP:
		OnAdminMapMove();
		break;
	case HEADER_CZ_INPUT_EDITDLG:
		OnInputEditDlg();
		break;
	case HEADER_CZ_CLOSE_DIALOG:
		OnCloseDialog();
		break;
	case HEADER_CZ_REQ_GUILD_MENUINTERFACE:
		OnReqGuildMenuInterface();
		break;
	case HEADER_CZ_REQ_GUILD_MENU:
		OnReqGuildMenu();
		break;
	case HEADER_CZ_REQ_CHANGE_MEMBERPOS:
		OnReqChangeMemberPos(len);
		break;
	case HEADER_CZ_REQ_OPEN_MEMBER_INFO:
		OnReqOpenMemberInfo(len);
		break;
	case HEADER_CZ_REQ_LEAVE_GUILD:
		OnReqLeaveGuild();
		break;
	case HEADER_CZ_REQ_BAN_GUILD:
		OnReqBanGuild();
		break;
	case HEADER_CZ_REQ_DISORGANIZE_GUILD:
		OnReqDisorganizeGuild();
		break;
	case HEADER_CZ_REG_CHANGE_GUILD_POSITIONINFO:
		OnReqChangeGuildPositionInfo(len);
		break;
	case HEADER_CZ_REQ_MAKE_GUILD:
		OnReqMakeGuild();
		break;
	case HEADER_CZ_REQ_JOIN_GUILD:
		OnReqJoinGuild();
		break;
	case HEADER_CZ_JOIN_GUILD:
		OnJoinGuild();
		break;
	case HEADER_CZ_GUILD_NOTICE:
		OnGuildNotice();
		break;
	case HEADER_CZ_GUILD_CHAT:
		{
			char* buf = (char*)_malloca(len);
			if (buf == NULL)
				break;
			m_recvQueue->GetData(len, buf);
			OnGuildChat(buf);
			_freea(buf);
		}
		break;
	case HEADER_CZ_REQ_ALLY_GUILD:
		OnReqAllyGuild();
		break;
	case HEADER_CZ_ALLY_GUILD:
		OnAllyGuild();
		break;
	case HEADER_CZ_REQ_HOSTILE_GUILD:
		OnReqHostileGuild();
		break;
	case HEADER_CZ_REQ_DELETE_RELATED_GUILD:
		OnReqDeleteRelatedGuild();
		break;
	case HEADER_CZ_REQ_ITEMIDENTIFY:
		OnReqItemIdentify();
		break;
	case HEADER_CZ_REQ_GIVE_MANNER_POINT:
		OnGiveMannerPoint();
		break;
	case HEADER_CZ_REQ_ITEMCOMPOSITION_LIST:
		OnReqItemCompositionList();
		break;
	case HEADER_CZ_REQ_ITEMCOMPOSITION:
		OnReqItemComposition();
		break;
	case HEADER_CZ_REQ_ITEMREPAIR:
		{
			struct { short PacketType; REPAIRITEM_INFO info; } packet;
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			m_pc->ReqItemRepair(packet.info);
		}
		break;
	case HEADER_CZ_REQ_DISCONNECT:
		OnReqDisconnect();
		break;
	case HEADER_CZ_REQMAKINGITEM:
		OnReqMakingItem();
		break;
	case HEADER_CZ_USE_SKILL_TOGROUND_WITHTALKBOX2:
		{
			struct { short type; short lv; unsigned short skid; short x; short y; char text[80]; } packet;
			m_recvQueue->GetData(90, (char*)&packet);
			OnReqUSE_SKILL_TOGROUND_WITHTALKBOX(packet.lv, packet.skid, packet.x, packet.y, packet.text);
		}
		break;
	case HEADER_CZ_USE_SKILL_TOGROUND_WITHTALKBOX:
		{
			struct { short type; short lv; unsigned short skid; short x; short y; char text[80]; } packet;
			m_recvQueue->GetData(90, (char*)&packet);
			m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 4822, 4, timeGetTime());
			OnReqUSE_SKILL_TOGROUND_WITHTALKBOX(packet.lv, packet.skid, packet.x, packet.y, packet.text);
		}
		break;
	case HEADER_CZ_REQNAME_BYGID2:
		{
			PACKET_CZ_REQNAME_BYGID packet;
			m_recvQueue->GetData(6, (char*)&packet);
			OnReqNameByGID(packet.GID);
		}
		break;
	case HEADER_CZ_REQNAME_BYGID:
		{
			PACKET_CZ_REQNAME_BYGID packet;
			m_recvQueue->GetData(6, (char*)&packet);
			m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 4846, 4, timeGetTime());
			OnReqNameByGID(packet.GID);
		}
		break;
	case HEADER_CZ_RESET:
		OnResetParameter();
		break;
	case HEADER_CZ_CHANGE_MAPTYPE:
		OnChangeMapType();
		break;
	case HEADER_CZ_CHANGE_EFFECTSTATE:
		OnChangeEffectState();
		break;
	case HEADER_CZ_TRYCAPTURE_MONSTER:
		OnTryCaptureMonster();
		break;
	case HEADER_CZ_COMMAND_PET:
		OnCommandPet();
		break;
	case HEADER_CZ_RENAME_PET:
		OnRenamePet();
		break;
	case HEADER_CZ_RENAME_MER:
		OnRenameHomun();
		break;
	case HEADER_CZ_SELECT_PETEGG:
		OnSelectPetEgg();
		break;
	case HEADER_CZ_PETEGG_INFO:
		OnPetEggInfo();
		break;
	case HEADER_CZ_PET_ACT:
		OnPetAct();
		break;
	case HEADER_CZ_REQ_MAKINGARROW:
		{
			PACKET_CZ_REQ_MAKINGARROW packet;
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			if (GetPureJob(m_pc->m_characterInfo.job) == JT_GUILLOTINE_CROSS)
				m_pc->GC_POISONINGWEAPONoperation(packet.id);
			else if (GetPureJob(m_pc->m_characterInfo.job) == JT_MECHANIC)
				m_pc->NC_MAGICDECOY_operate(packet.id);
			else if (GetPureJob(m_pc->m_characterInfo.job) == JT_WARLOCK)
				m_pc->WL_READING_SBoperation(packet.id);
			else
			{
				m_pc->m_pcitemInventoryMgr.ReqMakeArrow(packet.id);
				m_pc->m_lockCounter--;
			}
		}
		break;
	case HEADER_CZ_REQ_MAKINGITEM:
		OnMakingItem();
		break;
	case HEADER_CZ_REQ_CHANGECART:
		{
			PACKET_CZ_REQ_CHANGECART packet;
			m_recvQueue->GetData(4, (char*)&packet);
			OnCZ_REQ_CHANGECART(packet);
		}
		break;
	case HEADER_CZ_REQMAKINGHOMUN:
		{
			PACKET_CZ_REQMAKINGHOMUN packet;
			m_recvQueue->GetData(3, (char*)&packet);
			if (packet.result != 0)
				m_pc->AM_ReqMakingHomun();
		}
		break;
	case HEADER_CZ_GUILD_ZENY:
		OnGuildZeny(len);
		break;
	case HEADER_CZ_REMOVE_AID:
		{
			PACKET_CZ_REMOVE_AID packet;
			m_recvQueue->GetData(26, (char*)&packet);
			OnCZ_REMOVE_AID(packet);
		}
		break;
	case HEADER_CZ_SHIFT:
		OnShift();
		break;
	case HEADER_CZ_RECALL:
		OnRecall();
		break;
	case HEADER_CZ_RECALL_GID:
		OnRecallGID();
		break;
	case HEADER_CS_REQ_ENCRYPTION:
		OnReqEncryption();
		break;
	case HEADER_CZ_REQ_REMAINTIME:
		{
			char buf[2];
			PACKET_ZH_REQ_REMAINTIME reply;
			m_recvQueue->GetData(2, buf);
			reply.PacketType = HEADER_ZH_REQ_REMAINTIME;
			reply.AID = m_pc->GetAccountID();
			g_characterMgr.SendToHServer(6, (char*)&reply);
		}
		break;
	case HEADER_CZ_SELECTAUTOSPELL:
		{
			PACKET_CZ_SELECTAUTOSPELL packet;
			m_recvQueue->GetData(6, (char*)&packet);
			OnSelectAutoSpell(packet);
		}
		break;
	case HEADER_CZ_INPUT_EDITDLGSTR:
		{
			char* const buffer = (char*)_malloca(len);
			if (buffer != NULL)
			{
				m_recvQueue->GetData(len, buffer);
				OnInputEditDlgStr(buffer);
				_freea(buffer);
			}
		}
		break;
	case HEADER_CZ_REQ_ACCOUNTNAME:
		{
			PACKET_CZ_REQ_ACCOUNTNAME packet;
			m_recvQueue->GetData(6, (char*)&packet);
			if (g_zoneScript.CheckAccount(m_pc->m_characterInfo.accountName, m_pc->GetAccountID(), 0) == 0)
				break;
			PACKET_ZC_ACK_ACCOUNTNAME reply = { 0 };
			reply.PacketType = HEADER_ZC_ACK_ACCOUNTNAME;
			reply.AID = packet.AID;
			CCharacter* target = g_characterMgr.FindCharacter(packet.AID, 0);
			if (target != 0)
				memcpy_s(reply.name, 24, ((CPC*)target)->m_characterInfo.accountName, 24);
			m_pc->Send(30, (char*)&reply);
		}
		break;
	case HEADER_CZ_REQ_JOIN_COUPLE:
		{
			PACKET_CZ_REQ_COUPLE packet;
			PACKET_ZC_REQ_COUPLE reply;
			m_recvQueue->GetData(6, (char*)&packet);
			CCharacter* target = g_characterMgr.FindCharacter(packet.AID, 0);
			if (target == 0)
				break;
			reply.PacketType = HEADER_ZC_REQ_COUPLE;
			reply.AID = m_pc->GetAccountID();
			reply.GID = m_pc->GetCharacterID();
			memcpy_s(reply.name, 24, m_pc->m_characterInfo.characterName, 24);
			((CPC*)target)->Send(34, (char*)&reply);
		}
		break;
	case HEADER_CZ_JOIN_COUPLE:
		{
			PACKET_CZ_JOIN_COUPLE packet;
			m_recvQueue->GetData(14, (char*)&packet);
			CCharacter* target = g_characterMgr.FindCharacter(packet.AID, 0);
			if (target == 0)
				break;
			if (packet.answer == 0)
				break;
			if (m_pc->m_marriageInfo.bMarried != 0)
				break;
			g_characterMgr.SendMsg(0, m_pc, CM_GETMARRIED, ((CPC*)target)->GetCharacterID(), 0, 0, MSGpar::CVar());
		}
		break;
	case HEADER_CZ_DORIDORI:
		{
			char buf[2];
			m_recvQueue->GetData(2, buf);
			if (m_pc->GetState() != CHARACTER_STATE_SIT)
				break;
			if (CPC::GetCategorySecondJob(m_pc->m_characterInfo.job) != 0x17)
			{
				if (g_skillTypeInfoMgr.IsAvailableJob(m_pc->m_characterInfo.job, 0x1a6) == 0)
					break;
				if (m_pc->m_specialSP != 1 && CPC::GetCategorySecondJob(m_pc->m_characterInfo.job) == 0xfcf && GetServerRandom(0, 20000) % 5000 == 27)
				{
					m_pc->m_pcSkill.UpdateStarPlace((char*)"", 100);
					m_pc->OnShowEffect(0x246);
					struct { short PacketType; char mapName[24]; int monsterID; char star; char result; } packet;
					packet.PacketType = HEADER_ZC_STARSKILL;
					packet.mapName[0] = 0;
					packet.monsterID = 0;
					packet.star = 0;
					packet.result = 0x1e;
					m_pc->Send(0x20, (char*)&packet);
				}
				m_pc->m_specialSP = 1;
			}
			else
			{
				m_pc->m_specialSP = 1;
			}
		}
		break;
	case HEADER_CZ_CHOPOKGI:
		{
			PACKET_CZ_CHOPOKGI packet;
			m_recvQueue->GetData(2, (char*)&packet);
			OnCZ_CHOPOKGI(packet);
		}
		break;
	case HEADER_CZ_REQ_JOIN_BABY:
		{
			PACKET_CZ_REQ_JOIN_BABY packet;
			m_recvQueue->GetData(6, (char*)&packet);
			CPC* partner = g_characterMgr.FindPCByGID(m_pc->m_marriageInfo.partnerGID);
			if (m_pc->m_familyInfo.familyIndex != 0 || (partner != 0 && partner->m_familyInfo.familyIndex != 0))
			{
				PACKET_ZC_BABYMSG msg;
				msg.PacketType = HEADER_ZC_BABYMSG;
				msg.MsgNo = 0;
				m_pc->Send(6, (char*)&msg);
				break;
			}
			if (m_pc->m_characterInfo.clevel < 70 || (partner != 0 && partner->m_characterInfo.clevel < 70))
			{
				PACKET_ZC_BABYMSG msg;
				msg.PacketType = HEADER_ZC_BABYMSG;
				msg.MsgNo = 1;
				m_pc->Send(6, (char*)&msg);
				break;
			}
			CCharacter* target = g_characterMgr.FindCharacter(packet.AID, 0);
			if (target == 0)
				break;
			if (((CPC*)target)->m_marriageInfo.bMarried != 0)
			{
				PACKET_ZC_BABYMSG msg;
				msg.PacketType = HEADER_ZC_BABYMSG;
				msg.MsgNo = 2;
				m_pc->Send(6, (char*)&msg);
				break;
			}
			PACKET_ZC_REQ_BABY reply;
			reply.PacketType = HEADER_ZC_REQ_BABY;
			reply.AID = m_pc->GetAccountID();
			reply.GID = m_pc->GetCharacterID();
			memcpy_s(reply.name, 24, m_pc->m_characterInfo.characterName, 24);
			((CPC*)target)->Send(34, (char*)&reply);
		}
		break;
	case HEADER_CZ_JOIN_BABY:
		{
			PACKET_CZ_JOIN_BABY packet;
			m_recvQueue->GetData(14, (char*)&packet);
			CPC* target = (CPC*)g_characterMgr.FindCharacter(packet.AID, 0);
			if (target == 0)
				break;
			if (packet.answer == 0)
				break;
			if (target->m_marriageInfo.bMarried == 0)
				break;
			if (target->m_characterInfo.sex == 1)
				m_pc->OnMakeFamily(target->GetCharacterID(), target->m_marriageInfo.partnerGID);
			else
				m_pc->OnMakeFamily(target->m_marriageInfo.partnerGID, target->GetCharacterID());
		}
		break;
	case HEADER_CZ_AGREE_STARPLACE:
		{
			PACKET_CZ_AGREE_STARPLACE packet;
			m_recvQueue->GetData(3, (char*)&packet);
			if (packet.which == 10)
			{
				if (m_pc->m_characterInfo.job >= JT_NOVICE_H && m_pc->m_characterInfo.job <= JT_CHICKEN2_H)
					break;
				if (m_pc->m_characterInfo.money < 1000000)
					break;
				if (m_pc->ConsumeItem(0x1e1e, 1, 0, 0) == 0)
					break;
				m_pc->DeleteMoney(1000000);
				PARAMVALUE exp = g_expParameter.GetNextExp(m_pc->m_characterInfo.clevel, m_pc->m_characterInfo.job) / 99;
				g_characterMgr.SendMsg(m_pc, m_pc, CM_ADD_EXP, exp, 0, 0, MSGpar::CVar());
			}
			else
				m_pc->OnStarPlaceRemember(packet.which + 200, 0, 0);
		}
		break;
	case HEADER_CZ_ADD_FRIENDS:
		OnAddFriend();
		break;
	case HEADER_CZ_DELETE_FRIENDS:
		OnDeleteFriend();
		break;
	case HEADER_CZ_ACK_REQ_ADD_FRIENDS:
		OnAckReqAddFriends();
		break;
	case HEADER_CZ_REQ_GIVE_MANNER_BYNAME:
		OnGiveMannerPointByName();
		break;
	case HEADER_CZ_REQ_STATUS_GM:
		OnReqStatus();
		break;
	case HEADER_CZ_KSY_EVENT:
		OnReqKSY();
		break;
	case HEADER_CZ_LESSEFFECT:
		OnLessEffect();
		break;
	case HEADER_CZ_REQ_WEAPONREFINE:
		{
			PACKET_CZ_REQ_WEAPONREFINE packet;
			m_recvQueue->GetData(6, (char*)&packet);
			m_pc->ReqWeaponRefine((short)packet.Index);
		}
		break;
	case HEADER_CZ_ACK_GAME_GUARD:
		OnAckGameGuard();
		break;
	case HEADER_CZ_COMMAND_MER:
		OnCommandMercenary();
		break;
	case HEADER_CZ_REQUEST_MOVETOOWNER:
		OnRequestMoveToOwner();
		break;
	case HEADER_CZ_REQUEST_MOVENPC:
		OnRequestMoveNpc();
		break;
	case HEADER_CZ_REQUEST_ACTNPC:
		OnRequestActNpc();
		break;
	case HEADER_CZ_ACK_STORE_PASSWORD:
		if (g_storePasswordCheck == 1)
			OnAckStorePassword();
		break;
	case HEADER_CZ_HUNTINGLIST:
		OnHuntingList();
		break;
	case HEADER_CZ_PC_BUY_CASH_POINT_ITEM:
		OnPCBuyCashPointItem(len);
		break;
	case HEADER_CZ_STANDING_RESURRECTION:
		OnStandingResurrection();
		break;
	case HEADER_CZ_ACK_CASH_PASSWORD:
		OnCashPassword();
		break;
	case HEADER_CZ_SHORTCUT_KEY_CHANGE:
		OnShortcutKey_Change();
		break;
	case HEADER_CZ_ACTIVE_QUEST:
		OnActiveQuest();
		break;
	case HEADER_CZ_BATTLEFIELD_CHAT:
		OnBattleFieldChat(len);
		break;
	case HEADER_CZ_PROGRESS:
		OnProgress();
		break;
	case HEADER_CZ_OPEN_SIMPLE_CASHSHOP_ITEMLIST:
		OnCzOpenSimpleCashShopItemList();
		break;
	case HEADER_CZ_CLOSE_WINDOW:
		OnCZOnCloseWindow(len);
		break;
	case HEADER_CZ_USE_SKILL_NEW_JAPEN:
	case HEADER_CZ_USE_SKILL:
		{
			PACKET_CZ_USE_SKILL packet;
			m_recvQueue->GetData(10, (char*)&packet);
			OnCZ_USE_SKILL(packet.SKID, packet.selectedLevel, packet.targetID, 0);
		}
		break;
	case 0xaf4:
		{
			struct { short PacketType; short selectedLevel; unsigned short SKID; short xPos; short yPos; char dir; } packet;
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			OnCZ_USE_SKILL_TOGROUND(packet.SKID, packet.selectedLevel, packet.xPos, packet.yPos, packet.dir);
		}
		break;
	case HEADER_CZ_USE_SKILL_TOGROUND2:
		{
			PACKET_CZ_USE_SKILL_TOGROUND packet;
			m_recvQueue->GetData(10, (char*)&packet);
			OnCZ_USE_SKILL_TOGROUND(packet.SKID, packet.selectedLevel, packet.xPos, packet.yPos);
		}
		break;
	case HEADER_CZ_USE_SKILL_TOGROUND:
		{
			PACKET_CZ_USE_SKILL_TOGROUND packet;
			m_recvQueue->GetData(10, (char*)&packet);
			m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 5828, 4, timeGetTime());
			OnCZ_USE_SKILL_TOGROUND(packet.SKID, packet.selectedLevel, packet.xPos, packet.yPos);
		}
		break;
	case HEADER_CZ_REQUEST_MOVE2:
		{
			struct { short PacketType; unsigned char dest[3]; } packet;
			m_recvQueue->GetData(5, (char*)&packet);
			OnCZ_REQUEST_MOVE(packet.dest);
		}
		break;
	case HEADER_CZ_REQUEST_MOVE:
		{
			struct { short PacketType; unsigned char dest[3]; } packet;
			m_recvQueue->GetData(5, (char*)&packet);
			m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 5871, 4, timeGetTime());
			OnCZ_REQUEST_MOVE(packet.dest);
		}
		break;
	case HEADER_CZ_ITEM_PICKUP2:
		{
			struct { short PacketType; unsigned long ITAID; } packet;
			m_recvQueue->GetData(6, (char*)&packet);
			OnCZ_ITEM_PICKUP(packet.ITAID);
		}
		break;
	case HEADER_CZ_ITEM_PICKUP:
		{
			struct { short PacketType; unsigned long ITAID; } packet;
			m_recvQueue->GetData(6, (char*)&packet);
			m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 5924, 4, timeGetTime());
			OnCZ_ITEM_PICKUP(packet.ITAID);
		}
		break;
	case HEADER_CZ_REQUEST_ACT2:
		{
			struct { short PacketType; unsigned long targetGID; unsigned char action; } packet = { 0 };
			m_recvQueue->GetData(7, (char*)&packet);
			OnReqAct2(packet.targetGID, packet.action, true);
		}
		break;
	case HEADER_CZ_USE_SKILL2:
		{
			PACKET_CZ_USE_SKILL packet = { 0 };
			m_recvQueue->GetData(10, (char*)&packet);
			OnCZ_USE_SKILL(packet.SKID, packet.selectedLevel, packet.targetID, 0);
		}
		break;
	case HEADER_CZ_USE_ITEM2:
		{
			struct { short PacketType; unsigned short index; unsigned long AID; } packet = { 0 };
			m_recvQueue->GetData(8, (char*)&packet);
			OnUseItem2(packet.index, packet.AID);
		}
		break;
	case HEADER_CZ_SKILL_SELECT_RESPONSE:
		{
			PACKET_CZ_SKILL_SELECT_RESPONSE packet = { 0 };
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			OnCZ_SKILL_SELECT_RESPONSE(packet);
		}
		break;
	case HEADER_CZ_SIMPLE_BUY_CASH_POINT_ITEM:
		OnPCBuyCashPointItemSimpleShop();
		break;
	case HEADER_CZ_BLOCKING_PLAY_CANCEL:
		{
			struct { short PacketType; } packet;
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			CPC* const pc = m_pc;
			if (pc->GetMapLoadingFlag() == 0)
				pc->ResetEffective(EFST_BLOCKING_PLAY, 0);
		}
		break;
	case HEADER_CZ_CLIENT_VERSION:
		OnCZClientVersion(len);
		break;
	case HEADER_CZ_CLOSE_SIMPLECASH_SHOP:
		OnCZCloseSimpleCashShop(len);
		break;
	case HEADER_CZ_GROUPINFO_CHANGE_V2:
		{
			PACKET_CZ_GROUPINFO_CHANGE_V2 packet;
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			OnCZ_GROUPINFO_CHANGE_V2(packet);
		}
		break;
	case HEADER_CZ_CHANGE_GROUP_MASTER:
		OnChangeGroupMaster();
		break;
	case HEADER_CZ_ITEMLISTWIN_RES:
		{
			char* buf = (char*)_malloca(len);
			m_recvQueue->GetData(len, buf);
			OnCZ_ITEMLISTWIN_RES((const unsigned char*)buf, len);
			_freea(buf);
		}
		break;
	case HEADER_CZ_GM_FULLSTRIP:
		{
			PACKET_CZ_GM_FULLSTRIP packet;
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			OnCZ_GM_FULLSTRIP(packet);
		}
		break;
	case HEADER_CZ_PC_PURCHASE_ITEMLIST_FROMMC2:
		PurchaseItemFromMCStore2(len);
		break;
	case HEADER_CZ_PARTY_BOOKING_REQ_REGISTER:
		{
			struct { short PacketType; PARTY_BOOKING_DETAIL detail; } packet;
			m_recvQueue->GetData(0x12, (char*)&packet);
			CPartyBookingSystemMgr::GetObj()->RequestRegister(m_pc, packet.detail);
		}
		break;
	case HEADER_CZ_PARTY_BOOKING_REQ_SEARCH:
		{
			struct { short PacketType; short Level; short MapID; short Job; unsigned long LastIndex; short ResultCount; } packet;
			m_recvQueue->GetData(0xe, (char*)&packet);
			OnPartyBookingSearch((const char*)&packet);
		}
		break;
	case HEADER_CZ_PARTY_BOOKING_REQ_DELETE:
		{
			char packet[2];
			m_recvQueue->GetData(2, packet);
			CPartyBookingSystemMgr::GetObj()->RequestDelete(m_pc, true);
		}
		break;
	case HEADER_CZ_PARTY_BOOKING_REQ_UPDATE:
		{
			struct { short PacketType; short Job[6]; } packet;
			m_recvQueue->GetData(0xe, (char*)&packet);
			CPartyBookingSystemMgr::GetObj()->RequestUpdate(m_pc, packet.Job);
		}
		break;
	case HEADER_CZ_SIMPLE_CASH_BTNSHOW:
		OnCZSimpleCashBtnShow(len);
		break;
	case HEADER_CZ_REQ_OPEN_BUYING_STORE:
		OnReqOpenBuyingStore(len);
		break;
	case HEADER_CZ_REQ_CLICK_TO_BUYING_STORE:
		OnReqClickToBuyingStore(len);
		break;
	case HEADER_CZ_REQ_TRADE_BUYING_STORE:
		OnReqTradeBuyingStore(len);
		break;
	case HEADER_CZ_REQ_CLOSE_BUYING_STORE:
		OnReqCloseBuyingStore(len);
		break;
	case HEADER_CZ_SEARCH_STORE_INFO:
		OnSearchStoreInfo(len);
		break;
	case HEADER_CZ_SEARCH_STORE_INFO_NEXT_PAGE:
		{
			short packet;
			m_recvQueue->GetData(2, (char*)&packet);
			OnSearchStoreInfoNexPage((int)&packet);
		}
		break;
	case HEADER_CZ_CLOSE_SEARCH_STORE_INFO:
		OnCloseSearchStoreInfo(len);
		break;
	case HEADER_CZ_SSILIST_ITEM_CLICK:
		OnSSIListItemClick(len);
		break;
	case HEADER_CZ_REMOVE_AID_SSO:
		OnCZRemoveAID_SSO();
		break;
	case HEADER_CZ_RECALL_SSO:
		OnCZRecall_SSO();
		break;
	case HEADER_CZ_SE_CASHSHOP_OPEN:
		{
			PACKET_CZ_SE_CASHSHOP_OPEN packet;
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			OnCZ_SE_CASHSHOP_OPEN(packet);
		}
		break;
	case HEADER_CZ_REQ_SE_CASH_TAB_CODE:
		OnCZReqSeCashTabCode();
		break;
	case HEADER_CZ_SE_PC_BUY_CASHITEM_LIST:
		OnCZSePcBuyCashItemList(len);
		break;
	case HEADER_CZ_SE_CASHSHOP_CLOSE:
		OnCZSeCashShopClose();
		break;
	case HEADER_CZ_MACRO_USE_SKILL:
		{
			PACKET_CZ_MACRO_USE_SKILL packet;
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			OnCZ_MACRO_USE_SKILL(packet);
		}
		break;
	case HEADER_CZ_MACRO_USE_SKILL_TOGROUND:
		{
			PACKET_CZ_MACRO_USE_SKILL_TOGROUND packet;
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			OnCZ_MACRO_USE_SKILL_TOGROUND(packet);
		}
		break;
	case HEADER_CZ_MACRO_REQUEST_MOVE:
		{
			PACKET_CZ_MACRO_REQUEST_MOVE packet;
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			OnCZ_MACRO_REQUEST_MOVE(packet);
		}
		break;
	case HEADER_CZ_MACRO_ITEM_PICKUP:
		{
			PACKET_CZ_MACRO_ITEM_PICKUP packet;
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			OnCZ_MACRO_ITEM_PICKUP(packet);
		}
		break;
	case HEADER_CZ_MACRO_REQUEST_ACT:
		{
			PACKET_CZ_MACRO_REQUEST_ACT packet;
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			OnCZ_MACRO_REQUEST_ACT(packet);
		}
		break;
	case HEADER_CZ_GPK_DYNCODE_RELOAD:
		{
			short PacketType;
			m_recvQueue->GetData(sizeof(PacketType), (char*)&PacketType);
			OnCZ_GPK_DYNCODE_RELOAD(PacketType);
		}
		break;
	case HEADER_CZ_GPK_AUTH:
		{
			std::vector<unsigned char> buf(len, 0);
			m_recvQueue->GetData(buf.size(), (char*)&buf[0]);
			OnCZ_GPK_AUTH((const char*)&buf[0]);
		}
		break;
	case HEADER_CZ_TRYCOLLECTION:
		{
			struct { short PacketType; unsigned long AID; } packet = { 0 };
			m_recvQueue->GetData(6, (char*)&packet);
			m_pc->TryCollection(packet.AID);
		}
		break;
	case HEADER_CZ_MACRO_START:
		{
			PACKET_CZ_MACRO_START packet;
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
		}
		break;
	case HEADER_CZ_MACRO_STOP:
		{
			char packet[2];
			m_recvQueue->GetData(2, packet);
		}
		break;
	case HEADER_CZ_REQ_SCHEDULER_CASHITEM:
		{
			short PacketType;
			m_recvQueue->GetData(len, (char*)&PacketType);
			OnCZ_REQ_SCHEDULER_CASHITEM(PacketType);
		}
		break;
	case HEADER_CZ_REQ_ENTRY_QUEUE_APPLY:
		{
			PACKET_CZ_REQ_ENTRY_QUEUE_APPLY packet = { 0 };
			m_recvQueue->GetData(28, (char*)&packet);
			OnReqEntryQueueApply(packet);
		}
		break;
	case HEADER_CZ_REQ_ENTRY_QUEUE_CANCEL:
		{
			PACKET_CZ_ENTRY_QUEUE packet = { 0 };
			m_recvQueue->GetData(26, (char*)&packet);
			OnReqEntryQueueCancel(packet);
		}
		break;
	case HEADER_CZ_REPLY_ENTRY_QUEUE_ADMISSION:
		{
			PACKET_CZ_REPLY_ENTRY_QUEUE_ADMISSION packet = { 0 };
			m_recvQueue->GetData(27, (char*)&packet);
			OnReplyEntryQueueAdmission(packet);
		}
		break;
	case HEADER_CZ_REPLY_LOBBY_ADMISSION:
		{
			PACKET_CZ_REPLY_LOBBY_ADMISSION packet = { 0 };
			m_recvQueue->GetData(51, (char*)&packet);
			OnReplyLobbyAdmission(packet);
		}
		break;
	case HEADER_CZ_INVENTORY_TAB:
		{
			PACKET_CZ_INVENTORY_TAB packet;
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			OnCZ_INVENTORY_TAB(packet);
		}
		break;
	case HEADER_CZ_REQ_ENTRY_QUEUE_RANKING:
		{
			PACKET_CZ_ENTRY_QUEUE packet = { 0 };
			m_recvQueue->GetData(26, (char*)&packet);
			OnReqEntryQueueRanking(packet);
		}
		break;
	case HEADER_CZ_REQ_JOIN_GUILD2:
		{
			PACKET_CZ_REQ_JOIN_GUILD2 packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnCZ_REQ_JOIN_GUILD2(packet);
		}
		break;
	case HEADER_CZ_REASSEMBLY_AUTH01:
	case HEADER_CZ_REASSEMBLY_AUTH02:
	case HEADER_CZ_REASSEMBLY_AUTH03:
	case HEADER_CZ_REASSEMBLY_AUTH04:
	case HEADER_CZ_REASSEMBLY_AUTH05:
	case HEADER_CZ_REASSEMBLY_AUTH06:
	case HEADER_CZ_REASSEMBLY_AUTH07:
	case HEADER_CZ_REASSEMBLY_AUTH08:
	case HEADER_CZ_REASSEMBLY_AUTH09:
	case HEADER_CZ_REASSEMBLY_AUTH10:
	case HEADER_CZ_REASSEMBLY_AUTH11:
	case HEADER_CZ_REASSEMBLY_AUTH12:
	case HEADER_CZ_REASSEMBLY_AUTH13:
	case HEADER_CZ_REASSEMBLY_AUTH14:
	case HEADER_CZ_REASSEMBLY_AUTH15:
	case HEADER_CZ_REASSEMBLY_AUTH16:
	case HEADER_CZ_REASSEMBLY_AUTH17:
	case HEADER_CZ_REASSEMBLY_AUTH18:
	case HEADER_CZ_REASSEMBLY_AUTH19:
	case HEADER_CZ_REASSEMBLY_AUTH20:
	case HEADER_CZ_REASSEMBLY_AUTH21:
	case HEADER_CZ_REASSEMBLY_AUTH22:
	case HEADER_CZ_REASSEMBLY_AUTH23:
	case HEADER_CZ_REASSEMBLY_AUTH24:
	case HEADER_CZ_REASSEMBLY_AUTH25:
	case HEADER_CZ_REASSEMBLY_AUTH26:
	case HEADER_CZ_REASSEMBLY_AUTH27:
	case HEADER_CZ_REASSEMBLY_AUTH28:
	case HEADER_CZ_REASSEMBLY_AUTH29:
	case HEADER_CZ_REASSEMBLY_AUTH30:
	case HEADER_CZ_REASSEMBLY_AUTH31:
	case HEADER_CZ_REASSEMBLY_AUTH32:
	case HEADER_CZ_REASSEMBLY_AUTH33:
	case HEADER_CZ_REASSEMBLY_AUTH34:
	case HEADER_CZ_REASSEMBLY_AUTH35:
	case HEADER_CZ_REASSEMBLY_AUTH36:
	case HEADER_CZ_REASSEMBLY_AUTH37:
	case HEADER_CZ_REASSEMBLY_AUTH38:
	case HEADER_CZ_REASSEMBLY_AUTH39:
	case HEADER_CZ_REASSEMBLY_AUTH40:
	case HEADER_CZ_REASSEMBLY_AUTH41:
	case HEADER_CZ_REASSEMBLY_AUTH42:
	case HEADER_CZ_REASSEMBLY_AUTH43:
	case HEADER_CZ_REASSEMBLY_AUTH44:
	case HEADER_CZ_REASSEMBLY_AUTH45:
	case HEADER_CZ_REASSEMBLY_AUTH46:
	case HEADER_CZ_REASSEMBLY_AUTH47:
	case HEADER_CZ_REASSEMBLY_AUTH48:
	case HEADER_CZ_REASSEMBLY_AUTH49:
	case HEADER_CZ_REASSEMBLY_AUTH50:
	case HEADER_CZ_REASSEMBLY_AUTH51:
	case HEADER_CZ_REASSEMBLY_AUTH52:
	case HEADER_CZ_REASSEMBLY_AUTH53:
	case HEADER_CZ_REASSEMBLY_AUTH54:
	case HEADER_CZ_REASSEMBLY_AUTH55:
	case HEADER_CZ_REASSEMBLY_AUTH56:
	case HEADER_CZ_REASSEMBLY_AUTH57:
	case HEADER_CZ_REASSEMBLY_AUTH58:
	case HEADER_CZ_REASSEMBLY_AUTH59:
	case HEADER_CZ_REASSEMBLY_AUTH60:
	case HEADER_CZ_REASSEMBLY_AUTH61:
	case HEADER_CZ_REASSEMBLY_AUTH62:
	case HEADER_CZ_REASSEMBLY_AUTH63:
	case HEADER_CZ_REASSEMBLY_AUTH64:
	case HEADER_CZ_REASSEMBLY_AUTH65:
	case HEADER_CZ_REASSEMBLY_AUTH66:
	case HEADER_CZ_REASSEMBLY_AUTH67:
	case HEADER_CZ_REASSEMBLY_AUTH68:
	case HEADER_CZ_REASSEMBLY_AUTH69:
	case HEADER_CZ_REASSEMBLY_AUTH70:
	case HEADER_CZ_REASSEMBLY_AUTH71:
	case HEADER_CZ_REASSEMBLY_AUTH72:
	case HEADER_CZ_REASSEMBLY_AUTH73:
	case HEADER_CZ_REASSEMBLY_AUTH74:
	case HEADER_CZ_REASSEMBLY_AUTH75:
	case HEADER_CZ_REASSEMBLY_AUTH76:
	case HEADER_CZ_REASSEMBLY_AUTH77:
	case HEADER_CZ_REASSEMBLY_AUTH78:
	case HEADER_CZ_REASSEMBLY_AUTH79:
	case HEADER_CZ_REASSEMBLY_AUTH80:
	case HEADER_CZ_REASSEMBLY_AUTH81:
	case HEADER_CZ_REASSEMBLY_AUTH82:
	case HEADER_CZ_REASSEMBLY_AUTH83:
	case HEADER_CZ_REASSEMBLY_AUTH84:
		{
			char packet[2];
			m_recvQueue->GetData(2, packet);
			OnReassemblyPacketAnswer(header);
		}
		break;
	case HEADER_CZ_REQ_MERGE_ITEM:
		{
			char* buf = (char*)_malloca(len);
			m_recvQueue->GetData(len, buf);
			OnCZ_REQ_MERGE_ITEM(len, buf);
			if (buf != 0)
				_freea(buf);
		}
		break;
	case HEADER_CZ_CANCEL_MERGE_ITEM:
		{
			struct { short PacketType; } packet = { 0 };
			m_recvQueue->GetData(2, (char*)&packet);
			OnCZ_CANCEL_MERGE_ITEM();
		}
		break;
	case HEADER_CZ_REQ_RANKING:
		{
			PACKET_CZ_REQ_RANKING packet = { 0 };
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			OnCZ_REQ_RANKING(packet);
		}
		break;
	case HEADER_CZ_SELECTCART:
		{
			PACKET_CZ_SELECTCART packet = { 0 };
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			OnCZ_SELECTCART(packet);
		}
		break;
	case HEADER_CZ_CLAN_CHAT:
		OnClanChat(len);
		break;
	case HEADER_CZ_REQ_WEAR_EQUIP_V5:
		OnWearEquip();
		break;
	case HEADER_CZ_REQ_BANKING_DEPOSIT:
		{
			PACKET_CZ_REQ_BANKING packet = { 0 };
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			OnBankingDeposit(packet);
		}
		break;
	case HEADER_CZ_REQ_BANKING_WITHDRAW:
		{
			PACKET_CZ_REQ_BANKING packet = { 0 };
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			OnBankingWithdraw(packet);
		}
		break;
	case HEADER_CZ_REQ_BANKING_CHECK:
		{
			PACKET_CZ_REQ_BANKING_AID packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnBankingCheck(packet);
		}
		break;
	case 0x9ac:
		{
			char* buf = (char*)_malloca(len);
			if (buf == NULL)
				break;
			m_recvQueue->GetData(len, buf);
			OnCZ_BARGAIN_SALE_ITEM_INFO(len, buf);
			_freea(buf);
		}
		break;
	case 0x9ae:
		{
			PACKET_CZ_REQ_APPLY_BARGAIN_SALE_ITEM packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnCZ_BARGAIN_SALE_APPLY(packet);
		}
		break;
	case 0x9b0:
		{
			PACKET_CZ_REQ_REMOVE_BARGAIN_SALE_ITEM packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnCZ_BARGAIN_SALE_REMOVE(packet);
		}
		break;
	case 0x9b4:
		{
			PACKET_CZ_BARGAIN_SALE_TOOL packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnCZ_OPEN_BARGAIN_SALE_TOOL(packet);
		}
		break;
	case HEADER_CZ_REQ_OPEN_BANKING:
		{
			PACKET_CZ_REQ_BANKING_AID packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnPacket9B6((const char*)&packet);
		}
		break;
	case HEADER_CZ_REQ_CLOSE_BANKING:
		{
			PACKET_CZ_REQ_BANKING_AID packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnCZ_REQ_CLOSE_BANKING(packet);
		}
		break;
	case 0x9d4:
		{
			short PacketType;
			m_recvQueue->GetData(2, (char*)&PacketType);
			OnCloseTrader();
		}
		break;
	case 0x9ce:
		{
			PACKET_CZ_ITEM_CREATE_EX packet;
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			packet.itemName[99] = 0;
			OnCZ_ITEM_CREATE_EX(packet);
		}
		break;
	case 0x9d0:
		{
			char* buf = (char*)_malloca(len);
			if (buf == NULL)
				break;
			m_recvQueue->GetData(len, buf);
			_freea(buf);
		}
		break;
	case 0x9bc:
		{
			PACKET_CZ_BARGAIN_SALE_TOOL packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnCZ_CLOSE_BARGAIN_SALE_TOOL(packet);
		}
		break;
	case 0x9c3:
		{
			PACKET_CZ_REQ_COUNT_BARGAIN_SALE_ITEM packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnCZ_BARGAIN_SALE_ITEM_COUNT(packet);
		}
		break;
	case 0x9be:
		{
			struct { short PacketType; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnCZ_CLOSE_GUILDSTORE(packet.PacketType);
		}
		break;
	case 0x9e1:
		{
			PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_STORE packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnCZ_MOVE_ITEM_FROM_BODY_TO_GUILDSTORE(packet);
		}
		break;
	case 0x9e2:
		{
			PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_STORE packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnCZ_MOVE_ITEM_FROM_GUILDSTORE_TO_BODY(packet);
		}
		break;
	case 0x9e3:
		{
			PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_STORE packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnCZ_MOVE_ITEM_FROM_CART_TO_GUILDSTORE(packet);
		}
		break;
	case 0x9e4:
		{
			PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_STORE packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnCZ_MOVE_ITEM_FROM_GUILDSTORE_TO_CART(packet);
		}
		break;
	case 0x9d6:
		{
			char* buf = (char*)_malloca(len);
			m_recvQueue->GetData(len, buf);
			OnMarketPurchase(buf, len);
			_freea(buf);
		}
		break;
	case 0x9d8:
		{
			struct { short PacketType; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnMarketClose();
		}
		break;
	case 0x9e8:
		{
			struct { short PacketType; __int64 a; unsigned char b; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
		}
		break;
	case 0x9e9:
		{
			struct { short PacketType; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnRodexClose();
		}
		break;
	case 0x9ee:
		{
			struct { short PacketType; __int64 a; unsigned char b; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
		}
		break;
	case 0x9ef:
		{
			struct { short PacketType; __int64 a; unsigned char b; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
		}
		break;
	case 0x9f5:
		{
			PACKET_CZ_RODEX_MAIL packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnRodexDelete(packet);
		}
		break;
	case 0x9ea:
		{
			PACKET_CZ_RODEX_MAIL packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnRodexRead(packet);
		}
		break;
	case 0x9ec:
		{
			char* buf = (char*)_malloca(len);
			m_recvQueue->GetData(len, buf);
			OnRodexSend(*(PACKET_CZ_RODEX_SEND*)buf, len);
			_freea(buf);
		}
		break;
	case 0x9f3:
		{
			PACKET_CZ_RODEX_TAKE packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnRodexGetItem(packet);
		}
		break;
	case 0x9f1:
		{
			PACKET_CZ_RODEX_TAKE packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnRodexGetZeny(packet);
		}
		break;
	case 0xa77:
		{
			PACKET_CAMERA_INFO packet;
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			OnCameraInfo(packet);
		}
		break;
	case 0xa35:
		OnReqOneClickItemIdentify();
		break;
	case 0xa8e:
		{
			struct { short PacketType; } packet = { 0 };
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			OnCloseStorePassword(packet.PacketType);
		}
		break;
	case 0xa8b:
		{
			struct { short PacketType; } packet = { 0 };
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			OnCloseCashShopPassword(packet.PacketType);
		}
		break;
	case 0xa16:
		{
			PACKET_CALL_DYNAMICNPC packet = { 0 };
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			OnCallDynamicNpc(packet);
		}
		break;
	case 0xa01:
		{
			struct { short PacketType; char Rotate; } packet = { 0 };
			m_recvQueue->GetData(3, (char*)&packet);
			OnShortcutKeyRotate((const char*)&packet);
		}
		break;
	case 0xa04:
		{
			PACKET_CZ_RODEX_ITEM packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnRodexAddItem(packet);
		}
		break;
	case 0xa06:
		{
			PACKET_CZ_RODEX_ITEM packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnRodexRemoveItem(packet);
		}
		break;
	case 0xa03:
		{
			struct { short PacketType; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnRodexCancelWrite(packet.PacketType);
		}
		break;
	case 0xa08:
		{
			PACKET_CZ_RODEX_NAME packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			packet.name[23] = 0;
			OnRodexOpenWrite(packet);
		}
		break;
	case 0xa13:
		{
			PACKET_CZ_RODEX_NAME packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			packet.name[23] = 0;
			OnRodexCheckReceiver(packet);
		}
		break;
	case 0xa25:
		{
			PACKET_CZ_ACHIEVEMENT packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnAchievementReward(packet);
		}
		break;
	case 0xa2e:
		{
			PACKET_CZ_ACHIEVEMENT packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnChangeTitle(packet);
		}
		break;
	case 0xa46:
		{
			struct { short PacketType; unsigned short headPalette; unsigned short head; unsigned short bodyPalette; unsigned short costumeTop; unsigned short costumeMid; unsigned short costumeBottom; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnStyleChange_0xa46(*(const PACKET_CZ_REQ_STYLE_CHANGE*)&packet);
		}
		break;
	case 0xa48:
		{
			struct { short PacketType; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			m_pc->m_isStylingShopOpen = false;
		}
		break;
	case 0xa4f:
		{
			char* buf = (char*)_malloca(len);
			if (buf == NULL)
				break;
			m_recvQueue->GetData(len, buf);
			m_pc->OnCZ_REQ_RANDOM_COMBINE_ITEM(len, buf);
			_freea(buf);
		}
		break;
	case 0xa6e:
		{
			char* buf = (char*)_malloca(len);
			m_recvQueue->GetData(len, buf);
			OnRodexSend(*(PACKET_CZ_RODEX_SEND*)buf, len);
			_freea(buf);
		}
		break;
	case 0xa70:
		{
			struct { short PacketType; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			m_pc->m_isLapineBoxOpen = false;
		}
		break;
	case 0xab5:
		{
			struct { short PacketType; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			m_pc->m_isLapineUpgradeOpen = false;
		}
		break;
	case 0xa68:
		{
			PACKET_CZ_OPEN_UI packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnOpenUI(packet);
		}
		break;
	case 0xa52:
		{
			PACKET_CZ_CAPTCHA_REGISTER packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnCaptchaRegister(packet);
		}
		break;
	case 0xa54:
		{
			char* buf = (char*)_malloca(len);
			m_recvQueue->GetData(len, buf);
			OnCaptchaUpload((const PACKET_CZ_CAPTCHA_UPLOAD*)buf, len);
			if (buf != NULL)
				_freea(buf);
		}
		break;
	case 0xa56:
		{
			PACKET_CZ_MACRO_REPORTER_REPORT packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			CMacroDetectorMgr::GetObj()->Report(m_pc, packet.AID);
		}
		break;
	case 0xa5a:
		{
			PACKET_CZ_MACRO_DETECTOR_IMAGE_RECEIVED packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			CMacroDetectorMgr::GetObj()->OnImageReceived(m_pc);
		}
		break;
	case 0xa5c:
		{
			PACKET_CZ_MACRO_DETECTOR_ANSWER packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			CMacroDetectorMgr::GetObj()->OnAnswer(m_pc, packet.answer);
		}
		break;
	case 0xa69:
		{
			PACKET_CZ_CAPTCHA_PREVIEW packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnCaptchaPreview(packet);
		}
		break;
	case 0xa6c:
		{
			PACKET_CZ_PLAYER_AID_IN_RANGE packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnPlayerAIDInRange(packet);
		}
		break;
	case 0xa7c:
		{
			char* buf = (char*)_malloca(len);
			if (buf == NULL)
				break;
			m_recvQueue->GetData(len, buf);
			_freea(buf);
		}
		break;
	case 0xa88:
		{
			struct { short PacketType; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
		}
		break;
	case 0xa7f:
		{
			char* buf = (char*)_malloca(len);
			m_recvQueue->GetData(len, buf);
			OnOpenAssistantVending(buf, len);
			if (buf != NULL)
				_freea(buf);
		}
		break;
	case 0xa8c:
		{
			struct { short PacketType; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			StoreAssistant::CancelVending(m_pc);
		}
		break;
	case 0xa80:
		{
			struct { short PacketType; unsigned long AID; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			StoreAssistant::ReqDismiss(m_pc, packet.AID);
		}
		break;
	case 0xa92:
		{
			char* buf = (char*)_malloca(len);
			m_recvQueue->GetData(len, buf);
			OnOpenAssistantBuying(buf, len);
			if (buf != NULL)
				_freea(buf);
		}
		break;
	case 0xa94:
		{
			struct { short PacketType; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			StoreAssistant::CancelBuying(m_pc);
		}
		break;
	case 0xaa1:
		{
			PACKET_CZ_REFINING_ADD_ITEM packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnRefiningAddItem(packet);
		}
		break;
	case 0xaa3:
		{
			PACKET_CZ_REFINING packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnRefining(packet);
		}
		break;
	case 0xaa4:
		{
			struct { short PacketType; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnCloseRefining();
		}
		break;
	case 0xa97:
		{
			SWAP_EQUIP_ADD_PACKET packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnSwapEquipAdd(packet);
		}
		break;
	case 0xa99:
		{
			struct { short PacketType; unsigned short index; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			m_pc->m_pcitemInventoryMgr.RemoveSwapEquip(packet.index);
		}
		break;
	case 0xa9c:
		{
			struct { short PacketType; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnSwapAllEquip();
		}
		break;
	case 0xaae:
		{
			struct { short PacketType; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
		}
		break;
	case 0xaaf:
		{
			struct { short PacketType; int a; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnPacketAAF((const char*)&packet);
		}
		break;
	case 0xa49:
		{
			PACKET_CZ_PRIVATE_AIRPLANE packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnPrivateAirplane(packet);
		}
		break;
	case 0xab6:
		{
			char* buf = (char*)_malloca(len);
			if (buf == NULL)
				break;
			m_recvQueue->GetData(len, buf);
			m_pc->OnLapineUpgrade(len, buf);
			_freea(buf);
		}
		break;
	case 0xaba:
		{
			struct { short PacketType; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
		}
		break;
	case 0xac0:
		{
			PACKET_CZ_RODEX_LIST packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnRodexOpen(packet);
		}
		break;
	case 0xac1:
		{
			PACKET_CZ_RODEX_LIST packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnRodexRequestList(packet);
		}
		break;
	case 0xace:
		{
			struct { short PacketType; unsigned short index; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			m_pc->m_pcitemInventoryMgr.SwapEquip(packet.index);
		}
		break;
	case 0xad5:
		{
			char packet[2];
			m_recvQueue->GetData(2, packet);
		}
		break;
	case 0xad7:
		{
			struct { short PacketType; int a; short b; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
		}
		break;
	case 0xad8:
		{
			struct { short PacketType; int a; short b; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
		}
		break;
	case 0xae6:
		{
			struct { short PacketType; int a; int b; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
		}
		break;
	case 0xae8:
		{
			struct { short PacketType; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnTakeOffCosplay();
		}
		break;
	case 0xaee:
		{
			struct { short PacketType; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnPacketAEE((const char*)&packet);
		}
		break;
	case 0xaef:
		{
			struct { short PacketType; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnCheckAttendance();
		}
		break;
	case 0xaf8:
		{
			struct { short PacketType; __int64 a; unsigned char b; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
		}
		break;
	case 0xaf9:
		{
			PACKET_CZ_DISMISS_ASSISTANT_GM packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnDismissAssistantGM(packet);
		}
		break;
	case 0xafc:
		{
			PACKET_CZ_REQ_STYLE_CHANGE packet;
			SecureZeroMemory(&packet, sizeof(packet));
			m_recvQueue->GetData(len, (char*)&packet);
			OnStyleChange(packet);
		}
		break;
	case 0xb0f:
		{
			char* buf = (char*)_malloca(len);
			if (buf == NULL)
				break;
			m_recvQueue->GetData(len, buf);
			_freea(buf);
		}
		break;
	case 0xb10:
		{
			struct { short PacketType; int a; int b; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
		}
		break;
	case 0xb11:
		{
			struct { short PacketType; short a; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
		}
		break;
	case 0xb12:
		{
			struct { short PacketType; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
		}
		break;
	case 0xb14:
		{
			struct { short PacketType; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnAskExtendBodyItemSize(packet.PacketType);
		}
		break;
	case 0xb16:
		{
			struct { short PacketType; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnCZ_REQ_EXTEND_BODYITEM_SIZE(packet.PacketType);
		}
		break;
	case 0xb19:
		{
			struct { short PacketType; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
			OnCloseExtendBodyItemSize(packet.PacketType);
		}
		break;
	case 0xb1c:
		{
			struct { short PacketType; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
		}
		break;
	case 0xb23:
		{
			struct { short PacketType; int a; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
		}
		break;
	case 0xb24:
		{
			struct { short PacketType; int a; } packet = { 0 };
			m_recvQueue->GetData(6, (char*)&packet);
		}
		break;
	case 0xb28:
		{
			struct { short PacketType; unsigned char a; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
		}
		break;
	case 0xb2c:
		{
			struct { short PacketType; unsigned char a; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
		}
		break;
	case 0xb34:
		{
			struct { short PacketType; int a[12]; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
		}
		break;
	case 0xb35:
		{
			struct { short PacketType; unsigned char a; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
		}
		break;
	case 0xb46:
		OnGuildEmblemVersion();
		break;
	case 0xb48:
		{
			struct { short PacketType; int a; int b; int c; int d; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
		}
		break;
	case 0xb4a:
		{
			struct { short PacketType; int a; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
		}
		break;
	case 0xb4c:
		{
			struct { short PacketType; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
		}
		break;
	case 0xb4f:
		{
			struct { short PacketType; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
		}
		break;
	case 0xb51:
		{
			struct { short PacketType; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
		}
		break;
	case 0xb53:
		{
			struct { short PacketType; short a; int b[12]; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
		}
		break;
	case 0xb57:
		{
			char* buf = (char*)_malloca(len);
			if (buf == NULL)
				break;
			m_recvQueue->GetData(len, buf);
			_freea(buf);
		}
		break;
	case 0xb58:
		{
			struct { short PacketType; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
		}
		break;
	case 0xb59:
		{
			struct { short PacketType; short a; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
		}
		break;
	case 0xb5b:
		{
			struct { short PacketType; int a; int b; int c; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
		}
		break;
	case 0xb5c:
		{
			struct { short PacketType; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
		}
		break;
	case 0xb66:
		{
			struct { short PacketType; int a; int b; int c; int d; int e; int f; } packet = { 0 };
			m_recvQueue->GetData(len, (char*)&packet);
		}
		break;
	case HEADER_CZ_BLACKSMITH_RANK:
	case HEADER_CZ_ALCHEMIST_RANK:
	case HEADER_CZ_TAEKWON_RANK:
	case HEADER_CZ_KILLER_RANK:
	case 0xa2a:
		break;
	case HEADER_CONNECTION_CLOSED:
		{
			PACKET_XX_2911 packet2911;
			m_recvQueue->GetData(4, (char*)&packet2911);
			return packet2911.value;
		}
	default:
		g_UserBlockMgr.AddR2(CUserBlock::TYPE_WARNNING, CUserBlock::REASON_UNKNOWN_PACKET, m_pc->GetAccountID(), CGVar::GetObj()->GetUserBlockUnknownPacket());
		m_recvQueue->Reset();
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x1bb7, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x1bb8, "Not Header %d AID : %d", header, m_pc->GetAccountID());
		return 0;
	}
	return -1;
}
#pragma pack(pop)

// OFFSET: 0x00518D1A
// FUNCTION: fn_06027
void CPCPacketHandler::OnChat(const PACKET_CZ_REQUEST_CHAT* in_pPacket)
{
	char buf[8 + 0x169];
	int chatLen = in_pPacket->PacketLength;
	if (in_pPacket->PacketLength <= 4 || in_pPacket->PacketLength > 0x169)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x1c2f, "chat length invalid(%d)", chatLen);
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x1c30, 4, timeGetTime());
		return;
	}
	const char *msg = (const char *)in_pPacket + 4;
	int textLen = chatLen - 4;
	if (m_pc == 0)
		return;
	if (m_pc->IsItPossible(0x26) != 0)
	{
		m_pc->SendZCMsg(MSI_NO_CHATTING);
		return;
	}
	if (m_pc->GetInstantVar((CInstantVar::enumVAR)0x1a) > 0)
		return;
	if (m_pc->IsBadGuy() != 0)
		return;
	if (m_pc->GetEffective(EFST_CRYSTAL, 0) != 0)
		return;
	int nameLen = strlen(m_pc->m_characterInfo.characterName);
	if (textLen <= nameLen)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x1c47, "Name Length Invalid len(%d) nameLen(%d)", textLen, nameLen);
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x1c48, 4, timeGetTime());
		return;
	}
	if (strncmp(m_pc->m_characterInfo.characterName, msg, nameLen) != 0)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x1c4d, "not matched packet and character name");
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x1c4e, 4, timeGetTime());
		return;
	}
	memcpy_s(buf + 8, 0x169, msg, textLen);
	struct HEADER4 { unsigned short PacketType; unsigned short PacketLength; };
	struct HEADER8 { unsigned short PacketType; unsigned short PacketLength; unsigned long AID; };
	HEADER4 *self = (HEADER4 *)(buf + 4);
	self->PacketType = HEADER_ZC_NOTIFY_PLAYERCHAT;
	self->PacketLength = textLen + 4;
	m_pc->Send(self->PacketLength, (char *)self);
	HEADER8 *notify = (HEADER8 *)buf;
	notify->PacketType = HEADER_ZC_NOTIFY_CHAT;
	notify->AID = m_pc->m_pcClientUpdater.GetAccountID();
	notify->PacketLength = textLen + 8;
	CRoom *room = g_roomMgr.SearchRoom(m_pc->GetRoomID());
	if (room != 0)
	{
		room->BroadCast(notify->PacketLength, buf, m_pc->GetAccountID());
		return;
	}
	std::vector<ClientCache *> &list = m_pc->m_neighborCache.GetListPoint();
	for (std::vector<ClientCache *>::iterator it = list.begin(); it != list.end(); ++it)
	{
		CPC *pc = g_characterMgr.FindCharacterByIndex((*it)->AID, 0);
		if (pc != 0 && m_pc->m_pcClientUpdater.IsMyArea(pc, 9) != 0)
		{
			const int roomID = pc->GetRoomID();
			if (m_pc->GetRoomID() == roomID)
				g_characterMgr.SendMsg(m_pc, pc, CM_CHAT, notify->PacketLength, (int)buf, 0, MSGpar::CVar());
		}
	}
}

// ---- OnChatParty (draft: 1)
// OFFSET: 0x00514AB8
// FUNCTION: fn_05959
void CPCPacketHandler::OnChatParty(const char* in_pPacket)  // 0x514ab8
{
#pragma pack(push, 1)
	struct PACKET_ZI_CHAT_PARTY7 { short PacketType; unsigned short PacketLength; unsigned long AID; unsigned long groupID; char text[1]; };
#pragma pack(pop)
	if (m_pc->IsItPossible(0x26) != 0)
	{
		m_pc->SendZCMsg(MSI_NO_CHATTING);
		return;
	}
	if (m_pc->IsBadGuy() != 0 || m_pc->m_characterInfo.GroupID == 0)
		return;
	const int textLen = *(const unsigned short*)(in_pPacket + 2) - 4;
	const char* const text = in_pPacket + 4;
	if (textLen > 361)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 7316, 4, timeGetTime());
		return;
	}
	const int size = textLen + 12;
	PACKET_ZI_CHAT_PARTY7* packet = (PACKET_ZI_CHAT_PARTY7*)_malloca(size);
	if (packet == NULL)
		return;
	packet->PacketType = HEADER_ZI_CHAT_PARTY;
	packet->PacketLength = (unsigned short)size;
	packet->AID = m_pc->GetAccountID();
	packet->groupID = m_pc->m_characterInfo.GroupID;
	memcpy_s(packet->text, textLen, text, textLen);
	g_characterMgr.SendToIServer(packet->PacketLength, (char*)packet);
	_freea(packet);
}

// ---- OnEnter (written)
// OFFSET: 0x00519814
// FUNCTION: fn_06043
void CPCPacketHandler::OnEnter(unsigned long in_AID, unsigned long in_GID, int in_AuthCode, unsigned long in_ClientTime, unsigned char in_Sex)
{
	if (g_characterMgr.SearchPCFromIndexInfo(in_AID) != 0)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 7481, "try duplicate login AID: %d, %d", in_AID, m_pc->GetErrorCount());
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 7482, 4, timeGetTime());
	}
	else if (in_AID <= 100000 || in_GID <= 100000)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 7488, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 7489, "PC Index Valid (AID:%d <= 100000) or (newGID:%d <= 100000)", in_AID, in_GID);
	}
	else
	{
		m_pc->m_characterTimeInfo.connectedTime = timeGetTime();
		m_pc->m_characterTimeInfo.clientLocalConnectTime = in_ClientTime;
		m_pc->m_characterInfo.sex = in_Sex;
		m_pc->m_pcClientUpdater.SetAccountID(in_AID);
		m_pc->m_pcClientUpdater.SetCharacterID(in_GID);
		m_pc->m_pcClientUpdater.SetAuthCode(in_AuthCode);
		m_pc->SetMapLoadingFlag(1);
		m_pc->m_isEntering = true;  // 0x5198fc
		g_characterMgr.AddPCToIndexInfo(m_pc);
#pragma pack(push, 1)
		struct { short PacketType; unsigned long AID; unsigned long GID; int AuthCode; } enter;
#pragma pack(pop)
		enter.PacketType = HEADER_ZH_LOGON2RD;
		enter.AID = in_AID;
		enter.GID = in_GID;
		enter.AuthCode = in_AuthCode;
		g_characterMgr.SendToHServer(sizeof(enter), (char*)&enter);
	}
}

// ---- OnMove (draft: 2)
// OFFSET: 0x0051B074
// FUNCTION: fn_06068
void CPCPacketHandler::OnMove(PACKET_CZ_REQUEST_MOVE *packet)
{
	PACKET_ZC_NOTIFY_PLAYERMOVE reply;
	int y0;
	int x0;
	int sy0;
	int sx0;
	if (m_pc->m_isValid == 0)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 7737, "OnMove Error");
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 7738, 4, timeGetTime());
		return;
	}
	if (m_pc->IsMovable() == 0)
		return;
	m_pc->m_open_simpleCashShop = false;
	m_pc->m_isTraderOpen = 0;
	if (StartPath(packet->dest, timeGetTime()) == 0)
		return;
	reply.PacketType = HEADER_ZC_NOTIFY_PLAYERMOVE;
	reply.moveStartTime = m_pc->m_pathInfo.m_moveInfo.LastTime;
	TransformFloatPosCellPos(m_pc->m_pathInfo.GetStartPointX(), x0, sx0);
	TransformFloatPosCellPos(m_pc->m_pathInfo.GetStartPointY(), y0, sy0);
	EncodeSrcDst(x0, y0, m_pc->m_pathInfo.m_moveInfo.dxPos, m_pc->m_pathInfo.m_moveInfo.dyPos, sx0, sy0, reply.MoveData);
	m_pc->Send(12, (char *)&reply);
}


// ---- OnRequestTime
// OFFSET: 0x0051F21E
// FUNCTION: fn_06137
void CPCPacketHandler::OnRequestTime(unsigned long in_ClientTime)
{
	PACKET_ZC_NOTIFY_TIME reply;
	m_pc->m_characterTimeInfo.LastClientTime = in_ClientTime;
	if (SPEEDHACK_DETECTETIME > 0)
	{
		unsigned long diff = abs(m_pc->m_characterTimeInfo.clientLocalConnectTime - m_pc->m_characterTimeInfo.connectedTime - (int)in_ClientTime + (int)timeGetTime());
		if (diff >= SPEEDHACK_DETECTETIME)
		{
			g_characterMgr.SendMsg(NULL, m_pc, CM_NOTIFY_BAN, 3, 0, 0, MSGpar::CVar());
			return;
		}
	}
	if (m_pc->IsSendable() != 0)
	{
		reply.PacketType = HEADER_ZC_NOTIFY_TIME;
		reply.time = timeGetTime();
		m_pc->Send(6, (char *)&reply);
	}
}

// ---- OnActorInit
// OFFSET: 0x00512206
// FUNCTION: fn_05897
void CPCPacketHandler::OnActorInit()
{
	char packet[2];
	m_recvQueue->GetData(2, packet);
	if (m_pc->IsValid() == 0)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x1e8a,
			"must be receive CZ_NOTIFY_ACTORINIT from valid client ");
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x1e8b, 4, timeGetTime());
		return;
	}
	if (m_pc->GetAsyncMonopolyProcessType() != AsyncMonopolyProcess::TYPE_NONE)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x1e91,
			"0000 ************* AID(%d) GID(%d) IsValid(%d) ErrorCnt(%d) DisconnectStep(%d) AsyncMonopolyProcessType(%d)",
			m_pc->GetAccountID(), m_pc->GetCharacterID(), m_pc->IsValid(), m_pc->GetErrorCount(), m_pc->GetDisconnectStep(),
			m_pc->GetAsyncMonopolyProcessType());
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x1e9a, 4, timeGetTime());
		return;
	}
	m_pc->m_AsyncMonopolyProcessPtr = std::tr1::shared_ptr<CAsyncMonopolyProcess>(new(std::nothrow) CAmpOnActorInit(m_pc));
}

// ---- OnReqName
#pragma pack(push, 1)
// OFFSET: 0x0051DE6B
// FUNCTION: fn_06121
void CPCPacketHandler::OnReqName(unsigned long in_AID)
{
	if (m_pc->IsValid() == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x1f30, 4, timeGetTime());
		return;
	}
	CPC *pc = (CPC *)g_characterMgr.FindCharacter(in_AID, 0);
	if (pc == NULL)
	{
		g_characterMgr.SendMsg(m_pc, in_AID, CM_REQ_NAME, 0, 0, 0, MSGpar::CVar());
	}
	else
	{
		if (IsSetting(2) != 0 && pc->IsCrazyKiller() != 0)
		{
			struct { short PacketType; unsigned long AID; unsigned long value; } crazy;
			crazy.PacketType = HEADER_ZC_NOTIFY_CRAZYKILLER;
			crazy.AID = in_AID;
			crazy.value = pc->IsCrazyKiller();
			m_pc->Send(10, (char *)&crazy);
		}
		int guildID = 0;
		pc->GetParameterValue(VAR_GDID, guildID);
		const int titleID = pc->m_characterInfo.titleID;
		if (guildID > 0)
		{
			CGuild* guild = g_ZGuildMgr.SearchGuild(guildID);
			if (guild != NULL)
			{
				PACKET_ZC_ACK_REQNAMEALL_TITLE packet;
				memset(packet.CName, 0, 4 * 24);
				packet.PacketType = 0xa30;
				packet.AID = in_AID;
				packet.titleID = titleID;
				memcpy_s(packet.CName, 24, pc->m_characterInfo.characterName, 24);
				packet.CName[23] = 0;
				memcpy_s(packet.GName, 24, guild->m_guildName, 24);
				packet.GName[23] = 0;
				memcpy_s(packet.PName, 24, pc->m_characterInfo.partyID, 24);
				packet.PName[23] = 0;
				char* posName = guild->GetPosName(guild->GetGuildPosID(pc->GetCharacterID()));
				if (posName != 0)
					memcpy_s(packet.RName, 24, posName, 24);
				packet.RName[23] = 0;
				m_pc->Send(sizeof(packet), (char *)&packet);
				return;
			}
		}
		const int clanID = pc->GetEffective(EFST_CLAN_INFO, 0);
		if (clanID > 0)
		{
			PACKET_ZC_ACK_REQNAMEALL_TITLE packet;
			memset(packet.CName, 0, 4 * 24);
			packet.PacketType = 0xa30;
			packet.AID = in_AID;
			packet.titleID = titleID;
			memcpy_s(packet.CName, 24, pc->m_characterInfo.characterName, 24);
			packet.CName[23] = 0;
			memcpy_s(packet.PName, 24, pc->m_characterInfo.partyID, 24);
			packet.PName[23] = 0;
			const std::string clanName = CClanSystem::GetObj()->GetClanName(clanID);
			memcpy_s(packet.RName, 24, clanName.c_str(), clanName.size());
			packet.RName[23] = 0;
			m_pc->Send(sizeof(packet), (char *)&packet);
			return;
		}
		PACKET_ZC_ACK_REQNAMEALL_TITLE packet;
		memset(packet.CName, 0, 4 * 24);
		packet.PacketType = 0xa30;
		packet.AID = in_AID;
		packet.titleID = titleID;
		memcpy_s(packet.CName, 24, pc->m_characterInfo.characterName, 24);
		packet.CName[23] = 0;
		memcpy_s(packet.PName, 24, pc->m_characterInfo.partyID, 24);
		packet.PName[23] = 0;
		m_pc->Send(sizeof(packet), (char *)&packet);
	}
}
#pragma pack(pop)

// ---- OnWhisper (draft: 1)
// OFFSET: 0x0051869C
// FUNCTION: fn_06017
void CPCPacketHandler::OnWhisper(const char* in_pPacket)
{
#pragma pack(push, 1)
	struct PACKET_ZI_WHISPER02
	{
		short PacketType;
		unsigned short PacketLength;
		unsigned long senderAID;
		unsigned long senderGID;
		char sender[24];
		char receiver[24];
		char senderAccount[24];
	};
#pragma pack(pop)
	const PACKET_CZ_WHISPER* const request = (const PACKET_CZ_WHISPER*)in_pPacket;
	const char* const text = in_pPacket + sizeof(PACKET_CZ_WHISPER);
	if ((unsigned short)request->PacketLength > 0x169)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x2057, 4, timeGetTime());
		return;
	}
	if (m_pc->IsValid() == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x2059, 4, timeGetTime());
		return;
	}
	if (m_pc->IsItPossible(0x26) != 0)
	{
		m_pc->SendZCMsg(MSI_NO_CHATTING);
		return;
	}
	if (m_pc->IsBadGuy())
		return;
	const int textLength = (unsigned short)request->PacketLength - (int)sizeof(PACKET_CZ_WHISPER);
	const int size = sizeof(PACKET_ZI_WHISPER02) + textLength;
	PACKET_ZI_WHISPER02* const packet = (PACKET_ZI_WHISPER02*)_malloca(size);
	if (packet == NULL)
		return;
	packet->PacketType = 0x2ee5;
	packet->PacketLength = (unsigned short)size;
	packet->senderAID = m_pc->GetAccountID();
	packet->senderGID = m_pc->GetCharacterID();
	memcpy_s(packet->sender, sizeof(packet->sender), m_pc->m_characterInfo.characterName, sizeof(packet->sender));
	memcpy_s(packet->receiver, sizeof(packet->receiver), request->receiver, sizeof(packet->receiver));
	_snprintf_s(packet->senderAccount, sizeof(packet->senderAccount), _TRUNCATE, "%s", m_pc->GetAccountName());
	memcpy_s(packet + 1, size - sizeof(PACKET_ZI_WHISPER02), text, textLength);
	CCharacterMgr::GetObj()->SendToIServer(packet->PacketLength, (char*)packet);
	_freea(packet);
}

// ---- OnLocalBroadCast (draft: 1)
// OFFSET: 0x0051A591
// FUNCTION: fn_06057
void CPCPacketHandler::OnLocalBroadCast(int len)
{
	char packet[256];
	if (len < 1 || len > 200)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x2100, 4, timeGetTime());
		return;
	}
	m_recvQueue->GetData(len, packet);
	if (m_pc->m_isValid == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x2108, 4, timeGetTime());
		return;
	}
	if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), 0) == 0)
		return;
	if (m_pc->m_mapRes == 0)
		return;
	int header = HEADER_ZC_BROADCAST;
	memcpy_s(packet, sizeof(packet), &header, 2);
	m_pc->m_mapRes->Send(len, packet, 0, 0);
}

// ---- OnBroadCast (draft: 1)
// OFFSET: 0x0051284D
// FUNCTION: fn_05903
void CPCPacketHandler::OnBroadCast(int len)
{
	if (len < 1 || len > 200)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x2119, 4, timeGetTime());
		return;
	}
	char packet[256] = { 0 };
	m_recvQueue->GetData(len, packet);
	if (m_pc->m_isValid == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x2121, 4, timeGetTime());
		return;
	}
	if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), 1) == 0)
		return;
	int header = HEADER_ZI_BROADCAST;
	memcpy_s(packet, sizeof(packet), &header, 2);
	g_characterMgr.SendToIServer(len, packet);
}

// ---- OnChangeDir (draft: 1)
// OFFSET: 0x005189A4
// FUNCTION: fn_06023
void CPCPacketHandler::OnChangeDir(short in_HeadDir, unsigned char in_Dir)
{
	char reply[9];
	if (m_pc->m_isValid == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x2141, 4, timeGetTime());
		return;
	}
	if (m_pc->GetEffective(EFST_NOACTION_WAIT, 0) != 0 || m_pc->GetEffective(EFST_BLOCKING_PLAY, 0) != 0)
		return;
	if (in_HeadDir != 0 && in_HeadDir != 1 && in_HeadDir != 2)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x2154, 4, timeGetTime());
		return;
	}
	*(short *)reply = HEADER_ZC_CHANGE_DIRECTION;
	*(unsigned long *)(reply + 2) = m_pc->m_pcClientUpdater.GetAccountID();
	*(short *)(reply + 6) = in_HeadDir;
	reply[8] = in_Dir;
	m_pc->m_characterInfo.headDir = in_HeadDir;
	m_pc->m_pathInfo.m_moveInfo.dir = in_Dir;
	m_pc->MultiCast(reply, 9);
}

// ---- OnDisconnectCharacter (draft: 1)
// OFFSET: 0x00519687
// FUNCTION: fn_06041
void CPCPacketHandler::OnDisconnectCharacter()
{
#pragma pack(push, 1)
	struct { short PacketType; unsigned long AID; } packet;
#pragma pack(pop)
	struct { short PacketType; unsigned char result; } reply;
	m_recvQueue->GetData(6, (char *)&packet);
	if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), 2) != 0)
	{
		if (m_pc->m_isValid == 0)
		{
			Trace("AE:OnDisconnectCharacter pc invalid\n");
			m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x2162, 4, timeGetTime());
			return;
		}
		reply.PacketType = HEADER_ZC_ACK_DISCONNECT_CHARACTER;
		CCharacter *target = g_characterMgr.FindCharacter(packet.AID, 0);
		if (target != 0)
		{
			struct { short PacketType; unsigned char ErrorCode; } kick;
			kick.PacketType = HEADER_SC_NOTIFY_BAN;
			kick.ErrorCode = 0xf;
			((CPC *)target)->Send(3, (char *)&kick);
			reply.result = 1;
			Trace("AE:PACKET_ZC_ACK_DISCONNECT_CHARACTER\n");
			target->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x2173, 4, timeGetTime());
		}
		else
			reply.result = 0;
		m_pc->Send(3, (char *)&reply);
	}
}

// ---- OnDisconnectAllCharacter (draft: 1)
// OFFSET: 0x005195C9
// FUNCTION: fn_06040
void CPCPacketHandler::OnDisconnectAllCharacter()
{
	short packet;
	struct { short PacketType; } request;
	m_recvQueue->GetData(2, (char *)&packet);
	if (m_pc->m_isValid == 0)
	{
		Trace("AE:DisconnectAllCharacter\n");
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 8577, 4, timeGetTime());
		return;
	}
	if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), 3) != 0)
	{
		g_errorLogs.MoveLogFmt("Killall ZSID:%d character: %s", g_serverInfo.GetLocalServerID(), m_pc->m_characterInfo.characterName);
		request.PacketType = HEADER_ZI_DISCONNECT_ALL;
		g_characterMgr.SendToIServer(2, (char *)&request);
	}
}

// ---- OnReqAct2
// OFFSET: 0x0051BEAC
// FUNCTION: fn_06090
void CPCPacketHandler::OnReqAct2(unsigned long in_targetGID, unsigned char in_action, bool in_fromQueue)
{
	if (m_pc->IsValid() == 0)
		return;
	if (m_pc->GetState() == CHARACTER_STATE_DEAD)
		return;
	if (m_pc->GetEffective(EFST_WUGDASH, 0) != 0)
		return;
	PACKET_ZC_NOTIFY_ACT3 act = {0};
	int isSend = 0;
	act.PacketType = HEADER_ZC_NOTIFY_ACT3;
	act.GID = m_pc->GetAccountID();
	act.targetGID = in_targetGID;
	act.action = in_action;
	switch (in_action)
	{
	case 7:
		if (in_fromQueue && m_pc->GetTargetAID() == in_targetGID)
			return;
		act.action = ACTION_ATTACK;
		// no break: the base passes the request's action (7), not the packet's 0
	case 0:
		m_pc->ProcessActionAttack(&act, in_action);
		return;
	case 2:
		if (!m_pc->IsSitable())
			return;
		if (!g_skillTypeInfoMgr.SendMsg(m_pc, SKID_NV_BASIC, SM_REQ_SIT, m_pc->m_pcSkill.GetSkillLevel(SKID_NV_BASIC, 0), 0, 0, MSGpar::CVar()) && 0 == m_pc->m_pcSkill.GetSkillLevel(SKID_SU_BASIC_SKILL, 0))
		{
			m_pc->SkillUseAck(SKID_NV_BASIC, 2, false, 0);
			return;
		}
		if (m_pc->GetState() != CHARACTER_STATE_MOVE)
		{
			m_pc->SetState(6);
			act.startTime = timeGetTime();
			isSend = 1;
		}
		m_pc->CancelLockOnMode();
		break;
	case 3:
		if (!m_pc->IsSitable())
			return;
		if (!g_skillTypeInfoMgr.SendMsg(m_pc, SKID_NV_BASIC, SM_REQ_SIT, m_pc->m_pcSkill.GetSkillLevel(SKID_NV_BASIC, 0), 0, 0, MSGpar::CVar()) && 0 == m_pc->m_pcSkill.GetSkillLevel(SKID_SU_BASIC_SKILL, 0))
		{
			m_pc->SkillUseAck(SKID_NV_BASIC, 2, false, 0);
			return;
		}
		if (m_pc->GetState() != CHARACTER_STATE_MOVE)
		{
			m_pc->SetState(1);
			act.startTime = timeGetTime();
			isSend = 1;
		}
		if (m_pc->GetEffective(EFST_TENSIONRELAX, 0))
			m_pc->ResetEffective(EFST_TENSIONRELAX, 0);
		break;
	default:
		return;
	}
	if (isSend)
	{
		m_pc->Send(0x22, (char *)&act);
		m_pc->MultiCast((char *)&act, 0x22);
	}
}

// ---- OnReqAct1 (NOT IN DRAFT)
// OFFSET: 0x0051BE61
// FUNCTION: fn_06089
void CPCPacketHandler::OnReqAct1(int in_Length, char* in_pBuf)
{
	PACKET_CZ_REQUEST_ACT packet;
	if (in_pBuf == 0)
		m_recvQueue->GetData(7, (char*)&packet);
	else
		memcpy_s(&packet, 7, in_pBuf, 7);
	OnReqAct2(packet.targetGID, packet.action, in_pBuf == 0);
}

// ---- OnThrowItem (draft: 1)
// 0x520dde: an amount below 0 counts as an error
// OFFSET: 0x00520DDE
// FUNCTION: fn_06158
void CPCPacketHandler::OnThrowItem(unsigned short in_Index, short in_Count)
{
	if (in_Count < 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x227b, 4, timeGetTime());
		return;
	}
	if (m_pc->m_isValid == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x2281, 4, timeGetTime());
		return;
	}
	Request request;
	request.par1 = in_Index;
	request.par2 = in_Count;
	request.SetID(14);
	m_pc->OnDispatchClientRequest(&request);
}

// ---- OnUseItem2
// ASB7: 0x523bf3, name ours; ASB6 has it inside OnUseItem2 (0x4c04db)
// OFFSET: 0x00523BF3
// FUNCTION: fn_06185
static void SendPacket_ZC_USE_ITEM_ACK2(CPC* in_pPC, const bool in_result, const unsigned short in_index, const ITEMID in_ITID,
	const short in_count)
{
#pragma pack(push, 1)
	struct { short PacketType; unsigned short index; ITEMID ITID; unsigned long AID; short count; bool result; } ack;  // PACKET_ZC_USE_ITEM_ACK2
#pragma pack(pop)
	ack.PacketType = HEADER_ZC_USE_ITEM_ACK2;
	ack.index = in_index;
	ack.AID = in_pPC->GetAccountID();
	ack.count = in_count;
	ack.result = in_result;
	ack.ITID = in_ITID;
	in_pPC->Send(sizeof(ack), (char*)&ack);
}

// OFFSET: 0x00521611
// FUNCTION: fn_06162
// OFFSET: 0x00521611
// FUNCTION: fn_06162
void CPCPacketHandler::OnUseItem2(unsigned short in_index, unsigned long in_AID)
{
	Request request;
	if (m_pc->m_isValid == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x22bd, 4, timeGetTime());
		return;
	}
	if (m_pc->IsMailWriting() || m_pc->GetAsyncMonopolyProcessType() == 4 || m_pc->m_isLapineBoxOpen || m_pc->m_isTraderOpen != 0)
		return;
	if (m_pc->GetEffective(EFST_NOACTION_WAIT, 0) != 0)
		return;
	if (g_SimpleCashShop == 1 && m_pc->m_open_simpleCashShop == 1)
		return;
	if (m_pc->GetEffective(EFST_OPEN_NPC_MARKET, 0) != 0 || m_pc->GetAsyncMonopolyProcessType() == 3)
		return;
	if (m_pc->m_isGuildStoreOpen == true || m_pc->m_isStylingShopOpen == true || m_pc->m_isLapineBoxOpen == true)
		return;
	if (m_pc->GetEffective(EFST_BERSERK, 0) > 0)
		return;
	if (m_pc->GetEffective(EFST_CRYSTAL, 0) != 0)
		return;
	if (m_pc->GetEffective(EFST_DA_EDARKNESS, 0) != 0)
		return;
	if (m_pc->m_isProgress)
	{
		m_pc->OnStopedProgress();
		SendPacket_ZC_USE_ITEM_ACK2(m_pc, false, in_index, 0, 0);
		return;
	}
	request.SetID(15);
	request.par1 = in_index;
	request.par2 = in_AID;
	m_pc->OnDispatchClientRequest(&request);
	if (m_pc->GetEffective(EFST_TENSIONRELAX, 0) != 0)
		m_pc->ResetEffective(EFST_TENSIONRELAX, 0);
}

// ---- OnUseItem
// OFFSET: 0x005217A8
// FUNCTION: fn_06163
void CPCPacketHandler::OnUseItem(int)
{
	PACKET_CZ_USE_ITEM packet;
	if (m_pc->m_isValid == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 9006, 4, timeGetTime());
		return;
	}
	m_recvQueue->GetData(8, (char *)&packet);
	OnUseItem2(packet.index, packet.AID);
}

// ---- OnWearEquip
#pragma pack(push, 1)
// OFFSET: 0x00522C70
// FUNCTION: fn_06168
void CPCPacketHandler::OnWearEquip()
{
	PACKET_CZ_REQ_WEAR_EQUIP packet = { 0 };
	m_recvQueue->GetData(sizeof(packet), (char *)&packet);
	m_pc->WearEquip(packet.index, packet.wearLocation);
}
#pragma pack(pop)

// ---- OnTakeOffEquip
#pragma pack(push, 1)
// OFFSET: 0x00520CB7
// FUNCTION: fn_06157
void CPCPacketHandler::OnTakeOffEquip()
{
	PACKET_CZ_REQ_TAKEOFF_EQUIP packet;
	Request request;
	m_recvQueue->GetData(4, (char *)&packet);
	if (m_pc->m_isValid == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 9183, 4, timeGetTime());
		return;
	}
	if (m_pc->GetState() == CHARACTER_STATE_DEAD)
		return;
	if (m_pc->m_fvarb_WearTakeOff_Forbid())
	{
		struct { short PacketType; unsigned short index; unsigned long wearLocation; unsigned char result; } reply = {0};
		reply.PacketType = HEADER_ZC_ACK_TAKEOFF_EQUIP_V5;
		reply.index = packet.index;
		reply.result = 1;
		m_pc->Send(9, (char *)&reply);
		return;
	}
	if (m_pc->IsItemMovable() == 0)
		return;
	if (m_pc->m_exchangeItemInfo.AID == 0 && m_pc->GetEffective(EFST_PYROCLASTIC, 0) == 0)
	{
		request.par1 = packet.index;
		request.SetID(12);
		m_pc->OnDispatchClientRequest(&request);
		if (m_pc->m_pcSkill.m_spellCastingSKID != 0)
		{
			CSkillTypeInfo* skill = g_skillTypeInfoMgr.SearchSkillTypeInfo(m_pc->m_pcSkill.m_spellCastingSKID);
			if (skill != NULL && (skill->GetFlag() & 0x400) != 0)
				m_pc->CancelCasting(1);
		}
		m_pc->CheckWeaponState();
	}
	else
	{
		struct { short PacketType; unsigned short index; unsigned long wearLocation; unsigned char result; } reply = {0};
		reply.PacketType = HEADER_ZC_ACK_TAKEOFF_EQUIP_V5;
		reply.index = packet.index;
		reply.result = 2;
		m_pc->Send(9, (char *)&reply);
	}
}
#pragma pack(pop)

// ---- OnItemExplanationByName (draft: 1)
// OFFSET: 0x0051A417
// FUNCTION: fn_06053
void CPCPacketHandler::OnItemExplanationByName()
{
	m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x2458, 4, timeGetTime());
}


// ---- OnReqNextScript (draft: 1)
// 0x51e26a: no waiting time between two answers here
// OFFSET: 0x0051E26A
// FUNCTION: fn_06123
void CPCPacketHandler::OnReqNextScript(const PACKET_CZ_REQ_NEXT_SCRIPT& in_Packet)
{
	m_pc->m_characterTimeInfo.LastNPCEventAnswerTime = GetTickCount();
	if (m_pc->m_isValid == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x24a0, 4, timeGetTime());
		return;
	}
	if (m_pc->GetState() == CHARACTER_STATE_DEAD)
		return;
	if (SendMsgItemScriptEvent(in_Packet.NAID, CM_PROGRESSBAR, 0, 0, 0) == true)
		return;
	CCharacter* const npc = CCharacterMgr::GetObj()->FindCharacter(in_Packet.NAID, 1);
	if (npc == NULL || m_pc->IsMyArea(npc, 18) == 0 || npc->GetType() != NPC_EVT_TYPE)
		return;
	PACKET_ZN_NPC_INPUT reply;
	reply.PacketType = HEADER_ZN_ANSWER;
	reply.AID = m_pc->GetAccountID();
	reply.npcID = npc->GetAccountID();
	reply.kind = 1;
	reply.value = 1;
	CCharacterMgr::GetObj()->SendToNPCServer(15, (char*)&reply);
}

// ---- OnRestart_QUIT_RESTART
// OFFSET: 0x0051FA9D
// FUNCTION: fn_06143
void CPCPacketHandler::OnRestart_QUIT_RESTART()
{
	if (m_pc->GetState() == CHARACTER_STATE_DEAD && m_pc->GetEffective(EFST_TRICKDEAD, 0) == 0)
		m_pc->m_pcClientUpdater.ReStart(0);
}

// ---- OnRestart_QUIT_EXIT
// OFFSET: 0x0051F45B
// FUNCTION: fn_06140
void CPCPacketHandler::OnRestart_QUIT_EXIT()
{
	if (m_pc->IsDisconnectable() == 0)
	{
		struct { short PacketType; short errorCode; } ack;
		ack.PacketType = HEADER_ZC_ACK_REQ_DISCONNECT;
		ack.errorCode = 1;
		m_pc->Send(4, (char *)&ack);
		return;
	}
	if (m_pc->GetEffective(EFST_NOACTION_WAIT, 0) != 0)
		return;
	PACKET_ZC_NOTIFY_VANISH vanish;
	vanish.PacketType = HEADER_ZC_NOTIFY_VANISH;
	vanish.GID = m_pc->m_pcClientUpdater.GetAccountID();
	vanish.type = 2;
	m_pc->MultiCast((char *)&vanish, 7 , 25);
	m_pc->m_pcClientUpdater.RemoveSectionMgr();
	if (m_pc->GetState() == CHARACTER_STATE_DEAD && m_pc->GetEffective(EFST_TRICKDEAD, 0) == 0)
	{
		memcpy_s(m_pc->m_characterInfo.mapName, 16, m_pc->GetRestartMapName(), 16);
		m_pc->m_pathInfo.m_moveInfo.xPos = m_pc->m_characterInfo.sxPos;
		m_pc->m_pathInfo.m_moveInfo.yPos = m_pc->m_characterInfo.syPos;
	}
	m_pc->DisableAllCommand();
	m_pc->CancelExchangeItem();
	if (m_pc->GetEffective(EFST_BERSERK, 0) > 0)
		m_pc->m_HPAmount = 100;
	if (!OnRestart_QUIT_EXIT_Part1())
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 9479, 4, timeGetTime());
}

// ---- OnRestart_QUIT_EXIT_Part1
// OFFSET: 0x0051F5A2
// FUNCTION: fn_06141
bool CPCPacketHandler::OnRestart_QUIT_EXIT_Part1()
{
	if (m_pc->m_isValid != 1)
		return false;
	if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), 9) == 0)
		m_pc->ResetEffectState(EFFECTSTATE_SPECIALHIDING);
	m_pc->AsyncSaveGuildStore(true);
	CSaveAllADBWork* cpDBWork = CObjectRecycleMgr<CSaveAllADBWork>::Instance()->Get();
	if (cpDBWork == NULL)
		return false;
	cpDBWork->Init(CSaveAllADBWork::AFTER_ACTION_RESTART_QUIT_EXIT, m_pc->GetAccountID(), m_pc->GetCharacterID());
	m_pc->GetDBInfo(5, cpDBWork->m_CharacterData.m_data);
	memcpy_s(cpDBWork->m_CharacterData.m_characterName, sizeof(cpDBWork->m_CharacterData.m_characterName),
		m_pc->m_characterInfo.characterName, 24);
	m_pc->GetExtendInfo(cpDBWork->m_CharacterData.m_InfoEx2);
	cpDBWork->m_CharacterData.m_bActive = true;
	if (m_pc->m_pcSkill.m_warpInfo.size() != 0)
		cpDBWork->m_WaprpInfoData.SetWarpInfo(m_pc->m_pcSkill.m_warpInfo);
	m_pc->CancelMCStore();
	m_pc->ResetShownNpcs();
	m_pc->m_pcitemInventoryMgr.CancelBuyingStore();
	m_pc->ClearMail();
	m_pc->ClearSearchStoreInfo();
	m_pc->m_pcitemInventoryMgr.GetBodyItemDBFormat(cpDBWork->m_BodyItemData.m_ItemDBFmtBuffer);
	cpDBWork->m_BodyItemData.m_bActive = true;
	m_pc->GetEfstListDBFmt_And_UpdateResetFlag(cpDBWork->m_Effect3rd.m_List, true);
	cpDBWork->m_StateData.m_Length = m_pc->GetStateDBFmt(cpDBWork->m_StateData.m_Data, sizeof(cpDBWork->m_StateData.m_Data));
	cpDBWork->m_StateData.m_bActive = true;
	cpDBWork->m_MercenaryData.m_Owner.m_data = m_pc->m_pcBattle.m_Mercenary;
	cpDBWork->m_MercenaryData.m_Owner.m_bActive = true;
	CNpcMercenary* cpMercenary = m_pc->m_pcBattle.GetMercenary();
	if (cpMercenary != NULL)
	{
		m_pc->m_pcBattle.Mercenary_SaveToProxyDB();
		cpDBWork->m_MercenaryData.m_Character.m_Info = m_pc->m_pcBattle.m_Mercenary.m_ProxyDB.m_Info;
		cpDBWork->m_MercenaryData.m_Character.m_EffectLength = m_pc->m_pcBattle.m_Mercenary.m_ProxyDB.m_EffectLength;
		if (m_pc->m_pcBattle.m_Mercenary.m_ProxyDB.m_EffectLength > 0)
			memcpy_s(cpDBWork->m_MercenaryData.m_Character.m_EffectData,
				sizeof(cpDBWork->m_MercenaryData.m_Character.m_EffectData), m_pc->m_pcBattle.m_Mercenary.m_ProxyDB.m_EffectData, m_pc->m_pcBattle.m_Mercenary.m_ProxyDB.m_EffectLength);
		cpDBWork->m_MercenaryData.m_Character.m_StateLength = m_pc->m_pcBattle.m_Mercenary.m_ProxyDB.m_StateLength;
		if (m_pc->m_pcBattle.m_Mercenary.m_ProxyDB.m_StateLength > 0)
			memcpy_s(cpDBWork->m_MercenaryData.m_Character.m_StateData,
				sizeof(cpDBWork->m_MercenaryData.m_Character.m_StateData), m_pc->m_pcBattle.m_Mercenary.m_ProxyDB.m_StateData, m_pc->m_pcBattle.m_Mercenary.m_ProxyDB.m_StateLength);
		if (cpMercenary->GetEffective(EFST_BERSERK, 0) > 0)
			cpDBWork->m_MercenaryData.m_Character.m_Info.hp = 100;
		cpDBWork->m_MercenaryData.m_Character.m_bActive = true;
	}
	if (m_pc->IsStoreOpen())
	{
		m_pc->GetStoreItemDBFormat(cpDBWork->m_StoreItemData.m_ItemDBFmtBuffer);
		cpDBWork->m_StoreItemData.m_storeNumber = m_pc->m_pcitemInventoryMgr.m_storeItem.GetStoreNumber();
		cpDBWork->m_StoreItemData.m_bActive = true;
	}
	if (m_pc->m_pcitemInventoryMgr.m_cartItem.IsCartOn() != 0)
	{
		m_pc->m_pcitemInventoryMgr.GetCartItemDBFormat(cpDBWork->m_CartItemData.m_ItemDBFmtBuffer);
		cpDBWork->m_CartItemData.m_bActive = true;
	}
	m_pc->m_questEvent.Update_Quest_DB();
	m_pc->m_pcSkill.GetSkill3rdDBFormat(cpDBWork->m_Skill);

	m_pc->m_Elemental.GetSaveData(m_pc, cpDBWork->m_ElementalData);
	CPCBattle& pcBattle = m_pc->m_pcBattle;
	pcBattle.m_Homun.GetHomunDBFmt(pcBattle.GetMyHomun(), cpDBWork->m_HomunData);
	if (m_pc->m_isChangeShortCutKey != 0)  // 0x4c0e69
	{
		cpDBWork->m_ShortCutKeyData.m_bActive = true;
		m_pc->GetShortCutKey(cpDBWork->m_ShortCutKeyData.m_Rotate, cpDBWork->m_ShortCutKeyData.m_Data);
	}
	if (m_pc->m_pcitemInventoryMgr.m_isSwapEquipChanged)
	{
		m_pc->m_pcitemInventoryMgr.GetSwapEquipDBFormat(cpDBWork->m_SwapEquipItemData.m_List);
		cpDBWork->m_SwapEquipItemData.m_bActive = true;
	}
	if (!NAsyncDBMgr::GetObj()->RequestWork(cpDBWork))
	{
		CObjectRecycleMgr<CSaveAllADBWork>::Instance()->Put(cpDBWork);
		return false;
	}
	m_pc->SetEffective(EFST_NOACTION_WAIT, 40000, cpDBWork->GetIdentity(), cpDBWork->GetType(), timeGetTime(), 0);
	return true;
}

// ---- OnRestart_QUIT_EXIT_Part2
#pragma pack(push, 1)
// OFFSET: 0x0051F96A
// FUNCTION: fn_06142
void CPCPacketHandler::OnRestart_QUIT_EXIT_Part2()
{
	struct { short type; unsigned long AID; unsigned long GID; int svr; } charOut;
	struct { short type; unsigned long AID; int slot; } restart;
	charOut.type = 0x2913;
	charOut.AID = m_pc->GetAccountID();
	charOut.GID = m_pc->GetCharacterID();
	charOut.svr = m_pc->m_characterInfo.AuthCode;
	g_characterMgr.SendToHServer(14, (char *)&charOut);
	unsigned long homunID = m_pc->m_pcBattle.GetMyHomunID();
	if (homunID != 0)
		g_characterMgr.SendMsg(m_pc, homunID, CM_SAVE_CHARINFO, m_pc->GetCharacterID(), 0, 0, MSGpar::CVar());  // base: to the homunculus, from the PC
	m_pc->m_pcBattle.RemoveHomun();
	m_pc->m_pcBattle.Mercenary_Release(true);
	m_pc->m_Elemental.Release();
	if (m_pc->IsStoreOpen())
		m_pc->m_pcitemInventoryMgr.m_storeItem.Reset();
	if (m_pc->m_isGuildStoreOpen)
		m_pc->CloseGuildStore(false);
	m_pc->m_pcClientUpdater.m_disconnectType = 2;
	restart.type = 0x2a35;
	restart.AID = m_pc->m_pcClientUpdater.GetAccountID();
	restart.slot = g_characterMgr.GetCurPlayChar() - 1;
	g_characterMgr.SendToHServer(10, (char *)&restart);
}
#pragma pack(pop)

// ---- OnRestart
// OFFSET: 0x0051F3A9
// FUNCTION: fn_06139
void CPCPacketHandler::OnRestart(int)
{
	PACKET_CZ_RESTART packet;
	m_recvQueue->GetData(3, (char *)&packet);
	if (m_pc->m_isValid == 0)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 9820, "On Restart");
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 9821, 4, timeGetTime());
		return;
	}
	if (packet.type == 0)
		OnRestart_QUIT_RESTART();
	else if (packet.type == 1)
	{
		if (m_pc->m_isGuildStoreOpen == true)
			m_pc->SendZCMsg(0xe52);
		else
		OnRestart_QUIT_EXIT();
	}
	else
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 9855, 4, timeGetTime());
}

void SendPacket_ZC_STATUS_CHANGE(CPC* const in_cpPC, unsigned short in_statusID, unsigned char in_value);


// ---- OnStatusChange (draft: 1)
// OFFSET: 0x005204D1
// FUNCTION: fn_06156
void CPCPacketHandler::OnStatusChange(const PACKET_CZ_STATUS_CHANGE& in_packet)
{
	const PACKET_CZ_STATUS_CHANGE& packet = in_packet;
	PACKET_ZC_STATUS_CHANGE_ACK reply;
	// 0x5204d1: several points at a time
	if (m_pc->m_isValid == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x2690, 4, timeGetTime());
		return;
	}
	reply.PacketType = HEADER_ZC_STATUS_CHANGE_ACK;
	reply.statusID = packet.statusID;
	reply.result = 0;
	const std::pair<int, int> raise = m_pc->m_pcClientUpdater.GetStatusRaiseCost(packet.statusID, packet.changeAmount);
	const int cost = raise.first;
	const int value = raise.second;
	if (cost == 0)
	{
		m_pc->Send(6, (char*)&reply);
		return;
	}
	const CharacterInfo& info = m_pc->m_characterInfo;
	const unsigned long str = info.Str, agi = info.Agi, vit = info.Vit, intel = info.Int, dex = info.Dex, luk = info.Luk;
	int hp = 0;
	int sp = 0;
	m_pc->GetParameterValue(VAR_HP, hp);
	m_pc->GetParameterValue(VAR_SP, sp);
	m_pc->m_characterInfo.jobpoint -= (short)cost;
	reply.result = 1;
	m_pc->m_pcitemInventoryMgr.m_equipedItem.EndAllItemEffects();
	switch (packet.statusID)
	{
	case VAR_STR:
	{
		m_pc->m_characterInfo.Str = (unsigned char)value;
		reply.value = m_pc->m_characterInfo.Str;
		m_pc->m_pcClientUpdater.NotifyParameter(VAR_STR, 0);
		{
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CStatusLogDB"));
			CStatusLogDB* statusLogDB = static_cast<CStatusLogDB*>(logWork.get());
			if (statusLogDB != NULL)
			{
				statusLogDB->SetStatusLog(m_pc, str, agi, vit, intel, dex, luk, m_pc->m_characterInfo.jobpoint);
				CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
		}
		// compared with the cost of all the points together
		const int nextCost = m_pc->m_pcClientUpdater.GetStatusUpgradeCost(VAR_STR);
		if (nextCost != cost)
			SendPacket_ZC_STATUS_CHANGE(m_pc, VAR_STANDARD_STR, (unsigned char)nextCost);
		m_pc->m_pcClientUpdater.NotifyParameter(VAR_MAXWEIGHT, m_pc->GetBodyMaxItemWeight());
		break;
	}
	case VAR_AGI:
	{
		m_pc->m_characterInfo.Agi = (unsigned char)value;
		reply.value = m_pc->m_characterInfo.Agi;
		m_pc->m_pcClientUpdater.NotifyParameter(VAR_AGI, 0);
		{
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CStatusLogDB"));
			if (logWork.get() != NULL)
			{
				CStatusLogDB* statusLogDB = static_cast<CStatusLogDB*>(logWork.get());
				statusLogDB->SetStatusLog(m_pc, str, agi, vit, intel, dex, luk, m_pc->m_characterInfo.jobpoint);
				CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
		}
		// compared with the cost of all the points together
		const int nextCost = m_pc->m_pcClientUpdater.GetStatusUpgradeCost(VAR_AGI);
		if (nextCost != cost)
			SendPacket_ZC_STATUS_CHANGE(m_pc, VAR_STANDARD_AGI, (unsigned char)nextCost);
		break;
	}
	case VAR_VIT:
	{
		m_pc->m_characterInfo.Vit = (unsigned char)value;
		reply.value = m_pc->m_characterInfo.Vit;
		m_pc->m_pcClientUpdater.NotifyParameter(VAR_VIT, 0);
		{
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CStatusLogDB"));
			if (logWork.get() != NULL)
			{
				CStatusLogDB* statusLogDB = static_cast<CStatusLogDB*>(logWork.get());
				statusLogDB->SetStatusLog(m_pc, str, agi, vit, intel, dex, luk, m_pc->m_characterInfo.jobpoint);
				CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
		}
		// compared with the cost of all the points together
		const int nextCost = m_pc->m_pcClientUpdater.GetStatusUpgradeCost(VAR_VIT);
		if (nextCost != cost)
			SendPacket_ZC_STATUS_CHANGE(m_pc, VAR_STANDARD_VIT, (unsigned char)nextCost);
		break;
	}
	case VAR_INT:
	{
		m_pc->m_characterInfo.Int = (unsigned char)value;
		reply.value = m_pc->m_characterInfo.Int;
		m_pc->m_pcClientUpdater.NotifyParameter(VAR_INT, 0);
		{
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CStatusLogDB"));
			if (logWork.get() != NULL)
			{
				CStatusLogDB* statusLogDB = static_cast<CStatusLogDB*>(logWork.get());
				statusLogDB->SetStatusLog(m_pc, str, agi, vit, intel, dex, luk, m_pc->m_characterInfo.jobpoint);
				CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
		}
		// compared with the cost of all the points together
		const int nextCost = m_pc->m_pcClientUpdater.GetStatusUpgradeCost(VAR_INT);
		if (nextCost != cost)
			SendPacket_ZC_STATUS_CHANGE(m_pc, VAR_STANDARD_INT, (unsigned char)nextCost);
		break;
	}
	case VAR_DEX:
	{
		m_pc->m_characterInfo.Dex = (unsigned char)value;
		reply.value = m_pc->m_characterInfo.Dex;
		m_pc->m_pcClientUpdater.NotifyParameter(VAR_DEX, 0);
		{
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CStatusLogDB"));
			if (logWork.get() != NULL)
			{
				CStatusLogDB* statusLogDB = static_cast<CStatusLogDB*>(logWork.get());
				statusLogDB->SetStatusLog(m_pc, str, agi, vit, intel, dex, luk, m_pc->m_characterInfo.jobpoint);
				CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
		}
		// compared with the cost of all the points together
		const int nextCost = m_pc->m_pcClientUpdater.GetStatusUpgradeCost(VAR_DEX);
		if (nextCost != cost)
			SendPacket_ZC_STATUS_CHANGE(m_pc, VAR_STANDARD_DEX, (unsigned char)nextCost);
		break;
	}
	case VAR_LUK:
	{
		m_pc->m_characterInfo.Luk = (unsigned char)value;
		reply.value = m_pc->m_characterInfo.Luk;
		m_pc->m_pcClientUpdater.NotifyParameter(VAR_LUK, 0);
		{
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CStatusLogDB"));
			CStatusLogDB* statusLogDB = static_cast<CStatusLogDB*>(logWork.get());
			if (statusLogDB != NULL)
			{
				statusLogDB->SetStatusLog(m_pc, str, agi, vit, intel, dex, luk, m_pc->m_characterInfo.jobpoint);
				CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
		}
		// compared with the cost of all the points together
		const int nextCost = m_pc->m_pcClientUpdater.GetStatusUpgradeCost(VAR_LUK);
		if (nextCost != cost)
			SendPacket_ZC_STATUS_CHANGE(m_pc, VAR_STANDARD_LUK, (unsigned char)nextCost);
		break;
	}
	}
	CAchievementMgr::GetObj()->Update(m_pc->m_achievementMgr, ACHEVENT_STATUS, 1, packet.statusID, value);
	m_pc->m_pcClientUpdater.NotifyParameter(VAR_POINT, m_pc->m_characterInfo.jobpoint);
	m_pc->m_pcClientUpdater.SetParameterPointValue();
	m_pc->m_pcClientUpdater.NotifyParameter(VAR_VIT, 0);
	switch (packet.statusID)
	{
	case VAR_AGI:
		m_pc->m_pcClientUpdater.NotifyParameter(VAR_AVOIDSUCCESSVALUE, m_pc->GetAvoidableSucPerOnClient());
		break;
	case VAR_VIT:
		m_pc->m_pcClientUpdater.NotifyParameter(VAR_MAXHP, m_pc->GetMaxHP());
		break;
	case VAR_INT:
		m_pc->m_pcClientUpdater.NotifyParameter(VAR_MAXSP, m_pc->GetMaxSP());
		break;
	case VAR_DEX:
		m_pc->m_pcClientUpdater.NotifyParameter(VAR_HITSUCCESSVALUE, m_pc->GetAttSucPercentOnClient());
		break;
	case VAR_LUK:
		m_pc->m_pcClientUpdater.NotifyParameter(VAR_PLUSAVOIDSUCCESSVALUE, m_pc->GetPlusAvoidableSucPerOnClient());
		break;
	}
	m_pc->m_pcitemInventoryMgr.m_equipedItem.StartAllItemEffects();
	// what the highest values took away while the effects were off
	int newHP = 0;
	int newSP = 0;
	m_pc->GetParameterValue(VAR_HP, newHP);
	m_pc->GetParameterValue(VAR_SP, newSP);
	if (hp > newHP)
		m_pc->UpdateParameterValue(VAR_HP, hp - newHP);
	if (sp > newSP)
		m_pc->UpdateParameterValue(VAR_SP, sp - newSP);
	m_pc->Send(6, (char*)&reply);
}


// ---- OnReqEmotion (draft: 1)
// OFFSET: 0x0051CC1E
// FUNCTION: fn_06102
void CPCPacketHandler::OnReqEmotion()
{
	PACKET_CZ_REQ_EMOTION packet;
	PACKET_ZC_EMOTION reply;
	m_recvQueue->GetData(3, (char *)&packet);
	if (m_pc->IsValid() == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 10365, 4, timeGetTime());
		return;
	}
	if (g_skillTypeInfoMgr.SendMsg(m_pc, SKID_NV_BASIC, SM_REQ_EMOTION, m_pc->m_pcSkill.GetSkillLevel(SKID_NV_BASIC, 0), 0, 0, MSGpar::CVar()) == 0 && 0 == m_pc->m_pcSkill.GetSkillLevel(SKID_SU_BASIC_SKILL, 0))
	{
		m_pc->SkillUseAck(SKID_NV_BASIC, 1, false, 0);
		return;
	}
	reply.PacketType = HEADER_ZC_EMOTION;
	reply.GID = m_pc->m_pcClientUpdater.GetAccountID();
	if (packet.type >= 0x3a && packet.type <= 0x3f)
		packet.type = (unsigned char)(GetServerRandom(0, 20000) % 6 + 0x3a);
	reply.type = packet.type;
	m_pc->Send(7, (char *)&reply);
	m_pc->MultiCast((char *)&reply, 7);
}

// ---- OnReqUserCount (draft: 1)
// OFFSET: 0x0051EE5A
// FUNCTION: fn_06132
void CPCPacketHandler::OnReqUserCount()
{
	short packet;
#pragma pack(push, 1)
	struct { short PacketType; unsigned long AID; } reply;
#pragma pack(pop)
	if (g_reqUserCount == 0)
	{
		m_recvQueue->RemoveData(2);
		return;
	}
	m_recvQueue->GetData(2, (char *)&packet);
	if (m_pc->m_isValid == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 10416, 4, timeGetTime());
		return;
	}
	reply.PacketType = HEADER_ZI_REQ_USER_COUNT;
	reply.AID = m_pc->GetAccountID();
	g_characterMgr.SendToIServer(6, (char *)&reply);
}

// ---- OnSelectDealType (draft: 1)
// OFFSET: 0x0051FF95
// FUNCTION: fn_06147
void CPCPacketHandler::OnSelectDealType()
{
	PACKET_CZ_ACK_SELECT_DEALTYPE packet;
	m_recvQueue->GetData(7, (char *)&packet);
	if (m_pc->m_isValid == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 10434, 4, timeGetTime());
		return;
	}
	m_pc->SelectDealType(packet.NAID, packet.type);
}

// ---- OnPurchaseItem (draft: 1)
// OFFSET: 0x0051B78D
// FUNCTION: fn_06082
void CPCPacketHandler::OnPurchaseItem(int size)
{
	PACKET_CZ_PC_PURCHASE_ITEMLIST packet;
	char list[512];
	unsigned short length = (unsigned short)(size - 4);
	if (length < 1 || length > 512)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x28cf, 4, timeGetTime());
		return;
	}
	if (m_pc->m_isValid == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x28d5, 4, timeGetTime());
		return;
	}
	// 0x4c1d2c: the list leaves the queue also when the character can't buy
	m_recvQueue->GetData(4, (char *)&packet);
	m_recvQueue->GetData((short)length, list);
	if (m_pc->IsMailWriting() || m_pc->m_isLapineBoxOpen || m_pc->m_isStylingShopOpen == true)  // 0x51b807
		return;
	if (m_pc->m_isTraderOpen == 0)
		return;
	if (!CheckMap(m_pc->m_lastNPCAID, 1))
		return;
	if (m_pc->GetEffective(EFST_NOACTION_WAIT, 0) > 0)
		return;
	m_pc->PurchaseItem((short)length, list);
	m_pc->ResetEffective(EFST_NOACTION_WAIT, 0);
	m_pc->m_isTraderOpen = 0;
}

// ---- OnCZ_PC_SELL_ITEMLIST
// OFFSET: 0x005144A6
// FUNCTION: fn_05953
void CPCPacketHandler::OnCZ_PC_SELL_ITEMLIST(const PACKET_CZ_PC_SELL_ITEMLIST* const in_pPacket)
{
	unsigned int length = (short)in_pPacket->PacketLength - 4;
	if (length < 4)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x2933, 4, timeGetTime());
		return;
	}
	if (0 != length % sizeof(CZ_SELL_ITEM))
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x2939, 4, timeGetTime());
		return;
	}
	if (m_pc->m_isValid == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x293f, 4, timeGetTime());
		return;
	}
	if (m_pc->IsMailWriting() != false)
		return;
	if (m_pc->m_isLapineBoxOpen != false)
		return;
	if (m_pc->m_isStylingShopOpen == true)
		return;
	if (m_pc->m_isTraderOpen == 0)
		return;
	if (!CheckMap(m_pc->m_lastNPCAID, 1))
		return;
	if (m_pc->GetEffective(EFST_NOACTION_WAIT, 0) > 0)
		return;
	std::vector<CZ_SELL_ITEM> items;
	unsigned int count = length / sizeof(CZ_SELL_ITEM);
	const CZ_SELL_ITEM* list = (const CZ_SELL_ITEM*)(in_pPacket + 1);
	for (unsigned int n = 1; n <= count; ++n)
		items.push_back(*list++);
	m_pc->SellItem(items);
}

// ---- OnSettingWhisperPC (draft: 1)
// OFFSET: 0x00520216
// FUNCTION: fn_06150
void CPCPacketHandler::OnSettingWhisperPC()
{
	PACKET_CZ_SETTING_WHISPER_PC packet;
	PACKET_ZC_ACK_SETTING_WHISPER reply;
	m_recvQueue->GetData(27, (char *)&packet);
	reply.PacketType = HEADER_ZC_SETTING_WHISPER_PC;
	if (packet.type == 0)
	{
		reply.type = 0;
		reply.result = m_pc->AddExWhisperList(packet.name) != 0 ? 0 : 2;
	}
	else
	{
		reply.type = 1;
		reply.result = m_pc->DeleteExWhisperList(packet.name) != 0 ? 0 : 1;
	}
	m_pc->Send(4, (char *)&reply);
}

// ---- OnSettingWhisperState (draft: 1)
// OFFSET: 0x0052028E
// FUNCTION: fn_06151
void CPCPacketHandler::OnSettingWhisperState()
{
	PACKET_CZ_SETTING_WHISPER_STATE packet;
	PACKET_ZC_ACK_SETTING_WHISPER reply;
	m_recvQueue->GetData(3, (char *)&packet);
	if (packet.type == 0)
		m_pc->SettingWhisperState(0);
	else if (packet.type == 1)
		m_pc->SettingWhisperState(1);
	reply.PacketType = HEADER_ZC_SETTING_WHISPER_STATE;
	reply.type = packet.type;
	reply.result = 0;
	m_pc->Send(4, (char *)&reply);
}

// ---- OnReqWhisperList (draft: 1)
// OFFSET: 0x0051EED3
// FUNCTION: fn_06133
void CPCPacketHandler::OnReqWhisperList()
{
	PACKET_CZ_REQ_WHISPER_LIST packet;
	PACKET_ZC_WHISPER_LIST reply;
	char list[512];
	int count;
	m_recvQueue->GetData(2, (char *)&packet);
	m_pc->GetWhisperList(count, list, sizeof(list));
	reply.PacketType = HEADER_ZC_WHISPER_LIST;
	reply.PacketLength = (short)count + 4;
	m_pc->Send(4, (char *)&reply);
	m_pc->Send(count, list);
}

// ---- OnCreateChatRoom (draft: 1)
// OFFSET: 0x0051931B
// FUNCTION: fn_06037
void CPCPacketHandler::OnCreateChatRoom(int len)
{
	PACKET_CZ_CREATE_CHATROOM packet;
	PACKET_ZC_ACK_CREATE_CHATROOM ack;
	unsigned long roomID;
	if (m_pc->GetMapRes() == 0 || m_pc->IsValid() == 0 || (len < 0x10 || len > 0x8f))  // the base takes a title of 1 to 0x80 bytes
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 10718, 4, timeGetTime());
		return;
	}
	char title[0x8a] = {0};
	m_recvQueue->GetData(sizeof(PACKET_CZ_CREATE_CHATROOM), (char *)&packet);
	m_recvQueue->GetData(len - sizeof(PACKET_CZ_CREATE_CHATROOM), title);
	if (CPCFriendClass::CheckNPCAround(m_pc) == true)
	{
		m_pc->SkillUseAck(SKID_NV_BASIC, 3, false, 0x53);
		return;
	}
	if (m_pc->m_lockCounter > 0)
		return;
	if (m_pc->GetRoomID() != 0)
		return;
	if (m_pc->IsBadGuy())
		return;
	if (g_skillTypeInfoMgr.SendMsg(m_pc, SKID_NV_BASIC, SM_REQ_CHATROOM, m_pc->m_pcSkill.GetSkillLevel(SKID_NV_BASIC, 0), 0, 0, MSGpar::CVar()) == 0 && 0 == m_pc->m_pcSkill.GetSkillLevel(SKID_SU_BASIC_SKILL, 0))
	{
		m_pc->SkillUseAck(SKID_NV_BASIC, 3, false, 0);
		return;
	}
	roomID = 0;
	unsigned char result;
	if (packet.type == 0)
		result = g_roomMgr.CreateRoom(title, m_pc->m_characterInfo.characterName, m_pc->GetAccountID(), packet.size, roomID, packet.passwd);
	else
		result = g_roomMgr.CreateRoom(title, m_pc->m_characterInfo.characterName, m_pc->GetAccountID(), packet.size, roomID, "");
	ack.PacketType = HEADER_ZC_ACK_CREATE_CHATROOM;
	ack.result = result;
	m_pc->Send(3, (char *)&ack);
	if (result == 0)
	{
		m_pc->SetRoomID(roomID);
		g_characterMgr.SendMsg(0, m_pc, CM_MULTICAST_ROOM_NEWENTRY, roomID, 0, 0, MSGpar::CVar());
		UpdateAchievement(m_pc, ACHEVENT_CREATE_CHATROOM, 1);  // 0x5194f1
		if (m_pc->IsDeadState() == true)
			UpdateAchievement(m_pc, ACHEVENT_CREATE_CHATROOM_DEAD, 1);
	}
}

// ---- OnReqEnterRoom (draft: 1)
// OFFSET: 0x0051CD2F
// FUNCTION: fn_06104
void CPCPacketHandler::OnReqEnterRoom()
{
	PACKET_CZ_REQ_ENTER_ROOM packet;
	m_recvQueue->GetData(14, (char *)&packet);
	if (m_pc->IsBadGuy() == 0 && m_pc->GetLockCounter() <= 0)
	{
		if (m_pc->GetRoomID() == 0)
		{
			CRoom *room = g_roomMgr.SearchRoom(packet.roomID);
			if (room == 0)
				return;
			CCharacter *owner = g_characterMgr.FindCharacter(room->GetOwner(), 4);
			if (owner == 0)
				return;
			if (m_pc->m_mapRes != ((CPC *)owner)->m_mapRes)
				return;
			unsigned char result = g_roomMgr.EnterRoom(packet.roomID, m_pc->m_characterInfo.characterName, m_pc->GetAccountID(), (char *)packet.passwd);
			if (result == 3)
			{
				m_pc->SetRoomID(packet.roomID);
				g_characterMgr.SendMsg((CCharacter *)0, g_roomMgr.GetOwner(packet.roomID), CM_MULTICAST_ROOM_NEWENTRY, packet.roomID, 0, 0 , MSGpar::CVar());
				if (room->GetSize() == 20)  // 0x51ce21
					room->UpdateFullRoomAchievement();
				return;
			}
			m_pc->SetRoomID(0);
		}
	}
}

// ---- OnChangeChatRoom (draft: 1)
// OFFSET: 0x005188D7
// FUNCTION: fn_06022
void CPCPacketHandler::OnChangeChatRoom(int size)
{
	PACKET_CZ_CHANGE_CHATROOM packet;
	char title[128];
	if (m_pc->m_isValid != 0 && (unsigned int)size <= 143 && (unsigned int)size > 15)
	{
		memset(title, 0, sizeof(title));
		m_recvQueue->GetData(15, (char *)&packet);
		m_recvQueue->GetData(size - 15, title);
		g_roomMgr.UpdateRoom(m_pc->GetRoomID(), m_pc->GetAccountID(), packet.size, packet.type, (char *)packet.passwd, title);
		return;
	}
	m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 10862, 4, timeGetTime());
}

// ---- OnReqChangeRole (draft: 1)
// OFFSET: 0x0051C872
// FUNCTION: fn_06095
void CPCPacketHandler::OnReqChangeRole()
{
	PACKET_CZ_REQ_ROLE_CHANGE packet;
	m_recvQueue->GetData(30, (char *)&packet);
	g_roomMgr.ReqChangeRole(m_pc->GetRoomID(), m_pc->GetAccountID(), packet.name, packet.role);
}

// ---- OnReqExpelMember (draft: 1)
// OFFSET: 0x0051CF5E
// FUNCTION: fn_06107
void CPCPacketHandler::OnReqExpelMember()
{
	PACKET_CZ_REQ_EXPEL_MEMBER packet;
	m_recvQueue->GetData(26, (char *)&packet);
	g_roomMgr.ExpelMember(m_pc->GetRoomID(), m_pc->GetAccountID(), packet.name);
}

// ---- OnExitRoom (draft: 1)
// OFFSET: 0x00519B29
// FUNCTION: fn_06045
void CPCPacketHandler::OnExitRoom()
{
	PACKET_CZ_EXIT_ROOM packet;
	m_recvQueue->GetData(2, (char *)&packet);
	unsigned long roomID = m_pc->GetRoomID();
	if (g_roomMgr.ExitRoom(roomID, m_pc->m_characterInfo.characterName) <= 0)
	{
		m_pc->SetRoomID(0);
		return;
	}
	m_pc->SetRoomID(0);
	g_characterMgr.SendMsg((CCharacter *)0, g_roomMgr.GetOwner(roomID), CM_MULTICAST_ROOM_NEWENTRY, roomID, 0, 0 , MSGpar::CVar());
}

// ---- OnReqExchangeItem (draft: 1)
// OFFSET: 0x0051CE45
// FUNCTION: fn_06105
void CPCPacketHandler::OnReqExchangeItem()
{
	PACKET_CZ_REQ_EXCHANGE_ITEM packet;
	m_recvQueue->GetData(6, (char *)&packet);
	if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), 0x10) != 1)
		m_pc->ReqExchangeItem(packet.AID);
}

// ---- OnAckReqExchangeItem (draft: 1)
// OFFSET: 0x005120CA
// FUNCTION: fn_05894
void CPCPacketHandler::OnAckReqExchangeItem()
{
	PACKET_CZ_ACK_EXCHANGE_ITEM packet;
	m_recvQueue->GetData(3, (char *)&packet);
	if (g_ForeignCode != 1 && m_pc->m_PersonalInfo.isPCBang == 1 && m_pc->m_PersonalInfo.ExpFactor == AEGIS_F7(0.0))
		return;
	if (g_ForeignCode == 2 && m_pc->m_PersonalInfo.isPCBang == 1 && m_pc->m_PersonalInfo.PremiumType == 0)
		return;
	if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), 0x10) != 1)
		m_pc->AckReqExchangeItem(packet.result);
}

// ---- OnAddExchangeItem (draft: 1)
// OFFSET: 0x00512358
// FUNCTION: fn_05898
void CPCPacketHandler::OnAddExchangeItem()
{
	PACKET_CZ_ADD_EXCHANGE_ITEM packet;
	m_recvQueue->GetData(8, (char *)&packet);
	if (packet.count < 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 10971, 4, timeGetTime());
		return;
	}
	m_pc->AddExchangeItem(packet.index, packet.count);
}

// ---- OnConcludeExchangeItem (draft: 1)
void CPCPacketHandler::OnConcludeExchangeItem()
{
	char buf[2];
	m_recvQueue->GetData(2, buf);
	m_pc->ConcludeExchangeItem();
}

// ---- OnCancelExchangeItem (draft: 1)
void CPCPacketHandler::OnCancelExchangeItem()
{
	char buf[2];
	m_recvQueue->GetData(2, buf);
	m_pc->CancelExchangeItem();
}

// ---- OnExecExchangeItem (draft: 1)
bool IsExchangeMoneyInRange(CPC* in_cpPlayer, CPC* in_cpOther);  // PCStuff.cpp
// OFFSET: 0x0051998A
// FUNCTION: fn_06044
void CPCPacketHandler::OnExecExchangeItem()
{
	struct { short PacketType; } packet = {0};
	m_recvQueue->GetData(sizeof(packet), (char *)&packet);
	CPC *other = m_pc->m_neighborCache.FindPC(m_pc->m_exchangeItemInfo.AID);
	if (other == 0
		|| m_pc->m_pcClientUpdater.m_disconnectType == 1 || m_pc->m_pcClientUpdater.m_disconnectType == 2
		|| other->m_pcClientUpdater.m_disconnectType == 1 || other->m_pcClientUpdater.m_disconnectType == 2)
	{
		g_characterMgr.SendMsg(0, m_pc, CM_EXCHANGE_ITEM_CANCEL, 0, 0, 0 , MSGpar::CVar());
		return;
	}
	if (m_pc->IsItemMovable() == 0)
	{
		g_characterMgr.SendMsg(0, m_pc, CM_EXCHANGE_ITEM_CANCEL, 0, 0, 0 , MSGpar::CVar());
		if (other->m_exchangeItemInfo.AID == m_pc->GetAccountID())
			g_characterMgr.SendMsg(0, other, CM_EXCHANGE_ITEM_CANCEL, 0, 0, 0 , MSGpar::CVar());
		return;
	}
	if (m_pc->m_exchangeItemInfo.isConcluded == 0)
		return;
	if (other->m_exchangeItemInfo.isConcluded == 0)
		return;
	if (other->m_exchangeItemInfo.AID != m_pc->GetAccountID())
		return;
	if (other->m_exchangeItemInfo.isPermited != 0)
	{
		m_pc->m_exchangeItemInfo.isPermited = 1;
		if (!IsExchangeMoneyInRange(m_pc, other))
		{
			g_characterMgr.SendMsg(0, m_pc, CM_EXCHANGE_ITEM_CANCEL, 0, 0, 0 , MSGpar::CVar());
			g_characterMgr.SendMsg(0, other, CM_EXCHANGE_ITEM_CANCEL, 0, 0, 0 , MSGpar::CVar());
			return;
		}
		// 0x4c278e: both item logs carry the exchange's number
		const __int64 exchangeID = CUIDGenerator::GetObj()->Get();
		const int high = (int)(exchangeID >> 32);
		const int low = (int)exchangeID;
		g_characterMgr.SendMsg(0, m_pc, CM_EXEC_EXCHANGE_ITEM, other->GetAccountID(), high, low , MSGpar::CVar());
		g_characterMgr.SendMsg(0, other, CM_EXEC_EXCHANGE_ITEM, m_pc->GetAccountID(), high, low , MSGpar::CVar());
	}
	else
	{
		m_pc->m_exchangeItemInfo.isPermited = 1;
	}
}

// ---- OnMoveItemFromBodyToStore (draft: 1)
void CPCPacketHandler::OnMoveItemFromBodyToStore(short in_Index, int in_Count)
{
	m_pc->MoveItem(0, in_Index, in_Count);
}

// ---- OnMoveItemFromStoreToBody (draft: 1)
void CPCPacketHandler::OnMoveItemFromStoreToBody(short in_Index, int in_Count)
{
	m_pc->MoveItem(2, in_Index, in_Count);
}

// ---- OnMoveItemFromBodyToCart (draft: 1)
// OFFSET: 0x0051B1A7
// FUNCTION: fn_06069
void CPCPacketHandler::OnMoveItemFromBodyToCart()
{
	PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_STORE packet;
	m_recvQueue->GetData(8, (char *)&packet);
	if (m_pc->CheckRestraintTrade("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x2b56))
		return;
	if (m_pc->IsItPossible(40) == 0)  // MAPPROPERTY_USECART
		return;
	if (m_pc->GetInstantVar((CInstantVar::enumVAR)0x4e) > 0)
		return;
	if (m_pc->IsEnableCart() == 0)
		return;
	int cartOn = 0;
	m_pc->GetParameterValue(VAR_ISCARTON, cartOn);
	if (cartOn == 0)
		return;
	if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), 0x10) != 1)
		m_pc->MoveItem(1, packet.index, packet.count);
}

// ---- OnMoveItemFromCartToBody (draft: 1)
// OFFSET: 0x0051B292
// FUNCTION: fn_06071
void CPCPacketHandler::OnMoveItemFromCartToBody()
{
	PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_STORE packet;
	m_recvQueue->GetData(8, (char *)&packet);
	if (m_pc->IsItPossible(40) == 0)  // MAPPROPERTY_USECART
		return;
	if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), 0x10) == 1)
		return;
	int cartOn = 0;
	m_pc->GetParameterValue(VAR_ISCARTON, cartOn);
	if (cartOn == 0)
		return;
	m_pc->MoveItem(4, packet.index, packet.count);
}

// ---- OnMoveItemFromStoreToCart (draft: 1)
// OFFSET: 0x0051B374
// FUNCTION: fn_06074
void CPCPacketHandler::OnMoveItemFromStoreToCart()
{
	PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_STORE packet;
	m_recvQueue->GetData(8, (char *)&packet);
	if (m_pc->IsItPossible(40) == 0)  // MAPPROPERTY_USECART
		return;
	if (m_pc->IsEnableCart() != 0)
	{
		if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), 0x10) != 1)
			m_pc->MoveItem(3, packet.index, packet.count);
	}
}

// ---- OnMoveItemFromCartToStore (draft: 1)
// OFFSET: 0x0051B326
// FUNCTION: fn_06072
void CPCPacketHandler::OnMoveItemFromCartToStore()
{
	PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_STORE packet;
	m_recvQueue->GetData(8, (char *)&packet);
	if (m_pc->IsItPossible(40) == 0)  // MAPPROPERTY_USECART
		return;
	m_pc->MoveItem(5, packet.index, packet.count);
}

// ---- OnCloseStore (draft: 1)
// OFFSET: 0x005191C1
// FUNCTION: fn_06033
void CPCPacketHandler::OnCloseStore()
{
	PACKET_CZ_CLOSE_STORE packet;
	PACKET_CZ_CLOSE_STORE reply;
	m_recvQueue->GetData(2, (char *)&packet);
	if (m_pc->GetEffective(EFST_NOACTION_WAIT, 0) != 0)  // 0x5191e1
		return;
	m_pc->m_pcitemInventoryMgr.CloseStore();
	reply.PacketType = HEADER_ZC_CLOSE_STORE;
	m_pc->Send(2, (char *)&reply);
}

// ---- OnMakeGroup (draft: 1)
// OFFSET: 0x0051A7BC
// FUNCTION: fn_06062
void CPCPacketHandler::OnMakeGroup()
{
	PACKET_CZ_MAKE_GROUP packet;
	PACKET_ZI_MAKE_GROUP reply;
	Trace("PACKET_CZ_MAKE_GROUP\n");
	m_recvQueue->GetData(28, (char *)&packet);
	if (g_skillTypeInfoMgr.SendMsg(m_pc, SKID_NV_BASIC, SM_REQ_MAKEPARTY, m_pc->m_pcSkill.GetSkillLevel(SKID_NV_BASIC, 0), 0, 0, MSGpar::CVar()) == 0 && 0 == m_pc->m_pcSkill.GetSkillLevel(SKID_SU_BASIC_SKILL, 0))
	{
		m_pc->SkillUseAck(SKID_NV_BASIC, 4, false, 0);
		return;
	}
	if (m_pc->m_characterInfo.GroupID != 0)
	{
		struct { short PacketType; unsigned char result; } ack;
		ack.PacketType = HEADER_ZC_ACK_MAKE_GROUP;
		ack.result = 2;
		m_pc->Send(3, (char *)&ack);
		return;
	}
	if (m_pc->IsItPossible(0x12) == 1)
	{
		struct { short PacketType; unsigned char result; } ack;
		ack.PacketType = HEADER_ZC_ACK_MAKE_GROUP;
		ack.result = 3;
		m_pc->Send(3, (char *)&ack);
		return;
	}
	if (m_pc->IsItPossible(0x15) == 1)
	{
		struct { short PacketType; unsigned char result; } ack;
		ack.PacketType = HEADER_ZC_ACK_MAKE_GROUP;
		ack.result = 3;
		m_pc->Send(3, (char *)&ack);
		return;
	}
	reply.PacketType = HEADER_ZI_MAKE_GROUP2;
	reply.AID = m_pc->GetAccountID();
	reply.GID = m_pc->m_characterInfo.characterID;
	reply.expOption = packet.expOption;
	reply.itemOption = packet.itemOption;
	memcpy_s(reply.groupName, 24, packet.groupName, 24);
	g_characterMgr.SendToIServer(36, (char *)&reply);
}


// ---- OnReqJoinGroup (draft: 1)
// OFFSET: 0x0051D94F
// FUNCTION: fn_06115
void CPCPacketHandler::OnReqJoinGroup()
{
	PACKET_CZ_REQ_JOIN_GROUP packet;
	PACKET_ZI_GROUP reply;
	m_recvQueue->GetData(6, (char *)&packet);
	reply.PacketType = HEADER_ZI_REQ_JOIN_GROUP;
	reply.par[0] = m_pc->GetAccountID();
	reply.par[1] = packet.AID;
	reply.par[2] = m_pc->m_characterInfo.GroupID;
	g_characterMgr.SendToIServer(14, (char *)&reply);
}

// ---- OnJoinGroup (draft: 1)
// OFFSET: 0x0051A43C
// FUNCTION: fn_06054
void CPCPacketHandler::OnJoinGroup()
{
	PACKET_CZ_JOIN_GROUP packet;
	PACKET_ZI_GROUP reply;
	m_recvQueue->GetData(10, (char *)&packet);
	reply.PacketType = HEADER_ZI_JOIN_GROUP;
	reply.par[0] = m_pc->GetAccountID();
	reply.par[1] = packet.GRID;
	reply.par[2] = packet.answer;
	g_characterMgr.SendToIServer(14, (char *)&reply);
}

// ---- OnCZ_REQ_LEAVE_GROUP (written)
#pragma pack(push, 1)
struct AegisPktLeaveGroupAck
{
	short PacketType;
	unsigned long AID;
	char name[24];
	char result;
};
#pragma pack(pop)

// OFFSET: 0x0051671F
// FUNCTION: fn_05989
void CPCPacketHandler::OnCZ_REQ_LEAVE_GROUP(const PACKET_CZ_REQ_LEAVE_GROUP& in_packet)
{
	if (m_pc->IsItPossible(0x17) == 1)
	{
		AegisPktLeaveGroupAck reply;
		reply.PacketType = HEADER_ZC_DELETE_MEMBER_FROM_GROUP;
		reply.AID = m_pc->GetAccountID();
		memcpy_s(reply.name, 24, m_pc->m_characterInfo.characterName, 24);
		reply.result = 2;
		m_pc->Send(31, (char*)&reply);
	}
	else
	{
		char reply[10];
		*(short*)reply = 0x2927;
		*(unsigned long*)(reply + 2) = m_pc->GetAccountID();
		*(unsigned long*)(reply + 6) = m_pc->GetCharacterID();
		g_characterMgr.SendToIServer(10, reply);
	}
}

// ---- OnReqExpelGroupMember (draft: 1)
// OFFSET: 0x0051CEAB
// FUNCTION: fn_06106
void CPCPacketHandler::OnReqExpelGroupMember()
{
	PACKET_CZ_REQ_EXPEL_GROUP_MEMBER packet;
	PACKET_ZI_EXPEL_GROUP_MEMBER reply;
	m_recvQueue->GetData(30, (char *)&packet);
	if (m_pc->IsItPossible(0x18) == 1)
	{
		AegisPktLeaveGroupAck deny;
		deny.PacketType = HEADER_ZC_DELETE_MEMBER_FROM_GROUP;
		deny.AID = packet.AID;
		memcpy_s(deny.name, 24, packet.characterName, 24);
		deny.result = 3;
		m_pc->Send(31, (char *)&deny);
		return;
	}
	reply.PacketType = HEADER_ZI_REQ_EXPEL_GROUP_MEMBER;
	reply.AID = packet.AID;
	reply.groupID = m_pc->m_characterInfo.GroupID;
	memcpy_s(reply.characterName, 24, packet.characterName, 24);
	g_characterMgr.SendToIServer(34, (char *)&reply);
}

// OFFSET: 0x00511E16
// FUNCTION: fn_05887
bool IsNewSecondJob(int in_PureJob)  // 0x511e16, name ours: star gladiator, soul linker, rebellion and the later ones
{
	switch (in_PureJob)
	{
	case JT_KAGEROU:
	case JT_OBORO:
	case JT_REBELLION:
	case JT_KAGEROU_B:
	case JT_OBORO_B:
	case JT_REBELLION_B:
		return true;
	}
	return false;
}

// OFFSET: 0x00511DE3
// FUNCTION: fn_05886
inline bool IsSecondJob(int job)
{
	const int pureJob = GetPureJob(job);
	if (pureJob >= 7 && pureJob <= 20)
		return true;
	if (pureJob >= JT_STAR && pureJob <= JT_LINKER)
		return true;
	if (pureJob == JT_SUPERNOVICE2)
		return true;
	return IsNewSecondJob(pureJob);
}
#pragma pack(push, 1)
struct PACKET_ZC_MSG_VALUE { short PacketType; short msg; int value; };
#pragma pack(pop)
namespace
{
void SendPACKET_ZC_USESKILL_ACK2(CPC* in_pc, unsigned long in_targetAID, unsigned short in_SKID, int in_property, int in_xPos, int in_yPos, int in_castTime, bool in_isDisposable);
}


// ---- OnUpgradeSkillLevel
// INLINED
static __forceinline void SendMsgValue(CPC* in_pc, short in_msg, int in_value)
{
	PACKET_ZC_MSG_VALUE packet = { HEADER_ZC_MSG_VALUE, in_msg, in_value };
	in_pc->Send(sizeof(packet), (char *)&packet);
}

// INLINED
static __forceinline void SendSkillInfoUpdate(CPC* in_pc)
{
	PACKET_ZC_SKILLINFO_UPDATE packet;
	packet.upgradable = false;
	packet.PacketType = HEADER_ZC_SKILLINFO_UPDATE;
	packet.SKID = 0;
	packet.level = 0;
	packet.spcost = 0;
	packet.attackRange = 0;
	in_pc->Send(sizeof(packet), (char *)&packet);
}

// INLINED
static inline bool IsThirdJobEx(unsigned short in_job)
{
	return in_job >= JT_STAR_EMPEROR && in_job <= JT_SOUL_REAPER_B ? true : false;
}

// INLINED
static inline bool IsAnyThirdJob(unsigned short in_job)
{
	return IsThirdJob(in_job) || IsThirdJobEx(in_job);
}

// OFFSET: 0x00520E9B
// FUNCTION: fn_06160
void CPCPacketHandler::OnUpgradeSkillLevel()
{
	PACKET_CZ_UPGRADE_SKILLLEVEL packet;
	m_recvQueue->GetData(4, (char *)&packet);
	if (g_skillTypeInfoMgr.IsGuildSkill(packet.SKID))
	{
		if (m_pc->IsGuildMaster(m_pc->m_characterInfo.GuildID))
		{
			CZGuildInfo *guild = (CZGuildInfo *)g_ZGuildMgr.SearchGuild(m_pc->m_characterInfo.GuildID);
			if (guild != 0)
			{
				guild->UpgradeSkillLevel(packet.SKID);
				if (g_skillTypeInfoMgr.GetType(packet.SKID) == 0)
				{
					m_pc->m_pcSkill.SetMasterSkill(guild);
					InstanceCMapResMgr()->OnChangeGDForce(m_pc->m_characterInfo.GuildID);
				}
			}
		}
		return;
	}
	switch (g_skillTypeInfoMgr.GetSKClass(packet.SKID))
	{
	case 3:
		{
			CNpcMercenary *mercenary = m_pc->m_pcBattle.GetMercenary();
			if (mercenary == 0)
				return;
			g_characterMgr.SendMsg(m_pc, mercenary, CM_SKILL_LEVELUP, packet.SKID, 0, 0, MSGpar::CVar());
			return;
		}
	case 1:
		{
			CNpcHomun *homun = m_pc->m_pcBattle.GetMyHomun();
			if (homun != 0)
				homun->UpgradeSKLevel(packet.SKID);
		}
		return;
	}
	int skillPoint;
	int jobLevel;
	m_pc->GetParameterValue(VAR_SPPOINT, skillPoint);
	m_pc->GetParameterValue(VAR_JOBLEVEL, jobLevel);
	if (skillPoint < 1)
		return;
	if (packet.SKID >= SKID_SA_MONOCELL && packet.SKID <= SKID_SA_COMA)
		return;
	if (m_pc->m_pcSkill.IsSecondSkill(packet.SKID))
	{
		PC_SKILL_INFO *reqInfo = m_pc->m_pcSkill.GetSkill(SKID_SYS_FIRSTJOBLV, 0);
		if (reqInfo == 0)
		{
			m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x2d8a, 4, timeGetTime());
			return;
		}
		int needFirst = reqInfo->Data - 1;
		int first = m_pc->m_pcSkill.GetTotalFirstJobSkillLevel();
		unsigned short job = m_pc->m_characterInfo.job;
		if (IsThirdJob(job))
		{
			if (needFirst > first)
			{
				SendMsgValue(m_pc, 0x61e, needFirst - first);
				SendSkillInfoUpdate(m_pc);
				return;
			}
		}
		else
		{
			const int jobType = (short)job;
			if (IsThirdJobEx(job))
			{
				if (needFirst > first)
				{
					SendMsgValue(m_pc, 0x61e, needFirst - first);
					SendSkillInfoUpdate(m_pc);
					return;
				}
			}
			else
			{
				if (IsSecondJob(jobType))
				{
					if (needFirst > first)
					{
						SendMsgValue(m_pc, 0x61e, needFirst - first);
						SendSkillInfoUpdate(m_pc);
						return;
					}
					else if (m_pc->m_pcSkill.GetTotalSecondJobSkillLevel() + skillPoint > jobLevel - 1)
					{
						m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x2dce, 4, timeGetTime());
						return;
					}
				}
				else
				{
					m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x2dd2, 4, timeGetTime());
					return;
				}
			}
		}
	}
	else if (CPCSkill::IsThirdSkill(packet.SKID))
	{
		PC_SKILL_INFO *reqFirst = m_pc->m_pcSkill.GetSkill(SKID_SYS_FIRSTJOBLV, 0);
		PC_SKILL_INFO *reqSecond = m_pc->m_pcSkill.GetSkill(SKID_SYS_SECONDJOBLV, 0);
		if (reqFirst == 0 || reqSecond == 0 || !IsAnyThirdJob(m_pc->m_characterInfo.job))
		{
			m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x2dfc, 4, timeGetTime());
			return;
		}
		int needFirst = reqFirst->Data - 1;
		int first = m_pc->m_pcSkill.GetTotalFirstJobSkillLevel();
		if (needFirst > first)
		{
			SendMsgValue(m_pc, 0x61e, needFirst - first);
			SendSkillInfoUpdate(m_pc);
			return;
		}
		else
		{
			int needSecond = reqSecond->Data - 1;
			int second = m_pc->m_pcSkill.GetTotalSecondJobSkillLevel();
			if (needFirst + needSecond > first + second)
			{
				SendMsgValue(m_pc, 0x61f, needSecond - second - first + needFirst);
				SendSkillInfoUpdate(m_pc);
				return;
			}
			else if (m_pc->m_pcSkill.GetTotalThirdJobSkillLevel() + skillPoint > jobLevel - 1)
			{
				m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x2e2f, 4, timeGetTime());
				return;
			}
		}
	}
	else if (CPCSkill::IsFourthSkill(packet.SKID))
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 11887, 4, timeGetTime());
		return;
	}
	else
	{
		switch (m_pc->m_characterInfo.job)
		{
		case JT_DO_SUMMONER:
		case JT_DO_SUMMONER_B:
			if (packet.SKID >= 5045 && packet.SKID <= 5056 && 100 > m_pc->m_characterInfo.clevel)
			{
				SendMsgValue(m_pc, 0xb16, 100);
				return;
			}
		}
	}
	g_skillTypeInfoMgr.SendMsg(m_pc, packet.SKID, SM_LEVEL_UP, m_pc->m_pcSkill.GetSkillLevel(packet.SKID, 0), 0, 0, MSGpar::CVar());
	m_pc->AsyncSaveCharacterInfo(6);
}


// ---- OnUseSkill
// OFFSET: 0x005217FB
// FUNCTION: fn_06164
void CPCPacketHandler::OnUseSkill(unsigned short in_SKID, short in_Level, unsigned long in_TargetID)
{
	if (m_pc->GetEffective(EFST_NOACTION_WAIT, 0) != 0)
		return;
	if (m_pc->m_isTraderOpen != 0)
		return;
	bool noCast = false;
	int skillType;
	{
		PC_SKILL_INFO *skillInfo = m_pc->m_pcSkill.GetSkill(in_SKID, 0);
		if (skillInfo == 0)
			return;
		if (skillInfo->skillUseType == 4)
		{
			if (in_TargetID != m_pc->GetAccountID())
				return;
			noCast = true;
		}
		skillType = skillInfo->type;
	}
	switch (skillType)
	{
	case 0:
	case 1:
	case 4:
		{
			if (!m_pc->IsSkillUsable(in_SKID))
				return;
			unsigned long lockTarget = m_pc->GetEffective(EFST_BLADESTOP, 0);
			if (lockTarget != 0 && in_SKID != SKID_MO_CHAINCOMBO && lockTarget != in_TargetID)
				return;
		}
		break;
	case 2:
		if (m_pc->m_pcSkill.m_spellCastingSKID != 0 && in_SKID != SKID_SA_CASTCANCEL && in_SKID != SKID_SO_SPELLFIST)
		{
			m_pc->OnEnableItemMove(0);
			return;
		}
		if (m_pc->m_scrollItemIndex != 0)
		{
			if (m_pc->m_pcitemInventoryMgr.DeleteItem(0, (short)m_pc->m_scrollItemIndex, 1) == 0)
			{
				m_pc->m_scrollItemIndex = 0;
				return;
			}
			m_pc->NotifyDeleteItemFromBody((unsigned short)m_pc->m_scrollItemIndex, 1, 1);
			m_pc->m_scrollItemIndex = 0;
		}
		break;
	}
	if (in_SKID == SKID_SL_SMA && m_pc->GetEffective(EFST_SMA_READY, 0) == 0 && m_pc->GetEffective(EFST_USE_SKILL_SP_SHA, 0) == 0
		&& m_pc->GetEffective(EFST_SP_KAUTE, 0) == 0)
		return;
	int skid = in_SKID;
	switch (skid)
	{
	case SKID_SR_DRAGONCOMBO:
	case SKID_SR_FALLENEMPIRE:
	case SKID_SR_TIGERCANNON:
	case SKID_SR_KNUCKLEARROW:
	case SKID_SR_GATEOFHELL:
		if (in_TargetID == m_pc->GetAccountID())
			in_TargetID = m_pc->GetTargetAID();
		break;
	}
	CCharacter *target = g_characterMgr.FastFindCharacter(in_TargetID);
	if (target == 0)
		return;
	if (in_SKID == SKID_WE_MALE || in_SKID == SKID_WE_FEMALE)
	{
		if (m_pc->m_marriageInfo.partnerGID == 0)
			return;
		CPC *partner = g_characterMgr.FindPCByGID(m_pc->m_marriageInfo.partnerGID);
		if (partner == 0)
			return;
		if (partner->m_mapRes != m_pc->m_mapRes)
			return;
		in_TargetID = partner->GetAccountID();
		target = partner;
	}
	if (!m_pc->IsDirectPath(target, 0))
		return;
	{
		int state;
		target->GetParameterValue(VAR_STATE, state);
		int bodyState = target->GetEffective(0x1d, 0);
		switch (skid)
		{
		case SKID_ALL_RESURRECTION:
			if (bodyState != BODYSTATE_NORMAL)
				return;
			if (!target->IsRightProperty(PROPERTY_UNDEAD) && state != 5)
				return;
			break;
		case SKID_WM_DEADHILLHERE:
		case SKID_WE_ONEFOREVER:
			if (bodyState != BODYSTATE_NORMAL)
				return;
			if (state != 5)
				return;
			break;
		default:
			if (state == 5 && bodyState == BODYSTATE_NORMAL)
				return;
			break;
		}
		if (in_TargetID != m_pc->m_characterInfo.accountID)
		{
			target->GetParameterValue(VAR_EFFECTSTATE, state);
			if (state & 6)
				return;
		}
	}
	int cancelLockOn = 1;
	if ((short)CPC::GetCategorySecondJob(m_pc->m_characterInfo.job) == JT_MONK)
	{
		switch (skid)
		{
		case SKID_MO_EXTREMITYFIST:
			if (m_pc->GetEffective(EFST_COMBOATTACK, 0) >= 100)
				cancelLockOn = 0;
			if (m_pc->GetEffective(EFST_COMBOATTACK, 0) == 4)
				cancelLockOn = 0;
			if (m_pc->GetEffective(EFST_COMBOATTACK, 0) == 6)
				cancelLockOn = 0;
			break;
		case SKID_MO_CHAINCOMBO:
		case SKID_MO_COMBOFINISH:
		case SKID_CH_TIGERFIST:
		case SKID_CH_CHAINCRUSH:
			cancelLockOn = 0;
			break;
		}
	}
	else if (GetPureJob(m_pc->m_characterInfo.job) == JT_REBELLION && in_SKID == SKID_RL_QD_SHOT)
		cancelLockOn = 0;
	switch (skid)
	{
	case SKID_SR_DRAGONCOMBO:
		{
			int combo = m_pc->GetEffective(EFST_COMBOATTACK, 0);
			if (combo == 2 || combo == 0x66)
				cancelLockOn = 0;
		}
		break;
	case SKID_SR_FALLENEMPIRE:
		{
			int combo = m_pc->GetEffective(EFST_COMBOATTACK, 0);
			if (combo == 7 || combo == 0x6b)
				cancelLockOn = 0;
		}
		break;
	case SKID_SR_TIGERCANNON:
	case SKID_SR_GATEOFHELL:
		{
			int combo = m_pc->GetEffective(EFST_COMBOATTACK, 0);
			if (combo == 9 || combo == 0x6d)
				cancelLockOn = 0;
		}
		break;
	case SKID_GC_COUNTERSLASH:
	case SKID_GC_WEAPONCRUSH:
	case 5070:
		cancelLockOn = 0;
		break;
	}
	if (in_SKID >= SKID_SA_MONOCELL && in_SKID <= SKID_SA_COMA && (m_pc->m_pcSkill.m_abracadabraSKID == 0 || m_pc->m_pcSkill.m_abracadabraSKID != in_SKID))
		return;
	if (in_SKID == SKID_TK_STORMKICK || in_SKID == SKID_TK_DOWNKICK || in_SKID == SKID_TK_TURNKICK || in_SKID == SKID_TK_COUNTER)
		cancelLockOn = 0;
	if (in_SKID == SKID_TK_JUMPKICK && m_pc->GetEffective(EFST_DODGE_READY, 0) != 0)
		cancelLockOn = 0;
	if (cancelLockOn)
		m_pc->CancelLockOnMode();
	int level = m_pc->m_pcSkill.GetSkillLevel(in_SKID, 0);
	if (in_SKID == SKID_HT_BLITZBEAT && level > 5)
		level = 5;
	if (level <= 0)
		return;
	if (in_Level > 0 && in_Level < level)
		level = in_Level;
	if (!m_pc->IsSkillEnable(in_SKID, level, target))
		return;
	CSkillTypeInfo *info = g_skillTypeInfoMgr.SearchSkillTypeInfo(in_SKID);
	if (info == 0)
		return;
	if (info->m_type == 0)
		return;
	if (target != m_pc)
	{
		int range = m_pc->m_pcSkill.GetSkillRange(in_SKID, in_Level);
		range += InstanceCBigMonster()->GetRadius(target);
		if (CPC::GetCategorySecondJob(m_pc->m_characterInfo.job) == 0x17 || in_SKID == SKID_AC_DOUBLE || in_SKID == SKID_AC_SHOWER || in_SKID == SKID_AC_CHARGEARROW || in_SKID == SKID_HT_BLITZBEAT || in_SKID == SKID_HT_POWER
			|| in_SKID == SKID_DC_THROWARROW || in_SKID == SKID_BA_MUSICALSTRIKE || in_SKID == SKID_CG_ARROWVULCAN)
		{
			range += m_pc->GetPlusAttRange();
			if (range > 14)
				range = 14;
			if (!m_pc->IsMyArea(target, range + 1))
				return;
		}
		else
		{
			int x;
			int y;
			target->GetParameterValue(VAR_CURXPOS, x);
			target->GetParameterValue(VAR_CURYPOS, y);
			int dx = m_pc->m_pathInfo.m_moveInfo.xPos - x;
			int dy = m_pc->m_pathInfo.m_moveInfo.yPos - y;
			if (sqrt((double)(dx * dx + dy * dy)) > (double)(range + 1))
				return;
		}
	}
	if (m_pc->GetEffective(EFST_RUN, 0) != 0 && in_SKID != SKID_TK_RUN)
	{
		m_pc->SetEffective(EFST_NOT_EXTREMITYFIST, 500, m_pc->GetEffective(EFST_RUN, 0), 0, 0, 0);
		m_pc->ResetEffective(EFST_RUN, 0);
	}
	m_pc->m_pcClientUpdater.StopMove();
	if (skillType != 2)
	{
		long lastTime;
		m_pc->GetAttackLastTime(lastTime);
		unsigned long now = timeGetTime();
		unsigned long elapsed = now - lastTime;
		unsigned long motionTime = m_pc->GetAttackMotionTime();
		if (elapsed < g_AMTterm + motionTime)
			return;
		if (SKID_BD_ENCORE != in_SKID)
			m_pc->SetAttackLastTime(now);
	}
	int spCost = m_pc->GetSPcostForSkill(in_SKID, level, skillType, info);
	if (skillType != 2 && skillType != 3 && m_pc->GetSP() < spCost)
	{
		m_pc->SkillUseAck(in_SKID, 0, false, USESKILL_FAIL_SP_INSUFFICIENT);
		return;
	}
	if (m_pc->GetEffective(EFST_CLOAKINGEXCEED, 0) != 0)
	{
		if (in_SKID != SKID_GC_CLOAKINGEXCEED && in_SKID != SKID_TF_HIDING && in_SKID != SKID_AS_CLOAKING)
			m_pc->ResetEffective(EFST_CLOAKINGEXCEED, 0);
	}
	else if (in_SKID != SKID_AS_CLOAKING && in_SKID != SKID_ST_CHASEWALK && in_SKID != SKID_SJ_FULLMOONKICK && in_SKID != SKID_SJ_NEWMOONKICK && (m_pc->GetEffectState() & EFFECTSTATE_HIDING))
	{
		m_pc->ResetEffectState((EFFECTSTATE_HIDING | EFFECTSTATE_FOOTPRINT));
		m_pc->ResetEffective(EFST_NEWMOON, 0);
	}
	m_pc->ResetEffective(EFST_SPELLFIST, 0);
	COMMAND_QUEUE command;
	command.commandID = USE_SKILL_IN;
	command.executionTime = timeGetTime();
	command.sender = m_pc->GetAccountID();
	command.par1 = in_SKID;
	command.par2 = in_TargetID;
	command.par3 = level;
	command.par4 = spCost;
	int castTime = 0;
	if (noCast == false)
		castTime = m_pc->m_pcBattle.GetSKCastingTM(info, level, target, 0, 0, spCost);
	bool isDisposable = false;
	if (skillType == 2 || skillType == 3)
		isDisposable = true;
	SendPACKET_ZC_USESKILL_ACK2(m_pc, in_TargetID, in_SKID, info->GetProperty(), 0, 0, castTime, isDisposable);
	if (castTime > 0)
	{
		m_pc->SetSpellCasting(in_SKID, level);
		m_pc->m_magicTargetAID = in_TargetID;
	}
	g_characterMgr.SendMsg(m_pc, in_TargetID, CM_MAGICLOCKONED, m_pc->GetAccountID(), 0, 0, MSGpar::CVar());
	command.executionTime += castTime;
	m_pc->InsertCommand(&command);
	int magicPower = m_pc->GetEffective(EFST_MAGICPOWER, 0);
	if (magicPower != 0)
	{
		if (magicPower & ~0xff)
			m_pc->ResetEffective(EFST_MAGICPOWER, 0);
		else if (info->m_pattern == 2)
			m_pc->UpdateEffective(EFST_MAGICPOWER, 0x100, 0);
	}
	m_pc->m_lastTargetAID = in_TargetID;
}


// ---- OnUseGuildSkill (draft: 1)
// OFFSET: 0x00521301
// FUNCTION: fn_06161
void CPCPacketHandler::OnUseGuildSkill(unsigned short in_SKID, short in_Level, unsigned long in_TargetID)
{
	CZGuildInfo *guild = (CZGuildInfo *)g_ZGuildMgr.SearchGuild(m_pc->m_characterInfo.GuildID);
	if (guild == 0)
		return;
	if (!guild->IsMaster(m_pc->m_characterInfo.characterID) && SKID_GD_CHARGESHOUT_BEATING != in_SKID)  // that one is the members'
		return;
	if (!m_pc->IsSkillUsable(in_SKID))
		return;
	if (!m_pc->m_pcSkill.IsEndPostdelaySkill(in_SKID))
	{
		m_pc->SkillUseAck(in_SKID, 0, false, USESKILL_FAIL_SKILLINTERVAL);
		return;
	}
	CCharacter *target = g_characterMgr.FastFindCharacter(in_TargetID);
	if (target == 0)
		return;
	if (!m_pc->IsDirectPath(target, 0))
		return;
	bool isItemSkill = false;
	int level = guild->GetSkillLevel(in_SKID);
	if (level <= 0)
	{
		PC_SKILL_INFO *skill = m_pc->m_pcSkill.GetSkill(in_SKID, 0);
		if (skill == 0 || skill->type != 2)
			return;
		level = skill->disposableLevel;
		isItemSkill = true;
	}
	if (in_Level > 0 && in_Level < level)
		level = in_Level;
	if (!isItemSkill && !m_pc->IsSiegeMode())
		return;
	if (m_pc->IsBattleFieldMode() == true)
		return;
	CSkillTypeInfo *info = g_skillTypeInfoMgr.SearchSkillTypeInfo(in_SKID);
	if (info == 0)
		return;
	m_pc->m_pcClientUpdater.StopMove();
	if (m_pc->GetEffective(EFST_GDSKILL_POSTDELAY, 0))
		return;
	if (m_pc->GetEffective(EFST_CLOAKINGEXCEED, 0))
		m_pc->ResetEffective(EFST_CLOAKINGEXCEED, 0);
	if ((m_pc->GetEffectState() & EFFECTSTATE_HIDING) && in_SKID != SKID_AS_CLOAKING && in_SKID != SKID_ST_CHASEWALK)
	{
		m_pc->ResetEffectState(EFFECTSTATE_HIDING);
		m_pc->ResetEffectState(EFFECTSTATE_FOOTPRINT);
	}
	int castTime = info->GetCastStatDelay(level);
	if (in_SKID != SKID_GD_EMERGENCYCALL)
	{
		castTime += (m_pc->GetDexValue() * 2 + m_pc->GetIntValue()) * castTime / -1000;
		if (castTime < 0)
			castTime = 0;
	}
	castTime += info->GetCastFixedDelay(level);
	if (in_SKID == SKID_GD_EMERGENCYCALL && m_pc->m_pcSkill.GetSkillLevel(SKID_TK_HIGHJUMP, 0) > 0)
		castTime += castTime;
	if (in_SKID == SKID_GD_EMERGENCYCALL && m_pc->m_pcSkill.GetSkillLevel(SKID_SU_LOPE, 0) > 0)  // 0x521301
		castTime += castTime;
	COMMAND_QUEUE command;
	command.commandID = USE_SKILL_IN;
	command.executionTime = timeGetTime();
	command.sender = m_pc->GetAccountID();
	command.par1 = in_SKID;
	command.par2 = in_TargetID;
	command.par3 = level;
	SendPACKET_ZC_USESKILL_ACK2(m_pc, in_TargetID, in_SKID, info->GetProperty(), 0, 0, castTime, isItemSkill);
	if (castTime > 0)
		m_pc->SetSpellCasting(in_SKID, level);
	command.executionTime += castTime;
	m_pc->InsertCommand(&command);
}

// ---- OnUseSkill_Merce (draft: 1)
// OFFSET: 0x005229BD
// FUNCTION: fn_06167
void CPCPacketHandler::OnUseSkill_Merce(unsigned short in_SKID, short in_Level, unsigned long in_TargetID)
{
	CNpcHomun *homun = m_pc->m_pcBattle.GetMyHomun();
	if (homun == 0)
		return;
	if (homun->m_mapRes == NULL || m_pc->m_mapRes == NULL)
		return;
	if (!homun->IsSkillUsable(in_SKID))
	{
		homun->OnEmotion(ET_THINK);
		return;
	}
	CSkillTypeInfo *info = g_skillTypeInfoMgr.SearchSkillTypeInfo(in_SKID);
	if (info == NULL || info->m_type == 2)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 13281, "SKILLTYPE == SKILLTYPE_TOGROUND");
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 13282, 4, timeGetTime());
		return;
	}
	CCharacter *target = g_characterMgr.FastFindCharacter(in_TargetID);
	if (target == 0)
		return;
	if (!homun->IsDirectPath(target, 0))
		return;
	int level = homun->GetSKLevel(in_SKID);
	if (level <= 0)
		return;
	if (in_Level > 0 && in_Level < level)
		level = in_Level;
	if (!homun->IsSkillEnable(in_SKID, level, target))
	{
		homun->OnEmotion(ET_THINK);
		return;
	}
	int range = info->GetAttackRange(in_Level);
	range += InstanceCBigMonster()->GetRadius(target);
	if (homun->IsMyArea(target, range) == 0)
		return;
	int spCost = homun->GetSPcostForSkill(in_SKID, level, 0, info);
	if (homun->GetSP() < spCost)
	{
		homun->OnEmotion(ET_THINK);
		return;
	}
	g_characterMgr.SendMsg(0, homun, CM_STOP, 0, 0, 0 , MSGpar::CVar());
	homun->StartUseSkill();
	int delay = info->GetCastStatDelay((short)level);
	delay += (homun->GetDexValue() * 2 + homun->GetIntValue()) * delay / -1000;
	if (delay < 0)
		delay = 0;
	delay += info->GetCastFixedDelay((short)level);
	COMMAND_QUEUE command;
	command.commandID = USE_SKILL_IN;
	command.executionTime = timeGetTime();
	command.sender = homun->GetAccountID();
	command.par1 = in_SKID;
	command.par2 = in_TargetID;
	command.par3 = level;
	command.par4 = spCost;
	if (delay > 0)
	{
		command.executionTime += delay;
		PACKET_ZC_USESKILL_ACK ack;
		ack.PacketType = HEADER_ZC_USESKILL_ACK;
		ack.property = info->GetProperty();
		ack.SKID = in_SKID;
		ack.delayTime = delay;
		ack.targetID = in_TargetID;
		ack.xPos = 0;
		ack.yPos = 0;
		ack.AID = homun->GetAccountID();
		homun->MultiCast((char *)&ack, 24);
		homun->SetSpellCasting(in_SKID);
	}
	homun->InsertCommand(&command);
}


// ---- OnReqUSE_SKILL_TOGROUND_WITHTALKBOX (draft: 1)
// OFFSET: 0x0051EE1C
// FUNCTION: fn_06131
void CPCPacketHandler::OnReqUSE_SKILL_TOGROUND_WITHTALKBOX(short in_Level, unsigned short in_SKID, short in_xPos, short in_yPos, const char* const in_Text)
{
	m_pc->m_pcSkill.SetContents(in_SKID, (char*)in_Text);
	OnUseSkillToGround(in_SKID, in_Level, in_xPos, in_yPos);
}

// ---- OnCancelLockOn (draft: 1)
void CPCPacketHandler::OnCancelLockOn()
{
	char buf[2];
	m_recvQueue->GetData(2, buf);
	m_pc->CancelLockOnMode();
}

// ---- LockOnAttack (draft: 1)
// OFFSET: 0x00511E4E
// FUNCTION: fn_05888
void CPCPacketHandler::LockOnAttack()
{
	PACKET_CZ_REQUEST_ACT packet;
	packet.PacketType = HEADER_CZ_REQUEST_ACT;
	packet.action = ACTION_ATTACK_REPEAT;
	packet.targetGID = m_pc->GetTargetAID();
	OnReqAct1(7, (char *)&packet);
}

// ---- CounterAttack (draft: 1)
// OFFSET: 0x0050C7FC
// FUNCTION: fn_05868
void CPCPacketHandler::CounterAttack(unsigned long targetGID)
{
	PACKET_CZ_REQUEST_ACT packet;
	packet.PacketType = HEADER_CZ_REQUEST_ACT;
	packet.action = ACTION_ATTACK;
	packet.targetGID = targetGID;
	OnReqAct1(7, (char *)&packet);
}

// ---- OnSelectWarpPoint (draft: 1)
// OFFSET: 0x00520032
// FUNCTION: fn_06149
void CPCPacketHandler::OnSelectWarpPoint()
{
	PACKET_CZ_SELECT_WARPPOINT packet;
	m_recvQueue->GetData(20, (char *)&packet);
	if (m_pc->GetLockCounter() <= 0)
	{
		char text[256] = {0};
		sprintf_s(text, sizeof(text), "Invalid WARP AID : %d CharName:%s\n", m_pc->GetAccountID(), m_pc->m_characterInfo.characterName);
		g_errorLogs.PacketErrorLog(text, m_pc->m_ip);
			return;
	}
	m_pc->m_lockCounter--;
	if (m_pc->GetState() == CHARACTER_STATE_DEAD)
		return;
	if (packet.SKID == SKID_AL_TELEPORT)
	{
		if (IsSetting(2) == 1)
		{
			int value;
			m_pc->GetParameterValue(VAR_HONOR, value);
			if (value < 0)
				return;
		}
		PC_SKILL_INFO *skill = m_pc->m_pcSkill.GetSkill(packet.SKID, 0);
		if (skill == 0)
			return;
		if (m_pc->IsItPossible(1) == 0)
			return;
		if (skill->type == 2)
			return;
		short skillLevel = m_pc->GetSkillLevel(SKID_AL_TELEPORT, 0);
		if (skillLevel < 1)
			return;
		g_characterMgr.SendMsg(m_pc, m_pc, CM_TELEPORT_CHARACTER, (int)packet.mapName, 0, 0, MSGpar::CVar());
	}
	else if (packet.SKID == SKID_AL_WARP)
	{
		PC_SKILL_INFO *skill = m_pc->m_pcSkill.GetSkill(SKID_AL_WARP, 0);
		if (skill == 0)
			return;
		if (m_pc->IsSiegeMode() == 1)
			return;
		if (m_pc->IsBattleFieldMode())
			return;
		if (skill->type == 2)
			return;
		short skillLevel = m_pc->GetSkillLevel(SKID_AL_WARP, 0);
		if (skillLevel < 1)
			return;
		g_characterMgr.SendMsg(m_pc, m_pc, CM_WARP_CHARACTER, (int)packet.mapName, 0, 0, MSGpar::CVar());
	}
}

// ---- OnRememberWarpPoint (draft: 1)
// OFFSET: 0x0051BD28
// FUNCTION: fn_06086
void CPCPacketHandler::OnRememberWarpPoint()
{
	PACKET_CZ_REMEMBER_WARPPOINT packet;
	m_recvQueue->GetData(2, (char *)&packet);
	if (m_pc->IsItPossible(2) == 0)
	{
		struct { short PacketType; short type; } refuse;
		refuse.PacketType = HEADER_ZC_NOTIFY_MAPINFO;
		refuse.type = 1;
		m_pc->Send(4, (char *)&refuse);
		return;
	}
	g_characterMgr.SendMsg(m_pc, m_pc, CM_WARPPOSITION_REMEMBER, 0, 0, 0, MSGpar::CVar());
}

// ---- OnCartOff (draft: 1)
void CPCPacketHandler::OnCartOff()
{
	PACKET_CZ_CLOSE_STORE packet;
	m_recvQueue->GetData(2, (char *)&packet);
	m_pc->CartOff();
}

// ---- OnReqCloseMCStore (draft: 1)
// OFFSET: 0x0051C994
// FUNCTION: fn_06098
void CPCPacketHandler::OnReqCloseMCStore()
{
	PACKET_CZ_CLOSE_STORE packet;
	PACKET_ZC_CLOSE_MCSTORE reply;
	m_recvQueue->GetData(2, (char *)&packet);
	reply.PacketType = HEADER_ZC_DISAPPEAR_ENTRY;
	reply.AID = m_pc->GetAccountID();
	m_pc->MultiCast((char *)&reply, 6);
	m_pc->CancelMCStore();
	m_pc->m_lockCounter--;
}

// ---- OnReqOpenMCStore (draft: 1)
// OFFSET: 0x0051EAD6
// FUNCTION: fn_06127
void CPCPacketHandler::OnReqOpenMCStore(int)
{
	m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x363f, 4, timeGetTime() - 4000);
}

// OFFSET: 0x0051E7BF
// FUNCTION: fn_06126
void CPCPacketHandler::OnReqOpenMCStore2(int len)
{
	const int listLength = len - 0x55;
	if (len > 0xb5 || (listLength & 7) != 0)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 13904, "%s AID(%d) GID(%d)", "CPCPacketHandler::OnReqOpenMCStore2", m_pc->GetAccountID(), m_pc->GetCharacterID());
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x3651, 4, timeGetTime());
		return;
	}
	char buf[0xbf] = {0};
	m_recvQueue->GetData(len, buf);
	if (buf[0x54] == 1 && CPCFriendClass::CheckNPCAround(m_pc) == true)
	{
		m_pc->m_lockCounter--;
		m_pc->ResetEffective(EFST_STOP, 0);
		return;
	}
	const int count = (unsigned int)listLength / 8;
	const int maxCount = m_pc->GetInstantVar(CInstantVar::MC_VENDING_RACKCNT);
	m_pc->SetInstantVar(CInstantVar::MC_VENDING_RACKCNT, 0);
	if (count > maxCount || m_pc->m_pcitemInventoryMgr.IsMCStoreOpen() == 1 || m_pc->m_pcitemInventoryMgr.m_BuyingStore.IsStoreOpen() == 1)
	{
		m_pc->ResetEffective(EFST_STOP, 0);
		m_pc->m_lockCounter--;
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x367f, 4, timeGetTime() - 4000);
		return;
	}
	if (m_pc->IsMailWriting())
	{
		struct { short PacketType; unsigned char result; } ack;
		m_pc->ResetEffective(EFST_STOP, 0);
		m_pc->m_lockCounter--;
		ack.PacketType = 0xa28;
		ack.result = 1;
		m_pc->Send(3, (char *)&ack);
		return;
	}
	if (m_pc->m_isLapineBoxOpen || m_pc->m_isGuildStoreOpen || m_pc->m_isStylingShopOpen == true)
	{
		struct { short PacketType; unsigned char result; } ack;
		m_pc->ResetEffective(EFST_STOP, 0);
		m_pc->m_lockCounter--;
		ack.PacketType = 0xa28;
		ack.result = 1;
		m_pc->Send(3, (char *)&ack);
		return;
	}
	if (m_pc->GetOpenWindows(CPC::OPENWINDOW_EXTEND_BODYITEM) > 0)
	{
		struct { short PacketType; unsigned char result; } ack;
		m_pc->ResetEffective(EFST_STOP, 0);
		m_pc->m_lockCounter--;
		ack.PacketType = 0xa28;
		ack.result = 1;
		m_pc->Send(3, (char *)&ack);
		return;
	}
	if (m_pc->GetInstantVar((CInstantVar::enumVAR)0x4e) > 0)
	{
		m_pc->ResetEffective(EFST_STOP, 0);
		m_pc->m_lockCounter--;
	}
	if (g_ForeignCode == 5)
	{
		if (m_pc->m_PersonalInfo.isPCBang == 1 && m_pc->m_PersonalInfo.ExpFactor == 0.0f)
		{
			m_pc->ResetEffective(EFST_STOP, 0);
			m_pc->m_lockCounter--;
			return;
		}
	}
	else if (g_ForeignCode == 2 && m_pc->m_PersonalInfo.isPCBang == 1 && m_pc->m_PersonalInfo.PremiumType == 0)
	{
		m_pc->ResetEffective(EFST_STOP, 0);
		m_pc->m_lockCounter--;
		return;
	}
	int cartOn = 0;
	m_pc->GetParameterValue(VAR_ISCARTON, cartOn);
	if (m_pc->GetEffective(EFST_NOACTION_WAIT, 0) > 0 || cartOn == 0 || buf[0x54] == 0 || (m_pc->GetEffectState() & EFFECTSTATE_BURROW) != 0
		|| (m_pc->GetEffectState() & EFFECTSTATE_HIDING) != 0 || m_pc->m_isGuildStoreOpen || m_pc->m_exchangeItemInfo.AID != 0)
	{
		m_pc->ResetEffective(EFST_STOP, 0);
		m_pc->m_lockCounter--;
		return;
	}
	m_pc->m_pcitemInventoryMgr.OnReqOpenMCStore2(len, buf);
}

// ---- OnReqItemListFromMCStore (draft: 1)
// OFFSET: 0x0051D8F3
// FUNCTION: fn_06114
void CPCPacketHandler::OnReqItemListFromMCStore()
{
	PACKET_CZ_REQ_ITEMLIST_FROM_MCSTORE packet;
	m_recvQueue->GetData(6, (char *)&packet);
	if (m_pc->m_eventNo == 0 && m_pc->GetInstantVar((CInstantVar::enumVAR)0x4e) <= 0 && CheckMap(packet.AID, ((packet.AID) < 100000 ? (unsigned long)STORE_ASSISTANT_TYPE : 0)))
		m_pc->OnReqItemListFromMCStore(packet.AID);
}

// ---- PurchaseItemFromMCStore (draft: 1)
// OFFSET: 0x00523788
// FUNCTION: fn_06176
void CPCPacketHandler::PurchaseItemFromMCStore(int size)
{
	struct
	{
		short PacketType;
		short PacketLength;
		unsigned long AID;
	} header;
	char items[0x400];
	const unsigned int itemLength = size - sizeof(header);
	if (itemLength >= 1 && itemLength <= sizeof(items))
	{
		m_recvQueue->GetData(sizeof(header), (char *)&header);
		m_recvQueue->GetData(itemLength, items);
		if (m_pc->GetInstantVar((CInstantVar::enumVAR)0x4e) > 0)  // 0x5237d4: after the packet has left the queue
			return;
		bool isSameMap;
		if (m_pc->m_SSI_OpenType == 1)
			isSameMap = CheckSameMap(header.AID, 0);
		else
			isSameMap = CheckMap(header.AID, 0);
		if (isSameMap)
			m_pc->PurchaseItemFromMCStore(header.AID, itemLength, items, 0);
	}
	else
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 14234, 4, timeGetTime());
	}
}

// ---- PurchaseItemFromMCStore2
// OFFSET: 0x005235F4
// FUNCTION: fn_06175
void CPCPacketHandler::PurchaseItemFromMCStore2(int in_Length)
{
	struct
	{
		short PacketType;
		short PacketLength;
		unsigned long AID;
		unsigned long UniqueID;
	} header;
	char items[0x400];
	const unsigned int itemLength = in_Length - sizeof(header);
	if (itemLength < 1 || itemLength > sizeof(items))
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 14268, 4, timeGetTime());
		return;
	}
	m_recvQueue->GetData(sizeof(header), (char*)&header);
	m_recvQueue->GetData(itemLength, items);
	if (m_pc->GetInstantVar((CInstantVar::enumVAR)0x4e) > 0)
		return;

	const unsigned long type = header.AID < 100000 ? (unsigned long)STORE_ASSISTANT_TYPE : 0;
	bool isSameMap;
	if (m_pc->m_SSI_OpenType == 1)
		isSameMap = CheckSameMap(header.AID, type);
	else
		isSameMap = CheckMap(header.AID, type);
	if (!isSameMap)
		return;

	if (type == STORE_ASSISTANT_TYPE)
	{
		CStoreAssistant* const assistant = static_cast<CStoreAssistant*>(CCharacterMgr::GetObj()->FindCharacter(header.AID, type));
		if (0 != itemLength % sizeof(STORE_ASSISTANT_PURCHASE))
		{
			m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 14308, 4, timeGetTime());
			return;
		}
		const STORE_ASSISTANT_PURCHASE* const purchases = reinterpret_cast<const STORE_ASSISTANT_PURCHASE*>(items);
		const std::vector<STORE_ASSISTANT_PURCHASE> list(purchases, purchases + itemLength / sizeof(STORE_ASSISTANT_PURCHASE));
		assistant->Purchase(m_pc, header.UniqueID, list);
	}
	else
		m_pc->PurchaseItemFromMCStore(header.AID, itemLength, items, header.UniqueID);
}

// ---- OnPKModeChange (draft: 1)
// OFFSET: 0x0051B545
// FUNCTION: fn_06077
void CPCPacketHandler::OnPKModeChange()
{
	PACKET_CZ_PKMODE_CHANGE packet;
	m_recvQueue->GetData(3, (char *)&packet);
	if (packet.isTurnOn)
	{
		if (m_pc->IsPKModeON() != 0)
			return;
		if (g_skillTypeInfoMgr.SendMsg(m_pc, SKID_NV_BASIC, SM_REQ_PK, m_pc->m_pcSkill.GetSkillLevel(SKID_NV_BASIC, 0), 0, 0, MSGpar::CVar()) == 0 && 0 == m_pc->m_pcSkill.GetSkillLevel(SKID_SU_BASIC_SKILL, 0))
			m_pc->SkillUseAck(SKID_NV_BASIC, 6, false, 0);
	}
	m_pc->ChangePKMode(packet.isTurnOn);
}

// ---- GM commands (the unit's anonymous namespace)
namespace
{
void SendGMWhisper(CPC* in_pc, const char* in_pFmt, ...)
{
	char packet[0x800];
	memset(packet, 0, sizeof(packet));
	va_list args;
	va_start(args, in_pFmt);
	_vsnprintf_s(packet + 0x20, 0x7e0, _TRUNCATE, in_pFmt, args);
	va_end(args);
	*(short *)packet = 0x97;
	*(short *)(packet + 2) = (short)(strlen(packet + 0x20) + 0x21);
	strcpy(packet + 4, "SERVER");
	in_pc->ForceSend(*(unsigned short *)(packet + 2), packet);  // base: movzx
}

#pragma pack(push, 1)
void SendPACKET_ZC_USESKILL_ACK2(CPC* in_pc, unsigned long in_targetAID, unsigned short in_SKID, int in_property, int in_xPos, int in_yPos, int in_castTime, bool in_isDisposable)
{
	struct
	{
		short PacketType;
		unsigned long srcAID;
		unsigned long targetAID;
		short xPos;
		short yPos;
		unsigned short SKID;
		int property;
		int castTime;
		unsigned char isDisposable;
	} packet;
	packet.PacketType = HEADER_ZC_USESKILL_ACK2;
	packet.property = in_property;
	packet.SKID = in_SKID;
	packet.castTime = in_castTime;
	packet.targetAID = in_targetAID;
	packet.xPos = (short)in_xPos;
	packet.yPos = (short)in_yPos;
	packet.srcAID = in_pc->GetAccountID();
	packet.isDisposable = (unsigned char)in_isDisposable;
	in_pc->Send(0x19, (char *)&packet);
	in_pc->MultiCast((char *)&packet, 0x19);
}
#pragma pack(pop)

// variables in the target (0x94de74), names ours
const char* g_cmdRegenBoss = "regenboss_";
const char* g_cmdOneKillMonster = "onekillmonster";
// GLOBAL: gl_03844
const char* g_cmdBossInfo = "bossinfo";

bool GM_RegenBoss(CPC* in_pc, const char* in_pCmd)
{
	if (strstr(in_pCmd, g_cmdRegenBoss) == 0)
		return false;
	if (in_pc->m_mapRes == 0)
		return true;
	if (g_zoneScript.CheckAccount((in_pc)->GetAccountName(), (in_pc)->GetAccountID(), 4) != 0)
	{
		int mapID = in_pc->m_mapRes->GetID();
		CNPC *boss = g_characterMgr.FindBossInMap(mapID);
		if (boss == 0)
			SendGMWhisper(in_pc, "No Boss In Map");
		else
		{
			const char *fmt;
			if (boss->m_currentState == DEAD_ST || boss->m_characterInfo.isValid == 0 || boss->GetState() == CHARACTER_STATE_DEAD)
			{
				char text[64] = {0};
				strcpy_s(text, 64, in_pCmd + strlen(g_cmdRegenBoss));
				int term = atoi(text) * 1000;
				((CNpcMob *)boss)->SetBossRegenTime(term);
				SendGMWhisper(in_pc, "%s RegenTime[%.2d:%.2d]", boss->m_characterInfo.accountName,
					((CNpcMob *)boss)->m_bossInfo.regenSystemTime.wHour, ((CNpcMob *)boss)->m_bossInfo.regenSystemTime.wMinute);
			}
			else
			{
				int x = 0, y = 0;
				boss->GetParameterValue(VAR_CURXPOS, x);
				boss->GetParameterValue(VAR_CURYPOS, y);
				SendGMWhisper(in_pc, "%s is alive [%d, %d] ", boss->m_characterInfo.accountName, x, y);
			}
		}
	}
	return true;
}

bool GM_OneKillMonster(CPC* in_pc, const char* in_pCmd)
{
	if (strcmp(in_pCmd, g_cmdOneKillMonster) != 0)
		return false;
	if (g_zoneScript.CheckAccount((in_pc)->GetAccountName(), (in_pc)->GetAccountID(), 4) != 0)
	{
		if (in_pc->GetInstantVar(CInstantVar::ONE_KILL_MONSTER) != 0)
		{
			SendGMWhisper(in_pc, "end kill_monster_instantly");
			in_pc->SetInstantVar(CInstantVar::ONE_KILL_MONSTER, 0);
		}
		else
		{
			SendGMWhisper(in_pc, "begin kill_monster_instantly");
			in_pc->SetInstantVar(CInstantVar::ONE_KILL_MONSTER, 1);
		}
	}
	return true;
}

// OFFSET: 0x0051112D
// FUNCTION: fn_05873
bool GM_BossInfo(CPC* in_pc, const char* in_pCmd)
{
	if (strcmp(in_pCmd, g_cmdBossInfo) != 0)
		return false;
	if (in_pc->GetMapRes() == NULL)
		return true;
	if (g_zoneScript.CheckAccount(in_pc->GetAccountName(), in_pc->GetAccountID(), 4) == false)
		return true;

	SendGMWhisper(in_pc, "MapID:%d, Map:%s", in_pc->GetMapRes()->GetID(), in_pc->GetMapRes()->GetName());
	CNPC* const boss = g_characterMgr.FindBossInMap(in_pc->GetMapRes()->GetID());
	if (boss == NULL)
	{
		SendGMWhisper(in_pc, "No Boss In Map, MapID:%d, Map:%s", in_pc->GetMapRes()->GetID(), in_pc->GetMapRes()->GetName());
	}
	else
	{
		int x = 0;
		int y = 0;
		boss->GetParameterValue(VAR_CURXPOS, x);
		boss->GetParameterValue(VAR_CURYPOS, y);
		SendGMWhisper(in_pc, "isRegen:%d, AID:%d, Name:%s, x:%d, y:%d, FSM:%d, isValid:%d, GetState:%d", boss->IsRegen(), boss->GetAccountID(),
			boss->m_characterInfo.accountName, x, y, boss->GetCurrentFSMState(), boss->m_characterInfo.isValid, boss->GetState());

		if (boss->m_currentState == DEAD_ST || boss->m_characterInfo.isValid == 0 || boss->GetState() == CHARACTER_STATE_DEAD)
		{
			const CNpcMob* const mob = static_cast<CNpcMob*>(boss);
			SendGMWhisper(in_pc, "%s RegenTime[%.2d:%.2d]", boss->m_characterInfo.accountName, mob->m_bossInfo.regenSystemTime.wHour,
				mob->m_bossInfo.regenSystemTime.wMinute);
			const unsigned long now = timeGetTime();
			SendGMWhisper(in_pc, "CurrentTime[%d], DeadTime[%d], RevivalTerm[%d], CurTerm[%d]", now, boss->GetDeadTime(), boss->GetRevivalTerm(),
				now - boss->GetDeadTime());
		}
		else
			SendGMWhisper(in_pc, "%s is alive [%d, %d]", boss->m_characterInfo.accountName, x, y);
	}
	return true;
}

// OFFSET: 0x005115B2
// FUNCTION: fn_05877
bool GM_TryCaptureMonster(CPC* in_pc, const char* in_pCmd)
{
	if (in_pCmd != strstr(in_pCmd, "cap_"))
		return false;
	if (in_pc->GetMapRes() != 0 && g_zoneScript.CheckAccount((in_pc)->GetAccountName(), (in_pc)->GetAccountID(), 4) != 0)
	{
		const char* const monsterName = in_pCmd + strlen("cap_");
		const unsigned long jobID = g_monParameter.GetJobID(monsterName);
		MONPARAMETER* mon = g_monParameter.GetMonParameter(jobID);
		if (mon != 0)
		{
			PET_PROPERTY pet = { 0 };
			PET_INFO* info = g_petDefaultValue.GetDefaultValue(jobID);
			if (info == NULL)
				return true;
			if (in_pc->IsExistItem(info->nTrap, 1, true) == false)
				g_itpMgr.GetITP(info->nTrap);
			else
			{
				in_pc->m_pcClientUpdater.StopMove();
				memcpy_s(pet.name, sizeof(pet.name), mon->name, sizeof(pet.name));
				pet.spriteType = jobID;
				pet.modified = 0;
				pet.level = mon->LV;
				pet.fullness = 25;
				pet.relationship = 250;
				pet.accessary = 0;
				IVItItem* item = in_pc->OnAddItem(info->nPetEgg, 2, 0, 0, false, (2));
				if (item != 0 && InstanceCPetDB()->Insert_WithGID(&pet, in_pc->GetCharacterID()))
				{
					item->SetUniqueIdentityNumV2(pet.dbkey);
					const char* const mapName = in_pc->m_mapRes->GetName();
					CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CPetLogDB"));
					CPetLogDB* petLogDB = static_cast<CPetLogDB*>(logWork.get());
					if (petLogDB != NULL)
					{
						petLogDB->SetPetLog(in_pc->GetCharacterID(), pet, mapName, 1);
						CAdvancedDBLogMgr::GetObj()->Request(logWork);
					}
				}
			}
		}
	}
	return true;
}

bool GM_ReSetAgitInvest(CPC* in_pc, const char* in_pCmd)
{
	if (strcmp(in_pCmd, "agitinvest") != 0)
		return false;
	if (in_pc->m_mapRes == 0)
		return true;
	if (g_zoneScript.CheckAccount((in_pc)->GetAccountName(), (in_pc)->GetAccountID(), 4) != 0)
	{
		CMapRes *mapRes = in_pc->m_mapRes;
		if (mapRes != 0)
		{
			if (!mapRes->IsAgit())
				SendGMWhisper(in_pc, "\xc7\xf6\xc0\xe7 \xc0\xa7\xc4\xa1\xb4\xc2 \xb0\xf8\xbc\xba\xb8\xca\xc0\xcc \xbe\xc6\xb4\xd5\xb4\xcf\xb4\xd9.");
			else
			{
				SendGMWhisper(in_pc, "\xc5\xf5\xc0\xda \xbb\xf3\xc5\xc2\xb0\xa1 \xc0\xe7\xbc\xb3\xc1\xa4 \xb5\xc7\xbe\xfa\xbd\xc0\xb4\xcf\xb4\xd9.");
				((CAgitMapRes *)mapRes)->Schedule((long)_time32(0) + 5, 0xe);
			}
		}
	}
	return true;
}


// ASB6 0x4c5547: "aspd N" sets the attack speed until the next calculation
bool GM_Aspd(CPC* in_pc, const char* in_pCmd)
{
	if (strncmp(in_pCmd, "aspd", 4) != 0)
		return false;
	if (g_zoneScript.CheckAccount(in_pc->GetAccountName(), in_pc->GetAccountID(), 4) == false)
		return true;
	int aspd = 0;
	_snscanf(in_pCmd, strlen(in_pCmd), "aspd %d", &aspd);
	in_pc->SetAttackSpeed(aspd);
	return true;
}

}



// ---- OnItemCreate
#include "PCPacketHandlerGMCommandsAsb7.inl"

namespace
{
// OFFSET: 0x005238AF
// FUNCTION: fn_06179
bool GM_SecuritySolution(CPC* in_pc, const char* in_pCmd)
{
	if (strncmp(in_pCmd, "securitysolution", 16) != 0)
		return false;
	if (g_zoneScript.CheckAccount(in_pc->GetAccountName(), in_pc->GetAccountID(), 22) == false)
		return true;
	const char* cmd = strchr(in_pCmd, ',');
	if (cmd == NULL)
		return true;
	if (strncmp(cmd, ",csauth", 7) == 0)
	{
		cmd = strchr(++cmd, ',');
		if (cmd == NULL)
			return true;
		if (strncmp(cmd, ",get", 4) == 0)
		{
			PACKET_ZI_CSAUTH packet = { 0 };
			packet.PacketType = 0x2eef;
			packet.AID = in_pc->GetAccountID();
			packet.type = 0;
			C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
			return true;
		}
		else if (strncmp(cmd, ",set", 4) == 0)
		{
			cmd = strchr(++cmd, ',');
			if (cmd == NULL)
				return true;
			if (strncmp(cmd, ",on", 3) == 0)
			{
				PACKET_ZI_CSAUTH packet = { 0 };
				packet.PacketType = 0x2eef;
				packet.AID = in_pc->GetAccountID();
				packet.type = 1;
				C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
				return true;
			}
			else if (strncmp(cmd, ",off", 4) == 0)
			{
				PACKET_ZI_CSAUTH packet = { 0 };
				packet.PacketType = 0x2eef;
				packet.AID = in_pc->GetAccountID();
				packet.type = 2;
				C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
				return true;
			}
		}
	}
	return true;
}

// OFFSET: 0x00522E47
// FUNCTION: fn_06172
bool GM_PackageItemTest(CPC* in_pc, const char* in_pCmd)
{
	if (strncmp(in_pCmd, "packageitemtest", 15) != 0)
		return false;
	if (g_zoneScript.CheckAccount(in_pc->GetAccountName(), in_pc->GetAccountID(), 4) == false)
		return true;
	int ITID = 0;
	int count = 0;
	int isToDB = 0;
	_snscanf(in_pCmd, strlen(in_pCmd), "packageitemtest %d %d %d", &ITID, &count, &isToDB);
	CVarLenPacketPtr<PACKET_ZC_WHISPER_SERVER, 100> packet;
	packet->PacketType = HEADER_ZC_WHISPER;
	strcpy(packet->Sender, "SERVER");
	packet.add((unsigned char*)in_pCmd, strlen(in_pCmd) + 1);
	packet->PacketLength = packet.size();
	in_pc->Send((unsigned short)packet->PacketLength, packet);
	if (g_summonItemTable.IsExistKey(ITID))
	{
		in_pc->TestUnpackSummonItem(ITID, count, isToDB > 0);
		return true;
	}
	in_pc->TestUnpackPackage(ITID, count, isToDB > 0);
	return true;
}
}


// ---- OnAdminMapMove (draft: 1)
// OFFSET: 0x0051250D
// FUNCTION: fn_05900
void CPCPacketHandler::OnAdminMapMove()
{
	struct { short PacketType; char mapName[16]; short xPos; short yPos; } packet;
	struct { int type; short xPos; short yPos; char mapName[16]; } msg;
	m_recvQueue->GetData(22, (char *)&packet);
	packet.mapName[15] = 0;
	if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), 6) != 0)
	{
		memcpy_s(msg.mapName, 16, packet.mapName, 16);
		msg.xPos = packet.xPos;
		msg.yPos = packet.yPos;
		msg.type = 0;
		g_characterMgr.SendMsg(m_pc, m_pc, CM_MAPMOVE, (int)&msg, 3, 0, MSGpar::CVar());
		ResetReqGuildTime();
	}
}

// ---- OnInputEditDlg (draft: 1)
// OFFSET: 0x0051A063
// FUNCTION: fn_06051
void CPCPacketHandler::OnInputEditDlg()
{
	PACKET_CZ_INPUT_EDITDLG packet;
	m_recvQueue->GetData(10, (char *)&packet);
	g_characterMgr.SendMsg(m_pc, packet.NAID, CM_INPUT_EDITDLG, packet.value, m_pc->GetAccountID(), 0 , MSGpar::CVar());
}

// ---- OnCloseDialog (draft: 1)
// OFFSET: 0x00519145
// FUNCTION: fn_06031
void CPCPacketHandler::OnCloseDialog()
{
	PACKET_CZ_CLOSE_DIALOG packet;
	m_recvQueue->GetData(6, (char *)&packet);
	if (SendMsgItemScriptEvent(packet.NAID, CM_CLOSE_DIALOG, 0, 0, 0) == true)
		return;
	g_characterMgr.SendMsg(m_pc, packet.NAID, CM_ZN_CLOSE_DIALOG, m_pc->GetAccountID(), 0, 0, MSGpar::CVar());
}

// ---- OnReqGuildMenuInterface (draft: 1)
// OFFSET: 0x0051D6C9
// FUNCTION: fn_06109
void CPCPacketHandler::OnReqGuildMenuInterface()
{
	short packet;
	int GDID;
	PACKET_ZC_ACK_GUILD_MENUINTERFACE reply;
	m_recvQueue->GetData(2, (char *)&packet);
	GDID = 0;
	m_pc->GetParameterValue(VAR_GDID, GDID);
	if (GDID == 0)
		return;
	CGuild *guild = g_ZGuildMgr.SearchGuild(GDID);
	if (guild == 0)
	{
		Trace("\xb7\xce\xb5\xf9\xb5\xc8 GDID\xb0\xa1 \xbe\xf8\xbd\xc0\xb4\xcf\xb4\xd9.\n");
		return;
	}
	unsigned long GID = m_pc->GetCharacterID();
	if (GID == 0)
		return;
	unsigned long AID = m_pc->GetAccountID();
	if (AID == 0)
		return;
	const int isMaster = guild->IsMaster(GID);
	reply.PacketType = HEADER_ZC_ACK_GUILD_MENUINTERFACE;
	reply.guildMemuFlag = 0x57;
	if (isMaster != 0)
		reply.guildMemuFlag = 0xd7;
	g_characterMgr.SendMsg((CCharacter *)0, AID, CM_SEND_PACKET, 6, (int)&reply, 0, MSGpar::CVar());
}

// ---- OnReqGuildMenu (draft: 1)
// OFFSET: 0x0051CFAC
// FUNCTION: fn_06108
void CPCPacketHandler::OnReqGuildMenu()
{
	PACKET_CZ_REQ_GUILD_MENU packet;
	m_recvQueue->GetData(6, (char *)&packet);
	switch (packet.Type)
	{
	case 0:
		if (timeGetTime() - m_ReqGuildMenuTime[0] >= 10000)
		{
			m_ReqGuildMenuTime[0] = timeGetTime();
			int GDID = 0;
			m_pc->GetParameterValue(VAR_GDID, GDID);
			if (GDID == 0)
				break;
			CGuild *guild = g_ZGuildMgr.SearchGuild(GDID);
			if (guild == 0)
			{
				Trace("\xb7\xce\xb5\xf9\xb5\xc8 GDID\xb0\xa1 \xbe\xf8\xbd\xc0\xb4\xcf\xb4\xd9.\n");
				return;
			}
			if (guild->m_guildName == 0)
				break;
			if (guild->m_manageLand == 0)
				break;
			unsigned long AID = m_pc->GetAccountID();
			if (AID == 0)
				break;
			PACKET_ZC_GUILD_INFO2 info;
			info.PacketType = 0xa84;
			info.exp = guild->m_exp;
			info.GDID = guild->m_GDID;
			info.honor = guild->m_honor;
			info.level = guild->m_level;
			info.maxExp = g_expParameter.GetGuildNextExp(guild->GetLevel());
			info.maxUserNum = guild->m_maxUserNum;
			info.point = guild->m_point;
			info.userAverageLevel = guild->GetAverageLevel();
			info.userNum = guild->GetGuildMemberOnline();
			info.virtue = guild->m_virtue;
			info.emblemVersion = guild->m_emblemVersion;
			info.zeny = guild->m_money;
			info.masterGID = guild->m_masterGID;
			memcpy_s(info.guildname, 24, guild->m_guildName, 24);
			memcpy_s(info.manageLand, 16, guild->m_manageLand, 16);
			g_characterMgr.SendMsg((CCharacter *)0, AID, CM_SEND_PACKET, sizeof(info), (int)&info, 0, MSGpar::CVar());
			int size = guild->GetGuildAllySize();
			if (size == 0)
			{
				Trace("\xb5\xee\xb7\xcf\xb5\xc8 \xb5\xbf\xb8\xcd(\xc0\xfb\xb4\xeb) \xb1\xe6\xb5\xe5\xb0\xa1 \xbe\xf8\xbd\xc0\xb4\xcf\xb4\xd9.\n");
				return;
			}
			char buf[3072] = {0};
			PACKET_GUILD_LIST_HEADER header;
			header.PacketLength = (short)(size * 32 + 4);
			header.PacketType = HEADER_ZC_MYGUILD_BASIC_INFO;
			guild->GetGuildAllyInfo(buf, sizeof(buf));
			g_characterMgr.SendMsg((CCharacter *)0, AID, CM_SEND_PACKET, 4, (int)&header, 0, MSGpar::CVar());
			g_characterMgr.SendMsg((CCharacter *)0, AID, CM_SEND_PACKET, size * 32, (int)buf, 0, MSGpar::CVar());
			return;
		}
		break;
	case 1:
		if (timeGetTime() - m_ReqGuildMenuTime[1] >= 10000)
		{
			m_ReqGuildMenuTime[1] = timeGetTime();
			int GDID = 0;
			m_pc->GetParameterValue(VAR_GDID, GDID);
			if (GDID == 0)
				break;
			CZGuildInfo *guild = (CZGuildInfo *)g_ZGuildMgr.SearchGuild(GDID);
			if (guild == 0)
			{
				Trace("\xb7\xce\xb5\xf9\xb5\xc8 GDID\xb0\xa1 \xbe\xf8\xbd\xc0\xb4\xcf\xb4\xd9.\n");
				return;
			}
			unsigned long AID = m_pc->GetAccountID();
			if (AID == 0)
				break;
			int mSize = guild->GetGuildMSize();
			if (mSize == 0)
			{
				Trace("\xb5\xee\xb7\xcf\xb5\xc8 \xb1\xe6\xb5\xe5 \xbf\xf8\xc0\xcc \xbe\xf8\xbd\xc0\xb4\xcf\xb4\xd9.\n");
				return;
			}
			int posSize = guild->GetGuildMPosSize();
			if (posSize == 0)
			{
				Trace("\xb5\xee\xb7\xcf\xb5\xc8 \xb1\xe6\xb5\xe5 \xc1\xf7\xc0\xa7 \xbc\xb3\xc1\xa4\xc1\xa4\xba\xb8\xb0\xa1 \xbe\xf8\xbd\xc0\xb4\xcf\xb4\xd9.\n");
				return;
			}
			PACKET_GUILD_LIST_HEADER posHeader;
			posHeader.PacketLength = (short)(posSize * 28 + 4);
			posHeader.PacketType = HEADER_ZC_POSITION_ID_NAME_INFO;
			char posBuf[3072] = {0};
			guild->GetGuildPosID(posBuf, sizeof(posBuf));
			g_characterMgr.SendMsg((CCharacter *)0, AID, CM_SEND_PACKET, 4, (int)&posHeader, 0, MSGpar::CVar());
			g_characterMgr.SendMsg((CCharacter *)0, AID, CM_SEND_PACKET, posSize * 28, (int)posBuf, 0, MSGpar::CVar());
			PACKET_GUILD_LIST_HEADER mHeader;
			mHeader.PacketType = 0xa86;
			mHeader.PacketLength = (short)(mSize * sizeof(GUILD_MEMBER_INFO) + 4);
			char mBuf[8816] = {0};
			if (guild->GetGuildMInfo(mBuf, sizeof(mBuf)) == 0)
				break;
			g_characterMgr.SendMsg((CCharacter *)0, AID, CM_SEND_PACKET, 4, (int)&mHeader, 0, MSGpar::CVar());
			g_characterMgr.SendMsg((CCharacter *)0, AID, CM_SEND_PACKET, mSize * sizeof(GUILD_MEMBER_INFO), (int)mBuf, 0, MSGpar::CVar());
			return;
		}
		break;
	case 4:
		if (timeGetTime() - m_ReqGuildMenuTime[2] >= 10000)
		{
			m_ReqGuildMenuTime[2] = timeGetTime();
			int GDID;
			m_pc->GetParameterValue(VAR_GDID, GDID);
			if (GDID == 0)
				break;
			CGuild *guild = g_ZGuildMgr.SearchGuild(GDID);
			if (guild == 0)
			{
				Trace("\xb7\xce\xb5\xf9\xb5\xc8 GDID\xb0\xa1 \xbe\xf8\xbd\xc0\xb4\xcf\xb4\xd9.\n");
				return;
			}
			unsigned long AID = m_pc->GetAccountID();
			if (AID == 0)
				break;
			int size = guild->GetGuildBanishSize();
			if (size == 0)
			{
				Trace("\xb5\xee\xb7\xcf\xb5\xc8 \xb1\xe6\xb5\xe5 Ban List\xb0\xa1 \xbe\xf8\xbd\xc0\xb4\xcf\xb4\xd9.\n");
				return;
			}
			PACKET_GUILD_LIST_HEADER header;
			header.PacketType = 0xa87;
			header.PacketLength = (short)(size * sizeof(GUILD_BAN_INFO) + 4);
			char buf[4440] = {0};
			guild->GetGuildBanishInfo(buf, sizeof(buf));
			g_characterMgr.SendMsg((CCharacter *)0, AID, CM_SEND_PACKET, 4, (int)&header, 0, MSGpar::CVar());
			g_characterMgr.SendMsg((CCharacter *)0, AID, CM_SEND_PACKET, size * sizeof(GUILD_BAN_INFO), (int)buf, 0, MSGpar::CVar());
			return;
		}
		break;
	case 2:
		if (timeGetTime() - m_ReqGuildMenuTime[3] >= 10000)
		{
			m_ReqGuildMenuTime[3] = timeGetTime();
			int GDID;
			m_pc->GetParameterValue(VAR_GDID, GDID);
			if (GDID == 0)
				break;
			CGuild *guild = g_ZGuildMgr.SearchGuild(GDID);
			if (guild == 0)
			{
				Trace("\xb7\xce\xb5\xf9\xb5\xc8 GDID\xb0\xa1 \xbe\xf8\xbd\xc0\xb4\xcf\xb4\xd9.\n");
				return;
			}
			unsigned long AID = m_pc->GetAccountID();
			if (AID == 0)
				break;
			int size = guild->GetGuildMPosSize();
			if (size == 0)
			{
				Trace("\xb5\xee\xb7\xcf\xb5\xc8 \xb1\xe6\xb5\xe5 \xc1\xf7\xc0\xa7 \xbc\xb3\xc1\xa4\xc1\xa4\xba\xb8\xb0\xa1 \xbe\xf8\xbd\xc0\xb4\xcf\xb4\xd9.\n");
				return;
			}
			PACKET_GUILD_LIST_HEADER posHeader;
			posHeader.PacketLength = (short)(size * 28 + 4);
			posHeader.PacketType = HEADER_ZC_POSITION_ID_NAME_INFO;
			char posBuf[3072] = {0};
			guild->GetGuildPosID(posBuf, sizeof(posBuf));
			g_characterMgr.SendMsg((CCharacter *)0, AID, CM_SEND_PACKET, 4, (int)&posHeader, 0, MSGpar::CVar());
			g_characterMgr.SendMsg((CCharacter *)0, AID, CM_SEND_PACKET, size * 28, (int)posBuf, 0, MSGpar::CVar());
			PACKET_GUILD_LIST_HEADER header;
			header.PacketType = HEADER_ZC_POSITION_INFO;
			header.PacketLength = (short)(size * 16 + 4);
			char buf[3072] = {0};
			guild->GetGuildMPosition(buf, sizeof(buf));
			g_characterMgr.SendMsg((CCharacter *)0, AID, CM_SEND_PACKET, 4, (int)&header, 0, MSGpar::CVar());
			g_characterMgr.SendMsg((CCharacter *)0, AID, CM_SEND_PACKET, size * 16, (int)buf, 0, MSGpar::CVar());
		}
		break;
	case 6:
		{
			int GDID = 0;
			m_pc->GetParameterValue(VAR_GDID, GDID);
			if (GDID == 0)
				break;
			CZGuildInfo *guild = (CZGuildInfo *)g_ZGuildMgr.SearchGuild(GDID);
			if (guild == 0)
				break;
			guild->SendGuildNotice(m_pc->GetAccountID());
			return;
		}
	case 3:
		if (m_pc->m_characterInfo.GuildID == 0)
			break;
		{
			CZGuildInfo *guild = (CZGuildInfo *)g_ZGuildMgr.SearchGuild(m_pc->m_characterInfo.GuildID);
			if (guild == 0)
				break;
			guild->NotifySkillInfo(m_pc->GetAccountID());
		}
		break;
	}
}

// ---- OnReqGuildEmblemImg (draft: 1)
void CPCPacketHandler::OnReqGuildEmblemImg(int)
{
	PACKET_CZ_REQ_GUILD_EMBLEM_IMG packet;
	PACKET_ZC_GUILD_EMBLEM_IMG reply;
	m_recvQueue->GetData(6, (char *)&packet);
	return;
}

// OFFSET: 0x0051C597
// FUNCTION: fn_06094
void CPCPacketHandler::OnReqChangeMemberPos(int len)
{
	int GDID;
	PACKET_ZI_GUILD_HEADER_GID header;
	if (len <= 1024 && 4 < (unsigned int)len)
	{
		char buf[1024] = {0};
		m_recvQueue->GetData(len, buf);
		GDID = 0;
		m_pc->GetParameterValue(VAR_GDID, GDID);
		if (GDID == 0)
			return;
		CGuild *guild = g_ZGuildMgr.SearchGuild(GDID);
		if (guild == 0)
			return;
		if (guild->IsMaster(m_pc->GetCharacterID()) == 0)
			return;
		if (m_pc->IsItPossible(48) != 0)
		{
			m_pc->SendZCMsg(MSI_GUILD_POSITION_CHANGE_NOT_PERMITTED_MAP);
			return;
		}
		char data[1024] = {0};
		const int size = len - 4;
		if ((unsigned int)(size - 12) < 12)
		{
			struct { unsigned long AID; unsigned long GID; int positionID; } member;
			memcpy_s(&member, sizeof(member), buf + 4, sizeof(member));
			if (member.positionID == 0)
			{
				if (CSiegeMgr::GetObj()->IsSiege(1) == true || CSiegeMgr::GetObj()->IsSiege(2) == true || CSiegeMgr::GetObj()->IsSiege(3) == true)
				{
					m_pc->SendZCMsg(0xb93);
					return;
				}
				const int now = (int)time(NULL);
				const int last = guild->GetLastMasterChangeTime();
				if (last != 0 && now - last < 86400)
				{
					m_pc->SendZCMsg(0xb94);
					return;
				}
			}
		}
		memcpy_s(data, sizeof(data), buf + 4, size);
		const unsigned long tick = GetTickCount();
		const unsigned long lastTick = (unsigned long)m_pc->m_InstantVar((CInstantVar::enumVAR)0x89);
		if (lastTick != 0 && GetTickCount() - lastTick < 250)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x495e,
				"Guild position changed packet received faster than 250ms.( %dms ) AID(%d) GID(%d)", tick - lastTick,
				m_pc->GetAccountID(), m_pc->GetCharacterID());
			m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x495f, 4, timeGetTime());
			return;
		}
		m_pc->m_InstantVar((CInstantVar::enumVAR)0x89, (int)GetTickCount());
		header.AID = m_pc->GetAccountID();
		header.GID = m_pc->GetCharacterID();
		header.GDID = GDID;
		header.PacketType = HEADER_ZI_REQ_CHANGE_MEMBERPOS;
		header.PacketLength = (short)(size + 16);
		g_characterMgr.SendToIServer(16, (char *)&header);
		g_characterMgr.SendToIServer(size, data);
	}
	else
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x491b, 4, timeGetTime());
}

// ---- OnReqOpenMemberInfo (draft: 1)
// OFFSET: 0x0051EB02
// FUNCTION: fn_06128
void CPCPacketHandler::OnReqOpenMemberInfo(int len)
{
	int GDID;
	PACKET_ZI_GUILD_HEADER header;
	if (len <= 1024 && 4 < (unsigned int)len)
	{
		char buf[1024] = {0};
		m_recvQueue->GetData(len, buf);
		GDID = 0;
		m_pc->GetParameterValue(VAR_GDID, GDID);
		if (GDID == 0)
			return;
		char data[1024] = {0};
		int size = len - 4;
		memcpy_s(data, sizeof(data), buf + 4, size);
		header.GDID = GDID;
		header.PacketType = HEADER_ZI_REQ_GUILD_POSITION_INFO;
		header.PacketLength = (short)(size + 12);
		g_characterMgr.SendToIServer(12, (char *)&header);
		g_characterMgr.SendToIServer(size, data);
	}
	else
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 18814, 4, timeGetTime());
}

// ---- OnReqLeaveGuild (draft: 1)
// OFFSET: 0x0051DB19
// FUNCTION: fn_06118
void CPCPacketHandler::OnReqLeaveGuild()
{
	PACKET_ZI_REQ_LEAVE_GUILD request;
	PACKET_CZ_REQ_LEAVE_GUILD packet;
	m_recvQueue->GetData(54, (char *)&packet);
	if (m_pc->m_mapRes == NULL)
		return;
	if (m_pc->m_mapRes->IsAgit() == true && CSiegeMgr::GetObj()->IsSiege(m_pc->IsItPossible(0x20)) == true)
		return;
	if (CGVar::GetObj()->IsAgainstServerSiegeWarfare())
	{
		m_pc->SendZCMsg(MSI_AGAINSTSERVERSIEGEWARFARE_RESTRICTION);
		return;
	}
	if (m_pc->IsItPossible(46) != 0)  // MAPPROPERTY_PREVENT_GUILD_LEAVE
	{
		m_pc->SendZCMsg(MSI_GUILD_LEAVE_GUILD_NOT_PERMITTED_MAP);
		return;
	}
	if (m_pc->m_isGuildStoreOpen == true)
		return;
	request.GDID = packet.GDID;
	request.AID = m_pc->GetAccountID();
	request.GID = m_pc->GetCharacterID();
	request.PacketType = HEADER_ZI_REQ_LEAVE_GUILD;
	memcpy_s(request.reasonDesc, 40, packet.reasonDesc, 40);
	g_characterMgr.SendToIServer(54, (char *)&request);
}

// ---- OnReqBanGuild (draft: 1)
// OFFSET: 0x0051C25C
// FUNCTION: fn_06092
void CPCPacketHandler::OnReqBanGuild()
{
	int GDID;
	PACKET_CZ_REQ_BAN_GUILD packet;
	PACKET_ZI_REQ_BAN_GUILD request;
	m_recvQueue->GetData(54, (char *)&packet);
	if (m_pc->m_mapRes == NULL)
		return;
	if (m_pc->m_mapRes->IsAgit() == true && CSiegeMgr::GetObj()->IsSiege(m_pc->IsItPossible(0x20)) == true)
		return;
	if (CGVar::GetObj()->IsAgainstServerSiegeWarfare())
	{
		m_pc->SendZCMsg(MSI_AGAINSTSERVERSIEGEWARFARE_RESTRICTION);
		return;
	}
	if (m_pc->IsItPossible(47) != 0)  // MAPPROPERTY_PREVENT_GUILD_EXPEL
	{
		m_pc->SendZCMsg(MSI_GUILD_EXPEL_GUILD_NOT_PERMITTED_MAP);
		return;
	}
	GDID = 0;
	m_pc->GetParameterValue(VAR_GDID, GDID);
	if (GDID == 0)
		return;
	CGuild *guild = g_ZGuildMgr.SearchGuild(GDID);
	if (guild == 0)
		return;
	if (guild->isPenaltyRight(m_pc->GetCharacterID()) == 0)
		return;
	request.AID = packet.AID;
	request.GID = packet.GID;
	request.GDID = packet.GDID;
	request.MyGID = m_pc->GetCharacterID();
	request.PacketType = HEADER_ZI_REQ_BAN_GUILD;
	memcpy_s(request.reasonDesc, 40, packet.reasonDesc, 40);
	g_characterMgr.SendToIServer(82, (char *)&request);
}

// ---- OnReqDisorganizeGuild
// OFFSET: 0x0051CAE0
// FUNCTION: fn_06101
void CPCPacketHandler::OnReqDisorganizeGuild()
{
	PACKET_CZ_REQ_DISORGANIZE_GUILD packet;
	PACKET_ZI_REQ_DISORGANIZE_GUILD request;
	m_recvQueue->GetData(42, (char *)&packet);
	if (g_isGuildDelete == 0)
		return;
	if (m_pc->IsItPossible(44) != 0)  // MAPPROPERTY_PREVENT_GUILD_DISORGANIZE
	{
		m_pc->SendZCMsg(MSI_GUILD_DISORGANIZE_GUILD_NOT_PERMITTED_MAP);
		return;
	}
	int GDID = 0;
	m_pc->GetParameterValue(VAR_GDID, GDID);
	if (GDID == 0)
		return;
	CGuild *guild = g_ZGuildMgr.SearchGuild(GDID);
	if (guild == 0)
		return;
	if (guild->IsMaster(m_pc->GetCharacterID()) == 0)
		return;
	if (CGVar::GetObj()->IsAgainstServerSiegeWarfare())
	{
		m_pc->SendZCMsg(MSI_AGAINSTSERVERSIEGEWARFARE_RESTRICTION);
		return;
	}
	m_pc->CloseGuildStore(false);
	request.GDID = GDID;
	request.AID = m_pc->GetAccountID();
	request.GID = m_pc->GetCharacterID();
	memcpy_s(request.key, 40, packet.key, 40);
	request.PacketType = HEADER_ZI_REQ_DISORGANIZE_GUILD;
	g_characterMgr.SendToIServer(54, (char *)&request);
	for (int i = 0; i < 4; i++)
		m_ReqGuildMenuTime[i] = timeGetTime() - 10000;
	m_pc->m_pcSkill.ResetGDMasterParamList();
}

// ---- OnReqChangeGuildPositionInfo (draft: 1)
// OFFSET: 0x0051C3A7
// FUNCTION: fn_06093
void CPCPacketHandler::OnReqChangeGuildPositionInfo(int len)
{
	int GDID;
	PACKET_ZI_GUILD_HEADER header;
	int size = len - 4;
	if (size % sizeof(GUILD_REG_POSITION_INFO) != 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x4a53, 4, timeGetTime());
		return;
	}
	if (size <= 0 || len > 1024)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x4a58, 4, timeGetTime());
		return;
	}
	char buf[1024] = {0};
	m_recvQueue->GetData(len, buf);
	GDID = 0;
	m_pc->GetParameterValue(VAR_GDID, GDID);
	if (GDID == 0)
		return;
	char data[1024] = {0};
	memcpy_s(data, sizeof(data), buf + 4, size);
	const unsigned long now = GetTickCount();
	const int last = m_pc->GetInstantVar(CInstantVar::GUILD_POSITION_TIME);
	if (last != 0)
	{
		const unsigned long elapsed = now - last;
		if (elapsed < 250)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x4a6d,
				"Guild position changed packet received faster than 250ms.( %dms ) AID(%d) GID(%d)", elapsed,
				m_pc->GetAccountID(), m_pc->GetCharacterID());
			m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x4a6e, 4, timeGetTime());
			return;
		}
	}
	m_pc->SetInstantVar(CInstantVar::GUILD_POSITION_TIME, (int)GetTickCount());
	header.GDID = GDID;
	header.AID = m_pc->GetAccountID();
	header.PacketType = HEADER_ZI_REQ_GUILD_POSITION_INFO;
	header.PacketLength = (short)(size + 12);
	g_characterMgr.SendToIServer(12, (char *)&header);
	g_characterMgr.SendToIServer(size, data);
}

// OFFSET: 0x0051DBFE
// FUNCTION: fn_06119
void CPCPacketHandler::OnReqMakeGuild()
{
	PACKET_CZ_REQ_MAKE_GUILD packet;
	m_recvQueue->GetData(30, (char *)&packet);
	if (m_pc->GetEffective(EFST_CLAN_INFO, 0) != 0)
		return;
	if (m_pc->IsItPossible(43) != 0)
	{
		PACKET_ZC_RESULT_MAKE_GUILD result;
		result.PacketType = HEADER_ZC_RESULT_MAKE_GUILD;
		result.result = 4;
		m_pc->Send(3, (char *)&result);
		return;
	}
	packet.GName[23] = 0;
	if (g_ForeignCode != 4)
	{
		if (packet.GName[0] == ' ')
			return;
		if (packet.GName[strlen(packet.GName) - 1] == ' ')
			return;
		if (g_ForeignCode != 4)
		{
			for (int i = 0; i < 7; i++)
			{
				if (IsDBCSLeadByte(packet.GName[i]))
					i++;
			}
		}
	}
	if (CGVar::GetObj()->IsAgainstServerSiegeWarfare())
	{
		m_pc->SendZCMsg(MSI_AGAINSTSERVERSIEGEWARFARE_RESTRICTION);
		return;
	}
	for (unsigned int j = 0; j < strlen(packet.GName); j++)
	{
		if (packet.GName[j] == '#')
			return;
	}
	if (m_pc->ConsumeItemForSkill(714, 1) == 0)
	{
		PACKET_ZC_RESULT_MAKE_GUILD result;
		result.PacketType = HEADER_ZC_RESULT_MAKE_GUILD;
		result.result = 3;
		m_pc->Send(3, (char *)&result);
		return;
	}
	m_pc->m_pcitemInventoryMgr.InsertEmpeliumItem(714);
	PACKET_ZI_REQ_MAKE_GUILD request = { 0 };
	request.PacketType = 0x2ef6;
	request.AID = m_pc->GetAccountID();
	request.GID = m_pc->GetCharacterID();
	memcpy_s(request.GName, 24, packet.GName, 24);
	g_characterMgr.SendToIServer(sizeof(request), (char *)&request);
}

// OFFSET: 0x0051D9B4
// FUNCTION: fn_06116
void CPCPacketHandler::OnReqJoinGuild()
{
	int GDID;
	PACKET_CZ_REQ_JOIN_GUILD packet;
	PACKET_ZI_REQ_JOIN_GUILD request;
	m_recvQueue->GetData(14, (char *)&packet);
	if (m_pc->m_mapRes == NULL)
		return;
	if (m_pc->m_mapRes->IsAgit() == true && CSiegeMgr::GetObj()->IsSiege(m_pc->IsItPossible(0x20)) == true)
		return;
	if (m_pc->GetEffective(EFST_CLAN_INFO, 0) != 0)
		return;
	if (m_pc->IsItPossible(45) != 0)
	{
		m_pc->SendZCMsg(MSI_GUILD_JOIN_GUILD_NOT_PERMITTED_MAP);
		return;
	}
	GDID = 0;
	m_pc->GetParameterValue(VAR_GDID, GDID);
	if (GDID == 0)
		return;
	CGuild *guild = g_ZGuildMgr.SearchGuild(GDID);
	if (guild == 0)
		return;
	if (guild->isJoinRight(m_pc->GetCharacterID()) == 0)
		return;
	if (CGVar::GetObj()->IsAgainstServerSiegeWarfare())
	{
		m_pc->SendZCMsg(MSI_AGAINSTSERVERSIEGEWARFARE_RESTRICTION);
		return;
	}
	request.AID = packet.AID;
	request.MyAID = packet.MyAID;
	CCharacter *other = g_characterMgr.FindCharacter(packet.AID, 0);
	if (other != NULL)
	{
		int otherGID = 0;
		other->GetParameterValue(VAR_CHARACTERID, otherGID);
		request.GID = otherGID;
		request.MyGID = packet.MyGID;
		request.PacketType = HEADER_ZI_REQ_JOIN_GUILD;
		g_characterMgr.SendToIServer(18, (char *)&request);
	}
}

// ---- OnJoinGuild
// ASB6 0x4cdbab
// OFFSET: 0x005131A3
// FUNCTION: fn_05919
void CPCPacketHandler::OnClanChat(int len)
{
	char* buf = (char*)_malloca(len);
	if (buf == NULL)
		return;
	m_recvQueue->GetData(len, buf);
	if (((PACKET_CZ_CLAN_CHAT*)buf)->PacketLength != len)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x65cc, 4, timeGetTime());
		_freea(buf);
		return;
	}
	const int length = len - (int)sizeof(PACKET_CZ_CLAN_CHAT);
	if (length > 219)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x65d4, 4, timeGetTime());
		_freea(buf);
		return;
	}
	buf += sizeof(PACKET_CZ_CLAN_CHAT);
	buf[length - 1] = '\0';
	CClanSystem::GetObj()->SendChat(m_pc, buf, length);
	_freea(buf);
}

// An invitation by name: the invited player can be on another zone (ASB6 0x4cd905)
// OFFSET: 0x00516627
// FUNCTION: fn_05988
void CPCPacketHandler::OnCZ_REQ_JOIN_GUILD2(const PACKET_CZ_REQ_JOIN_GUILD2& in_packet)
{
	CMapRes* const mapRes = m_pc->m_mapRes;
	if (mapRes == NULL)
		return;
	if (mapRes->IsAgit() && CSiegeMgr::GetObj()->IsSiege(m_pc->IsItPossible(0x20)) == true)
	{
		m_pc->SendZCMsg(MSI_JOINGUILD_REQ_USER_IN_SIEGEMAP);
		return;
	}
	if (m_pc->GetEffective(EFST_CLAN_INFO, 0) != 0)
		return;
	if (m_pc->IsItPossible(45) != 0)  // MAPPROPERTY_PREVENT_GUILD_JOIN
	{
		m_pc->SendZCMsg(MSI_GUILD_JOIN_GUILD_NOT_PERMITTED_MAP);
		return;
	}
	PACKET_ZI_REQ_JOIN_GUILD2 request = { 0 };
	request.PacketType = HEADER_ZI_REQ_JOIN_GUILD2;
	request.AID = m_pc->GetAccountID();
	request.GID = m_pc->m_characterInfo.characterID;
	memcpy_s(request.receiverName, 24, in_packet.receiverName, 24);
	g_characterMgr.SendToIServer(sizeof(request), (char *)&request);
}

// OFFSET: 0x0051A49B
// FUNCTION: fn_06055
void CPCPacketHandler::OnJoinGuild()
{
	PACKET_CZ_JOIN_GUILD packet;
	PACKET_ZI_JOIN_GUILD request;
	m_recvQueue->GetData(10, (char *)&packet);
	if (m_pc->m_mapRes == NULL)
		return;
	if (m_pc->m_mapRes->IsAgit() == true && CSiegeMgr::GetObj()->IsSiege(m_pc->IsItPossible(0x20)) == true)
		return;
	if (m_pc->GetEffective(EFST_CLAN_INFO, 0) != 0)
		return;
	if (CGVar::GetObj()->IsAgainstServerSiegeWarfare())
	{
		m_pc->SendZCMsg(MSI_AGAINSTSERVERSIEGEWARFARE_RESTRICTION);
		return;
	}
	unsigned long GID = m_pc->GetCharacterID();
	request.PacketType = 0x2ef9;
	request.AID = m_pc->GetAccountID();
	request.GDID = packet.GDID;
	request.GID = GID;
	request.answer = packet.answer;
	g_characterMgr.SendToIServer(sizeof(request), (char *)&request);
}

// OFFSET: 0x00519B96
// FUNCTION: fn_06046
void CPCPacketHandler::OnGiveMannerPoint()
{
	PACKET_CZ_REQ_GIVE_MANNER_POINT packet;
	m_recvQueue->GetData(9, (char *)&packet);
	if (packet.type == 2)
	{
		int manner;
		PACKET_ZC_ACK_GIVE_MANNER_POINT result;
		m_pc->GetParameterValue(VAR_HONOR, manner);
		if (packet.point == 60)
		{
			int count;
			m_pc->GetParameterValue(VAR_HP, count);
			if (count > 1)
			{
				COMMAND_QUEUE cmd;
				cmd.commandID = ATTACKED_IN;
				cmd.executionTime = timeGetTime() + 500;
				cmd.sender = m_pc->GetAccountID();
				cmd.par1 = count - 1;
				cmd.par2 = 1;
				m_pc->InsertCommand(&cmd);
			}
			if (IsSetting(1) == 0)
				return;
			result.PacketType = HEADER_ZC_ACK_GIVE_MANNER_POINT;
			result.result = 4;
			m_pc->Send(6, (char *)&result);
			g_characterMgr.SendMsg(m_pc, m_pc, CM_NOTIFY_MANNER_POINT_GIVEN, 1, packet.point, 0, MSGpar::CVar());
		}
		else
		{
			if (manner < -60)
				return;
			if (manner - packet.point <= -60)
				packet.point = manner + 60;
			if (IsSetting(1) == 0)
				return;
			result.PacketType = HEADER_ZC_ACK_GIVE_MANNER_POINT;
			result.result = 4;
			m_pc->Send(6, (char *)&result);
			g_characterMgr.SendMsg(m_pc, m_pc, CM_NOTIFY_MANNER_POINT_GIVEN, 1, packet.point, 0, MSGpar::CVar());
		}
	}
	else if (packet.type == 0 || packet.type == 1)
	{
		if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), 10) == 0)
			return;
		if (g_skillTypeInfoMgr.SendMsg(m_pc, SKID_NV_BASIC, SM_REQ_EMOTION, m_pc->m_pcSkill.GetSkillLevel(SKID_NV_BASIC, 0), 0, 0, MSGpar::CVar()) == 0)
			m_pc->m_pcSkill.GetSkillLevel(SKID_SU_BASIC_SKILL, 0);
		CPC *other = (CPC *)g_characterMgr.FindCharacter(packet.otherAID, 0);
		if (other == 0)
			return;
		if (other->GetAccountID() != m_pc->GetAccountID())
		{
			PACKET_ZC_ACK_GIVE_MANNER_POINT result;
			result.PacketType = HEADER_ZC_ACK_GIVE_MANNER_POINT;
			int value = 0;
			other->GetParameterValue(VAR_CHARACTERID, value);
			result.result = 0;
			if (IsSetting(1) != 0)
				result.result = 0;
			m_pc->Send(6, (char *)&result);
			if (result.result == 0)
			{
				result.result = (packet.point < 0) ? 3 : 5;
				other->Send(6, (char *)&result);
				g_characterMgr.SendMsg(m_pc, other, CM_NOTIFY_MANNER_POINT_GIVEN, (unsigned char)packet.type, packet.point, 0, MSGpar::CVar());
			}
		}
	}
	else
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 19619, 4, timeGetTime());
}

// ---- OnGuildNotice (draft: 1)
// OFFSET: 0x00519F10
// FUNCTION: fn_06048
void CPCPacketHandler::OnGuildNotice()
{
	PACKET_CZ_GUILD_NOTICE packet;
	PACKET_ZI_GUILD_NOTICE request;
	m_recvQueue->GetData(186, (char *)&packet);
	if (packet.GDID == 0)
		return;
	const int gdid = packet.GDID;
	if (g_ZGuildMgr.SearchGuild(gdid) == 0)
		return;
	request.GDID = packet.GDID;
	request.PacketType = HEADER_ZI_GUILD_NOTICE;
	memcpy_s(request.notice, 120, packet.notice, 120);
	memcpy_s(request.subject, 60, packet.subject, 60);
	g_characterMgr.SendToIServer(186, (char *)&request);
}

// ---- OnGuildChat (draft: 1)
// OFFSET: 0x00513B9F
// FUNCTION: fn_05933
void CPCPacketHandler::OnGuildChat(const char* in_pPacket)  // 0x513b9f
{
#pragma pack(push, 1)
	struct PACKET_ZI_GUILD_CHAT7 { short PacketType; unsigned short PacketLength; int GDID; char text[1]; };
#pragma pack(pop)
	int GDID = 0;
	m_pc->GetParameterValue(VAR_GDID, GDID);
	if (GDID == 0 || m_pc->IsBadGuy() != 0)
		return;
	if (m_pc->IsItPossible(0x26) != 0)
	{
		m_pc->SendZCMsg(MSI_NO_CHATTING);
		return;
	}
	const int textLen = *(const unsigned short*)(in_pPacket + 2) - 4;
	const char* const text = in_pPacket + 4;
	if (textLen > 361)
		return;
	const int size = textLen + 8;
	PACKET_ZI_GUILD_CHAT7* packet = (PACKET_ZI_GUILD_CHAT7*)_malloca(size);
	if (packet == NULL)
		return;
	packet->PacketType = HEADER_ZI_GUILD_CHAT;
	packet->PacketLength = (unsigned short)size;
	packet->GDID = GDID;
	memcpy_s(packet->text, size - 8, text, textLen);
	g_characterMgr.SendToIServer(packet->PacketLength, (char*)packet);
	_freea(packet);
}

// ---- OnReqAllyGuild (draft: 1)
// OFFSET: 0x0051C0D9
// FUNCTION: fn_06091
void CPCPacketHandler::OnReqAllyGuild()
{
	int myGDID;
	int otherGDID;
	PACKET_CZ_REQ_ALLY_GUILD packet;
	PACKET_ZC_REQ_ALLY_GUILD reply;
	m_recvQueue->GetData(14, (char *)&packet);
	myGDID = 0;
	m_pc->GetParameterValue(VAR_GDID, myGDID);
	if (myGDID == 0)
		return;
	if (CSiegeMgr::GetObj()->IsSiege(m_pc->IsItPossible(0x20)) == true)
		return;
	CGuild *myGuild = g_ZGuildMgr.SearchGuild(myGDID);
	if (myGuild == 0)
		return;
	if (myGuild->GetAllyCount() >= 3)
	{
		SendAckReqAllyGuild(packet.MyAID, 4);
		return;
	}
	CPC *other = (CPC *)g_characterMgr.FindCharacter(packet.AID, 0);
	if (other == 0)
		return;
	otherGDID = 0;
	other->GetParameterValue(VAR_GDID, otherGDID);
	if (otherGDID <= 0)
		return;
	if (myGDID == otherGDID)
		return;
	CGuild *otherGuild = g_ZGuildMgr.SearchGuild(otherGDID);
	if (otherGuild == 0)
		return;
	if (otherGuild->GetAllyCount() >= 3)
	{
		SendAckReqAllyGuild(packet.MyAID, 3);
		return;
	}
	if (CGVar::GetObj()->IsAgainstServerSiegeWarfare())
	{
		m_pc->SendZCMsg(MSI_AGAINSTSERVERSIEGEWARFARE_RESTRICTION);
		return;
	}
	if (myGuild->FindAllyGuild(otherGDID) != 0 && otherGuild->FindAllyGuild(myGDID) != 0)
	{
		SendAckReqAllyGuild(packet.MyAID, 0);
		return;
	}
	reply.PacketType = HEADER_ZC_REQ_ALLY_GUILD;
	reply.otherAID = packet.MyAID;
	if (myGuild->m_guildName == 0)
		return;
	memcpy_s(reply.guildName, 24, myGuild->m_guildName, 24);
	g_characterMgr.SendMsg((CCharacter *)0, packet.AID, CM_SEND_PACKET, 30, (int)&reply, 0 , MSGpar::CVar());
}

// ---- OnAllyGuild (draft: 1)
// OFFSET: 0x005125B5
// FUNCTION: fn_05901
void CPCPacketHandler::OnAllyGuild()
{
	int otherGDID;
	int myGDID;
	PACKET_CZ_ALLY_GUILD packet;
	PACKET_ZI_ALLY_GUILD request;
	m_recvQueue->GetData(10, (char *)&packet);
	if (packet.answer == 0)
	{
		SendAckReqAllyGuild(packet.otherAID, 1);
		return;
	}
	CPC *other = (CPC *)g_characterMgr.FindCharacter(packet.otherAID, 0);
	if (other == 0)
		return;
	if (CSiegeMgr::GetObj()->IsSiege(m_pc->IsItPossible(0x20)) == true)
		return;
	if (CGVar::GetObj()->IsAgainstServerSiegeWarfare())
	{
		m_pc->SendZCMsg(MSI_AGAINSTSERVERSIEGEWARFARE_RESTRICTION);
		return;
	}
	unsigned long otherGID = other->GetCharacterID();
	otherGDID = 0;
	other->GetParameterValue(VAR_GDID, otherGDID);
	request.PacketType = HEADER_ZI_ALLY_GUILD;
	request.answer = packet.answer;
	request.otherAID = packet.otherAID;
	request.otherGDID = otherGDID;
	request.otherGID = otherGID;
	request.myAID = m_pc->GetAccountID();
	request.myGID = m_pc->GetCharacterID();
	myGDID = 0;
	m_pc->GetParameterValue(VAR_GDID, myGDID);
	if (myGDID == 0)
		return;
	request.myGDID = myGDID;
	g_characterMgr.SendToIServer(30, (char *)&request);
}

// ---- SendAckReqAllyGuild (draft: 1)
// OFFSET: 0x00523A3B
// FUNCTION: fn_06180
void CPCPacketHandler::SendAckReqAllyGuild(unsigned long aid, unsigned char result)
{
	PACKET_ZC_ACK_REQ_ALLY_GUILD packet;
	packet.answer = result;
	packet.PacketType = HEADER_ZC_ACK_REQ_ALLY_GUILD;
	g_characterMgr.SendMsg((CCharacter *)0, aid, CM_SEND_PACKET, 3, (int)&packet, 0, MSGpar::CVar());
}

// ---- OnReqItemIdentify (draft: 1)
void CPCPacketHandler::OnReqItemIdentify()
{
	PACKET_CZ_REQ_ITEMIDENTIFY packet;
	m_recvQueue->GetData(4, (char *)&packet);
	m_pc->ReqItemIdentify(packet.index);
}

// ---- OnReqItemCompositionList (draft: 1)
void CPCPacketHandler::OnReqItemCompositionList()
{
	PACKET_CZ_REQ_ITEMCOMPOSITION_LIST packet;
	m_recvQueue->GetData(4, (char *)&packet);
	m_pc->ReqItemCompositionList(packet.cardIndex);
}

// ---- OnReqItemComposition (draft: 1)
void CPCPacketHandler::OnReqItemComposition()
{
	PACKET_CZ_REQ_ITEMCOMPOSITION packet;
	m_recvQueue->GetData(6, (char *)&packet);
	Trace("Recieved composition packet...\n");
	m_pc->ReqItemComposition(packet.cardIndex, packet.equipIndex);
}

// ---- OnReqHostileGuild (draft: 1)
// OFFSET: 0x0051D76B
// FUNCTION: fn_06110
void CPCPacketHandler::OnReqHostileGuild()
{
	int myGDID;
	int otherGDID;
	PACKET_CZ_REQ_HOSTILE_GUILD packet;
	PACKET_ZI_REQ_HOSTILE_GUILD request;
	m_recvQueue->GetData(6, (char *)&packet);
	unsigned long AID = m_pc->GetAccountID();
	if (AID == 0)
		return;
	myGDID = 0;
	m_pc->GetParameterValue(VAR_GDID, myGDID);
	if (myGDID == 0)
		return;
	CGuild *myGuild = g_ZGuildMgr.SearchGuild(myGDID);
	if (myGuild == 0)
		return;
	if (myGuild->GetHostileCount() >= 3)
	{
		SendAckReqHostileGuild(AID, 1);
		return;
	}
	CPC *other = (CPC *)g_characterMgr.FindCharacter(packet.AID, 0);
	if (other == 0)
		return;
	otherGDID = 0;
	other->GetParameterValue(VAR_GDID, otherGDID);
	if (otherGDID <= 0)
		return;
	if (myGDID == otherGDID)
		return;
	if (myGuild->FindHostileGuild(otherGDID) != 0)
	{
		SendAckReqHostileGuild(AID, 2);
		return;
	}
	if (CGVar::GetObj()->IsAgainstServerSiegeWarfare())
	{
		m_pc->SendZCMsg(MSI_AGAINSTSERVERSIEGEWARFARE_RESTRICTION);
		return;
	}
	request.OtherGDID = otherGDID;
	request.GDID = myGDID;
	request.AID = AID;
	request.PacketType = HEADER_ZI_REQ_HOSTILE_GUILD;
	g_characterMgr.SendToIServer(14, (char *)&request);
}

// ---- SendAckReqHostileGuild (draft: 1)
// OFFSET: 0x00523A6C
// FUNCTION: fn_06181
void CPCPacketHandler::SendAckReqHostileGuild(unsigned long aid, unsigned char result)
{
	PACKET_ZC_ACK_REQ_HOSTILE_GUILD packet;
	packet.result = result;
	packet.PacketType = HEADER_ZC_ACK_REQ_HOSTILE_GUILD;
	g_characterMgr.SendMsg((CCharacter *)0, aid, CM_SEND_PACKET, 3, (int)&packet, 0, MSGpar::CVar());
}

// ---- OnReqDeleteRelatedGuild (draft: 1)
// OFFSET: 0x0051C9E3
// FUNCTION: fn_06099
void CPCPacketHandler::OnReqDeleteRelatedGuild()
{
	int GDID;
	PACKET_CZ_REQ_DELETE_RELATED_GUILD packet;
	PACKET_ZI_REQ_DELETE_RELATED_GUILD request;
	m_recvQueue->GetData(10, (char *)&packet);
	if (CGVar::GetObj()->IsAgainstServerSiegeWarfare())
	{
		m_pc->SendZCMsg(MSI_AGAINSTSERVERSIEGEWARFARE_RESTRICTION);
		return;
	}
	GDID = 0;
	m_pc->GetParameterValue(VAR_GDID, GDID);
	if (GDID == 0)
		return;
	if (CSiegeMgr::GetObj()->IsSiege(m_pc->IsItPossible(0x20)) == true)
		return;
	request.OpponentGDID = packet.OpponentGDID;
	request.GDID = GDID;
	request.Relation = packet.Relation;
	request.PacketType = HEADER_ZI_REQ_DELETE_RELATED_GUILD;
	g_characterMgr.SendToIServer(14, (char *)&request);
}

// ---- OnReqDisconnect (draft: 1)
// OFFSET: 0x0051CA8D
// FUNCTION: fn_06100
void CPCPacketHandler::OnReqDisconnect()
{
	PACKET_CZ_REQ_DISCONNECT packet;
	char reply[4];
	m_recvQueue->GetData(4, (char *)&packet);
	*(short *)reply = HEADER_ZC_ACK_REQ_DISCONNECT;
	if (m_pc->IsDisconnectable() != 0)
	{
		*(short *)(reply + 2) = 0;
		m_pc->DisableAllCommand();
		Trace("Disconnect OK Message\n");
	}
	else
	{
		*(short *)(reply + 2) = 1;
		Trace("DISCONNEDT impossible MESSANGE\n");
	}
	m_pc->Send(4, reply);
}

// ---- OnReqMakingItem (draft: 1)
// OFFSET: 0x0051DDA2
// FUNCTION: fn_06120
void CPCPacketHandler::OnReqMakingItem()
{
	char packet[2 + sizeof(MAKABLEITEM_INFO)];
	m_recvQueue->GetData(sizeof(packet), packet);
	if (*(int *)(packet + 2) != 0 &&
		 m_pc->m_makingItemFlag != 0)
	{
		// pure job 0xfd6 is the rune knight line, 0xfdb the guillotine cross line; category 18 is the alchemist line
		int pureJob = GetPureJob(m_pc->m_characterInfo.job);
		if (pureJob == JT_RUNE_KNIGHT)
			m_pc->RK_ReqMakingItem((MAKABLEITEM_INFO *)(packet + 2));
		else if (GetPureJob(m_pc->m_characterInfo.job) == JT_GUILLOTINE_CROSS)
			m_pc->GC_ReqMakingItem(*(MAKABLEITEM_INFO *)(packet + 2));
		else if (CPC::GetCategorySecondJob(m_pc->m_characterInfo.job) == JT_ALCHEMIST)
			m_pc->AM_ReqMakingItem((MAKABLEITEM_INFO *)(packet + 2));
		else
			m_pc->ReqMakingItem((MAKABLEITEM_INFO *)(packet + 2));
	}
	m_pc->m_makingItemFlag = 0;
	m_pc->OnEnableItemMove(1);
	m_pc->m_lockCounter--;
}

// ---- ResetReqGuildTime (draft: 1)
// OFFSET: 0x00523851
// FUNCTION: fn_06177
void CPCPacketHandler::ResetReqGuildTime()
{
	m_ReqGuildEmblemTime = timeGetTime() - 10000;
	for (int i = 0; i < 4; i++)
		m_ReqGuildMenuTime[i] = timeGetTime() - 10000;
}

// OFFSET: 0x0051E183
// FUNCTION: fn_06122
void CPCPacketHandler::OnReqNameByGID(unsigned long in_GID)
{
#pragma pack(push, 1)
	struct PACKET_ZC_ACK_REQNAME_BYGID2 { short PacketType; short state; unsigned long GID; char name[24]; };
#pragma pack(pop)
	const short state = CCharacterNameDictionary::GetObj()->GetState(in_GID);
	switch (state)
	{
	case 0:
	case CCharacterNameDictionary::STATE_LOADING:
	case CCharacterNameDictionary::STATE_NOT_EXIST:
		{
			PACKET_ZC_ACK_REQNAME_BYGID2 packet = { 0 };
			packet.PacketType = 0xaf7;
			packet.GID = in_GID;
			packet.state = state;
			m_pc->Send(sizeof(packet), (char*)&packet);
		}
		break;
	case CCharacterNameDictionary::STATE_NOT_REQUESTED:
		{
			CCharacterNameDictionary::GetObj()->GetActorName(in_GID);
			PACKET_ZC_ACK_REQNAME_BYGID2 packet = { 0 };
			packet.PacketType = 0xaf7;
			packet.GID = in_GID;
			packet.state = CCharacterNameDictionary::STATE_LOADING;
			m_pc->Send(sizeof(packet), (char*)&packet);
		}
		break;
	default:
		{
			const char* const name = CCharacterNameDictionary::GetObj()->GetActorName(in_GID);
			if (name == NULL)
				return;
			PACKET_ZC_ACK_REQNAME_BYGID2 packet = { 0 };
			packet.PacketType = 0xaf7;
			packet.GID = in_GID;
			packet.state = state;
			memcpy_s(packet.name, 24, name, 24);
			m_pc->Send(sizeof(packet), (char*)&packet);
		}
		break;
	}
}

// ---- OnResetParameter (written)
// OFFSET: 0x0051F2B0
// FUNCTION: fn_06138
void CPCPacketHandler::OnResetParameter()
{
	short packet[2];
	m_recvQueue->GetData(4, (char *)packet);
	if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), 7) != 0)
	{
		if (packet[1] == 0)
		{
			g_characterMgr.SendMsg(m_pc, m_pc, CM_RESET_STAT, 0, 0, 0, MSGpar::CVar());
			m_pc->m_characterInfo.neverDie = 0;
			m_pc->m_pcClientUpdater.NotifyStatuePlusInfo();
			if (CPC::GetCategorySecondJob(m_pc->m_characterInfo.job) == JT_STAR || CPC::GetCategorySecondJob(m_pc->m_characterInfo.job) == JT_TAEKWON)
				m_pc->m_pcSkill.UpdateStarPlace("", 100);
		}
		else if (packet[1] == 1)
		{
			g_characterMgr.SendMsg(m_pc, m_pc, CM_RESET_SKILL, 0, 0, 0, MSGpar::CVar());
		}
	}
}

// ---- OnChangeMapType (written)
// OFFSET: 0x00518C1C
// FUNCTION: fn_06026
void CPCPacketHandler::OnChangeMapType()
{
	struct { short PacketType; short x; short y; short type; } packet;
	m_recvQueue->GetData(8, (char*)&packet);
	if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), 8) != 0)
	{
		g_errorLogs.CmtLog(m_pc->GetAccountID(), std::string(m_pc->m_characterInfo.characterName),
			std::string(m_pc->m_mapRes != NULL ? m_pc->m_mapRes->m_mapName : "unknown"), packet.x, packet.y, packet.type);
		if (packet.type == 0 || packet.type == 1 || packet.type == 5)
			InstanceCMapResMgr()->UpdateTileInfo(m_pc->m_mapRes, packet.x, packet.y, packet.type, 0);
	}
}

// ---- OnChangeEffectState (draft: 1)
// OFFSET: 0x00518A91
// FUNCTION: fn_06024
void CPCPacketHandler::OnChangeEffectState()
{
	PACKET_CZ_CHANGE_EFFECTSTATE packet;
	m_recvQueue->GetData(6, (char *)&packet);
	if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), 9) != 0)
	{
		if ((packet.EffectState & m_pc->GetEffectState()) == 0)
		{
			m_pc->SetEffectState(packet.EffectState);
			return;
		}
		m_pc->ResetEffectState(packet.EffectState);
	}
}

// ---- OnTryCaptureMonster (draft: 1)
// OFFSET: 0x00520E4F
// FUNCTION: fn_06159
void CPCPacketHandler::OnTryCaptureMonster()
{
#pragma pack(push, 1)
	struct { short PacketType; unsigned long targetAID; } packet;
#pragma pack(pop)
	m_recvQueue->GetData(6, (char *)&packet);
	if (m_pc->m_isValid == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 20350, 4, timeGetTime());
		return;
	}
	Trace("PACKET_CZ_TRYCAPTURE_MONSTER [%d]\n", packet.targetAID);
	m_pc->TryCaptureMonster(packet.targetAID);
}

// ---- OnCommandPet (draft: 1)
// OFFSET: 0x005192AF
// FUNCTION: fn_06035
void CPCPacketHandler::OnCommandPet()
{
	char packet[3];
	m_recvQueue->GetData(3, packet);
	if (m_pc->m_isValid == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 20373, 4, timeGetTime());
		return;
	}
	Trace("PACKET_CZ_COMMAND_PET [%d]\n", packet[2]);
	m_pc->CommandPet(packet[2]);
}

// ---- OnRenamePet (draft: 1)
// OFFSET: 0x0051BDFB
// FUNCTION: fn_06088
void CPCPacketHandler::OnRenamePet()
{
	char packet[26];
	m_recvQueue->GetData(26, packet);
	if (m_pc->IsValid() == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 20388, 4, timeGetTime());
		return;
	}
	packet[25] = 0;
	Trace("PACKET_CZ_RENAME_PET [%s]\n", packet + 2);
	m_pc->RenamePet(packet + 2);
}

// ---- OnRenameHomun (draft: 1)
// OFFSET: 0x0051BD84
// FUNCTION: fn_06087
void CPCPacketHandler::OnRenameHomun()
{
	char packet[26];
	m_recvQueue->GetData(26, packet);
	if (m_pc->m_isValid == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 20411, 4, timeGetTime());
		return;
	}
	packet[25] = 0;
	CNpcHomun *homun = m_pc->m_pcBattle.GetMyHomun();
	if (homun != 0)
		homun->OnReqRename(packet + 2);
}


// ---- OnSelectPetEgg (draft: 1)
// OFFSET: 0x0051FFE5
// FUNCTION: fn_06148
void CPCPacketHandler::OnSelectPetEgg()
{
	short packet[2];
	m_recvQueue->GetData(4, (char *)packet);
	if (m_pc->m_isValid == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 20429, 4, timeGetTime());
		return;
	}
	Trace("PACKET_CZ_SELECT_PETEGG [%d]\n", packet[1]);
	m_pc->SelectPetEgg(packet[1]);
}

// ---- OnPetEggInfo (draft: 1)
// OFFSET: 0x0051B621
// FUNCTION: fn_06079
void CPCPacketHandler::OnPetEggInfo()
{
	short packet[2];
	m_recvQueue->GetData(4, (char *)packet);
	if (m_pc->m_isValid == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 20451, 4, timeGetTime());
		return;
	}
	Trace("PACKET_CZ_PETEGG_INFO [%d]\n", packet[1]);
	m_pc->GetPetEggInfo(packet[1]);
}

// ---- OnPetAct (draft: 1)
// OFFSET: 0x0051B5D5
// FUNCTION: fn_06078
void CPCPacketHandler::OnPetAct()
{
#pragma pack(push, 1)
	struct { short PacketType; int act; } packet;
#pragma pack(pop)
	m_recvQueue->GetData(6, (char *)&packet);
	if (m_pc->IsValid() == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x4ff1, 4, timeGetTime());
		return;
	}
	Trace("PACKET_CZ_PET_ACT [%d]\n", packet.act);
	m_pc->PetAct(packet.act);
}

// ---- OnMakingItem (draft: 1)
// OFFSET: 0x0051A8E1
// FUNCTION: fn_06063
void CPCPacketHandler::OnMakingItem()
{
#pragma pack(push, 1)
	struct { short PacketType; short makingType; ITEMID ITID; } packet;
#pragma pack(pop)
	m_recvQueue->GetData(sizeof(packet), (char *)&packet);
	// the id at packet+2 selects the genetic making skill (4 cooking, 5 bomb, 6 pharmacy); anything else is a plain make
	switch (packet.makingType)
	{
	case 4:
		m_pc->GN_MIX_COOKING_operation(packet.ITID);
		break;
	case 5:
		m_pc->GN_MAKEBOMB_operation(packet.ITID);
		break;
	case 6:
		m_pc->GN_S_PHARMACY_operation(packet.ITID);
		break;
	default:
		m_pc->m_pcitemInventoryMgr.ReqMakeItem(packet.makingType, packet.ITID);
		m_pc->m_lockCounter--;
		break;
	}
}

// OFFSET: 0x00519FBC
// FUNCTION: fn_06049
void CPCPacketHandler::OnGuildZeny(int)
{
#pragma pack(push, 1)
	struct { short PacketType; int zeny; } packet;
#pragma pack(pop)
	m_recvQueue->GetData(6, (char *)&packet);
}

// ---- OnShift (draft: 1)
// OFFSET: 0x005202E1
// FUNCTION: fn_06152
void CPCPacketHandler::OnShift()
{
	PACKET_CZ_GM_TARGET packet;
	m_recvQueue->GetData(sizeof(PACKET_CZ_GM_TARGET), (char *)&packet);
	if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), 0xe) == 0)
		return;
	CPC *target = g_characterMgr.FindCharacter(packet.name);
	if (target == 0)
	{
		PACKET_ZI_GM_MOVE move;
		move.type = 1;
		move.PacketType = HEADER_ZI_MOVE;
		move.AID = m_pc->GetAccountID();
		move.xPos = m_pc->m_pathInfo.m_moveInfo.dxPos;
		move.yPos = m_pc->m_pathInfo.m_moveInfo.dyPos;
		memcpy_s(move.name, 24, packet.name, 24);
		g_characterMgr.SendToIServer(sizeof(PACKET_ZI_GM_MOVE), (const char *)&move);
		return;
	}
	int x = 0;
	int y = 0;
	target->GetParameterValue(VAR_CURXPOS, x);
	target->GetParameterValue(VAR_CURYPOS, y);
	if (target->m_mapRes == 0)
		return;
	GM_WARP_MSG msg;
	memcpy_s(msg.mapName, 16, target->m_mapRes->m_mapName, 16);
	msg.xPos = x;
	msg.yPos = y;
	msg.type = 0;
	g_characterMgr.SendMsg(m_pc, m_pc, CM_MAPMOVE, (int)&msg, 3, 0, MSGpar::CVar());
	ResetReqGuildTime();
}

// OFFSET: 0x0051BA92
// FUNCTION: fn_06084
void CPCPacketHandler::OnRecall()
{
	PACKET_CZ_GM_TARGET packet;
	m_recvQueue->GetData(sizeof(PACKET_CZ_GM_TARGET), (char *)&packet);
	if (g_zoneScript.CheckAccount(m_pc->m_characterInfo.accountName, m_pc->GetAccountID(), 0xc) == 0)
		return;
	g_errorLogs.MoveLogFmt("ReCall AID %d Target %s", m_pc->GetAccountID(), packet.name);
	CPC *target = g_characterMgr.FindCharacter(packet.name);
	if (target == 0)
	{
		PACKET_ZI_GM_MOVE move;
		MakeLower(packet.name);
		move.type = 2;
		move.PacketType = HEADER_ZI_MOVE;
		move.AID = m_pc->GetAccountID();
		move.xPos = m_pc->m_pathInfo.m_moveInfo.dxPos;
		move.yPos = m_pc->m_pathInfo.m_moveInfo.dyPos;
		memcpy_s(move.name, 24, packet.name, 24);
		g_characterMgr.SendToIServer(sizeof(PACKET_ZI_GM_MOVE), (const char *)&move);
		return;
	}
	int x = 0;
	int y = 0;
	m_pc->GetParameterValue(VAR_CURXPOS, x);
	m_pc->GetParameterValue(VAR_CURYPOS, y);
	if (m_pc->m_mapRes == 0)
		return;
	GM_WARP_MSG msg;
	memcpy_s(msg.mapName, 16, m_pc->m_mapRes->m_mapName, 16);
	msg.xPos = x;
	msg.yPos = y;
	msg.type = 0;
	g_characterMgr.SendMsg(target, target, CM_MAPMOVE, (int)&msg, 3, 0, MSGpar::CVar());
}

// ---- OnRecallGID (draft: 1)
// OFFSET: 0x0051BBF2
// FUNCTION: fn_06085
void CPCPacketHandler::OnRecallGID()
{
	PACKET_CZ_GM_TARGET packet;
	m_recvQueue->GetData(sizeof(PACKET_CZ_GM_TARGET), (char *)&packet);
	if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), 0xd) == 0)
		return;
	CPC *target = g_characterMgr.FindCharacter(packet.name);
	if (target == 0)
	{
		PACKET_ZI_GM_MOVE move;
		move.type = 3;
		move.PacketType = HEADER_ZI_MOVE;
		move.AID = m_pc->GetAccountID();
		move.xPos = m_pc->m_pathInfo.m_moveInfo.dxPos;
		move.yPos = m_pc->m_pathInfo.m_moveInfo.dyPos;
		memcpy_s(move.name, 24, packet.name, 24);
		g_characterMgr.SendToIServer(sizeof(PACKET_ZI_GM_MOVE), (const char *)&move);
		return;
	}
	int x = 0;
	int y = 0;
	m_pc->GetParameterValue(VAR_CURXPOS, x);
	m_pc->GetParameterValue(VAR_CURYPOS, y);
	if (m_pc->m_mapRes == 0)
		return;
	GM_WARP_MSG msg;
	memcpy_s(msg.mapName, 16, m_pc->m_mapRes->m_mapName, 16);
	msg.xPos = x;
	msg.yPos = y;
	msg.type = 0;
	g_characterMgr.SendMsg(target, target, CM_MAPMOVE, (int)&msg, 3, 0, MSGpar::CVar());
}

// ---- OnReqEncryption (draft: 1)
void CPCPacketHandler::OnReqEncryption()
{
	char buf[4];
	m_recvQueue->GetData(4, buf);
}

// ---- OnSelectAutoSpell (draft: 1)
// 0x51feb2
// OFFSET: 0x0051FEB2
// FUNCTION: fn_06146
void CPCPacketHandler::OnSelectAutoSpell(const PACKET_CZ_SELECTAUTOSPELL& in_Packet)
{
	m_pc->m_lockCounter--;
	if (m_pc->GetState() == CHARACTER_STATE_DEAD)
		return;
	static SK_SA_AUTOSPELL* cpSK_SA_AUTOSPELL = static_cast<SK_SA_AUTOSPELL*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SA_AUTOSPELL));
	if (cpSK_SA_AUTOSPELL->IsListedSkill(in_Packet.SKID) != true)
		return;
	MSG_TYPE4_FIVEDWORD msg = { 0 };
	msg.data1 = in_Packet.SKID;
	CCharacterMgr::GetObj()->SendMsg(NULL, m_pc, CM_OPERSKILL_TOSELF22_1, 0x117, m_pc->GetAccountID(), (int)&msg, MSGpar::CVar());
}


// ---- OnAddFriend (draft: 1)
#pragma pack(push, 1)
struct PACKET_CZ_ADD_FRIENDS
{
	short PacketType;
	char name[24];
};

struct PACKET_ZC_REQ_ADD_FRIENDS
{
	short PacketType;
	unsigned long ReqAID;
	unsigned long ReqGID;
	char Name[24];
};

struct PACKET_ZI_REQ_ADD_FRIENDS
{
	short PacketType;
	unsigned long ReqAID;
	unsigned long ReqGID;
	char Name[24];
};
#pragma pack(pop)

// OFFSET: 0x005123A4
// FUNCTION: fn_05899
void CPCPacketHandler::OnAddFriend()
{
	PACKET_CZ_ADD_FRIENDS packet = { 0 };
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	if (m_pc->m_mapRes == NULL)
		return;
	if (m_pc->m_mapRes->IsAgit() == true)
	{
		m_pc->SendZCMsg(MSI_FRIEND_ADD_FALSE_AGIT);
		return;
	}
	CPC* const target = CCharacterMgr::GetObj()->FindCharacter(packet.name);
	if (target != NULL)
	{
		if ((int)target->m_InstantVar(CInstantVar::FRIEND_REQUEST) > 0)
		{
			m_pc->SendZCMsg(0xd7a);
			return;
		}
		target->m_InstantVar(CInstantVar::FRIEND_REQUEST, 1);
		PACKET_ZC_REQ_ADD_FRIENDS request = { 0 };
		request.PacketType = HEADER_ZC_REQ_ADD_FRIENDS;
		request.ReqAID = m_pc->GetAccountID();
		request.ReqGID = m_pc->GetCharacterID();
		memcpy_s(request.Name, sizeof(request.Name), m_pc->m_characterInfo.characterName, sizeof(request.Name));
		target->Send(sizeof(request), (char*)&request);
	}
	else
	{
		PACKET_ZI_REQ_ADD_FRIENDS request = { 0 };
		request.PacketType = 0x2f0f;
		request.ReqAID = m_pc->GetAccountID();
		request.ReqGID = m_pc->GetCharacterID();
		memcpy_s(request.Name, sizeof(request.Name), packet.name, sizeof(request.Name));
		C2InterServerClient::GetObj()->Send(sizeof(request), (char*)&request);
	}
}

// ---- OnDeleteFriend (draft: 1)
// OFFSET: 0x0051956A
// FUNCTION: fn_06039
void CPCPacketHandler::OnDeleteFriend()
{
#pragma pack(push, 1)
	struct { short PacketType; unsigned long AID; unsigned long GID; } packet;
#pragma pack(pop)
	PACKET_ZI_GROUP reply;
	m_recvQueue->GetData(10, (char *)&packet);
	reply.PacketType = HEADER_ZI_DELETE_FRIENDS;
	reply.par[0] = m_pc->GetAccountID();
	reply.par[1] = packet.AID;
	reply.par[2] = packet.GID;
	g_characterMgr.SendToIServer(14, (char *)&reply);
}

// ---- OnAckReqAddFriends (draft: 1)
// OFFSET: 0x00511FA6
// FUNCTION: fn_05893
void CPCPacketHandler::OnAckReqAddFriends()  // 0x511fa6
{
#pragma pack(push, 1)
	struct { short PacketType; unsigned long reqAID; unsigned long reqGID; int result; } packet = { 0 };
	struct ACK { short PacketType; unsigned long reqAID; unsigned long reqGID; unsigned long AID; unsigned long GID; short result; };
#pragma pack(pop)
	m_recvQueue->GetData(14, (char *)&packet);
	m_pc->m_InstantVar(CInstantVar::FRIEND_REQUEST, 0);

	CPC* const requester = (CPC *)g_characterMgr.SearchPCFromIndexInfo(packet.reqAID);
	if (requester != 0 && packet.result != 1)
	{
		struct { short PacketType; short Result; unsigned long AID; unsigned long GID; char Name[24]; } reply = { 0 };  // PACKET_ZC_ADD_FRIENDS_LIST
		reply.PacketType = HEADER_ZC_ADD_FRIENDS_LIST;
		reply.Result = 1;
		reply.AID = m_pc->GetAccountID();
		reply.GID = m_pc->GetCharacterID();
		memcpy_s(reply.Name, 24, m_pc->m_characterInfo.characterName, 24);
		requester->Send(36, (char *)&reply);
		return;
	}
	ACK ack = { 0 };

		ack.PacketType = HEADER_ZI_ACK_REQ_ADD_FRIENDS;
		ack.AID = m_pc->GetAccountID();
		ack.GID = m_pc->GetCharacterID();
		ack.reqAID = packet.reqAID;
		ack.reqGID = packet.reqGID;
		ack.result = packet.result == 1 ? 5 : 1;
		g_characterMgr.SendToIServer(20, (char *)&ack);
}

// ---- OnGiveMannerPointByName (draft: 1)
// OFFSET: 0x00519E28
// FUNCTION: fn_06047
void CPCPacketHandler::OnGiveMannerPointByName()
{
	PACKET_CZ_REQ_GIVE_MANNER_BYNAME packet;
	m_recvQueue->GetData(sizeof(PACKET_CZ_REQ_GIVE_MANNER_BYNAME), (char *)&packet);
	if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), 0xa) == 0)
		return;
	CPC *target = g_characterMgr.FindCharacter(packet.CharName);
	if (target == 0)
		return;
	if (target->GetAccountID() != m_pc->GetAccountID())
	{
		PACKET_ZC_ACK_GIVE_MANNER_POINT ack;
		ack.PacketType = HEADER_ZC_ACK_GIVE_MANNER_POINT;
		int value = 0;
		target->GetParameterValue(VAR_CHARACTERID, value);
		ack.result = 0;
		m_pc->Send(6, (char *)&ack);
		ack.result = 3;
		target->Send(6, (char *)&ack);
		g_characterMgr.SendMsg(m_pc, target, CM_NOTIFY_MANNER_POINT_GIVEN, 1, 60, 0, MSGpar::CVar());
	}
}

// ---- OnReqStatus (draft: 1)
// OFFSET: 0x0051EC21
// FUNCTION: fn_06129
void CPCPacketHandler::OnReqStatus()
{
	PACKET_CZ_REQ_STATUS_GM packet;
	m_recvQueue->GetData(26, (char *)&packet);
	if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), 0x11) != 0)
	{
		CPC *target = g_characterMgr.FindCharacter(packet.CharName);
		if (target != 0)
			target->m_pcClientUpdater.AckStatusToGM(m_pc);
	}
}

// ---- OnReqMakerRanking (draft: 1)

// ---- OnReqKSY (written)
// OFFSET: 0x0051DB04
// FUNCTION: fn_06117
void CPCPacketHandler::OnReqKSY()
{
	struct { short PacketType; short reserved; int value; } packet;
	m_recvQueue->GetData(8, (char *)&packet);
}

// ---- OnLessEffect (draft: 1)
void CPCPacketHandler::OnLessEffect()
{
	PACKET_CZ_LESSEFFECT packet;
	m_recvQueue->GetData(6, (char *)&packet);
	m_pc->m_isLessEffect = packet.isLess;
}

// ---- OnAckGameGuard (draft: 1); ASB7 only takes the packet off the queue (0x511f7c)
// OFFSET: 0x00511F7C
// FUNCTION: fn_05892
void CPCPacketHandler::OnAckGameGuard()
{
	PACKET_CZ_ACK_GAME_GUARD packet;
	m_recvQueue->GetData(18, (char *)&packet);
}

// ---- OnCommandMercenary
// OFFSET: 0x00519215
// FUNCTION: fn_06034
void CPCPacketHandler::OnCommandMercenary()
{
	if (CheckRequestNpcTime())
	{
#pragma pack(push, 1)
		struct
		{
			short PacketType;
			short type;
			char command;
		} packet;
#pragma pack(pop)
		m_recvQueue->GetData(sizeof(packet), (char *)&packet);
		if (m_pc->IsValid() == 0)
		{
			m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x52d0, 4, timeGetTime());
			return;
		}
		unsigned long homunID = m_pc->m_pcBattle.GetMyHomunID();
		if (homunID == 0)
			return;
		switch (packet.command)
		{
		case 0:
			g_characterMgr.SendMsg(m_pc, homunID, CM_MERCE_PROPERTY, 0, 0, 0, MSGpar::CVar());
			break;
		case 1:
			g_characterMgr.SendMsg(m_pc, homunID, CM_MERCE_FEED, 0, 0, 0, MSGpar::CVar());
			break;
		case 2:
			g_characterMgr.SendMsg(m_pc, homunID, CM_DELETE_CHARINFO, 0, 0, 0, MSGpar::CVar());
			break;
		}
	}
}

// ---- OnRequestMoveToOwner
// OFFSET: 0x0051F164
// FUNCTION: fn_06136
void CPCPacketHandler::OnRequestMoveToOwner()
{
#pragma pack(push, 1)
	struct
	{
		short PacketType;
		unsigned long GID;
	} packet;
#pragma pack(pop)
	if (CheckRequestNpcTime())
	{
		m_recvQueue->GetData(sizeof(packet), (char *)&packet);
		if (m_pc->m_isValid == 0)
		{
			m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x52f3, 4, timeGetTime());
			return;
		}
		if (m_pc->m_isMapLoading != 0)
			return;
		if (packet.GID == m_pc->m_pcBattle.GetMyHomunID())
		{
			CNpcHomun *homun = m_pc->m_pcBattle.GetMyHomun();
			if (homun == 0)
				return;
			if (homun->GetSpellCasting() != 0)
				return;
			g_characterMgr.SendMsg((CCharacter *)0, packet.GID, CM_MOVETO_MYOWNER, 2, 0, 0, MSGpar::CVar());
		}
		if (packet.GID == m_pc->m_pcBattle.GetMercenaryID())
			g_characterMgr.SendMsg((CCharacter *)0, packet.GID, CM_MOVETO_MYOWNER, 2, 0, 0, MSGpar::CVar());
	}
}

// ---- OnRequestMoveNpc
// OFFSET: 0x0051F038
// FUNCTION: fn_06135
void CPCPacketHandler::OnRequestMoveNpc()
{
	char packet[9];
	char out[5];
	if (CheckRequestNpcTime())
	{
		m_recvQueue->GetData(9, packet);
		if (m_pc->m_isValid == 0)
		{
			m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x5315, 4, timeGetTime());
			return;
		}
		if (*(unsigned long *)(packet + 2) == m_pc->m_pcBattle.GetMyHomunID())
		{
			CNpcHomun *homun = m_pc->m_pcBattle.GetMyHomun();
			if (homun == 0)
				return;
			if (homun->GetSpellCasting() != 0)
				return;
			memcpy_s(out + 2, 3, packet + 6, 3);
			g_characterMgr.SendMsg((CCharacter *)0, *(unsigned long *)(packet + 2), CM_MOVE, (int)out, 0, 0, MSGpar::CVar());
		}
		if (*(unsigned long *)(packet + 2) == m_pc->m_pcBattle.GetMercenaryID())
		{
			CNpcMercenary *mercenary = m_pc->m_pcBattle.GetMercenary();
			if (mercenary == 0)
				return;
			if (mercenary->GetSpellCasting() != 0 && mercenary->GetSKLevel(0x116) == 0)
				return;
			memcpy_s(out + 2, 3, packet + 6, 3);
			g_characterMgr.SendMsg((CCharacter *)0, *(unsigned long *)(packet + 2), CM_MOVE, (int)out, 0, 0, MSGpar::CVar());
		}
	}
}

// ---- OnRequestActNpc
// OFFSET: 0x0051EF64
// FUNCTION: fn_06134
void CPCPacketHandler::OnRequestActNpc()
{
	char packet[11];
	if (CheckRequestNpcTime())
	{
		m_recvQueue->GetData(11, packet);
		if (m_pc->m_isValid == 0)
		{
			m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x5344, 4, timeGetTime());
			return;
		}
		if (*(unsigned long *)(packet + 2) == m_pc->m_pcBattle.GetMyHomunID() && packet[10] == 0)
		{
			CNpcHomun *homun = m_pc->m_pcBattle.GetMyHomun();
			if (homun != 0 && homun->GetSpellCasting() == 0)
			{
				if (g_characterMgr.SendMsg((CCharacter *)0, *(unsigned long *)(packet + 2), CM_ATTACK_ENEMY, *(int *)(packet + 6), 0, 0, MSGpar::CVar()) != 0)
				{
					homun->SetEnemyAID(*(unsigned long *)(packet + 6));
				}
			}
		}
		if (*(unsigned long *)(packet + 2) == m_pc->m_pcBattle.GetMercenaryID())
			OnMercenary_RequestActNpc((const PACKET_CZ_REQUEST_ACTNPC *)packet);
	}
}

// ---- OnAckStorePassword (draft: 1)
void CPCPacketHandler::OnAckStorePassword()
{
	PACKET_CZ_ACK_STORE_PASSWORD packet;
	m_recvQueue->GetData(36, (char *)&packet);
	m_pc->OnAckStorePassword(packet);
}

// ---- CheckRequestNpcTime (draft: 1)
// OFFSET: 0x0050C49E
// FUNCTION: fn_05865
bool CPCPacketHandler::CheckRequestNpcTime()
{
	if (abs((int)(GetTickCount() - m_RequestNpcTime)) >= 200)
		return true;
	return false;
}


// ---- OnHuntingList (written)
// OFFSET: 0x00519FD3
// FUNCTION: fn_06050
void CPCPacketHandler::OnHuntingList()
{
	short packet;
	m_recvQueue->GetData(2, (char *)&packet);
	std::string list;
	m_pc->m_huntingList.DisplayHuntingList(list);
	struct { short PacketType; short PacketLength; } header;
	header.PacketType = HEADER_ZC_HUNTINGLIST;
	header.PacketLength = (short)list.size() + 4;
	m_pc->Send(4, (char*)&header);
	m_pc->Send(list.size(), list.c_str());
}

// ---- OnPCBuyCashPointItem
#pragma pack(push, 1)
// OFFSET: 0x0051B3F9
// FUNCTION: fn_06075
void CPCPacketHandler::OnPCBuyCashPointItem(int)
{
	struct
	{
		short PacketType;
		ITEMID itemID;
		short count;
		int usePoint;
	} packet;
	m_recvQueue->GetData(sizeof(packet), (char *)&packet);
	if ((g_cashShopPasswordCheck != 1 || m_pc->m_CashPasswordInfo.bIsAuth != 0) && m_bLockCashPoint != 1 && m_pc->m_isTraderOpen != 0)
	{
		if (CheckMap(m_pc->m_lastNPCAID, 1))
		{
			if (packet.count >= 1 && packet.count <= 30000)
			{
				m_bLockCashPoint = 1;
				m_pc->PCBuyCashPointItem(packet.itemID, packet.count, packet.usePoint, 0);
			}
			else
				m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 21976, 4, timeGetTime());
		}
	}
}
#pragma pack(pop)

// ---- OnPCBuyCashPointItemSimpleShop
#pragma pack(push, 1)
// OFFSET: 0x0051B4AA
// FUNCTION: fn_06076
void CPCPacketHandler::OnPCBuyCashPointItemSimpleShop()
{
	struct
	{
		short PacketType;
		ITEMID itemID;
		short count;
		int usePoint;
	} packet;
	m_recvQueue->GetData(sizeof(packet), (char *)&packet);
	if (g_SimpleCashShop == 1 && m_bLockCashPoint != 1 && m_pc->m_open_simpleCashShop == 1 && m_pc->m_isTraderOpen != 0)
	{
		if (packet.count < 1 || packet.count > 30000)
			m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x5614, 4, timeGetTime());
		else if (packet.count <= 100)
		{
			m_bLockCashPoint = 1;
			m_pc->PCBuyCashPointItem(packet.itemID, packet.count, packet.usePoint, 1);
		}
	}
}
#pragma pack(pop)

// ---- OnStandingResurrection (written)
void CPCPacketHandler::OnStandingResurrection()
{
	char buf[4];
	m_recvQueue->GetData(2, buf);
	m_pc->OnStandingResurrection();
}

// ---- SendMsgItemScriptEvent (written)
// OFFSET: 0x00523B3C
// FUNCTION: fn_06183
bool CPCPacketHandler::SendMsgItemScriptEvent(int in_NAID, unsigned long in_Msg, int in_Par1, int in_Par2, int in_Par3)
{
	if (in_NAID != 0)
		return false;
	int eventNo = m_pc->m_itemScriptEventNo;
	if (eventNo == 0)
		return false;
	g_scriptEventMgr.SendMsg(eventNo, in_Msg, in_Par1, in_Par2, in_Par3);
	return true;
}

// ---- CheckMap
// OFFSET: 0x0050C403
// FUNCTION: fn_05864
bool CPCPacketHandler::CheckMap(unsigned long in_AID, unsigned long in_type)
{
	CCharacter *target = g_characterMgr.FindCharacter(in_AID, in_type);
	if (target != 0)
	{
		CMapRes *targetMap = target->m_mapRes;
		CMapRes *mapRes = m_pc->m_mapRes;
		if (targetMap != 0 && mapRes != 0 && targetMap->m_mapID == mapRes->m_mapID)
		{
			int x = 0, y = 0;
			target->GetParameterValue(VAR_CURXPOS, x);
			target->GetParameterValue(VAR_CURYPOS, y);
			if (abs(m_pc->m_pathInfo.m_moveInfo.xPos - x) < 18 && abs(m_pc->m_pathInfo.m_moveInfo.yPos - y) < 18)
				return true;
		}
	}
	return false;
}

// ---- OnMercenary_Command
// OFFSET: 0x0051A93F
// FUNCTION: fn_06064
void CPCPacketHandler::OnMercenary_Command(const PACKET_CZ_MER_COMMAND* in_pPacket)
{
	if (CheckRequestNpcTime())
	{
		if (m_pc->IsValid() != 1)
			m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x566d, 4, timeGetTime());
		else
		{
			unsigned long mercenaryID = m_pc->m_pcBattle.GetMercenaryID();
			if (mercenaryID != 0)
			{
				switch (in_pPacket->command)
				{
				case 1:
					g_characterMgr.SendMsg(m_pc, mercenaryID, CM_MERCE_PROPERTY, 0, 0, 0, MSGpar::CVar());
					break;
				case 2:
					g_characterMgr.SendMsg(m_pc, mercenaryID, CM_MERCE_DELETE, mercenaryID, 2, 0, MSGpar::CVar());
					break;
				}
			}
		}
	}
}

// ---- OnMercenary_RequestActNpc (written)
// OFFSET: 0x0051A9BD
// FUNCTION: fn_06065
void CPCPacketHandler::OnMercenary_RequestActNpc(const PACKET_CZ_REQUEST_ACTNPC* in_pPacket)
{
	CNpcMercenary* mercenary = m_pc->m_pcBattle.GetMercenary();
	if (mercenary != NULL && in_pPacket->GID == mercenary->GetAccountID() && CheckRequestNpcTime())
	{
		if (m_pc->m_isValid != 1)
			m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x5691, 4, timeGetTime());
		else
		{
			if (mercenary->GetSpellCasting() != 0 && mercenary->GetSKLevel(0x116) == 0)
				return;
			if (in_pPacket->action == ACTION_ATTACK)
				g_characterMgr.SendMsg((CCharacter *)0, in_pPacket->GID, CM_ATTACK_ENEMY, in_pPacket->targetGID, 0, 0, MSGpar::CVar());
		}
	}
}


// ---- OnMercenary_UseSkill
// OFFSET: 0x0051AA64
// FUNCTION: fn_06066
void CPCPacketHandler::OnMercenary_UseSkill(unsigned short in_SKID, short in_Level, unsigned long in_TargetID)
{
	CNpcMercenary *merc = m_pc->m_pcBattle.GetMercenary();
	if (merc == 0)
		return;
	CCharacter *target = g_characterMgr.FastFindCharacter(in_TargetID);
	if (target == 0)
		return;
	CSkillTypeInfo *info = g_skillTypeInfoMgr.SearchSkillTypeInfo(in_SKID);
	if (info == 0)
		return;
	if (in_Level <= 0)
		return;
	if (in_Level > merc->GetSKLevel(in_SKID))
		return;
	if (!merc->IsSkillUsable(in_SKID))
		return;
	if (merc->IsDirectPath(target, 0) != 1)
		return;
	if (!merc->IsSkillEnable(in_SKID, in_Level, target))
	{
		merc->OnMsg(merc, merc, CM_EMOTION, 9, 0, 0, MSGpar::CVar());
		return;
	}
	int range = (short)info->GetAttackRange(in_Level);
	range += InstanceCBigMonster()->GetRadius(target);
	if (merc->IsMyArea(target, range) == 0)
		return;
	int spCost = merc->GetSPcostForSkill(in_SKID, in_Level, 0, info);
	if (merc->GetSP() < spCost)
	{
		merc->OnMsg(merc, merc, CM_EMOTION, 9, 0, 0, MSGpar::CVar());
		return;
	}
	g_characterMgr.SendMsg(0, merc, CM_STOP, 0, 0, 0, MSGpar::CVar());
	merc->StartUseSkill();
	int castTime = merc->GetSKCastingTM(info, in_Level, target, 0, 0);
	COMMAND_QUEUE command;
	command.commandID = USE_SKILL_IN;
	command.executionTime = timeGetTime();
	command.sender = merc->GetAccountID();
	command.par1 = in_SKID;
	command.par2 = in_TargetID;
	command.par3 = in_Level;
	command.par4 = spCost;
	if (castTime > 0)
	{
		command.executionTime += castTime;
		PACKET_ZC_USESKILL_ACK ack;
		ack.PacketType = HEADER_ZC_USESKILL_ACK;
		ack.property = info->GetProperty();
		ack.SKID = in_SKID;
		ack.delayTime = castTime;
		ack.targetID = in_TargetID;
		ack.xPos = 0;
		ack.yPos = 0;
		ack.AID = merc->GetAccountID();
		merc->MultiCast((char *)&ack, 0x18);
		merc->SetSpellCasting(in_SKID);
	}
	merc->InsertCommand(&command);
}

// ---- OnCashPassword (written)
void CPCPacketHandler::OnCashPassword()
{
	PACKET_CZ_ACK_CASH_PASSWORD packet;
	m_recvQueue->GetData(36, (char*)&packet);
	m_pc->OnAckCashPassword(packet);
}

// ---- OnShortcutKey_Change
// OFFSET: 0x00520420
// FUNCTION: fn_06153
void CPCPacketHandler::OnShortcutKey_Change()
{
	struct
	{
		short PacketType;
		unsigned short index;
		tagShortCutKey key;
	} packet;
	m_recvQueue->GetData(11, (char *)&packet);
	if (packet.index < 0x26)
		m_pc->OnShortcutKey_Change(packet.index, packet.key);
	else
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 22505, 4, timeGetTime());
}

// ---- OnActiveQuest
#pragma pack(push, 1)
// OFFSET: 0x005121B3
// FUNCTION: fn_05896
void CPCPacketHandler::OnActiveQuest()
{
	struct { short PacketType; unsigned long questID; bool active; } packet;
	m_recvQueue->GetData(7, (char *)&packet);
	if (packet.questID < 1)
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 22521, 4, timeGetTime());
	else
		m_pc->m_questEvent.OnActiveQuest(packet.questID, packet.active);
}
#pragma pack(pop)

// ---- OnBattleFieldChat
#pragma pack(push, 1)
// OFFSET: 0x005126D6
// FUNCTION: fn_05902
void CPCPacketHandler::OnBattleFieldChat(int in_Length)
{
	int textLength = in_Length - 4;
	if (textLength > 0x200)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 22534, "%s AID(%d) GID(%d)", "CPCPacketHandler::OnBattleFieldChat",
			m_pc->GetAccountID(), m_pc->GetCharacterID());
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 22535, 4, timeGetTime());
		return;
	}
	char head[4];
	char text[0x20a] = { 0 };
	m_recvQueue->GetData(4, head);
	m_recvQueue->GetData(textLength, text);
	if (m_pc->IsBattleFieldMode())
	{
		char camp = m_pc->GetCampID();
		struct Pkt
		{
			short PacketType;
			unsigned short PacketLength;
			unsigned long AID;
			char name[24];
			char text[0x20a];
		};
		char packetBuf[0x22a] = "";
		Pkt &packet = *(Pkt *)packetBuf;
		packet.PacketType = HEADER_ZC_BATTLEFIELD_CHAT;
		packet.AID = m_pc->GetAccountID();
		strncpy_s(packet.name, 24, m_pc->m_characterInfo.characterName, _TRUNCATE);
		packet.PacketLength = (short)(textLength + 0x20);
		memcpy_s(packet.text, 0x20a, text, textLength);
		((CBattleFieldMapRes *)m_pc->m_mapRes)->BroadcastToCamp(camp, packet.PacketLength, (char *)&packet);
	}
}
#pragma pack(pop)

// ---- BroadcastNewPosition
#pragma pack(push, 1)
// OFFSET: 0x0050C2A0
// FUNCTION: fn_05861
void CPCPacketHandler::BroadcastNewPosition(int in_X, int in_Y)
{
	if (m_pc->IsBattleFieldMode() == true)
	{
		struct
		{
			short PacketType;
			unsigned long AID;
			char name[24];
			short job;
			short xPos;
			short yPos;
		} packet;
		memset(&packet, 0, sizeof(packet));
		packet.PacketType = HEADER_ZC_BATTLEFIELD_NOTIFY_POSITION;
		packet.AID = m_pc->GetAccountID();
		strncpy(packet.name, m_pc->m_characterInfo.characterName, 24);
		packet.job = m_pc->m_characterInfo.job;
		packet.xPos = (short)in_X;
		packet.yPos = (short)in_Y;
		((CBattleFieldMapRes *)m_pc->GetMapRes())->BroadcastToCamp(m_pc->GetCampID(), sizeof(packet), (char *)&packet);
	}
	else if (m_pc->isNotifyPosition((short)in_X, (short)in_Y) == 1)
	{
		if (m_pc->m_characterInfo.GroupID != 0)
			m_pc->NotifyPositionToParty((short)in_X, (short)in_Y);
		if (m_pc->m_characterInfo.GuildID != 0)
			m_pc->NotifyPositionToGuild((short)in_X, (short)in_Y);
	}
}
#pragma pack(pop)

// ---- NotifyBattleFieldPoint
#pragma pack(push, 1)
// OFFSET: 0x00511EB9
// FUNCTION: fn_05890
void CPCPacketHandler::NotifyBattleFieldPoint()
{
	if (m_pc->IsBattleFieldMode())
	{
		int length = 0;
		char buf[256] = { 0 };
		((CBattleFieldMapRes *)m_pc->m_mapRes)->GetPacketBattleFieldPoint(length, buf, sizeof(buf));
		if (length != 0)
			m_pc->Send(length, buf);
	}
}
#pragma pack(pop)

// ---- OnProgress
// OFFSET: 0x0051B673
// FUNCTION: fn_06081
void CPCPacketHandler::OnProgress()
{
	short packet;
	m_recvQueue->GetData(2, (char *)&packet);
	unsigned long now = GetTickCount();
	m_pc->m_characterTimeInfo.LastNPCEventAnswerTime = now;
	if (m_pc->m_isValid == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x5860, 4, timeGetTime());
		return;
	}
	if (m_pc->GetState() == CHARACTER_STATE_DEAD)
		return;
	if (SendMsgItemScriptEvent(m_pc->m_lastNPCAID, CM_WAIT_DIALOG, 0, 0, 0) == true)
		return;
	CCharacter *npc = CCharacterMgr::m_cpSelf->FindCharacter(m_pc->m_lastNPCAID, 1);
	if (npc == 0)
		return;
	if (m_pc->IsMyArea(npc, 0x12) == 0)
		return;
	if (npc->GetType() != NPC_EVT_TYPE)
		return;
	m_pc->m_isProgress = false;
#pragma pack(push, 1)
	struct
	{
		short PacketType;
		unsigned long npcAID;
		unsigned long AID;
		unsigned char type;
		char reserved[4];
	} msg = { 0 };
#pragma pack(pop)
	msg.PacketType = HEADER_ZN_ANSWER;
	msg.AID = m_pc->GetAccountID();
	msg.npcAID = npc->GetAccountID();
	msg.type = 8;
	CCharacterMgr::m_cpSelf->SendToNPCServer(0xf, (const char *)&msg);
}

// ---- OnCzOpenSimpleCashShopItemList (written)
// OFFSET: 0x00519545
// FUNCTION: fn_06038
void CPCPacketHandler::OnCzOpenSimpleCashShopItemList()
{
	m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 22662, 4, timeGetTime());
}

// ---- OnCZOnCloseWindow (written)
void CPCPacketHandler::OnCZOnCloseWindow(int len)
{
	char buf[2];
	m_recvQueue->GetData(len, buf);
}

// ---- RequestSit (written)
// OFFSET: 0x0052048E
// FUNCTION: fn_06154
void CPCPacketHandler::RequestSit()
{
	PACKET_CZ_REQUEST_ACT packet;
	packet.PacketType = HEADER_CZ_REQUEST_ACT;
	packet.action = ACTION_SIT;
	packet.targetGID = 0;
	OnReqAct1(7, (char*)&packet);
}

// ---- OnCZClientVersion (written)
// OFFSET: 0x00512951
// FUNCTION: fn_05904
void CPCPacketHandler::OnCZClientVersion(int len)
{
#pragma pack(push, 1)
	struct { short header; long version; } packet = {0};  // the version is at +2, not aligned
#pragma pack(pop)
	m_recvQueue->GetData(len, (char*)&packet);
	m_pc->m_clientVersion = packet.version;
}

// ---- OnCZCloseSimpleCashShop (written)
// OFFSET: 0x00512982
// FUNCTION: fn_05905
void CPCPacketHandler::OnCZCloseSimpleCashShop(int len)
{
	m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x58f7, 4, timeGetTime());
}

// ---- OnCZSimpleCashBtnShow (written)
// OFFSET: 0x00512F8A
// FUNCTION: fn_05913
void CPCPacketHandler::OnCZSimpleCashBtnShow(int len)
{
	m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x5910, 4, timeGetTime());
}

// ---- OnCZ_GROUPINFO_CHANGE_V2
#pragma pack(push, 1)  // base: the 0x14-byte message is packed (groupID at +2)
// OFFSET: 0x00513AD2
// FUNCTION: fn_05932
void CPCPacketHandler::OnCZ_GROUPINFO_CHANGE_V2(const PACKET_CZ_GROUPINFO_CHANGE_V2& in_packet)
{
	if (m_pc->m_characterInfo.isGroupMaster == 0)
		return;
	const bool isFamily = IsFamilyGroup(m_pc);
	if (isFamily == true)
	{
		for (std::list<unsigned long>::iterator iter = m_pc->m_groupMember.begin(); iter != m_pc->m_groupMember.end(); ++iter)
		{
			CPC* const member = (CPC*)CCharacterMgr::m_cpSelf->FindCharacter(*iter, 0);
			if (member != NULL)
				member->m_familyInfo.expOption = 1;
		}
	}
	struct
	{
		short PacketType;
		int groupID;
		unsigned long AID;
		int isFamily;
		unsigned long expOption;
		unsigned char ItemPickupRule;
		unsigned char ItemDivisionRule;
	} msg;
	msg.isFamily = isFamily;
	msg.PacketType = HEADER_ZI_GROUPINFO_CHANGE_V2;
	msg.groupID = m_pc->m_characterInfo.GroupID;
	msg.AID = m_pc->GetAccountID();

	msg.expOption = in_packet.expOption;
	msg.ItemPickupRule = in_packet.ItemPickupRule;
	msg.ItemDivisionRule = in_packet.ItemDivisionRule;
	CCharacterMgr::m_cpSelf->SendToIServer(0x14, (const char *)&msg);
}
#pragma pack(pop)

// ---- OnChangeGroupMaster
#pragma pack(push, 1)
// OFFSET: 0x00518B12
// FUNCTION: fn_06025
void CPCPacketHandler::OnChangeGroupMaster()
{
	struct { short PacketType; unsigned long newMasterAID; } packet = { 0 };
	m_recvQueue->GetData(6, (char *)&packet);
	if (m_pc->m_characterInfo.isGroupMaster != 0)
	{
		if (m_pc->IsMyPartyMember(packet.newMasterAID) == 0)
			return;
		CPC *newMaster = (CPC *)g_characterMgr.FindCharacter(packet.newMasterAID, 0);
		if (newMaster == NULL)
		{
			m_pc->SendZCMsg(MSI_PARTY_MASTER_CHANGE_SAME_MAP);
			return;
		}
		if (newMaster->m_mapRes == NULL || m_pc->m_mapRes == NULL)
		{
			m_pc->SendZCMsg(MSI_CASH_FAILED_BUSY);
			return;
		}
		if (newMaster->GetMapID() != m_pc->GetMapID())
		{
			m_pc->SendZCMsg(MSI_PARTY_MASTER_CHANGE_SAME_MAP);
			return;
		}
		if (m_pc->IsItPossible(26) == 1)  // MAPPROPERTY_PREVENT_PARTY_MASTER_CHANGE
		{
			m_pc->SendZCMsg(MSI_CANNOT_PARTY_MASTER_CHANGE_IN_MAP);
			return;
		}
		struct { short PacketType; unsigned long GroupID; unsigned long AID; unsigned long newMasterAID; } request = { 0 };
		request.PacketType = HEADER_ZI_CHANGE_GROUP_MASTER;
		request.GroupID = m_pc->m_characterInfo.GroupID;
		request.AID = m_pc->GetAccountID();
		request.newMasterAID = packet.newMasterAID;
		g_characterMgr.SendToIServer(sizeof(request), (char *)&request);
	}
}
#pragma pack(pop)

// ---- OnReqOpenBuyingStore
#pragma pack(push, 1)
struct AegisPkt35BuyingProduct
{
	ITEMID ITID;
	short count;
	int price;
};
struct AegisPkt35OpenBuyingStore
{
	short PacketType;
	short PacketLength;
	unsigned long limitZeny;
	unsigned char isPublic;
	char storeName[80];
	AegisPkt35BuyingProduct product[5];
};

#pragma pack(pop)

// OFFSET: 0x0051E37B
// FUNCTION: fn_06125
void CPCPacketHandler::OnReqOpenBuyingStore(int in_Length)
{
	const int productLength = in_Length - 0x59;
	if (in_Length > (int)sizeof(AegisPkt35OpenBuyingStore) || productLength % (int)sizeof(AegisPkt35BuyingProduct) != 0)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 23113, "%s AID(%d) GID(%d)", "CPCPacketHandler::OnReqOpenBuyingStore",
			m_pc->GetAccountID(), m_pc->GetCharacterID());
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 23114, 4, timeGetTime());
		return;
	}
	char buffer[sizeof(AegisPkt35OpenBuyingStore) + 10] = { 0 };
	AegisPkt35OpenBuyingStore& packet = *(AegisPkt35OpenBuyingStore *)buffer;
	m_recvQueue->GetData(in_Length, buffer);
	int count = (int)(productLength / sizeof(AegisPkt35BuyingProduct));
	int maxItems = m_pc->m_MaxItemCnt_BuyingStore;
	if (m_pc->CheckRestraintTrade("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x5a57))
		return;
	if (packet.isPublic != 0 && CPCFriendClass::CheckNPCAround(m_pc) == true)
	{
		m_pc->ResetEffective(EFST_STOP, 0);
		m_pc->m_lockCounter--;
		return;
	}
	if (m_pc->GetInstantVar((CInstantVar::enumVAR)0x4e) > 0)
	{
		m_pc->ResetEffective(EFST_STOP, 0);
		m_pc->m_lockCounter--;
		return;
	}
	if (packet.isPublic == 0 || m_pc->m_pcitemInventoryMgr.m_BuyingStore.IsStoreOpen() == 1 || m_pc->m_pcitemInventoryMgr.IsMCStoreOpen() == 1
		|| count <= 0 || maxItems < count || (m_pc->GetEffectState() & EFFECTSTATE_BURROW) != 0 || (m_pc->GetEffectState() & EFFECTSTATE_HIDING) != 0
		|| (int)m_pc->m_exchangeItemInfo.AID != 0 || m_pc->m_isGuildStoreOpen || packet.limitZeny == 0 || packet.limitZeny > (unsigned long)m_pc->m_characterInfo.money
		|| m_pc->m_isStylingShopOpen == true || m_pc->GetOpenWindows(CPC::OPENWINDOW_EXTEND_BODYITEM) > 0 || packet.storeName[0] == 0)
	{
		m_pc->ResetEffective(EFST_STOP, 0);
		m_pc->m_lockCounter--;
		m_pc->m_pcitemInventoryMgr.SendFailedOpenBuyingStore(1, 0);
		return;
	}
	std::vector<const PRODUCTINFO_IN_BUYING_STORE*> products;
	int totalWeight = 0;
	__int64 totalZeny = 0;
	for (int i = 0; i < count; i++)
	{
		const AegisPkt35BuyingProduct *product = &packet.product[i];
		if (!m_pc->m_pcitemInventoryMgr.IsPossibleTradeItem(product->ITID) || product->count < 1 || product->count > 9999)
		{
			m_pc->ResetEffective(EFST_STOP, 0);
			m_pc->m_lockCounter--;
			m_pc->m_pcitemInventoryMgr.SendFailedOpenBuyingStore(1, 0);
			return;
		}
		totalWeight += g_itpMgr.GetItemWeight(product->ITID) * product->count;
		totalZeny += (__int64)product->price * product->count;
		products.push_back((const PRODUCTINFO_IN_BUYING_STORE *)product);
	}
	if (m_pc->IsMailWriting())
	{
		m_pc->ResetEffective(EFST_STOP, 0);
		m_pc->m_lockCounter--;
		m_pc->m_pcitemInventoryMgr.SendFailedOpenBuyingStore(1, 0);
		return;
	}
	if (m_pc->m_isLapineBoxOpen)
	{
		m_pc->ResetEffective(EFST_STOP, 0);
		m_pc->m_lockCounter--;
		m_pc->m_pcitemInventoryMgr.SendFailedOpenBuyingStore(1, 0);
		return;
	}
	if (m_pc->GetParameterValue64(VAR_MONEY) < totalZeny || totalZeny <= 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 23277, 4, timeGetTime());
		m_pc->ResetEffective(EFST_STOP, 0);
		m_pc->m_lockCounter--;
		m_pc->m_pcitemInventoryMgr.SendFailedOpenBuyingStore(1, 0);
		return;
	}
	const int maxWeight = max(m_pc->GetBodyMaxItemWeight(), 1);
	if ((m_pc->GetBodyItemWeight() + totalWeight) * 100 / maxWeight >= 90)
	{
		m_pc->m_lockCounter--;
		m_pc->ResetEffective(EFST_STOP, 0);
		m_pc->m_pcitemInventoryMgr.SendFailedOpenBuyingStore(2, totalWeight);
		return;
	}
	m_pc->m_pcitemInventoryMgr.OpenBuyingStore((const PACKET_CZ_REQ_OPEN_BUYING_STORE *)&packet, products);
}

// ---- OnReqClickToBuyingStore
#pragma pack(push, 1)
// OFFSET: 0x0051C8C3
// FUNCTION: fn_06096
void CPCPacketHandler::OnReqClickToBuyingStore(int in_Length)
{
	struct { short PacketType; unsigned long AID; } packet = { 0 };
	m_recvQueue->GetData(in_Length, (char *)&packet);
	if (m_pc->m_eventNo != 0)
		return;
	if (m_pc->m_pcitemInventoryMgr.IsMCStoreOpen() == 1)
		return;
	if (m_pc->m_pcitemInventoryMgr.m_BuyingStore.IsStoreOpen() == 1)
		return;
	if (m_pc->IsMailWriting() || m_pc->m_isLapineBoxOpen || m_pc->m_isStylingShopOpen == true)  // 0x51c90b
		return;
	if (m_pc->GetInstantVar((CInstantVar::enumVAR)0x4e) > 0)
		return;
	if (CheckMap(packet.AID, ((packet.AID) < 100000 ? (unsigned long)STORE_ASSISTANT_TYPE : 0)))
		m_pc->OnReqClickToBuyingStore(packet.AID);
}
#pragma pack(pop)

#pragma pack(push, 1)
struct PACKET_CZ_REQ_TRADE_BUYING_STORE
{
	/* 0000 */ short PacketType;
	/* 0002 */ short PacketLength;
	/* 0004 */ unsigned long makerAID;
	/* 0008 */ unsigned long UniqueID;
	/* 000C */ STORE_ASSISTANT_SELL list[1];
};
#pragma pack(pop)

// OFFSET: 0x0051EC9D
// FUNCTION: fn_06130
void CPCPacketHandler::OnReqTradeBuyingStore(int in_Length)
{
	const unsigned int listLength = in_Length - 12;
	if (in_Length > 0x34 || listLength % sizeof(STORE_ASSISTANT_SELL) != 0)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 23372, "%s AID(%d) GID(%d)", "CPCPacketHandler::OnReqTradeBuyingStore",
			m_pc->GetAccountID(), m_pc->GetCharacterID());
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 23373, 4, timeGetTime());
		return;
	}
	char buf[0x34 + 10] = { 0 };
	const PACKET_CZ_REQ_TRADE_BUYING_STORE* const packet = (const PACKET_CZ_REQ_TRADE_BUYING_STORE*)buf;
	m_recvQueue->GetData(in_Length, buf);
	if (m_pc->GetEffective(EFST_NOACTION_WAIT, 0) != 0)
		return;
	const unsigned long AID = packet->makerAID;
	const unsigned long type = AID < 100000 ? (unsigned long)STORE_ASSISTANT_TYPE : 0;
	bool isSameMap;
	if (m_pc->m_SSI_OpenType == 1)
		isSameMap = CheckSameMap(AID, type);
	else
		isSameMap = CheckMap(AID, type);
	if (!isSameMap)
		return;
	if (type == STORE_ASSISTANT_TYPE)
	{
		const STORE_ASSISTANT_SELL* const list = packet->list;
		const std::vector<STORE_ASSISTANT_SELL> items(list, list + listLength / sizeof(STORE_ASSISTANT_SELL));
		CStoreAssistant* const assistant = static_cast<CStoreAssistant*>(CCharacterMgr::GetObj()->FindCharacter(packet->makerAID, type));
		assistant->Sell(m_pc, packet->UniqueID, items);
		return;
	}
	m_pc->m_pcitemInventoryMgr.ReqTradeBuyingStore(buf, in_Length);
}

// ---- OnReqCloseBuyingStore (written)
// OFFSET: 0x0051C965
// FUNCTION: fn_06097
void CPCPacketHandler::OnReqCloseBuyingStore(int len)
{
	struct { short PacketType; } packet = { 0 };
	m_recvQueue->GetData(len, (char *)&packet);
	m_pc->m_pcitemInventoryMgr.CloseBuyingStore();
}

#pragma pack(push, 1)
struct AegisPkt36SearchStoreInfo  // PACKET_CZ_SEARCH_STORE_INFO: 0xf bytes and the two lists
{
	char PacketType[4];
	unsigned char StoreType;
	unsigned int MaxPrice;
	unsigned int MinPrice;
	unsigned char ITIDCount;
	unsigned char CardCount;
	ITEMID list[0x2a];  // 0x51fc93: 0xb9 bytes with the packet type
	char reserved[2];
};
#pragma pack(pop)

// ---- SSIRequest::SSIRequest
inline SSIRequest::SSIRequest(unsigned int in_MaxPrice, unsigned int in_MinPrice, unsigned int in_ReqAID, unsigned char in_StoreType,
	unsigned int in_MapID, const ITEMID* in_pITIDList, unsigned char in_ITIDCount, const ITEMID* in_pCardList,
	unsigned char in_CardCount)
{
	MaxPrice = in_MaxPrice;
	MinPrice = in_MinPrice;
	ReqAID = in_ReqAID;
	StoreType = in_StoreType;
	MapID = in_MapID;
	SearchType = 0;
	if (in_ITIDCount > 0 && in_pITIDList != 0)
	{
		for (int i = 0; i < in_ITIDCount; i++)
			ITIDList.push_back(in_pITIDList[i]);
		SearchType |= 1;
		if (MaxPrice != 0 || MinPrice != 0)
		{
			SearchType |= 8;
			if (MaxPrice > 0 && MinPrice == 0)
				SearchType |= 0x20;
			else if (MinPrice > 0 && MaxPrice == 0)
				SearchType |= 0x10;
			else
				SearchType |= 0x40;
		}
		if (in_CardCount > 0 && in_pCardList != 0)
		{
			for (int i = 0; i < in_CardCount; i++)
				CardInItemList.push_back(in_pCardList[i]);
			SearchType |= 4;
		}
	}
}

// OFFSET: 0x0051FC93
// FUNCTION: fn_06145
void CPCPacketHandler::OnSearchStoreInfo(int in_Length)
{
	const int listLength = in_Length - 0xf;
	if (in_Length > 0xf + 0x28 * (int)sizeof(ITEMID) || 0 != listLength % sizeof(ITEMID))
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 23472, "%s AID(%d) GID(%d)", "CPCPacketHandler::OnSearchStoreInfo",
			m_pc->GetAccountID(), m_pc->GetCharacterID());
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 23473, 4, timeGetTime());
		return;
	}
	AegisPkt36SearchStoreInfo packet = {0};
	m_recvQueue->GetData(in_Length, (char *)&packet);
	const unsigned char cards = packet.CardCount;
	const unsigned char items = packet.ITIDCount;
	const int itemCount = items;
	const int cardCount = cards;
	if (m_pc->m_SSI_OpenType == -1)
		return;
	if (items > 0x14 || cards > 0x14 || listLength != (itemCount + cardCount) * (int)sizeof(ITEMID))
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 23490, "%s AID(%d) GID(%d)", "CPCPacketHandler::OnSearchStoreInfo",
			m_pc->GetAccountID(), m_pc->GetCharacterID());
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 23491, 4, timeGetTime());
		return;
	}
	if (!STORE_SEARCH2::CStoreSearchMgr2::GetObj()->PossibleTime(m_pc->GetAccountID()))
	{
		struct { short PacketType; unsigned char result; } busy;
		busy.PacketType = HEADER_ZC_SEARCH_STORE_INFO_FAILED;
		busy.result = 3;
		m_pc->Send(3, (char *)&busy);
		return;
	}
	const ITEMID* const cardList = &packet.list[itemCount];
	STORE_SEARCH2::CRequestData request;
	request.Set(packet.MaxPrice, packet.MinPrice, m_pc->GetAccountID(), packet.StoreType, m_pc->GetMapID(), packet.list,
		items, cardList, cards);
	STORE_SEARCH2::CStoreSearchMgr2::GetObj()->InsertRequest(request);
}

// ---- OnSearchStoreInfoNexPage
// OFFSET: 0x00517D6D
// FUNCTION: fn_06006
void CPCPacketHandler::OnSearchStoreInfoNexPage(int in_Length)
{
	const int openType = m_pc->m_SSI_OpenType;
	if (openType == -1)
		return;
	unsigned long AID = m_pc->GetAccountID();
#pragma pack(push, 1)
	struct ResultPage  // 0x836, header and items in one packet
	{
		short PacketType;
		short length;
		unsigned char reserved;
		bool hasMore;
		unsigned char limitCount;
		char items[10 * sizeof(ResultItemInfo)];
	};
#pragma pack(pop)
	ResultPage* page = (ResultPage*)_malloca(sizeof(ResultPage));
	if (page == NULL)
		return;
	{
		page->PacketType = HEADER_ZC_SEARCH_STORE_INFO_ACK;
		page->hasMore = STORE_SEARCH2::CStoreSearchMgr2::GetObj()->GetCurSearchingDataCnt(AID) > 10;
		page->reserved = 0;
		const int limitCount = m_pc->m_SSI_LimitSearchCnt;
		page->limitCount = (unsigned char)limitCount;
		std::vector<ResultItemInfo> results = STORE_SEARCH2::CStoreSearchMgr2::GetObj()->GetSearchingData(AID , 10);
		if (!results.empty())
			memcpy_s(page->items, sizeof(page->items), &results[0], (int)results.size() * (int)sizeof(ResultItemInfo));
		page->length = (short)((int)results.size() * (int)sizeof(ResultItemInfo) + 7);
		m_pc->Send(page->length, (char *)page);
	}
	_freea(page);
}

// ---- OnCloseSearchStoreInfo (written)
// OFFSET: 0x00519198
// FUNCTION: fn_06032
void CPCPacketHandler::OnCloseSearchStoreInfo(int len)
{
	struct { short PacketType; } packet = { 0 };
	m_recvQueue->GetData(len, (char *)&packet);
	m_pc->ClearSearchStoreInfo();
}

// OFFSET: 0x0051FAD1
// FUNCTION: fn_06144
void CPCPacketHandler::OnSSIListItemClick(int in_Length)
{
#pragma pack(push, 1)
	struct
	{
		short PacketType;
		unsigned long storeAID;
		unsigned long SSI_ID;
		ITEMID ITID;
	} packet = {0};
#pragma pack(pop)
	m_recvQueue->GetData(in_Length, (char *)&packet);
	if (m_pc->m_SSI_OpenType == -1)
		return;
	if (m_pc->m_SSI_OpenType == 0)
	{
		tagPOINTS pos = STORE_SEARCH2::CStoreSearchMgr2::GetObj()->GetStorePos(m_pc->GetAccountID(), m_pc->GetMapID(), packet.ITID, packet.SSI_ID);
		if (-1 == pos.x && -1 == pos.y)
		{
			struct { short PacketType; unsigned char result; } notFound;
			notFound.PacketType = HEADER_ZC_SEARCH_STORE_INFO_FAILED;
			notFound.result = 4;
			m_pc->Send(3, (char *)&notFound);
			return;
		}
		struct { short PacketType; short x; short y; } found;
		found.PacketType = HEADER_ZC_SSILIST_ITEM_CLICK_ACK;
		found.x = pos.x;
		found.y = pos.y;
		m_pc->Send(6, (char *)&found);
	}
	else if (m_pc->m_SSI_OpenType == 1)
	{
		if (STORE_SEARCH2::CStoreSearchMgr2::GetObj()->IsExistSSI_ID(m_pc->GetAccountID(), m_pc->GetMapID(), packet.ITID, packet.SSI_ID) == false)
		{
			struct { short PacketType; unsigned char result; } notFound;
			notFound.PacketType = HEADER_ZC_SEARCH_STORE_INFO_FAILED;
			notFound.result = 4;
			m_pc->Send(3, (char *)&notFound);
			return;
		}
		if (!CheckSameMap(packet.storeAID, packet.storeAID < 100000 ? (unsigned long)STORE_ASSISTANT_TYPE : 0))
			return;
		if (m_pc->m_pcitemInventoryMgr.IsMCStoreOpen() == 1)
			return;
		if (m_pc->m_pcitemInventoryMgr.m_BuyingStore.IsStoreOpen() == 1)
			return;
		if (m_pc->IsMailWriting() || m_pc->m_isLapineBoxOpen || m_pc->m_isStylingShopOpen == true)
			return;
		if (m_pc->GetInstantVar((CInstantVar::enumVAR)0x4e) > 0)
			return;
		if (m_pc->m_eventNo != 0)
			return;
		if (STORE_SEARCH2::CStoreSearchMgr2::GetObj()->GetSearchingStoretype(m_pc->GetAccountID()) == 0)
			m_pc->OnReqItemListFromMCStore(packet.storeAID);
		else if (STORE_SEARCH2::CStoreSearchMgr2::GetObj()->GetSearchingStoretype(m_pc->GetAccountID()) == 1)
			m_pc->OnReqClickToBuyingStore(packet.storeAID);
	}
}

// ---- CheckSameMap (written)
// OFFSET: 0x0050C4BB
// FUNCTION: fn_05866
bool CPCPacketHandler::CheckSameMap(unsigned long in_AID, unsigned long in_Type)
{
	CCharacter* target = g_characterMgr.FindCharacter(in_AID, in_Type);
	if (target != NULL)
	{
		CMapRes* myMap = m_pc->m_mapRes;
		if (target->m_mapRes != NULL && myMap != NULL)
		{
			if (target->m_mapRes->GetID() == myMap->m_mapID)
				return true;
			return false;
		}
	}
	return false;
}

// ---- OnCZRecall_SSO
#pragma pack(push, 1)
#pragma pack(pop)

// OFFSET: 0x00512D69
// FUNCTION: fn_05909
void CPCPacketHandler::OnCZ_REQ_SCHEDULER_CASHITEM(const short& in_Packet)
{
	m_pc->OnSendScheduleCashItemList();
}

// ---- OnCZ_SE_CASHSHOP_OPEN (written)
// OFFSET: 0x0051803F
// FUNCTION: fn_06008
void CPCPacketHandler::OnCZ_SE_CASHSHOP_OPEN(const PACKET_CZ_SE_CASHSHOP_OPEN& in_packet)
{
	// 0x51803f: no cash shop outside a map and on the event map; what the shop's opening sets, it sets only when no password is asked
	if (m_pc->m_mapRes == NULL)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x5e33, 4, timeGetTime());
		return;
	}
	if (strcmp("new_event.gat", m_pc->m_mapRes->GetName()) == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x5e38, 4, timeGetTime());
		return;
	}
	if (m_pc->m_Open_SeSimpleCashShop)
		return;
	if (g_cashShopPasswordCheck != 0)
	{
		m_pc->OnCM_NOTIFY_CASHITEM();
		return;
	}
	m_pc->m_isTraderOpen = 0;
	m_pc->m_Open_SeSimpleCashShop = true;
		m_pc->OnSECashShopOpen();
}

// ---- OnCZReqSeCashTabCode
#pragma pack(push, 1)
// OFFSET: 0x00512D74
// FUNCTION: fn_05910
void CPCPacketHandler::OnCZReqSeCashTabCode()
{
	struct { short PacketType; short tabCode; } packet = {0};
	m_recvQueue->GetData(4, (char *)&packet);
	m_pc->OnReqSeCashTabCode(*(int*)&packet.tabCode);
}
#pragma pack(pop)

// ---- OnCZSePcBuyCashItemList
#pragma pack(push, 1)
// OFFSET: 0x00512DDC
// FUNCTION: fn_05912
void CPCPacketHandler::OnCZSePcBuyCashItemList(int in_Length)
{
	struct
	{
		short PacketType;
		short reserved;
		short count;
		int usePoint;
	} packet;
	const int headerSize = sizeof(packet);
	m_recvQueue->GetData(headerSize, (char *)&packet);
	if (packet.count > 10)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 24181,
			"aid = %d, gid = %d  buy count = %d",
			m_pc->GetAccountID(), m_pc->GetCharacterID(), packet.count);
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 24182, 4, timeGetTime());
		return;
	}
	const int listSize = packet.count * sizeof(CASH_BUY_ITEM);
	if (listSize != in_Length - headerSize)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 24191,
			"aid = %d, gid = %d  need size = %d, recv size = %d",
			m_pc->GetAccountID(), m_pc->GetCharacterID(), listSize + headerSize, in_Length);
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 24192, 4, timeGetTime());
		return;
	}
	if (g_cashShopPasswordCheck == 1)
	{
		const bool isAuth = m_pc->m_CashPasswordInfo.bIsAuth;
		if (isAuth == false)
			return;
	}
	CASH_BUY_ITEM fill = { 0 };
	std::vector<CASH_BUY_ITEM> items(packet.count, fill);
	m_recvQueue->GetData(listSize, (char *)&items[0]);
	if (m_bLockCashPoint != 1)
	{
		for (std::vector<CASH_BUY_ITEM>::const_iterator iter = items.begin(); iter != items.end(); ++iter)
		{
			if (iter->count >= 100)
			{
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x5e9b,
					"Simple Cashshop error AID(%d) GID(%d) ITID(%d) 100 < ITCnt(%d)", m_pc->GetAccountID(), m_pc->GetCharacterID(),
					iter->itemID, iter->count);
				return;
			}
		}
		m_bLockCashPoint = 1;
		m_pc->m_Open_SeSimpleCashShop = true;
		m_pc->m_isTraderOpen = 0;
		m_pc->OnSEPcBuyCashItemList(packet.count, items, packet.usePoint);
	}
}
#pragma pack(pop)

// 0x522c9f: the client's answer to CTask_ReassemblyPacket_AUTH's packet
// OFFSET: 0x00522C9F
// FUNCTION: fn_06169
void CPCPacketHandler::OnReassemblyPacketAnswer(const int in_PacketID)
{
	CReassemblyPacketAuth& auth = m_pc->m_ReassemblyPacketAuth;
	if (auth.m_SendCount > 0 && auth.m_AnswerPacketID == in_PacketID)
	{
		auth.m_SendCount = 0;
		return;
	}
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0xc7d,
		"[ReassemblyPacket] unknown auth recv SendPacketID(%d) RecvPacketID(%d) SendCnt(%d) -- GID(%d)",
		auth.m_SentPacketID, auth.m_AnswerPacketID, auth.m_SendCount, m_pc->GetCharacterID());
	m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0xc82, 4, timeGetTime());
}

// ---- OnCZSeCashShopClose (written)
// OFFSET: 0x00512D9C
// FUNCTION: fn_05911
void CPCPacketHandler::OnCZSeCashShopClose()
{
	m_pc->m_seCashPoint = 0;
	m_pc->m_sePoint = 0;
	m_pc->m_CashPasswordInfo.bIsAuth = 0;
	m_pc->m_Open_SeSimpleCashShop = false;
	struct { short PacketType; } packet = { 0 };
	m_recvQueue->GetData(2, (char *)&packet);
}

// ---- OnCZ_USE_SKILL (written)
// OFFSET: 0x00518528
// FUNCTION: fn_06014
void CPCPacketHandler::OnCZ_USE_SKILL(int in_SKID, int in_Level, unsigned long in_TargetID , int)
{
	switch (g_skillTypeInfoMgr.GetSKClass(in_SKID))
	{
	case 0:
		OnUseSkill((unsigned short)in_SKID, (short)in_Level, in_TargetID);
		break;
	case 1:
		OnUseSkill_Merce((unsigned short)in_SKID, (short)in_Level, in_TargetID);
		break;
	case 2:
		OnUseGuildSkill((unsigned short)in_SKID, (short)in_Level, in_TargetID);
		break;
	case 3:
		OnMercenary_UseSkill((unsigned short)in_SKID, (short)in_Level, in_TargetID);
		break;
	}
	((CPC*)m_pc)->m_pcSkill.m_abracadabraSKID = 0;
}

// ---- OnMercenary_UseSkill_ToGround
// OFFSET: 0x0051AC98
// FUNCTION: fn_06067
void CPCPacketHandler::OnMercenary_UseSkill_ToGround(int in_SKID, int in_Level, int in_xPos, int in_yPos)
{
	CNpcMercenary *merc = m_pc->m_pcBattle.GetMercenary();
	if (merc == 0 || merc->m_mapRes == 0)
		return;
	int skType = merc->GetSKType(in_SKID);
	unsigned short level = (unsigned short)merc->GetSKLevel(in_SKID);
	if ((short)level <= 0)
		return;
	if (in_Level > 0 && in_Level < (short)level)
		level = (unsigned short)in_Level;
	const unsigned short SKID = (unsigned short)in_SKID;
	CSkillTypeInfo *info = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID);
	if (info == 0)
		return;
	switch (skType)
	{
	case 0:
	case 1:
	case 4:
		if (!merc->IsSkillUsable(SKID))
			return;
		break;
	case 2:
		if ((short)merc->m_npcSkill.m_spellCastingSKID != 0 && in_SKID != SKID_SA_CASTCANCEL)
			return;
		break;
	}
	if (!merc->m_mapRes->IsDirectPath(merc->m_pathInfo.m_moveInfo.dxPos, merc->m_pathInfo.m_moveInfo.dyPos, in_xPos, in_yPos, 0))
	{
		m_pc->SkillUseAck(SKID, 0, false, USESKILL_FAIL);
		return;
	}
	if (!merc->IsSkillEnable(in_SKID, (short)level, 0))
		return;
	if (merc->GetEffective(EFST_RUN, 0) != 0)
		merc->ResetEffective(EFST_RUN, 0);
	int range = g_skillTypeInfoMgr.GetAttackRange(SKID, in_Level) + 1;
	if (range > 14)
		range = 14;
	int dx = merc->m_pathInfo.m_moveInfo.xPos - in_xPos;
	int dy = merc->m_pathInfo.m_moveInfo.yPos - in_yPos;
	if (in_SKID == SKID_AC_SHOWER)
	{
		if (abs(dx) > range || abs(dy) > range)
			return;
	}
	else
	{
		if (sqrt((float)(dx * dx + dy * dy)) > (float)(range + 1))
			return;
	}
	merc->m_npcUpdater.Stop();
	unsigned long lastTime = merc->GetAttackLastTime();
	unsigned long now = timeGetTime();
	if (now - lastTime < (unsigned long)(merc->GetAttackMotionTime() + g_AMTterm))
		return;
	merc->SetAttackLastTime(now);
	int spCost = merc->GetSPcostForSkill(in_SKID, (short)level, skType, info);
	if (skType != 2 && skType != 3 && merc->GetSP() < spCost)
	{
		m_pc->SkillUseAck(SKID, 0, false, USESKILL_FAIL_SP_INSUFFICIENT);
		return;
	}
	if (merc->GetEffective(EFST_CLOAKINGEXCEED, 0) != 0)
		merc->ResetEffective(EFST_CLOAKINGEXCEED, 0);
	if (merc->GetEffectState() & EFFECTSTATE_HIDING)
		merc->ResetEffectState(EFFECTSTATE_HIDING);
	int castTime = merc->GetSKCastingTM(info, (short)level, 0, in_xPos, in_yPos);
	COMMAND_QUEUE command;
	command.commandID = USE_GROUNDSKILL_IN;
	command.executionTime = timeGetTime();
	command.sender = merc->GetAccountID();
	command.par1 = in_SKID;
	command.par2 = in_xPos;
	command.par3 = in_yPos;
	command.par4 = (short)level;
	command.par5 = spCost;
	if (castTime > 0)
	{
		PACKET_ZC_USESKILL_ACK ack;
		ack.PacketType = HEADER_ZC_USESKILL_ACK;
		ack.property = info->GetProperty();
		ack.targetID = 0;
		ack.xPos = (short)in_xPos;
		ack.yPos = (short)in_yPos;
		ack.SKID = SKID;
		ack.delayTime = castTime;
		ack.AID = merc->GetAccountID();
		m_pc->Send(0x18, (char *)&ack);
		m_pc->MultiCast((char *)&ack, 0x18);
		command.executionTime += castTime;
		merc->SetSpellCasting(SKID);
	}
	merc->InsertCommand(&command);
	int magicPower = merc->GetEffective(EFST_MAGICPOWER, 0);
	if (magicPower != 0)
	{
		if (magicPower & ~0xff)
			merc->ResetEffective(EFST_MAGICPOWER, 0);
		else if (info->m_pattern == 2)
			merc->UpdateEffective(EFST_MAGICPOWER, 0x100, 0);
	}
	merc->m_lastTargetAID = 0;
}

// ---- OnUseSkillToGround_Homun
// OFFSET: 0x005226BE
// FUNCTION: fn_06166
void CPCPacketHandler::OnUseSkillToGround_Homun(int in_SKID, int in_Level, int in_xPos, int in_yPos)
{
	CNpcHomun *homun = m_pc->m_pcBattle.GetMyHomun();
	if (homun == 0 || homun->m_mapRes == 0 || m_pc->m_mapRes == 0)
		return;
	CSkillTypeInfo *info = g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)in_SKID);
	if (info == 0 || info->m_type != 2)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x5fe2, "SKILLTYPE != SKILLTYPE_TOGROUND");
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 24547, 4, timeGetTime());
		return;
	}
	unsigned short level = homun->GetSKLevel((unsigned short)in_SKID);
	if ((short)level <= 0)
		return;
	if (in_Level > 0 && in_Level < (short)level)
		level = (unsigned short)in_Level;
	if (!homun->m_mapRes->IsDirectPath(homun->m_pathInfo.m_moveInfo.xPos, homun->m_pathInfo.m_moveInfo.yPos, in_xPos, in_yPos, 0))
		return;
	if (!homun->IsSkillEnable((unsigned short)in_SKID, (short)level, 0) || !homun->IsSkillUsable((unsigned short)in_SKID))
	{
		homun->OnEmotion(ET_THINK);
		return;
	}
	if ((short)homun->m_npcSkill.m_spellCastingSKID != 0)
		return;
	int range = g_skillTypeInfoMgr.GetAttackRange((unsigned short)in_SKID, in_Level) + 1;
	if (range > 14)
		range = 14;
	int dx = homun->m_pathInfo.m_moveInfo.xPos - in_xPos;
	int dy = homun->m_pathInfo.m_moveInfo.yPos - in_yPos;
	if (sqrt((float)(dx * dx + dy * dy)) > range + 1)
		return;
	homun->m_npcUpdater.Stop();
	int spCost = homun->GetSPcostForSkill(in_SKID, (short)level, 0, info);
	if (homun->GetSP() < spCost)
	{
		homun->OnEmotion(ET_THINK);
		return;
	}
	homun->StartUseSkill();
	int castTime = info->GetCastStatDelay((short)level);
	castTime += (homun->GetDexValue() * 2 + homun->GetIntValue()) * castTime / -1000;
	if (castTime < 0)
		castTime = 0;
	castTime += info->GetCastFixedDelay((short)level);
	COMMAND_QUEUE command;
	command.commandID = USE_GROUNDSKILL_IN;
	command.executionTime = timeGetTime();
	command.sender = homun->GetAccountID();
	command.par1 = in_SKID;
	command.par2 = in_xPos;
	command.par3 = in_yPos;
	command.par4 = (short)level;
	command.par5 = spCost;
	if (castTime > 0)
	{
		PACKET_ZC_USESKILL_ACK ack;
		ack.PacketType = HEADER_ZC_USESKILL_ACK;
		ack.property = info->GetProperty();
		ack.targetID = 0;
		ack.SKID = (unsigned short)in_SKID;
		ack.delayTime = castTime;
		ack.xPos = (short)in_xPos;
		ack.yPos = (short)in_yPos;
		ack.AID = homun->GetAccountID();
		m_pc->Send(0x18, (char *)&ack);
		m_pc->MultiCast((char *)&ack, 0x18);
		command.executionTime += castTime;
		homun->SetSpellCasting((unsigned short)in_SKID);
	}
	homun->InsertCommand(&command);
}

// ---- OnUseSkillToGround
// OFFSET: 0x005221DB
// FUNCTION: fn_06165
void CPCPacketHandler::OnUseSkillToGround(int in_SKID, int in_Level, int in_xPos, int in_yPos, char in_Dir)
{
	if (m_pc->GetEffective(EFST_NOACTION_WAIT, 0) != 0)
		return;
	int skillType = m_pc->m_pcSkill.GetSkillType((unsigned short)in_SKID);
	switch (skillType)
	{
	case 0:
	case 1:
	case 4:
		if (!m_pc->IsSkillUsable((unsigned short)in_SKID))
			return;
		break;
	case 2:
			if (m_pc->m_pcSkill.GetSpellCastingSKID() != 0 && in_SKID != SKID_SA_CASTCANCEL)
			return;
		break;
	}
	m_pc->CancelLockOnMode();
	short level = m_pc->m_pcSkill.GetSkillLevel((unsigned short)in_SKID, 0);
	if (level <= 0)
		return;
	if (in_Level > 0 && in_Level < level)
		level = (short)in_Level;
	CSkillTypeInfo *info = g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)in_SKID);
	if (info == 0)
		return;
	if (m_pc->m_mapRes == 0)
		return;
	const int yPos = m_pc->m_pathInfo.m_moveInfo.dyPos;
	const int xPos = m_pc->m_pathInfo.m_moveInfo.dxPos;
	if (!m_pc->m_mapRes->IsDirectPath(xPos, yPos, in_xPos, in_yPos, 0))
	{
		m_pc->SkillUseAck((unsigned short)in_SKID, 0, false, USESKILL_FAIL);
		return;
	}
	if (!m_pc->IsSkillEnable(in_SKID, level, in_xPos, in_yPos))
		return;
	if (m_pc->GetEffective(EFST_RUN, 0) != 0)
		m_pc->ResetEffective(EFST_RUN, 0);
	int range = g_skillTypeInfoMgr.GetAttackRange((unsigned short)in_SKID, in_Level) + m_pc->GetPlusAttRange() + 1;
	if (range > 14)
		range = 14;
	int dx = m_pc->m_pathInfo.m_moveInfo.xPos - in_xPos;
	int dy = m_pc->m_pathInfo.m_moveInfo.yPos - in_yPos;
	if (in_SKID == SKID_AC_SHOWER)
	{
		if (abs(dx) > range || abs(dy) > range)
			return;
	}
	else
	{
		if (sqrt((float)(dx * dx + dy * dy)) > range + 1)
			return;
	}
	m_pc->m_pcClientUpdater.StopMove();
	long lastTime;
	m_pc->GetAttackLastTime(lastTime);
	unsigned long now = timeGetTime();
	if (now - lastTime < (unsigned long)(m_pc->GetAttackMotionTime() + g_AMTterm))
		return;
	m_pc->SetAttackLastTime(now);
	int spCost = m_pc->GetSPcostForSkill(in_SKID, level, skillType, info);
	if (skillType != 2 && skillType != 3 && m_pc->GetSP() < spCost)
	{
		m_pc->SkillUseAck((unsigned short)in_SKID, 0, false, USESKILL_FAIL_SP_INSUFFICIENT);
		return;
	}
			if (in_SKID == SKID_SU_LOPE)  // no farther than the leap goes
			{
				const int lopeX = m_pc->m_pathInfo.m_moveInfo.xPos - in_xPos;
				const int lopeY = m_pc->m_pathInfo.m_moveInfo.yPos - in_yPos;
				const float distance = (float)sqrt((float)(lopeX * lopeX + lopeY * lopeY));
				static SK_SU_LOPE* cpSK_SU_LOPE = (SK_SU_LOPE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SU_LOPE);
				if (distance > (float)cpSK_SU_LOPE->GetDistance(in_Level))
				{
					m_pc->SkillUseAck(SKID_SU_LOPE, 0, false, USESKILL_FAIL_POS);
					return;
				}
			}
	if (m_pc->GetEffective(EFST_CLOAKINGEXCEED, 0) != 0)
		m_pc->ResetEffective(EFST_CLOAKINGEXCEED, 0);
	if (m_pc->GetEffectState() & EFFECTSTATE_HIDING)
		m_pc->ResetEffectState(EFFECTSTATE_HIDING);
	m_pc->ResetEffective(EFST_SPELLFIST, 0);
	int castTime = m_pc->m_pcBattle.GetSKCastingTM(info, level, 0, in_xPos, in_yPos, spCost);
	COMMAND_QUEUE command;
	command.commandID = USE_GROUNDSKILL_IN;
	command.executionTime = timeGetTime();
	command.sender = m_pc->GetAccountID();
	command.par1 = in_SKID;
	command.par2 = in_xPos;
	command.par3 = in_yPos;
	command.par4 = level;
	command.par5 = spCost;
			command.par6 = in_Dir;
	bool isDisposable = skillType == 2 || skillType == 3;
	SendPACKET_ZC_USESKILL_ACK2(m_pc, 0, (unsigned short)in_SKID, info->GetProperty(), in_xPos, in_yPos, castTime, isDisposable);
	if (castTime > 0)
		m_pc->SetSpellCasting((unsigned short)in_SKID, level);
	command.executionTime += castTime;
	m_pc->InsertCommand(&command);
	int magicPower = m_pc->GetEffective(EFST_MAGICPOWER, 0);
	if (magicPower != 0)
	{
		if (magicPower & ~0xff)
			m_pc->ResetEffective(EFST_MAGICPOWER, 0);
		else if (info->m_pattern == 2)
			m_pc->UpdateEffective(EFST_MAGICPOWER, 0x100, 0);
	}
	m_pc->m_lastTargetAID = 0;
}


// ---- OnCZ_USE_SKILL_TOGROUND (written)
// OFFSET: 0x0051859F
// FUNCTION: fn_06015
void CPCPacketHandler::OnCZ_USE_SKILL_TOGROUND(int in_SKID, int in_Level, int in_xPos, int in_yPos, char in_Dir)
{
	switch (g_skillTypeInfoMgr.GetSKClass(in_SKID))
	{
	case 1:
		OnUseSkillToGround_Homun(in_SKID, in_Level, in_xPos, in_yPos);
		break;
	case 3:
		OnMercenary_UseSkill_ToGround(in_SKID, in_Level, in_xPos, in_yPos);
		break;
	default:
		OnUseSkillToGround(in_SKID, in_Level, in_xPos, in_yPos, in_Dir);
		break;
	}
}

// ---- StartPath (draft: 1)
// OFFSET: 0x00523D4B
// FUNCTION: fn_06188
// OFFSET: 0x00523D4B
// FUNCTION: fn_06188
int CPCPacketHandler::StartPath(const unsigned char* const in_pDest, unsigned long now)
{
	PACKET_ZC_NOTIFY_PLAYERMOVE reply;
	int x0;
	int y0;
	int sx0;
	int sy0;
	int destX = 0;
	int destY = 0;
	int destDir;
	DecodePosDir(in_pDest, destX, destY, destDir);
	CMapRes *mapRes = m_pc->m_mapRes;
	if (mapRes == 0 || mapRes->IsMovableCell(destX, destY) == 0)
		return 0;
	float x = 0.0f;
	float y = 0.0f;
	int dir = 0;
	if (m_pc->m_pathInfo.m_moveInfo.state == 0)
		m_pc->m_pathInfo.GetPos(m_pc->GetSpeed(), now, x, y, dir);
	else
	{
		x = (float)m_pc->m_pathInfo.m_moveInfo.xPos;
		y = (float)m_pc->m_pathInfo.m_moveInfo.yPos;
	}
	x0 = 0;
	y0 = 0;
	sx0 = 0;
	sy0 = 0;
	if (x == (float)destX && y == (float)destY)
	{
		reply.PacketType = HEADER_ZC_NOTIFY_PLAYERMOVE;
		reply.moveStartTime = timeGetTime();
		TransformFloatPosCellPos(x, x0, sx0);
		TransformFloatPosCellPos(y, y0, sy0);
		EncodeSrcDst(x0, y0, destX, destY, sx0, sy0, reply.MoveData);
		m_pc->Send(12, (char *)&reply);
		return 0;
	}
	TransformFloatPosCellPos(x, x0, sx0);
	TransformFloatPosCellPos(y, y0, sy0);
	if (m_pc->GetHealthState() & HEALTHSTATE_CONFUSION)
	{
		destX = x0;
		destY = y0;
		mapRes->GetRandomPosByRange(destX, destY, 7, 7, 0);
	}
	if (m_pc->m_mapRes->FindPath(now, x0, y0, sx0, sy0, destX, destY, m_pc->GetSpeed(), &m_pc->m_pathInfo) == 0)
		return 0;
	m_pc->m_pathInfo.m_moveInfo.state = 0;
	m_pc->m_pathInfo.m_moveInfo.LastTime = now;
	m_pc->m_pathInfo.m_moveInfo.dxPos = destX;
	m_pc->m_pathInfo.m_moveInfo.dyPos = destY;
	return 1;
}


// ---- OnCZ_REQUEST_MOVE
// OFFSET: 0x00514BE7
// FUNCTION: fn_05960
void CPCPacketHandler::OnCZ_REQUEST_MOVE(const unsigned char* const in_pDest)
{
	if (m_pc->m_isValid == 0)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x61af, "On Move Error");
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 25008, 4, timeGetTime());
		return;
	}
	unsigned long now = timeGetTime();
	if (now - m_pc->m_pathInfo.m_moveInfo.LastTime < 0x15e)
		return;
	if (m_pc->IsMovable() == 0)
		return;
	if (m_pc->m_isTraderOpen != 0)  // 0x514c7e
		return;
	if (m_pc->m_isProgress)
	{
		m_pc->OnStopedProgress();
		return;
	}
	if (m_pc->m_eventNo != 0)
		return;
	if (m_pc->GetEffective(EFST_RUN, 0) != 0)
		return;
	if (m_pc->GetEffective(EFST_WUGDASH, 0) != 0)
		return;
	m_pc->ResetEffective(EFST_SU_STOOP, 0);  // 0x514ce4
	if (m_pc->m_open_simpleCashShop == true)
		m_pc->m_open_simpleCashShop = false;
	m_pc->m_isTraderOpen = 0;
	m_pc->CancelLockOnMode();
	if (StartPath(in_pDest, now) == 0)
		return;
	m_pc->m_characterInfo.headDir = 0;
	PACKET_ZC_NOTIFY_PLAYERMOVE reply = {0};
	reply.PacketType = HEADER_ZC_NOTIFY_PLAYERMOVE;
	reply.moveStartTime = m_pc->m_pathInfo.m_moveInfo.LastTime;
	int x0 = 0;
	int y0 = 0;
	int sx0 = 0;
	int sy0 = 0;
	TransformFloatPosCellPos(m_pc->m_pathInfo.GetStartPointX(), x0, sx0);
	TransformFloatPosCellPos(m_pc->m_pathInfo.GetStartPointY(), y0, sy0);
	int destX = m_pc->m_pathInfo.m_moveInfo.dxPos;
	int destY = m_pc->m_pathInfo.m_moveInfo.dyPos;
	EncodeSrcDst(x0, y0, destX, destY, sx0, sy0, reply.MoveData);
	m_pc->Send(12, (char *)&reply);
	BroadcastNewPosition(destX, destY);
}

// ---- OnCZ_ITEM_PICKUP (written)
// OFFSET: 0x00513F47
// FUNCTION: fn_05938
void CPCPacketHandler::OnCZ_ITEM_PICKUP(unsigned long in_ITAID)
{
	if (!m_pc->m_isValid)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 25085, 4, timeGetTime());
	}
	else
	{
		m_pc->CancelLockOnMode();
		Request request;
		request.par1 = in_ITAID;
		request.SetID(13);
		m_pc->OnDispatchClientRequest(&request);
	}
}

// ---- OnCZ_MACRO_USE_SKILL
// OFFSET: 0x00514089
// FUNCTION: fn_05943
void CPCPacketHandler::OnCZ_MACRO_USE_SKILL(const PACKET_CZ_MACRO_USE_SKILL& in_packet)
{
	m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6211, 4, timeGetTime());
}

// ---- OnCZ_MACRO_USE_SKILL_TOGROUND
// OFFSET: 0x005140B0
// FUNCTION: fn_05944
void CPCPacketHandler::OnCZ_MACRO_USE_SKILL_TOGROUND(PACKET_CZ_MACRO_USE_SKILL_TOGROUND in_packet)
{
	m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x621b, 4, timeGetTime());
}

// ---- OnCZ_MACRO_REQUEST_MOVE
// OFFSET: 0x00514062
// FUNCTION: fn_05942
void CPCPacketHandler::OnCZ_MACRO_REQUEST_MOVE(const PACKET_CZ_MACRO_REQUEST_MOVE& in_packet)
{
	m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6225, 4, timeGetTime());
}

// ---- OnCZ_MACRO_ITEM_PICKUP
// OFFSET: 0x00514014
// FUNCTION: fn_05940
void CPCPacketHandler::OnCZ_MACRO_ITEM_PICKUP(PACKET_CZ_MACRO_ITEM_PICKUP in_packet)
{
	m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x622f, 4, timeGetTime());
}

// ---- OnCZ_MACRO_REQUEST_ACT
// OFFSET: 0x0051403B
// FUNCTION: fn_05941
void CPCPacketHandler::OnCZ_MACRO_REQUEST_ACT(const PACKET_CZ_MACRO_REQUEST_ACT& in_packet)
{
	m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6239, 4, timeGetTime());
}

// ---- OnCZ_MACRO_START
void CPCPacketHandler::OnCZ_MACRO_START(const PACKET_CZ_MACRO_START& in_packet)
{
	if (m_pc->GetEffective(EFST_MACRO_PERMIT, 0) == 0)
	{
		int count = m_pc->GetInstantVar((CInstantVar::enumVAR)0x47);
		m_pc->SetInstantVar((CInstantVar::enumVAR)0x47, count + 1);
		if (m_pc->GetInstantVar((CInstantVar::enumVAR)0x47) > 60)
			m_pc->AddErrorCnt("PCPacketHandler.cpp", 18410, 4, timeGetTime());
	}
	else
	{
		m_pc->SetEffective(EFST_MACRO_PLAY, 9999, timeGetTime(), 0, 0, 0);
	}
}

// ---- OnCZ_REMOVE_AID
#pragma pack(push, 1)
// OFFSET: 0x005147B5
// FUNCTION: fn_05956
void CPCPacketHandler::OnCZ_REMOVE_AID(const PACKET_CZ_REMOVE_AID& in_packet)
{
	if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), 0xb) == 0)
		return;
	char text[256] = {0};
	sprintf_s(text, 256, "Remove AID %d ", m_pc->GetAccountID());
	g_errorLogs.MoveLog(text);
	// ASB6 0x4ccee6: goes to a character of that name that is online here; only otherwise asks the inter server.
	CPC *target = g_characterMgr.FindCharacter(in_packet.AccountName);
	if (target != 0)
	{
		int x = 0;
		int y = 0;
		target->GetParameterValue(VAR_CURXPOS, x);
		target->GetParameterValue(VAR_CURYPOS, y);
		if (target->m_mapRes == 0)
			return;
		GM_WARP_MSG msg;
		msg.xPos = x;
		msg.yPos = y;
		msg.type = 0;
		memcpy_s(msg.mapName, 16, target->m_mapRes->GetName(), 16);
		g_characterMgr.SendMsg(m_pc, m_pc, CM_MAPMOVE, (int)&msg, 3, 0, MSGpar::CVar());
		ResetReqGuildTime();
		return;
	}
	struct
	{
		short PacketType;
		unsigned long zero;
		unsigned long AID;
		int dxPos;
		int dyPos;
		char accountName[24];
	} request = { 0 };
	request.PacketType = HEADER_ZI_MOVE;
	request.zero = 0;
	request.AID = m_pc->GetAccountID();
	request.dxPos = m_pc->m_pathInfo.m_moveInfo.dxPos;
	request.dyPos = m_pc->m_pathInfo.m_moveInfo.dyPos;
	memcpy_s(request.accountName, 24, in_packet.AccountName, 24);
	request.accountName[23] = 0;
	MakeLower(request.accountName);
	g_characterMgr.SendToIServer(42, (char *)&request);
}
#pragma pack(pop)

// ---- OnCZ_CONTACTNPC
// OFFSET: 0x00513429
// FUNCTION: fn_05925
void CPCPacketHandler::OnCZ_CONTACTNPC(const PACKET_CZ_CONTACTNPC& in_packet)
{
	if (m_pc->IsValid() == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6341, 4, timeGetTime());
		return;
	}
	if (m_pc->GetEffective(EFST_NOACTION_WAIT, 0) != 0)
		return;
	if (m_pc->GetEffective(EFST_BLOCKING_PLAY, 0) != 0)  // 0x51347a
		return;
	if (m_pc->GetState() == CHARACTER_STATE_DEAD)
		return;
	if (m_pc->m_itemScriptEventNo != 0)
		return;
	if (g_SimpleCashShop == 1 && m_pc->m_open_simpleCashShop == true)
		return;
	if (m_pc->m_isTraderOpen != 0 || m_pc->GetEffective(EFST_OPEN_NPC_MARKET, 0) != 0 || m_pc->IsMailWriting() || m_pc->m_isLapineBoxOpen
		|| m_pc->m_isStylingShopOpen == true)
		return;
	if (m_pc->m_lockCounter > 0 || m_pc->m_eventNo > 0)
	{
		m_pc->SendZCMsg(MSI_BUSY);
		return;
	}
	if (g_ForeignCode != 1 && m_pc->m_PersonalInfo.isPCBang == 1 && m_pc->m_PersonalInfo.ExpFactor == 0)
		return;
	CCharacter *npc = g_characterMgr.FindCharacter(in_packet.NAID, 1);
	if (npc == 0)
	{
		// ZC_NPCACK_ENABLE: the client unlocks its NPC click (the base sends the 2-byte header only)
		struct { short PacketType; } ack = { HEADER_ZC_NPCACK_ENABLE };
		m_pc->Send(sizeof(ack), (char*)&ack);
		return;
	}
	if (m_pc->m_fvarb_HideFromMonster())  // 0x51357d
		return;
	if (npc->GetType() != NPC_EVT_TYPE)
		return;
	if ((npc->GetEffectState() & EFFECTSTATE_BURROW) != 0)
		return;
	if (npc->m_mapRes == 0 || m_pc->m_mapRes == 0)
		return;
	if (npc->m_mapRes != m_pc->m_mapRes)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6398, 4, timeGetTime());
		return;
	}
	int x = 0, y = 0;
	npc->GetParameterValue(VAR_CURXPOS, x);
	npc->GetParameterValue(VAR_CURYPOS, y);
	if (abs(m_pc->m_pathInfo.m_moveInfo.xPos - x) >= 18 || abs(m_pc->m_pathInfo.m_moveInfo.yPos - y) >= 18)
		return;
	m_pc->m_lastNPCAID = in_packet.NAID;
	unsigned char npcType = g_characterMgr.GetNpcType(in_packet.NAID);
	if (npcType == 0x24 || npcType == 3)
		m_pc->m_isTraderOpen = 1;
	switch (in_packet.type)
	{
	case 1:  // the PC touches the NPC
		g_characterMgr.SendMsg(m_pc, npc, CM_PC_TOUCH_IN_NPC, 0, 0, 0, MSGpar::CVar());
		break;
	}
}

// ASB7 0x522d21
void CPCPacketHandler::OnMarketClose()
{
	m_pc->m_isTraderOpen = 0;
	m_pc->ResetEffective(EFST_OPEN_NPC_MARKET, 0);
}

// ASB7 0x522d3e: after the head the item numbers and counts
// OFFSET: 0x00522D3E
// FUNCTION: fn_06171
void CPCPacketHandler::OnMarketPurchase(const char* in_pPacket, int in_length)
{
	if (!m_pc->IsValid())
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x68e7, 4, timeGetTime());
		return;
	}
	if (!CheckMap(m_pc->m_lastNPCAID, 1))
		return;
	if (m_pc->GetEffective(EFST_OPEN_NPC_MARKET, 0) == 0)
	{
		m_pc->m_isTraderOpen = 0;
		return;
	}
	if (m_pc->GetEffective(EFST_NOACTION_WAIT, 0) > 0)
		return;
#pragma pack(push, 1)
	struct PACKET_ZC_PC_PURCHASE_RESULT
	{
		short PacketType;
		unsigned char result;
	};
#pragma pack(pop)
	if (m_pc->m_exchangeItemInfo.AID != 0)
	{
		PACKET_ZC_PC_PURCHASE_RESULT packet;
		packet.PacketType = HEADER_ZC_PC_PURCHASE_RESULT;
		packet.result = 5;
		m_pc->Send(sizeof(packet), (char*)&packet);
		return;
	}
	typedef CPCItemInventoryMgr::CZ_MARKET_ITEM ITEM;
	unsigned int count = (unsigned int)(in_length - 4) / sizeof(ITEM);
	if (in_length != (int)(count * sizeof(ITEM)) + 4)
		return;
	std::vector<ITEM> marketItems;
	const ITEM* const items = (const ITEM*)(in_pPacket + 4);
	marketItems.insert(marketItems.end(), items, items + count);
	PurchaseMarketItem(m_pc, marketItems);
}

// ---- OnCZ_CHOPOKGI
// OFFSET: 0x00513098
// FUNCTION: fn_05918
void CPCPacketHandler::OnCZ_CHOPOKGI(const PACKET_CZ_CHOPOKGI&)
{
	if (CPC::GetCategorySecondJob((short)m_pc->m_characterInfo.job) != JT_SUPERNOVICE)
		return;
	const int maxLevel = GetMaxCharacterLevel((short)m_pc->m_characterInfo.job);
	if (m_pc->m_characterInfo.clevel >= maxLevel)
		return;
	PARAMVALUE exp = m_pc->GetParameterValue64(VAR_EXP);
	if (exp <= 0)
		return;
	PARAMVALUE nextExp = g_expParameter.GetNextExp(m_pc->m_characterInfo.clevel, m_pc->m_characterInfo.job);
	if (nextExp <= 0)
		return;
	if ((int)((double)exp / nextExp * 1000.0) % 100 != 0)
		return;
	m_pc->SetEffective(EFST_EXPLOSIONSPIRITS, 180000, 500, 0, 0, 0);
	m_pc->NotifyUseSkill(SKID_MO_EXPLOSIONSPIRITS, m_pc->m_characterInfo.accountID, m_pc->m_characterInfo.accountID, 5, true);
}

// ---- OnCZ_REQ_CHANGECART
namespace _CHANGE_CART
{
// OFFSET: 0x005118C9
// FUNCTION: fn_05880
const std::map<int, int> GetTableInfo()
{
	std::map<int, int> tbInfo;
	tbInfo[1] = 1;
	tbInfo[2] = 41;
	tbInfo[3] = 66;
	tbInfo[4] = 81;
	tbInfo[5] = 91;
	tbInfo[6] = 101;
	tbInfo[7] = 111;
	tbInfo[8] = 121;
	tbInfo[9] = 131;
	tbInfo[0xa] = 999;
	tbInfo[0xb] = 999;
	tbInfo[0xc] = 999;
	tbInfo[0xd] = 100;
	return tbInfo;
}

// OFFSET: 0x00511B91
// FUNCTION: fn_05883
bool IsAbleChangeCart(int in_Num, int in_Level)
{
	static const std::map<int, int> tbInfo = GetTableInfo();
	std::map<int, int>::const_iterator it = tbInfo.find(in_Num);
	if (it == tbInfo.end() || in_Level < it->second)
		return false;
	return true;
}
}


// OFFSET: 0x00515861
// FUNCTION: fn_05973
void CPCPacketHandler::OnCZ_REQ_CHANGECART(const PACKET_CZ_REQ_CHANGECART& in_packet)
{
	if (m_pc->m_pcitemInventoryMgr.GetBodyItemWeightByPercent() >= 90)
		return;
	if (m_pc->IsSkillUsable(0x9a) == 0)
		return;
	if (m_pc->GetEffective(EFST_ON_PUSH_CART, 0) == 0)
		return;
	if (_CHANGE_CART::IsAbleChangeCart(in_packet.num, m_pc->m_characterInfo.clevel))
		m_pc->SetEffective(EFST_ON_PUSH_CART, 9999, in_packet.num, 0, 0, 0);
}

// ---- OnCZ_SELECTCART
// OFFSET: 0x00517E67
// FUNCTION: fn_06007
void CPCPacketHandler::OnCZ_SELECTCART(const PACKET_CZ_SELECTCART& in_packet)
{
	if (in_packet.Identity == 0 || in_packet.type == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x64df, 4, timeGetTime());
		return;
	}
	int identity = m_pc->GetInstantVar((CInstantVar::enumVAR)0x4f);
	if (in_packet.Identity != identity)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x64e7, 4, timeGetTime());
		return;
	}
	if (m_pc->GetEffective(EFST_ON_PUSH_CART, 0) == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x64ee, 4, timeGetTime());
		return;
	}
	if ((short)identity == 0x9f0)
	{
		static SK_MC_CARTDECORATE *cpSK_MC_CARTDECORATE = (SK_MC_CARTDECORATE *)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MC_CARTDECORATE);
		{
			std::vector<unsigned char> cartArray = cpSK_MC_CARTDECORATE->GetSelectCartArray(m_pc->GetInstantVar((CInstantVar::enumVAR)0x50));
			std::vector<unsigned char>::iterator iter = std::find(cartArray.begin(), cartArray.end(), in_packet.type);
			if (iter == cartArray.end())
			{
				m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x64fe, 4, timeGetTime());
				return;
			}
		}
		m_pc->SetInstantVar((CInstantVar::enumVAR)0x4f, 0);
		m_pc->SetEffective(EFST_ON_PUSH_CART, 9999, in_packet.type, 0, 0, 0);
	}
	else
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6504, 4, timeGetTime());
}

// ---- OnCZ_REQ_MERGE_ITEM
// OFFSET: 0x005167BE
// FUNCTION: fn_05990
void CPCPacketHandler::OnCZ_REQ_MERGE_ITEM(int in_Length, const char* in_pBuf)
{
	if (m_pc->GetLockCounter() < 1)
	{
		m_pc->SetInstantVar((CInstantVar::enumVAR)0x4e, 0);
		return;
	}
	if (m_pc->GetLockCounter() > 1)
	{
		m_pc->SetInstantVar((CInstantVar::enumVAR)0x4e, 0);
		m_pc->m_lockCounter--;
		return;
	}
	if (m_pc->GetInstantVar((CInstantVar::enumVAR)0x4e) == 0)
	{
		m_pc->m_lockCounter--;
		return;
	}
	if (m_pc->m_pcitemInventoryMgr.IsStoreOpen() == 0 && !m_pc->m_isGuildStoreOpen
		&& !m_pc->IsMailWriting() && !m_pc->m_isLapineBoxOpen && m_pc->m_isStylingShopOpen != true
		&& m_pc->m_pcitemInventoryMgr.IsMCStoreOpen() == 0
		&& m_pc->m_pcitemInventoryMgr.m_BuyingStore.IsStoreOpen() == 0)
	{
		if (*(short *)(in_pBuf + 2) != in_Length || *(short *)(in_pBuf + 2) == 4)
		{
			m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6577, 4, timeGetTime());
			return;
		}
		int count = in_Length - 4;
		if (count % 2 != 0)
		{
			m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x657e, 4, timeGetTime());
			return;
		}
		const short *p = (const short *)(in_pBuf + 4);
		count /= 2;
		if (count <= 1)
		{
			m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6587, 4, timeGetTime());
			return;
		}
		std::vector<short> items;
		for (int i = 0; i < count; i++, p++)
			items.push_back(*p);
		m_pc->m_pcitemInventoryMgr.MergeItem(items);
		m_pc->m_lockCounter--;
		m_pc->SetInstantVar((CInstantVar::enumVAR)0x4e, 0);
		return;
	}
	m_pc->SetInstantVar((CInstantVar::enumVAR)0x4e, 0);
	m_pc->m_lockCounter--;
}

// ---- OnCZ_CANCEL_MERGE_ITEM (written)
void CPCPacketHandler::OnCZ_CANCEL_MERGE_ITEM()
{
	m_pc->m_lockCounter--;
	m_pc->SetInstantVar((CInstantVar::enumVAR)0x4e, 0);
}


// the castle's timer message table (a multimap of time to message at +0x7fc of the map; the cut places
// the function in this unit)
// OFFSET: 0x00523881
// FUNCTION: fn_06178
inline void CAgitMapRes::Schedule(long in_Time, int in_Msg)
{
	// value_type, not make_pair: the base instantiates _Buynode<pair<const long,int>>
	m_timerQ.insert(std::multimap<long, int>::value_type(in_Time, in_Msg));
}

// OFFSET: 0x00513A84
// FUNCTION: fn_05930
void CPCPacketHandler::OnCZ_GPK_AUTH(const char* in_pPacket)
{
	m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x62de, 4, timeGetTime());
}

// OFFSET: 0x00513AAB
// FUNCTION: fn_05931
void CPCPacketHandler::OnCZ_GPK_DYNCODE_RELOAD(const short& in_packet)
{
	m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x62b0, 4, timeGetTime());
}

// OFFSET: 0x00513DAA
// FUNCTION: fn_05936
void CPCPacketHandler::OnCZ_INVENTORY_TAB(const PACKET_CZ_INVENTORY_TAB& in_packet)
{
	if (m_pc->IsValid() == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0xca4, 4, timeGetTime());
		return;
	}
	Request request;
	request.SetID(0x14);
	request.par1 = in_packet.index;
	request.par2 = in_packet.tab;
	m_pc->OnDispatchClientRequest(&request);
}

// OFFSET: 0x00515CB6
// FUNCTION: fn_05976
void CPCPacketHandler::OnCZ_REQ_CLOSE_BANKING(const PACKET_CZ_REQ_BANKING_AID& in_packet)
{
	if (m_pc->GetAccountID() != in_packet.AID)
		return;
	struct { short PacketType; short result; } packet = { HEADER_ZC_ACK_CLOSE_BANKING, 0 };
	m_pc->Send(sizeof(packet), (char*)&packet);
}

// FOLDED: fn_05891
void CPCPacketHandler::OnCZ_ITEM_CREATE_EX(const PACKET_CZ_ITEM_CREATE_EX& in_packet)
{
	ItemCreate(in_packet.itemName);
}

// OFFSET: 0x00515CE7
// FUNCTION: fn_05977
void CPCPacketHandler::OnCZ_CLOSE_GUILDSTORE(const short& in_packet)
{
	if (m_pc->GetEffective(EFST_GUILD_STORAGE, 0) != 0)
		m_pc->ResetEffective(EFST_GUILD_STORAGE, m_pc->GetAccountID());
	else
		m_pc->CloseGuildStore(false);
}

// OFFSET: 0x0051763D
// FUNCTION: fn_05998
void CPCPacketHandler::OnCZ_REQ_RANKING(const PACKET_CZ_REQ_RANKING& in_packet)
{
	CMakerRankMgr::GetObj()->SendRanking(m_pc, in_packet.rankingType);
}

// OFFSET: 0x0051A690
// FUNCTION: fn_06058
void CPCPacketHandler::OnCZ_MOVE_ITEM_FROM_BODY_TO_GUILDSTORE(const PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_STORE& in_packet)
{
	if (!m_pc->m_isGuildStoreOpen || m_pc->m_isGuildStoreUsable)
		m_pc->MoveItem(6, in_packet.index, in_packet.count);
}

// OFFSET: 0x0051A6BE
// FUNCTION: fn_06059
void CPCPacketHandler::OnCZ_MOVE_ITEM_FROM_CART_TO_GUILDSTORE(const PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_STORE& in_packet)
{
	if (m_pc->IsItPossible(40) == 0)
		return;
	if (!m_pc->m_isGuildStoreOpen || m_pc->m_isGuildStoreUsable)
		m_pc->MoveItem(8, in_packet.index, in_packet.count);
}

// OFFSET: 0x0051A6FE
// FUNCTION: fn_06060
void CPCPacketHandler::OnCZ_MOVE_ITEM_FROM_GUILDSTORE_TO_BODY(const PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_STORE& in_packet)
{
	if (!m_pc->m_isGuildStoreOpen || m_pc->m_isGuildStoreUsable)
		m_pc->MoveItem(7, in_packet.index, in_packet.count);
}

// OFFSET: 0x0051E357
// FUNCTION: fn_06124
void CPCPacketHandler::OnReqOneClickItemIdentify()
{
	struct { short PacketType; short index; } packet;
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	m_pc->UseMagnifier(packet.index);
}
