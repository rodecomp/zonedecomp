// EStateTypeInfo3rd2_Genetic.obj: the Genetic's cooking effect states (base build PDB).
#include "AegisBuilds.h"
#include "EStateTypeInfo3rd2_Genetic.h"
#include "EStateTypeInfoAll.h"
#include "Actor.h"
#include "CharacterMgr.h"
#include "ITZMsg.h"
#include "SkillID.h"
#include <stdlib.h>
#include <map>
#include "ZoneEnums.h"

// CActor's status maps (+0x378, +0x388, +0x398, +0x3a8), not declared in Actor.h yet

// OFFSET: 0x005B1D35
// FUNCTION: fn_09642
void ESTATE_SAVAGE_STEAK::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->OnChangeStatusAmount(SKID_ITEM_SAVAGE_STEAK, VAR_STR, in_Time + 10, 20);
}

// OFFSET: 0x005B1700
// FUNCTION: fn_09619
void ESTATE_SAVAGE_STEAK::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetStatusAmount(SKID_ITEM_SAVAGE_STEAK, 0);
}

// OFFSET: 0x005B1884
// FUNCTION: fn_09625
void ESTATE_COCKTAIL_WARG_BLOOD::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->OnChangeStatusAmount(SKID_ITEM_COCKTAIL_WARG_BLOOD, VAR_INT, in_Time + 10, 20);
}

// OFFSET: 0x005B1339
// FUNCTION: fn_09603
void ESTATE_COCKTAIL_WARG_BLOOD::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetStatusAmount(SKID_ITEM_COCKTAIL_WARG_BLOOD, 0);
}

// OFFSET: 0x005B1C1C
// FUNCTION: fn_09637
void ESTATE_MINOR_BBQ::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->OnChangeStatusAmount(SKID_ITEM_MINOR_BBQ, VAR_VIT, in_Time + 10, 20);
}

// OFFSET: 0x005B15FB
// FUNCTION: fn_09614
void ESTATE_MINOR_BBQ::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetStatusAmount(SKID_ITEM_MINOR_BBQ, 0);
}

// OFFSET: 0x005B1D57
// FUNCTION: fn_09643
void ESTATE_SIROMA_ICE_TEA::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->OnChangeStatusAmount(SKID_ITEM_SIROMA_ICE_TEA, VAR_DEX, in_Time + 10, 20);
}

// OFFSET: 0x005B1716
// FUNCTION: fn_09620
void ESTATE_SIROMA_ICE_TEA::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetStatusAmount(SKID_ITEM_SIROMA_ICE_TEA, 0);
}

// OFFSET: 0x005B18A6
// FUNCTION: fn_09626
void ESTATE_DROCERA_HERB_STEAMED::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->OnChangeStatusAmount(SKID_ITEM_DROCERA_HERB_STEAMED, VAR_AGI, in_Time + 10, 20);
}

// OFFSET: 0x005B134F
// FUNCTION: fn_09604
void ESTATE_DROCERA_HERB_STEAMED::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetStatusAmount(SKID_ITEM_DROCERA_HERB_STEAMED, 0);
}

// OFFSET: 0x005B1D13
// FUNCTION: fn_09641
void ESTATE_PUTTI_TAILS_NOODLES::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->OnChangeStatusAmount(SKID_ITEM_PUTTI_TAILS_NOODLES, VAR_LUK, in_Time + 10, 20);
}

// OFFSET: 0x005B16EA
// FUNCTION: fn_09618
void ESTATE_PUTTI_TAILS_NOODLES::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetStatusAmount(SKID_ITEM_PUTTI_TAILS_NOODLES, 0);
}

// OFFSET: 0x005B1C9E
// FUNCTION: fn_09639
void ESTATE_MYSTERIOUS_POWDER::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, -2);
}

// OFFSET: 0x005B1673
// FUNCTION: fn_09616
void ESTATE_MYSTERIOUS_POWDER::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, 2);
}

// OFFSET: 0x005B1B88
// FUNCTION: fn_09636
void ESTATE_MELON_BOMB::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_Val2 < 0)
	{
		int efstID = m_EfstID;
		in_cpActor->m_MspdSlowPercentEfstList[efstID] = 1;
	}
	else if (in_Val2 > 0)
	{
		int efstID = m_EfstID;
		in_cpActor->m_MspdHastePercentEfstList[efstID] = 1;
	}
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	if (in_Val3 < 0)
	{
		int efstID = m_EfstID;
		in_cpActor->m_AspdSlowPercentEfstList[efstID] = 2;
	}
	else if (in_Val3 > 0)
	{
		int efstID = m_EfstID;
		in_cpActor->m_AspdHastePercentEfstList[efstID] = 2;
	}
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
}

// OFFSET: 0x005B12B3
// FUNCTION: fn_09601
void ESTATE_BANANA_BOMB_SITDOWN_POSTDELAY::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->SetEffective(EFST_SITDOWN_FORCE, in_Val1, 1, 0, 0, 0);
}

