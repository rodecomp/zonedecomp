// CPetDefaultValue: the pets' default values (capture rate, intimacy changes, accessory, food, egg) from the pet
// table file (g_petDefaultValue). Members as the base build's PDB declares them.
#pragma once
#include "AegisBuilds.h"
#include <map>
#include <set>

struct PET_INFO
{
	int iKind;
	int iCapturePercent;
	int iRIWF;
	int iRDWF;
	int iRD;
	int iRDWD;
	int iSIWF;
	int iSD;
	bool bSpecialON;
	ITEMID nAccID;
	ITEMID nFoodID;
	ITEMID nTrap;
	ITEMID nPetEgg;
};

class CPetDefaultValue
{
	enum { MAX_PET_INFO = 256 };
public:
	CPetDefaultValue();
	virtual ~CPetDefaultValue();
protected:
	void BuildSet();
public:
	bool Load(const char* const fileName);
	PET_INFO* GetDefaultValue(int kind);
	int IsWearableItem(ITEMID accID, int kind);
	int IsPetEgg(ITEMID ITID);
	int GetPetEgg(const int in_Kind) const;  // 0x5667ef, name ours; 0: no such pet
	int GetKindOfPetEgg(ITEMID in_ITID) const;  // 0x566822, name ours; 0: no egg
private:
	PET_INFO* m_array;
	std::map<int, PET_INFO*> m_table;
	std::set<int> m_accSet;
	std::set<int> m_petEggSet;
};

extern CPetDefaultValue g_petDefaultValue;
