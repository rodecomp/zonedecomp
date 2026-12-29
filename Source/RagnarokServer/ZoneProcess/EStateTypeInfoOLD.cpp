#include "EStateTypeInfoOLD.h"
#include "Actor.h"
#include "ZoneEnums.h"

// OFFSET: 0x005FDAF0
// FUNCTION: fn_12196
void ESTATE_DEC_AGI::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetEffective(EFST_ADORAMUS, 0);
	in_cpActor->ResetEffective(EFST_INC_AGI, 0);
	in_cpActor->ResetEffective(EFST_TWOHANDQUICKEN, 0);
	in_cpActor->ResetEffective(EFST_ADRENALINE, 0);
	in_cpActor->ResetEffective(EFST_SPEARQUICKEN, 0);
	in_cpActor->ResetEffective(EFST_CARTBOOST, 0);
	in_cpActor->ResetEffective(EFST_ONEHANDQUICKEN, 0);
	in_cpActor->ResetEffective(EFST_ADRENALINE2, 0);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// OFFSET: 0x005FDB7C
// FUNCTION: fn_12197
void ESTATE_FIGHTINGSPIRIT::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_ATTPOWER, in_Val2);
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
}

// OFFSET: 0x005FD7C5
// FUNCTION: fn_12188
void ESTATE_FIGHTINGSPIRIT::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_ATTPOWER, -in_Val2);
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
}
