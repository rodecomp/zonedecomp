// The Sorcerer's insignia effect states (EStateTypeInfo3rd2_Sorcerer.cpp, base build PDB). Constructors come with the unit
// that makes them (EStateTypeInfoMgr).
#pragma once

#include "EStateTypeInfo.h"

class ESTATE_FIRE_INSIGNIA : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B9B87
	// FUNCTION: fn_10000
	ESTATE_FIRE_INSIGNIA() : ESTATE(EFST_FIRE_INSIGNIA, "EFST_FIRE_INSIGNIA") {}
	// OFFSET: 0x005C9A8B
	// FUNCTION: fn_10819
	virtual ~ESTATE_FIRE_INSIGNIA() {}
};

class ESTATE_WATER_INSIGNIA : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C559E
	// FUNCTION: fn_10596
	ESTATE_WATER_INSIGNIA() : ESTATE(EFST_WATER_INSIGNIA, "EFST_WATER_INSIGNIA") {}
	// OFFSET: 0x005D2043
	// FUNCTION: fn_11252
	virtual ~ESTATE_WATER_INSIGNIA() {}
};

class ESTATE_WIND_INSIGNIA : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C5A92
	// FUNCTION: fn_10612
	ESTATE_WIND_INSIGNIA() : ESTATE(EFST_WIND_INSIGNIA, "EFST_WIND_INSIGNIA") {}
	// OFFSET: 0x005D2533
	// FUNCTION: fn_11268
	virtual ~ESTATE_WIND_INSIGNIA() {}
};

class ESTATE_EARTH_INSIGNIA : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B8BA7
	// FUNCTION: fn_09949
	ESTATE_EARTH_INSIGNIA() : ESTATE(EFST_EARTH_INSIGNIA, "EFST_EARTH_INSIGNIA") {}
	// OFFSET: 0x005C8D95
	// FUNCTION: fn_10777
	virtual ~ESTATE_EARTH_INSIGNIA() {}
};
