// CNewPoisonItemInfo (NewPoisonItemInfo.cpp, base build PDB): the Guillotine Cross's new poisons, read from
// NewPoisonItemInfo.lua by its constructor: the success percent and the number made by level (10 levels), the poison
// made at each level and its materials, the weapons that carry a poison with their effect states, the poison buffs'
// delays and the skills Magic Mushroom picks from. A singleton (made by ZsvrStartup1st). Members at their PDB offsets.
#pragma once
#include <list>
#include <map>
#include <vector>

class CActor;
struct lua_State;

class CNewPoisonItemInfo
{
public:
	struct NEWPOISON_MATERIAL
	{
		unsigned int ITID;
		short num; // base: read with movsx everywhere
	};
	const std::list<NEWPOISON_MATERIAL>* GetNewPoisonMaterial(int in_ITID) const;
	int GetMakableNewPoisonByLevel(int in_Level);
	int GetMakeSuccessPercentByLevel(int in_Level);
	int GetMakableNewPoisonMinCount(int in_Level);
	int GetMakableNewPoisonMaxCount(int in_Level);
	int GetMagicMushroomRandomSKID();
	bool IsApplyPosion(CActor* in_cpActor) const;
	int GetDealyTime(int in_EStateID) const;
	int GetEFSTid(int in_ITID) const;
	static bool CreateInstance();
	static void DestroyInstance();
	static CNewPoisonItemInfo* GetObj() { return m_cpSelf; }
private:
	CNewPoisonItemInfo();
	virtual ~CNewPoisonItemInfo();
	bool Init();
	bool Load_KeyValue(lua_State* L, const char* in_Key, std::vector<short>* out_Values);
	bool Load_MakeSuccessPercent(lua_State* L);
	bool Load_MakeMinCount(lua_State* L);
	bool Load_MakeMaxCount(lua_State* L);
	bool Load_MakableItem(lua_State* L);
	bool Load_Materials(lua_State* L);
	bool Load_PoisoningWeaponList(lua_State* L);
	bool Load_BuffDelayTimeList(lua_State* L);
	bool Load_MagicMushroomRandomSkillList(lua_State* L);

	// --- pcjob44 additions ---
	friend class CPC;  // CPC::GC_POISONINGWEAPON lists the poisons it carries (PC3rd1_sun.cpp)
	// --- end pcjob44 additions ---

	static CNewPoisonItemInfo* m_cpSelf;

	std::vector<short> m_makeSuccessPercent;  // +0x4: by level 1 to 10
	std::vector<short> m_makeMinCount;  // +0x14
	std::vector<short> m_makeMaxCount;  // +0x24
	std::map<int, int> m_makableItem;  // +0x34: the poison made at each level
	std::vector<unsigned short> m_magicMushroomSkill;  // +0x44
	std::map<int, std::list<NEWPOISON_MATERIAL> > m_material;  // +0x54: by poison
	std::map<int, int> m_poisoningWeapon;  // +0x64: poison item to its effect state
	std::map<int, int> m_buffDelayTime;  // +0x74: effect state to its delay
	bool m_isOK;  // +0x84
};
