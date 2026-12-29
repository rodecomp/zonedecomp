// The Sorcerer's elementals' effect states (EStateTypeInfo3rd2_Elemental.cpp, base build PDB). EStateTypeInfoMgr.obj
// makes them.
#pragma once

#include <string>
#include <vector>
#include "EStateTypeInfo.h"

class ESTATE_WATER_BARRIER : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C54AE
	// FUNCTION: fn_10593
	ESTATE_WATER_BARRIER() : ESTATE(EFST_WATER_BARRIER, "EFST_WATER_BARRIER") {}
	virtual ~ESTATE_WATER_BARRIER() {}
};

class ESTATE_ZEPHYR : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C5DB2
	// FUNCTION: fn_10622
	ESTATE_ZEPHYR() : ESTATE(EFST_ZEPHYR, "EFST_ZEPHYR") {}
	virtual ~ESTATE_ZEPHYR() {}
};

class ESTATE_POWER_OF_GAIA : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C06A4
	// FUNCTION: fn_10343
	ESTATE_POWER_OF_GAIA() : ESTATE(EFST_POWER_OF_GAIA, "EFST_POWER_OF_GAIA") {}
	virtual ~ESTATE_POWER_OF_GAIA() {}
};

class ESTATE_EL_WAIT : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B8E79
	// FUNCTION: fn_09958
	ESTATE_EL_WAIT() : ESTATE(EFST_EL_WAIT, "EFST_EL_WAIT") {}
	virtual ~ESTATE_EL_WAIT() {}
};

class ESTATE_EL_COST : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B8D39
	// FUNCTION: fn_09954
	ESTATE_EL_COST() : ESTATE(EFST_EL_COST, "EFST_EL_COST") {}
	virtual ~ESTATE_EL_COST() {}
};

class ESTATE_EL_PASSIVE : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B8E29
	// FUNCTION: fn_09957
	ESTATE_EL_PASSIVE() : ESTATE(EFST_EL_PASSIVE, "EFST_EL_PASSIVE") {}
	virtual ~ESTATE_EL_PASSIVE() {}
};

class ESTATE_PYROTECHNIC : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C0E03
	// FUNCTION: fn_10367
	ESTATE_PYROTECHNIC() : ESTATE(EFST_PYROTECHNIC, "EFST_PYROTECHNIC") {}
	virtual ~ESTATE_PYROTECHNIC() {}
};

class ESTATE_PYROTECHNIC_OPTION : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C0E53
	// FUNCTION: fn_10368
	ESTATE_PYROTECHNIC_OPTION() : ESTATE(EFST_PYROTECHNIC_OPTION, "EFST_PYROTECHNIC_OPTION") {}
	virtual ~ESTATE_PYROTECHNIC_OPTION() {}
};

class ESTATE_HEATER : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BBDF1
	// FUNCTION: fn_10110
	ESTATE_HEATER() : ESTATE(EFST_HEATER, "EFST_HEATER") {}
	virtual ~ESTATE_HEATER() {}
};

class ESTATE_HEATER_OPTION : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BBE41
	// FUNCTION: fn_10111
	ESTATE_HEATER_OPTION() : ESTATE(EFST_HEATER_OPTION, "EFST_HEATER_OPTION") {}
	virtual ~ESTATE_HEATER_OPTION() {}
};

class ESTATE_TROPIC : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C4D34
	// FUNCTION: fn_10569
	ESTATE_TROPIC() : ESTATE(EFST_TROPIC, "EFST_TROPIC") {}
	virtual ~ESTATE_TROPIC() {}
};

class ESTATE_TROPIC_OPTION : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C4D84
	// FUNCTION: fn_10570
	ESTATE_TROPIC_OPTION() : ESTATE(EFST_TROPIC_OPTION, "EFST_TROPIC_OPTION") {}
	virtual ~ESTATE_TROPIC_OPTION() {}
};

class ESTATE_AQUAPLAY : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B5B2C
	// FUNCTION: fn_09793
	ESTATE_AQUAPLAY() : ESTATE(EFST_AQUAPLAY, "EFST_AQUAPLAY") {}
	virtual ~ESTATE_AQUAPLAY() {}
};

