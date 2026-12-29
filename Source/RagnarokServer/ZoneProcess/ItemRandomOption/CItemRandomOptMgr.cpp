// CItemRandomOptMgr (ASB7, see the header).
#include "../../shared/AegisChanges.h"
#include "../ScriptFunc.h"
#include "ZoneEnums.h"
#include "../PC.h"  // first: winsock2.h before windows.h
#include "CItemRandomOptMgr.h"

#include "../CharacterMgr.h"
#include "../ITZMsg.h"
#include "../ZoneProcessStuff.h"
#include "../../shared/NCriticalErrorLog.h"
#include <algorithm>
#include <new>

CItemRandomOptMgr* CItemRandomOptMgr::m_cpSelf = NULL;

namespace
{
const char g_iromFile[] =
	"d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\itemrandomoption\\citemrandomoptmgr.cpp";

// ASB7's RTTI has the class; it has a virtual destructor
class CRandomPred
{
public:
	virtual ~CRandomPred() {}
	int operator()(int in_Range) const  // std::random_shuffle
	{
		unsigned int value = GetServerRandom(0, 20000);
		return value != 0 ? value % in_Range : 0;
	}
	bool operator()(const CItemRandomOptMgr::lcOption& in_A, const CItemRandomOptMgr::lcOption& in_B) const
	{
		return in_A.m_Rate > in_B.m_Rate;  // the likeliest first
	}
};

struct lcOptionData  // the five options at a time
{
	ITEM_RANDOM_OPTION option[MAX_ITEM_RANDOM_OPTION];
};
}

// The functions that take a character ID and one or two numbers: ASB7's 69 of them differ only in the names. The tag
// is what the messages say (HPDrain and SPDrain have OnSubSPConsumption's). The manager's answer is not looked at.
#define ROPT_NUMBER(in_Pos, in_Msg) \
	if (!lua_isnumber(L, in_Pos)) \
	{ \
		lua_pushboolean(L, false); \
		lua_pushstring(L, std::string(in_Msg).c_str()); \
		return 2; \
	}
#define ROPT_GLUE1(in_Name, in_Func, in_Tag) \
	static int LuaGlueFunc_##in_Name(lua_State* L) \
	{ \
		ROPT_NUMBER(-1, "[" in_Tag "] 1st argment is must number") \
		const unsigned long GID = (unsigned long)lua_tonumber(L, -1); \
		CItemRandomOptMgr::GetObj()->in_Func(GID); \
		lua_pushboolean(L, true); \
		lua_pushstring(L, "good"); \
		return 2; \
	}
#define ROPT_GLUE2(in_Name, in_Func, in_Tag) \
	static int LuaGlueFunc_##in_Name(lua_State* L) \
	{ \
		ROPT_NUMBER(-2, "[" in_Tag "] 1st argment is must number") \
		ROPT_NUMBER(-1, "[" in_Tag "] 2nd argment is must number") \
		const unsigned long GID = (unsigned long)lua_tonumber(L, -2); \
		const int par1 = (int)lua_tonumber(L, -1); \
		CItemRandomOptMgr::GetObj()->in_Func(GID, par1); \
		lua_pushboolean(L, true); \
		lua_pushstring(L, "good"); \
		return 2; \
	}
#define ROPT_GLUE3(in_Name, in_Func, in_Tag) \
	static int LuaGlueFunc_##in_Name(lua_State* L) \
	{ \
		ROPT_NUMBER(-3, "[" in_Tag "] 1st argment is must number") \
		ROPT_NUMBER(-2, "[" in_Tag "] 2nd argment is must number") \
		ROPT_NUMBER(-1, "[" in_Tag "] 3rd argment is must number") \
		const unsigned long GID = (unsigned long)lua_tonumber(L, -3); \
		const int par1 = (int)lua_tonumber(L, -2); \
		const int par2 = (int)lua_tonumber(L, -1); \
		CItemRandomOptMgr::GetObj()->in_Func(GID, par1, par2); \
		lua_pushboolean(L, true); \
		lua_pushstring(L, "good"); \
		return 2; \
	}

