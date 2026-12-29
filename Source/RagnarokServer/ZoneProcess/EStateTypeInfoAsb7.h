// ASB7's effect states that ASB6 does not have (172 of them; ids and classes measured in ASB7's EStateTypeInfoMgr::Create
// and its virtual tables). EStateTypeInfoAsb7.inc has their functions.
#pragma once

#include "AegisBuilds.h"

#include "EStateTypeInfo.h"
#include "ZoneEnums.h"

#define AEGIS_ASB7_STATE(in_Name) \
	class ESTATE_##in_Name : public ESTATE \
	{ \
	public: \
		ESTATE_##in_Name() : ESTATE(EFST_##in_Name, "EFST_" #in_Name) {} \
		virtual ~ESTATE_##in_Name() {} \
	}

#define AEGIS_ASB7_SCRIPT_STATE(in_Name) \
	class ESTATE_##in_Name : public ESTATE_SCRIPT \
	{ \
	public: \
		ESTATE_##in_Name() : ESTATE_SCRIPT(EFST_##in_Name, "EFST_" #in_Name) {} \
		virtual ~ESTATE_##in_Name() {} \
	}

// states whose work is in the effect scripts
// OFFSET: 0x005BADB5
// FUNCTION: fn_10058
AEGIS_ASB7_SCRIPT_STATE(GLASTHEIM_TRANS);
// OFFSET: 0x005B65FB
// FUNCTION: fn_09828
AEGIS_ASB7_SCRIPT_STATE(BEEF_RIB_STEW);
// OFFSET: 0x005C0607
// FUNCTION: fn_10341
AEGIS_ASB7_SCRIPT_STATE(PORK_RIB_STEW);
// OFFSET: 0x005B7269
// FUNCTION: fn_09868
AEGIS_ASB7_SCRIPT_STATE(CHUSEOK_MONDAY);
// OFFSET: 0x005B7309
// FUNCTION: fn_09870
AEGIS_ASB7_SCRIPT_STATE(CHUSEOK_TUESDAY);
// OFFSET: 0x005B7359
// FUNCTION: fn_09871
AEGIS_ASB7_SCRIPT_STATE(CHUSEOK_WEDNESDAY);
// OFFSET: 0x005B72B9
// FUNCTION: fn_09869
AEGIS_ASB7_SCRIPT_STATE(CHUSEOK_THURSDAY);
// OFFSET: 0x005B7219
// FUNCTION: fn_09867
AEGIS_ASB7_SCRIPT_STATE(CHUSEOK_FRIDAY);
// OFFSET: 0x005B73A9
// FUNCTION: fn_09872
AEGIS_ASB7_SCRIPT_STATE(CHUSEOK_WEEKEND);
// OFFSET: 0x005BCE36
// FUNCTION: fn_10162
AEGIS_ASB7_SCRIPT_STATE(JUMPINGCLAN);
// OFFSET: 0x005BEC64
// FUNCTION: fn_10259
AEGIS_ASB7_SCRIPT_STATE(MTF_RANGEATK2);
// OFFSET: 0x005BE804
// FUNCTION: fn_10245
AEGIS_ASB7_SCRIPT_STATE(MTF_ASPD2);
// OFFSET: 0x005BEA84
// FUNCTION: fn_10253
AEGIS_ASB7_SCRIPT_STATE(MTF_MATK2);
// OFFSET: 0x005C410A
// FUNCTION: fn_10530
AEGIS_ASB7_SCRIPT_STATE(SUMMEREVENT01);
// OFFSET: 0x005C415A
// FUNCTION: fn_10531
AEGIS_ASB7_SCRIPT_STATE(SUMMEREVENT02);
// OFFSET: 0x005C41AA
// FUNCTION: fn_10532
AEGIS_ASB7_SCRIPT_STATE(SUMMEREVENT03);
// OFFSET: 0x005C41FA
// FUNCTION: fn_10533
AEGIS_ASB7_SCRIPT_STATE(SUMMEREVENT04);
// OFFSET: 0x005C424A
// FUNCTION: fn_10534
AEGIS_ASB7_SCRIPT_STATE(SUMMEREVENT05);
// OFFSET: 0x005BD795
// FUNCTION: fn_10192
AEGIS_ASB7_SCRIPT_STATE(LIMIT_POWER_BOOSTER);
// OFFSET: 0x005B92D0
// FUNCTION: fn_09972
AEGIS_ASB7_SCRIPT_STATE(EP16_DEF);
// OFFSET: 0x005B87EA
// FUNCTION: fn_09937
AEGIS_ASB7_SCRIPT_STATE(DORAM_BUF_01);
// OFFSET: 0x005B883A
// FUNCTION: fn_09938
AEGIS_ASB7_SCRIPT_STATE(DORAM_BUF_02);
// OFFSET: 0x005B9280
// FUNCTION: fn_09971
AEGIS_ASB7_SCRIPT_STATE(EP16_2_BUFF_SS);
// OFFSET: 0x005B9230
// FUNCTION: fn_09970
AEGIS_ASB7_SCRIPT_STATE(EP16_2_BUFF_SC);
// OFFSET: 0x005B91E0
// FUNCTION: fn_09969
AEGIS_ASB7_SCRIPT_STATE(EP16_2_BUFF_AC);
// OFFSET: 0x005C47EA
// FUNCTION: fn_10552
AEGIS_ASB7_SCRIPT_STATE(S_MANAPOTION);
// OFFSET: 0x005BF0C4
// FUNCTION: fn_10273
AEGIS_ASB7_SCRIPT_STATE(M_DEFSCROLL);
// OFFSET: 0x005B5F83
// FUNCTION: fn_09807
AEGIS_ASB7_SCRIPT_STATE(AS_RAGGED_GOLEM_CARD);
// OFFSET: 0x005BD420
// FUNCTION: fn_10181
AEGIS_ASB7_SCRIPT_STATE(LHZ_DUN_N1);
// OFFSET: 0x005BD470
// FUNCTION: fn_10182
AEGIS_ASB7_SCRIPT_STATE(LHZ_DUN_N2);
// OFFSET: 0x005BD4C0
// FUNCTION: fn_10183
AEGIS_ASB7_SCRIPT_STATE(LHZ_DUN_N3);
// OFFSET: 0x005BD510
// FUNCTION: fn_10184
AEGIS_ASB7_SCRIPT_STATE(LHZ_DUN_N4);
// OFFSET: 0x005C31E9
// FUNCTION: fn_10482
AEGIS_ASB7_SCRIPT_STATE(SPECIALCOOKIE);
// OFFSET: 0x005BAEA2
// FUNCTION: fn_10061
AEGIS_ASB7_SCRIPT_STATE(GLORY_OF_RETURN);
// OFFSET: 0x005B60C3
// FUNCTION: fn_09811
AEGIS_ASB7_SCRIPT_STATE(ATK_POPCORN);
// OFFSET: 0x005BDFA6
// FUNCTION: fn_10218
AEGIS_ASB7_SCRIPT_STATE(MATK_POPCORN);
// OFFSET: 0x005B5D0C
// FUNCTION: fn_09799
AEGIS_ASB7_SCRIPT_STATE(ASPD_POPCORN);
// OFFSET: 0x005BC8D5
// FUNCTION: fn_10145
AEGIS_ASB7_SCRIPT_STATE(INFINITY_DRINK);
// OFFSET: 0x005BC2EE
// FUNCTION: fn_10126
AEGIS_ASB7_SCRIPT_STATE(HUNTING_EVENT);
// OFFSET: 0x005B95ED
// FUNCTION: fn_09982
AEGIS_ASB7_SCRIPT_STATE(EXPDROPUP);
// OFFSET: 0x005C4F0E
// FUNCTION: fn_10575
AEGIS_ASB7_SCRIPT_STATE(TW_NEWYEAR_EVENT);
// OFFSET: 0x005C49C7
// FUNCTION: fn_10558
AEGIS_ASB7_SCRIPT_STATE(TEST_KR01);
// OFFSET: 0x005B954D
// FUNCTION: fn_09980
AEGIS_ASB7_SCRIPT_STATE(EXCLUSIVE_RECEIVEITEM);
// OFFSET: 0x005B94FD
// FUNCTION: fn_09979
AEGIS_ASB7_SCRIPT_STATE(EXCLUSIVE_PLUSEXP);
// OFFSET: 0x005C45BA
// FUNCTION: fn_10545
AEGIS_ASB7_SCRIPT_STATE(SWEETSFAIR_ATK);
// OFFSET: 0x005C460A
// FUNCTION: fn_10546
AEGIS_ASB7_SCRIPT_STATE(SWEETSFAIR_MATK);
// OFFSET: 0x005B9D17
// FUNCTION: fn_10005
AEGIS_ASB7_SCRIPT_STATE(FLOWER_LEAF2);
// OFFSET: 0x005B9D67
// FUNCTION: fn_10006
AEGIS_ASB7_SCRIPT_STATE(FLOWER_LEAF3);
// OFFSET: 0x005B9DB7
// FUNCTION: fn_10007
AEGIS_ASB7_SCRIPT_STATE(FLOWER_LEAF4);
// OFFSET: 0x005BEE44
// FUNCTION: fn_10265
AEGIS_ASB7_SCRIPT_STATE(MVPCARD_KIEL);