// OFFSET: 0x005B1802
// FUNCTION: fn_09623
void ESTATE_BANANA_BOMB::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->OnChangeStatusAmount(SKID_ITEM_BANANA_BOMB, VAR_LUK, in_Time + 10, -77);
}

// OFFSET: 0x005B129D
// FUNCTION: fn_09600
void ESTATE_BANANA_BOMB::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetStatusAmount(SKID_ITEM_BANANA_BOMB, 0);
}

// OFFSET: 0x005B1824
// FUNCTION: fn_09624
void ESTATE_BOOST500::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	int value = in_Val1;
	CITZMsg msg;
	msg.m_command = value < 0 ? 0x12 : 0x11;
	msg.m_pad0 = 0;
	msg.m_statusID = VAR_PLUSASPDPERCENT;
	msg.m_amount = abs(value);
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// OFFSET: 0x005B12D7
// FUNCTION: fn_09602
void ESTATE_BOOST500::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CITZMsg msg;
	int value = -in_Val1;
	msg.m_command = value < 0 ? 0x12 : 0x11;
	msg.m_pad0 = 0;
	msg.m_statusID = VAR_PLUSASPDPERCENT;
	msg.m_amount = abs(value);
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// OFFSET: 0x005B1928
// FUNCTION: fn_09628
void ESTATE_EXTRACT_WHITE_POTION_Z::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	int value = in_Val1;
	CITZMsg msg;
	msg.m_command = value < 0 ? 0x12 : 0x11;
	msg.m_pad0 = 0;
	msg.m_statusID = VAR_HPACCELERATION;
	msg.m_amount = abs(value);
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// OFFSET: 0x005B13C7
// FUNCTION: fn_09606
void ESTATE_EXTRACT_WHITE_POTION_Z::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CITZMsg msg;
	int value = -in_Val1;
	msg.m_command = value < 0 ? 0x12 : 0x11;
	msg.m_pad0 = 0;
	msg.m_statusID = VAR_HPACCELERATION;
	msg.m_amount = abs(value);
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// OFFSET: 0x005B1988
// FUNCTION: fn_09629
void ESTATE_FULL_SWING_K::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	int value = in_Val1;
	CITZMsg msg;
	msg.m_command = value < 0 ? 0x12 : 0x11;
	msg.m_pad0 = 0;
	msg.m_statusID = VAR_ATTPOWER;
	msg.m_amount = abs(value);
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// OFFSET: 0x005B1429
// FUNCTION: fn_09607
void ESTATE_FULL_SWING_K::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CITZMsg msg;
	int value = -in_Val1;
	msg.m_command = value < 0 ? 0x12 : 0x11;
	msg.m_pad0 = 0;
	msg.m_statusID = VAR_ATTPOWER;
	msg.m_amount = abs(value);
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// FOLDED: fn_09627
void ESTATE_LIFE_FORCE_F::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	int value = in_Val1;
	CITZMsg msg;
	msg.m_command = value < 0 ? 0x12 : 0x11;
	msg.m_pad0 = 0;
	msg.m_statusID = VAR_MAXSPPERCENT;
	msg.m_amount = abs(value);
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// FOLDED: fn_09605
void ESTATE_LIFE_FORCE_F::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CITZMsg msg;
	int value = -in_Val1;
	msg.m_command = value < 0 ? 0x12 : 0x11;
	msg.m_pad0 = 0;
	msg.m_statusID = VAR_MAXSPPERCENT;
	msg.m_amount = abs(value);
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// OFFSET: 0x005B1B28
// FUNCTION: fn_09635
void ESTATE_MANA_PLUS::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	int value = in_Val1;
	CITZMsg msg;
	msg.m_command = value < 0 ? 0x12 : 0x11;
	msg.m_pad0 = 0;
	msg.m_statusID = 200;
	msg.m_amount = abs(value);
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// OFFSET: 0x005B1599
// FUNCTION: fn_09613
void ESTATE_MANA_PLUS::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CITZMsg msg;
	int value = -in_Val1;
	msg.m_command = value < 0 ? 0x12 : 0x11;
	msg.m_pad0 = 0;
	msg.m_statusID = 200;
	msg.m_amount = abs(value);
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// OFFSET: 0x005B1C3E
// FUNCTION: fn_09638
void ESTATE_MUSTLE_M::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	int value = in_Val1;
	CITZMsg msg;
	msg.m_command = value < 0 ? 0x12 : 0x11;
	msg.m_pad0 = 0;
	msg.m_statusID = VAR_MAXHPPERCENT;
	msg.m_amount = abs(value);
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// OFFSET: 0x005B1611
// FUNCTION: fn_09615
void ESTATE_MUSTLE_M::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CITZMsg msg;
	int value = -in_Val1;
	msg.m_command = value < 0 ? 0x12 : 0x11;
	msg.m_pad0 = 0;
	msg.m_statusID = VAR_MAXHPPERCENT;
	msg.m_amount = abs(value);
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// OFFSET: 0x005B1CB3
// FUNCTION: fn_09640
void ESTATE_PROMOTE_HEALTH_RESERCH::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	int value = in_Val1;
	CITZMsg msg;
	msg.m_command = value < 0 ? 0x12 : 0x11;
	msg.m_pad0 = 0;
	msg.m_statusID = VAR_MAXHPAMOUNT;
	msg.m_amount = abs(value);
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// OFFSET: 0x005B1688
// FUNCTION: fn_09617
void ESTATE_PROMOTE_HEALTH_RESERCH::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	CITZMsg msg;
	int value = -in_Val1;
	msg.m_command = value < 0 ? 0x12 : 0x11;
	msg.m_pad0 = 0;
	msg.m_statusID = VAR_MAXHPAMOUNT;
	msg.m_amount = abs(value);
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// OFFSET: 0x005B1D79
// FUNCTION: fn_09644
void ESTATE_VITATA_500::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	{
		int value = in_Val1;
		CITZMsg msg;
		msg.m_command = value < 0 ? 0x12 : 0x11;
		msg.m_pad0 = 0;
		msg.m_statusID = VAR_SPACCELERATION;
		msg.m_amount = abs(value);
		CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
	}
	{
		int value = in_Val2;
		CITZMsg msg;
		msg.m_command = value < 0 ? 0x12 : 0x11;
		msg.m_pad0 = 0;
		msg.m_statusID = VAR_MAXSPPERCENT;
		msg.m_amount = abs(value);
		CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
	}
}

