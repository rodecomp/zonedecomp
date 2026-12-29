#include "EStateTypeInfo2rd2.h"
#include "Actor.h"
#include "CPCFriendClass.h"
#include "ZoneEnums.h"

// OFFSET: 0x005A8F01
// FUNCTION: fn_09263
void ESTATE_EXTREMITYFIST::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() == PC_TYPE)
		CPCFriendClass::SPRecoveryProhibitionSet((CPC*)in_cpActor);
}

// OFFSET: 0x005A800E
// FUNCTION: fn_09222
void ESTATE_EXTREMITYFIST::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() == PC_TYPE)
		CPCFriendClass::SPRecoveryProhibitionReset((CPC*)in_cpActor);
}

// FOLDED: fn_01968
bool ESTATE_EXTREMITYFIST::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}
