// The Shadow Chaser's curses and the Wanderer's and Minstrel's songs (EStateTypeInfo3rd2_blreo.cpp, base build PDB; it
// also keeps ESTATE_HARMONIZE::SetCheckup). EStateTypeInfoMgr.obj makes them. SetCheckup overrides the unit doesn't
// define are ICF copies kept elsewhere.
#pragma once

#include <string>
#include <vector>
#include "EStateTypeInfo.h"

class CCharacter;
class CPC;

class ESTATE_DEADLYINFECT : public ESTATE
{
public:
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	void TransferEFST(CActor* in_cpSrc, CActor* in_cpDest) const;
	// OFFSET: 0x005B8346
	// FUNCTION: fn_09922
	ESTATE_DEADLYINFECT() : ESTATE(EFST_DEADLYINFECT, "EFST_DEADLYINFECT") {}
	virtual ~ESTATE_DEADLYINFECT() {}
};

class ESTATE_ENERVATION : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B90A0
	// FUNCTION: fn_09965
	ESTATE_ENERVATION() : ESTATE(EFST_ENERVATION, "EFST_ENERVATION") {}
	virtual ~ESTATE_ENERVATION() {}
};

class ESTATE_GROOMY : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BB43F
	// FUNCTION: fn_10079
	ESTATE_GROOMY() : ESTATE(EFST_GROOMY, "EFST_GROOMY") {}
	virtual ~ESTATE_GROOMY() {}
};

class ESTATE_IGNORANCE : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BC3DE
	// FUNCTION: fn_10129
	ESTATE_IGNORANCE() : ESTATE(EFST_IGNORANCE, "EFST_IGNORANCE") {}
	virtual ~ESTATE_IGNORANCE() {}
};

class ESTATE_LAZINESS : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BD293
	// FUNCTION: fn_10176
	ESTATE_LAZINESS() : ESTATE(EFST_LAZINESS, "EFST_LAZINESS") {}
	virtual ~ESTATE_LAZINESS() {}
};

class ESTATE_UNLUCKY : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	static bool UseSkill(CPC* in_cpPC);
	// OFFSET: 0x005C50EE
	// FUNCTION: fn_10581
	ESTATE_UNLUCKY() : ESTATE(EFST_UNLUCKY, "EFST_UNLUCKY") {}
	virtual ~ESTATE_UNLUCKY() {}
};

class ESTATE_WEAKNESS : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C568E
	// FUNCTION: fn_10599
	ESTATE_WEAKNESS() : ESTATE(EFST_WEAKNESS, "EFST_WEAKNESS") {}
	virtual ~ESTATE_WEAKNESS() {}
};

class ESTATE_STRIPACCESSARY : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C3EDD
	// FUNCTION: fn_10523
	ESTATE_STRIPACCESSARY() : ESTATE(EFST_STRIPACCESSARY, "EFST_STRIPACCESSARY") {}
	virtual ~ESTATE_STRIPACCESSARY() {}
};

class ESTATE_SYMPHONY_LOVE : public ESTATE
{
public:
	// FOLDED: fn_12173
	virtual RESET_EFST_TYPE IsWANDERERandMINSTRELoverlapDeny() const { return (RESET_EFST_TYPE)11; }
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C46FA
	// FUNCTION: fn_10549
	ESTATE_SYMPHONY_LOVE() : ESTATE(EFST_SYMPHONY_LOVE, "EFST_SYMPHONY_LOVE") {}
	virtual ~ESTATE_SYMPHONY_LOVE() {}
};

class ESTATE_NETHERWORLD : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	static int ModifyTime(int in_Time, CCharacter* in_cpTarget);
	// OFFSET: 0x005BF204
	// FUNCTION: fn_10277
	ESTATE_NETHERWORLD() : ESTATE(EFST_NETHERWORLD, "EFST_NETHERWORLD") {}
	virtual ~ESTATE_NETHERWORLD() {}
};