// OFFSET: 0x006F085F
// FUNCTION: fn_18940
// OFFSET: 0x006F1632
// FUNCTION: fn_18947
// OFFSET: 0x006F1DC6
// FUNCTION: fn_18954
// OFFSET: 0x006F1F00
// FUNCTION: fn_18955
// OFFSET: 0x006F259C
// FUNCTION: fn_18961
// OFFSET: 0x006F26D6
// FUNCTION: fn_18962
// OFFSET: 0x006F408A
// FUNCTION: fn_18985
// OFFSET: 0x006F481E
// FUNCTION: fn_18992
// OFFSET: 0x006F4958
// FUNCTION: fn_18993
// OFFSET: 0x006F512E
// FUNCTION: fn_19000
// OFFSET: 0x006F62AC
// FUNCTION: fn_19015
ROPT_GLUE3(AddRandOptionStat, AddRandOptionStat, "AddRandOptionStat")
ROPT_GLUE3(SubRandOptionStat, SubRandOptionStat, "SubRandOptionStat")
ROPT_GLUE3(OnAddAttrTolerace, OnAddAttrTolerace, "OnAddAttrTolerace")
ROPT_GLUE3(OnSubAttrTolerace, OnSubAttrTolerace, "OnSubAttrTolerace")
ROPT_GLUE3(OnAddDamageProperty_USER, OnAddDamageProperty_USER, "OnAddDamageProperty_USER")
ROPT_GLUE3(OnSubDamageProperty_USER, OnSubDamageProperty_USER, "OnSubDamageProperty_USER")
ROPT_GLUE3(OnAddDamageProperty_TARGET, OnAddDamageProperty_TARGET, "OnAddDamageProperty_TARGET")
ROPT_GLUE3(OnSubDamageProperty_TARGET, OnSubDamageProperty_TARGET, "OnSubDamageProperty_TARGET")
ROPT_GLUE3(OnAddMDamageProperty_USER, OnAddMDamageProperty_USER, "OnAddMDamageProperty_USER")
ROPT_GLUE3(OnSubMDamageProperty_USER, OnSubMDamageProperty_USER, "OnSubMDamageProperty_USER")
ROPT_GLUE3(OnAddMDamageProperty_TARGET, OnAddMDamageProperty_TARGET, "OnAddMDamageProperty_TARGET")
ROPT_GLUE3(OnSubMDamageProperty_TARGET, OnSubMDamageProperty_TARGET, "OnSubMDamageProperty_TARGET")
ROPT_GLUE2(OnAddBodyAttr, OnAddBodyAttr, "OnAddBodyAttr")
ROPT_GLUE2(OnSubBodyAttr, OnAddBodyAttr, "OnSubBodyAttr")
ROPT_GLUE3(OnAddRaceTolerace, OnAddRaceTolerace, "OnAddRaceTolerace")
ROPT_GLUE3(OnSubRaceTolerace, OnSubRaceTolerace, "OnSubRaceTolerace")
ROPT_GLUE3(OnAddRaceDamage, OnAddRaceDamage, "OnAddRaceDamage")
ROPT_GLUE3(OnSubRaceDamage, OnSubRaceDamage, "OnSubRaceDamage")
ROPT_GLUE3(OnAddRaceMDamage, OnAddRaceMDamage, "OnAddRaceMDamage")
ROPT_GLUE3(OnSubRaceMDamage, OnSubRaceMDamage, "OnSubRaceMDamage")
ROPT_GLUE3(OnAddRaceCriPercent, OnAddRaceCriPercent, "OnAddRaceCriPercent")
ROPT_GLUE3(OnSubRaceCriPercent, OnSubRaceCriPercent, "OnSubRaceCriPercent")
ROPT_GLUE3(OnSetIgnoreDefRacePercent, OnSetIgnoreDefRacePercent, "OnSetIgnoreDefRacePercent")
ROPT_GLUE3(OnResetIgnoreDefRacePercent, OnResetIgnoreDefRacePercent, "OnResetIgnoreDefRacePercent")
ROPT_GLUE3(OnSetIgnoreMDefRacePercent, OnSetIgnoreMDefRacePercent, "OnSetIgnoreMDefRacePercent")
ROPT_GLUE3(OnResetIgnoreMDefRacePercent, OnResetIgnoreMDefRacePercent, "OnResetIgnoreMDefRacePercent")
ROPT_GLUE3(OnAddClassDamage_TARGET, OnAddClassDamage_TARGET, "OnAddClassDamage_TARGET")
ROPT_GLUE3(OnSubClassDamage_TARGET, OnSubClassDamage_TARGET, "OnSubClassDamage_TARGET")
ROPT_GLUE3(OnAddClassDamage_USER, OnAddClassDamage_USER, "OnAddClassDamage_USER")
ROPT_GLUE3(OnSubClassDamage_USER, OnSubClassDamage_USER, "OnSubClassDamage_USER")
ROPT_GLUE3(OnAddClassMDamage, OnAddClassMDamage, "OnAddClassMDamage")
ROPT_GLUE3(OnSubClassMDamage, OnSubClassMDamage, "OnSubClassMDamage")
ROPT_GLUE3(OnSetIgnoreDefClassPercent, OnSetIgnoreDefClassPercent, "OnSetIgnoreDefClassPercent")
ROPT_GLUE3(OnResetIgnoreDefClassPercent, OnResetIgnoreDefClassPercent, "OnResetIgnoreDefClassPercent")
ROPT_GLUE3(OnSetIgnoreMDefClassPercent, OnSetIgnoreMDefClassPercent, "OnSetIgnoreMDefClassPercent")
ROPT_GLUE3(OnResetIgnoreMDefClassPercent, OnResetIgnoreMDefClassPercent, "OnResetIgnoreMDefClassPercent")
ROPT_GLUE3(OnAddDamageSizeTARGET, OnAddDamageSizeTARGET, "OnAddDamage_Size_TARGET")
ROPT_GLUE3(OnSubDamageSizeTARGET, OnSubDamageSizeTARGET, "OnSubDamage_Size_TARGET")
ROPT_GLUE3(OnAddDamageSizeUSER, OnAddDamageSizeUSER, "OnAddDamage_Size_USER")
ROPT_GLUE3(OnSubDamageSizeUSER, OnSubDamageSizeUSER, "OnSubDamage_Size_USER")
ROPT_GLUE3(OnAddMDamageSizeTARGET, OnAddMDamageSizeTARGET, "OnAddMDamage_Size_TARGET")
ROPT_GLUE3(OnSubMDamageSizeTARGET, OnSubMDamageSizeTARGET, "OnSubMDamage_Size_TARGET")
ROPT_GLUE3(OnAddMDamageSizeUSER, OnAddMDamageSizeUSER, "OnAddMDamage_Size_USER")
ROPT_GLUE3(OnSubMDamageSizeUSER, OnSubMDamageSizeUSER, "OnSubMDamage_Size_USER")
ROPT_GLUE2(OnPerfectDamage, OnPerfectDamage, "OnPerfectDamage")
ROPT_GLUE3(OnAddDamageCri, OnAddDamageCri, "OnAddDamageCri")
ROPT_GLUE3(OnSubDamageCri, OnSubDamageCri, "OnSubDamageCri")
ROPT_GLUE3(OnAddRangeAttackDamage, OnAddRangeAttackDamage, "OnAddRangeAttackDamage")
ROPT_GLUE3(OnSubRangeAttackDamage, OnSubRangeAttackDamage, "OnSubRangeAttackDamage")
ROPT_GLUE2(OnAddHealValue, OnAddHealValue, "OnAddHealValue")
ROPT_GLUE2(OnSubHealValue, OnSubHealValue, "OnSubHealValue")
ROPT_GLUE2(OnAddHealModifyPercent, OnAddHealModifyPercent, "OnAddHealModifyPercent")
ROPT_GLUE2(OnSubHealModifyPercent, OnSubHealModifyPercent, "OnSubHealModifyPercent")
ROPT_GLUE2(OnAddSpellCastTime, OnAddSpellCastTime, "OnAddSpellCastTime")
ROPT_GLUE2(OnSubSpellCastTime, OnSubSpellCastTime, "OnSubSpellCastTime")
ROPT_GLUE2(OnAddSpellDelayTime, OnAddSpellDelayTime, "OnAddSpellDelayTime")
ROPT_GLUE2(OnSubSpellDelayTime, OnSubSpellDelayTime, "OnSubSpellDelayTime")
ROPT_GLUE2(OnAddSPConsumption, OnAddSPConsumption, "OnAddSPConsumption")
ROPT_GLUE2(OnSubSPConsumption, OnSubSPConsumption, "OnSubSPConsumption")
ROPT_GLUE3(OnAddHPDrain, OnAddHPDrain, "OnSubSPConsumption")
ROPT_GLUE3(OnSubHPDrain, OnSubHPDrain, "OnSubSPConsumption")
ROPT_GLUE3(OnAddSPDrain, OnAddSPDrain, "OnSubSPConsumption")
ROPT_GLUE3(OnSubSPDrain, OnSubSPDrain, "OnSubSPConsumption")
ROPT_GLUE2(OnAddWeaponAttr, OnAddWeaponAttr, "OnAddWeaponAttr")
ROPT_GLUE2(OnSubWeaponAttr, OnSubWeaponAttr, "OnSubWeaponAttr")
ROPT_GLUE1(OnAddWeaponIndestructible, OnAddWeaponIndestructible, "OnAddWeaponIndestructible")
ROPT_GLUE1(OnSubWeaponIndestructible, OnSubWeaponIndestructible, "OnSubWeaponIndestructible")
ROPT_GLUE1(OnAddBodyIndestructible, OnAddBodyIndestructible, "OnAddBodyIndestructible")
ROPT_GLUE1(OnSubBodyIndestructible, OnSubBodyIndestructible, "OnSubBodyIndestructible")

// OFFSET: 0x006F0999
// FUNCTION: fn_18941
static int LuaGlueFunc_MakeOptionGroup(lua_State* L)
{
	if (!lua_isstring(L, -2))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, "[MakeOptionGroup] 1st argment is must string");
		return 2;
	}
	if (!lua_isnumber(L, -1))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, "[MakeOptionGroup] 2nd argment is must number");
		return 2;
	}
	const std::string group = lua_tostring(L, -2);
	const int count = (int)lua_tonumber(L, -1);
	if (!CItemRandomOptMgr::GetObj()->MakeOptionGroup(group, count))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, std::string("MakeOptionGroup failed").c_str());
		return 2;
	}
	lua_pushboolean(L, true);
	lua_pushstring(L, std::string("good").c_str());
	return 2;
}