// marks without functions of their own
// OFFSET: 0x005B75D9
// FUNCTION: fn_09879
AEGIS_ASB7_STATE(CLOWN_N_GYPSY_CARD);
// OFFSET: 0x005BF928
// FUNCTION: fn_10300
AEGIS_ASB7_STATE(OPEN_NPC_MARKET);
// OFFSET: 0x005B9CC7
// FUNCTION: fn_10004
AEGIS_ASB7_STATE(FLOWERSMOKE);
// OFFSET: 0x005B7C16
// FUNCTION: fn_09899
AEGIS_ASB7_STATE(DAILYSENDMAILCNT);
// OFFSET: 0x005C4B57
// FUNCTION: fn_10563
AEGIS_ASB7_STATE(TIME_ACCESSORY);
// OFFSET: 0x005C143D
// FUNCTION: fn_10387
AEGIS_ASB7_STATE(RESIST_PROPERTY_NOTHING);
// OFFSET: 0x005C15CD
// FUNCTION: fn_10392
AEGIS_ASB7_STATE(RESIST_PROPERTY_WATER);
// OFFSET: 0x005C13ED
// FUNCTION: fn_10386
AEGIS_ASB7_STATE(RESIST_PROPERTY_GROUND);
// OFFSET: 0x005C139D
// FUNCTION: fn_10385
AEGIS_ASB7_STATE(RESIST_PROPERTY_FIRE);
// OFFSET: 0x005C161D
// FUNCTION: fn_10393
AEGIS_ASB7_STATE(RESIST_PROPERTY_WIND);
// OFFSET: 0x005C148D
// FUNCTION: fn_10388
AEGIS_ASB7_STATE(RESIST_PROPERTY_POISON);
// OFFSET: 0x005C14DD
// FUNCTION: fn_10389
AEGIS_ASB7_STATE(RESIST_PROPERTY_SAINT);
// OFFSET: 0x005C134D
// FUNCTION: fn_10384
AEGIS_ASB7_STATE(RESIST_PROPERTY_DARKNESS);
// OFFSET: 0x005C152D
// FUNCTION: fn_10390
AEGIS_ASB7_STATE(RESIST_PROPERTY_TELEKINESIS);
// OFFSET: 0x005C157D
// FUNCTION: fn_10391
AEGIS_ASB7_STATE(RESIST_PROPERTY_UNDEAD);
// OFFSET: 0x005C4E21
// FUNCTION: fn_10572
AEGIS_ASB7_STATE(TUNAPARTY);
// OFFSET: 0x005C1A32
// FUNCTION: fn_10406
AEGIS_ASB7_STATE(REUSE_LIMIT_MG);
// OFFSET: 0x005C1B22
// FUNCTION: fn_10409
AEGIS_ASB7_STATE(REUSE_LIMIT_PEPO_MD);
// OFFSET: 0x005BCED6
// FUNCTION: fn_10164
AEGIS_ASB7_STATE(KAFRA_STORE);
// OFFSET: 0x005C16C2
// FUNCTION: fn_10395
AEGIS_ASB7_STATE(REUSE_ABBYS);
// OFFSET: 0x005BB61C
// FUNCTION: fn_10085
AEGIS_ASB7_STATE(GS_MAGICAL_BULLET);
// OFFSET: 0x005B98B7
// FUNCTION: fn_09991
AEGIS_ASB7_STATE(FALLEN_ANGEL);
// OFFSET: 0x005C1A82
// FUNCTION: fn_10407
AEGIS_ASB7_STATE(REUSE_LIMIT_MOVEPOINT);
// OFFSET: 0x005B5E46
// FUNCTION: fn_09803
AEGIS_ASB7_STATE(ASSISTANT_VENDING);
// OFFSET: 0x005B5DF6
// FUNCTION: fn_09802
AEGIS_ASB7_STATE(ASSISTANT_BUYING);
// OFFSET: 0x005B86FD
// FUNCTION: fn_09934
AEGIS_ASB7_STATE(DIMENSION);
// OFFSET: 0x005B9907
// FUNCTION: fn_09992
AEGIS_ASB7_STATE(FALLINGSTAR);
// OFFSET: 0x005C577E
// FUNCTION: fn_10602
AEGIS_ASB7_STATE(WEAPONBLOCK_ON);
// OFFSET: 0x005B6822
// FUNCTION: fn_09835
AEGIS_ASB7_STATE(BLADESTOPREADY);
// OFFSET: 0x005C1C12
// FUNCTION: fn_10412
AEGIS_ASB7_STATE(REUSE_MEGAPHONE);



class ESTATE_SU_STOOP : public ESTATE
{
public:
	// OFFSET: 0x005C44CA
	// FUNCTION: fn_10542
	ESTATE_SU_STOOP() : ESTATE(EFST_SU_STOOP, "EFST_SU_STOOP") {}
	virtual ~ESTATE_SU_STOOP() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x43efce
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e727
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x43e664
};

class ESTATE_CATNIPPOWDER : public ESTATE
{
public:
	// OFFSET: 0x005B6E59
	// FUNCTION: fn_09855
	ESTATE_CATNIPPOWDER() : ESTATE(EFST_CATNIPPOWDER, "EFST_CATNIPPOWDER") {}
	virtual ~ESTATE_CATNIPPOWDER() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x43e94a
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e706
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x43e215
};

class ESTATE_SV_ROOTTWIST : public ESTATE
{
public:
	// OFFSET: 0x005C451A
	// FUNCTION: fn_10543
	ESTATE_SV_ROOTTWIST() : ESTATE(EFST_SV_ROOTTWIST, "EFST_SV_ROOTTWIST") {}
	virtual ~ESTATE_SV_ROOTTWIST() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x43effd
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e727
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x43e68c
};

class ESTATE_BITESCAR : public ESTATE
{
public:
	// OFFSET: 0x005B6785
	// FUNCTION: fn_09833
	ESTATE_BITESCAR() : ESTATE(EFST_BITESCAR, "EFST_BITESCAR") {}
	virtual ~ESTATE_BITESCAR() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x43e895
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e6ee
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x43e204
};

class ESTATE_ARCLOUSEDASH : public ESTATE
{
public:
	// OFFSET: 0x005B5BCC
	// FUNCTION: fn_09795
	ESTATE_ARCLOUSEDASH() : ESTATE(EFST_ARCLOUSEDASH, "EFST_ARCLOUSEDASH") {}
	// OFFSET: 0x005C6664
	// FUNCTION: fn_10650
	virtual ~ESTATE_ARCLOUSEDASH() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x43e81a
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e6b1
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x43e185
};

class ESTATE_SHRIMP : public ESTATE
{
public:
	// OFFSET: 0x005C2702
	// FUNCTION: fn_10447
	ESTATE_SHRIMP() : ESTATE(EFST_SHRIMP, "EFST_SHRIMP") {}
	virtual ~ESTATE_SHRIMP() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x43ee61
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e79e
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x43e508
};

class ESTATE_FRESHSHRIMP : public ESTATE
{
public:
	// OFFSET: 0x005BA494
	// FUNCTION: fn_10029
	ESTATE_FRESHSHRIMP() : ESTATE(EFST_FRESHSHRIMP, "EFST_FRESHSHRIMP") {}
	virtual ~ESTATE_FRESHSHRIMP() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x43eb4f
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e742
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x43e367
};

