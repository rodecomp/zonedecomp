// Effect states of EStateTypeInfo3rd2.obj (EStateTypeInfo3rd2.cpp, base build PDB): the third jobs' second-class states.
// EStateTypeInfoMgr.obj makes them.
#pragma once

#include <string>
#include <vector>
#include "EStateTypeInfo.h"

class ESTATE_STRIKING : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C3E8D
	// FUNCTION: fn_10522
	ESTATE_STRIKING() : ESTATE(EFST_STRIKING, "EFST_STRIKING") {}
	virtual ~ESTATE_STRIKING() {}
};

class ESTATE_COLD : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B7679
	// FUNCTION: fn_09881
	ESTATE_COLD() : ESTATE(EFST_COLD, "EFST_COLD") {}
	virtual ~ESTATE_COLD() {}
};

class ESTATE_WARMER : public ESTATE
{
public:
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C545E
	// FUNCTION: fn_10592
	ESTATE_WARMER() : ESTATE(EFST_WARMER, "EFST_WARMER") {}
	virtual ~ESTATE_WARMER() {}
};

class ESTATE_GN_REMODELING_CART : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BB0D2
	// FUNCTION: fn_10068
	ESTATE_GN_REMODELING_CART() : ESTATE(EFST_GN_REMODELING_CART, "EFST_GN_REMODELING_CART") {}
	virtual ~ESTATE_GN_REMODELING_CART() {}
};

class ESTATE_SHADOWFORM : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C2525
	// FUNCTION: fn_10441
	ESTATE_SHADOWFORM() : ESTATE(EFST_SHADOWFORM, "EFST_SHADOWFORM") {}
	virtual ~ESTATE_SHADOWFORM() {}

	// The first value of the state: the skill level above the SP it takes
	class lcVal0
	{
	public:
		lcVal0(const int in_Level, const int in_ReduceSPAmount) : m_Level(in_Level), m_ReduceSPAmount(in_ReduceSPAmount) {}
		lcVal0(const int in_Val) : m_Level((in_Val >> 16) & 0xffff), m_ReduceSPAmount(in_Val & 0xffff) {}
		operator int() const { return (m_Level << 16) ^ (m_ReduceSPAmount & 0xffff); }
		int GetReduceSPAmount() const { return m_ReduceSPAmount; }

	private:
		const int m_Level;
		const int m_ReduceSPAmount;
	};
};

class ESTATE_REPRODUCE : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C12FD
	// FUNCTION: fn_10383
	ESTATE_REPRODUCE() : ESTATE(EFST_REPRODUCE, "EFST_REPRODUCE") {}
	virtual ~ESTATE_REPRODUCE() {}
};

class ESTATE_GN_CARTBOOST : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BAF92
	// FUNCTION: fn_10064
	ESTATE_GN_CARTBOOST() : ESTATE(EFST_GN_CARTBOOST, "EFST_GN_CARTBOOST") {}
	virtual ~ESTATE_GN_CARTBOOST() {}
};

class ESTATE_THORNS_TRAP : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C4A67
	// FUNCTION: fn_10560
	ESTATE_THORNS_TRAP() : ESTATE(EFST_THORNS_TRAP, "EFST_THORNS_TRAP") {}
	virtual ~ESTATE_THORNS_TRAP() {}
};

class ESTATE_BLOOD_SUCKER : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B69FC
	// FUNCTION: fn_09841
	ESTATE_BLOOD_SUCKER() : ESTATE(EFST_BLOOD_SUCKER, "EFST_BLOOD_SUCKER") {}
	virtual ~ESTATE_BLOOD_SUCKER() {}
};

class ESTATE_SPORE_EXPLOSION : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C3946
	// FUNCTION: fn_10505
	ESTATE_SPORE_EXPLOSION() : ESTATE(EFST_SPORE_EXPLOSION, "EFST_SPORE_EXPLOSION") {}
	virtual ~ESTATE_SPORE_EXPLOSION() {}
};

class ESTATE_DEMONIC_FIRE : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B8520
	// FUNCTION: fn_09928
	ESTATE_DEMONIC_FIRE() : ESTATE(EFST_DEMONIC_FIRE, "EFST_DEMONIC_FIRE") {}
	virtual ~ESTATE_DEMONIC_FIRE() {}
};

class ESTATE_FIRE_EXPANSION_SMOKE_POWDER : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B9AE7
	// FUNCTION: fn_09998
	ESTATE_FIRE_EXPANSION_SMOKE_POWDER() : ESTATE(EFST_FIRE_EXPANSION_SMOKE_POWDER, "EFST_FIRE_EXPANSION_SMOKE_POWDER") {}
	virtual ~ESTATE_FIRE_EXPANSION_SMOKE_POWDER() {}
};

