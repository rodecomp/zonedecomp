// CSaveAllADBWork: saves a character whole (AsyncDBWork/SaveAllADBWork.cpp, base build PDB): the character's data,
// items, effects, state, mercenary, quest events, skills, elemental, homunculus and remembered warps, each in the
// query of its own. CCharacterMgr fills it, NAsyncDBMgr reads what came of it; the pool (CObjectRecycleMgr) makes it.
#pragma once
#include "AegisBuilds.h"
#include <deque>
#include <vector>
#include <utility>
#include "NAsyncDBWork.h"
#include "Effect3rd.h"
#include "ElementalStuff.h"
#include "HomunDataStuff.h"
#include "PCBattleMercenary.h"
#include "WARP_POSITION.h"
#include "Player/Inventory/CItemDBFmtBuffer.h"
#include "ObjectRecycleMgr.h"

namespace CSaveAllADBWorkStuff
{
	// CElementalData (base build PDB, 0x40 bytes): a player's elemental
	class CElementalData
	{
	public:
		bool m_bExist;
		ElementalStuff::ESummaryData m_SummaryData;  // +0x4
		std::vector<Effect3rd::tagEffect3rdDBFmt> m_EfstList;  // +0x30

		void Init()
		{
			m_bExist = false;
			m_EfstList.clear();
		}
	};

	// CQuestEventData (the quest events' bytes of the character, as the DB stores them)
	class CQuestEventData
	{
	public:
		bool m_bActive;
		int m_QuestEventLength;
		int m_HuntMissionLength;
		int m_TimeMissionLength;
		int m_CompleteQuestLength;
		unsigned char m_QuestEvent[8000];  // +0x14
		unsigned char m_HuntMission[8000];
		unsigned char m_TimeMission[8000];
		unsigned char m_CompleteQuest[4000];

		CQuestEventData()
			: m_bActive(false), m_QuestEventLength(0), m_HuntMissionLength(0), m_TimeMissionLength(0),
			  m_CompleteQuestLength(0)
		{
		}
	};
}

class CSaveAllADBWork : public NAsyncDBWork
{
public:
	enum enumResult
	{
		RESULT_SUCCESS = 0,  // names guessed: the PDB has the values only
		RESULT_ERROR_UNKNOWN = 1,
		RESULT_ERROR_BODYITEM = 2,
		RESULT_ERROR_CHARACTERINFO = 3,
		RESULT_ERROR_MERCENARY_OWNER = 4,
		RESULT_ERROR_MERCENARY_INFO = 5,
		RESULT_ERROR_MERCENARY_EFFECT = 6,
		RESULT_ERROR_MERCENARY_STATE = 7,
		RESULT_ERROR_EFFECT3RD = 8,
		RESULT_ERROR_STATE = 9,
		RESULT_ERROR_STOREITEM = 10,
		RESULT_ERROR_CARTITEM = 11,
		RESULT_ERROR_QUESTEVENT = 12,
		RESULT_ERROR_SKILL = 13,
		RESULT_ERROR_ELEMENTAL = 14,
		RESULT_ERROR_HOMUNDATA = 15,
		RESULT_ERROR_WARPINFO = 18,
		RESULT_ERROR_SWAPEQUIPITEM = 19,
	};

	enum enumAfterAction
	{
		AFTER_ACTION_DISCONNECT = 0,  // names guessed from what NAsyncDBMgr does with them
		AFTER_ACTION_RESTART_QUIT_EXIT = 1,
		AFTER_ACTION_MAPMOVE_OTHERSVR = 2,
		AFTER_ACTION_NONE = 3,
		AFTER_ACTION_ANYTIME = 4,
		AFTER_ACTION_XXX = 5,
	};

	class CMapMoveOtherSvr
	{
	public:
		unsigned long m_NID;
		unsigned long m_TargetSvrID;

		CMapMoveOtherSvr() : m_NID(0), m_TargetSvrID(0) {}
		void Init()
		{
			m_NID = 0;
			m_TargetSvrID = 0;
		}
	};

	class CCharacterData
	{
	public:
		bool m_bActive;
		CHARINFO_TO_CHARACTERDB m_data;  // +0x1
		CHARINFO_EX2 m_InfoEx2;  // work +0xd8
		char m_characterName[24];  // +0x8e

		CCharacterData() : m_bActive(false) {}
		void Init() { m_bActive = false; }
	};

	class CWarpInfoData
	{
	public:
		void Init();
		void SetWarpInfo(const std::deque<WARP_POSITION>& in_WarpInfo);

	private:
		std::vector<WARP_POSITION> m_WarpInfo;
		friend class CSaveAllADBWork;
	};

	// the three items' parts: the same members, a class each (their destructors are one function after ICF)
	class CBodyItemData
	{
	public:
		CItemDBFmtBuffer m_ItemDBFmtBuffer;
		bool m_bActive;  // +0x14

		// OFFSET: 0x006DDAD1
		// FUNCTION: fn_18457
		CBodyItemData() : m_ItemDBFmtBuffer(ITEM_DB_BUFFER_SIZE), m_bActive(false) {}
		void Init()
		{
			m_bActive = false;
			m_ItemDBFmtBuffer.Init();
		}
	};

	class CStoreItemData
	{
	public:
		CItemDBFmtBuffer m_ItemDBFmtBuffer;
		bool m_bActive;  // +0x14

		int m_storeNumber;  // +0x18: which of the account's storages; Init sets 1 (name ours)