class ESTATE_SUHIDE : public ESTATE
{
public:
	// OFFSET: 0x005C40BA
	// FUNCTION: fn_10529
	ESTATE_SUHIDE() : ESTATE(EFST_SUHIDE, "EFST_SUHIDE") {}
	virtual ~ESTATE_SUHIDE() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x43ef73
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e7e2
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x43e609
};

class ESTATE_SPRITEMABLE : public ESTATE
{
public:
	// OFFSET: 0x005C3996
	// FUNCTION: fn_10506
	ESTATE_SPRITEMABLE() : ESTATE(EFST_SPRITEMABLE, "EFST_SPRITEMABLE") {}
	virtual ~ESTATE_SPRITEMABLE() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x43ef47
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x43e5d9
};

class ESTATE_STONESKIN : public ESTATE
{
public:
	// OFFSET: 0x005C3D00
	// FUNCTION: fn_10517
	ESTATE_STONESKIN() : ESTATE(EFST_STONESKIN, "EFST_STONESKIN") {}
	virtual ~ESTATE_STONESKIN() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x441c47
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x441846
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x4417b4
};

class ESTATE_ANTIMAGIC : public ESTATE
{
public:
	// OFFSET: 0x005B5A3F
	// FUNCTION: fn_09790
	ESTATE_ANTIMAGIC() : ESTATE(EFST_ANTIMAGIC, "EFST_ANTIMAGIC") {}
	// OFFSET: 0x005C64D9
	// FUNCTION: fn_10645
	virtual ~ESTATE_ANTIMAGIC() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x44196c
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x441846
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x441546
};

class ESTATE_HISS : public ESTATE
{
public:
	// OFFSET: 0x005BC1B1
	// FUNCTION: fn_10122
	ESTATE_HISS() : ESTATE(EFST_HISS, "EFST_HISS") {}
	virtual ~ESTATE_HISS() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x43ed0c
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e727
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x43e3cb
};

class ESTATE_HISS_AVOID : public ESTATE
{
public:
	// OFFSET: 0x005BC201
	// FUNCTION: fn_10123
	ESTATE_HISS_AVOID() : ESTATE(EFST_HISS_AVOID, "EFST_HISS_AVOID") {}
	virtual ~ESTATE_HISS_AVOID() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x43ed55
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x43e405
};

class ESTATE_NYANGGRASS : public ESTATE
{
public:
	// OFFSET: 0x005BF6F8
	// FUNCTION: fn_10293
	ESTATE_NYANGGRASS() : ESTATE(EFST_NYANGGRASS, "EFST_NYANGGRASS") {}
	virtual ~ESTATE_NYANGGRASS() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x43ed9f
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x43e44f
};

class ESTATE_CHATTERING : public ESTATE
{
public:
	// OFFSET: 0x005B6F99
	// FUNCTION: fn_09859
	ESTATE_CHATTERING() : ESTATE(EFST_CHATTERING, "EFST_CHATTERING") {}
	virtual ~ESTATE_CHATTERING() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x43eab7
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e727
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x43e2e7
};

class ESTATE_CHATTERING_OPT_ATK_MATK : public ESTATE
{
public:
	// OFFSET: 0x005B6FE9
	// FUNCTION: fn_09860
	ESTATE_CHATTERING_OPT_ATK_MATK() : ESTATE(EFST_CHATTERING_OPT_ATK_MATK, "EFST_CHATTERING_OPT_ATK_MATK") {}
	virtual ~ESTATE_CHATTERING_OPT_ATK_MATK() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x43eafb
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x43e315
};

class ESTATE_CHATTERING_OPT_HASTE : public ESTATE
{
public:
	// OFFSET: 0x005B7039
	// FUNCTION: fn_09861
	ESTATE_CHATTERING_OPT_HASTE() : ESTATE(EFST_CHATTERING_OPT_HASTE, "EFST_CHATTERING_OPT_HASTE") {}
	virtual ~ESTATE_CHATTERING_OPT_HASTE() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x43eb24
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x43e33e
};

// parent of the five states of Spirit of Land (from the program's type information)
class ESTATE_SPIRITOFLAND_XXX : public ESTATE
{
public:
	// OFFSET: 0x005C3755
	// FUNCTION: fn_10499
	ESTATE_SPIRITOFLAND_XXX(int in_EfstID, std::string in_Name) : ESTATE(in_EfstID, in_Name) {}
	virtual ~ESTATE_SPIRITOFLAND_XXX() {}
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e727
};

class ESTATE_SPIRITOFLAND_STEMSPEAR : public ESTATE_SPIRITOFLAND_XXX
{
public:
	// OFFSET: 0x005C3705
	// FUNCTION: fn_10498
	ESTATE_SPIRITOFLAND_STEMSPEAR() : ESTATE_SPIRITOFLAND_XXX(EFST_SPIRITOFLAND_STEMSPEAR, "EFST_SPIRITOFLAND_STEMSPEAR") {}
	virtual ~ESTATE_SPIRITOFLAND_STEMSPEAR() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x43ef1c
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e727
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x43e5b0
};

class ESTATE_SPIRITOFLAND_ROOTTWIST : public ESTATE_SPIRITOFLAND_XXX
{
public:
	// OFFSET: 0x005C36B5
	// FUNCTION: fn_10497
	ESTATE_SPIRITOFLAND_ROOTTWIST() : ESTATE_SPIRITOFLAND_XXX(EFST_SPIRITOFLAND_ROOTTWIST, "EFST_SPIRITOFLAND_ROOTTWIST") {}
	virtual ~ESTATE_SPIRITOFLAND_ROOTTWIST() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x43eeff
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e7d9
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x43e596
};

class ESTATE_SPIRITOFLAND_POWDERING : public ESTATE_SPIRITOFLAND_XXX
{
public:
	// OFFSET: 0x005C3665
	// FUNCTION: fn_10496
	ESTATE_SPIRITOFLAND_POWDERING() : ESTATE_SPIRITOFLAND_XXX(EFST_SPIRITOFLAND_POWDERING, "EFST_SPIRITOFLAND_POWDERING") {}
	virtual ~ESTATE_SPIRITOFLAND_POWDERING() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x43ed55
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e727
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x43e405
};

class ESTATE_SPIRITOFLAND_METEOR : public ESTATE_SPIRITOFLAND_XXX
{
public:
	// OFFSET: 0x005C35C5
	// FUNCTION: fn_10494
	ESTATE_SPIRITOFLAND_METEOR() : ESTATE_SPIRITOFLAND_XXX(EFST_SPIRITOFLAND_METEOR, "EFST_SPIRITOFLAND_METEOR") {}
	virtual ~ESTATE_SPIRITOFLAND_METEOR() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x43eea3
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e727
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x43e549
};

class ESTATE_SPIRITOFLAND_NYANGGRASS : public ESTATE_SPIRITOFLAND_XXX
{
public:
	// OFFSET: 0x005C3615
	// FUNCTION: fn_10495
	ESTATE_SPIRITOFLAND_NYANGGRASS() : ESTATE_SPIRITOFLAND_XXX(EFST_SPIRITOFLAND_NYANGGRASS, "EFST_SPIRITOFLAND_NYANGGRASS") {}
	virtual ~ESTATE_SPIRITOFLAND_NYANGGRASS() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x43eee2
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e7d9
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x43e57c
};

class ESTATE_GROOMING : public ESTATE
{
public:
	// OFFSET: 0x005BB3EF
	// FUNCTION: fn_10078
	ESTATE_GROOMING() : ESTATE(EFST_GROOMING, "EFST_GROOMING") {}
	virtual ~ESTATE_GROOMING() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x43ebe7
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e727
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x43e378
};

class ESTATE_PROTECTIONOFSHRIMP : public ESTATE
{
public:
	// OFFSET: 0x005C0AEF
	// FUNCTION: fn_10357
	ESTATE_PROTECTIONOFSHRIMP() : ESTATE(EFST_PROTECTIONOFSHRIMP, "EFST_PROTECTIONOFSHRIMP") {}
	virtual ~ESTATE_PROTECTIONOFSHRIMP() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x43ee0f
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x43e4b6
};

class ESTATE_SOULATTACK : public ESTATE
{
public:
	// OFFSET: 0x005C2D3C
	// FUNCTION: fn_10467
	ESTATE_SOULATTACK() : ESTATE(EFST_SOULATTACK, "EFST_SOULATTACK") {}
	virtual ~ESTATE_SOULATTACK() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x43ee94
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x43e53a
};

