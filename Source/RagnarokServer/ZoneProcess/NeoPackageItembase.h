// NEO_PACKAGEITEM: the package items' boxes (NeoPackageItem's tables). Members as the base build's PDB declares them.
#pragma once
#include "AegisBuilds.h"
#include <map>
#include <string>
#include <vector>

namespace NEO_PACKAGEITEM
{
	struct BaseItem
	{
		int ITID;
		int Cnt;
		int HireHour;
		bool bBroadcasting;
		bool bGUID;

		BaseItem() : ITID(0), Cnt(0), HireHour(0), bBroadcasting(false), bGUID(false) {}
		BaseItem(const int in_ITID, const int in_Cnt, const int in_HireHour, const bool in_bBroadcasting, const bool in_bGUID)
			: ITID(in_ITID), Cnt(in_Cnt), HireHour(in_HireHour), bBroadcasting(in_bBroadcasting), bGUID(in_bGUID) {}
	};

	struct InItem : public BaseItem
	{
		int Rndrate;
		int Gift_Number;

		InItem() {}  // base: sets neither member
	};

	struct ProvideItem : public BaseItem
	{
		unsigned int BoxID;

		ProvideItem() : BoxID(0) {}
		ProvideItem(const int in_ITID, const int in_Cnt, const int in_HireHour, const bool in_bBroadcasting, const bool in_bGUID, const unsigned int in_BoxID)
			: BaseItem(in_ITID, in_Cnt, in_HireHour, in_bBroadcasting, in_bGUID), BoxID(in_BoxID) {}
	};

	enum RESULT_VALUES
	{
		REULST_SUCCESS = 0,
		RESULT_NULL_PTR = 1,
		RESULT_LUAFILE_LOADING_FAILED = 2,
		RESULT_RANDOM_INT_MAX_OVER = 3,
		RESULT_LAST = 4
	};

	// the drawing of the package boxes: the C runtime's linear congruential generator, kept in the object
	class CPseudoRandom
	{
	private:
		unsigned long m_seed;

	public:
		CPseudoRandom(unsigned long in_seed) : m_seed(in_seed) {}
		unsigned int operator()()
		{
			m_seed = m_seed * 0x343fd + 0x269ec3;
			return (m_seed >> 16) & 0x7fff;
		}
		// name ours: ASB7 draws with all 32 bits (0x6a7cd1), so a box's rates may add up to more than 32768
		unsigned int GetWide()
		{
			(*this)();
			return m_seed;
		}
	};

	class Box
	{
	public:
		const unsigned int BoxID;
		int Gift_Number;
		int MaxRandomRate;
		std::vector<InItem> ItemList;

	public:
		Box();
		~Box() {}
	};

	struct Package
	{
	public:
		int nGetMaxCount;
		int nTotalWeight;
		std::map<std::string, Box> BoxList;

	public:
		std::pair<std::string, Box*> FindBox(unsigned int in_BoxID);  // 0x6a8f09, name ours: its name and itself, or "" and NULL
		void ResetGiftNumber();  // 0x6a8f86, name ours
	};
}
