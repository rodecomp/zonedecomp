// The effect states of EStateTypeInfo3rd1.cpp (base build PDB): the Ranger's, Guillotine Cross's poisons, Mechanic's,
// Arch Bishop's and Warlock's. Constructors come with the unit that makes them (EStateTypeInfoMgr).
#pragma once

#include <string>
#include <vector>
#include "EStateTypeInfo.h"

class ESTATE_CAMOUFLAGE : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B6C2C
	// FUNCTION: fn_09848
	ESTATE_CAMOUFLAGE() : ESTATE(EFST_CAMOUFLAGE, "EFST_CAMOUFLAGE") {}
	// OFFSET: 0x005C735A
	// FUNCTION: fn_10692
	virtual ~ESTATE_CAMOUFLAGE() {}
};

class ESTATE_VENOMIMPRESS : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C527E
	// FUNCTION: fn_10586
	ESTATE_VENOMIMPRESS() : ESTATE(EFST_VENOMIMPRESS, "EFST_VENOMIMPRESS") {}
	// OFFSET: 0x005D1D7C
	// FUNCTION: fn_11243
	virtual ~ESTATE_VENOMIMPRESS() {}
};

class ESTATE_TOXIN : public ESTATE_GC_POISON
{
public:
	// OFFSET: 0x005FC879
	// FUNCTION: fn_12160
	virtual int GetApplyWeaponMSGID() const { return 1442; }
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C4C97
	// FUNCTION: fn_10567
	ESTATE_TOXIN() : ESTATE_GC_POISON(EFST_TOXIN, "EFST_TOXIN") {}
	virtual ~ESTATE_TOXIN() {}
};

class ESTATE_PARALYSE : public ESTATE_GC_POISON
{
public:
	// OFFSET: 0x005FC86D
	// FUNCTION: fn_12158
	virtual int GetApplyWeaponMSGID() const { return 1443; }
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BFF65
	// FUNCTION: fn_10320
	ESTATE_PARALYSE() : ESTATE_GC_POISON(EFST_PARALYSE, "EFST_PARALYSE") {}
	virtual ~ESTATE_PARALYSE() {}
};

class ESTATE_VENOMBLEED : public ESTATE_GC_POISON
{
public:
	// OFFSET: 0x005FC87F
	// FUNCTION: fn_12161
	virtual int GetApplyWeaponMSGID() const { return 1444; }
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C522E
	// FUNCTION: fn_10585
	ESTATE_VENOMBLEED() : ESTATE_GC_POISON(EFST_VENOMBLEED, "EFST_VENOMBLEED") {}
	virtual ~ESTATE_VENOMBLEED() {}
};

class ESTATE_MAGICMUSHROOM : public ESTATE_GC_POISON
{
public:
	// OFFSET: 0x005FC861
	// FUNCTION: fn_12156
	virtual int GetApplyWeaponMSGID() const { return 1445; }
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BDAB2
	// FUNCTION: fn_10202
	ESTATE_MAGICMUSHROOM() : ESTATE_GC_POISON(EFST_MAGICMUSHROOM, "EFST_MAGICMUSHROOM") {}
	virtual ~ESTATE_MAGICMUSHROOM() {}
};

class ESTATE_DEATHHURT : public ESTATE_GC_POISON
{
public:
	// OFFSET: 0x005FC855
	// FUNCTION: fn_12154
	virtual int GetApplyWeaponMSGID() const { return 1446; }
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B83E6
	// FUNCTION: fn_09924
	ESTATE_DEATHHURT() : ESTATE_GC_POISON(EFST_DEATHHURT, "EFST_DEATHHURT") {}
	virtual ~ESTATE_DEATHHURT() {}
};

class ESTATE_PYREXIA : public ESTATE_GC_POISON
{
public:
	// OFFSET: 0x005FC873
	// FUNCTION: fn_12159
	virtual int GetApplyWeaponMSGID() const { return 1447; }
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C0D63
	// FUNCTION: fn_10365
	ESTATE_PYREXIA() : ESTATE_GC_POISON(EFST_PYREXIA, "EFST_PYREXIA") {}
	virtual ~ESTATE_PYREXIA() {}
};

class ESTATE_OBLIVIONCURSE : public ESTATE_GC_POISON
{
public:
	// OFFSET: 0x005FC867
	// FUNCTION: fn_12157
	virtual int GetApplyWeaponMSGID() const { return 1448; }
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BF748
	// FUNCTION: fn_10294
	ESTATE_OBLIVIONCURSE() : ESTATE_GC_POISON(EFST_OBLIVIONCURSE, "EFST_OBLIVIONCURSE") {}
	virtual ~ESTATE_OBLIVIONCURSE() {}
};