class ESTATE_LIGHTOFMOON : public ESTATE
{
public:
	// OFFSET: 0x005BD600
	// FUNCTION: fn_10187
	ESTATE_LIGHTOFMOON() : ESTATE(EFST_LIGHTOFMOON, "EFST_LIGHTOFMOON") {}
	virtual ~ESTATE_LIGHTOFMOON() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x441282
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x440e25
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x440b89
};

class ESTATE_LIGHTOFSUN : public ESTATE
{
public:
	// OFFSET: 0x005BD6A0
	// FUNCTION: fn_10189
	ESTATE_LIGHTOFSUN() : ESTATE(EFST_LIGHTOFSUN, "EFST_LIGHTOFSUN") {}
	virtual ~ESTATE_LIGHTOFSUN() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x4412e6
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x440ef9
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x440bf1
};

class ESTATE_LIGHTOFSTAR : public ESTATE
{
public:
	// OFFSET: 0x005BD650
	// FUNCTION: fn_10188
	ESTATE_LIGHTOFSTAR() : ESTATE(EFST_LIGHTOFSTAR, "EFST_LIGHTOFSTAR") {}
	virtual ~ESTATE_LIGHTOFSTAR() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x4412a1
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x440e8f
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x440bab
};

class ESTATE_LUNARSTANCE : public ESTATE
{
public:
	// OFFSET: 0x005BD882
	// FUNCTION: fn_10195
	ESTATE_LUNARSTANCE() : ESTATE(EFST_LUNARSTANCE, "EFST_LUNARSTANCE") {}
	virtual ~ESTATE_LUNARSTANCE() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x441305
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x440f63
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x440c13
};

class ESTATE_UNIVERSESTANCE : public ESTATE
{
public:
	// OFFSET: 0x005C4FAE
	// FUNCTION: fn_10577
	ESTATE_UNIVERSESTANCE() : ESTATE(EFST_UNIVERSESTANCE, "EFST_UNIVERSESTANCE") {}
	virtual ~ESTATE_UNIVERSESTANCE() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x441393
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x441140
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x440d12
};

class ESTATE_SUNSTANCE : public ESTATE
{
public:
	// OFFSET: 0x005C442A
	// FUNCTION: fn_10540
	ESTATE_SUNSTANCE() : ESTATE(EFST_SUNSTANCE, "EFST_SUNSTANCE") {}
	virtual ~ESTATE_SUNSTANCE() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x441376
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x4410cf
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x440cd4
};

class ESTATE_FLASHKICK : public ESTATE
{
public:
	// OFFSET: 0x005B9C77
	// FUNCTION: fn_10003
	ESTATE_FLASHKICK() : ESTATE(EFST_FLASHKICK, "EFST_FLASHKICK") {}
	virtual ~ESTATE_FLASHKICK() {}
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e727
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x440a6d
};

class ESTATE_NEWMOON : public ESTATE
{
public:
	// OFFSET: 0x005BF2F4
	// FUNCTION: fn_10280
	ESTATE_NEWMOON() : ESTATE(EFST_NEWMOON, "EFST_NEWMOON") {}
	virtual ~ESTATE_NEWMOON() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x44131e
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x440fe4
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x440c54
};

class ESTATE_STARSTANCE : public ESTATE
{
public:
	// OFFSET: 0x005C3A36
	// FUNCTION: fn_10508
	ESTATE_STARSTANCE() : ESTATE(EFST_STARSTANCE, "EFST_STARSTANCE") {}
	virtual ~ESTATE_STARSTANCE() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x44135a
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x44104e
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x440c90
};

class ESTATE_DIMENSION1 : public ESTATE
{
public:
	// OFFSET: 0x005B865D
	// FUNCTION: fn_09932
	ESTATE_DIMENSION1() : ESTATE(EFST_DIMENSION1, "EFST_DIMENSION1") {}
	virtual ~ESTATE_DIMENSION1() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x4411dd
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x440d94
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x440a0b
};

class ESTATE_DIMENSION2 : public ESTATE
{
public:
	// OFFSET: 0x005B86AD
	// FUNCTION: fn_09933
	ESTATE_DIMENSION2() : ESTATE(EFST_DIMENSION2, "EFST_DIMENSION2") {}
	virtual ~ESTATE_DIMENSION2() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x44122f
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x440df7
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x440a5d
};

class ESTATE_CREATINGSTAR : public ESTATE
{
public:
	// OFFSET: 0x005B77B6
	// FUNCTION: fn_09885
	ESTATE_CREATINGSTAR() : ESTATE(EFST_CREATINGSTAR, "EFST_CREATINGSTAR") {}
	virtual ~ESTATE_CREATINGSTAR() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x4411b1
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x4409e2
};

class ESTATE_NOVAEXPLOSING : public ESTATE
{
public:
	// OFFSET: 0x005BF608
	// FUNCTION: fn_10290
	ESTATE_NOVAEXPLOSING() : ESTATE(EFST_NOVAEXPLOSING, "EFST_NOVAEXPLOSING") {}
	virtual ~ESTATE_NOVAEXPLOSING() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x441340
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x44101c
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x440c76
};

class ESTATE_GRAVITYCONTROL : public ESTATE
{
public:
	// OFFSET: 0x005BB39F
	// FUNCTION: fn_10077
	ESTATE_GRAVITYCONTROL() : ESTATE(EFST_GRAVITYCONTROL, "EFST_GRAVITYCONTROL") {}
	virtual ~ESTATE_GRAVITYCONTROL() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x44123f
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x44060d
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x440aa3
};

class ESTATE_SOULCOLLECT : public ESTATE
{
public:
	// OFFSET: 0x005C2D8C
	// FUNCTION: fn_10468
	ESTATE_SOULCOLLECT() : ESTATE(EFST_SOULCOLLECT, "EFST_SOULCOLLECT") {}
	virtual ~ESTATE_SOULCOLLECT() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x4406ae
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x44060d
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x44047c
};

class ESTATE_SOULREAPER : public ESTATE
{
public:
	// OFFSET: 0x005C2FBC
	// FUNCTION: fn_10475
	ESTATE_SOULREAPER() : ESTATE(EFST_SOULREAPER, "EFST_SOULREAPER") {}
	virtual ~ESTATE_SOULREAPER() {}
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43dadf
};

class ESTATE_SOULUNITY : public ESTATE
{
public:
	// OFFSET: 0x005C30AC
	// FUNCTION: fn_10478
	ESTATE_SOULUNITY() : ESTATE(EFST_SOULUNITY, "EFST_SOULUNITY") {}
	virtual ~ESTATE_SOULUNITY() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x440857
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43dadf
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x440594
};

class ESTATE_SOULSHADOW : public ESTATE
{
public:
	// OFFSET: 0x005C305C
	// FUNCTION: fn_10477
	ESTATE_SOULSHADOW() : ESTATE(EFST_SOULSHADOW, "EFST_SOULSHADOW") {}
	virtual ~ESTATE_SOULSHADOW() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x44081f
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x440668
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x440567
};

class ESTATE_SOULFAIRY : public ESTATE
{
public:
	// OFFSET: 0x005C2E7C
	// FUNCTION: fn_10471
	ESTATE_SOULFAIRY() : ESTATE(EFST_SOULFAIRY, "EFST_SOULFAIRY") {}
	virtual ~ESTATE_SOULFAIRY() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x440756
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x440668
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x4404a3
};

class ESTATE_SOULFALCON : public ESTATE
{
public:
	// OFFSET: 0x005C2ECC
	// FUNCTION: fn_10472
	ESTATE_SOULFALCON() : ESTATE(EFST_SOULFALCON, "EFST_SOULFALCON") {}
	virtual ~ESTATE_SOULFALCON() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x4407b8
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x440668
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x440507
};

class ESTATE_SOULGOLEM : public ESTATE
{
public:
	// OFFSET: 0x005C2F1C
	// FUNCTION: fn_10473
	ESTATE_SOULGOLEM() : ESTATE(EFST_SOULGOLEM, "EFST_SOULGOLEM") {}
	virtual ~ESTATE_SOULGOLEM() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x4407e4
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x440668
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x440537
};