class ESTATE_FIRE_EXPANSION_TEAR_GAS : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B9B37
	// FUNCTION: fn_09999
	ESTATE_FIRE_EXPANSION_TEAR_GAS() : ESTATE(EFST_FIRE_EXPANSION_TEAR_GAS, "EFST_FIRE_EXPANSION_TEAR_GAS") {}
	virtual ~ESTATE_FIRE_EXPANSION_TEAR_GAS() {}
};

class ESTATE_MANDRAGORA : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BDD29
	// FUNCTION: fn_10210
	ESTATE_MANDRAGORA() : ESTATE(EFST_MANDRAGORA, "EFST_MANDRAGORA") {}
	virtual ~ESTATE_MANDRAGORA() {}
};

class ESTATE_CURSEDCIRCLE_TARGET : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005B7A86
	// FUNCTION: fn_09894
	ESTATE_CURSEDCIRCLE_TARGET() : ESTATE(EFST_CURSEDCIRCLE_TARGET, "EFST_CURSEDCIRCLE_TARGET") {}
	virtual ~ESTATE_CURSEDCIRCLE_TARGET() {}
};

class ESTATE_LG_REFLECTDAMAGE : public ESTATE
{
public:
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BD3D0
	// FUNCTION: fn_10180
	ESTATE_LG_REFLECTDAMAGE() : ESTATE(EFST_LG_REFLECTDAMAGE, "EFST_LG_REFLECTDAMAGE") {}
	virtual ~ESTATE_LG_REFLECTDAMAGE() {}
};

class ESTATE_FORCEOFVANGUARD : public ESTATE
{
public:
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BA3A7
	// FUNCTION: fn_10026
	ESTATE_FORCEOFVANGUARD() : ESTATE(EFST_FORCEOFVANGUARD, "EFST_FORCEOFVANGUARD") {}
	virtual ~ESTATE_FORCEOFVANGUARD() {}
};

class ESTATE_MACRO : public ESTATE
{
public:
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BD972
	// FUNCTION: fn_10198
	ESTATE_MACRO() : ESTATE(EFST_MACRO, "EFST_MACRO") {}
	virtual ~ESTATE_MACRO() {}
};

class ESTATE_MACRO_PERMIT : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	ESTATE_MACRO_PERMIT() : ESTATE(EFST_MACRO_PERMIT, "EFST_MACRO_PERMIT") {}
	virtual ~ESTATE_MACRO_PERMIT() {}
};

class ESTATE_MACRO_PLAY : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	ESTATE_MACRO_PLAY() : ESTATE(EFST_MACRO_PLAY, "EFST_MACRO_PLAY") {}
	virtual ~ESTATE_MACRO_PLAY() {}
};

class ESTATE_HANDICAPSTATE_NORECOVER : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005BBC11
	// FUNCTION: fn_10104
	ESTATE_HANDICAPSTATE_NORECOVER() : ESTATE(EFST_HANDICAPSTATE_NORECOVER, "EFST_HANDICAPSTATE_NORECOVER") {}
	virtual ~ESTATE_HANDICAPSTATE_NORECOVER() {}
};

class ESTATE_SET_NUM_DEF : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C23E5
	// FUNCTION: fn_10437
	ESTATE_SET_NUM_DEF() : ESTATE(EFST_SET_NUM_DEF, "EFST_SET_NUM_DEF") {}
	virtual ~ESTATE_SET_NUM_DEF() {}
};

class ESTATE_SET_NUM_MDEF : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	virtual void SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3);
	virtual void ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3);
	// OFFSET: 0x005C2435
	// FUNCTION: fn_10438
	ESTATE_SET_NUM_MDEF() : ESTATE(EFST_SET_NUM_MDEF, "EFST_SET_NUM_MDEF") {}
	virtual ~ESTATE_SET_NUM_MDEF() {}
};

class ESTATE_SET_PER_DEF : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	// OFFSET: 0x005C2485
	// FUNCTION: fn_10439
	ESTATE_SET_PER_DEF() : ESTATE(EFST_SET_PER_DEF, "EFST_SET_PER_DEF") {}
	virtual ~ESTATE_SET_PER_DEF() {}
};

class ESTATE_SET_PER_MDEF : public ESTATE
{
public:
	virtual bool SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3);
	// OFFSET: 0x005C24D5
	// FUNCTION: fn_10440
	ESTATE_SET_PER_MDEF() : ESTATE(EFST_SET_PER_MDEF, "EFST_SET_PER_MDEF") {}
	virtual ~ESTATE_SET_PER_MDEF() {}
};
