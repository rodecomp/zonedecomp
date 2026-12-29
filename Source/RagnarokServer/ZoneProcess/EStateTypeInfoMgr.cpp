// EStateTypeInfoMgr: makes every effect state (Create: one `new` per state, by ID and by
// name), reads their flags from EFSTconfig.lua and their scripts from Buffspecial.sc's compiled buff.bin, and passes
// the actor's state changes on to the state by ID. The state classes are declared in the EStateTypeInfo*.h headers
// (EStateTypeInfoAll.h); this unit keeps their constructors, deleting destructors and vftables.
#include "EStateTypeInfoMgr.h"
#include "EStateTypeInfoAll.h"
#include "EfstScriptEventHandler.h"
#include "ScriptFileName.h"
#include "NCriticalErrorLog.h"
#include "NLuaMonsterAIMgr.h"
#include "ZoneEnums.h"
#include <new>
#include <set>
#include <stdlib.h>
#include <windows.h>
#include "Actor.h"
#include "NPC.h"
#include "AegisChanges.h"
#include "ScriptFunc.h"
// OFFSET: 0x0043E799
// FUNCTION: fn_01970
bool ESTATE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	return true;
}

// OFFSET: 0x0043F0A4
// FUNCTION: fn_01996
bool ESTATE::ResetCheckup(CActor* in_cpActor, int in_Val, EFFECTIVE_INFO* in_pInfo)
{
	return true;
}

// OFFSET: 0x005FCEAF
// FUNCTION: fn_12168
bool ESTATE::IsResetPretendDead() const
{
	if (m_isIgnorePretendDead == true)
		return false;
	return m_isResetDead;
}

// out of line: the children's deleting destructors store their own vftable and call it (with an EH frame)

EStateTypeInfoMgr* EStateTypeInfoMgr::m_cpSelf;

// EFSTconfig.lua's flag names, in the order LoadConfigFile reads them
const char* BooleanVarNameTbl[13] = {
	"ResetDead",
	"ResetDispel",
	"Save",
	"Send",
	"IgnorePretendDead",
	"DeBuff",
	"ResetCLEARANCE",
	"ActorAppearance",
	"SendMultiCast",
	"backward compatibility send",
	"ResetMADOGEAR",
	"EfstForAID",  // ASB6 0x57a790: only its type is checked
	"ResetMapMove",
};

// OFFSET: 0x005C5E52
// FUNCTION: fn_10624
EStateTypeInfoMgr::EStateTypeInfoMgr()
{
	m_bOK = false;
	if (Create() && LoadConfigFile())
		m_bOK = true;
}

// OFFSET: 0x005D2898
// FUNCTION: fn_11279
EStateTypeInfoMgr::~EStateTypeInfoMgr()
{
	Destroy();
}

// OFFSET: 0x005FC747
// FUNCTION: fn_12152
void EStateTypeInfoMgr::Destroy()
{
	for (std::map<int, ESTATE*>::iterator iter = m_EStateMap.begin(); iter != m_EStateMap.end(); ++iter)
	{
		if (iter->second != NULL)
			delete iter->second;
	}
	m_EStateMap.clear();
	m_EStateNameMap.clear();
}

