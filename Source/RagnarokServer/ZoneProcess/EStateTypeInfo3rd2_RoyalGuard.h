// The Royal Guard's effect states (EStateTypeInfo3rd2_RoyalGuard.cpp, base build PDB). Constructors come with the
// unit that makes them (EStateTypeInfoMgr).
#pragma once

#include "EStateTypeInfo.h"

class ESTATE_EXEEDBREAK : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, const int in_Time, const int in_Val1, const int in_Val2, const int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, const int in_Val1, const int in_Val2, const int in_Val3);
	// OFFSET: 0x005B959D
	// FUNCTION: fn_09981
	ESTATE_EXEEDBREAK() : ESTATE(EFST_EXEEDBREAK, "EFST_EXEEDBREAK") {}
	// OFFSET: 0x005C954C
	// FUNCTION: fn_10802
	virtual ~ESTATE_EXEEDBREAK() {}
};