// OFFSET: 0x005B172C
// FUNCTION: fn_09621
void ESTATE_VITATA_500::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	{
		CITZMsg msg;
		int value = -in_Val1;
		msg.m_command = value < 0 ? 0x12 : 0x11;
		msg.m_pad0 = 0;
		msg.m_statusID = VAR_SPACCELERATION;
		msg.m_amount = abs(value);
		CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
	}
	{
		CITZMsg msg;
		int value = -in_Val2;
		msg.m_command = value < 0 ? 0x12 : 0x11;
		msg.m_pad0 = 0;
		msg.m_statusID = VAR_MAXSPPERCENT;
		msg.m_amount = abs(value);
		CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
	}
}

// ICF-folded into the keeper named on each line: the base linker kept one copy, the logic is the keeper's (#304)
// OFFSET: 0x005B18C8
// FUNCTION: fn_09627
void ESTATE_ENERGY_DRINK_RESERCH::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)  // base: ?SetComplete@ESTATE_LIFE_FORCE_F@@
{
	int value = in_Val1;
	CITZMsg msg;
	msg.m_command = value < 0 ? 0x12 : 0x11;
	msg.m_pad0 = 0;
	msg.m_statusID = VAR_MAXSPPERCENT;
	msg.m_amount = abs(value);
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// OFFSET: 0x005B1365
// FUNCTION: fn_09605
void ESTATE_ENERGY_DRINK_RESERCH::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)  // base: ?ResetComplete@ESTATE_LIFE_FORCE_F@@
{
	CITZMsg msg;
	int value = -in_Val1;
	msg.m_command = value < 0 ? 0x12 : 0x11;
	msg.m_pad0 = 0;
	msg.m_statusID = VAR_MAXSPPERCENT;
	msg.m_amount = abs(value);
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// FOLDED: fn_09624
void ESTATE_EXTRACT_SALAMINE_JUICE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)  // base: ?SetComplete@ESTATE_BOOST500@@
{
	int value = in_Val1;
	CITZMsg msg;
	msg.m_command = value < 0 ? 0x12 : 0x11;
	msg.m_pad0 = 0;
	msg.m_statusID = VAR_PLUSASPDPERCENT;
	msg.m_amount = abs(value);
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// FOLDED: fn_09602
void ESTATE_EXTRACT_SALAMINE_JUICE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)  // base: ?ResetComplete@ESTATE_BOOST500@@
{
	CITZMsg msg;
	int value = -in_Val1;
	msg.m_command = value < 0 ? 0x12 : 0x11;
	msg.m_pad0 = 0;
	msg.m_statusID = VAR_PLUSASPDPERCENT;
	msg.m_amount = abs(value);
	CCharacterMgr::GetObj()->SendCommand(in_cpActor->GetAccountID(), &msg);
}

// FOLDED: fn_01968
bool ESTATE_BANANA_BOMB::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_BOOST500::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_COCKTAIL_WARG_BLOOD::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_DROCERA_HERB_STEAMED::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_EXTRACT_WHITE_POTION_Z::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_FULL_SWING_K::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_LIFE_FORCE_F::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_MANA_PLUS::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_MELON_BOMB::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_MINOR_BBQ::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_MUSTLE_M::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_MYSTERIOUS_POWDER::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_PROMOTE_HEALTH_RESERCH::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_PUTTI_TAILS_NOODLES::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_SAVAGE_STEAK::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_SIROMA_ICE_TEA::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}

// FOLDED: fn_01968
bool ESTATE_VITATA_500::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	in_cpActor->ResetEffective(m_EfstID, 0);
	return true;
}
