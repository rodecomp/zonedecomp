#include "AegisChanges.h"
#include "MapTypeProperty.h"
#include <algorithm>
#include "ZoneEnums.h"

// OFFSET: 0x0069D3CB
// FUNCTION: fn_16891
CMapTypeProperty::CMapTypeProperty(const int in_mapType)
	: m_MAPPROPERTY_PK(false),
	  m_MAPPROPERTY_TELEPORT(false),
	  m_MAPPROPERTY_NOTREMEMBER(false),
	  m_MAPPROPERTY_ITEMDROP(false),
	  m_MAPPROPERTY_EXP(false),
	  m_MAPPROPERTY_DISCONNECT_NOTREMEMBER(false),
	  m_MAPPROPERTY_CALLMONSTER(false),
	  m_MAPPROPERTY_PARTY(false),
	  m_MAPPROPERTY_GUILD(false),
	  m_MAPPROPERTY_SIEGE(false),
	  m_MAPPROPERTY_PKSERVER(false),
	  m_MAPPROPERTY_PVPSERVER(false),
	  m_MAPPROPERTY_DENYSKILL(false),
	  m_MAPPROPERTY_TURBOTRACK(false),
	  m_MAPPROPERTY_DENY_BUTTERFLY(false),
	  m_MAPPROPERTY_USE_SIMPLE_EFFECT(false),
	  m_MAPPROPERTY_DISABLE_LOCKON(false),
	  m_MAPPROPERTY_COUNT_PK(false),
	  m_MAPPROPERTY_NO_PARTY_FORMATION(false),
	  m_MAPPROPERTY_BATTLEFIELD(false),
	  m_MAPPROPERTY_HIDING_DAMAGE(false),
	  m_MAPPROPERTY_DISABLE_KNOCKBACK(false),
	  m_MAPPROPERTY_LONG_INSUPERABLE_TIME(false),
	  m_MAPPROPERTY_NO_CHATTING(false),
	  m_MAPPROPERTY_EXCHANGEITEM(true),  // on unless the script turns them off
	  m_MAPPROPERTY_USECART(true),
	  m_MAPPROPERTY_SUNMOONSTAR_MIRACLE(true),
	  m_MAPPROPERTY_DISABLE_COSTUMEITEM(false),
	  m_MAPPROPERTY_PREVENT_PARTY_MAKE(false),
	  m_MAPPROPERTY_PREVENT_PARTY_JOIN(false),
	  m_MAPPROPERTY_PREVENT_PARTY_LEAVE(false),
	  m_MAPPROPERTY_PREVENT_PARTY_EXPEL(false),
	  m_MAPPROPERTY_PREVENT_PARTY_MASTER_CHANGE(false),
	  m_MAPPROPERTY_NAMED_BOOTY(0),
	  m_MAPPROPERTY_SIEGETIME_VERSION(0),
	  m_MAPPROPERTY_GOTOTOWN(0),
	  m_MAPPROPERTY_NORMAL_DAMAGE(100),
	  m_MAPPROPERTY_RANGE_DAMAGE(100),
	  m_MAPPROPERTY_ALL_SKILL_DAMAGE(100),
	  m_MAPPROPERTY_SHOW_HP_BAR(false),
	  m_MAPPROPERTY_PREVENT_GUILD_MAKE(false),
	  m_MAPPROPERTY_PREVENT_GUILD_DISORGANIZE(false),
	  m_MAPPROPERTY_PREVENT_GUILD_JOIN(false),
	  m_MAPPROPERTY_PREVENT_GUILD_LEAVE(false),
	  m_MAPPROPERTY_PREVENT_GUILD_EXPEL(false),
	  m_MAPPROPERTY_PREVENT_GUILD_POSITION_CHANGE(false),
	  m_MAPPROPERTY_SHOW_HP_BAR_PLAYER(false),
	  m_MAPPROPERTY_TAMINGMONSTER(true),
	  m_mapType(in_mapType)
{
	m_bOK = true;
}

// OFFSET: 0x0069D4A6
// FUNCTION: fn_16892
CMapTypeProperty::~CMapTypeProperty()
{
}

// OFFSET: 0x0069D5B4
// FUNCTION: fn_16897
bool CMapTypeProperty::AddBlockSkill(const int in_SKID, const tagSelectedObject & in_SelectedObject)
{
	std::pair<std::map<int, tagSelectedObject>::iterator, bool> ret
		= m_BlockSkillContainer.insert(std::make_pair(in_SKID, in_SelectedObject));
	return ret.second;
}