class ESTATE_SOULDIVISION : public ESTATE
{
public:
	// OFFSET: 0x005C2DDC
	// FUNCTION: fn_10469
	ESTATE_SOULDIVISION() : ESTATE(EFST_SOULDIVISION, "EFST_SOULDIVISION") {}
	virtual ~ESTATE_SOULDIVISION() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x440743
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x440622
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x440490
};

class ESTATE_SOULENERGY : public ESTATE
{
public:
	// OFFSET: 0x005C2E2C
	// FUNCTION: fn_10470
	ESTATE_SOULENERGY() : ESTATE(EFST_SOULENERGY, "EFST_SOULENERGY") {}
	virtual ~ESTATE_SOULENERGY() {}
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43dadf
};

class ESTATE_SP_SHA : public ESTATE
{
public:
	// OFFSET: 0x005C39E6
	// FUNCTION: fn_10507
	ESTATE_SP_SHA() : ESTATE(EFST_SP_SHA, "EFST_SP_SHA") {}
	virtual ~ESTATE_SP_SHA() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x440924
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x4405e4
};

class ESTATE_ALL_LIGHTGUARD : public ESTATE
{
public:
	// OFFSET: 0x005B5581
	// FUNCTION: fn_09775
	ESTATE_ALL_LIGHTGUARD() : ESTATE(EFST_ALL_LIGHTGUARD, "EFST_ALL_LIGHTGUARD") {}
	// OFFSET: 0x005C61C3
	// FUNCTION: fn_10635
	virtual ~ESTATE_ALL_LIGHTGUARD() {}
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x441517
};

class ESTATE_DRESS_UP : public ESTATE
{
public:
	// OFFSET: 0x005B897A
	// FUNCTION: fn_09942
	ESTATE_DRESS_UP() : ESTATE(EFST_DRESS_UP, "EFST_DRESS_UP") {}
	virtual ~ESTATE_DRESS_UP() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x4419e8
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x441881
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x4415bc
};

class ESTATE_NPC_HALLUCINATIONWALK : public ESTATE
{
public:
	// OFFSET: 0x005BF658
	// FUNCTION: fn_10291
	ESTATE_NPC_HALLUCINATIONWALK() : ESTATE(EFST_NPC_HALLUCINATIONWALK, "EFST_NPC_HALLUCINATIONWALK") {}
	virtual ~ESTATE_NPC_HALLUCINATIONWALK() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x5ab144
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e727
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x5aa7d9
};

class ESTATE_NPC_HALLUCINATIONWALK_POSTDELAY : public ESTATE
{
public:
	// OFFSET: 0x005BF6A8
	// FUNCTION: fn_10292
	ESTATE_NPC_HALLUCINATIONWALK_POSTDELAY() : ESTATE(EFST_NPC_HALLUCINATIONWALK_POSTDELAY, "EFST_NPC_HALLUCINATIONWALK_POSTDELAY") {}
	virtual ~ESTATE_NPC_HALLUCINATIONWALK_POSTDELAY() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x5ab16f
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e727
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x5a7f06
};

class ESTATE_NORMAL_ATKED_SP : public ESTATE
{
public:
	// OFFSET: 0x005BF5B8
	// FUNCTION: fn_10289
	ESTATE_NORMAL_ATKED_SP() : ESTATE(EFST_NORMAL_ATKED_SP, "EFST_NORMAL_ATKED_SP") {}
	virtual ~ESTATE_NORMAL_ATKED_SP() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x441bea
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x4418a9
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x44175c
};

// the states whose third value is a moment of the calendar: they last until then, are saved and sent, and belong to the
// account (constructor 0x5c0142; the class and its base from the program's type information)
class ESTATE_PERIOD : public ESTATE
{
public:
	// OFFSET: 0x005C0142
	// FUNCTION: fn_10326
	ESTATE_PERIOD(int in_EfstID, std::string in_Name) : ESTATE(in_EfstID, in_Name)
	{
		m_isEfstForAID = true;
		m_isSave = true;
		m_isSend = true;
	}
	virtual ~ESTATE_PERIOD() {}
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x5a67b3
	void TimeUntil(int& out_Time, const int& in_End);  // name ours
	// +0x28, 0x43e799; name ours
	// FOLDED: fn_01970
	virtual bool SetCheckupInPeriod(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3) { return true; }
};

class ESTATE_PERIOD_RECEIVEITEM : public ESTATE_PERIOD
{
public:
	// OFFSET: 0x005C024D
	// FUNCTION: fn_10329
	ESTATE_PERIOD_RECEIVEITEM() : ESTATE_PERIOD(EFST_PERIOD_RECEIVEITEM, "EFST_PERIOD_RECEIVEITEM") {}
	virtual ~ESTATE_PERIOD_RECEIVEITEM() {}
};

class ESTATE_PERIOD_PLUSEXP : public ESTATE_PERIOD
{
public:
	// OFFSET: 0x005C01AD
	// FUNCTION: fn_10327
	ESTATE_PERIOD_PLUSEXP() : ESTATE_PERIOD(EFST_PERIOD_PLUSEXP, "EFST_PERIOD_PLUSEXP") {}
	virtual ~ESTATE_PERIOD_PLUSEXP() {}
};

class ESTATE_PERIOD_PLUSJOBEXP : public ESTATE_PERIOD
{
public:
	// OFFSET: 0x005C01FD
	// FUNCTION: fn_10328
	ESTATE_PERIOD_PLUSJOBEXP() : ESTATE_PERIOD(EFST_PERIOD_PLUSJOBEXP, "EFST_PERIOD_PLUSJOBEXP") {}
	virtual ~ESTATE_PERIOD_PLUSJOBEXP() {}
};

class ESTATE_MACRO_DETECTOR_ANSWER_WAITING : public ESTATE
{
public:
	// OFFSET: 0x005BD9C2
	// FUNCTION: fn_10199
	ESTATE_MACRO_DETECTOR_ANSWER_WAITING() : ESTATE(EFST_MACRO_DETECTOR_ANSWER_WAITING, "EFST_MACRO_DETECTOR_ANSWER_WAITING") {}
	virtual ~ESTATE_MACRO_DETECTOR_ANSWER_WAITING() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x5a72cf
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x5a5d6d
};

class ESTATE_CHEERUP : public ESTATE
{
public:
	// OFFSET: 0x005B7089
	// FUNCTION: fn_09862
	ESTATE_CHEERUP() : ESTATE(EFST_CHEERUP, "EFST_CHEERUP") {}
	virtual ~ESTATE_CHEERUP() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x5a6caf
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x5a651d
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x5a570d
};

class ESTATE_OPEN_REFINING_UI : public ESTATE
{
public:
	// OFFSET: 0x005BF978
	// FUNCTION: fn_10301
	ESTATE_OPEN_REFINING_UI() : ESTATE(EFST_OPEN_REFINING_UI, "EFST_OPEN_REFINING_UI") {}
	virtual ~ESTATE_OPEN_REFINING_UI() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x441c04
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x441771
};

class ESTATE_SWAP_EQUIPITEM : public ESTATE
{
public:
	// OFFSET: 0x005C456A
	// FUNCTION: fn_10544
	ESTATE_SWAP_EQUIPITEM() : ESTATE(EFST_SWAP_EQUIPITEM, "EFST_SWAP_EQUIPITEM") {}
	virtual ~ESTATE_SWAP_EQUIPITEM() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x441c75
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x4417dc
};

class ESTATE_ALL_STAT_DOWN : public ESTATE
{
public:
	// OFFSET: 0x005B5770
	// FUNCTION: fn_09781
	ESTATE_ALL_STAT_DOWN() : ESTATE(EFST_ALL_STAT_DOWN, "EFST_ALL_STAT_DOWN") {}
	// OFFSET: 0x005C62B0
	// FUNCTION: fn_10638
	virtual ~ESTATE_ALL_STAT_DOWN() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x4418e0
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x441807
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x441530
};

class ESTATE_GRADUAL_GRAVITY : public ESTATE
{
public:
	// OFFSET: 0x005BB2AF
	// FUNCTION: fn_10074
	ESTATE_GRADUAL_GRAVITY() : ESTATE(EFST_GRADUAL_GRAVITY, "EFST_GRADUAL_GRAVITY") {}
	virtual ~ESTATE_GRADUAL_GRAVITY() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x441a4f
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x441807
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x441644
};