// group, option index, rate, smallest value, largest value, largest parameter
#define ROPT_INSERT_GLUE(in_Name, in_Tag) \
	static int LuaGlueFunc_##in_Name(lua_State* L) \
	{ \
		if (!lua_isstring(L, -6)) \
		{ \
			lua_pushboolean(L, false); \
			lua_pushstring(L, std::string("[" in_Tag "] 1st argment is must string").c_str()); \
			return 2; \
		} \
		ROPT_NUMBER(-5, "[" in_Tag "] 2nd argment is must number") \
		ROPT_NUMBER(-4, "[" in_Tag "] 3rd argment is must number") \
		ROPT_NUMBER(-3, "[" in_Tag "] 4th argment is must number") \
		ROPT_NUMBER(-2, "[" in_Tag "] 5th argment is must number") \
		ROPT_NUMBER(-1, "[" in_Tag "] 6th argment is must number") \
		const std::string group = lua_tostring(L, -6); \
		const int index = (int)lua_tonumber(L, -5); \
		const int rate = (int)lua_tonumber(L, -4); \
		const int smallest = (int)lua_tonumber(L, -3); \
		const int largest = (int)lua_tonumber(L, -2); \
		const int maxParam = (int)lua_tonumber(L, -1); \
		if (!CItemRandomOptMgr::GetObj()->in_Name(group, index, rate, smallest, largest, maxParam)) \
		{ \
			lua_pushboolean(L, false); \
			lua_pushstring(L, std::string("InsertOption failed").c_str()); \
			return 2; \
		} \
		lua_pushboolean(L, true); \
		lua_pushstring(L, std::string("good").c_str()); \
		return 2; \
	}
// ASB7 checks no fourth argument in the numbered ones, and calls the third one the fourth
#define ROPT_INSERT_GLUE2(in_Name, in_Tag) \
	static int LuaGlueFunc_##in_Name(lua_State* L) \
	{ \
		if (!lua_isstring(L, -6)) \
		{ \
			lua_pushboolean(L, false); \
			lua_pushstring(L, std::string("[" in_Tag "] 1st argment is must string").c_str()); \
			return 2; \
		} \
		ROPT_NUMBER(-5, "[" in_Tag "] 2nd argment is must number") \
		ROPT_NUMBER(-4, "[" in_Tag "] 4th argment is must number") \
		ROPT_NUMBER(-2, "[" in_Tag "] 5th argment is must number") \
		ROPT_NUMBER(-1, "[" in_Tag "] 6th argment is must number") \
		const std::string group = lua_tostring(L, -6); \
		const int index = (int)lua_tonumber(L, -5); \
		const int rate = (int)lua_tonumber(L, -4); \
		const int smallest = (int)lua_tonumber(L, -3); \
		const int largest = (int)lua_tonumber(L, -2); \
		const int maxParam = (int)lua_tonumber(L, -1); \
		if (!CItemRandomOptMgr::GetObj()->in_Name(group, index, rate, smallest, largest, maxParam)) \
		{ \
			lua_pushboolean(L, false); \
			lua_pushstring(L, std::string("InsertOption failed").c_str()); \
			return 2; \
		} \
		lua_pushboolean(L, true); \
		lua_pushstring(L, std::string("good").c_str()); \
		return 2; \
	}

// OFFSET: 0x006F0AAE
// FUNCTION: fn_18942
// OFFSET: 0x006F0D22
// FUNCTION: fn_18943
// OFFSET: 0x006F0F66
// FUNCTION: fn_18944
// OFFSET: 0x006F11AA
// FUNCTION: fn_18945
// OFFSET: 0x006F13EE
// FUNCTION: fn_18946
// OFFSET: 0x006F6038
// FUNCTION: fn_19014
ROPT_INSERT_GLUE(MustInsertOption, "MustInsertOption")
ROPT_INSERT_GLUE2(MustInsertOption2, "MustInsertOption2")
ROPT_INSERT_GLUE2(MustInsertOption3, "MustInsertOption3")
ROPT_INSERT_GLUE2(MustInsertOption4, "MustInsertOption4")
ROPT_INSERT_GLUE2(MustInsertOption5, "MustInsertOption5")
ROPT_INSERT_GLUE(RandomInsertOption, "InsertOptionGroupElement")

// OFFSET: 0x006EEA50
// FUNCTION: fn_18909
CItemRandomOptMgr::CItemRandomOptMgr()
{
	m_bOK = false;
	if (!m_LuaState.isOK())
		return;
	luaL_openlibs(m_LuaState);
	const FUNC_RESULT result = OutputEnum_VAR();
	if (!std::get<0>(result))
	{
		MessageBoxA(NULL, FuncResultText(result), "OutputEnum_VAR", MB_OK);
		return;
	}
	m_bOK = true;
}

// OFFSET: 0x006EEC58
// FUNCTION: fn_18914
CItemRandomOptMgr::~CItemRandomOptMgr()
{
}

// OFFSET: 0x006EED5A
// FUNCTION: fn_18917
bool CItemRandomOptMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CItemRandomOptMgr();
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->isOK())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x006EEDD1
// FUNCTION: fn_18918
void CItemRandomOptMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x006EF395
// FUNCTION: fn_18922
bool CItemRandomOptMgr::Init()
{
	if (LoadLuaFile() == false)
		return false;
	return true;
}