// OFFSET: 0x005FCFA8
// FUNCTION: fn_12174
bool EStateTypeInfoMgr::LoadConfigFile()
{
	NLuaState luaState;
	if (!luaState.isOK())
	{
		MessageBoxA(NULL, "state new fail", "EStateTypeInfoMgr", MB_OK);
		return false;
	}

	if (luaL_loadfile(luaState, "EFSTconfig.lua") != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "EStateTypeInfoMgr", MB_OK);
		return false;
	}
	if (lua_pcall(luaState, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "EStateTypeInfoMgr", MB_OK);
		return false;
	}

	for (std::map<int, ESTATE*>::iterator iter = m_EStateMap.begin(); iter != m_EStateMap.end(); ++iter)
	{
		ESTATE* state = iter->second;
		lua_getglobal(luaState, state->GetName().c_str());
		if (lua_type(luaState, -1) == LUA_TTABLE)
		{
			for (unsigned int i = 0; i < 13; ++i)
			{
				lua_pushstring(luaState, BooleanVarNameTbl[i]);
				lua_gettable(luaState, -2);
				if (lua_type(luaState, -1) == LUA_TBOOLEAN)
				{
					int value = lua_toboolean(luaState, -1);
					switch (i)
					{
					case 0:
						// ResetDead also sets ResetMADOGEAR unless the table names it
						lua_pop(luaState, 1);
						lua_pushstring(luaState, "ResetMADOGEAR");
						lua_gettable(luaState, -2);
						if (lua_type(luaState, -1) == LUA_TNIL)
							state->m_isResetMADOGEAR = (value != 0);
						state->m_isResetDead = (value != 0);
						break;
					case 1: state->m_isResetDispel = (value != 0); break;
					case 2: state->m_isSave = (value != 0); break;
					case 3: state->m_isSend = (value != 0); break;
					case 4: state->m_isIgnorePretendDead = (value != 0); break;
					case 5: state->m_isDeBuff = (value != 0); break;
					case 6: state->m_isResetCLEARANCE = (value != 0); break;
					case 7: state->m_isActorAppearance = (value != 0); break;
					case 8: state->m_isSendMultiCast = (value != 0); break;
					case 9: state->m_isBackwardCompatibilitySend = (value != 0); break;
					case 10: state->m_isResetMADOGEAR = (value != 0); break;
					case 12: state->m_isResetMapMove = (value != 0); break;
					}
				}
				else if (lua_type(luaState, -1) != LUA_TNIL)
				{
					std::string msg = state->GetName() + std::string("'s ") + std::string(BooleanVarNameTbl[i]);
					MessageBoxA(NULL, msg.c_str(), "EStateTypeInfoMgr-LoadConfigFile", MB_OK);
					return false;
				}
				lua_pop(luaState, 1);
			}
		}
		lua_pop(luaState, 1);
	}
	return true;
}

// one state: made, then listed by ID and by name
#define ADD_ESTATE(CLASS, ID, NAME) \
	{ \
		state = new(std::nothrow) CLASS(); \
		if (state == NULL) \
			return false; \
		m_EStateMap[ID] = state; \
		std::string name(NAME); \
		m_EStateNameMap[name] = state; \
	}

// OFFSET: 0x005DC894
// FUNCTION: fn_12149
bool EStateTypeInfoMgr::Create()
{
	ESTATE* state;
#include "EStateListAsb7.inl"
	return true;
}

#undef ADD_ESTATE

// OFFSET: 0x005FC6C5
// FUNCTION: fn_12150
bool EStateTypeInfoMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new(std::nothrow) EStateTypeInfoMgr();
	if (m_cpSelf == NULL)
		return false;
	if (m_cpSelf->m_bOK == false)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

void EStateTypeInfoMgr::DestoryInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x00415AC8
// FUNCTION: fn_00742
ESTATE* EStateTypeInfoMgr::GetPtr(const int in_EfstID)
{
	std::map<int, ESTATE*>::iterator iter = m_EStateMap.find(in_EfstID);
	if (iter != m_EStateMap.end())
		return iter->second;
	return NULL;
}

// OFFSET: 0x005FCDD7
// FUNCTION: fn_12165
ESTATE* EStateTypeInfoMgr::GetPtr(const char* in_Name)
{
	std::map<std::string, ESTATE*>::iterator iter = m_EStateNameMap.find(in_Name);
	if (iter != m_EStateNameMap.end())
	{
		return iter->second;
	}
	return NULL;
}

