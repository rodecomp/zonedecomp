// Effect states of own/EStateTypeInfo.obj. Overrides
// EStateTypeInfoMgr.obj makes them.
#pragma once

#include <string>
#include <vector>
#include "EStateTypeInfo.h"

class CPC;
class CCharacter;

class ESTATE_RENOVATIO : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C12AD
	// FUNCTION: fn_10382
	ESTATE_RENOVATIO() : ESTATE(EFST_RENOVATIO, "EFST_RENOVATIO") {}
	virtual ~ESTATE_RENOVATIO() {}
};

class ESTATE_ADORAMUS : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B53EF
	// FUNCTION: fn_09770
	ESTATE_ADORAMUS() : ESTATE(EFST_ADORAMUS, "EFST_ADORAMUS") {}
	// OFFSET: 0x005C6087
	// FUNCTION: fn_10631
	virtual ~ESTATE_ADORAMUS() {}
};

class ESTATE_INVISIBILITY : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BCA62
	// FUNCTION: fn_10150
	ESTATE_INVISIBILITY() : ESTATE(EFST_INVISIBILITY, "EFST_INVISIBILITY") {}
	virtual ~ESTATE_INVISIBILITY() {}
};

class ESTATE_SHIELDSPELL_DEF : public ESTATE
{
public:
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C25C5
	// FUNCTION: fn_10443
	ESTATE_SHIELDSPELL_DEF() : ESTATE(EFST_SHIELDSPELL_DEF, "EFST_SHIELDSPELL_DEF") {}
	virtual ~ESTATE_SHIELDSPELL_DEF() {}
};

class ESTATE_SHIELDSPELL_MDEF : public ESTATE
{
public:
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C2615
	// FUNCTION: fn_10444
	ESTATE_SHIELDSPELL_MDEF() : ESTATE(EFST_SHIELDSPELL_MDEF, "EFST_SHIELDSPELL_MDEF") {}
	virtual ~ESTATE_SHIELDSPELL_MDEF() {}
};

class ESTATE_SHIELDSPELL_REF : public ESTATE
{
public:
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C2665
	// FUNCTION: fn_10445
	ESTATE_SHIELDSPELL_REF() : ESTATE(EFST_SHIELDSPELL_REF, "EFST_SHIELDSPELL_REF") {}
	virtual ~ESTATE_SHIELDSPELL_REF() {}
};

class ESTATE_PRESTIGE : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C0744
	// FUNCTION: fn_10345
	ESTATE_PRESTIGE() : ESTATE(EFST_PRESTIGE, "EFST_PRESTIGE") {}
	virtual ~ESTATE_PRESTIGE() {}
};

class ESTATE_BANDING : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B6421
	// FUNCTION: fn_09822
	ESTATE_BANDING() : ESTATE(EFST_BANDING, "EFST_BANDING") {}
	virtual ~ESTATE_BANDING() {}
};

class ESTATE_BANDING_DEFENCE : public ESTATE
{
public:
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B6471
	// FUNCTION: fn_09823
	ESTATE_BANDING_DEFENCE() : ESTATE(EFST_BANDING_DEFENCE, "EFST_BANDING_DEFENCE") {}
	virtual ~ESTATE_BANDING_DEFENCE() {}
};

class ESTATE_EARTHDRIVE : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B8B57
	// FUNCTION: fn_09948
	ESTATE_EARTHDRIVE() : ESTATE(EFST_EARTHDRIVE, "EFST_EARTHDRIVE") {}
	virtual ~ESTATE_EARTHDRIVE() {}
};

class ESTATE_INSPIRATION : public ESTATE
{
public:
	// The third value: the base level above the job level
	static int GetVAL3(const int in_BaseLevel, const int in_JobLevel) { return (in_BaseLevel << 16) + in_JobLevel; }
	static int GetVAL3BaseLevel(const int in_VAL3) { return (in_VAL3 >> 16) & 0xffff; }
	static int GetVAL3JobLevel(const int in_VAL3) { return in_VAL3 & 0xffff; }
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BC975
	// FUNCTION: fn_10147
	ESTATE_INSPIRATION() : ESTATE(EFST_INSPIRATION, "EFST_INSPIRATION") {}
	virtual ~ESTATE_INSPIRATION() {}

};

class ESTATE_RAISINGDRAGON : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C1080
	// FUNCTION: fn_10375
	ESTATE_RAISINGDRAGON() : ESTATE(EFST_RAISINGDRAGON, "EFST_RAISINGDRAGON") {}
	virtual ~ESTATE_RAISINGDRAGON() {}
};

class ESTATE_LIGHTNINGWALK : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	static bool Invoke(CPC* in_cpPlayer, CCharacter* in_cpAttacker, int in_SKID);
	// OFFSET: 0x005BD5B0
	// FUNCTION: fn_10186
	ESTATE_LIGHTNINGWALK() : ESTATE(EFST_LIGHTNINGWALK, "EFST_LIGHTNINGWALK") {}
	virtual ~ESTATE_LIGHTNINGWALK() {}
};

class ESTATE_FALLENEMPIRE : public ESTATE
{
public:
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B9867
	// FUNCTION: fn_09990
	ESTATE_FALLENEMPIRE() : ESTATE(EFST_FALLENEMPIRE, "EFST_FALLENEMPIRE") {}
	virtual ~ESTATE_FALLENEMPIRE() {}
};

