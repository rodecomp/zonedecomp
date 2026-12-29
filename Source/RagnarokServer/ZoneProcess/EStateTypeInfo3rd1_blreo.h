// The Warlock's summoned spheres and Freeze SP (EStateTypeInfo3rd1_blreo.cpp, base build PDB; Frost Misty and the spell
// book are in ESTATE_FROSTMISTY.h and ESTATE_SPELLBOOK.h).
// EStateTypeInfoMgr.obj makes them.
#pragma once

#include <string>
#include <vector>
#include "EStateTypeInfo.h"

class ESTATE_SUMMON1 : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C429A
	// FUNCTION: fn_10535
	ESTATE_SUMMON1() : ESTATE(EFST_SUMMON1, "EFST_SUMMON1") {}
	virtual ~ESTATE_SUMMON1() {}
};

class ESTATE_SUMMON2 : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C42EA
	// FUNCTION: fn_10536
	ESTATE_SUMMON2() : ESTATE(EFST_SUMMON2, "EFST_SUMMON2") {}
	virtual ~ESTATE_SUMMON2() {}
};

class ESTATE_SUMMON3 : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C433A
	// FUNCTION: fn_10537
	ESTATE_SUMMON3() : ESTATE(EFST_SUMMON3, "EFST_SUMMON3") {}
	virtual ~ESTATE_SUMMON3() {}
};

class ESTATE_SUMMON4 : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C438A
	// FUNCTION: fn_10538
	ESTATE_SUMMON4() : ESTATE(EFST_SUMMON4, "EFST_SUMMON4") {}
	virtual ~ESTATE_SUMMON4() {}
};

class ESTATE_SUMMON5 : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C43DA
	// FUNCTION: fn_10539
	ESTATE_SUMMON5() : ESTATE(EFST_SUMMON5, "EFST_SUMMON5") {}
	virtual ~ESTATE_SUMMON5() {}
};

class ESTATE_FREEZE_SP : public ESTATE
{
public:
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BA444
	// FUNCTION: fn_10028
	ESTATE_FREEZE_SP() : ESTATE(EFST_FREEZE_SP, "EFST_FREEZE_SP") {}
	virtual ~ESTATE_FREEZE_SP() {}
};