// OFFSET: 0x005FD566
// FUNCTION: fn_12182
void EStateTypeInfoMgr::SetComplete(const int in_EfstID, CActor* in_cpActor, const int in_Time, const int in_Val1, const int in_Val2, const int in_Val3)
{
	std::map<int, ESTATE*>::iterator iter = m_EStateMap.find(in_EfstID);
	if (iter == m_EStateMap.end())
		return;
	iter->second->SetComplete(in_cpActor, in_Time, in_Val1, in_Val2, in_Val3);
}

// OFFSET: 0x005FD522
// FUNCTION: fn_12181
bool EStateTypeInfoMgr::SetCheckup(const int in_EfstID, CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_Val3)
{
	std::map<int, ESTATE*>::iterator iter = m_EStateMap.find(in_EfstID);
	if (iter != m_EStateMap.end())
		return iter->second->SetCheckup(in_cpActor, io_Time, io_Val1, io_Val2, io_Val3);
	return true;
}

// OFFSET: 0x005FD41D
// FUNCTION: fn_12178
void EStateTypeInfoMgr::ResetComplete(const int in_EfstID, CActor* in_cpActor, const int in_Val1, const int in_Val2, const int in_Val3)
{
	std::map<int, ESTATE*>::iterator iter = m_EStateMap.find(in_EfstID);
	if (iter == m_EStateMap.end())
		return;
	iter->second->ResetComplete(in_cpActor, in_Val1, in_Val2, in_Val3);
}

// OFFSET: 0x005FD3DF
// FUNCTION: fn_12177
bool EStateTypeInfoMgr::ResetCheckup(const int in_EfstID, CActor* in_cpActor, const int in_Val, EFFECTIVE_INFO* in_pInfo)
{
	std::map<int, ESTATE*>::iterator iter = m_EStateMap.find(in_EfstID);
	if (iter != m_EStateMap.end())
		return iter->second->ResetCheckup(in_cpActor, in_Val, in_pInfo);
	return true;
}

// OFFSET: 0x005FD3A8
// FUNCTION: fn_12176
void EStateTypeInfoMgr::Process(const int in_EfstID, CActor* in_cpActor, EFFECTIVE_INFO* in_pInfo)
{
	std::map<int, ESTATE*>::iterator iter = m_EStateMap.find(in_EfstID);
	if (iter == m_EStateMap.end())
		return;
	iter->second->Process(in_cpActor, in_pInfo);
}

// Buffspecial.sc's scanner: `buff "EFST_NAME"` picks the state (it must be an ESTATE_SCRIPT), each event label
// records where its code starts
class ESTATE_SCRIPT_SCANNER : public CInterpretHandler
{
public:
	// OFFSET: 0x005C22FF
	// FUNCTION: fn_10434
	ESTATE_SCRIPT_SCANNER()
	{
		m_bError = false;
		m_cpCurState = NULL;
		m_interpreter.RegisterHandler(this);
	}

	virtual bool OnFunc(int func, ParmQ& parm, TokenData& ret);
	// FOLDED: fn_01372
	virtual void OnError(const char* str) {}
	bool FindState(const char* in_Name);
	bool Scan(CBinBuf* in_pBinBuf);

	bool m_bError;
	CInterpreter m_interpreter;
	ESTATE_SCRIPT* m_cpCurState;
};

// OFFSET: 0x005FC78D
// FUNCTION: fn_12153
bool ESTATE_SCRIPT_SCANNER::FindState(const char* in_Name)
{
	ESTATE* state = EStateTypeInfoMgr::GetObj()->GetPtr(in_Name);
	if (state != NULL && state->IsExistScript() == true)
	{
		m_cpCurState = static_cast<ESTATE_SCRIPT*>(state);
		return true;
	}
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\estatetypeinfomgr.cpp", 2417, "Buffspecial.sc  ... or...???  Not Matching buff %s", in_Name);
	MessageBoxA(NULL, (std::string("Buffspecial.sc  ... or...???  Not Matching buff") + std::string(in_Name)).c_str(), "Check!!!", MB_OK);
	exit(0);
}

