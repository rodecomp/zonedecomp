// Effect states defined in EStateTypeInfoOLD.cpp (base build PDB). Constructors come with the unit that makes them.
#pragma once

#include "EStateTypeInfo.h"

class ESTATE_DEC_AGI : public ESTATE
{
public:
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B8486
	// FUNCTION: fn_09926
	ESTATE_DEC_AGI() : ESTATE(EFST_DEC_AGI, "EFST_DEC_AGI") {}
	virtual ~ESTATE_DEC_AGI() {}
};

class ESTATE_FIGHTINGSPIRIT : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B99F7
	// FUNCTION: fn_09995
	ESTATE_FIGHTINGSPIRIT() : ESTATE(EFST_FIGHTINGSPIRIT, "EFST_FIGHTINGSPIRIT") {}
	virtual ~ESTATE_FIGHTINGSPIRIT() {}
};
