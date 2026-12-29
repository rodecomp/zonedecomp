// The Genetic's cooking effect states (EStateTypeInfo3rd2_Genetic.cpp, base build PDB). Constructors come with the
// unit that makes them (EStateTypeInfoMgr).
#pragma once

#include "EStateTypeInfo.h"

class ESTATE_SAVAGE_STEAK : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C21F6
	// FUNCTION: fn_10431
	ESTATE_SAVAGE_STEAK() : ESTATE(EFST_SAVAGE_STEAK, "EFST_SAVAGE_STEAK") {}
	virtual ~ESTATE_SAVAGE_STEAK() {}
};

class ESTATE_COCKTAIL_WARG_BLOOD : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B7629
	// FUNCTION: fn_09880
	ESTATE_COCKTAIL_WARG_BLOOD() : ESTATE(EFST_COCKTAIL_WARG_BLOOD, "EFST_COCKTAIL_WARG_BLOOD") {}
	virtual ~ESTATE_COCKTAIL_WARG_BLOOD() {}
};

class ESTATE_MINOR_BBQ : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BE4EA
	// FUNCTION: fn_10235
	ESTATE_MINOR_BBQ() : ESTATE(EFST_MINOR_BBQ, "EFST_MINOR_BBQ") {}
	virtual ~ESTATE_MINOR_BBQ() {}
};

class ESTATE_SIROMA_ICE_TEA : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C288F
	// FUNCTION: fn_10452
	ESTATE_SIROMA_ICE_TEA() : ESTATE(EFST_SIROMA_ICE_TEA, "EFST_SIROMA_ICE_TEA") {}
	virtual ~ESTATE_SIROMA_ICE_TEA() {}
};

class ESTATE_DROCERA_HERB_STEAMED : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B8A1A
	// FUNCTION: fn_09944
	ESTATE_DROCERA_HERB_STEAMED() : ESTATE(EFST_DROCERA_HERB_STEAMED, "EFST_DROCERA_HERB_STEAMED") {}
	virtual ~ESTATE_DROCERA_HERB_STEAMED() {}
};

class ESTATE_PUTTI_TAILS_NOODLES : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C0D13
	// FUNCTION: fn_10364
	ESTATE_PUTTI_TAILS_NOODLES() : ESTATE(EFST_PUTTI_TAILS_NOODLES, "EFST_PUTTI_TAILS_NOODLES") {}
	virtual ~ESTATE_PUTTI_TAILS_NOODLES() {}
};

class ESTATE_MYSTERIOUS_POWDER : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BEFD4
	// FUNCTION: fn_10270
	ESTATE_MYSTERIOUS_POWDER() : ESTATE(EFST_MYSTERIOUS_POWDER, "EFST_MYSTERIOUS_POWDER") {}
	virtual ~ESTATE_MYSTERIOUS_POWDER() {}
};

class ESTATE_MELON_BOMB : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // EStateTypeInfo.cpp
	// OFFSET: 0x005BE133
	// FUNCTION: fn_10223
	ESTATE_MELON_BOMB() : ESTATE(EFST_MELON_BOMB, "EFST_MELON_BOMB") {}
	virtual ~ESTATE_MELON_BOMB() {}
};

class ESTATE_BANANA_BOMB_SITDOWN_POSTDELAY : public ESTATE
{
public:
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B63D1
	// FUNCTION: fn_09821
	ESTATE_BANANA_BOMB_SITDOWN_POSTDELAY() : ESTATE(EFST_BANANA_BOMB_SITDOWN_POSTDELAY, "EFST_BANANA_BOMB_SITDOWN_POSTDELAY") {}
	virtual ~ESTATE_BANANA_BOMB_SITDOWN_POSTDELAY() {}
};

class ESTATE_BANANA_BOMB : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B6381
	// FUNCTION: fn_09820
	ESTATE_BANANA_BOMB() : ESTATE(EFST_BANANA_BOMB, "EFST_BANANA_BOMB") {}
	virtual ~ESTATE_BANANA_BOMB() {}
};

class ESTATE_BOOST500 : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B6A9C
	// FUNCTION: fn_09843
	ESTATE_BOOST500() : ESTATE(EFST_BOOST500, "EFST_BOOST500") {}
	virtual ~ESTATE_BOOST500() {}
};

class ESTATE_EXTRACT_WHITE_POTION_Z : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B977A
	// FUNCTION: fn_09987
	ESTATE_EXTRACT_WHITE_POTION_Z() : ESTATE(EFST_EXTRACT_WHITE_POTION_Z, "EFST_EXTRACT_WHITE_POTION_Z") {}
	virtual ~ESTATE_EXTRACT_WHITE_POTION_Z() {}
};

class ESTATE_FULL_SWING_K : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BA624
	// FUNCTION: fn_10034
	ESTATE_FULL_SWING_K() : ESTATE(EFST_FULL_SWING_K, "EFST_FULL_SWING_K") {}
	virtual ~ESTATE_FULL_SWING_K() {}
};

class ESTATE_LIFE_FORCE_F : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BD560
	// FUNCTION: fn_10185
	ESTATE_LIFE_FORCE_F() : ESTATE(EFST_LIFE_FORCE_F, "EFST_LIFE_FORCE_F") {}
	virtual ~ESTATE_LIFE_FORCE_F() {}
};

class ESTATE_MANA_PLUS : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BDCD9
	// FUNCTION: fn_10209
	ESTATE_MANA_PLUS() : ESTATE(EFST_MANA_PLUS, "EFST_MANA_PLUS") {}
	virtual ~ESTATE_MANA_PLUS() {}
};

class ESTATE_MUSTLE_M : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BEDF4
	// FUNCTION: fn_10264
	ESTATE_MUSTLE_M() : ESTATE(EFST_MUSTLE_M, "EFST_MUSTLE_M") {}
	virtual ~ESTATE_MUSTLE_M() {}
};

class ESTATE_PROMOTE_HEALTH_RESERCH : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C0794
	// FUNCTION: fn_10346
	ESTATE_PROMOTE_HEALTH_RESERCH() : ESTATE(EFST_PROMOTE_HEALTH_RESERCH, "EFST_PROMOTE_HEALTH_RESERCH") {}
	virtual ~ESTATE_PROMOTE_HEALTH_RESERCH() {}
};

class ESTATE_VITATA_500 : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C536E
	// FUNCTION: fn_10589
	ESTATE_VITATA_500() : ESTATE(EFST_VITATA_500, "EFST_VITATA_500") {}
	virtual ~ESTATE_VITATA_500() {}
};
