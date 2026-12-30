// CLogonPermitADBWork: loads a character when its account logs on (AsyncDBWork/LogonPermitADBWork.cpp, base build PDB).
// One ExecQuery runs every load of a log-on in a fixed order and, on the first failure, names the step in m_Result.
// Made and recycled by CObjectRecycleMgr<CLogonPermitADBWork> (no source), its friend (the PDB has no friend records:
// assumed). The nested data classes are named after their members in the PDB; the ones the PDB lists only as member
// types (CHomunLogonData, CQuestEventData, CElementalData, CoupleInfo, FamilyInfo) are laid out from the cut.
#pragma once
#include <list>
#include <vector>
#include "NAsyncDBWork.h"
#include "Effect3rd.h"
#include "HomunDataStuff.h"
#include "ElementalStuff.h"
#include "HOMUN_DBINFO.h"
#include "PCBattleMercenary.h"
#include "Achievement/CPCAchievementMgr.h"  // ASB7

template <class T> class CObjectRecycleMgr;

struct CHARINFO_FROM_CHARACTERDB  // ASB7: 0xc8 bytes (usp_chr_get5, 0x6d9d54)
{
	int GID;
	__int64 exp;  // +0x8
	int AID;
	int GuildID;
	int money;
	__int64 jobexp;  // +0x20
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
	short head;
	short body;  // +0x58, name ours: the body style
	short weapon;
	short accessory;
	short accessory2;
	short accessory3;
	short headpalette;
	short bodypalette;
	short cookMastery;
	char name[24];
	char mapname[16];
	char restartMapName[16];
	short job;
	short clevel;
	short sppoint;
	char Str;
	char Agi;
	char Vit;
	char Int;
	char Dex;
	char Luk;
	char CharNum;
	unsigned char haircolor;
	struct tagParty
	{
		unsigned char Config;
	} Party;
	bool bOpenEquipmentWin;
	short font;
	char ZenyCheckSum[4];
	short robe;
	int chrSlotChangeCnt;
	int charNameChangeCnt;
	unsigned char sex;  // +0xc0: the character's own; 'c' takes the account's (0x7019a7)
	bool bCallConfig;
	bool bPetAutoFeeding;
	bool bHomunAutoFeeding;
};

namespace CLogonPermitADBWorkStuff
{
class CElementalData
{
public:
	int m_Kind;
	int m_Scale;
	ElementalStuff::ESummaryData m_SummaryData;
	std::vector<Effect3rd::tagEffect3rdDBFmt> m_EfstList;

	// OFFSET: 0x006D857B
	// FUNCTION: fn_18360
	~CElementalData() {}
};
}

class CLogonPermitADBWork : public NAsyncDBWork
{
public:
	typedef CLogonPermitADBWorkStuff::CElementalData CElementalData;
	// --- pcskill41 additions ---
	class CSkill3rdData
	{
	public:
		struct tagSkill
		{
			int ID;
			int Level;
			int Data;

			tagSkill() : ID(0), Level(0), Data(0) {}
			tagSkill(const int in_ID, const int in_Level, const int in_Data)
				: ID(in_ID), Level(in_Level), Data(in_Data)
			{
			}
		};

		std::vector<tagSkill> m_List;
		std::map<int, SKILL_COOLTIME> m_CoolTime;  // +0xc, by skill number; name ours

		// OFFSET: 0x006D82FF
		// FUNCTION: fn_18349
		CSkill3rdData() { Init(); }
		// OFFSET: 0x006D8798
		// FUNCTION: fn_18365
		~CSkill3rdData() {}
		void Init() { m_List.clear(); m_CoolTime.clear(); }
		int GetTotalFirstJobSkillLevel(int in_Job);
		int GetTotalSecondJobSkillLevel(int in_Job);
	};
	// --- end pcskill41 additions ---

