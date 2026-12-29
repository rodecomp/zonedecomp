// The client packets CPCPacketHandler parses (base build PDB layouts, packed). Only those the 2013 build added or changed
// against the older draft; the rest are in PCPacketHandler.cpp.
#pragma once
#include "AegisBuilds.h"

#include "AegisBuilds.h"  // ITEMID
#include "EQUIPSLOTINFO.h"

#pragma pack(push, 1)

// REPAIRITEM_INFO (base build PDB, 13 bytes): an item the client asks to have repaired
struct REPAIRITEM_INFO
{
	short index;
	ITEMID ITID;
	unsigned char refiningLevel;
	EQUIPSLOTINFO slot;
};

struct PACKET_CZ_ACK_CASH_PASSWORD
{
	short PacketType;
	short Type;
	unsigned char Password[16];
	unsigned char NewPassword[16];
};

struct PACKET_CZ_ACK_STORE_PASSWORD
{
	short PacketType;
	short Type;
	unsigned char Password[16];
	unsigned char NewPassword[16];
};

struct PACKET_CZ_CHOPOKGI
{
	short PacketType;
};

struct PACKET_CZ_CONFIG
{
	enum enumConfig { CONFIG_OPEN_EQUIPMENT_WINDOW = 0 };
	short PacketType;
	enumConfig Config;
	int Value;
};

struct PACKET_CZ_EQUIPWIN_MICROSCOPE
{
	short PacketType;
	unsigned long AID;
};

struct PACKET_CZ_GM_FULLSTRIP
{
	short PacketType;
	unsigned long TargetAID;
};

struct PACKET_CZ_GROUPINFO_CHANGE_V2
{
	short PacketType;
	unsigned long expOption;
	unsigned char ItemPickupRule;
	unsigned char ItemDivisionRule;
};

struct PACKET_CZ_MACRO_ITEM_PICKUP
{
	short PacketType;
	unsigned long ITAID;
};

struct PACKET_CZ_MACRO_REQUEST_ACT
{
	short PacketType;
	unsigned char action;
	unsigned long targetGID;
};

struct PACKET_CZ_MACRO_REQUEST_MOVE
{
	short PacketType;
	unsigned char dest[3];
};

struct PACKET_CZ_MACRO_START
{
	short PacketType;
};

struct PACKET_CZ_MACRO_USE_SKILL
{
	short PacketType;
	unsigned short SKID;
	short selectedLevel;
	unsigned long targetID;
};

struct PACKET_CZ_MACRO_USE_SKILL_TOGROUND
{
	short PacketType;
	unsigned short SKID;
	short selectedLevel;
	short xPos;
	short yPos;
};

struct PACKET_CZ_MEMORIALDUNGEON_COMMAND
{
	enum enumCOMMAND { COMMAND_SUBSCRIPTION_CANCEL = 0, COMMAND_MEMORIALDUNGEON_DESTROY = 1, COMMAND_MEMORIALDUNGEON_DESTROY_FORCE = 2 };
	short PacketType;
	enumCOMMAND Command;
};

struct PACKET_CZ_MER_COMMAND
{
	short PacketType;
	char command;
};

struct PACKET_CZ_PARTY_JOIN_REQ
{
	short PacketType;
	char characterName[24];
};

struct CZ_SELL_ITEM
{
	unsigned short index;
	short count;
};

struct PACKET_CZ_PC_SELL_ITEMLIST
{
	short PacketType;
	short PacketLength;
};

struct PACKET_CZ_REMOVE_AID
{
	short PacketType;
	char AccountName[24];
};

struct PACKET_CZ_REQUEST_ACTNPC
{
	short PacketType;
	unsigned long GID;
	unsigned long targetGID;
	unsigned char action;
};

struct PACKET_CZ_REQUEST_CHAT
{
	short PacketType;
	unsigned short PacketLength;
};

struct PACKET_CZ_REQUEST_MOVE
{
	short PacketType;
	unsigned char dest[3];
};

struct PACKET_CZ_REQ_LEAVE_GROUP
{
	short PacketType;
};

struct PACKET_CZ_SELECTCART
{
	short PacketType;
	int Identity;
	unsigned char type;
};

struct PACKET_CZ_SE_CASHSHOP_OPEN
{
	short PacketType;
};

struct PACKET_CZ_SKILL_SELECT_RESPONSE
{
	enum enumWHY { WHY_LOWERVER_COMPATIBILITY = 0, WHY_SC_AUTOSHADOWSPELL = 1 };
	short PacketType;
	enumWHY why;
	unsigned short SKID;
};

