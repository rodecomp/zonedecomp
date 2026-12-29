// CMapTypeProperty: a map type's properties (MapTypeProperty.cpp, base build PDB): flags and values by name, skills,
// items, equipment and buffs blocked, trap durations and skill damage by skill. CMapTypePropertyMgr (no source yet)
// fills them from its Lua file and copies them.
#pragma once
#include "AegisBuilds.h"
#include <map>
#include <vector>
#include <string>

// the map properties (the PDB's anonymous enum)
enum
{
	MAPPROPERTY_PK = 0,
	MAPPROPERTY_TELEPORT = 1,
	MAPPROPERTY_NOTREMEMBER = 2,
	MAPPROPERTY_ITEMDROP = 3,
	MAPPROPERTY_EXP = 4,
	MAPPROPERTY_DISCONNECT_NOTREMEMBER = 5,
	MAPPROPERTY_CALLMONSTER = 6,
	MAPPROPERTY_PARTY = 7,
	MAPPROPERTY_GUILD = 8,
	MAPPROPERTY_SIEGE = 9,
	MAPPROPERTY_PKSERVER = 10,
	MAPPROPERTY_PVPSERVER = 11,
	MAPPROPERTY_DENYSKILL = 12,
	MAPPROPERTY_TURBOTRACK = 13,
	MAPPROPERTY_DENY_BUTTERFLY = 14,
	MAPPROPERTY_USE_SIMPLE_EFFECT = 15,
	MAPPROPERTY_DISABLE_LOCKON = 16,
	MAPPROPERTY_COUNT_PK = 17,
	MAPPROPERTY_NO_PARTY_FORMATION = 18,
	MAPPROPERTY_BATTLEFIELD = 19,
	MAPPROPERTY_DISABLE_COSTUMEITEM = 20,
	MAPPROPERTY_PREVENT_PARTY_MAKE = 21,
	MAPPROPERTY_PREVENT_PARTY_JOIN = 22,
	MAPPROPERTY_PREVENT_PARTY_LEAVE = 23,
	MAPPROPERTY_PREVENT_PARTY_EXPEL = 24,
	MAPPROPERTY_SHOW_HP_BAR = 25,
	MAPPROPERTY_PREVENT_PARTY_MASTER_CHANGE = 26,
	MAPPROPERTY_LAST = 27,
	MAPPROPERTY_HIDING_DAMAGE = 28,
	MAPPROPERTY_DISABLE_KNOCKBACK = 29,
	MAPPROPERTY_LONG_INSUPERABLE_TIME = 30,
	MAPPROPERTY_NAMED_BOOTY = 31,
	MAPPROPERTY_SIEGETIME_VERSION = 32,
	MAPPROPERTY_GOTOTOWN = 33,
	MAPPROPERTY_NORMAL_DAMAGE = 34,
	MAPPROPERTY_RANGE_DAMAGE = 35,
	MAPPROPERTY_BLOCK_EQUIPITEM = 36,
	MAPPROPERTY_BLOCK_BUFF = 37,
	MAPPROPERTY_NO_CHATTING = 38,
	MAPPROPERTY_EXCHANGEITEM = 39,
	MAPPROPERTY_USECART = 40,
	MAPPROPERTY_SUNMOONSTAR_MIRACLE = 41,
	// ASB6 (IsItPossible 0x6132d6 and AddProperty 0x612be2); the names come from the script's words
	MAPPROPERTY_INEFFECTIVE_EQUIPITEM = 42,
	MAPPROPERTY_PREVENT_GUILD_MAKE = 43,
	MAPPROPERTY_PREVENT_GUILD_DISORGANIZE = 44,
	MAPPROPERTY_PREVENT_GUILD_JOIN = 45,
	MAPPROPERTY_PREVENT_GUILD_LEAVE = 46,
	MAPPROPERTY_PREVENT_GUILD_EXPEL = 47,
	MAPPROPERTY_PREVENT_GUILD_POSITION_CHANGE = 48,
	MAPPROPERTY_SHOW_HP_BAR_PLAYER = 49,
	MAPPROPERTY_TAMINGMONSTER = 50,
};

// the flags of PACKET_ZC_MAPPROPERTY_R2 (0x99b); names ours
struct MAPPROPERTY_FLAGS
{
	union
	{
		struct
		{
			unsigned int party : 1;
			unsigned int guild : 1;
			unsigned int siege : 1;
			unsigned int useSimpleEffect : 1;
			unsigned int disableLockOn : 1;
			unsigned int countPK : 1;
			unsigned int noPartyFormation : 1;
			unsigned int battleField : 1;
			unsigned int disableCostumeItem : 1;
			unsigned int useCart : 1;
			unsigned int sunMoonStarMiracle : 1;
			unsigned int unused : 21;
		};
		unsigned int value;
	};

	MAPPROPERTY_FLAGS() : value(0) {}
};

