// The Kagerou's and Oboro's effect states (EStateTypeInfoUpperExtended_Kagerou_Oboro.cpp, base build PDB; ESTATE_ZENKAI
// is in EStateTypeInfo3rd1_RuneKnight.h). EStateTypeInfoMgr.obj makes them. SetCheckup overrides the unit doesn't define
// are ICF copies kept elsewhere.
#pragma once

#include <string>
#include <vector>
#include "EStateTypeInfo.h"

class CCharacter;

class ESTATE_MEIKYOUSISUI : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BE093
	// FUNCTION: fn_10221
	ESTATE_MEIKYOUSISUI() : ESTATE(EFST_MEIKYOUSISUI, "EFST_MEIKYOUSISUI") {}
	virtual ~ESTATE_MEIKYOUSISUI() {}
};

class ESTATE_KYOUGAKU : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BD156
	// FUNCTION: fn_10172
	ESTATE_KYOUGAKU() : ESTATE(EFST_KYOUGAKU, "EFST_KYOUGAKU") {}
	virtual ~ESTATE_KYOUGAKU() {}
};

class ESTATE_IZAYOI : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BCC59
	// FUNCTION: fn_10156
	ESTATE_IZAYOI() : ESTATE(EFST_IZAYOI, "EFST_IZAYOI") {}
	virtual ~ESTATE_IZAYOI() {}
};

class ESTATE_KAGEMUSYA : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BCF26
	// FUNCTION: fn_10165
	ESTATE_KAGEMUSYA() : ESTATE(EFST_KAGEMUSYA, "EFST_KAGEMUSYA") {}
	virtual ~ESTATE_KAGEMUSYA() {}
};

class ESTATE_ZANGETSU : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C5D12
	// FUNCTION: fn_10620
	ESTATE_ZANGETSU() : ESTATE(EFST_ZANGETSU, "EFST_ZANGETSU") {}
	virtual ~ESTATE_ZANGETSU() {}
private:
	int m_ATKAmount;  // +0x30: set by SetCheckup from HP's parity
	int m_MATKAmount;  // +0x34: from SP's parity
};

class ESTATE_GENSOU : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BA905
	// FUNCTION: fn_10043
	ESTATE_GENSOU() : ESTATE(EFST_GENSOU, "EFST_GENSOU") {}
	virtual ~ESTATE_GENSOU() {}
};

class ESTATE_AKAITSUKI : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	void Operation(CCharacter* in_cpTarget, __int64 in_Damage, int in_SKID, int in_Level) const;
	// OFFSET: 0x005B54DC
	// FUNCTION: fn_09773
	ESTATE_AKAITSUKI() : ESTATE(EFST_AKAITSUKI, "EFST_AKAITSUKI") {}
	// OFFSET: 0x005C6174
	// FUNCTION: fn_10634
	virtual ~ESTATE_AKAITSUKI() {}
};

// the blood moon's damage on a target (the unit keeps it; callers are in units without source)
void AKAITSUKIOperation(CCharacter* in_cpTarget, __int64 in_Damage, int in_SKID, int in_Level);