	enum enumResult
	{
		RESULT_SUCCESS = 0,
		RESULT_ERROR_UNKNOWN = 1,
		RESULT_ERROR_LOAD_BODYITEM = 2,
		RESULT_ERROR_LOAD_BODYITEM_INSERT = 3,
		RESULT_ERROR_LOAD_CHARACTERINFO = 4,
		RESULT_ERROR_LOAD_MERCENARY_OWNER = 5,
		RESULT_ERROR_LOAD_MERCENARY_INFO = 6,
		RESULT_ERROR_LOAD_MERCENARY_EFFECT = 7,
		RESULT_ERROR_LOAD_MERCENARY_STATE = 8,
		RESULT_ERROR_LOAD_SKILL = 9,
		RESULT_ERROR_LOAD_SKILL_INSERT = 10,
		RESULT_ERROR_LOAD_EFFECITVE = 11,
		RESULT_ERROR_LOAD_EFFECTIVE_INSERT = 12,
		RESULT_ERROR_LOAD_STATE = 13,
		RESULT_ERROR_LOAD_STATE_INSERT = 14,
		RESULT_ERROR_LOAD_HOMUN = 15,
		RESULT_ERROR_LOAD_HOMUN_EFFECT = 16,
		RESULT_ERROR_LOAD_HOMUN_EFFECT_DELETE = 17,
		RESULT_ERROR_LOAD_HOMUN_SKILL = 18,
		RESULT_ERROR_LOAD_QUESTEVENT = 19,
		RESULT_ERROR_LOAD_QUESTEVENT_INSERT = 20,
		RESULT_ERROR_LOAD_BATTLEFIELD = 21,
		RESULT_ERROR_LOAD_ELEMENTAL = 22,
		RESULT_ERROR_LOAD_IRINVENTORY = 23,
		RESULT_ERROR_LOAD_IRQUEST = 24,
		RESULT_ERROR_LOAD_USERCONFIGDATA = 25,  // ASB6: the shortcut keys
		RESULT_ERROR_LOAD_QUESTEVENT_EX = 27,
		RESULT_ERROR_DELETE_EXPIRED_RODEX = 28,
		RESULT_ERROR_LOAD_FRIENDS = 29,  // and the achievements
		RESULT_ERROR_LOAD_SWAPEQUIPITEM = 31,
	};

	class CBodyItemData
	{
	public:
		int m_length;
		unsigned char m_Data[ITEM_DB_BUFFER_SIZE];

		CBodyItemData() { Init(); }
		void Init() { m_length = 0; }
	};

	class CCharacterInfoData
	{
	public:
		CHARINFO_FROM_CHARACTERDB m_data;
	};

	class CMercenaryData
	{
	public:
		CPCBattleMercenary::tagDBData m_Owner;
		CMercenaryDBV2::DBINFO m_Info;
		unsigned char m_EffectData[512];
		int m_EffectLength;
		unsigned char m_StateData[512];
		int m_StateLength;
	};

	class CEffect3rd
	{
	public:
		std::vector<Effect3rd::tagEffect3rdDBFmt> m_List;
		bool m_bConvertLowerVer;

		CEffect3rd() { Init(); }
		void Init() { m_bConvertLowerVer = false; m_List.clear(); }
	};

	class CStateData
	{
	public:
		unsigned char m_Data[512];
		int m_Length;

		CStateData() { Init(); }
		void Init() { m_Length = 0; }
	};

	class CHomunLogonData : public HomunDataStuff::CHomunData
	{
	public:
		HOMUN_DBINFO m_Data;
		bool m_bLowerVersion;

		virtual void Init();
		// OFFSET: 0x006D8118
		// FUNCTION: fn_18345
		CHomunLogonData() {}
		// OFFSET: 0x006D85BA
		// FUNCTION: fn_18361
		virtual ~CHomunLogonData() {}
	};

	class CQuestEventData
	{
	public:
		struct tQuest
		{
			unsigned long m_qid;
			bool m_active;
			bool m_complete;
			unsigned long m_hunt_1_mob;
			short m_hunt_1_count;
			unsigned long m_hunt_2_mob;
			short m_hunt_2_count;
			unsigned long m_hunt_3_mob;
			short m_hunt_3_count;
			long m_playTime;