// OFFSET: 0x005FD334
// FUNCTION: fn_12175
bool ESTATE_SCRIPT_SCANNER::OnFunc(int func, ParmQ& parm, TokenData& ret)
{
	switch (func)
	{
	case SF_event:
		if (parm.size() != 1 || m_cpCurState == NULL)
			return false;
		m_cpCurState->AddEvent(parm[0].GetNum(), m_interpreter.GetCurPos());
		break;
	case SF_Buff:
		if (parm.size() != 1)
			return false;
		return FindState(parm[0].GetStr());
	}
	return true;
}

// OFFSET: 0x005FD4F5
// FUNCTION: fn_12180
bool ESTATE_SCRIPT_SCANNER::Scan(CBinBuf* in_pBinBuf)
{
	m_interpreter.Scan(in_pBinBuf, 0);
	while (m_interpreter.Proc())
		;
	return m_bError != true;
}

// OFFSET: 0x005FCE5E
// FUNCTION: fn_12167
bool EStateTypeInfoMgr::InitScript()
{
	if (!m_binBuf.Load(GetScriptFileName(SCRIPT_FILE_BUFF_BIN)))
		return false;
	ESTATE_SCRIPT_SCANNER scanner;
	if (!scanner.Scan(&m_binBuf))
		return false;
	return true;
}

// OFFSET: 0x005FCE28
// FUNCTION: fn_12166
unsigned long ESTATE_SCRIPT::GetEventPos(const int in_Event) const
{
	std::map<unsigned long, unsigned long>::const_iterator iter = m_eventMap.find(in_Event);
	if (iter == m_eventMap.end())
		return -1;
	return iter->second;
}

// OFFSET: 0x005FD45A
// FUNCTION: fn_12179
bool EStateTypeInfoMgr::RunScript(const unsigned long in_AID, const int in_Event, const int in_EfstID)
{
	ESTATE* state = GetPtr(in_EfstID);
	if (state == NULL)
		return false;
	if (!state->IsExistScript())
		return false;
	const unsigned long pos = static_cast<ESTATE_SCRIPT*>(state)->GetEventPos(in_Event);
	if (pos == -1)
		return false;
	CEfstScriptEventHandler handler;
	handler.Set(in_AID, (in_EfstID & 0xFFFFFF) + 0x2000000);
	if (!handler.Run(&m_binBuf, pos))
		return false;
	handler.Proc(true);
	return true;
}

// OFFSET: 0x005FC885
// FUNCTION: fn_12162
int EStateTypeInfoMgr::GetEStateID(const char* in_Name)
{
	ESTATE* state = GetPtr(in_Name);
	if (state == NULL)
		return -1;
	return state->GetID();
}