		// OFFSET: 0x006DDC5F
		// FUNCTION: fn_18459
		CStoreItemData() : m_ItemDBFmtBuffer(ITEM_DB_BUFFER_SIZE), m_bActive(false), m_storeNumber(1) {}
		void Init()
		{
			m_bActive = false;
			m_storeNumber = 1;
			m_ItemDBFmtBuffer.Init();
		}
	};

	class CCartItemData
	{
	public:
		CItemDBFmtBuffer m_ItemDBFmtBuffer;
		bool m_bActive;  // +0x14

		CCartItemData() : m_ItemDBFmtBuffer(ITEM_DB_BUFFER_SIZE), m_bActive(false) {}
		void Init()
		{
			m_bActive = false;
			m_ItemDBFmtBuffer.Init();
		}
	};

	class CShortCutKeyData  // name ours
	{
	public:
		bool m_bActive;
		int m_Rotate;  // +0x4: the shortcut bar that is on top
		unsigned char m_Data[0x10a];  // +0x8

		CShortCutKeyData() {}  // m_bActive is set by CSaveAllADBWork::Init only

		// OFFSET: 0x006DDE50
		// FUNCTION: fn_18464
		virtual ~CShortCutKeyData() {}
	};

	class CSwapEquipItemData  // +0x76ac, name ours
	{
	public:
		std::vector<tagSwapEquipItem> m_List;
		bool m_bActive;  // +0xc, set by CSaveAllADBWork::Init only
	};

	class CEffect3rd
	{
	public:
		std::vector<Effect3rd::tagEffect3rdDBFmt> m_List;

		CEffect3rd() { m_List.clear(); }
	};

	class CStateData
	{
	public:
		bool m_bActive;
		unsigned char m_Data[512];
		int m_Length;  // +0x204

		CStateData() : m_bActive(false), m_Length(0) {}
		void Init()
		{
			m_bActive = false;
			m_Length = 0;
		}
	};

	class CMercenaryData
	{
	public:
		class COwner
		{
		public:
			CPCBattleMercenary::tagDBData m_data;
			bool m_bActive;  // +0x1c

			COwner() : m_bActive(false) {}
		};

		class CCharacter
		{
		public:
			bool m_bActive;
			CMercenaryDBV2::DBINFO m_Info;  // +0x4
			unsigned char m_EffectData[512];  // +0x2c
			int m_EffectLength;
			unsigned char m_StateData[512];  // +0x230
			int m_StateLength;

			CCharacter() : m_bActive(false) {}
		};

		COwner m_Owner;
		CCharacter m_Character;  // +0x20
	};

	class CSkill3rdData
	{
	public:
		struct tagSkill
		{
			int ID;
			int Level;
			int Data;

			tagSkill() : ID(0), Level(0), Data(0) {}
			tagSkill(int in_ID, int in_Level, int in_Data) : ID(in_ID), Level(in_Level), Data(in_Data) {}
		};

		std::vector<tagSkill> m_List;
		std::map<int, SKILL_COOLTIME> m_CoolTime;  // +0xc (work +0x7688); a skill whose time is over is there with 0

		CSkill3rdData() { Init(); }
		void Init() { m_List.clear(); m_CoolTime.clear(); }
	};
private:
	virtual bool ExecQuery(NODBCCtrl& in_ODBCCtrl);
	unsigned long m_AID;
	unsigned long m_GID;
	enumResult m_Result;
	enumAfterAction m_AfterAction;
public:
	CCharacterData m_CharacterData;  // +0x24
	CMapMoveOtherSvr m_MapMoveOtherSvr;  // +0xcc
	CShortCutKeyData m_ShortCutKeyData;  // +0xd8
	CWarpInfoData m_WaprpInfoData;  // +0xd4
	CBodyItemData m_BodyItemData;  // +0xe4
	CStoreItemData m_StoreItemData;  // +0xfc
	CEffect3rd m_Effect3rd;  // +0x114
	CCartItemData m_CartItemData;  // +0x124
	CStateData m_StateData;  // +0x13c
	CMercenaryData m_MercenaryData;  // +0x344
	CSaveAllADBWorkStuff::CElementalData m_ElementalData;  // +0x798
	CSaveAllADBWorkStuff::CQuestEventData m_QuestEventData;  // +0x7d8
	CSkill3rdData m_Skill;  // +0x754c
	HomunDataStuff::CHomunData m_HomunData;  // +0x755c
	CSwapEquipItemData m_SwapEquipItemData;  // +0x76ac
private:
	enumRETURN SaveMercenaryData_Owner(NODBCCtrl& in_ODBCCtrl);
	enumRETURN SaveMercenaryData_Info(NODBCCtrl& in_ODBCCtrl);
	enumRETURN SaveMercenaryData_Effect(NODBCCtrl& in_ODBCCtrl);
	enumRETURN SaveMercenaryData_State(NODBCCtrl& in_ODBCCtrl);
	enumRETURN SaveStateData(NODBCCtrl& in_ODBCCtrl);
	enumRETURN SaveSkill(NODBCCtrl& in_ODBCCtrl);
	enumRETURN SaveSkillCoolTime(NODBCCtrl& in_ODBCCtrl);  // 0x6deac3, name ours
public:
	const unsigned long GetGID() const { return m_GID; }
	const unsigned long GetAID() const { return m_AID; }
	const enumAfterAction GetAfterAction() const { return m_AfterAction; }
	void Init(const enumAfterAction in_AfterAction, const unsigned long in_AID, const unsigned long in_GID);
private:
	CSaveAllADBWork();
	virtual ~CSaveAllADBWork();
	friend class CObjectRecycleMgr<CSaveAllADBWork>;
};