class ESTATE_AQUAPLAY_OPTION : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B5B7C
	// FUNCTION: fn_09794
	ESTATE_AQUAPLAY_OPTION() : ESTATE(EFST_AQUAPLAY_OPTION, "EFST_AQUAPLAY_OPTION") {}
	virtual ~ESTATE_AQUAPLAY_OPTION() {}
};

class ESTATE_COOLER : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B7716
	// FUNCTION: fn_09883
	ESTATE_COOLER() : ESTATE(EFST_COOLER, "EFST_COOLER") {}
	virtual ~ESTATE_COOLER() {}
};

class ESTATE_COOLER_OPTION : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B7766
	// FUNCTION: fn_09884
	ESTATE_COOLER_OPTION() : ESTATE(EFST_COOLER_OPTION, "EFST_COOLER_OPTION") {}
	virtual ~ESTATE_COOLER_OPTION() {}
};

class ESTATE_CHILLY_AIR : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B7179
	// FUNCTION: fn_09865
	ESTATE_CHILLY_AIR() : ESTATE(EFST_CHILLY_AIR, "EFST_CHILLY_AIR") {}
	virtual ~ESTATE_CHILLY_AIR() {}
};

class ESTATE_CHILLY_AIR_OPTION : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B71C9
	// FUNCTION: fn_09866
	ESTATE_CHILLY_AIR_OPTION() : ESTATE(EFST_CHILLY_AIR_OPTION, "EFST_CHILLY_AIR_OPTION") {}
	virtual ~ESTATE_CHILLY_AIR_OPTION() {}
};

class ESTATE_GUST : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BB711
	// FUNCTION: fn_10088
	ESTATE_GUST() : ESTATE(EFST_GUST, "EFST_GUST") {}
	virtual ~ESTATE_GUST() {}
};

class ESTATE_GUST_OPTION : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BB761
	// FUNCTION: fn_10089
	ESTATE_GUST_OPTION() : ESTATE(EFST_GUST_OPTION, "EFST_GUST_OPTION") {}
	virtual ~ESTATE_GUST_OPTION() {}
};

class ESTATE_BLAST : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B6872
	// FUNCTION: fn_09836
	ESTATE_BLAST() : ESTATE(EFST_BLAST, "EFST_BLAST") {}
	virtual ~ESTATE_BLAST() {}
};

class ESTATE_BLAST_OPTION : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B68C2
	// FUNCTION: fn_09837
	ESTATE_BLAST_OPTION() : ESTATE(EFST_BLAST_OPTION, "EFST_BLAST_OPTION") {}
	virtual ~ESTATE_BLAST_OPTION() {}
};

class ESTATE_WILD_STORM : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C5905
	// FUNCTION: fn_10607
	ESTATE_WILD_STORM() : ESTATE(EFST_WILD_STORM, "EFST_WILD_STORM") {}
	virtual ~ESTATE_WILD_STORM() {}
};

class ESTATE_WILD_STORM_OPTION : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C5955
	// FUNCTION: fn_10608
	ESTATE_WILD_STORM_OPTION() : ESTATE(EFST_WILD_STORM_OPTION, "EFST_WILD_STORM_OPTION") {}
	virtual ~ESTATE_WILD_STORM_OPTION() {}
};

class ESTATE_PETROLOGY : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C02ED
	// FUNCTION: fn_10331
	ESTATE_PETROLOGY() : ESTATE(EFST_PETROLOGY, "EFST_PETROLOGY") {}
	virtual ~ESTATE_PETROLOGY() {}
};

class ESTATE_PETROLOGY_OPTION : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C033D
	// FUNCTION: fn_10332
	ESTATE_PETROLOGY_OPTION() : ESTATE(EFST_PETROLOGY_OPTION, "EFST_PETROLOGY_OPTION") {}
	virtual ~ESTATE_PETROLOGY_OPTION() {}
};

class ESTATE_CURSED_SOIL : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B7AD6
	// FUNCTION: fn_09895
	ESTATE_CURSED_SOIL() : ESTATE(EFST_CURSED_SOIL, "EFST_CURSED_SOIL") {}
	virtual ~ESTATE_CURSED_SOIL() {}
};

