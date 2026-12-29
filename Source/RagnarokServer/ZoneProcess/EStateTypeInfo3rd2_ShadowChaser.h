// The Shadow Chaser's effect states (EStateTypeInfo3rd2_ShadowChaser.cpp, base build PDB). Constructors come with the
// unit that makes them (EStateTypeInfoMgr).
#pragma once

#include "EStateTypeInfo.h"

class ESTATE_MANHOLE : public ESTATE
{
public:
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BDD79
	// FUNCTION: fn_10211
	ESTATE_MANHOLE() : ESTATE(EFST_MANHOLE, "EFST_MANHOLE") {}
	// OFFSET: 0x005CC9C4
	// FUNCTION: fn_10972
	virtual ~ESTATE_MANHOLE() {}
};

class ESTATE_BLOODYLUST : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B69AC
	// FUNCTION: fn_09840
	ESTATE_BLOODYLUST() : ESTATE(EFST_BLOODYLUST, "EFST_BLOODYLUST") {}
	// OFFSET: 0x005C7131
	// FUNCTION: fn_10685
	virtual ~ESTATE_BLOODYLUST() {}
};

class ESTATE_TETANY : public ESTATE
{
public:
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C4A17
	// FUNCTION: fn_10559
	ESTATE_TETANY() : ESTATE(EFST_TETANY, "EFST_TETANY") {}
	// OFFSET: 0x005D1663
	// FUNCTION: fn_11220
	virtual ~ESTATE_TETANY() {}
};
