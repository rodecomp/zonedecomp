// EStateTypeInfo3rd1_RuneKnight.obj: the Rune Knight's effect states (base build PDB).
#include "../shared/AegisChanges.h"
#include "GameNames.h"
#include "PC.h"  // first: winsock2.h before windows.h
#include "EStateTypeInfo3rd1_RuneKnight.h"
#include "EStateTypeInfoAll.h"
#include "Actor.h"
#include "CharacterMgr.h"
#include "ZoneProcessStuff.h"
#include "ZoneEnums.h"

// CPC's counter of the stone hard skin's amount (+0x91c), not declared in PC.h yet

// OFFSET: 0x005ACC80
// FUNCTION: fn_09429
void ESTATE_CRUSHSTRIKE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarshistory_NearPhysicsAtkPercent.Set(2012, in_Val1);
}

// OFFSET: 0x005ACBF2
// FUNCTION: fn_09427
void ESTATE_CRUSHSTRIKE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarshistory_NearPhysicsAtkPercent.Reset(2012);
	if (GetServerRandom(0, 20000) % 1000 < 200)
		CCharacterMgr::GetObj()->SendMsg(NULL, in_cpActor, CM_DAMAGE_WEAPON, 0, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x005ACC9D
// FUNCTION: fn_09430
void ESTATE_REFRESH::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetHandicapState(in_cpActor, BODY_STUN);
	in_cpActor->ResetHandicapState(in_cpActor, BODY_SLEEP);
	in_cpActor->ResetHandicapState(in_cpActor, HEALTH_CURSE);
	in_cpActor->ResetHandicapState(in_cpActor, BODY_STONECURSE);
	in_cpActor->ResetHandicapState(in_cpActor, HEALTH_POISON);
	in_cpActor->ResetHandicapState(in_cpActor, HEALTH_BLIND);
	in_cpActor->ResetHandicapState(in_cpActor, HEALTH_SILENCE);
	in_cpActor->ResetHandicapState(in_cpActor, HEALTH_BLOODING);
	in_cpActor->ResetHandicapState(in_cpActor, HEALTH_CONFUSION);
	in_cpActor->ResetHandicapState(in_cpActor, BODY_FREEZING);
	in_cpActor->ResetHandicapState(in_cpActor, HANDICAPSTATE_DEEPSLEEP);
	in_cpActor->ResetHandicapState(in_cpActor, BODY_BURNNING);
	in_cpActor->ResetHandicapState(in_cpActor, HANDICAPSTATE_FROSTMISTY);
	in_cpActor->ResetHandicapState(in_cpActor, HANDICAPSTATE_COLD);
	in_cpActor->ResetEffective(EFST_TOXIN, 0);
	in_cpActor->ResetEffective(EFST_PARALYSE, 0);
	in_cpActor->ResetEffective(EFST_VENOMBLEED, 0);
	in_cpActor->ResetEffective(EFST_MAGICMUSHROOM, 0);
	in_cpActor->ResetEffective(EFST_DEATHHURT, 0);
	in_cpActor->ResetEffective(EFST_PYREXIA, 0);
	in_cpActor->ResetEffective(EFST_OBLIVIONCURSE, 0);
	in_cpActor->ResetEffective(EFST_MARSHOFABYSS, 0);
	in_cpActor->ResetEffective(EFST_MANDRAGORA, 0);
	in_cpActor->ResetAllEffective(5);
}

// FOLDED: fn_01968
bool ESTATE_ZENKAI::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// OFFSET: 0x005ACDD5
// FUNCTION: fn_09431
void ESTATE_STONEHARDSKIN::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() == PC_TYPE)
	{
		(static_cast<CPC*>(in_cpActor)->m_characterInfo.plusDEF) += in_Val2;
		in_cpActor->UpdateParameterValue(VAR_ITEMDEFPOWER, 0);
	}
	in_cpActor->OnChangeStatusAmount(SKID_RK_STONEHARDSKIN, VAR_MDEFPOWER, 9999, in_Val2);
}