namespace
{
// the states whose infinite time (9999) is saved with the character
std::set<int> GetInfinityTimeEfstSaveTbl()
{
	std::set<int> tbl;
	tbl.insert(EFST_MAXIMIZE);
	tbl.insert(EFST_WUGRIDER);
	tbl.insert(EFST_BANDING);
	tbl.insert(EFST_REPRODUCE);
	tbl.insert(EFST_SPELLBOOK1);
	tbl.insert(EFST_SPELLBOOK2);
	tbl.insert(EFST_SPELLBOOK3);
	tbl.insert(EFST_SPELLBOOK4);
	tbl.insert(EFST_SPELLBOOK5);
	tbl.insert(EFST_SPELLBOOK6);
	tbl.insert(EFST_SPELLBOOK7);
	tbl.insert(EFST_EL_WAIT);
	tbl.insert(EFST_EL_PASSIVE);
	tbl.insert(EFST_EL_DEFENSIVE);
	tbl.insert(EFST_EL_OFFENSIVE);
	tbl.insert(EFST_STYLE_CHANGE);
	tbl.insert(EFST_ONAIR);
	tbl.insert(EFST_MACRO_PERMIT);
	tbl.insert(EFST_SAVEPOSITION);
	tbl.insert(1148);
	tbl.insert(EFST_ALL_RIDING);
	tbl.insert(EFST_OVERHEAT_LIMITPOINT);
	tbl.insert(EFST_OVERHEAT);
	tbl.insert(EFST_ON_PUSH_CART);
	tbl.insert(824);
	tbl.erase(EFST_PYROTECHNIC_OPTION);
	tbl.erase(EFST_HEATER_OPTION);
	tbl.erase(EFST_TROPIC_OPTION);
	tbl.erase(EFST_AQUAPLAY_OPTION);
	tbl.erase(EFST_COOLER_OPTION);
	tbl.erase(EFST_CHILLY_AIR_OPTION);
	tbl.erase(EFST_GUST_OPTION);
	tbl.erase(EFST_BLAST_OPTION);
	tbl.erase(EFST_WILD_STORM_OPTION);
	tbl.erase(EFST_PETROLOGY_OPTION);
	tbl.erase(EFST_CURSED_SOIL_OPTION);
	tbl.erase(EFST_UPHEAVAL_OPTION);
	tbl.erase(EFST_CIRCLE_OF_FIRE_OPTION);
	tbl.erase(EFST_FIRE_CLOAK_OPTION);
	tbl.erase(EFST_WATER_SCREEN_OPTION);
	tbl.erase(EFST_WATER_DROP_OPTION);
	tbl.erase(EFST_WIND_STEP_OPTION);
	tbl.erase(EFST_WIND_CURTAIN_OPTION);
	tbl.erase(EFST_SOLID_SKIN_OPTION);
	tbl.erase(EFST_STONE_SHIELD_OPTION);
	tbl.erase(EFST_TIDAL_WEAPON_OPTION);
	// ASB6 0x5932a3
	tbl.erase(EFST_ITEM_ATKMAX);
	tbl.erase(EFST_ITEM_ATKMIN);
	tbl.erase(EFST_ITEM_MATKMAX);
	tbl.erase(EFST_ITEM_MATKMIN);
	tbl.insert(1043);
	tbl.insert(1038);
	tbl.insert(1039);
	tbl.insert(1040);
	tbl.insert(1053);
	return tbl;
}
}

// OFFSET: 0x005FCF0A
// FUNCTION: fn_12170
bool EStateTypeInfoMgr::IsSaveInfinitTimeEfst(const int in_EfstID) const
{
	static std::set<int> InfinityTimeEfstSaveTbl = GetInfinityTimeEfstSaveTbl();
	return InfinityTimeEfstSaveTbl.find(in_EfstID) != InfinityTimeEfstSaveTbl.end();
}

// OFFSET: 0x005FCEBC
// FUNCTION: fn_12169
bool EStateTypeInfoMgr::IsSave(const unsigned long in_CurTime, const int in_EfstID, const EFFECTIVE_INFO& in_Info)
{
	// EFFECTIVE_INFO's first field is the state's end time (9999: infinite)
	const unsigned long time = in_Info.time;  // 0x5fced1: +0x4 in ASB7
	if (time == 9999 && !IsSaveInfinitTimeEfst(in_EfstID))
		return false;
	ESTATE* state = GetPtr(in_EfstID);
	if (state == NULL || !state->IsSave())
		return false;
	if (in_Info.time != 9999 && in_Info.time <= in_CurTime)
		return false;
	return true;
}

// folded in the base build, bytes read from its twin
// FOLDED: fn_01996
__declspec(noinline) bool CActor::IsExistItem(int, int, bool)
{
	return true;
}

// FOLDED: fn_01996
__declspec(noinline) bool CActor::ConsumeItemByUseSkill(int, int, bool)
{
	return true;
}

// FOLDED: fn_01996
__declspec(noinline) bool CActor::IsRightWeaponItemClass(short, short, short)
{
	return true;
}
