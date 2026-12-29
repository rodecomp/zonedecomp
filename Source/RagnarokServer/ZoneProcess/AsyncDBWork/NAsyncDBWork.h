// NAsyncDBWork: the base of the asynchronous DB works, which an NAsyncDBThread runs on its connection
// (AsyncDBWork/NAsyncDBWork.cpp, base build PDB). The protected Save... functions are the queries several works
// share. CHARINFO_TO_CHARACTERDB's header isn't identified (pcstuff.h is a candidate): it is here.
#pragma once
#include "../AegisBuilds.h"
#include "ItemDBFormat.h"
#include "NODBCHandler.h"
#include "../CharInfoEx2.h"
#include "Effect3rd.h"
#include "HomunDataStuff.h"

struct CHARINFO_TO_CHARACTERDB  // ASB7: 0xa8 bytes (GetDBInfo 0x487d5d.., SaveCharacterInfo's parameters)
{
	__int64 exp;
	int GuildID;
	int money;
	__int64 jobexp;  // +0x10
	int joblevel;
	int bodystate;
	int healthstate;
	int effectstate;
	int virtue;
	int honor;
	int hp;
	short maxhp;
	short sp;
	short maxsp;
	short xPos;
	short yPos;
	short speed;
	short jobpoint;
	short sxPos;
	short syPos;
	short job;
	short clevel;
	short sppoint;
	short head;
	short body;  // +0x4e, name ours: the body style
	short weapon;
	short accessory;
	short accessory2;
	short accessory3;
	short headpalette;
	short bodypalette;
	short cookMastery;
	char mapname[16];
	char restartMapName[16];
	unsigned char Str;
	unsigned char Agi;
	unsigned char Vit;
	unsigned char Int;
	unsigned char Dex;
	unsigned char Luk;
	unsigned char haircolor;
	struct tagParty
	{
		unsigned char Config;
	} Party;
	bool bOpenEquipmentWin;
	short font;
	char ZenyCheckSum[4];
	short robe;
	int chrSlotChange;
	int charNameChangeCnt;
	bool bCallConfig;  // +0x98
	int memorialZSID;  // +0x9c: this zone's number while the character is in an instant map, else 0
	bool bPetAutoFeeding;  // +0xa0
	bool bHomunAutoFeeding;  // +0xa1

	CHARINFO_TO_CHARACTERDB()  // ours
		: body(0), bCallConfig(false), memorialZSID(0), bPetAutoFeeding(false), bHomunAutoFeeding(false)
	{
	}
};
struct SKILL_COOLTIME  // name ours: what usp_Skill_CoolTime_get and _update hold for a skill besides its number
{
	unsigned int RemainMS;
	int TotalMS;

	SKILL_COOLTIME() : RemainMS(0), TotalMS(0) {}
	SKILL_COOLTIME(unsigned int in_RemainMS, int in_TotalMS) : RemainMS(in_RemainMS), TotalMS(in_TotalMS) {}
};

class NAsyncDBWork
{
public:
	enum enumType
	{
		TYPE_NONE = 0,
		TYPE_UNZIP = 1,
		TYPE_ZIP = 2,
		TYPE_LOGON_PERMIT = 3,
		TYPE_SAVE_ALL = 4,
		TYPE_SAVE_BODYITEM = 5,
		TYPE_SAVE_CHARACTERINFO = 6,
		TYPE_SAVE_SKILL = 7,
		TYPE_LOAD_STORE = 8,
		TYPE_SAVE_STORE = 9,
		TYPE_LOAD_CART = 10,
		TYPE_SAVE_CART = 11,
		TYPE_MERCENARY_CREATE = 12,
		TYPE_MERCENARY_DELETE = 13,
		TYPE_SAVE_EFFECTIVEINFO = 14,
		TYPE_SAVE_QUESTEVENT = 15,
		TYPE_SAVE_BATTLEFIELD = 16,
		TYPE_SKILL3RD_UPDATE = 17,
		TYPE_SKILL3RD_DELETE = 18,
		TYPE_SKILL3RD_RESET = 19,
		TYPE_JOB_CHANGE = 20,
		TYPE_JOB_TRANSCENDENT = 21,
		TYPE_EFFECT3RD_DELETE = 22,
		TYPE_EFFECT3RD_UPDATEALL = 23,
		TYPE_LOAD_CHARNAME = 24,
		TYPE_PARTY_BOOKING_INSERT = 25,
		TYPE_PARTY_BOOKING_DELETE = 26,
		TYPE_PARTY_BOOKING_UPDATE = 27,
		TYPE_ELEMENTAL_CREATE = 28,
		TYPE_ELEMENTAL_DELETE = 29,
		TYPE_INSERT_QUEST = 30,
		TYPE_ERASE_QUEST = 31,
		TYPE_UPDATE_QUEST = 32,
		TYPE_HOMUNSKILL_UPDATE = 33,
		TYPE_HOMUNDATA_SAVE = 34,
		TYPE_INSERT_IRINVENTORY = 35,
		TYPE_DELETE_IRINVENTORY = 36,
		TYPE_IRMAIL_SEND = 37,
		TYPE_INSERT_COUPLE = 38,
		TYPE_DELETE_COUPLE = 39,
		TYPE_INSERT_FAMILY = 40,
		TYPE_DELETE_FAMILY = 41,
		TYPE_PARTY_RECRUIT_INSERT = 42,
		TYPE_PARTY_RECRUIT_DELETE = 43,
		TYPE_PARTY_RECRUIT_UPDATE = 44,
		TYPE_PARTY_RECRUIT_ADDBLOCKLIST = 45,
		TYPE_PARTY_RECRUIT_DELETEBLOCKLIST = 46,
		TYPE_LOAD_WARPINFO = 47,
		TYPE_GET_BEFOR_WORLD_INFO = 48,
		TYPE_GET_GUILD_EMBLEM = 49,
		// ASB6's constructors give the numbers, Gravity's PDB of 2014-09-17 the names
		TYPE_INSERT_BARGAIN_SALE = 54,
		TYPE_UPDATE_BARGAIN_SALE = 55,
		TYPE_DELETE_BARGAIN_SALE = 56,
		TYPE_INIT_BARGAIN_SALE = 57,
		TYPE_SELECT_BARGAIN_SALE = 58,
		TYPE_LOAD_GUILD_STORE = 59,
		TYPE_UPDATE_ITEM_GUILD_STORE = 62,
		TYPE_INSERTGUILDSTORAGELOG = 65,
		TYPE_SELECTGUILDSTORAGELOG = 66,
		TYPE_BANKING_DEPOSIT = 50,  // the answers' switch (0x6cf78d) gives the numbers, the names are ours
		TYPE_BANKING_WITHDRAW = 51,
		TYPE_BANKING_CHECK = 53,
		TYPE_INSERT_QUEST_EX = 67,  // the EX constructors give the numbers, the names are ours
		TYPE_ERASE_QUEST_EX = 68,
		TYPE_UPDATE_QUEST_EX = 69,
		TYPE_SAVE_CHARACTERINFO_EX = 73,  // 0x6ce747
	};

