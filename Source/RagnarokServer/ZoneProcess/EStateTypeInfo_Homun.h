// The homunculus S skills' effect states (EStateTypeInfo_Homun.cpp, base build PDB; overrides it does not define are
// ICF copies the base build keeps elsewhere).
// EStateTypeInfoMgr.obj makes them.
#pragma once

#include <string>
#include <vector>
#include "EStateTypeInfo.h"

class ESTATE_NEEDLE_OF_PARALYZE : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BF1B4
	// FUNCTION: fn_10276
	ESTATE_NEEDLE_OF_PARALYZE() : ESTATE(EFST_NEEDLE_OF_PARALYZE, "EFST_NEEDLE_OF_PARALYZE") {}
	virtual ~ESTATE_NEEDLE_OF_PARALYZE() {}
};

class ESTATE_PAIN_KILLER : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BFF15
	// FUNCTION: fn_10319
	ESTATE_PAIN_KILLER() : ESTATE(EFST_PAIN_KILLER, "EFST_PAIN_KILLER") {}
	virtual ~ESTATE_PAIN_KILLER() {}
};

class ESTATE_OVERED_BOOST : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BFA18
	// FUNCTION: fn_10303
	ESTATE_OVERED_BOOST() : ESTATE(EFST_OVERED_BOOST, "EFST_OVERED_BOOST") {}
	virtual ~ESTATE_OVERED_BOOST() {}
};

class ESTATE_MIDNIGHT_FRENZY_POSTDELAY : public ESTATE
{
public:
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	void Send_PACKET_ZC_SKILLINFO_UPDATE2(CActor* in_cpActor, int in_SKLevel, int in_bUpgradable, int in_Type);
	// OFFSET: 0x005BE44D
	// FUNCTION: fn_10233
	ESTATE_MIDNIGHT_FRENZY_POSTDELAY() : ESTATE(EFST_MIDNIGHT_FRENZY_POSTDELAY, "EFST_MIDNIGHT_FRENZY_POSTDELAY") {}
	virtual ~ESTATE_MIDNIGHT_FRENZY_POSTDELAY() {}
};

class ESTATE_GOLDENE_FERSE : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BB1C2
	// FUNCTION: fn_10071
	ESTATE_GOLDENE_FERSE() : ESTATE(EFST_GOLDENE_FERSE, "EFST_GOLDENE_FERSE") {}
	virtual ~ESTATE_GOLDENE_FERSE() {}
};

class ESTATE_ANGRIFFS_MODUS : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B59A2
	// FUNCTION: fn_09788
	ESTATE_ANGRIFFS_MODUS() : ESTATE(EFST_ANGRIFFS_MODUS, "EFST_ANGRIFFS_MODUS") {}
	// OFFSET: 0x005C643B
	// FUNCTION: fn_10643
	virtual ~ESTATE_ANGRIFFS_MODUS() {}
};

class ESTATE_TINDER_BREAKER : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C4BA7
	// FUNCTION: fn_10564
	ESTATE_TINDER_BREAKER() : ESTATE(EFST_TINDER_BREAKER, "EFST_TINDER_BREAKER") {}
	virtual ~ESTATE_TINDER_BREAKER() {}
};

class ESTATE_CBC : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B6EA9
	// FUNCTION: fn_09856
	ESTATE_CBC() : ESTATE(EFST_CBC, "EFST_CBC") {}
	virtual ~ESTATE_CBC() {}
};

class ESTATE_EQC : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B9370
	// FUNCTION: fn_09974
	ESTATE_EQC() : ESTATE(EFST_EQC, "EFST_EQC") {}
	virtual ~ESTATE_EQC() {}
};

class ESTATE_GRANITIC_ARMOR : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BB2FF
	// FUNCTION: fn_10075
	ESTATE_GRANITIC_ARMOR() : ESTATE(EFST_GRANITIC_ARMOR, "EFST_GRANITIC_ARMOR") {}
	virtual ~ESTATE_GRANITIC_ARMOR() {}
};

class ESTATE_PYROCLASTIC : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C0DB3
	// FUNCTION: fn_10366
	ESTATE_PYROCLASTIC() : ESTATE(EFST_PYROCLASTIC, "EFST_PYROCLASTIC") {}
	virtual ~ESTATE_PYROCLASTIC() {}
};

class ESTATE_VOLCANIC_ASH : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C53BE
	// FUNCTION: fn_10590
	ESTATE_VOLCANIC_ASH() : ESTATE(EFST_VOLCANIC_ASH, "EFST_VOLCANIC_ASH") {}
	virtual ~ESTATE_VOLCANIC_ASH() {}
};