class ESTATE_LEECHESEND : public ESTATE_GC_POISON
{
public:
	// OFFSET: 0x005FC85B
	// FUNCTION: fn_12155
	virtual int GetApplyWeaponMSGID() const { return 1449; }
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BD2E3
	// FUNCTION: fn_10177
	ESTATE_LEECHESEND() : ESTATE_GC_POISON(EFST_LEECHESEND, "EFST_LEECHESEND") {}
	virtual ~ESTATE_LEECHESEND() {}
};

class ESTATE_WEAPONBLOCKING : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C56DE
	// FUNCTION: fn_10600
	ESTATE_WEAPONBLOCKING() : ESTATE(EFST_WEAPONBLOCKING, "EFST_WEAPONBLOCKING") {}
	// OFFSET: 0x005D217F
	// FUNCTION: fn_11256
	virtual ~ESTATE_WEAPONBLOCKING() {}
};

class ESTATE_WEAPONBLOCKING_POSTDELAY : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C572E
	// FUNCTION: fn_10601
	ESTATE_WEAPONBLOCKING_POSTDELAY() : ESTATE(EFST_WEAPONBLOCKING_POSTDELAY, "EFST_WEAPONBLOCKING_POSTDELAY") {}
	// OFFSET: 0x005D21CE
	// FUNCTION: fn_11257
	virtual ~ESTATE_WEAPONBLOCKING_POSTDELAY() {}
};

class ESTATE_CLOAKINGEXCEED : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B7539
	// FUNCTION: fn_09877
	ESTATE_CLOAKINGEXCEED() : ESTATE(EFST_CLOAKINGEXCEED, "EFST_CLOAKINGEXCEED") {}
	// OFFSET: 0x005C79D5
	// FUNCTION: fn_10713
	virtual ~ESTATE_CLOAKINGEXCEED() {}
};

class ESTATE_HALLUCINATIONWALK : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BBAD1
	// FUNCTION: fn_10100
	ESTATE_HALLUCINATIONWALK() : ESTATE(EFST_HALLUCINATIONWALK, "EFST_HALLUCINATIONWALK") {}
	// OFFSET: 0x005CAFD8
	// FUNCTION: fn_10888
	virtual ~ESTATE_HALLUCINATIONWALK() {}
};

class ESTATE_HALLUCINATIONWALK_POSTDELAY : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BBB21
	// FUNCTION: fn_10101
	ESTATE_HALLUCINATIONWALK_POSTDELAY() : ESTATE(EFST_HALLUCINATIONWALK_POSTDELAY, "EFST_HALLUCINATIONWALK_POSTDELAY") {}
	// OFFSET: 0x005CB027
	// FUNCTION: fn_10889
	virtual ~ESTATE_HALLUCINATIONWALK_POSTDELAY() {}
};

class ESTATE_OVERHEAT_LIMITPOINT : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BFAB8
	// FUNCTION: fn_10305
	ESTATE_OVERHEAT_LIMITPOINT() : ESTATE(EFST_OVERHEAT_LIMITPOINT, "EFST_OVERHEAT_LIMITPOINT") {}
	// OFFSET: 0x005CDCE6
	// FUNCTION: fn_11034
	virtual ~ESTATE_OVERHEAT_LIMITPOINT() {}
};

class ESTATE_OVERHEAT : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BFA68
	// FUNCTION: fn_10304
	ESTATE_OVERHEAT() : ESTATE(EFST_OVERHEAT, "EFST_OVERHEAT") {}
	// OFFSET: 0x005CDC97
	// FUNCTION: fn_11033
	virtual ~ESTATE_OVERHEAT() {}
};

class ESTATE_SHAPESHIFT : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C2575
	// FUNCTION: fn_10442
	ESTATE_SHAPESHIFT() : ESTATE(EFST_SHAPESHIFT, "EFST_SHAPESHIFT") {}
	// OFFSET: 0x005CFE02
	// FUNCTION: fn_11141
	virtual ~ESTATE_SHAPESHIFT() {}
};

class ESTATE_INFRAREDSCAN : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BC925
	// FUNCTION: fn_10146
	ESTATE_INFRAREDSCAN() : ESTATE(EFST_INFRAREDSCAN, "EFST_INFRAREDSCAN") {}
	// OFFSET: 0x005CBAA5
	// FUNCTION: fn_10923
	virtual ~ESTATE_INFRAREDSCAN() {}
};

class ESTATE_ANALYZE : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B5865
	// FUNCTION: fn_09784
	ESTATE_ANALYZE() : ESTATE(EFST_ANALYZE, "EFST_ANALYZE") {}
	// OFFSET: 0x005C62FF
	// FUNCTION: fn_10639
	virtual ~ESTATE_ANALYZE() {}
};

