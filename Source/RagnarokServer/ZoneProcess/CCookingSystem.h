// CCookingSystem: the cooking recipes (CCookingSystem.cpp, base build PDB), read from mkCook.lua's main(), which
// calls InsertCookingInfo once per recipe: the cooking book, the dish, its level, its ingredients and, optionally,
// the items it may create instead. Members as the PDB declares them; a singleton made by ZsvrStartup1st.
#pragma once
#include "AegisBuilds.h"  // ITEMID
#include <map>
#include <string>
#include <vector>
#include "../../common/luautility/nlua.h"
#include "AegisStl.h"
extern "C" int InsertCookingInfo(lua_State* L);

class CCookingSystem
{
public:
	struct _StuffInfo
	{
		ITEMID ITID;
		unsigned short num;
	};
	struct _CreatingInfo
	{
		ITEMID ITID;
		unsigned short num;
		int Rate;
	};

		typedef std::vector<AEGIS_CONST_ELEM _StuffInfo> _StuffList;
	typedef int _ITIDKey;  // the maps' keys are signed there
	typedef std::map<const _ITIDKey, _StuffList> _CookingItemInfo;
	typedef std::vector<AEGIS_CONST_ELEM _CreatingInfo> _CreatingList;
	typedef std::map<const _ITIDKey, _CreatingList> _CreatingItemInfo;

public:
	static bool CreateInstance();
	static void DestroyInstance();

public:
	bool LoadLuaFile();
	const std::vector<AEGIS_CONST_ELEM _ITIDKey>& GetCookingBookList() { return m_CookingBookList; }
	void GetCookingList(const std::vector<AEGIS_CONST_ELEM _ITIDKey>& in_BookList,
		std::map<const _ITIDKey, _StuffList>& out_CookingList);
	const _StuffList& GetStuffList(const _ITIDKey in_ITID);
	int GetCookLevel(const _ITIDKey in_ITID) const;
	const _CreatingList& GetCreateItemList(const _ITIDKey in_ITID);
	void InsertCookingInfo(const _ITIDKey in_BookITID, const _ITIDKey in_CookITID, const int in_Level,
		const _StuffList& in_StuffList, const _CreatingList& in_CreatingList);
	void MakeCookingBooList();
	bool IsOK() { return m_isOK; }

private:
	friend CCookingSystem* InstanceCCookingSystem();
	static CCookingSystem* m_cpSelf;  // private: the base build's PDB mangles it so

	bool m_isOK;
	const std::string m_Load_LuaFileName;
	std::map<const _ITIDKey, _CookingItemInfo> m_CookingInfo;
	std::map<const _ITIDKey, _CreatingItemInfo> m_CreatingItemInfo;
	std::vector<AEGIS_CONST_ELEM _ITIDKey> m_CookingBookList;
	std::map<const _ITIDKey, unsigned short> m_CookofLevel;

private:
	CCookingSystem();
	// OFFSET: 0x004212F4
	// FUNCTION: fn_01001
	~CCookingSystem() {}  // inline: the base build's DestroyInstance deletes through the scalar deleting destructor
};

// the singleton, as its users read it (an inline friend: LTCG sees a call, not the global, when it picks the
// conventions, so the callee keeps `this` as a parameter)
inline CCookingSystem* InstanceCCookingSystem() { return CCookingSystem::m_cpSelf; }