struct PACKET_ZC_NOTIFY_ACT3
{
	short PacketType;
	unsigned long GID;
	unsigned long targetGID;
	unsigned long startTime;
	int attackMT;
	int attackedMT;
	int damage;
	unsigned char IsSPDamage;
	short count;
	unsigned char action;
	int leftDamage;
};

struct PACKET_CZ_ACK_EXCHANGE_ITEM
{
	short PacketType;
	unsigned char result;
};

struct PACKET_CZ_ACK_GAME_GUARD
{
	short PacketType;
	unsigned long AuthData[4];
};

struct PACKET_CZ_ACK_SELECT_DEALTYPE
{
	short PacketType;
	unsigned long NAID;
	unsigned char type;
};

struct PACKET_CZ_ADD_EXCHANGE_ITEM
{
	short PacketType;
	short index;
	int count;
};

struct PACKET_CZ_CHANGE_CHATROOM
{
	short PacketType;
	short PacketLength;
	short size;
	unsigned char type;
	char passwd[8];
};

struct PACKET_CZ_CHANGE_EFFECTSTATE
{
	short PacketType;
	int EffectState;
};

struct PACKET_CZ_CHOOSE_MENU
{
	short PacketType;
	unsigned long NAID;
	unsigned char num;
};

struct PACKET_CZ_CLOSE_DIALOG
{
	short PacketType;
	unsigned long NAID;
};

struct PACKET_CZ_CLOSE_STORE
{
	short PacketType;
};

struct PACKET_CZ_COMMAND_PET
{
	short PacketType;
	char cSub;
};

struct PACKET_CZ_EXIT_ROOM
{
	short PacketType;
};

struct PACKET_CZ_INPUT_EDITDLG
{
	short PacketType;
	unsigned long NAID;
	int value;
};

struct PACKET_CZ_ITEM_THROW
{
	short PacketType;
	unsigned short Index;
	short count;
};

struct PACKET_CZ_JOIN_GROUP
{
	short PacketType;
	unsigned long GRID;
	int answer;
};

struct PACKET_CZ_LESSEFFECT
{
	short PacketType;
	int isLess;
};

struct PACKET_CZ_MAKE_GROUP
{
	short PacketType;
	char groupName[24];
	char expOption;
	char itemOption;
};

struct PACKET_CZ_MOVE_ITEM_FROM_BODY_TO_STORE
{
	short PacketType;
	short index;
	int count;
};

struct PACKET_CZ_PC_PURCHASE_ITEMLIST
{
	short PacketType;
	short PacketLength;
};

struct PACKET_CZ_PC_PURCHASE_ITEMLIST_FROMMC
{
	short PacketType;
	short PacketLength;
	unsigned long AID;
};

struct PACKET_CZ_PETEGG_INFO
{
	short PacketType;
	short index;
};

struct PACKET_CZ_PET_ACT
{
	short PacketType;
	int data;
};

struct PACKET_CZ_PKMODE_CHANGE
{
	short PacketType;
	bool isTurnOn;
};

struct PACKET_CZ_REMEMBER_WARPPOINT
{
	short PacketType;
};

struct PACKET_CZ_RENAME_PET
{
	short PacketType;
	char szName[24];
};

struct PACKET_CZ_REQNAME_BYGID
{
	short PacketType;
	unsigned long GID;
};

struct PACKET_CZ_REQUEST_ACT
{
	short PacketType;
	unsigned long targetGID;
	unsigned char action;
};

struct PACKET_CZ_REQ_DISCONNECT
{
	short PacketType;
	short type;
};

struct PACKET_CZ_REQ_EMOTION
{
	short PacketType;
	unsigned char type;
};

struct PACKET_CZ_REQ_ENTER_ROOM
{
	short PacketType;
	unsigned long roomID;
	char passwd[8];
};

struct PACKET_CZ_REQ_EXCHANGE_ITEM
{
	short PacketType;
	unsigned long AID;
};

struct PACKET_CZ_REQ_EXPEL_GROUP_MEMBER
{
	short PacketType;
	unsigned long AID;
	char characterName[24];
};

struct PACKET_CZ_REQ_EXPEL_MEMBER
{
	short PacketType;
	char name[24];
};

struct PACKET_CZ_REQ_ITEMCOMPOSITION
{
	short PacketType;
	short cardIndex;
	short equipIndex;
};

struct PACKET_CZ_REQ_ITEMCOMPOSITION_LIST
{
	short PacketType;
	short cardIndex;
};

struct PACKET_CZ_REQ_ITEMIDENTIFY
{
	short PacketType;
	short index;
};

struct PACKET_CZ_REQ_JOIN_GROUP
{
	short PacketType;
	unsigned long AID;
};

struct PACKET_CZ_SELECTAUTOSPELL
{
	short PacketType;
	int SKID;
};

