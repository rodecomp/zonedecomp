#include "EStateTypeInfo3rd2_ShadowChaser.h"
#include "Actor.h"
#include "SkillID.h"
#include "ZoneEnums.h"

// OFFSET: 0x005B277C
// FUNCTION: fn_09664
void ESTATE_MANHOLE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ValidTest_MoveBlock();
	in_cpActor->ValidTest_SkillUseBlock();
	in_cpActor->ValidTest_MeleeAtkBlock();
	in_cpActor->ValidTest_ItemUseBlock();
}

// OFFSET: 0x005B256B
// FUNCTION: fn_09658
void ESTATE_MANHOLE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ValidTest_MoveBlock();
	in_cpActor->ValidTest_SkillUseBlock();
	in_cpActor->ValidTest_MeleeAtkBlock();
	in_cpActor->ValidTest_ItemUseBlock();
}

// OFFSET: 0x005B261E
// FUNCTION: fn_09661
bool ESTATE_BLOODYLUST::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(m_EfstID, 0))
		return false;
	if (in_cpActor->GetEffective(EFST_BERSERK, 0))
		return false;
	return true;
}

// OFFSET: 0x005B2713
// FUNCTION: fn_09663
void ESTATE_BLOODYLUST::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	int sp = 0;
	in_cpActor->GetParameterValue(VAR_SP, sp);
	in_cpActor->UpdateParameterValue(VAR_SP, -sp);
	int percent = 0;
	in_cpActor->GetParameterValue(VAR_MAXHPPERCENT, percent);
	in_cpActor->SetEffective(EFST_BERSERK, 9999, (percent > 100 ? 100 : percent) * 2, 0, 0, 0);
}

// OFFSET: 0x005B2555
// FUNCTION: fn_09657
void ESTATE_BLOODYLUST::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetEffective(EFST_BERSERK, 0);
}

// OFFSET: 0x005B27EC
// FUNCTION: fn_09666
void ESTATE_TETANY::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_MoveBlock.Set(SKID_ALL_TETANY);
	in_cpActor->m_fvarb_SkillUseBlock.Set(SKID_ALL_TETANY);
	in_cpActor->m_fvarb_ItemUseBlock.Set(SKID_ALL_TETANY);
	in_cpActor->m_fvarb_MeleeAtkBlock.Set(SKID_ALL_TETANY);
}

// OFFSET: 0x005B25DB
// FUNCTION: fn_09660
void ESTATE_TETANY::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_MoveBlock.Reset(SKID_ALL_TETANY);
	in_cpActor->m_fvarb_SkillUseBlock.Reset(SKID_ALL_TETANY);
	in_cpActor->m_fvarb_ItemUseBlock.Reset(SKID_ALL_TETANY);
	in_cpActor->m_fvarb_MeleeAtkBlock.Reset(SKID_ALL_TETANY);
}