// OFFSET: 0x0069D59F
// FUNCTION: fn_16896
bool CMapTypeProperty::AddBlockItem(const int in_ITID)
{
	m_BlockItemContainer.push_back(in_ITID);
	return true;
}

// OFFSET: 0x0069DFDB
// FUNCTION: fn_16909
bool CMapTypeProperty::isBlockItem(const int in_ITID)
{
	std::vector<int>::iterator iter = std::find(m_BlockItemContainer.begin(), m_BlockItemContainer.end(), in_ITID);
	if (iter == m_BlockItemContainer.end())
		return false;
	return true;
}

// OFFSET: 0x0069DFFF
// FUNCTION: fn_16910
bool CMapTypeProperty::isBlockSkill(const int in_SKID, const int in_ObjectType)
{
	std::map<int, tagSelectedObject>::iterator iter = m_BlockSkillContainer.find(in_SKID);
	if (iter == m_BlockSkillContainer.end())
		return false;

	switch (in_ObjectType)
	{
	case PC_TYPE:
		return iter->second.bPlayer ;
	case NPC_MOB_TYPE:
		return iter->second.bMonster ;
	case NPC_HO_TYPE:
		return iter->second.bHomun ;
	case NPC_MERSOL_TYPE:
		return iter->second.bMercenary ;
	}

	return false;
}