class ESTATE_CURSED_SOIL_OPTION : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B7B26
	// FUNCTION: fn_09896
	ESTATE_CURSED_SOIL_OPTION() : ESTATE(EFST_CURSED_SOIL_OPTION, "EFST_CURSED_SOIL_OPTION") {}
	virtual ~ESTATE_CURSED_SOIL_OPTION() {}
};

class ESTATE_UPHEAVAL : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C513E
	// FUNCTION: fn_10582
	ESTATE_UPHEAVAL() : ESTATE(EFST_UPHEAVAL, "EFST_UPHEAVAL") {}
	virtual ~ESTATE_UPHEAVAL() {}
};

class ESTATE_UPHEAVAL_OPTION : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C518E
	// FUNCTION: fn_10583
	ESTATE_UPHEAVAL_OPTION() : ESTATE(EFST_UPHEAVAL_OPTION, "EFST_UPHEAVAL_OPTION") {}
	virtual ~ESTATE_UPHEAVAL_OPTION() {}
};

class ESTATE_EL_DEFENSIVE : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B8D89
	// FUNCTION: fn_09955
	ESTATE_EL_DEFENSIVE() : ESTATE(EFST_EL_DEFENSIVE, "EFST_EL_DEFENSIVE") {}
	virtual ~ESTATE_EL_DEFENSIVE() {}
};

class ESTATE_CIRCLE_OF_FIRE : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B73F9
	// FUNCTION: fn_09873
	ESTATE_CIRCLE_OF_FIRE() : ESTATE(EFST_CIRCLE_OF_FIRE, "EFST_CIRCLE_OF_FIRE") {}
	virtual ~ESTATE_CIRCLE_OF_FIRE() {}
};

class ESTATE_FIRE_CLOAK : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B9A47
	// FUNCTION: fn_09996
	ESTATE_FIRE_CLOAK() : ESTATE(EFST_FIRE_CLOAK, "EFST_FIRE_CLOAK") {}
	virtual ~ESTATE_FIRE_CLOAK() {}
};

class ESTATE_FIRE_CLOAK_OPTION : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B9A97
	// FUNCTION: fn_09997
	ESTATE_FIRE_CLOAK_OPTION() : ESTATE(EFST_FIRE_CLOAK_OPTION, "EFST_FIRE_CLOAK_OPTION") {}
	virtual ~ESTATE_FIRE_CLOAK_OPTION() {}
};

class ESTATE_WATER_SCREEN : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C55EE
	// FUNCTION: fn_10597
	ESTATE_WATER_SCREEN() : ESTATE(EFST_WATER_SCREEN, "EFST_WATER_SCREEN") {}
	virtual ~ESTATE_WATER_SCREEN() {}
};

class ESTATE_WATER_SCREEN_OPTION : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C563E
	// FUNCTION: fn_10598
	ESTATE_WATER_SCREEN_OPTION() : ESTATE(EFST_WATER_SCREEN_OPTION, "EFST_WATER_SCREEN_OPTION") {}
	virtual ~ESTATE_WATER_SCREEN_OPTION() {}
};

class ESTATE_WATER_DROP : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C54FE
	// FUNCTION: fn_10594
	ESTATE_WATER_DROP() : ESTATE(EFST_WATER_DROP, "EFST_WATER_DROP") {}
	virtual ~ESTATE_WATER_DROP() {}
};

class ESTATE_WATER_DROP_OPTION : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C554E
	// FUNCTION: fn_10595
	ESTATE_WATER_DROP_OPTION() : ESTATE(EFST_WATER_DROP_OPTION, "EFST_WATER_DROP_OPTION") {}
	virtual ~ESTATE_WATER_DROP_OPTION() {}
};

class ESTATE_WIND_STEP : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C5AE2
	// FUNCTION: fn_10613
	ESTATE_WIND_STEP() : ESTATE(EFST_WIND_STEP, "EFST_WIND_STEP") {}
	virtual ~ESTATE_WIND_STEP() {}
};