// OFFSET: 0x006EF3A0
// FUNCTION: fn_18923
bool CItemRandomOptMgr::LoadLuaFile()
{
	lua_register(m_LuaState, "MakeOptionGroup", LuaGlueFunc_MakeOptionGroup);
	lua_register(m_LuaState, "MustInsertOption", LuaGlueFunc_MustInsertOption);
	lua_register(m_LuaState, "MustInsertOption2", LuaGlueFunc_MustInsertOption2);
	lua_register(m_LuaState, "MustInsertOption3", LuaGlueFunc_MustInsertOption3);
	lua_register(m_LuaState, "MustInsertOption4", LuaGlueFunc_MustInsertOption4);
	lua_register(m_LuaState, "MustInsertOption5", LuaGlueFunc_MustInsertOption5);
	lua_register(m_LuaState, "RandomInsertOption", LuaGlueFunc_RandomInsertOption);
	lua_register(m_LuaState, "AddRandOptionStat", LuaGlueFunc_AddRandOptionStat);
	lua_register(m_LuaState, "SubRandOptionStat", LuaGlueFunc_SubRandOptionStat);
	lua_register(m_LuaState, "OnAddAttrTolerace", LuaGlueFunc_OnAddAttrTolerace);
	lua_register(m_LuaState, "OnSubAttrTolerace", LuaGlueFunc_OnSubAttrTolerace);
	lua_register(m_LuaState, "OnAddDamageProperty_USER", LuaGlueFunc_OnAddDamageProperty_USER);
	lua_register(m_LuaState, "OnSubDamageProperty_USER", LuaGlueFunc_OnSubDamageProperty_USER);
	lua_register(m_LuaState, "OnAddDamageProperty_TARGET", LuaGlueFunc_OnAddDamageProperty_TARGET);
	lua_register(m_LuaState, "OnSubDamageProperty_TARGET", LuaGlueFunc_OnSubDamageProperty_TARGET);
	lua_register(m_LuaState, "OnAddMDamageProperty_USER", LuaGlueFunc_OnAddMDamageProperty_USER);
	lua_register(m_LuaState, "OnSubMDamageProperty_USER", LuaGlueFunc_OnSubMDamageProperty_USER);
	lua_register(m_LuaState, "OnAddMDamageProperty_TARGET", LuaGlueFunc_OnAddMDamageProperty_TARGET);
	lua_register(m_LuaState, "OnSubMDamageProperty_TARGET", LuaGlueFunc_OnSubMDamageProperty_TARGET);
	lua_register(m_LuaState, "OnAddBodyAttr", LuaGlueFunc_OnAddBodyAttr);
	lua_register(m_LuaState, "OnSubBodyAttr", LuaGlueFunc_OnSubBodyAttr);
	lua_register(m_LuaState, "OnAddRaceTolerace", LuaGlueFunc_OnAddRaceTolerace);
	lua_register(m_LuaState, "OnSubRaceTolerace", LuaGlueFunc_OnSubRaceTolerace);
	lua_register(m_LuaState, "OnAddRaceDamage", LuaGlueFunc_OnAddRaceDamage);
	lua_register(m_LuaState, "OnSubRaceDamage", LuaGlueFunc_OnSubRaceDamage);
	lua_register(m_LuaState, "OnAddRaceMDamage", LuaGlueFunc_OnAddRaceMDamage);
	lua_register(m_LuaState, "OnSubRaceMDamage", LuaGlueFunc_OnSubRaceMDamage);
	lua_register(m_LuaState, "OnAddRaceCriPercent", LuaGlueFunc_OnAddRaceCriPercent);
	lua_register(m_LuaState, "OnSubRaceCriPercent", LuaGlueFunc_OnSubRaceCriPercent);
	lua_register(m_LuaState, "OnSetIgnoreDefRacePercent", LuaGlueFunc_OnSetIgnoreDefRacePercent);
	lua_register(m_LuaState, "OnResetIgnoreDefRacePercent", LuaGlueFunc_OnResetIgnoreDefRacePercent);
	lua_register(m_LuaState, "OnSetIgnoreMDefRacePercent", LuaGlueFunc_OnSetIgnoreMDefRacePercent);
	lua_register(m_LuaState, "OnResetIgnoreMDefRacePercent", LuaGlueFunc_OnResetIgnoreMDefRacePercent);
	lua_register(m_LuaState, "OnAddClassDamage_TARGET", LuaGlueFunc_OnAddClassDamage_TARGET);
	lua_register(m_LuaState, "OnSubClassDamage_TARGET", LuaGlueFunc_OnSubClassDamage_TARGET);
	lua_register(m_LuaState, "OnAddClassDamage_USER", LuaGlueFunc_OnAddClassDamage_USER);
	lua_register(m_LuaState, "OnSubClassDamage_USER", LuaGlueFunc_OnSubClassDamage_USER);
	lua_register(m_LuaState, "OnAddClassMDamage", LuaGlueFunc_OnAddClassMDamage);
	lua_register(m_LuaState, "OnSubClassMDamage", LuaGlueFunc_OnSubClassMDamage);
	lua_register(m_LuaState, "OnSetIgnoreDefClassPercent", LuaGlueFunc_OnSetIgnoreDefClassPercent);
	lua_register(m_LuaState, "OnResetIgnoreDefClassPercent", LuaGlueFunc_OnResetIgnoreDefClassPercent);
	lua_register(m_LuaState, "OnSetIgnoreMDefClassPercent", LuaGlueFunc_OnSetIgnoreMDefClassPercent);
	lua_register(m_LuaState, "OnResetIgnoreMDefClassPercent", LuaGlueFunc_OnResetIgnoreMDefClassPercent);
	lua_register(m_LuaState, "OnAddDamageSizeTARGET", LuaGlueFunc_OnAddDamageSizeTARGET);
	lua_register(m_LuaState, "OnSubDamageSizeTARGET", LuaGlueFunc_OnSubDamageSizeTARGET);
	lua_register(m_LuaState, "OnAddDamageSizeUSER", LuaGlueFunc_OnAddDamageSizeUSER);
	lua_register(m_LuaState, "OnSubDamageSizeUSER", LuaGlueFunc_OnSubDamageSizeUSER);
	lua_register(m_LuaState, "OnAddMDamageSizeTARGET", LuaGlueFunc_OnAddMDamageSizeTARGET);
	lua_register(m_LuaState, "OnSubMDamageSizeTARGET", LuaGlueFunc_OnSubMDamageSizeTARGET);
	lua_register(m_LuaState, "OnAddMDamageSizeUSER", LuaGlueFunc_OnAddMDamageSizeUSER);
	lua_register(m_LuaState, "OnSubMDamageSizeUSER", LuaGlueFunc_OnSubMDamageSizeUSER);
	lua_register(m_LuaState, "OnPerfectDamage", LuaGlueFunc_OnPerfectDamage);
	lua_register(m_LuaState, "OnAddDamageCri", LuaGlueFunc_OnAddDamageCri);
	lua_register(m_LuaState, "OnSubDamageCri", LuaGlueFunc_OnSubDamageCri);
	lua_register(m_LuaState, "OnAddRangeAttackDamage", LuaGlueFunc_OnAddRangeAttackDamage);
	lua_register(m_LuaState, "OnSubRangeAttackDamage", LuaGlueFunc_OnSubRangeAttackDamage);
	lua_register(m_LuaState, "OnAddHealValue", LuaGlueFunc_OnAddHealValue);
	lua_register(m_LuaState, "OnSubHealValue", LuaGlueFunc_OnSubHealValue);
	lua_register(m_LuaState, "OnAddHealModifyPercent", LuaGlueFunc_OnAddHealModifyPercent);
	lua_register(m_LuaState, "OnSubHealModifyPercent", LuaGlueFunc_OnSubHealModifyPercent);
	lua_register(m_LuaState, "OnAddSpellCastTime", LuaGlueFunc_OnAddSpellCastTime);
	lua_register(m_LuaState, "OnSubSpellCastTime", LuaGlueFunc_OnSubSpellCastTime);
	lua_register(m_LuaState, "OnAddSpellDelayTime", LuaGlueFunc_OnAddSpellDelayTime);
	lua_register(m_LuaState, "OnSubSpellDelayTime", LuaGlueFunc_OnSubSpellDelayTime);
	lua_register(m_LuaState, "OnAddSPConsumption", LuaGlueFunc_OnAddSPConsumption);
	lua_register(m_LuaState, "OnSubSPConsumption", LuaGlueFunc_OnSubSPConsumption);
	lua_register(m_LuaState, "OnAddHPDrain", LuaGlueFunc_OnAddHPDrain);
	lua_register(m_LuaState, "OnSubHPDrain", LuaGlueFunc_OnSubHPDrain);
	lua_register(m_LuaState, "OnAddSPDrain", LuaGlueFunc_OnAddSPDrain);
	lua_register(m_LuaState, "OnSubSPDrain", LuaGlueFunc_OnSubSPDrain);
	lua_register(m_LuaState, "OnAddWeaponAttr", LuaGlueFunc_OnAddWeaponAttr);
	lua_register(m_LuaState, "OnSubWeaponAttr", LuaGlueFunc_OnSubWeaponAttr);
	lua_register(m_LuaState, "OnAddWeaponIndestructible", LuaGlueFunc_OnAddWeaponIndestructible);
	lua_register(m_LuaState, "OnSubWeaponIndestructible", LuaGlueFunc_OnSubWeaponIndestructible);
	lua_register(m_LuaState, "OnAddBodyIndestructible", LuaGlueFunc_OnAddBodyIndestructible);
	lua_register(m_LuaState, "OnSubBodyIndestructible", LuaGlueFunc_OnSubBodyIndestructible);

	if (luaL_loadfile(m_LuaState, "ItemOptProcess.lua") != 0)
	{
		MessageBoxA(NULL, lua_tostring(m_LuaState, -1), "CItemRandomOptMgr", MB_OK);
		return false;
	}
	if (lua_pcall(m_LuaState, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(m_LuaState, -1), "CItemRandomOptMgr", MB_OK);
		return false;
	}
	lua_getglobal(m_LuaState, "process");
	if (lua_pcall(m_LuaState, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(m_LuaState, -1), "CItemRandomOptMgr", MB_OK);
		return false;
	}
	if (!lua_isstring(m_LuaState, -1))
	{
		MessageBoxA(NULL, "second return value is not string...", "CItemRandomOptMgr", MB_OK);
		return false;
	}
	if (!lua_toboolean(m_LuaState, -2))
	{
		std::string msg = lua_tostring(m_LuaState, -1);
		MessageBoxA(NULL, msg.c_str(), "CItemRandomOptMgr", MB_OK);
		return false;
	}
	return true;
}