// OFFSET: 0x005ACC45
// FUNCTION: fn_09428
void ESTATE_STONEHARDSKIN::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() == PC_TYPE)
	{
		(static_cast<CPC*>(in_cpActor)->m_characterInfo.plusDEF) -= in_Val2;
		in_cpActor->UpdateParameterValue(VAR_ITEMDEFPOWER, 0);
	}
	in_cpActor->ResetStatusAmount(SKID_RK_STONEHARDSKIN, 47);
}

// ICF-folded into the keeper named on each line: the base linker kept one copy, the logic is the keeper's (#304)
// OFFSET: 0x005A6853
// FUNCTION: fn_09180
bool ESTATE_RENOVATIO::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	if (in_cpActor->IsRightProperty(PROPERTY_UNDEAD) != 0)  // 0x5a6853: not for the undead
		return false;
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_ODINS_POWER::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_BEER_BOTTLE_CAP::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// OFFSET: 0x0043F197
// FUNCTION: fn_02002
bool ESTATE_OVERLAPEXPUP::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	if (in_cpActor->GetEffective(1123, 0))
		return false;
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_PC_IZ_DUN05::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_SKF_CAST::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_SKF_ASPD::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_SKF_ATK::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_SKF_MATK::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_REWARD_PLUSONLYJOBEXP::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_ENERGY_DRINK_RESERCH::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_EXTRACT_SALAMINE_JUICE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_VENOMIMPRESS::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_POISONINGWEAPON::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_WEAPONBLOCKING::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// OFFSET: 0x005AAD56
// FUNCTION: fn_09352
bool ESTATE_WEAPONBLOCKING_POSTDELAY::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	in_cpActor->ResetEffective(EFST_WEAPONBLOCK_ON, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_CLOAKINGEXCEED::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_HALLUCINATIONWALK::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_HALLUCINATIONWALK_POSTDELAY::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_ROLLINGCUTTER::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_FEARBREEZE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_ACCELERATION::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_HOVERING::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_OVERHEAT_LIMITPOINT::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_OVERHEAT::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_INFRAREDSCAN::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_ANALYZE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_MAGNETICFIELD::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_NEUTRALBARRIER_MASTER::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_STEALTHFIELD_MASTER::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_FIXEDCASTINGTM_REDUCE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_AB_SECRAMENT::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_GN_TRAINING_SWORD::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_GN_REMODELING_CART::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_GN_CARTBOOST::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

bool ESTATE_MACRO_PLAY::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_WATER_BARRIER::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_ZEPHYR::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_POWER_OF_GAIA::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_EL_WAIT::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_EL_COST::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_EL_PASSIVE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_PYROTECHNIC_OPTION::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_HEATER_OPTION::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_TROPIC_OPTION::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_AQUAPLAY_OPTION::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_COOLER_OPTION::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_CHILLY_AIR_OPTION::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_GUST_OPTION::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_BLAST_OPTION::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_WILD_STORM_OPTION::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_PETROLOGY_OPTION::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_CURSED_SOIL_OPTION::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_UPHEAVAL_OPTION::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_EL_DEFENSIVE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_CIRCLE_OF_FIRE_OPTION::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_FIRE_CLOAK_OPTION::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_WATER_SCREEN_OPTION::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_WATER_DROP_OPTION::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_WIND_STEP_OPTION::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_WIND_CURTAIN_OPTION::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_SOLID_SKIN_OPTION::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_STONE_SHIELD_OPTION::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_EL_OFFENSIVE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_TIDAL_WEAPON_OPTION::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_NEEDLE_OF_PARALYZE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_PAIN_KILLER::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_OVERED_BOOST::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_CBC::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_EQC::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_GRANITIC_ARMOR::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_PYROCLASTIC::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_VOLCANIC_ASH::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_FIGHTINGSPIRIT::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_ZENKAI@@
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_STONEHARDSKIN::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_08216
bool ESTATE_CRUSHSTRIKE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_REFRESH::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}