class ESTATE_DAMAGE_HEAL1 : public ESTATE
{
public:
	// OFFSET: 0x005B7C66
	// FUNCTION: fn_09900
	ESTATE_DAMAGE_HEAL1() : ESTATE(EFST_DAMAGE_HEAL1, "EFST_DAMAGE_HEAL1") {}
	virtual ~ESTATE_DAMAGE_HEAL1() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x44199a
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e727
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x44156e
};

class ESTATE_IMMUNE_PROPERTY_NOTHING : public ESTATE
{
public:
	// OFFSET: 0x005BC5BB
	// FUNCTION: fn_10135
	ESTATE_IMMUNE_PROPERTY_NOTHING() : ESTATE(EFST_IMMUNE_PROPERTY_NOTHING, "EFST_IMMUNE_PROPERTY_NOTHING") {}
	virtual ~ESTATE_IMMUNE_PROPERTY_NOTHING() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x441b34
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e727
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x4416a6
};

class ESTATE_IMMUNE_PROPERTY_WATER : public ESTATE
{
public:
	// OFFSET: 0x005BC74B
	// FUNCTION: fn_10140
	ESTATE_IMMUNE_PROPERTY_WATER() : ESTATE(EFST_IMMUNE_PROPERTY_WATER, "EFST_IMMUNE_PROPERTY_WATER") {}
	virtual ~ESTATE_IMMUNE_PROPERTY_WATER() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x441bb6
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e727
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x441728
};

class ESTATE_IMMUNE_PROPERTY_GROUND : public ESTATE
{
public:
	// OFFSET: 0x005BC56B
	// FUNCTION: fn_10134
	ESTATE_IMMUNE_PROPERTY_GROUND() : ESTATE(EFST_IMMUNE_PROPERTY_GROUND, "EFST_IMMUNE_PROPERTY_GROUND") {}
	virtual ~ESTATE_IMMUNE_PROPERTY_GROUND() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x441b1a
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e727
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x444e55
};

class ESTATE_IMMUNE_PROPERTY_FIRE : public ESTATE
{
public:
	// OFFSET: 0x005BC51B
	// FUNCTION: fn_10133
	ESTATE_IMMUNE_PROPERTY_FIRE() : ESTATE(EFST_IMMUNE_PROPERTY_FIRE, "EFST_IMMUNE_PROPERTY_FIRE") {}
	virtual ~ESTATE_IMMUNE_PROPERTY_FIRE() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x441b00
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e727
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x441672
};

class ESTATE_IMMUNE_PROPERTY_WIND : public ESTATE
{
public:
	// OFFSET: 0x005BC79B
	// FUNCTION: fn_10141
	ESTATE_IMMUNE_PROPERTY_WIND() : ESTATE(EFST_IMMUNE_PROPERTY_WIND, "EFST_IMMUNE_PROPERTY_WIND") {}
	virtual ~ESTATE_IMMUNE_PROPERTY_WIND() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x441bd0
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e727
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x441742
};

class ESTATE_IMMUNE_PROPERTY_POISON : public ESTATE
{
public:
	// OFFSET: 0x005BC60B
	// FUNCTION: fn_10136
	ESTATE_IMMUNE_PROPERTY_POISON() : ESTATE(EFST_IMMUNE_PROPERTY_POISON, "EFST_IMMUNE_PROPERTY_POISON") {}
	virtual ~ESTATE_IMMUNE_PROPERTY_POISON() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x441b4e
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e727
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x4e4f53
};

class ESTATE_IMMUNE_PROPERTY_SAINT : public ESTATE
{
public:
	// OFFSET: 0x005BC65B
	// FUNCTION: fn_10137
	ESTATE_IMMUNE_PROPERTY_SAINT() : ESTATE(EFST_IMMUNE_PROPERTY_SAINT, "EFST_IMMUNE_PROPERTY_SAINT") {}
	virtual ~ESTATE_IMMUNE_PROPERTY_SAINT() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x441b68
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e727
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x4416da
};

class ESTATE_IMMUNE_PROPERTY_DARKNESS : public ESTATE
{
public:
	// OFFSET: 0x005BC4CB
	// FUNCTION: fn_10132
	ESTATE_IMMUNE_PROPERTY_DARKNESS() : ESTATE(EFST_IMMUNE_PROPERTY_DARKNESS, "EFST_IMMUNE_PROPERTY_DARKNESS") {}
	virtual ~ESTATE_IMMUNE_PROPERTY_DARKNESS() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x441ae6
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e727
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x441658
};

class ESTATE_IMMUNE_PROPERTY_TELEKINESIS : public ESTATE
{
public:
	// OFFSET: 0x005BC6AB
	// FUNCTION: fn_10138
	ESTATE_IMMUNE_PROPERTY_TELEKINESIS() : ESTATE(EFST_IMMUNE_PROPERTY_TELEKINESIS, "EFST_IMMUNE_PROPERTY_TELEKINESIS") {}
	virtual ~ESTATE_IMMUNE_PROPERTY_TELEKINESIS() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x441b82
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e727
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x4416f4
};

class ESTATE_IMMUNE_PROPERTY_UNDEAD : public ESTATE
{
public:
	// OFFSET: 0x005BC6FB
	// FUNCTION: fn_10139
	ESTATE_IMMUNE_PROPERTY_UNDEAD() : ESTATE(EFST_IMMUNE_PROPERTY_UNDEAD, "EFST_IMMUNE_PROPERTY_UNDEAD") {}
	virtual ~ESTATE_IMMUNE_PROPERTY_UNDEAD() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x441b9c
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e727
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x444145
};

class ESTATE_DAMAGE_HEAL2 : public ESTATE
{
public:
	// OFFSET: 0x005B7CB6
	// FUNCTION: fn_09901
	ESTATE_DAMAGE_HEAL2() : ESTATE(EFST_DAMAGE_HEAL2, "EFST_DAMAGE_HEAL2") {}
	virtual ~ESTATE_DAMAGE_HEAL2() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x4419b4
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e727
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x441588
};

class ESTATE_DAMAGE_HEAL3 : public ESTATE
{
public:
	// OFFSET: 0x005B7D06
	// FUNCTION: fn_09902
	ESTATE_DAMAGE_HEAL3() : ESTATE(EFST_DAMAGE_HEAL3, "EFST_DAMAGE_HEAL3") {}
	virtual ~ESTATE_DAMAGE_HEAL3() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x4419ce
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e727
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x4415a2
};

class ESTATE_ENSEMBLEFATIGUE : public ESTATE
{
public:
	// OFFSET: 0x005B90F0
	// FUNCTION: fn_09966
	ESTATE_ENSEMBLEFATIGUE() : ESTATE(EFST_ENSEMBLEFATIGUE, "EFST_ENSEMBLEFATIGUE") {}
	virtual ~ESTATE_ENSEMBLEFATIGUE() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x5a8e73
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e727
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x5a7f86
};

class ESTATE_ADAPTATION : public ESTATE
{
public:
	// OFFSET: 0x005B539F
	// FUNCTION: fn_09769
	ESTATE_ADAPTATION() : ESTATE(EFST_ADAPTATION, "EFST_ADAPTATION") {}
	// OFFSET: 0x005C6038
	// FUNCTION: fn_10630
	virtual ~ESTATE_ADAPTATION() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x5a8b48
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x584777
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x5a7d0d
};

class ESTATE_DANCINGLESSON : public ESTATE
{
public:
	// OFFSET: 0x005B7DA6
	// FUNCTION: fn_09904
	ESTATE_DANCINGLESSON() : ESTATE(EFST_DANCINGLESSON, "EFST_DANCINGLESSON") {}
	virtual ~ESTATE_DANCINGLESSON() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x5a8c3d
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e727
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x5a7e1c
};

class ESTATE_MUSICALLESSON : public ESTATE
{
public:
	// OFFSET: 0x005BED54
	// FUNCTION: fn_10262
	ESTATE_MUSICALLESSON() : ESTATE(EFST_MUSICALLESSON, "EFST_MUSICALLESSON") {}
	virtual ~ESTATE_MUSICALLESSON() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x5a8c3d
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43e727
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x5a7e1c
};

class ESTATE_DANCINGLESSON_EQUIPPED : public ESTATE
{
public:
	// OFFSET: 0x005B7DF6
	// FUNCTION: fn_09905
	ESTATE_DANCINGLESSON_EQUIPPED() : ESTATE(EFST_DANCINGLESSON_EQUIPPED, "EFST_DANCINGLESSON_EQUIPPED") {}
	virtual ~ESTATE_DANCINGLESSON_EQUIPPED() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x5a8c56
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x5a848c
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x444550
};

