// CItemRandomOptMgr: the random options of equipment (ASB7, ItemRandomOption\CItemRandomOptMgr.cpp and
// CItemRandomOptEnum.cpp; __GR_ITEM_RANDOM_OPTION). ItemOptProcess.lua fills the option groups and applies an option to a
// player; EnumVar.lua is written for it at the start. Only ASB7 has it. The names of the class, the Lua functions,
// OutputEnum_VAR, StartEquip, Init and CreateInstance are Gravity's (strings); the others are ours.
// Equipment on and off calls it from CPCEquipedItemIV and CPC. Not in the source yet: the five makers of items
// (0x491430, 0x492060, 0x49284e, 0x516f8b, 0x55f8d9).
#pragma once
#include "AegisBuilds.h"

#include <string>
#include <hash_map>
#include <vector>
#include "NLuaMonsterAIMgr.h"

#include "ItemRandomOption.h"
#include "FuncResult.h"

class IVItItem;

class CItemRandomOptMgr
{
public:
	struct lcOption  // a line of a group: 12 bytes
	{
		int m_Index;
		unsigned short m_Rate;  // of 10000
		unsigned short m_Min;
		unsigned short m_Max;
		unsigned char m_MaxParam;  // 0: no parameter, else 1 to this
		// INLINED
		~lcOption() {}
	};

#pragma pack(push, 1)
	struct lcItemOption  // what MakeItemOption gives back: 26 bytes
	{
		bool m_bOK;
		ITEM_RANDOM_OPTION m_Option[MAX_ITEM_RANDOM_OPTION];
		// INLINED
		lcItemOption(bool in_bOK, const ITEM_RANDOM_OPTIONS& in_Option) : m_bOK(in_bOK)
		{
			*(ITEM_RANDOM_OPTIONS*)m_Option = in_Option;
		}
	};
#pragma pack(pop)

public:
	static bool CreateInstance();  // 0x6eed5a
	static void DestroyInstance();  // 0x6eedd1
	static CItemRandomOptMgr* GetObj() { return m_cpSelf; }
	bool isOK() const { return m_bOK; }
	bool Init();  // 0x6ef395

	lcItemOption MakeItemOption(std::string in_Group);  // 0x6ef1a0
	bool StartEquip(unsigned long in_GID, const IVItItem* in_pItem);  // 0x6f04e4
	bool EndEquip(unsigned long in_GID, const IVItItem* in_pItem);  // 0x6eedf9

	// ItemOptProcess.lua's functions: the groups
	bool MakeOptionGroup(std::string in_Group, int in_Count);  // 0x6eff15
	bool MustInsertOption(std::string in_Group, int in_Index, unsigned short in_Rate, unsigned short in_Min,
		unsigned short in_Max, unsigned char in_MaxParam);  // 0x6f0325
	bool MustInsertOption2(std::string in_Group, int in_Index, unsigned short in_Rate, unsigned short in_Min,
		unsigned short in_Max, unsigned char in_MaxParam);  // 0x6f014d
	bool MustInsertOption3(std::string in_Group, int in_Index, unsigned short in_Rate, unsigned short in_Min,
		unsigned short in_Max, unsigned char in_MaxParam);  // 0x6f01c0
	bool MustInsertOption4(std::string in_Group, int in_Index, unsigned short in_Rate, unsigned short in_Min,
		unsigned short in_Max, unsigned char in_MaxParam);  // 0x6f0233
	bool MustInsertOption5(std::string in_Group, int in_Index, unsigned short in_Rate, unsigned short in_Min,
		unsigned short in_Max, unsigned char in_MaxParam);  // 0x6f02ac
	bool RandomInsertOption(std::string in_Group, int in_Index, unsigned short in_Rate, unsigned short in_Min,
		unsigned short in_Max, unsigned char in_MaxParam);  // 0x6f0398