	enum enumRETURN
	{
		RETURN_SUCCESS = 0,
		RETURN_ERROR_ODBC = 1,
		RETURN_ERROR = 2,
		RETURN_NO_DATA = 3,
	};

private:
	const enumType m_Type;
	unsigned int m_ID;
	unsigned long m_StartTM;
	int m_Identity;

private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl) = 0;
	friend class NAsyncDBThread;  // runs ExecQuery (the PDB has no friend records: assumed)

protected:
	enumRETURN SaveBodyItem(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID, const unsigned char* in_pData,
		const int in_Length);
	enumRETURN SaveCharacterInfo(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID, const char* in_pCharName,
		CHARINFO_TO_CHARACTERDB& in_CharInfo);
	enumRETURN SaveStoreItem(NODBCCtrl& in_ODBCCtrl, const unsigned long in_AID, const unsigned char* in_pData,
		const int in_Length, const int in_StoreNumber);
	enumRETURN SaveCartItem(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID, const unsigned char* in_pData,
		const int in_Length);
	enumRETURN SaveQuestEvent(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID,
		const unsigned char* in_pQuestEvent, const int in_QuestEventLength,
		const unsigned char* in_pHuntMission, const int in_HuntMissionLength,
		const unsigned char* in_pTimeMission, const int in_TimeMissionLength,
		const unsigned char* in_pCompleteQuest, const int in_CompleteQuestLength);
	enumRETURN Skill3rd_Update(NODBCCtrl& in_ODBCCtrl, const int in_GID, const int in_SKID, const int in_Level,
		const int in_Attr, const int in_Data);
public:  // ours: CPCItemInventoryMgr has it too
	struct tagSwapEquipItem  // 0x10 bytes, name ours
	{
		__int64 UniqueNumber;
		int Position;  // +0x8

		tagSwapEquipItem() : UniqueNumber(0), Position(0) {}
	};

protected:

	enumRETURN SaveCharacterInfoEx2(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID,
		const CHARINFO_EX2& in_Info);  // 0x6d3642, name ours
	enumRETURN SaveSwapEquipItem(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID,
		std::vector<tagSwapEquipItem> in_List);  // 0x6d40e6, name ours
	enumRETURN Skill3rd_UpdateCoolTime(NODBCCtrl& in_ODBCCtrl, const int in_GID, const int in_SKID,
		const int in_RemainMS, const int in_TotalMS);  // 0x6d43b6, name ours
	enumRETURN SaveEffect3rd(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID,
		std::vector<Effect3rd::tagEffect3rdDBFmt> in_List);
	enumRETURN UpdateHomunEffect(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID,
		const std::vector<Effect3rd::tagEffect3rdDBFmt>& in_List);
	enumRETURN DeleteHomunEffectAll(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID);
	enumRETURN SaveHomunSkill(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID,
		const std::map<unsigned short, HO_SKINFO>& in_Skill);
	enumRETURN SaveHomunData(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID,
		const HomunDataStuff::CHomunData& in_HomunData);

public:
	const enumType GetType() const { return m_Type; }
	const unsigned int GetID() const { return m_ID; }
	const unsigned long GetStartTM() const { return m_StartTM; }
	const int GetIdentity() const { return m_Identity; }
	void Init(const unsigned int in_ID);

public:
	NAsyncDBWork(const enumType in_Type);
	virtual ~NAsyncDBWork();
};
