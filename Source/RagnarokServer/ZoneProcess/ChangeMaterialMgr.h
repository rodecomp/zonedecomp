// CChangeMaterialMgr (ChangeMaterialMgr.cpp, base build PDB): the recipes of the item material change
// (NPC's "change material"): the products of a list of materials. A singleton made by ZsvrStartup1st; read
// from ChangeMaterial.lua, whose main() calls InsertRecipe once per recipe. Members as the base build declares them.
#pragma once
#include <map>
#include <string>
#include <utility>
#include <vector>
#include "../../common/luautility/nlua.h"
#include "AegisBuilds.h"

extern "C" int ChangeMaterialMgrLuaGlueFunc_InsertRecipe(lua_State* L);

namespace CChangeMaterialMgrStuff
{
class lcItem
{
public:
	int m_ID;
	int m_Cnt;
	bool operator<(const lcItem& in_Other) const { return m_ID < in_Other.m_ID; }
	int GetCount() const { return m_Cnt; }  // name ours
	lcItem() : m_ID(0), m_Cnt(0) {}
	lcItem(const int in_ID, const int in_Cnt) : m_ID(in_ID), m_Cnt(in_Cnt) {}
	~lcItem() {}
};

class lcProduct
{
public:
	int m_ID;
	int m_Cnt;
	int m_Rate;

public:
	lcProduct() : m_ID(0), m_Cnt(0), m_Rate(0) {}
	lcProduct(const int in_ID, const int in_Cnt, const int in_Rate) : m_ID(in_ID), m_Cnt(in_Cnt), m_Rate(in_Rate) {}
	~lcProduct() {}
	int GetCount() const { return m_Cnt; }  // name ours
};

class lcRecipe
{
public:
	std::vector<lcItem> m_Materials;
	std::vector<lcProduct> m_Products;
	int m_Chance;
	bool operator==(const lcRecipe& in_Other) const;
	lcRecipe() : m_Chance(0) {}
	// OFFSET: 0x00596373
	// FUNCTION: fn_08660
	lcRecipe(const std::vector<lcItem> in_Materials, const std::vector<lcProduct> in_Products, const int in_Chance)
		: m_Materials(in_Materials), m_Products(in_Products), m_Chance(in_Chance) {}
	// INLINED
	~lcRecipe() {}
};

class lcBook
{
public:
	std::vector<lcRecipe> m_Recipes;

public:
	lcBook() {}  // 0x596c1f
	// INLINED
	~lcBook() {}
	std::pair<bool, std::string> InsertRecipe(const std::vector<lcItem> in_Materials,
		const std::vector<lcProduct> in_Products, const int in_Chance);
};

// the sorted material ids of a recipe: the key of the library
class lcClassification
{
public:
	std::vector<int> m_IDs;
	bool operator<(const lcClassification& in_Other) const;
	lcClassification() {}
	// INLINED
	~lcClassification() {}
	explicit lcClassification(const std::vector<lcItem>& in_Materials);
};
}

class CChangeMaterialMgr
{
public:
	enum enumChangeMaterialRet
	{
		CMR_FAIL = 0,
		CMR_NOTHING = 1,
		CMR_PRODUCTS = 2,
	};
	std::pair<bool, std::string> InsertRecipe(std::vector<CChangeMaterialMgrStuff::lcItem> in_Materials,
		const std::vector<CChangeMaterialMgrStuff::lcProduct>& in_Products, const int in_Chance);
	std::pair<int, std::vector<CChangeMaterialMgrStuff::lcItem> > ChangeMaterial(
		std::vector<CChangeMaterialMgrStuff::lcItem>& in_Materials);
	void PriceTest() const;
	static bool CreateInstance();
	static void DestroyInstance();
	static CChangeMaterialMgr* GetObj() { return m_cpSelf; }

	static CChangeMaterialMgr* m_cpSelf;
private:
	CChangeMaterialMgr();
	~CChangeMaterialMgr();
	bool Init();
	std::map<CChangeMaterialMgrStuff::lcClassification, CChangeMaterialMgrStuff::lcBook> m_Library;
	bool m_bInit;
};