	// ItemOptProcess.lua's functions: the effects, as the item scripts' commands of the same number
	bool AddRandOptionStat(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ece0a
	bool SubRandOptionStat(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6edc28
	bool OnAddAttrTolerace(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ec5a8
	bool OnSubAttrTolerace(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ed41e
	bool OnAddDamageProperty_USER(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ec8ab
	bool OnSubDamageProperty_USER(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ed6c9
	bool OnAddDamageProperty_TARGET(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ec841
	bool OnSubDamageProperty_TARGET(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ed65f
	bool OnAddMDamageProperty_USER(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ecb56
	bool OnSubMDamageProperty_USER(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ed974
	bool OnAddMDamageProperty_TARGET(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ecaec
	bool OnSubMDamageProperty_TARGET(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ed90a
	bool OnAddBodyAttr(unsigned long in_GID, int in_Par1);  // 0x6ec607
	bool OnAddRaceTolerace(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ecdab
	bool OnSubRaceTolerace(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6edbc9
	bool OnAddRaceDamage(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ecced
	bool OnSubRaceDamage(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6edb0b
	bool OnAddRaceMDamage(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ecd4c
	bool OnSubRaceMDamage(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6edb6a
	bool OnAddRaceCriPercent(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ecc8e
	bool OnSubRaceCriPercent(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6edaac
	bool OnSetIgnoreDefRacePercent(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ed301
	bool OnResetIgnoreDefRacePercent(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ed185
	bool OnSetIgnoreMDefRacePercent(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ed3bf
	bool OnResetIgnoreMDefRacePercent(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ed243
	bool OnAddClassDamage_TARGET(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ec6b2
	bool OnSubClassDamage_TARGET(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ed4d0
	bool OnAddClassDamage_USER(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ec71c
	bool OnSubClassDamage_USER(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ed53a
	bool OnAddClassMDamage(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ec783
	bool OnSubClassMDamage(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ed5a1
	bool OnSetIgnoreDefClassPercent(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ed2a2
	bool OnResetIgnoreDefClassPercent(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ed126
	bool OnSetIgnoreMDefClassPercent(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ed360
	bool OnResetIgnoreMDefClassPercent(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ed1e4
	bool OnAddDamageSizeTARGET(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ec912
	bool OnSubDamageSizeTARGET(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ed730
	bool OnAddDamageSizeUSER(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ec97c
	bool OnSubDamageSizeUSER(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ed79a
	bool OnAddMDamageSizeTARGET(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ecbbd
	bool OnSubMDamageSizeTARGET(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ed9db
	bool OnAddMDamageSizeUSER(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ecc27
	bool OnSubMDamageSizeUSER(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6eda45
	bool OnPerfectDamage(unsigned long in_GID, int in_Par1);  // 0x6ed0d1
	bool OnAddDamageCri(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ec7e2
	bool OnSubDamageCri(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ed600
	bool OnAddRangeAttackDamage(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ece69
	bool OnSubRangeAttackDamage(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6edc87
	bool OnAddHealValue(unsigned long in_GID, int in_Par1);  // 0x6eca97
	bool OnSubHealValue(unsigned long in_GID, int in_Par1);  // 0x6ed8b5
	bool OnAddHealModifyPercent(unsigned long in_GID, int in_Par1);  // 0x6eca42
	bool OnSubHealModifyPercent(unsigned long in_GID, int in_Par1);  // 0x6ed860
	bool OnAddSpellCastTime(unsigned long in_GID, int in_Par1);  // 0x6ecf7c
	bool OnSubSpellCastTime(unsigned long in_GID, int in_Par1);  // 0x6edd9a
	bool OnAddSpellDelayTime(unsigned long in_GID, int in_Par1);  // 0x6ecfd1
	bool OnSubSpellDelayTime(unsigned long in_GID, int in_Par1);  // 0x6eddef
	bool OnAddSPConsumption(unsigned long in_GID, int in_Par1);  // 0x6ecec8
	bool OnSubSPConsumption(unsigned long in_GID, int in_Par1);  // 0x6edce6
	bool OnAddHPDrain(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ec9e3
	bool OnSubHPDrain(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ed801
	bool OnAddSPDrain(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6ecf1d
	bool OnSubSPDrain(unsigned long in_GID, int in_Par1, int in_Par2);  // 0x6edd3b
	bool OnAddWeaponAttr(unsigned long in_GID, int in_Par1);  // 0x6ed026
	bool OnSubWeaponAttr(unsigned long in_GID, int in_Par1);  // 0x6ede44
	bool OnAddWeaponIndestructible(unsigned long in_GID);  // 0x6ed07b
	bool OnSubWeaponIndestructible(unsigned long in_GID);  // 0x6ede97
	bool OnAddBodyIndestructible(unsigned long in_GID);  // 0x6ec65c
	bool OnSubBodyIndestructible(unsigned long in_GID);  // 0x6ed47d

private:
	typedef stdext::hash_map<std::string, std::vector<lcOption> > OptionTable;

	FUNC_RESULT OutputEnum_VAR();  // 0x6e798f, CItemRandomOptEnum.cpp
	bool LoadLuaFile();  // 0x6ef3a0
	void SortGroup(std::string in_Group);  // 0x6f040b
	bool SelectMustOption(ITEM_RANDOM_OPTION* out_Option, std::string in_Group, int in_Slot);  // 0x6ef004

	static CItemRandomOptMgr* m_cpSelf;  // 0x97ef94

	bool m_bOK;  // +0x0
	OptionTable m_RandomTable;  // +0x4
	OptionTable m_MustTable1;  // +0x28
	OptionTable m_MustTable2;  // +0x4c
	OptionTable m_MustTable3;  // +0x70
	OptionTable m_MustTable4;  // +0x94
	OptionTable m_MustTable5;  // +0xb8
	stdext::hash_map<std::string, int> m_CountTable;  // +0xdc: options an item of the group gets
	NLuaState m_LuaState;  // +0x100

	CItemRandomOptMgr();  // 0x6eea50
	~CItemRandomOptMgr();  // 0x6eec58
	CItemRandomOptMgr(const CItemRandomOptMgr&);
	CItemRandomOptMgr& operator=(const CItemRandomOptMgr&);
};