class ESTATE_WIND_STEP_OPTION : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C5B32
	// FUNCTION: fn_10614
	ESTATE_WIND_STEP_OPTION() : ESTATE(EFST_WIND_STEP_OPTION, "EFST_WIND_STEP_OPTION") {}
	virtual ~ESTATE_WIND_STEP_OPTION() {}
};

class ESTATE_WIND_CURTAIN : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C59F2
	// FUNCTION: fn_10610
	ESTATE_WIND_CURTAIN() : ESTATE(EFST_WIND_CURTAIN, "EFST_WIND_CURTAIN") {}
	virtual ~ESTATE_WIND_CURTAIN() {}
};

class ESTATE_WIND_CURTAIN_OPTION : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C5A42
	// FUNCTION: fn_10611
	ESTATE_WIND_CURTAIN_OPTION() : ESTATE(EFST_WIND_CURTAIN_OPTION, "EFST_WIND_CURTAIN_OPTION") {}
	virtual ~ESTATE_WIND_CURTAIN_OPTION() {}
};

class ESTATE_SOLID_SKIN : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C2BFC
	// FUNCTION: fn_10463
	ESTATE_SOLID_SKIN() : ESTATE(EFST_SOLID_SKIN, "EFST_SOLID_SKIN") {}
	virtual ~ESTATE_SOLID_SKIN() {}
};

class ESTATE_SOLID_SKIN_OPTION : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C2C4C
	// FUNCTION: fn_10464
	ESTATE_SOLID_SKIN_OPTION() : ESTATE(EFST_SOLID_SKIN_OPTION, "EFST_SOLID_SKIN_OPTION") {}
	virtual ~ESTATE_SOLID_SKIN_OPTION() {}
};

class ESTATE_STONE_SHIELD : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C3D50
	// FUNCTION: fn_10518
	ESTATE_STONE_SHIELD() : ESTATE(EFST_STONE_SHIELD, "EFST_STONE_SHIELD") {}
	virtual ~ESTATE_STONE_SHIELD() {}
};

class ESTATE_STONE_SHIELD_OPTION : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C3DA0
	// FUNCTION: fn_10519
	ESTATE_STONE_SHIELD_OPTION() : ESTATE(EFST_STONE_SHIELD_OPTION, "EFST_STONE_SHIELD_OPTION") {}
	virtual ~ESTATE_STONE_SHIELD_OPTION() {}
};

class ESTATE_EL_OFFENSIVE : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B8DD9
	// FUNCTION: fn_09956
	ESTATE_EL_OFFENSIVE() : ESTATE(EFST_EL_OFFENSIVE, "EFST_EL_OFFENSIVE") {}
	virtual ~ESTATE_EL_OFFENSIVE() {}
};

class ESTATE_TIDAL_WEAPON : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C4AB7
	// FUNCTION: fn_10561
	ESTATE_TIDAL_WEAPON() : ESTATE(EFST_TIDAL_WEAPON, "EFST_TIDAL_WEAPON") {}
	virtual ~ESTATE_TIDAL_WEAPON() {}
};

class ESTATE_TIDAL_WEAPON_OPTION : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C4B07
	// FUNCTION: fn_10562
	ESTATE_TIDAL_WEAPON_OPTION() : ESTATE(EFST_TIDAL_WEAPON_OPTION, "EFST_TIDAL_WEAPON_OPTION") {}
	virtual ~ESTATE_TIDAL_WEAPON_OPTION() {}
};

class ESTATE_ROCK_CRUSHER : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C1EDC
	// FUNCTION: fn_10421
	ESTATE_ROCK_CRUSHER() : ESTATE(EFST_ROCK_CRUSHER, "EFST_ROCK_CRUSHER") {}
	virtual ~ESTATE_ROCK_CRUSHER() {}
};

class ESTATE_ROCK_CRUSHER_ATK : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C1F2C
	// FUNCTION: fn_10422
	ESTATE_ROCK_CRUSHER_ATK() : ESTATE(EFST_ROCK_CRUSHER_ATK, "EFST_ROCK_CRUSHER_ATK") {}
	virtual ~ESTATE_ROCK_CRUSHER_ATK() {}
};
