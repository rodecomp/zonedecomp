// CGenetic3rd2SkillDataMgr: the Geneticist's recipe books (Genetic3rd2SkillDataMgr.cpp, base build PDB): the mix
// cooking, bomb and pharmacy recipes and the mix cooking compensation memo (the items a failed mix cooking may give),
// read from Genetic3rd2SkillData.lua's main(). Members as the PDB declares them; a singleton made by the zone's
// startup (ZsvrStartup2st).
#pragma once
#include <map>
#include <string>
#include <utility>
#include <vector>

struct lua_State;
extern "C" int Genetic3rd2SkillData_LuaGlueFunc_InsertMixCookingRecipe(lua_State* L);
extern "C" int Genetic3rd2SkillData_LuaGlueFunc_InsertMixCookingCompensationMemo(lua_State* L);
extern "C" int Genetic3rd2SkillData_LuaGlueFunc_InsertBombRecipe(lua_State* L);
extern "C" int Genetic3rd2SkillData_LuaGlueFunc_InsertPharmacyRecipe(lua_State* L);

namespace CGenetic3rd2SkillDataMgrStuff
{
class lcItem
{
public:
	int m_ID;
	int m_Cnt;

public:
	void Set(const int in_ID, const int in_Cnt)
	{
		m_ID = in_ID;
		m_Cnt = in_Cnt;
	}
	lcItem() : m_ID(0), m_Cnt(0) {}
	lcItem(const int in_ID, const int in_Cnt) : m_ID(in_ID), m_Cnt(in_Cnt) {}
	~lcItem() {}
};

class lcRecipe
{
public:
	std::vector<lcItem> m_Materials;
	lcItem m_Product;

public:
	// OFFSET: 0x0059C69D
	// FUNCTION: fn_08829
	lcRecipe(const std::vector<lcItem>& in_Materials, const lcItem& in_Product)
		: m_Materials(in_Materials), m_Product(in_Product)
	{
	}
	~lcRecipe() {}
};

class lcPharmacyRecipe : public lcRecipe
{
public:
	lcItem m_Manual;
	int m_DifficultFactor;

public:
	lcPharmacyRecipe(lcItem in_Manual, std::vector<lcItem> in_Materials, lcItem in_Product, int in_DifficultFactor)
		: lcRecipe(in_Materials, in_Product), m_Manual(in_Manual), m_DifficultFactor(in_DifficultFactor)
	{
	}
	~lcPharmacyRecipe() {}
};

class lcBombRecipe : public lcRecipe
{
public:
	lcItem m_Manual;
	int m_DifficultFactor;

public:
	// OFFSET: 0x0059C617
	// FUNCTION: fn_08827
	lcBombRecipe(lcItem in_Manual, std::vector<lcItem> in_Materials, lcItem in_Product, int in_DifficultFactor)
		: lcRecipe(in_Materials, in_Product), m_Manual(in_Manual), m_DifficultFactor(in_DifficultFactor)
	{
	}

	// OFFSET: 0x0059C86F
	// FUNCTION: fn_08835
	~lcBombRecipe() {}
};

class lcMixCookingRecipe : public lcRecipe
{
public:
	lcItem m_Manual;
	int m_DifficultFactor;

public:
	// FOLDED: fn_08827
	lcMixCookingRecipe(lcItem in_Manual, std::vector<lcItem> in_Materials, lcItem in_Product, int in_DifficultFactor)
		: lcRecipe(in_Materials, in_Product), m_Manual(in_Manual), m_DifficultFactor(in_DifficultFactor)
	{
	}
	~lcMixCookingRecipe() {}
};

class lcMixCookingCompensationItem : public lcItem
{
public:
	int m_PermillRandomFactor;

public:
	bool operator==(const lcMixCookingCompensationItem& in_rhs) { return m_ID == in_rhs.m_ID; }
	lcMixCookingCompensationItem(const int in_ID, const int in_Cnt, const int in_PermillRandomFactor)
		: lcItem(in_ID, in_Cnt), m_PermillRandomFactor(in_PermillRandomFactor)
	{
	}
	~lcMixCookingCompensationItem() {}
};
}

class CGenetic3rd2SkillDataMgr
{
public:
	typedef std::map<int, CGenetic3rd2SkillDataMgrStuff::lcPharmacyRecipe> PHARMACY_BOOK;
	typedef std::map<int, CGenetic3rd2SkillDataMgrStuff::lcBombRecipe> BOMB_BOOK;
	typedef std::map<int, CGenetic3rd2SkillDataMgrStuff::lcMixCookingRecipe> MIXCOOKING_BOOK;
	typedef std::vector<CGenetic3rd2SkillDataMgrStuff::lcMixCookingCompensationItem> MIXCOOKING_COMPENSATION_NOTE;

public:
	std::pair<bool, std::string> InsertPharmacyRecipe(const CGenetic3rd2SkillDataMgrStuff::lcItem& in_Manual,
		const std::vector<CGenetic3rd2SkillDataMgrStuff::lcItem>& in_Materials,
		const CGenetic3rd2SkillDataMgrStuff::lcItem& in_Product, const int in_DifficultFactor);
	const PHARMACY_BOOK& GetPharmacyBook() { return m_PharmacyBook; }

private:
	PHARMACY_BOOK m_PharmacyBook;

public:
	std::pair<bool, std::string> InsertBombRecipe(const CGenetic3rd2SkillDataMgrStuff::lcItem& in_Manual,
		const std::vector<CGenetic3rd2SkillDataMgrStuff::lcItem>& in_Materials,
		const CGenetic3rd2SkillDataMgrStuff::lcItem& in_Product, const int in_DifficultFactor);
	const BOMB_BOOK& GetBombBook() { return m_BombBook; }

private:
	BOMB_BOOK m_BombBook;
	MIXCOOKING_BOOK m_MixCookingBook;
	MIXCOOKING_COMPENSATION_NOTE m_MixCookingCompensationNote;

public:
	const MIXCOOKING_BOOK& GetMixCookingBook() { return m_MixCookingBook; }
	const MIXCOOKING_COMPENSATION_NOTE& GetMixCookingCompensationNote() { return m_MixCookingCompensationNote; }
	std::pair<bool, std::string> InsertMixCookingRecipe(const CGenetic3rd2SkillDataMgrStuff::lcItem& in_Manual,
		const std::vector<CGenetic3rd2SkillDataMgrStuff::lcItem>& in_Materials,
		const CGenetic3rd2SkillDataMgrStuff::lcItem& in_Product, const int in_DifficultFactor);
	std::pair<bool, std::string> InsertMixCookingCompensationMemo(
		const CGenetic3rd2SkillDataMgrStuff::lcMixCookingCompensationItem& in_Item);
	bool isOK() { return m_bOK; }
	static bool CreateInstance();
	static void DestroyInstance();

private:
	CGenetic3rd2SkillDataMgr();
	~CGenetic3rd2SkillDataMgr();
	bool Init();

private:
	friend CGenetic3rd2SkillDataMgr* InstanceCGenetic3rd2SkillDataMgr();
	static CGenetic3rd2SkillDataMgr* m_cpSelf;
	bool m_bOK;
};

// the singleton, as its users read it (an inline friend: LTCG sees a call, not the global, when it picks the
// conventions, so the callee keeps `this` as a parameter)
inline CGenetic3rd2SkillDataMgr* InstanceCGenetic3rd2SkillDataMgr() { return CGenetic3rd2SkillDataMgr::m_cpSelf; }
