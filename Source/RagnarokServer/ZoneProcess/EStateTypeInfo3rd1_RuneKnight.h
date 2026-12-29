// The Rune Knight's effect states (EStateTypeInfo3rd1_RuneKnight.cpp, base build PDB). Constructors come with the unit
// that makes them (EStateTypeInfoMgr).
#pragma once

#include "EStateTypeInfo.h"

class ESTATE_CRUSHSTRIKE : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B7946
	// FUNCTION: fn_09890
	ESTATE_CRUSHSTRIKE() : ESTATE(EFST_CRUSHSTRIKE, "EFST_CRUSHSTRIKE") {}
	virtual ~ESTATE_CRUSHSTRIKE() {}
};

class ESTATE_REFRESH : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C120D
	// FUNCTION: fn_10380
	ESTATE_REFRESH() : ESTATE(EFST_REFRESH, "EFST_REFRESH") {}
	virtual ~ESTATE_REFRESH() {}
};

class ESTATE_ZENKAI : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // EStateTypeInfoUpperExtended_Kagerou_Oboro.cpp
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // EStateTypeInfoUpperExtended_Kagerou_Oboro.cpp
	// OFFSET: 0x005C5D62
	// FUNCTION: fn_10621
	ESTATE_ZENKAI() : ESTATE(EFST_ZENKAI, "EFST_ZENKAI") {}
	virtual ~ESTATE_ZENKAI() {}
};

class ESTATE_STONEHARDSKIN : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C3CB0
	// FUNCTION: fn_10516
	ESTATE_STONEHARDSKIN() : ESTATE(EFST_STONEHARDSKIN, "EFST_STONEHARDSKIN") {}
	virtual ~ESTATE_STONEHARDSKIN() {}
};