class ESTATE_SIREN : public ESTATE
{
public:
	// FOLDED: fn_12172
	virtual RESET_EFST_TYPE IsWANDERERandMINSTRELoverlapDeny() const { return (RESET_EFST_TYPE)12; }
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	static int ModifyTime(int in_Time, CCharacter* in_cpTarget);
	// OFFSET: 0x005C283F
	// FUNCTION: fn_10451
	ESTATE_SIREN() : ESTATE(EFST_SIREN, "EFST_SIREN") {}
	virtual ~ESTATE_SIREN() {}
};

class ESTATE_SIRCLEOFNATURE : public ESTATE
{
public:
	// FOLDED: fn_12172
	virtual RESET_EFST_TYPE IsWANDERERandMINSTRELoverlapDeny() const { return (RESET_EFST_TYPE)12; }
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C27EF
	// FUNCTION: fn_10450
	ESTATE_SIRCLEOFNATURE() : ESTATE(EFST_SIRCLEOFNATURE, "EFST_SIRCLEOFNATURE") {}
	virtual ~ESTATE_SIRCLEOFNATURE() {}
};

class ESTATE_SONG_OF_MANA : public ESTATE
{
public:
	// FOLDED: fn_12172
	virtual RESET_EFST_TYPE IsWANDERERandMINSTRELoverlapDeny() const { return (RESET_EFST_TYPE)12; }
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C2C9C
	// FUNCTION: fn_10465
	ESTATE_SONG_OF_MANA() : ESTATE(EFST_SONG_OF_MANA, "EFST_SONG_OF_MANA") {}
	virtual ~ESTATE_SONG_OF_MANA() {}
};

class ESTATE_ECHOSONG : public ESTATE
{
public:
	// FOLDED: fn_12173
	virtual RESET_EFST_TYPE IsWANDERERandMINSTRELoverlapDeny() const { return (RESET_EFST_TYPE)11; }
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B8BF7
	// FUNCTION: fn_09950
	ESTATE_ECHOSONG() : ESTATE(EFST_ECHOSONG, "EFST_ECHOSONG") {}
	virtual ~ESTATE_ECHOSONG() {}
};

class ESTATE_SATURDAY_NIGHT_FEVER : public ESTATE
{
public:
	// FOLDED: fn_12172
	virtual RESET_EFST_TYPE IsWANDERERandMINSTRELoverlapDeny() const { return (RESET_EFST_TYPE)12; }
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
private:
	int GetATKAmount(int in_Level) const;
	int GetDEFpercent(int in_Level) const;
	int GetFLEEpercent(int in_Level) const;  // 0x5b020c, name ours
	unsigned long GetInterval(int in_Level) const;  // 0x5b0280, name ours
public:
	// OFFSET: 0x005C21A6
	// FUNCTION: fn_10430
	ESTATE_SATURDAY_NIGHT_FEVER() : ESTATE(EFST_SATURDAY_NIGHT_FEVER, "EFST_SATURDAY_NIGHT_FEVER") {}
	virtual ~ESTATE_SATURDAY_NIGHT_FEVER() {}
};

class ESTATE_SITDOWN_FORCE : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	// OFFSET: 0x005C292F
	// FUNCTION: fn_10454
	ESTATE_SITDOWN_FORCE() : ESTATE(EFST_SITDOWN_FORCE, "EFST_SITDOWN_FORCE") {}
	virtual ~ESTATE_SITDOWN_FORCE() {}
};

class ESTATE_LERADS_DEW : public ESTATE
{
public:
	// FOLDED: fn_12172
	virtual RESET_EFST_TYPE IsWANDERERandMINSTRELoverlapDeny() const { return (RESET_EFST_TYPE)12; }
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BD333
	// FUNCTION: fn_10178
	ESTATE_LERADS_DEW() : ESTATE(EFST_LERADS_DEW, "EFST_LERADS_DEW") {}
	virtual ~ESTATE_LERADS_DEW() {}
};

class ESTATE_STOMACHACHE : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C3C60
	// FUNCTION: fn_10515
	ESTATE_STOMACHACHE() : ESTATE(EFST_STOMACHACHE, "EFST_STOMACHACHE") {}
	virtual ~ESTATE_STOMACHACHE() {}
};

// a guild war's trigger NPC (by job, or the character's job)
bool IsAgitTrigerNPC(int in_Job);
bool IsAgitTrigerNPC(CCharacter* in_cpCharacter);