			// OFFSET: 0x006D83C3
			// FUNCTION: fn_18352
			tQuest()
				: m_qid(0), m_active(false), m_complete(false), m_hunt_1_mob(0), m_hunt_1_count(0), m_hunt_2_mob(0),
				  m_hunt_2_count(0), m_hunt_3_mob(0), m_hunt_3_count(0), m_playTime(0)
			{
			}
		};

		std::list<tQuest> m_List;

		// OFFSET: 0x006D8299
		// FUNCTION: fn_18347
		CQuestEventData() { Init(); }
		// OFFSET: 0x006D8702
		// FUNCTION: fn_18363
		~CQuestEventData() { m_List.clear(); }
		void Init() { m_List.clear(); }
	};
	class CCharacterInfoEx2  // usp_get_charinfoex2, names ours
	{
	public:
		int m_Column1;  // the first column; nothing that reads it is found
		int m_Value;  // goes to CPC+0xcc8, meaning not found
		int m_BodyItemExtendSize;  // the places added to the inventory, 0 to 100 (0x503905)
	};

	class CQuestExData  // usp_selectQuest_ex, names ours after CQuestEventData's
	{
	public:
		struct tQuest
		{
			unsigned long m_qid;
			bool m_active;
			bool m_complete;
			__int64 m_hunt_1_target;  // +0x8: the low byte of the upper half says what the lower half is
			short m_hunt_1_count;
			__int64 m_hunt_2_target;  // +0x18
			short m_hunt_2_count;
			__int64 m_hunt_3_target;  // +0x28
			short m_hunt_3_count;
			long m_playTime;  // +0x34

			// OFFSET: 0x006D83E8
			// FUNCTION: fn_18353
			tQuest()  // 0x6d83e8
				: m_qid(0), m_active(false), m_complete(false), m_hunt_1_target(0), m_hunt_1_count(0), m_hunt_2_target(0),
				m_hunt_2_count(0), m_hunt_3_target(0), m_hunt_3_count(0), m_playTime(0)
			{
			}
		};

		std::list<tQuest> m_List;

		// OFFSET: 0x006D82CC
		// FUNCTION: fn_18348
		CQuestExData() { Init(); }
		// OFFSET: 0x006D874D
		// FUNCTION: fn_18364
		~CQuestExData() { m_List.clear(); }
		void Init() { m_List.clear(); }
	};

	typedef ACHIEVEMENT_DATA tagAchievement;

	class CBattleFieldData
	{
	public:
		char m_campID;
		short m_x;
		short m_y;

		CBattleFieldData() { Init(); }
		void Init() { m_campID = 0; m_x = 0; m_y = 0; }
	};

	// the original clears both in place, in the constructor and in CLogonPermitADBWork::Init
	struct CoupleInfo
	{
		unsigned long MaleGID;
		unsigned long FemaleGID;
		char MaleName[24];
		char FemaleName[24];
		SYSTEMTIME WeddingTime;

		// OFFSET: 0x006D8342
		// FUNCTION: fn_18350
		CoupleInfo()
		{
			MaleGID = 0;
			FemaleGID = 0;
			SecureZeroMemory(MaleName, sizeof(MaleName));
			SecureZeroMemory(FemaleName, sizeof(FemaleName));
			SecureZeroMemory(&WeddingTime, sizeof(WeddingTime));
		}
		// OFFSET: 0x006D95C9
		// FUNCTION: fn_18384
		void Init()
		{
			MaleGID = 0;
			FemaleGID = 0;
			SecureZeroMemory(MaleName, sizeof(MaleName));
			SecureZeroMemory(FemaleName, sizeof(FemaleName));
			SecureZeroMemory(&WeddingTime, sizeof(WeddingTime));
		}
	};

	struct FamilyInfo
	{
		unsigned long index;
		unsigned long father_GID;
		unsigned long mother_GID;
		unsigned long baby_GID;
		char FatherName[24];
		char motherName[24];
		char babyName[24];
		SYSTEMTIME Time;