// OFFSET: 0x006EFF15
// FUNCTION: fn_18924
bool CItemRandomOptMgr::MakeOptionGroup(std::string in_Group, int in_Count)
{
	OptionTable::iterator iter = m_RandomTable.find(in_Group);
	if (m_RandomTable.end() != iter)
		return false;
	m_RandomTable.insert(OptionTable::value_type(in_Group, std::vector<lcOption>()));
	m_MustTable1.insert(OptionTable::value_type(in_Group, std::vector<lcOption>()));
	m_MustTable2.insert(OptionTable::value_type(in_Group, std::vector<lcOption>()));
	m_MustTable3.insert(OptionTable::value_type(in_Group, std::vector<lcOption>()));
	m_MustTable4.insert(OptionTable::value_type(in_Group, std::vector<lcOption>()));
	m_MustTable5.insert(OptionTable::value_type(in_Group, std::vector<lcOption>()));
	m_CountTable.insert(stdext::hash_map<std::string, int>::value_type(in_Group, in_Count));
	return true;
}

// OFFSET: 0x006F0325
// FUNCTION: fn_18929
bool CItemRandomOptMgr::MustInsertOption(std::string in_Group, int in_Index, unsigned short in_Rate, unsigned short in_Min,
	unsigned short in_Max, unsigned char in_MaxParam)
{
	OptionTable::iterator iter = m_MustTable1.find(in_Group);
	if (m_MustTable1.end() == iter)
		return false;
	lcOption option;
	option.m_Index = in_Index;
	option.m_Rate = in_Rate;
	option.m_Min = in_Min;
	option.m_Max = in_Max;
	option.m_MaxParam = in_MaxParam;
	iter->second.push_back(option);
	return true;
}

// OFFSET: 0x006F014D
// FUNCTION: fn_18925
bool CItemRandomOptMgr::MustInsertOption2(std::string in_Group, int in_Index, unsigned short in_Rate, unsigned short in_Min,
	unsigned short in_Max, unsigned char in_MaxParam)
{
	OptionTable::iterator iter = m_MustTable2.find(in_Group);
	if (m_MustTable2.end() == iter)
		return false;
	lcOption option;
	option.m_Index = in_Index;
	option.m_Rate = in_Rate;
	option.m_Min = in_Min;
	option.m_Max = in_Max;
	option.m_MaxParam = in_MaxParam;
	iter->second.push_back(option);
	return true;
}

// OFFSET: 0x006F01C0
// FUNCTION: fn_18926
bool CItemRandomOptMgr::MustInsertOption3(std::string in_Group, int in_Index, unsigned short in_Rate, unsigned short in_Min,
	unsigned short in_Max, unsigned char in_MaxParam)
{
	OptionTable::iterator iter = m_MustTable3.find(in_Group);
	if (m_MustTable3.end() == iter)
		return false;
	lcOption option;
	option.m_Index = in_Index;
	option.m_Rate = in_Rate;
	option.m_Min = in_Min;
	option.m_Max = in_Max;
	option.m_MaxParam = in_MaxParam;
	iter->second.push_back(option);
	return true;
}

// OFFSET: 0x006F0233
// FUNCTION: fn_18927
bool CItemRandomOptMgr::MustInsertOption4(std::string in_Group, int in_Index, unsigned short in_Rate, unsigned short in_Min,
	unsigned short in_Max, unsigned char in_MaxParam)
{
	OptionTable::iterator iter = m_MustTable4.find(in_Group);
	if (m_MustTable4.end() == iter)
		return false;
	lcOption option;
	option.m_Index = in_Index;
	option.m_Rate = in_Rate;
	option.m_Min = in_Min;
	option.m_Max = in_Max;
	option.m_MaxParam = in_MaxParam;
	iter->second.push_back(option);
	return true;
}

// OFFSET: 0x006F02AC
// FUNCTION: fn_18928
bool CItemRandomOptMgr::MustInsertOption5(std::string in_Group, int in_Index, unsigned short in_Rate, unsigned short in_Min,
	unsigned short in_Max, unsigned char in_MaxParam)
{
	OptionTable::iterator iter = m_MustTable5.find(in_Group);
	if (m_MustTable5.end() == iter)
		return false;
	lcOption option;
	option.m_Index = in_Index;
	option.m_Rate = in_Rate;
	option.m_Min = in_Min;
	option.m_Max = in_Max;
	option.m_MaxParam = in_MaxParam;
	iter->second.push_back(option);
	return true;
}

// OFFSET: 0x006F0398
// FUNCTION: fn_18930
bool CItemRandomOptMgr::RandomInsertOption(std::string in_Group, int in_Index, unsigned short in_Rate, unsigned short in_Min,
	unsigned short in_Max, unsigned char in_MaxParam)
{
	OptionTable::iterator iter = m_RandomTable.find(in_Group);
	if (m_RandomTable.end() == iter)
		return false;
	lcOption option;
	option.m_Index = in_Index;
	option.m_Rate = in_Rate;
	option.m_Min = in_Min;
	option.m_Max = in_Max;
	option.m_MaxParam = in_MaxParam;
	iter->second.push_back(option);
	return true;
}

// Only the random table and the first must table (0x6f040b)
void CItemRandomOptMgr::SortGroup(std::string in_Group)
{
	OptionTable::iterator iter = m_MustTable1.find(in_Group);
	if (iter != m_MustTable1.end())
	{
		CRandomPred pred;
		std::random_shuffle(iter->second.begin(), iter->second.end(), pred);
		std::sort(iter->second.begin(), iter->second.end(), CRandomPred());
	}
	iter = m_RandomTable.find(in_Group);
	if (iter != m_RandomTable.end())
	{
		CRandomPred pred;
		std::random_shuffle(iter->second.begin(), iter->second.end(), pred);
		std::sort(iter->second.begin(), iter->second.end(), CRandomPred());
	}
}

// One option from the slot's own must table: the first of the shuffled lines that hits its rate, else the table's first
bool CItemRandomOptMgr::SelectMustOption(ITEM_RANDOM_OPTION* out_Option, std::string in_Group, int in_Slot)
{
	OptionTable::iterator iter;
	switch (in_Slot)
	{
	case 0:
		iter = m_MustTable1.find(in_Group);
		if (iter == m_MustTable1.end())
			return false;
		break;
	case 1:
		iter = m_MustTable2.find(in_Group);
		if (iter == m_MustTable2.end())
			return false;
		break;
	case 2:
		iter = m_MustTable3.find(in_Group);
		if (iter == m_MustTable3.end())
			return false;
		break;
	case 3:
		iter = m_MustTable4.find(in_Group);
		if (iter == m_MustTable4.end())
			return false;
		break;
	case 4:
		iter = m_MustTable5.find(in_Group);
		if (iter == m_MustTable5.end())
			return false;
		break;
	default:
		return false;
	}

	std::vector<lcOption> shuffled = iter->second;
	CRandomPred pred;
	std::random_shuffle(shuffled.begin(), shuffled.end(), pred);
	std::vector<lcOption>::iterator line;
	for (line = shuffled.begin(); line != shuffled.end(); ++line)
	{
		if (GetServerRandom(0, 20000) % 10000 <= line->m_Rate)
			break;
	}
	if (line == shuffled.end())
	{
		line = iter->second.begin();
		if (line == iter->second.end())
			return false;
	}
	ITEM_RANDOM_OPTION option;
	option.index = (short)line->m_Index;
	option.value = (short)GetServerRandom(line->m_Min, line->m_Max);
	option.param = line->m_MaxParam != 0 ? (unsigned char)GetServerRandom(1, line->m_MaxParam) : 0;
	out_Option[in_Slot] = option;
	return true;
}

