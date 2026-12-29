// The Wanderer's and Minstrel's effect states (EStateTypeInfo3rd2_WandererMinstrel.cpp, base build PDB). EStateTypeInfoMgr.obj
// makes them.
#pragma once

#include <string>
#include <vector>
#include "EStateTypeInfo.h"

class ESTATE_MOONLIT_SERENADE : public ESTATE
{
public:
	// FOLDED: fn_12173
	virtual RESET_EFST_TYPE IsWANDERERandMINSTRELoverlapDeny() const { return (RESET_EFST_TYPE)11; }
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BE58A
	// FUNCTION: fn_10237
	ESTATE_MOONLIT_SERENADE() : ESTATE(EFST_MOONLIT_SERENADE, "EFST_MOONLIT_SERENADE") {}
	// OFFSET: 0x005CD08E
	// FUNCTION: fn_10994
	virtual ~ESTATE_MOONLIT_SERENADE() {}
};

class ESTATE_RUSH_WINDMILL : public ESTATE
{
public:
	// FOLDED: fn_12173
	virtual RESET_EFST_TYPE IsWANDERERandMINSTRELoverlapDeny() const { return (RESET_EFST_TYPE)11; }
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C2109
	// FUNCTION: fn_10428
	ESTATE_RUSH_WINDMILL() : ESTATE(EFST_RUSH_WINDMILL, "EFST_RUSH_WINDMILL") {}
	// OFFSET: 0x005CF999
	// FUNCTION: fn_11127
	virtual ~ESTATE_RUSH_WINDMILL() {}
};

class ESTATE_HANDICAPSTATE_DEEP_SLEEP : public ESTATE
{
public:
	// FOLDED: fn_12172
	virtual RESET_EFST_TYPE IsWANDERERandMINSTRELoverlapDeny() const { return (RESET_EFST_TYPE)12; }
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BBB71
	// FUNCTION: fn_10102
	ESTATE_HANDICAPSTATE_DEEP_SLEEP() : ESTATE(EFST_HANDICAPSTATE_DEEP_SLEEP, "EFST_HANDICAPSTATE_DEEP_SLEEP") {}
	// OFFSET: 0x005CB076
	// FUNCTION: fn_10890
	virtual ~ESTATE_HANDICAPSTATE_DEEP_SLEEP() {}
};

class ESTATE_GLOOMYDAY : public ESTATE
{
public:
	// FOLDED: fn_12172
	virtual RESET_EFST_TYPE IsWANDERERandMINSTRELoverlapDeny() const { return (RESET_EFST_TYPE)12; }
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BAE05
	// FUNCTION: fn_10059
	ESTATE_GLOOMYDAY() : ESTATE(EFST_GLOOMYDAY, "EFST_GLOOMYDAY") {}
	// OFFSET: 0x005CA7D0
	// FUNCTION: fn_10862
	virtual ~ESTATE_GLOOMYDAY() {}
};

class ESTATE_DANCE_WITH_WUG : public ESTATE
{
public:
	// FOLDED: fn_12172
	virtual RESET_EFST_TYPE IsWANDERERandMINSTRELoverlapDeny() const { return (RESET_EFST_TYPE)12; }
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B7D56
	// FUNCTION: fn_09903
	ESTATE_DANCE_WITH_WUG() : ESTATE(EFST_DANCE_WITH_WUG, "EFST_DANCE_WITH_WUG") {}
	// OFFSET: 0x005C813D
	// FUNCTION: fn_10737
	virtual ~ESTATE_DANCE_WITH_WUG() {}
};

class ESTATE_MELODYOFSINK : public ESTATE
{
public:
	// FOLDED: fn_12172
	virtual RESET_EFST_TYPE IsWANDERERandMINSTRELoverlapDeny() const { return (RESET_EFST_TYPE)12; }
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BE0E3
	// FUNCTION: fn_10222
	ESTATE_MELODYOFSINK() : ESTATE(EFST_MELODYOFSINK, "EFST_MELODYOFSINK") {}
	// OFFSET: 0x005CCBED
	// FUNCTION: fn_10979
	virtual ~ESTATE_MELODYOFSINK() {}
};

class ESTATE_BEYOND_OF_WARCRY : public ESTATE
{
public:
	// FOLDED: fn_12172
	virtual RESET_EFST_TYPE IsWANDERERandMINSTRELoverlapDeny() const { return (RESET_EFST_TYPE)12; }
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B6735
	// FUNCTION: fn_09832
	ESTATE_BEYOND_OF_WARCRY() : ESTATE(EFST_BEYOND_OF_WARCRY, "EFST_BEYOND_OF_WARCRY") {}
	// OFFSET: 0x005C6EB9
	// FUNCTION: fn_10677
	virtual ~ESTATE_BEYOND_OF_WARCRY() {}
};

class ESTATE_HARMONIZE : public ESTATE
{
public:
	// FOLDED: fn_12173
	virtual RESET_EFST_TYPE IsWANDERERandMINSTRELoverlapDeny() const { return (RESET_EFST_TYPE)11; }
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BBCB1
	// FUNCTION: fn_10106
	ESTATE_HARMONIZE() : ESTATE(EFST_HARMONIZE, "EFST_HARMONIZE") {}
	// OFFSET: 0x005CB1B2
	// FUNCTION: fn_10894
	virtual ~ESTATE_HARMONIZE() {}
};