// OFFSET: 0x0069D603
// FUNCTION: fn_16899
bool CMapTypeProperty::AddProperty(const std::string in_PropertyName, const bool in_bEnable)
{
	if (in_PropertyName == "PK")
	{
		m_MAPPROPERTY_PK = in_bEnable;
		return true;
	}
	if (in_PropertyName == "TELEPORT")
	{
		m_MAPPROPERTY_TELEPORT = in_bEnable;
		return true;
	}
	if (in_PropertyName == "NOTREMEMBER")
	{
		m_MAPPROPERTY_NOTREMEMBER = in_bEnable;
		return true;
	}
	if (in_PropertyName == "ITEMDROP")
	{
		m_MAPPROPERTY_ITEMDROP = in_bEnable;
		return true;
	}
	if (in_PropertyName == "EXP")
	{
		m_MAPPROPERTY_EXP = in_bEnable;
		return true;
	}
	if (in_PropertyName == "DISCONNECT_NOTREMEMBER")
	{
		m_MAPPROPERTY_DISCONNECT_NOTREMEMBER = in_bEnable;
		return true;
	}
	if (in_PropertyName == "CALLMONSTER")
	{
		m_MAPPROPERTY_CALLMONSTER = in_bEnable;
		return true;
	}
	if (in_PropertyName == "PARTY")
	{
		m_MAPPROPERTY_PARTY = in_bEnable;
		return true;
	}
	if (in_PropertyName == "GUILD")
	{
		m_MAPPROPERTY_GUILD = in_bEnable;
		return true;
	}
	if (in_PropertyName == "SIEGE")
	{
		m_MAPPROPERTY_SIEGE = in_bEnable;
		return true;
	}
	if (in_PropertyName == "PKSERVER")
	{
		m_MAPPROPERTY_PKSERVER = in_bEnable;
		return true;
	}
	if (in_PropertyName == "PVPSERVER")
	{
		m_MAPPROPERTY_PVPSERVER = in_bEnable;
		return true;
	}
	if (in_PropertyName == "DENYSKILL")
	{
		m_MAPPROPERTY_DENYSKILL = in_bEnable;
		return true;
	}
	if (in_PropertyName == "TURBOTRACK")
	{
		m_MAPPROPERTY_TURBOTRACK = in_bEnable;
		return true;
	}
	if (in_PropertyName == "DENY_BUTTERFLY")
	{
		m_MAPPROPERTY_DENY_BUTTERFLY = in_bEnable;
		return true;
	}
	if (in_PropertyName == "USE_SIMPLE_EFFECT")
	{
		m_MAPPROPERTY_USE_SIMPLE_EFFECT = in_bEnable;
		return true;
	}
	if (in_PropertyName == "DISABLE_LOCKON")
	{
		m_MAPPROPERTY_DISABLE_LOCKON = in_bEnable;
		return true;
	}
	if (in_PropertyName == "COUNT_PK")
	{
		m_MAPPROPERTY_COUNT_PK = in_bEnable;
		return true;
	}
	if (in_PropertyName == "NO_PARTY_FORMATION")
	{
		m_MAPPROPERTY_NO_PARTY_FORMATION = in_bEnable;
		return true;
	}
	if (in_PropertyName == "HIDING_DAMAGE")
	{
		m_MAPPROPERTY_HIDING_DAMAGE = in_bEnable;
		return true;
	}
	if (in_PropertyName == "DISABLE_KNOCKBACK")
	{
		m_MAPPROPERTY_DISABLE_KNOCKBACK = in_bEnable;
		return true;
	}
	if (in_PropertyName == "LONG_INSUPERABLE_TIME")
	{
		m_MAPPROPERTY_LONG_INSUPERABLE_TIME = in_bEnable;
		return true;
	}
	if (in_PropertyName == "BATTLEFIELD")
	{
		m_MAPPROPERTY_BATTLEFIELD = in_bEnable;
		return true;
	}
	if (in_PropertyName == "NO_CHATTING")
	{
		m_MAPPROPERTY_NO_CHATTING = in_bEnable;
		return true;
	}
	if (in_PropertyName == "EXCHANGEITEM")
	{
		m_MAPPROPERTY_EXCHANGEITEM = in_bEnable;
		return true;
	}
	if (in_PropertyName == "USECART")
	{
		m_MAPPROPERTY_USECART = in_bEnable;
		return true;
	}
	if (in_PropertyName == "SUNMOONSTAR_MIRACLE")
	{
		m_MAPPROPERTY_SUNMOONSTAR_MIRACLE = in_bEnable;
		return true;
	}
	if (in_PropertyName == "DISABLE_COSTUMEITEM")
	{
		m_MAPPROPERTY_DISABLE_COSTUMEITEM = in_bEnable;
		return true;
	}
	if (in_PropertyName == "PREVENT_PARTY_MAKE")
	{
		m_MAPPROPERTY_PREVENT_PARTY_MAKE = in_bEnable;
		return true;
	}
	if (in_PropertyName == "PREVENT_PARTY_JOIN")
	{
		m_MAPPROPERTY_PREVENT_PARTY_JOIN = in_bEnable;
		return true;
	}
	if (in_PropertyName == "PREVENT_PARTY_LEAVE")
	{
		m_MAPPROPERTY_PREVENT_PARTY_LEAVE = in_bEnable;
		return true;
	}
	if (in_PropertyName == "PREVENT_PARTY_EXPEL")
	{
		m_MAPPROPERTY_PREVENT_PARTY_EXPEL = in_bEnable;
		return true;
	}
	if (in_PropertyName == "PREVENT_PARTY_MASTER_CHANGE")
	{
		m_MAPPROPERTY_PREVENT_PARTY_MASTER_CHANGE = in_bEnable;
		return true;
	}
	if (in_PropertyName == "SHOW_HP_BAR")
	{
		m_MAPPROPERTY_SHOW_HP_BAR = in_bEnable;
		return true;
	}
	if (in_PropertyName == "PREVENT_GUILD_MAKE")
	{
		m_MAPPROPERTY_PREVENT_GUILD_MAKE = in_bEnable;
		return true;
	}
	if (in_PropertyName == "PREVENT_GUILD_DISORGANIZE")
	{
		m_MAPPROPERTY_PREVENT_GUILD_DISORGANIZE = in_bEnable;
		return true;
	}
	if (in_PropertyName == "PREVENT_GUILD_JOIN")
	{
		m_MAPPROPERTY_PREVENT_GUILD_JOIN = in_bEnable;
		return true;
	}
	if (in_PropertyName == "PREVENT_GUILD_LEAVE")
	{
		m_MAPPROPERTY_PREVENT_GUILD_LEAVE = in_bEnable;
		return true;
	}
	if (in_PropertyName == "PREVENT_GUILD_EXPEL")
	{
		m_MAPPROPERTY_PREVENT_GUILD_EXPEL = in_bEnable;
		return true;
	}
	if (in_PropertyName == "PREVENT_GUILD_POSITION_CHANGE")
	{
		m_MAPPROPERTY_PREVENT_GUILD_POSITION_CHANGE = in_bEnable;
		return true;
	}
	if (in_PropertyName == "SHOW_HP_BAR_PLAYER")
	{
		m_MAPPROPERTY_SHOW_HP_BAR_PLAYER = in_bEnable;
		return true;
	}
	if (in_PropertyName == "TAMINGMONSTER")
	{
		m_MAPPROPERTY_TAMINGMONSTER = in_bEnable;
		return true;
	}

	return false;
}