class ESTATE_MAGNETICFIELD : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BDC3C
	// FUNCTION: fn_10207
	ESTATE_MAGNETICFIELD() : ESTATE(EFST_MAGNETICFIELD, "EFST_MAGNETICFIELD") {}
	// OFFSET: 0x005CC888
	// FUNCTION: fn_10968
	virtual ~ESTATE_MAGNETICFIELD() {}
};

class ESTATE_NEUTRALBARRIER : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BF254
	// FUNCTION: fn_10278
	ESTATE_NEUTRALBARRIER() : ESTATE(EFST_NEUTRALBARRIER, "EFST_NEUTRALBARRIER") {}
	// OFFSET: 0x005CD4E0
	// FUNCTION: fn_11008
	virtual ~ESTATE_NEUTRALBARRIER() {}
};

class ESTATE_NEUTRALBARRIER_MASTER : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BF2A4
	// FUNCTION: fn_10279
	ESTATE_NEUTRALBARRIER_MASTER() : ESTATE(EFST_NEUTRALBARRIER_MASTER, "EFST_NEUTRALBARRIER_MASTER") {}
	// OFFSET: 0x005CD52F
	// FUNCTION: fn_11009
	virtual ~ESTATE_NEUTRALBARRIER_MASTER() {}
};

class ESTATE_STEALTHFIELD_MASTER : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C3B73
	// FUNCTION: fn_10512
	ESTATE_STEALTHFIELD_MASTER() : ESTATE(EFST_STEALTHFIELD_MASTER, "EFST_STEALTHFIELD_MASTER") {}
	// OFFSET: 0x005D0CD2
	// FUNCTION: fn_11189
	virtual ~ESTATE_STEALTHFIELD_MASTER() {}
};

class ESTATE_FIXEDCASTINGTM_REDUCE : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B9BD7
	// FUNCTION: fn_10001
	ESTATE_FIXEDCASTINGTM_REDUCE() : ESTATE(EFST_FIXEDCASTINGTM_REDUCE, "EFST_FIXEDCASTINGTM_REDUCE") {}
	// OFFSET: 0x005C9ADA
	// FUNCTION: fn_10820
	virtual ~ESTATE_FIXEDCASTINGTM_REDUCE() {}
};

class ESTATE_AB_SECRAMENT : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B525F
	// FUNCTION: fn_09765
	ESTATE_AB_SECRAMENT() : ESTATE(EFST_AB_SECRAMENT, "EFST_AB_SECRAMENT") {}
	// OFFSET: 0x005C5F4B
	// FUNCTION: fn_10627
	virtual ~ESTATE_AB_SECRAMENT() {}
};

class ESTATE_ASSUMPTIO2 : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B5E96
	// FUNCTION: fn_09804
	ESTATE_ASSUMPTIO2() : ESTATE(EFST_ASSUMPTIO2, "EFST_ASSUMPTIO2") {}
	// OFFSET: 0x005C683E
	// FUNCTION: fn_10656
	virtual ~ESTATE_ASSUMPTIO2() {}
};

class ESTATE_LAUDAAGNUS : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BD1F3
	// FUNCTION: fn_10174
	ESTATE_LAUDAAGNUS() : ESTATE(EFST_LAUDAAGNUS, "EFST_LAUDAAGNUS") {}
	// OFFSET: 0x005CC16F
	// FUNCTION: fn_10945
	virtual ~ESTATE_LAUDAAGNUS() {}
};

class ESTATE_LAUDARAMUS : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BD243
	// FUNCTION: fn_10175
	ESTATE_LAUDARAMUS() : ESTATE(EFST_LAUDARAMUS, "EFST_LAUDARAMUS") {}
	// OFFSET: 0x005CC1BE
	// FUNCTION: fn_10946
	virtual ~ESTATE_LAUDARAMUS() {}
};

class ESTATE_MARSHOFABYSS : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	float GetReductionPercentAGIDEXForPlayer(int in_Level) const;
	float GetReductionPercentAGIDEXForMonster(int in_Level) const;
	// OFFSET: 0x005BDF09
	// FUNCTION: fn_10216
	ESTATE_MARSHOFABYSS() : ESTATE(EFST_MARSHOFABYSS, "EFST_MARSHOFABYSS") {}
	// OFFSET: 0x005CCA62
	// FUNCTION: fn_10974
	virtual ~ESTATE_MARSHOFABYSS() {}
};

class ESTATE_STASIS : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	// OFFSET: 0x005C3A86
	// FUNCTION: fn_10509
	ESTATE_STASIS() : ESTATE(EFST_STASIS, "EFST_STASIS") {}
	// OFFSET: 0x005D0BE5
	// FUNCTION: fn_11186
	virtual ~ESTATE_STASIS() {}
};