		// OFFSET: 0x006D8379
		// FUNCTION: fn_18351
		FamilyInfo()
		{
			index = 0;
			father_GID = 0;
			mother_GID = 0;
			baby_GID = 0;
			SecureZeroMemory(FatherName, sizeof(FatherName));
			SecureZeroMemory(motherName, sizeof(motherName));
			SecureZeroMemory(babyName, sizeof(babyName));
			SecureZeroMemory(&Time, sizeof(Time));
		}
		// OFFSET: 0x006D95FE
		// FUNCTION: fn_18385
		void Init()
		{
			index = 0;
			father_GID = 0;
			mother_GID = 0;
			baby_GID = 0;
			SecureZeroMemory(FatherName, sizeof(FatherName));
			SecureZeroMemory(motherName, sizeof(motherName));
			SecureZeroMemory(babyName, sizeof(babyName));
			SecureZeroMemory(&Time, sizeof(Time));
		}
	};

	struct tagWARPPORTALINFO
	{
		struct
		{
			char map[16];
			short x;
			short y;
		} Warp[3];
	};
public:
	class CCheckAttendance  // Gravity's name (RTTI); the members' are ours
	{
	public:
		int m_Date;  // the last day the attendance check was done, year * 10000 + month * 100 + day
		int m_Count;

		CCheckAttendance() : m_Date(0), m_Count(0) {}
		// OFFSET: 0x006D8574
		// FUNCTION: fn_18359
		virtual ~CCheckAttendance() {}
	};
	class CUserConfigData  // Gravity's name (RTTI); the members' are ours
	{
	public:
		int m_ShortCutKeyRotate;  // the shortcut bar that is on top
		unsigned char m_ShortCutKeyData[0x10a];

		// OFFSET: 0x006D87EE
		// FUNCTION: fn_18366
		virtual ~CUserConfigData() {}
	};
	class CAchievementData  // name ours
	{
	public:
		std::vector<tagAchievement> m_List;
		int m_FriendCount;

		// OFFSET: 0x006D8538
		// FUNCTION: fn_18358
		~CAchievementData() {}
		// INLINED
		void Init() { m_List.clear(); m_FriendCount = 0; }
	};
	class CSwapEquipItemData  // name ours
	{
	public:
		std::vector<tagSwapEquipItem> m_List;

