// SK_ALL_NIFLHEIM_RECALL: a skill's type information (ASB6 only; read from its vtable there).
#pragma once

#include "Skills/SK_ALL_MAPMOVE.h"

class SK_ALL_NIFLHEIM_RECALL : public SK_ALL_MAPMOVE
{
public:
	// OFFSET: 0x00616EEF
	// FUNCTION: fn_13878
	virtual const int GetEfstID()
	{
		return 858;
	}
};