struct PACKET_CZ_REQ_NEXT_SCRIPT
{
	short PacketType;
	unsigned long NAID;
};

struct PACKET_CZ_REQ_ROLE_CHANGE
{
	short PacketType;
	unsigned long role;
	char name[24];
};

struct PACKET_CZ_REQ_STATUS_GM
{
	short PacketType;
	char CharName[24];
};

struct PACKET_CZ_REQ_TAKEOFF_EQUIP
{
	short PacketType;
	unsigned short index;
};

struct PACKET_CZ_REQ_WEAR_EQUIP
{
	short PacketType;
	unsigned short index;
	unsigned long wearLocation;  // CZ_REQ_WEAR_EQUIP_V5, 8 bytes
};

struct PACKET_CZ_REQ_WHISPER_LIST
{
	short PacketType;
};

struct PACKET_CZ_RESTART
{
	short PacketType;
	unsigned char type;
};

struct PACKET_CZ_SELECT_PETEGG
{
	short PacketType;
	short index;
};

struct PACKET_CZ_SELECT_WARPPOINT
{
	short PacketType;
	unsigned short SKID;
	char mapName[16];
};

struct PACKET_CZ_SETTING_WHISPER_PC
{
	short PacketType;
	char name[24];
	unsigned char type;
};

struct PACKET_CZ_SETTING_WHISPER_STATE
{
	short PacketType;
	unsigned char type;
};

struct PACKET_CZ_TRYCAPTURE_MONSTER
{
	short PacketType;
	unsigned long targetAID;
};

struct PACKET_CZ_USE_ITEM
{
	short PacketType;
	unsigned short index;
	unsigned long AID;
};

struct PACKET_ZC_ACK_DISCONNECT_CHARACTER
{
	short PacketType;
	unsigned char result;
};

struct PACKET_ZC_ACK_REMEMBER_WARPPOINT
{
	short PacketType;
	unsigned char errorCode;
};

struct PACKET_ZC_ACK_REQ_ALLY_GUILD
{
	short PacketType;
	unsigned char answer;
};

struct PACKET_ZC_ACK_REQ_HOSTILE_GUILD
{
	short PacketType;
	unsigned char result;
};

struct PACKET_ZC_EMOTION
{
	short PacketType;
	unsigned long GID;
	unsigned char type;
};

struct PACKET_ZC_NOTIFY_VANISH
{
	short PacketType;
	unsigned long GID;
	unsigned char type;
};

struct PACKET_ZC_WHISPER_LIST
{
	short PacketType;
	short PacketLength;
};

// (from the 2005 reference)
struct PACKET_CZ_REQ_ITEMLIST_FROM_MCSTORE
{
	short PacketType;
	unsigned long AID;
};

// (from the 2005 reference)
struct PACKET_ZC_ACK_SETTING_WHISPER
{
	short PacketType;
	unsigned char type;
	unsigned char result;
};

// (from the 2005 reference)
struct PACKET_ZC_CLOSE_MCSTORE
{
	short PacketType;
	unsigned long AID;
};

// (from the 2005 reference)
struct PACKET_ZH_RESTART
{
	short PacketType;
	unsigned long AID;
};

// (from the 2005 reference)
struct PACKET_ZI_EXPEL_GROUP_MEMBER
{
	short PacketType;
	unsigned long AID;
	unsigned long groupID;
	char characterName[24];
};

// (from the 2005 reference)
struct PACKET_ZI_GROUP
{
	short PacketType;
	unsigned long par[3];
};

// (from the 2005 reference)
struct PACKET_ZI_MAKE_GROUP
{
	short PacketType;
	unsigned long AID;
	unsigned long GID;
	char groupName[24];
	char expOption;
	char itemOption;
};

// base: 15 bytes, the NPC account ID as a dword ahead of the player's, like PACKET_ZN_PROGRESS_ANSWER
struct PACKET_ZN_NPC_INPUT
{
	short PacketType;
	unsigned long npcID;
	unsigned long AID;
	unsigned char kind;
	unsigned long value;
};

struct PACKET_ZC_CONFIG
{
	short PacketType;
	int Config;
	int Value;
};

// The struct names are the header names'; the members' are ours
struct PACKET_CZ_REQ_JOIN_GUILD2
{
	short PacketType;
	char receiverName[24];
};

struct PACKET_ZI_REQ_JOIN_GUILD2
{
	short PacketType;
	unsigned long AID;
	unsigned long GID;
	char receiverName[24];
};

#pragma pack(pop)

#include "tagShortCutKey.h"

#include "CASH_BUY_ITEM.h"
#if _MSC_VER < 1600
#include <math.h>  // before PCPacketHandler.cpp defines abs: VC2010 gets it with the STL headers
#endif
