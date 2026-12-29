// CCollection (CCollection.h) and the player's side of it; ASB6 only. Included at the end of CBigMonster.cpp, whose
// MakeFormatString it uses. The messages are Gravity's.
#include "AegisChanges.h"
#include "ExpParameter.h"
#include "CCollection.h"
#include "ITPMgr.h"
#include "NPC.h"
#include "PC.h"
#include "CharacterMgr.h"
#include "ZoneProcessStuff.h"

CCollection* CCollection::m_cpSelf = NULL;

// OFFSET: 0x00593321
// FUNCTION: fn_08554
CCollection::CCollection()
	: m_bOK(false)
{
	m_boxes.clear();
	m_bOK = true;
}

// OFFSET: 0x00593513
// FUNCTION: fn_08560
CCollection::~CCollection()
{
}

namespace
{
bool GetCollectionITID(lua_State* L, std::string in_Name, ITEMID& out_ITID)
{
	const ITEMID ITID = g_itpMgr.GetITID(in_Name.c_str());
	if (0 == ITID)
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("[%s] is not found", in_Name.c_str()).c_str());
		return false;
	}
	out_ITID = ITID;
	return true;
}
}

// 0x53e973: InsertTBL(monster, box, item1, rate1, item2, rate2, item3, rate3)
// OFFSET: 0x00593A5E
// FUNCTION: fn_08574
extern "C" int LuaGlueFunc_LoadCollection(lua_State* L)
{
	if (!lua_isstring(L, -8))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("argment 1 is must string").c_str());
		return 2;
	}
	if (!lua_isstring(L, -7))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("argment 2 is must string").c_str());
		return 2;
	}
	if (!lua_isstring(L, -6))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("argment 3 is must string").c_str());
		return 2;
	}
	if (!lua_isnumber(L, -5))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("argment 4 is must number").c_str());
		return 2;
	}
	if (!lua_isstring(L, -4))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("argment 5 is must string").c_str());
		return 2;
	}
	if (!lua_isnumber(L, -3))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("argment 6 is must number").c_str());
		return 2;
	}
	if (!lua_isstring(L, -2))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("argment 7 is must string").c_str());
		return 2;
	}
	if (!lua_isnumber(L, -1))
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("argment 8 is must number").c_str());
		return 2;
	}

	const int rate3 = (int)lua_tointeger(L, -1);
	const std::string item3 = lua_tostring(L, -2);
	const int rate2 = (int)lua_tointeger(L, -3);
	const std::string item2 = lua_tostring(L, -4);
	const int rate1 = (int)lua_tointeger(L, -5);
	const std::string item1 = lua_tostring(L, -6);
	const std::string box = lua_tostring(L, -7);
	const std::string monster = lua_tostring(L, -8);

	ITEMID boxITID = 0;
	ITEMID ITID1 = 0;
	ITEMID ITID2 = 0;
	ITEMID ITID3 = 0;
	if (GetCollectionITID(L, box, boxITID) == false)
		return 2;
	if (GetCollectionITID(L, item1, ITID1) == false)
		return 2;
	if (GetCollectionITID(L, item2, ITID2) == false)
		return 2;
	if (GetCollectionITID(L, item3, ITID3) == false)
		return 2;

	const int job = g_monParameter.GetJobID(monster.c_str());
	if (job == -1)
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("Invalid monster name -> [%s] is not found", monster.c_str()).c_str());
		return 2;
	}
	if (InstanceCCollection()->InsertTBL(boxITID, job, ITID1, rate1, ITID2, rate2, ITID3, rate3) == false)
	{
		lua_pushboolean(L, false);
		lua_pushstring(L, MakeFormatString("fail InsertTBL()").c_str());
		return 2;
	}

	lua_pushboolean(L, true);
	lua_pushstring(L, MakeFormatString("good").c_str());
	return 2;
}

// 0x53ef61
// OFFSET: 0x005935F9
// FUNCTION: fn_08563
bool CCollection::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CCollection();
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

// OFFSET: 0x0059366E
// FUNCTION: fn_08564
void CCollection::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// 0x53eff3
// OFFSET: 0x005937FD
// FUNCTION: fn_08569
bool CCollection::LoadLuaFile()
{
	NLuaState luaState;
	if (!luaState.isOK())
		return false;

	luaL_openlibs(luaState);
	lua_register(luaState, "InsertTBL", ::LuaGlueFunc_LoadCollection);

	if (luaL_loadfile(luaState, "Collection.lua") != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "Failed LoadLuaFile -> luaL_loadfile(LuaState, Collection.lua", MB_OK);
		return false;
	}
	if (lua_pcall(luaState, 0, 0, 0) != 0)
	{
		MessageBoxA(NULL, lua_tostring(luaState, -1), "failed lua_pcall(LuaState, 0, 0, 0)", MB_OK);
		return false;
	}

	lua_getglobal(luaState, "main");
	if (lua_pcall(luaState, 0, 2, 0) != 0)
	{
		MessageBoxA(NULL, "Failed LoadLuaFile -> lua_pcall(LuaState,0,1,0)", "Collection.lua", MB_OK);
		return false;
	}
	if (!lua_isstring(luaState, -1))
	{
		MessageBoxA(NULL, "Failed LoadLuaFile -> second return value is not string...", "Collection.lua", MB_OK);
		return false;
	}
	if (!lua_toboolean(luaState, -2))
	{
		std::string msg = lua_tostring(luaState, -1);
		MessageBoxA(NULL, msg.c_str(), "Collection.lua", MB_OK);
		return false;
	}

	return true;
}