// ASB6 0x613244
// OFFSET: 0x0069DC0F
// FUNCTION: fn_16903
MAPPROPERTY_FLAGS CMapTypeProperty::GetFlags()
{
	MAPPROPERTY_FLAGS flags;
	flags.party = m_MAPPROPERTY_PARTY;
	flags.guild = m_MAPPROPERTY_GUILD;
	flags.siege = m_MAPPROPERTY_SIEGE;
	flags.useSimpleEffect = m_MAPPROPERTY_USE_SIMPLE_EFFECT;
	flags.disableLockOn = m_MAPPROPERTY_DISABLE_LOCKON;
	flags.countPK = m_MAPPROPERTY_COUNT_PK;
	flags.noPartyFormation = m_MAPPROPERTY_NO_PARTY_FORMATION;
	flags.battleField = m_MAPPROPERTY_BATTLEFIELD;
	flags.disableCostumeItem = m_MAPPROPERTY_DISABLE_COSTUMEITEM;
	flags.useCart = m_MAPPROPERTY_USECART;
	flags.sunMoonStarMiracle = m_MAPPROPERTY_SUNMOONSTAR_MIRACLE;
	return flags;
}

// OFFSET: 0x0069DCF7
// FUNCTION: fn_16906
int CMapTypeProperty::IsItPossible(int property)
{
	switch (property)
	{
	case MAPPROPERTY_SUNMOONSTAR_MIRACLE: return m_MAPPROPERTY_SUNMOONSTAR_MIRACLE;
	case MAPPROPERTY_USECART: return m_MAPPROPERTY_USECART;
	case MAPPROPERTY_EXCHANGEITEM: return m_MAPPROPERTY_EXCHANGEITEM;
	case MAPPROPERTY_PK: return m_MAPPROPERTY_PK;
	case MAPPROPERTY_TELEPORT: return m_MAPPROPERTY_TELEPORT;
	case MAPPROPERTY_NOTREMEMBER: return m_MAPPROPERTY_NOTREMEMBER;
	case MAPPROPERTY_ITEMDROP: return m_MAPPROPERTY_ITEMDROP;
	case MAPPROPERTY_EXP: return m_MAPPROPERTY_EXP;
	case MAPPROPERTY_DISCONNECT_NOTREMEMBER: return m_MAPPROPERTY_DISCONNECT_NOTREMEMBER;
	case MAPPROPERTY_CALLMONSTER: return m_MAPPROPERTY_CALLMONSTER;
	case MAPPROPERTY_PARTY: return m_MAPPROPERTY_PARTY;
	case MAPPROPERTY_GUILD: return m_MAPPROPERTY_GUILD;
	case MAPPROPERTY_SIEGE: return m_MAPPROPERTY_SIEGE;
	case MAPPROPERTY_PKSERVER: return m_MAPPROPERTY_PKSERVER;
	case MAPPROPERTY_PVPSERVER: return m_MAPPROPERTY_PVPSERVER;
	case MAPPROPERTY_DENYSKILL: return m_MAPPROPERTY_DENYSKILL;
	case MAPPROPERTY_TURBOTRACK: return m_MAPPROPERTY_TURBOTRACK;
	case MAPPROPERTY_DENY_BUTTERFLY: return m_MAPPROPERTY_DENY_BUTTERFLY;
	case MAPPROPERTY_USE_SIMPLE_EFFECT: return m_MAPPROPERTY_USE_SIMPLE_EFFECT;
	case MAPPROPERTY_DISABLE_LOCKON: return m_MAPPROPERTY_DISABLE_LOCKON;
	case MAPPROPERTY_COUNT_PK: return m_MAPPROPERTY_COUNT_PK;
	case MAPPROPERTY_NO_PARTY_FORMATION: return m_MAPPROPERTY_NO_PARTY_FORMATION;
	case MAPPROPERTY_HIDING_DAMAGE: return m_MAPPROPERTY_HIDING_DAMAGE;
	case MAPPROPERTY_DISABLE_KNOCKBACK: return m_MAPPROPERTY_DISABLE_KNOCKBACK;
	case MAPPROPERTY_LONG_INSUPERABLE_TIME: return m_MAPPROPERTY_LONG_INSUPERABLE_TIME;
	case MAPPROPERTY_BATTLEFIELD: return m_MAPPROPERTY_BATTLEFIELD;
	case MAPPROPERTY_NO_CHATTING: return m_MAPPROPERTY_NO_CHATTING;
	case MAPPROPERTY_NAMED_BOOTY: return m_MAPPROPERTY_NAMED_BOOTY;
	case MAPPROPERTY_SIEGETIME_VERSION: return m_MAPPROPERTY_SIEGETIME_VERSION;
	case MAPPROPERTY_GOTOTOWN: return m_MAPPROPERTY_GOTOTOWN;
	case MAPPROPERTY_NORMAL_DAMAGE: return m_MAPPROPERTY_NORMAL_DAMAGE;
	case MAPPROPERTY_RANGE_DAMAGE: return m_MAPPROPERTY_RANGE_DAMAGE;
	case MAPPROPERTY_BLOCK_EQUIPITEM: return m_BlockEquipItemContainer.size();
	case MAPPROPERTY_INEFFECTIVE_EQUIPITEM: return m_IneffectiveEquipItemContainer.size();
	case MAPPROPERTY_BLOCK_BUFF: return m_BlockBuffContainer.size();
	case MAPPROPERTY_DISABLE_COSTUMEITEM: return m_MAPPROPERTY_DISABLE_COSTUMEITEM;
	case MAPPROPERTY_PREVENT_PARTY_MAKE: return m_MAPPROPERTY_PREVENT_PARTY_MAKE;
	case MAPPROPERTY_PREVENT_PARTY_JOIN: return m_MAPPROPERTY_PREVENT_PARTY_JOIN;
	case MAPPROPERTY_PREVENT_PARTY_LEAVE: return m_MAPPROPERTY_PREVENT_PARTY_LEAVE;
	case MAPPROPERTY_PREVENT_PARTY_EXPEL: return m_MAPPROPERTY_PREVENT_PARTY_EXPEL;
	case MAPPROPERTY_PREVENT_PARTY_MASTER_CHANGE: return m_MAPPROPERTY_PREVENT_PARTY_MASTER_CHANGE;
	// 41, MAPPROPERTY_SUNMOONSTAR_MIRACLE, still gives 0 in ASB6
	case MAPPROPERTY_SHOW_HP_BAR: return m_MAPPROPERTY_SHOW_HP_BAR;
	case MAPPROPERTY_PREVENT_GUILD_MAKE: return m_MAPPROPERTY_PREVENT_GUILD_MAKE;
	case MAPPROPERTY_PREVENT_GUILD_DISORGANIZE: return m_MAPPROPERTY_PREVENT_GUILD_DISORGANIZE;
	case MAPPROPERTY_PREVENT_GUILD_JOIN: return m_MAPPROPERTY_PREVENT_GUILD_JOIN;
	case MAPPROPERTY_PREVENT_GUILD_LEAVE: return m_MAPPROPERTY_PREVENT_GUILD_LEAVE;
	case MAPPROPERTY_PREVENT_GUILD_EXPEL: return m_MAPPROPERTY_PREVENT_GUILD_EXPEL;
	case MAPPROPERTY_PREVENT_GUILD_POSITION_CHANGE: return m_MAPPROPERTY_PREVENT_GUILD_POSITION_CHANGE;
	case MAPPROPERTY_SHOW_HP_BAR_PLAYER: return m_MAPPROPERTY_SHOW_HP_BAR_PLAYER;
	case MAPPROPERTY_TAMINGMONSTER: return m_MAPPROPERTY_TAMINGMONSTER;
	}

	return 0;
}

