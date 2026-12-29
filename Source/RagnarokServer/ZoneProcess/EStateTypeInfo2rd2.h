// The Star Gladiator/Taekwon-line effect states of EStateTypeInfo2rd2.cpp (base build PDB). Constructors come with the
// unit that makes them (EStateTypeInfoMgr).
#pragma once

#include "EStateTypeInfo.h"

class ESTATE_EXTREMITYFIST : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B97CA
	// FUNCTION: fn_09988
	ESTATE_EXTREMITYFIST() : ESTATE(EFST_EXTREMITYFIST, "EFST_EXTREMITYFIST") {}
	// OFFSET: 0x005C9726
	// FUNCTION: fn_10808
	virtual ~ESTATE_EXTREMITYFIST() {}
};
