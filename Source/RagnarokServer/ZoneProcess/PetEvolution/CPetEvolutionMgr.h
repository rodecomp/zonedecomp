// CPetEvolutionMgr: what a pet can become and which pets may feed themselves (ASB7), from PetEvolution.lua. ASB7 only.
// The class name and the Lua functions are Gravity's (strings); the others are ours, and so is the file's name.
#pragma once
#include "AegisBuilds.h"

#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

class CPetEvolutionMgr  // 0x18 bytes
{
public:
	struct MATERIAL
	{
		int ITID;
		int count;

		MATERIAL(const int& in_ITID, const int& in_Count) : ITID(in_ITID), count(in_Count) {}
		// INLINED
		MATERIAL& operator=(const MATERIAL& in_Other)
		{
			ITID = in_Other.ITID;
			count = in_Other.count;
			return *this;
		}

		// OFFSET: 0x00509FF1
		// FUNCTION: fn_05751
		friend bool operator==(const MATERIAL& in_Left, const MATERIAL& in_Right)  // 0x509ff1
		{
			return in_Left.ITID == in_Right.ITID && in_Left.count == in_Right.count;
		}
	};

	static bool CreateInstance();  // 0x438423
	static void DestroyInstance();  // 0x4384a2
	static CPetEvolutionMgr* GetObj() { return m_cpSelf; }

	// 0x4386db: one more material for the way from one egg to another; false and why when it is there already
	std::pair<bool, std::string> InsertRecipe(int in_PetEgg, int in_EvolutionPetEgg, int in_Material, int in_Count);
	void InsertAutoFeeding(int in_PetEgg);  // 0x4386bd
	// 0x4384ba: false when the one egg can't become the other
	std::pair<bool, std::vector<MATERIAL> > GetRecipe(int in_PetEgg, int in_EvolutionPetEgg) const;
	bool IsAutoFeeding(int in_PetEgg) const;  // 0x4387d7

private:
	struct EVOLUTION
	{
		struct MATERIAL
		{
			int ITID;
			int count;

			// INLINED
			MATERIAL(int in_ITID, int in_Count) : ITID(in_ITID), count(in_Count) {}
		};

		int PetEgg;
		std::vector<MATERIAL> Materials;

		EVOLUTION(int in_PetEgg, int in_Material, int in_Count);  // 0x4381e7
	};

	CPetEvolutionMgr();  // 0x438156
	// OFFSET: 0x00438349
	// FUNCTION: fn_01754
	virtual ~CPetEvolutionMgr() {}
	bool LoadLuaFile();  // 0x43858e

private:
	static CPetEvolutionMgr* m_cpSelf;  // 0x976854

	bool m_bOK;  // +0x4
	std::map<int, std::vector<EVOLUTION> > m_Recipe;  // +0x8, by the first egg
	std::set<int> m_AutoFeeding;  // +0x10, eggs
};