// OFFSET: 0x0069DAD0
// FUNCTION: fn_16900
bool CMapTypeProperty::AddPropertyValue(const std::string in_PropertyName, const int in_Value)
{
	if (in_PropertyName == "NAMED_BOOTY")
	{
		m_MAPPROPERTY_NAMED_BOOTY = in_Value;
		return true;
	}
	if (in_PropertyName == "SIEGETIME_VERSION")
	{
		m_MAPPROPERTY_SIEGETIME_VERSION = in_Value;
		return true;
	}
	if (in_PropertyName == "GOTOTOWN")
	{
		m_MAPPROPERTY_GOTOTOWN = in_Value;
		return true;
	}
	if (in_PropertyName == "NORMAL_DAMAGE")
	{
		m_MAPPROPERTY_NORMAL_DAMAGE = in_Value;
		return true;
	}
	if (in_PropertyName == "RANGE_DAMAGE")
	{
		m_MAPPROPERTY_RANGE_DAMAGE = in_Value;
		return true;
	}
	if (in_PropertyName == "ALL_SKILL_DAMAGE")
	{
		m_MAPPROPERTY_ALL_SKILL_DAMAGE = in_Value;
		return true;
	}

	return false;
}

// OFFSET: 0x0069DBD5
// FUNCTION: fn_16902
bool CMapTypeProperty::AddTrapDurationPercent(const int in_SKID, const int in_Percent)
{
	std::pair<std::map<int, int>::iterator, bool> ret = m_TrapDurationContainer.insert(std::make_pair(in_SKID, in_Percent));
	return ret.second;
}