class ESTATE_MUSICALLESSON_EQUIPPED : public ESTATE
{
public:
	// OFFSET: 0x005BEDA4
	// FUNCTION: fn_10263
	ESTATE_MUSICALLESSON_EQUIPPED() : ESTATE(EFST_MUSICALLESSON_EQUIPPED, "EFST_MUSICALLESSON_EQUIPPED") {}
	virtual ~ESTATE_MUSICALLESSON_EQUIPPED() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x5a8fb1
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x5a876c
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x5a80c0
};

class ESTATE_ANCILLA : public ESTATE
{
public:
	// OFFSET: 0x005B58B5
	// FUNCTION: fn_09785
	ESTATE_ANCILLA() : ESTATE(EFST_ANCILLA, "EFST_ANCILLA") {}
	// OFFSET: 0x005C634E
	// FUNCTION: fn_10640
	virtual ~ESTATE_ANCILLA() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x43db0f
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43dadf
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x43daac
};

class ESTATE_MACEMASTERY_EQUIPPED : public ESTATE
{
public:
	// OFFSET: 0x005BD922
	// FUNCTION: fn_10197
	ESTATE_MACEMASTERY_EQUIPPED() : ESTATE(EFST_MACEMASTERY_EQUIPPED, "EFST_MACEMASTERY_EQUIPPED") {}
	virtual ~ESTATE_MACEMASTERY_EQUIPPED() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x5fdba6
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x5fd884
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x5fd7f1
};

class ESTATE_SA_WEAPON_PROPERTY : public ESTATE
{
public:
	// OFFSET: 0x005C2246
	// FUNCTION: fn_10432
	ESTATE_SA_WEAPON_PROPERTY() : ESTATE(EFST_SA_WEAPON_PROPERTY, "EFST_SA_WEAPON_PROPERTY") {}
	virtual ~ESTATE_SA_WEAPON_PROPERTY() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x5a90f1
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x5a89d0
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x5a81f2
};

class ESTATE_ASSUMPTIO_BUFF : public ESTATE
{
public:
	// OFFSET: 0x005B5F33
	// FUNCTION: fn_09806
	ESTATE_ASSUMPTIO_BUFF() : ESTATE(EFST_ASSUMPTIO_BUFF, "EFST_ASSUMPTIO_BUFF") {}
	virtual ~ESTATE_ASSUMPTIO_BUFF() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x5fd9a4
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x5a8449
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x5fd679
};

class ESTATE_BASILICA_BUFF : public ESTATE
{
public:
	// OFFSET: 0x005B655B
	// FUNCTION: fn_09826
	ESTATE_BASILICA_BUFF() : ESTATE(EFST_BASILICA_BUFF, "EFST_BASILICA_BUFF") {}
	virtual ~ESTATE_BASILICA_BUFF() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x5fda26
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x5fd83a
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x5fd6fb
};

class ESTATE_ALL_PRONTERA_RECALL : public ESTATE_ITEMSKILL_POSTDELAY
{
public:
	// OFFSET: 0x005B567B
	// FUNCTION: fn_09778
	ESTATE_ALL_PRONTERA_RECALL() : ESTATE_ITEMSKILL_POSTDELAY(EFST_ALL_PRONTERA_RECALL, "EFST_ALL_PRONTERA_RECALL", SKID_ALL_PRONTERA_RECALL) {}
	virtual ~ESTATE_ALL_PRONTERA_RECALL() {}
};

class ESTATE_ALL_GLASTHEIM_RECALL : public ESTATE_ITEMSKILL_POSTDELAY
{
public:
	// OFFSET: 0x005B552C
	// FUNCTION: fn_09774
	ESTATE_ALL_GLASTHEIM_RECALL() : ESTATE_ITEMSKILL_POSTDELAY(EFST_ALL_GLASTHEIM_RECALL, "EFST_ALL_GLASTHEIM_RECALL", SKID_ALL_GLASTHEIM_RECALL) {}
	virtual ~ESTATE_ALL_GLASTHEIM_RECALL() {}
};

class ESTATE_ALL_THANATOS_RECALL : public ESTATE_ITEMSKILL_POSTDELAY
{
public:
	// OFFSET: 0x005B57C0
	// FUNCTION: fn_09782
	ESTATE_ALL_THANATOS_RECALL() : ESTATE_ITEMSKILL_POSTDELAY(EFST_ALL_THANATOS_RECALL, "EFST_ALL_THANATOS_RECALL", SKID_ALL_THANATOS_RECALL) {}
	virtual ~ESTATE_ALL_THANATOS_RECALL() {}
};

class ESTATE_ALL_LIGHTHALZEN_RECALL : public ESTATE_ITEMSKILL_POSTDELAY
{
public:
	// OFFSET: 0x005B55D1
	// FUNCTION: fn_09776
	ESTATE_ALL_LIGHTHALZEN_RECALL() : ESTATE_ITEMSKILL_POSTDELAY(EFST_ALL_LIGHTHALZEN_RECALL, "EFST_ALL_LIGHTHALZEN_RECALL", SKID_ALL_LIGHTHALZEN_RECALL) {}
	virtual ~ESTATE_ALL_LIGHTHALZEN_RECALL() {}
};

class ESTATE_ULTIMATECOOK : public ESTATE_SCRIPT
{
public:
	// OFFSET: 0x005C4F5E
	// FUNCTION: fn_10576
	ESTATE_ULTIMATECOOK() : ESTATE_SCRIPT(EFST_ULTIMATECOOK, "EFST_ULTIMATECOOK") {}
	virtual ~ESTATE_ULTIMATECOOK() {}
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x43f1d1
};

// until the unread mails are counted again (a character's, an account's)
class ESTATE_GET_CNT_UNREAD_RODEX_CHARDB : public ESTATE
{
public:
	// OFFSET: 0x005BAA45
	// FUNCTION: fn_10047
	ESTATE_GET_CNT_UNREAD_RODEX_CHARDB() : ESTATE(EFST_GET_CNT_UNREAD_RODEX_CHARDB, "EFST_GET_CNT_UNREAD_RODEX_CHARDB") {}
	virtual ~ESTATE_GET_CNT_UNREAD_RODEX_CHARDB() {}
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x4415e7
};