class ESTATE_GENTLETOUCH_CHANGE : public ESTATE
{
public:
	// The second value: STR above DEX; the third: the target's AGI above INT
	static int GetVal2(const short in_STR, const short in_DEX) { return (in_STR << 16) + in_DEX; }
	static short GetVal2STR(const int in_Val2) { return (short)(in_Val2 >> 16); }
	static short GetVal2DEX(const int in_Val2) { return (short)in_Val2; }
	static int GetVal3(const short in_AGI, const short in_INT) { return (in_AGI << 16) + in_INT; }
	static short GetVal3INT(const int in_Val3) { return (short)in_Val3; }
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BA955
	// FUNCTION: fn_10044
	ESTATE_GENTLETOUCH_CHANGE() : ESTATE(EFST_GENTLETOUCH_CHANGE, "EFST_GENTLETOUCH_CHANGE") {}
	virtual ~ESTATE_GENTLETOUCH_CHANGE() {}
};

class ESTATE_GENTLETOUCH_REVITALIZE : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BA9F5
	// FUNCTION: fn_10046
	ESTATE_GENTLETOUCH_REVITALIZE() : ESTATE(EFST_GENTLETOUCH_REVITALIZE, "EFST_GENTLETOUCH_REVITALIZE") {}
	virtual ~ESTATE_GENTLETOUCH_REVITALIZE() {}
};

class ESTATE_ODINS_POWER : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BF798
	// FUNCTION: fn_10295
	ESTATE_ODINS_POWER() : ESTATE(EFST_ODINS_POWER, "EFST_ODINS_POWER") {}
	virtual ~ESTATE_ODINS_POWER() {}
};

class ESTATE_ALL_RIDING : public ESTATE
{
public:
	// OFFSET: 0x005B56D0
	// FUNCTION: fn_09779
	ESTATE_ALL_RIDING() : ESTATE(EFST_ALL_RIDING, "EFST_ALL_RIDING") {}
	// OFFSET: 0x005C6212
	// FUNCTION: fn_10636
	virtual ~ESTATE_ALL_RIDING() {}
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_BEER_BOTTLE_CAP : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B664B
	// FUNCTION: fn_09829
	ESTATE_BEER_BOTTLE_CAP() : ESTATE(EFST_BEER_BOTTLE_CAP, "EFST_BEER_BOTTLE_CAP") {}
	virtual ~ESTATE_BEER_BOTTLE_CAP() {}
};

class ESTATE_MONSTER_TRANSFORM : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	// OFFSET: 0x005BE53A
	// FUNCTION: fn_10236
	ESTATE_MONSTER_TRANSFORM() : ESTATE(EFST_MONSTER_TRANSFORM, "EFST_MONSTER_TRANSFORM") {}
	virtual ~ESTATE_MONSTER_TRANSFORM() {}
};

class ESTATE_ATTHASTE_CASH : public ESTATE
{
public:
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B6113
	// FUNCTION: fn_09812
	ESTATE_ATTHASTE_CASH() : ESTATE(EFST_ATTHASTE_CASH, "EFST_ATTHASTE_CASH") {}
	virtual ~ESTATE_ATTHASTE_CASH() {}
};

class ESTATE_SOULLINK : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C2F6C
	// FUNCTION: fn_10474
	ESTATE_SOULLINK() : ESTATE(EFST_SOULLINK, "EFST_SOULLINK") {}
	virtual ~ESTATE_SOULLINK() {}
};

class ESTATE_GM_BATTLE : public ESTATE_SCRIPT
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	// OFFSET: 0x005BAF42
	// FUNCTION: fn_10063
	ESTATE_GM_BATTLE() : ESTATE_SCRIPT(EFST_GM_BATTLE, "EFST_GM_BATTLE") {}
	virtual ~ESTATE_GM_BATTLE() {}
};

class ESTATE_GM_BATTLE2 : public ESTATE_SCRIPT
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	// OFFSET: 0x005BAEF2
	// FUNCTION: fn_10062
	ESTATE_GM_BATTLE2() : ESTATE_SCRIPT(EFST_GM_BATTLE2, "EFST_GM_BATTLE2") {}
	virtual ~ESTATE_GM_BATTLE2() {}
};

class ESTATE_ON_PUSH_CART : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BF8D8
	// FUNCTION: fn_10299
	ESTATE_ON_PUSH_CART() : ESTATE(EFST_ON_PUSH_CART, "EFST_ON_PUSH_CART") {}
	virtual ~ESTATE_ON_PUSH_CART() {}
};

class ESTATE_MOVHASTE_INFINITY : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual bool ResetCheckup(CActor* in_cpActor, int in_Val, EFFECTIVE_INFO* in_pInfo);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BE76A
	// FUNCTION: fn_10243
	ESTATE_MOVHASTE_INFINITY() : ESTATE(EFST_MOVHASTE_INFINITY, "EFST_MOVHASTE_INFINITY") {}
	virtual ~ESTATE_MOVHASTE_INFINITY() {}
};

class ESTATE_SUPER_STAR : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	// OFFSET: 0x005C447A
	// FUNCTION: fn_10541
	ESTATE_SUPER_STAR() : ESTATE(EFST_SUPER_STAR, "EFST_SUPER_STAR") {}
	virtual ~ESTATE_SUPER_STAR() {}
};

class ESTATE_SWING : public ESTATE
{
public:
	// FOLDED: fn_12173
	virtual RESET_EFST_TYPE IsWANDERERandMINSTRELoverlapDeny() const { return (RESET_EFST_TYPE)11; }
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C465A
	// FUNCTION: fn_10547
	ESTATE_SWING() : ESTATE(EFST_SWING, "EFST_SWING") {}
	virtual ~ESTATE_SWING() {}
};

class ESTATE_CURSEDCIRCLE_ATKER : public ESTATE
{
public:
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B7A36
	// FUNCTION: fn_09893
	ESTATE_CURSEDCIRCLE_ATKER() : ESTATE(EFST_CURSEDCIRCLE_ATKER, "EFST_CURSEDCIRCLE_ATKER") {}
	virtual ~ESTATE_CURSEDCIRCLE_ATKER() {}
};