// OFFSET: 0x0069DCC4
// FUNCTION: fn_16905
int CMapTypeProperty::GetTrapDurationPercent(const int in_SKID)
{
	std::map<int, int>::iterator iter = m_TrapDurationContainer.find(in_SKID);
	if (iter == m_TrapDurationContainer.end())
		return 100;
	return iter->second;
}

// OFFSET: 0x0069DB9B
// FUNCTION: fn_16901
bool CMapTypeProperty::AddSkillDamagePercent(const int in_SKID, const int in_Percent)
{
	std::pair<std::map<int, int>::iterator, bool> ret = m_SkillDamageContainer.insert(std::make_pair(in_SKID, in_Percent));
	return ret.second;
}

// OFFSET: 0x0069DC8A
// FUNCTION: fn_16904
int CMapTypeProperty::GetSkillDamagePercent(const int in_SKID)
{
	std::map<int, int>::iterator iter = m_SkillDamageContainer.find(in_SKID);
	if (iter == m_SkillDamageContainer.end())
		return m_MAPPROPERTY_ALL_SKILL_DAMAGE;
	return iter->second;
}

// OFFSET: 0x0069D58A
// FUNCTION: fn_16895
bool CMapTypeProperty::AddBlockEquipItem(const int in_ITID)
{
	m_BlockEquipItemContainer.push_back(in_ITID);
	return true;
}

// OFFSET: 0x0069DFB7
// FUNCTION: fn_16908
bool CMapTypeProperty::isBlockEquipItem(const int in_ITID)
{
	std::vector<int>::iterator iter = std::find(m_BlockEquipItemContainer.begin(), m_BlockEquipItemContainer.end(), in_ITID);
	if (iter == m_BlockEquipItemContainer.end())
		return false;
	return true;
}

// OFFSET: 0x0069D575
// FUNCTION: fn_16894
bool CMapTypeProperty::AddBlockBuff(const int in_BuffID)
{
	m_BlockBuffContainer.push_back(in_BuffID);
	return true;
}

// OFFSET: 0x0069DF93
// FUNCTION: fn_16907
bool CMapTypeProperty::isBlockBuff(const int in_BuffID)
{
	std::vector<int>::iterator iter = std::find(m_BlockBuffContainer.begin(), m_BlockBuffContainer.end(), in_BuffID);
	if (iter == m_BlockBuffContainer.end())
		return false;
	return true;
}

// OFFSET: 0x0069D5F0
// FUNCTION: fn_16898
void CMapTypeProperty::AddIneffectiveEquipItem(const ITEMID in_ITID)
{
	m_IneffectiveEquipItemContainer.push_back(in_ITID);
}

// OFFSET: 0x0069E057
// FUNCTION: fn_16911
bool CMapTypeProperty::isIneffectiveEquipItem(const ITEMID in_ITID)
{
	std::vector<ITEMID>::iterator iter
		= std::find(m_IneffectiveEquipItemContainer.begin(), m_IneffectiveEquipItemContainer.end(), in_ITID);
	if (iter == m_IneffectiveEquipItemContainer.end())
		return false;
	return true;
}
