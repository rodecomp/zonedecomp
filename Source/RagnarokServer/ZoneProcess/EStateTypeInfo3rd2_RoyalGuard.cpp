#include "EStateTypeInfo3rd2_RoyalGuard.h"
#include "Actor.h"
#include "ZoneEnums.h"

// FOLDED: fn_08216
bool ESTATE_EXEEDBREAK::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// OFFSET: 0x005B2172
// FUNCTION: fn_09652
void ESTATE_EXEEDBREAK::SetComplete(CActor* in_cpActor, const int in_Time, const int in_Val1, const int in_Val2, const int in_Val3)
{
	in_cpActor->m_fvarshistory_NearPhysicsAtkPercent.Set(SKID_LG_EXEEDBREAK, in_Val1);
}

// OFFSET: 0x005B20F4
// FUNCTION: fn_09650
void ESTATE_EXEEDBREAK::ResetComplete(CActor* in_cpActor, const int in_Val1, const int in_Val2, const int in_Val3)
{
	in_cpActor->m_fvarshistory_NearPhysicsAtkPercent.Reset(SKID_LG_EXEEDBREAK);
}