class ESTATE_GET_CNT_UNREAD_RODEX_GLOBALDB : public ESTATE
{
public:
	// OFFSET: 0x005BAA95
	// FUNCTION: fn_10048
	ESTATE_GET_CNT_UNREAD_RODEX_GLOBALDB() : ESTATE(EFST_GET_CNT_UNREAD_RODEX_GLOBALDB, "EFST_GET_CNT_UNREAD_RODEX_GLOBALDB") {}
	virtual ~ESTATE_GET_CNT_UNREAD_RODEX_GLOBALDB() {}
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x441610
};
// the songs, the ensembles and the others that ASB6 has in CPC::SetEffective
class ESTATE_WHISTLE : public ESTATE
{
public:
	// OFFSET: 0x005C5868
	// FUNCTION: fn_10605
	ESTATE_WHISTLE() : ESTATE(EFST_WHISTLE, "EFST_WHISTLE") {}
	virtual ~ESTATE_WHISTLE() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x5a8aee
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_ASSASSINCROSS : public ESTATE
{
public:
	// OFFSET: 0x005B5DA9
	// FUNCTION: fn_09801
	ESTATE_ASSASSINCROSS() : ESTATE(EFST_ASSASSINCROSS, "EFST_ASSASSINCROSS") {}
	// OFFSET: 0x005C6751
	// FUNCTION: fn_10653
	virtual ~ESTATE_ASSASSINCROSS() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x5a83ef
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_POEMBRAGI : public ESTATE
{
public:
	// OFFSET: 0x005C04CD
	// FUNCTION: fn_10337
	ESTATE_POEMBRAGI() : ESTATE(EFST_POEMBRAGI, "EFST_POEMBRAGI") {}
	virtual ~ESTATE_POEMBRAGI() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x5a87c5
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_APPLEIDUN : public ESTATE
{
public:
	// OFFSET: 0x005B5ADF
	// FUNCTION: fn_09792
	ESTATE_APPLEIDUN() : ESTATE(EFST_APPLEIDUN, "EFST_APPLEIDUN") {}
	// OFFSET: 0x005C6577
	// FUNCTION: fn_10647
	virtual ~ESTATE_APPLEIDUN() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x5a8395
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_HUMMING : public ESTATE
{
public:
	// OFFSET: 0x005BC2A1
	// FUNCTION: fn_10125
	ESTATE_HUMMING() : ESTATE(EFST_HUMMING, "EFST_HUMMING") {}
	virtual ~ESTATE_HUMMING() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x5a86a5
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_DONTFORGETME : public ESTATE
{
public:
	// OFFSET: 0x005B879D
	// FUNCTION: fn_09936
	ESTATE_DONTFORGETME() : ESTATE(EFST_DONTFORGETME, "EFST_DONTFORGETME") {}
	virtual ~ESTATE_DONTFORGETME() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x5a84e5
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_FORTUNEKISS : public ESTATE
{
public:
	// OFFSET: 0x005BA3F7
	// FUNCTION: fn_10027
	ESTATE_FORTUNEKISS() : ESTATE(EFST_FORTUNEKISS, "EFST_FORTUNEKISS") {}
	virtual ~ESTATE_FORTUNEKISS() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x5a864b
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_SERVICEFORYOU : public ESTATE
{
public:
	// OFFSET: 0x005C2398
	// FUNCTION: fn_10436
	ESTATE_SERVICEFORYOU() : ESTATE(EFST_SERVICEFORYOU, "EFST_SERVICEFORYOU") {}
	virtual ~ESTATE_SERVICEFORYOU() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x5a89fe
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_RICHMANKIM : public ESTATE
{
public:
	// OFFSET: 0x005C1E42
	// FUNCTION: fn_10419
	ESTATE_RICHMANKIM() : ESTATE(EFST_RICHMANKIM, "EFST_RICHMANKIM") {}
	virtual ~ESTATE_RICHMANKIM() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x5a881f
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_ETERNALCHAOS : public ESTATE
{
public:
	// OFFSET: 0x005B94B0
	// FUNCTION: fn_09978
	ESTATE_ETERNALCHAOS() : ESTATE(EFST_ETERNALCHAOS, "EFST_ETERNALCHAOS") {}
	virtual ~ESTATE_ETERNALCHAOS() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x5a85d5
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_DRUMBATTLEFIELD : public ESTATE
{
public:
	// OFFSET: 0x005B8A6A
	// FUNCTION: fn_09945
	ESTATE_DRUMBATTLEFIELD() : ESTATE(EFST_DRUMBATTLEFIELD, "EFST_DRUMBATTLEFIELD") {}
	virtual ~ESTATE_DRUMBATTLEFIELD() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x5a853f
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_RINGNIBELUNGEN : public ESTATE
{
public:
	// OFFSET: 0x005C1E8F
	// FUNCTION: fn_10420
	ESTATE_RINGNIBELUNGEN() : ESTATE(EFST_RINGNIBELUNGEN, "EFST_RINGNIBELUNGEN") {}
	virtual ~ESTATE_RINGNIBELUNGEN() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);  // 0x5a9284
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x5a88b5
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);  // 0x5a7b99
	void AddNibelungen(CActor* in_cpActor, const int in_Kind);  // names ours
	void RemoveNibelungen(CActor* in_cpActor, const int in_Kind);
};

class ESTATE_ROKISWEIL : public ESTATE
{
public:
	// OFFSET: 0x005C1F7C
	// FUNCTION: fn_10423
	ESTATE_ROKISWEIL() : ESTATE(EFST_ROKISWEIL, "EFST_ROKISWEIL") {}
	virtual ~ESTATE_ROKISWEIL() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x5a894b
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_INTOABYSS : public ESTATE
{
public:
	// OFFSET: 0x005BC9C5
	// FUNCTION: fn_10148
	ESTATE_INTOABYSS() : ESTATE(EFST_INTOABYSS, "EFST_INTOABYSS") {}
	virtual ~ESTATE_INTOABYSS() {}
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x5a86ff
};

class ESTATE_SIEGFRIED : public ESTATE
{
public:
	// OFFSET: 0x005C2752
	// FUNCTION: fn_10448
	ESTATE_SIEGFRIED() : ESTATE(EFST_SIEGFRIED, "EFST_SIEGFRIED") {}
	virtual ~ESTATE_SIEGFRIED() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);  // 0x5a8a58
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_CLAIRVOYANCE : public ESTATE_SCRIPT
{
public:
	// OFFSET: 0x005B7499
	// FUNCTION: fn_09875
	ESTATE_CLAIRVOYANCE() : ESTATE_SCRIPT(EFST_CLAIRVOYANCE, "EFST_CLAIRVOYANCE") {}
	virtual ~ESTATE_CLAIRVOYANCE() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_GS_MADNESSCANCEL : public ESTATE
{
public:
	// OFFSET: 0x005BB5CC
	// FUNCTION: fn_10084
	ESTATE_GS_MADNESSCANCEL() : ESTATE(EFST_GS_MADNESSCANCEL, "EFST_GS_MADNESSCANCEL") {}
	virtual ~ESTATE_GS_MADNESSCANCEL() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_ONAIR : public ESTATE
{
public:
	// OFFSET: 0x005BF838
	// FUNCTION: fn_10297
	ESTATE_ONAIR() : ESTATE(EFST_ONAIR, "EFST_ONAIR") {}
	virtual ~ESTATE_ONAIR() {}
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
};

class ESTATE_HAT_EFFECT : public ESTATE
{
public:
	// OFFSET: 0x005BBD01
	// FUNCTION: fn_10107
	ESTATE_HAT_EFFECT() : ESTATE(EFST_HAT_EFFECT, "EFST_HAT_EFFECT") {}
	virtual ~ESTATE_HAT_EFFECT() {}
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
};

// OFFSET: 0x005BB57C
// FUNCTION: fn_10083
AEGIS_ASB7_STATE(GS_GATLINGFEVER);
// OFFSET: 0x005BB52C
// FUNCTION: fn_10082
AEGIS_ASB7_STATE(GS_ADJUSTMENT);
// OFFSET: 0x005BB4DC
// FUNCTION: fn_10081
AEGIS_ASB7_STATE(GS_ACCURACY);
// OFFSET: 0x005B9EA7
// FUNCTION: fn_10010
AEGIS_ASB7_STATE(FOLLOWER_NPC_SKILL_POSTDELAY);
// OFFSET: 0x005C4E71
// FUNCTION: fn_10573
AEGIS_ASB7_STATE(TWISTED_TIME);
// OFFSET: 0x005B50CF
// FUNCTION: fn_09760
AEGIS_ASB7_SCRIPT_STATE(2011RWC_SCROLL);
// OFFSET: 0x005BF024
// FUNCTION: fn_10271
AEGIS_ASB7_SCRIPT_STATE(MYSTICPOWDER);
// OFFSET: 0x005BF114
// FUNCTION: fn_10274
AEGIS_ASB7_SCRIPT_STATE(M_LIFEPOTION);
// OFFSET: 0x005B9E07
// FUNCTION: fn_10008
AEGIS_ASB7_SCRIPT_STATE(FLOWER_LEAF);
// OFFSET: 0x005BCCF6
// FUNCTION: fn_10158
AEGIS_ASB7_SCRIPT_STATE(JP_EVENT01);
// OFFSET: 0x005BCD46
// FUNCTION: fn_10159
AEGIS_ASB7_SCRIPT_STATE(JP_EVENT02);
// OFFSET: 0x005BCD96
// FUNCTION: fn_10160
AEGIS_ASB7_SCRIPT_STATE(JP_EVENT03);
// OFFSET: 0x005BCDE6
// FUNCTION: fn_10161
AEGIS_ASB7_SCRIPT_STATE(JP_EVENT04);
// OFFSET: 0x005B511F
// FUNCTION: fn_09761
AEGIS_ASB7_SCRIPT_STATE(2013_VALENTINE1);
// OFFSET: 0x005B516F
// FUNCTION: fn_09762
AEGIS_ASB7_SCRIPT_STATE(2013_VALENTINE2);
// OFFSET: 0x005B51BF
// FUNCTION: fn_09763
AEGIS_ASB7_SCRIPT_STATE(2013_VALENTINE3);

#undef AEGIS_ASB7_SCRIPT_STATE
#undef AEGIS_ASB7_STATE