// OFFSET: 0x006EF1A0
// FUNCTION: fn_18921
CItemRandomOptMgr::lcItemOption CItemRandomOptMgr::MakeItemOption(std::string in_Group)
{
	lcItemOption result = { true };
	SortGroup(in_Group);

	stdext::hash_map<std::string, int>::const_iterator countIter = m_CountTable.find(in_Group);
	if (countIter == m_CountTable.end())
		return result;
	const int count = (std::min)(countIter->second, (int)MAX_ITEM_RANDOM_OPTION);

	int filled = 0;
	for (; filled < count; ++filled)
	{
		if (!SelectMustOption(result.m_Option, in_Group, filled))
			break;
	}
	if (count <= filled)
		return result;

	OptionTable::const_iterator iter = m_RandomTable.find(in_Group);
	if (iter == m_RandomTable.end())
	{
		lcItemOption fail = { false };
		return fail;
	}
	std::vector<lcOption> shuffled = iter->second;
	CRandomPred pred;
	std::random_shuffle(shuffled.begin(), shuffled.end(), pred);
	for (std::vector<lcOption>::const_iterator line = shuffled.begin(); line != shuffled.end() && filled < count; ++line)
	{
		if (GetServerRandom(0, 20000) % 10000 > line->m_Rate)
			continue;
		ITEM_RANDOM_OPTION option;
		option.index = (short)line->m_Index;
		option.value = (short)GetServerRandom(line->m_Min, line->m_Max);
		option.param = line->m_MaxParam != 0 ? (unsigned char)GetServerRandom(1, line->m_MaxParam) : 0;
		result.m_Option[filled] = option;
		++filled;
	}
	return result;
}

// Calls ItemOptProcess.lua's ItemRandomOption_Process per option, up to the first empty one. ASB7 doesn't take the two
// results off the Lua stack.
// OFFSET: 0x006F04E4
// FUNCTION: fn_18932
bool CItemRandomOptMgr::StartEquip(unsigned long in_GID, const IVItItem* in_pItem)
{
	if (0 == in_pItem->m_randomOption[0].index)
		return true;
	const lcOptionData data = *(const lcOptionData*)in_pItem->m_randomOption;
	for (unsigned int i = 0; i < MAX_ITEM_RANDOM_OPTION; ++i)
	{
		if (0 == data.option[i].index)
			break;
		lua_getglobal(m_LuaState, "ItemRandomOption_Process");
		lua_pushinteger(m_LuaState, in_GID);
		lua_pushinteger(m_LuaState, 0);
		lua_pushinteger(m_LuaState, data.option[i].index);
		lua_pushinteger(m_LuaState, data.option[i].value);
		lua_pushinteger(m_LuaState, data.option[i].param);
		if (lua_pcall(m_LuaState, 5, 2, 0) != 0)
		{
			NCriticalErrorLog::GetObj()->WriteFmt(g_iromFile, 0x343, "CItemRandomOptMgr:StartEquip: %s",
				std::string(lua_tostring(m_LuaState, -1)).c_str());
			return false;
		}
		if (!lua_isstring(m_LuaState, -1))
		{
			NCriticalErrorLog::GetObj()->WriteFmt(g_iromFile, 0x349, "second return value is not string...",
				"CItemRandomOptMgr:StartEquip");
			return false;
		}
		if (!lua_toboolean(m_LuaState, -2))
		{
			const std::string msg = std::string("error found StartEquip :") + std::string(lua_tostring(m_LuaState, -1));
			NCriticalErrorLog::GetObj()->WriteFmt(g_iromFile, 0x34f, "%s", msg.c_str());
			return false;
		}
	}
	return true;
}

// The messages say StartEquip here too. The script's second argument is 1 when the options end: 0x6eedf9 runs where the
// item's special effect ends (0x530517, message 4), 0x6f04e4 where it starts (0x5303a3, message 2).
// OFFSET: 0x006EEDF9
// FUNCTION: fn_18919
bool CItemRandomOptMgr::EndEquip(unsigned long in_GID, const IVItItem* in_pItem)
{
	if (0 == in_pItem->m_randomOption[0].index)
		return true;
	const lcOptionData data = *(const lcOptionData*)in_pItem->m_randomOption;
	for (unsigned int i = 0; i < MAX_ITEM_RANDOM_OPTION; ++i)
	{
		if (0 == data.option[i].index)
			break;
		lua_getglobal(m_LuaState, "ItemRandomOption_Process");
		lua_pushinteger(m_LuaState, in_GID);
		lua_pushinteger(m_LuaState, 1);
		lua_pushinteger(m_LuaState, data.option[i].index);
		lua_pushinteger(m_LuaState, data.option[i].value);
		lua_pushinteger(m_LuaState, data.option[i].param);
		if (lua_pcall(m_LuaState, 5, 2, 0) != 0)
		{
			NCriticalErrorLog::GetObj()->WriteFmt(g_iromFile, 0x36b, "CItemRandomOptMgr:StartEquip: %s",
				std::string(lua_tostring(m_LuaState, -1)).c_str());
			return false;
		}
		if (!lua_isstring(m_LuaState, -1))
		{
			NCriticalErrorLog::GetObj()->WriteFmt(g_iromFile, 0x371, "second return value is not string...",
				"CItemRandomOptMgr:StartEquip");
			return false;
		}
		if (!lua_toboolean(m_LuaState, -2))
		{
			const std::string msg = std::string("error found StartEquip :") + std::string(lua_tostring(m_LuaState, -1));
			NCriticalErrorLog::GetObj()->WriteFmt(g_iromFile, 0x377, "%s", msg.c_str());
			return false;
		}
	}
	return true;
}