		void Init() { m_List.clear(); }
	};
	CCheckAttendance m_CheckAttendance;  // +0x14
private:
	unsigned long m_AID;
	unsigned long m_GID;
	short m_SelectedCharNum;
	bool m_Asb6Unknown1e;  // +0x1e: cleared in Init, nothing reads it
	bool m_Asb7Unknown2b;  // the same
	char m_IDstr[24];
	unsigned long m_TotalUsingTime;
	enumResult m_Result;  // +0x3c
public:
	CUserConfigData m_UserConfigData;  // +0x4c
private:
	CBodyItemData m_BodyItemInfo;
	CAchievementData m_AchievementData;  // +0x97c8
	CSwapEquipItemData m_SwapEquipItemData;  // +0x97d8
	CCharacterInfoData m_CharacterInfo;
	CCharacterInfoEx2 m_CharacterInfoEx2;  // +0x98b0
	int m_PartyID;  // +0x98bc
	CSkill3rdData m_Skill3rdData;
	CMercenaryData m_MercenaryData;
	CEffect3rd m_Effect3rd;
	CStateData m_StateData;
	CHomunLogonData m_HomunData;
	CQuestEventData m_questData;
	CQuestExData m_questExData;  // +0x9fb0
	CBattleFieldData m_battleFieldData;
	CElementalData m_Elemental;
	CoupleInfo m_CoupleInfo;
	FamilyInfo m_FamilyInfo;
public:
	const unsigned long GetGID() const { return m_GID; }
	const unsigned long GetAID() const { return m_AID; }
	const enumResult GetResult() const { return m_Result; }
private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);
	enumRETURN LoadBodyItemInfo(NODBCCtrl& in_ODBCCtrl);
	enumRETURN InsertBodyItem(NODBCCtrl& in_ODBCCtrl);
	enumRETURN LoadCharacterInfo(NODBCCtrl& in_ODBCCtrl);
	enumRETURN Skill3rd_Load(NODBCCtrl& in_ODBCCtrl);
	enumRETURN Skill3rd_Load_LowerVer(NODBCCtrl& in_ODBCCtrl);
	enumRETURN Skill3rd_Load_WarpInfo(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID, tagWARPPORTALINFO& out_Info);
	enumRETURN Skill3rd_Delete_LowerVer(NODBCCtrl& in_ODBCCtrl);
	enumRETURN Skill3rd_InsertAll(NODBCCtrl& in_ODBCCtrl);
	enumRETURN LoadMercenaryData_Owner(NODBCCtrl& in_ODBCCtrl);
	enumRETURN LoadMercenaryData_Info(NODBCCtrl& in_ODBCCtrl);
	enumRETURN LoadMercenaryData_Effect(NODBCCtrl& in_ODBCCtrl);
	enumRETURN LoadMercenaryData_State(NODBCCtrl& in_ODBCCtrl);
	enumRETURN Effect3rd_Load(NODBCCtrl& in_ODBCCtrl);
	enumRETURN Effect3rd_Load_LowerVer(NODBCCtrl& in_ODBCCtrl);
	enumRETURN Effect3rd_Delete_LowerVer(NODBCCtrl& in_ODBCCtrl);
	enumRETURN LoadStateData(NODBCCtrl& in_ODBCCtrl);
	enumRETURN InsertStateData(NODBCCtrl& in_ODBCCtrl);
	std::pair<bool, bool> ExecQuery_Homun(NODBCCtrl& in_ODBCCtrl);
	enumRETURN LoadHomunData(NODBCCtrl& in_ODBCCtrl);
	enumRETURN LoadHomunData_Effect(NODBCCtrl& in_ODBCCtrl);
	enumRETURN LoadHomunData_Skill(NODBCCtrl& in_ODBCCtrl);
	enumRETURN LoadQuestEventInfo(NODBCCtrl& in_ODBCCtrl);
	enumRETURN LoadBattleFieldInfo(NODBCCtrl& in_ODBCCtrl);
	enumRETURN LoadCoupleInfo(NODBCCtrl& in_ODBCCtrl);
	enumRETURN LoadFamilyInfo(NODBCCtrl& in_ODBCCtrl);
public:
	void Init(const unsigned long in_AID, const unsigned long in_GID, const int in_SelectedCharNum, const char* in_IDstr,
		const unsigned long in_TotalUsingTime, const bool in_Unknown2a, const bool in_Unknown2b);
private:
	enumRETURN LoadCharacterInfoEx2(NODBCCtrl& in_ODBCCtrl);
	enumRETURN LoadPartyID(NODBCCtrl& in_ODBCCtrl);
	static enumRETURN LoadShortCutKey(NODBCCtrl& in_ODBCCtrl, const unsigned long in_GID, int& out_Rotate, unsigned char* const out_pData);  // 0x6dc03d, name ours
	enumRETURN Skill3rd_LoadCoolTime(NODBCCtrl& in_ODBCCtrl);
	enumRETURN LoadQuestEventInfoEx(NODBCCtrl& in_ODBCCtrl);
	enumRETURN DeleteExpiredRodex(NODBCCtrl& in_ODBCCtrl);
	enumRETURN LoadAchievement(NODBCCtrl& in_ODBCCtrl);
	enumRETURN LoadFriendCount(NODBCCtrl& in_ODBCCtrl);
	enumRETURN LoadSwapEquipItem(NODBCCtrl& in_ODBCCtrl);
	bool LoadAttendance();
	CLogonPermitADBWork();
	virtual ~CLogonPermitADBWork();
	friend class CObjectRecycleMgr<CLogonPermitADBWork>;
	friend class NAsyncDBMgr;  // reads the results (the PDB has no friend records: assumed)
	friend class CAmpLogonPermit;
};