// 0x53f143: false when the box is there already
// OFFSET: 0x005936F5
// FUNCTION: fn_08567
bool CCollection::InsertTBL(ITEMID in_BoxITID, int in_Job, ITEMID in_ITID1, int in_Rate1, ITEMID in_ITID2,
	int in_Rate2, ITEMID in_ITID3, int in_Rate3)
{
	return m_boxes.insert(std::map<int, Box>::value_type(in_BoxITID, Box(in_Job, in_ITID1, in_Rate1, in_ITID2, in_Rate2, in_ITID3, in_Rate3))).second;
}

// 0x53f2b9
bool CCollection::IsBox(ITEMID in_ITID)
{
	const std::map<int, Box>::iterator iter = m_boxes.find(in_ITID);
	if (iter == m_boxes.end())
		return false;
	return true;
}

// 0x53f2de
// OFFSET: 0x00593693
// FUNCTION: fn_08565
const CCollection::Box* CCollection::Find(ITEMID in_ITID) const
{
	const std::map<int, Box>::const_iterator iter = m_boxes.find(in_ITID);
	if (iter == m_boxes.end())
		return NULL;
	return &iter->second;
}

// 0x53f32f
// OFFSET: 0x005936C0
// FUNCTION: fn_08566
int CCollection::GetMaxItemCount(ITEMID in_ITID)
{
	const std::map<int, Box>::iterator iter = m_boxes.find(in_ITID);
	if (iter == m_boxes.end())
		return 0;
	return (int)iter->second.items.size();
}

// 0x4515de: one roll of 1 to 100; the player gets the items before the first one whose rate is below it
int CCollection::Box::GetItemCount() const
{
	const int roll = GetServerRandom(0, 20000) % 100 + 1;
	const int count = (int)items.size();
	for (int i = 0; i < count; i++)
	{
		if (roll > rates[i])
			return i;
	}
	return count;
}

// 0x451098 (the names of these three are ours, after StartCapture and TryCaptureMonster)
// OFFSET: 0x004A0599
// FUNCTION: fn_04358
bool CPC::StartCollection(ITEMID in_ITID)
{
	if (!IsItPossible(MAPPROPERTY_TAMINGMONSTER))
	{
		SendZCMsg(0xd98);
		return false;
	}
	m_collectionItemList.clear();
	m_collectionItemList.push_back(in_ITID);
	struct { short PacketType; } packet;
	packet.PacketType = HEADER_ZC_START_COLLECTION;
	Send(sizeof(packet), (char*)&packet);
	return true;
}

// 0x4510d2: the player picked a monster (packet 0x8b5)
void CPC::TryCollection(unsigned long in_AID)
{
	if (m_collectionItemList.empty())
		return;
	const ITEMID boxITID = (ITEMID)m_collectionItemList.front();
	m_collectionItemList.pop_front();

	bool success = false;
	CCharacter* target = CCharacterMgr::GetObj()->FastFindCharacter(in_AID);
	if (target != NULL && target->GetType() == NPC_MOB_TYPE)
	{
		CNPC* npc = (CNPC*)target;
		const CCollection::Box* box = InstanceCCollection()->Find(boxITID);
		if (box != NULL && box->job == npc->m_characterInfo.job && IsCapturable(npc))
		{
			m_pcClientUpdater.StopMove();
			const int count = box->GetItemCount();
			if (count > 0 && count <= InstanceCCollection()->GetMaxItemCount(boxITID))
			{
				success = true;
				for (int i = 0; i < count; i++)
				{
					if (OnAddItem(box->items[i], 10, 1, 0, false, 2) == NULL)
					{
						if (i == 0)
							success = false;
						break;
					}
				}
			}
		}
	}
	SendTryCollection(success);
	if (success)
		CCharacterMgr::GetObj()->SendMsg(this, target, CM_DISAPPEAR, 0, 0, 0, MSGpar::CVar());  // as TryCaptureMonster
}

// 0x45122d
void CPC::SendTryCollection(bool in_Success)
{
#pragma pack(push, 1)
	struct { short PacketType; bool result; } packet;
#pragma pack(pop)
	packet.PacketType = HEADER_ZC_TRYCOLLECTION;
	packet.result = in_Success;
	Send(sizeof(packet), (char*)&packet);
}