class CMapTypeProperty
{
public:
	struct tagSelectedObject
	{
		bool bPlayer;
		bool bMonster;
		bool bHomun;
		bool bMercenary;
	};
private:
	bool AddBlockSkill(const int in_SKID, const tagSelectedObject& in_SelectedObject);
	bool AddBlockItem(const int in_ITID);
	bool AddProperty(const std::string in_PropertyName, const bool in_bEnable);
	bool AddPropertyValue(const std::string in_PropertyName, const int in_Value);
	bool AddTrapDurationPercent(const int in_SKID, const int in_Percent);
	bool AddSkillDamagePercent(const int in_SKID, const int in_Percent);
	bool AddBlockEquipItem(const int in_ITID);
	bool AddBlockBuff(const int in_BuffID);
	void AddIneffectiveEquipItem(const ITEMID in_ITID);
public:
	bool isOK() const { return m_bOK; }
	bool isBlockSkill(const int in_SKID, const int in_ObjectType);
	bool isBlockItem(const int in_ITID);
private:
	friend class CMapTypePropertyMgr;
public:
	bool isBlockEquipItem(const int in_ITID);
	bool isBlockBuff(const int in_BuffID);
	bool isIneffectiveEquipItem(const ITEMID in_ITID);
	int IsItPossible(int property);
	int GetTrapDurationPercent(const int in_SKID);
	int GetSkillDamagePercent(const int in_SKID);
	MAPPROPERTY_FLAGS GetFlags();
	CMapTypeProperty(const int in_mapType);
	virtual ~CMapTypeProperty();
private:

	bool m_bOK;
	std::map<int, tagSelectedObject> m_BlockSkillContainer;
	std::vector<int> m_BlockItemContainer;
	std::map<int, int> m_TrapDurationContainer;
	std::map<int, int> m_SkillDamageContainer;
	std::vector<int> m_BlockEquipItemContainer;
	std::vector<int> m_BlockBuffContainer;
	std::vector<ITEMID> m_IneffectiveEquipItemContainer;  // ASB6 +0x68; name from the script's ADD_INEFFECTIVE_EQUIPITEM
	bool m_MAPPROPERTY_PK;
	bool m_MAPPROPERTY_TELEPORT;
	bool m_MAPPROPERTY_NOTREMEMBER;
	bool m_MAPPROPERTY_ITEMDROP;
	bool m_MAPPROPERTY_EXP;
	bool m_MAPPROPERTY_DISCONNECT_NOTREMEMBER;
	bool m_MAPPROPERTY_CALLMONSTER;
	bool m_MAPPROPERTY_PARTY;
	bool m_MAPPROPERTY_GUILD;
	bool m_MAPPROPERTY_SIEGE;
	bool m_MAPPROPERTY_PKSERVER;
	bool m_MAPPROPERTY_PVPSERVER;
	bool m_MAPPROPERTY_DENYSKILL;
	bool m_MAPPROPERTY_TURBOTRACK;
	bool m_MAPPROPERTY_DENY_BUTTERFLY;
	bool m_MAPPROPERTY_USE_SIMPLE_EFFECT;
	bool m_MAPPROPERTY_DISABLE_LOCKON;
	bool m_MAPPROPERTY_COUNT_PK;
	bool m_MAPPROPERTY_NO_PARTY_FORMATION;
	bool m_MAPPROPERTY_BATTLEFIELD;
	bool m_MAPPROPERTY_HIDING_DAMAGE;
	bool m_MAPPROPERTY_DISABLE_KNOCKBACK;
	bool m_MAPPROPERTY_LONG_INSUPERABLE_TIME;
	bool m_MAPPROPERTY_NO_CHATTING;
	bool m_MAPPROPERTY_EXCHANGEITEM;  // ASB6 +0x90
	bool m_MAPPROPERTY_USECART;
	bool m_MAPPROPERTY_SUNMOONSTAR_MIRACLE;
	bool m_MAPPROPERTY_DISABLE_COSTUMEITEM;
	bool m_MAPPROPERTY_PREVENT_PARTY_MAKE;
	bool m_MAPPROPERTY_PREVENT_PARTY_JOIN;
	bool m_MAPPROPERTY_PREVENT_PARTY_LEAVE;
	bool m_MAPPROPERTY_PREVENT_PARTY_EXPEL;
	bool m_MAPPROPERTY_PREVENT_PARTY_MASTER_CHANGE;
	int m_MAPPROPERTY_NAMED_BOOTY;
	int m_MAPPROPERTY_SIEGETIME_VERSION;
	int m_MAPPROPERTY_GOTOTOWN;
	int m_MAPPROPERTY_NORMAL_DAMAGE;
	int m_MAPPROPERTY_RANGE_DAMAGE;
	int m_MAPPROPERTY_ALL_SKILL_DAMAGE;
	bool m_MAPPROPERTY_SHOW_HP_BAR;  // +0x8c
	bool m_MAPPROPERTY_PREVENT_GUILD_MAKE;  // ASB6 +0xb4
	bool m_MAPPROPERTY_PREVENT_GUILD_DISORGANIZE;
	bool m_MAPPROPERTY_PREVENT_GUILD_JOIN;
	bool m_MAPPROPERTY_PREVENT_GUILD_LEAVE;
	bool m_MAPPROPERTY_PREVENT_GUILD_EXPEL;
	bool m_MAPPROPERTY_PREVENT_GUILD_POSITION_CHANGE;
	bool m_MAPPROPERTY_SHOW_HP_BAR_PLAYER;  // ASB7 +0x93
	bool m_MAPPROPERTY_TAMINGMONSTER;  // on by itself
	const int m_mapType;
};