// OFFSET: 0x006ECE0A
// FUNCTION: fn_18839
bool CItemRandomOptMgr::AddRandOptionStat(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_AddExtParam;
	msg.m_statusID = in_Par1;
	msg.m_amount = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006EDC28
// FUNCTION: fn_18877
bool CItemRandomOptMgr::SubRandOptionStat(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_SubExtParam;
	msg.m_statusID = in_Par1;
	msg.m_amount = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006EC5A8
// FUNCTION: fn_18817
bool CItemRandomOptMgr::OnAddAttrTolerace(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_AddAttrTolerace;
	msg.m_pad0 = in_Par1;
	msg.m_statusID = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ED41E
// FUNCTION: fn_18856
bool CItemRandomOptMgr::OnSubAttrTolerace(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_SubAttrTolerace;
	msg.m_pad0 = in_Par1;
	msg.m_statusID = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006EC8AB
// FUNCTION: fn_18825
bool CItemRandomOptMgr::OnAddDamageProperty_USER(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_AddDamage_Property;
	msg.m_pad0 = 0;
	msg.m_statusID = in_Par1;
	msg.m_amount = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ED6C9
// FUNCTION: fn_18863
bool CItemRandomOptMgr::OnSubDamageProperty_USER(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_SubDamage_Property;
	msg.m_pad0 = 0;
	msg.m_statusID = in_Par1;
	msg.m_amount = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006EC841
// FUNCTION: fn_18824
bool CItemRandomOptMgr::OnAddDamageProperty_TARGET(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_AddDamage_Property;
	msg.m_pad0 = 1;
	msg.m_statusID = in_Par1;
	msg.m_amount = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ED65F
// FUNCTION: fn_18862
bool CItemRandomOptMgr::OnSubDamageProperty_TARGET(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_SubDamage_Property;
	msg.m_pad0 = 1;
	msg.m_statusID = in_Par1;
	msg.m_amount = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ECB56
// FUNCTION: fn_18832
bool CItemRandomOptMgr::OnAddMDamageProperty_USER(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_AddMDamage_Property;
	msg.m_pad0 = 0;
	msg.m_statusID = in_Par1;
	msg.m_amount = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ED974
// FUNCTION: fn_18870
bool CItemRandomOptMgr::OnSubMDamageProperty_USER(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_SubMDamage_Property;
	msg.m_pad0 = 0;
	msg.m_statusID = in_Par1;
	msg.m_amount = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ECAEC
// FUNCTION: fn_18831
bool CItemRandomOptMgr::OnAddMDamageProperty_TARGET(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_AddMDamage_Property;
	msg.m_pad0 = 1;
	msg.m_statusID = in_Par1;
	msg.m_amount = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ED90A
// FUNCTION: fn_18869
bool CItemRandomOptMgr::OnSubMDamageProperty_TARGET(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_SubMDamage_Property;
	msg.m_pad0 = 1;
	msg.m_statusID = in_Par1;
	msg.m_amount = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006EC607
// FUNCTION: fn_18818
bool CItemRandomOptMgr::OnAddBodyAttr(unsigned long in_GID, int in_Par1)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_BodyAttribute;
	msg.m_pad0 = in_Par1;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ECDAB
// FUNCTION: fn_18838
bool CItemRandomOptMgr::OnAddRaceTolerace(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_AddRaceTolerace;
	msg.m_pad0 = in_Par1;
	msg.m_statusID = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006EDBC9
// FUNCTION: fn_18876
bool CItemRandomOptMgr::OnSubRaceTolerace(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_SubRaceTolerace;
	msg.m_pad0 = in_Par1;
	msg.m_statusID = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ECCED
// FUNCTION: fn_18836
bool CItemRandomOptMgr::OnAddRaceDamage(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_RaceAddDamage;
	msg.m_pad0 = in_Par1;
	msg.m_statusID = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006EDB0B
// FUNCTION: fn_18874
bool CItemRandomOptMgr::OnSubRaceDamage(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_RaceSubDamage;
	msg.m_pad0 = in_Par1;
	msg.m_statusID = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ECD4C
// FUNCTION: fn_18837
bool CItemRandomOptMgr::OnAddRaceMDamage(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_AddMdamage_Race;
	msg.m_pad0 = in_Par1;
	msg.m_statusID = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006EDB6A
// FUNCTION: fn_18875
bool CItemRandomOptMgr::OnSubRaceMDamage(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_SubMdamage_Race;
	msg.m_pad0 = in_Par1;
	msg.m_statusID = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ECC8E
// FUNCTION: fn_18835
bool CItemRandomOptMgr::OnAddRaceCriPercent(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_AddCRIPercent_Race;
	msg.m_pad0 = in_Par1;
	msg.m_statusID = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006EDAAC
// FUNCTION: fn_18873
bool CItemRandomOptMgr::OnSubRaceCriPercent(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_SubCRIPercent_Race;
	msg.m_pad0 = in_Par1;
	msg.m_statusID = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ED301
// FUNCTION: fn_18853
bool CItemRandomOptMgr::OnSetIgnoreDefRacePercent(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_SetIgnoreDefRace_Percent;
	msg.m_pad0 = in_Par1;
	msg.m_statusID = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ED185
// FUNCTION: fn_18849
bool CItemRandomOptMgr::OnResetIgnoreDefRacePercent(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_ResetIgnoreDefRace_Percent;
	msg.m_pad0 = in_Par1;
	msg.m_statusID = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ED3BF
// FUNCTION: fn_18855
bool CItemRandomOptMgr::OnSetIgnoreMDefRacePercent(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_SetIgnoreMdefRace;
	msg.m_pad0 = in_Par1;
	msg.m_statusID = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ED243
// FUNCTION: fn_18851
bool CItemRandomOptMgr::OnResetIgnoreMDefRacePercent(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_ResetIgnoreMdefRace;
	msg.m_pad0 = in_Par1;
	msg.m_statusID = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006EC6B2
// FUNCTION: fn_18820
bool CItemRandomOptMgr::OnAddClassDamage_TARGET(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_ClassAddDamage;
	msg.m_pad0 = in_Par1;
	msg.m_statusID = VAR_EXP;
	msg.m_amount = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ED4D0
// FUNCTION: fn_18858
bool CItemRandomOptMgr::OnSubClassDamage_TARGET(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_ClassSubDamage;
	msg.m_pad0 = in_Par1;
	msg.m_statusID = VAR_EXP;
	msg.m_amount = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006EC71C
// FUNCTION: fn_18821
bool CItemRandomOptMgr::OnAddClassDamage_USER(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_ClassAddDamage;
	msg.m_pad0 = in_Par1;
	msg.m_statusID = VAR_SPEED;
	msg.m_amount = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ED53A
// FUNCTION: fn_18859
bool CItemRandomOptMgr::OnSubClassDamage_USER(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_ClassSubDamage;
	msg.m_pad0 = in_Par1;
	msg.m_statusID = VAR_SPEED;
	msg.m_amount = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006EC783
// FUNCTION: fn_18822
bool CItemRandomOptMgr::OnAddClassMDamage(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_AddMdamage_Class;
	msg.m_pad0 = in_Par1;
	msg.m_statusID = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ED5A1
// FUNCTION: fn_18860
bool CItemRandomOptMgr::OnSubClassMDamage(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_SubMdamage_Class;
	msg.m_pad0 = in_Par1;
	msg.m_statusID = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ED2A2
// FUNCTION: fn_18852
bool CItemRandomOptMgr::OnSetIgnoreDefClassPercent(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_SetIgnoreDefClass_Percent;
	msg.m_pad0 = in_Par1;
	msg.m_statusID = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ED126
// FUNCTION: fn_18848
bool CItemRandomOptMgr::OnResetIgnoreDefClassPercent(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_ResetIgnoreDefClass_Percent;
	msg.m_pad0 = in_Par1;
	msg.m_statusID = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ED360
// FUNCTION: fn_18854
bool CItemRandomOptMgr::OnSetIgnoreMDefClassPercent(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_SetIgnoreMdefClass;
	msg.m_pad0 = in_Par1;
	msg.m_statusID = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ED1E4
// FUNCTION: fn_18850
bool CItemRandomOptMgr::OnResetIgnoreMDefClassPercent(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_ResetIgnoreMdefClass;
	msg.m_pad0 = in_Par1;
	msg.m_statusID = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006EC912
// FUNCTION: fn_18826
bool CItemRandomOptMgr::OnAddDamageSizeTARGET(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_AddDamage_Size;
	msg.m_pad0 = 1;
	msg.m_statusID = in_Par1;
	msg.m_amount = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ED730
// FUNCTION: fn_18864
bool CItemRandomOptMgr::OnSubDamageSizeTARGET(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_SubDamage_Size;
	msg.m_pad0 = 1;
	msg.m_statusID = in_Par1;
	msg.m_amount = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006EC97C
// FUNCTION: fn_18827
bool CItemRandomOptMgr::OnAddDamageSizeUSER(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_AddDamage_Size;
	msg.m_pad0 = 0;
	msg.m_statusID = in_Par1;
	msg.m_amount = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ED79A
// FUNCTION: fn_18865
bool CItemRandomOptMgr::OnSubDamageSizeUSER(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_SubDamage_Size;
	msg.m_pad0 = 0;
	msg.m_statusID = in_Par1;
	msg.m_amount = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ECBBD
// FUNCTION: fn_18833
bool CItemRandomOptMgr::OnAddMDamageSizeTARGET(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_AddMDamage_Size;
	msg.m_pad0 = 1;
	msg.m_statusID = in_Par1;
	msg.m_amount = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ED9DB
// FUNCTION: fn_18871
bool CItemRandomOptMgr::OnSubMDamageSizeTARGET(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_SubMDamage_Size;
	msg.m_pad0 = 1;
	msg.m_statusID = in_Par1;
	msg.m_amount = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ECC27
// FUNCTION: fn_18834
bool CItemRandomOptMgr::OnAddMDamageSizeUSER(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_AddMDamage_Size;
	msg.m_pad0 = 0;
	msg.m_statusID = in_Par1;
	msg.m_amount = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006EDA45
// FUNCTION: fn_18872
bool CItemRandomOptMgr::OnSubMDamageSizeUSER(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_SubMDamage_Size;
	msg.m_pad0 = 0;
	msg.m_statusID = in_Par1;
	msg.m_amount = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ED0D1
// FUNCTION: fn_18847
bool CItemRandomOptMgr::OnPerfectDamage(unsigned long in_GID, int in_Par1)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_PerfectDamage;
	msg.m_pad0 = in_Par1;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006EC7E2
// FUNCTION: fn_18823
bool CItemRandomOptMgr::OnAddDamageCri(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_AddDamage_CRI;
	msg.m_pad0 = in_Par1;
	msg.m_statusID = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ED600
// FUNCTION: fn_18861
bool CItemRandomOptMgr::OnSubDamageCri(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_SubDamage_CRI;
	msg.m_pad0 = in_Par1;
	msg.m_statusID = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ECE69
// FUNCTION: fn_18840
bool CItemRandomOptMgr::OnAddRangeAttackDamage(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_AddRangeAttackDamage;
	msg.m_pad0 = in_Par1;
	msg.m_statusID = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006EDC87
// FUNCTION: fn_18878
bool CItemRandomOptMgr::OnSubRangeAttackDamage(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_SubRangeAttackDamage;
	msg.m_pad0 = in_Par1;
	msg.m_statusID = in_Par2;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ECA97
// FUNCTION: fn_18830
bool CItemRandomOptMgr::OnAddHealValue(unsigned long in_GID, int in_Par1)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_AddHealValue;
	msg.m_pad0 = in_Par1;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ED8B5
// FUNCTION: fn_18868
bool CItemRandomOptMgr::OnSubHealValue(unsigned long in_GID, int in_Par1)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_SubHealValue;
	msg.m_pad0 = in_Par1;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ECA42
// FUNCTION: fn_18829
bool CItemRandomOptMgr::OnAddHealModifyPercent(unsigned long in_GID, int in_Par1)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_AddHealModifyPercent;
	msg.m_pad0 = in_Par1;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ED860
// FUNCTION: fn_18867
bool CItemRandomOptMgr::OnSubHealModifyPercent(unsigned long in_GID, int in_Par1)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_SubHealModifyPercent;
	msg.m_pad0 = in_Par1;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ECF7C
// FUNCTION: fn_18843
bool CItemRandomOptMgr::OnAddSpellCastTime(unsigned long in_GID, int in_Par1)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_AddSpellCastTime;
	msg.m_pad0 = in_Par1;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006EDD9A
// FUNCTION: fn_18881
bool CItemRandomOptMgr::OnSubSpellCastTime(unsigned long in_GID, int in_Par1)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_SubSpellCastTime;
	msg.m_pad0 = in_Par1;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ECFD1
// FUNCTION: fn_18844
bool CItemRandomOptMgr::OnAddSpellDelayTime(unsigned long in_GID, int in_Par1)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_AddSpellDelay;
	msg.m_pad0 = in_Par1;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006EDDEF
// FUNCTION: fn_18882
bool CItemRandomOptMgr::OnSubSpellDelayTime(unsigned long in_GID, int in_Par1)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_SubSpellDelay;
	msg.m_pad0 = in_Par1;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ECEC8
// FUNCTION: fn_18841
bool CItemRandomOptMgr::OnAddSPConsumption(unsigned long in_GID, int in_Par1)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_AddSPconsumption;
	msg.m_pad0 = in_Par1;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006EDCE6
// FUNCTION: fn_18879
bool CItemRandomOptMgr::OnSubSPConsumption(unsigned long in_GID, int in_Par1)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_SubSPconsumption;
	msg.m_pad0 = in_Par1;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006EC9E3
// FUNCTION: fn_18828
bool CItemRandomOptMgr::OnAddHPDrain(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_AddHPdrain;
	msg.m_pad0 = in_Par2;
	msg.m_statusID = in_Par1;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ED801
// FUNCTION: fn_18866
bool CItemRandomOptMgr::OnSubHPDrain(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_SubHPdrain;
	msg.m_pad0 = in_Par2;
	msg.m_statusID = in_Par1;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ECF1D
// FUNCTION: fn_18842
bool CItemRandomOptMgr::OnAddSPDrain(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_AddSPdrain;
	msg.m_pad0 = in_Par2;
	msg.m_statusID = in_Par1;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006EDD3B
// FUNCTION: fn_18880
bool CItemRandomOptMgr::OnSubSPDrain(unsigned long in_GID, int in_Par1, int in_Par2)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_SubSPdrain;
	msg.m_pad0 = in_Par2;
	msg.m_statusID = in_Par1;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ED026
// FUNCTION: fn_18845
bool CItemRandomOptMgr::OnAddWeaponAttr(unsigned long in_GID, int in_Par1)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_WeaponAttribute;
	msg.m_pad0 = in_Par1;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006EDE44
// FUNCTION: fn_18883
bool CItemRandomOptMgr::OnSubWeaponAttr(unsigned long in_GID, int in_Par1)  // in_Par1 is not used: the weapon goes back to property 0
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_WeaponAttribute;
	msg.m_pad0 = 0;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ED07B
// FUNCTION: fn_18846
bool CItemRandomOptMgr::OnAddWeaponIndestructible(unsigned long in_GID)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_IndestructibleWeapon;
	msg.m_pad0 = 1;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006EDE97
// FUNCTION: fn_18884
bool CItemRandomOptMgr::OnSubWeaponIndestructible(unsigned long in_GID)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_IndestructibleWeapon;
	msg.m_pad0 = 0;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006EC65C
// FUNCTION: fn_18819
bool CItemRandomOptMgr::OnAddBodyIndestructible(unsigned long in_GID)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_IndestructibleArmor;
	msg.m_pad0 = 1;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}

// OFFSET: 0x006ED47D
// FUNCTION: fn_18857
bool CItemRandomOptMgr::OnSubBodyIndestructible(unsigned long in_GID)
{
	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(in_GID);
	if (player == NULL)
		return false;
	CITZMsg msg;
	msg.m_command = SF_IndestructibleArmor;
	msg.m_pad0 = 0;
	player->OnMsgFromItemServer(player->GetAccountID(), &msg);
	return true;
}
