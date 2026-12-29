#include "Actor.h"
#include "SKcastingTMvar.h"
#include "CSKCastingApplyObjMgr.h"
#include "ZoneEnums.h"
#include <new>

// OFFSET: 0x00509BB5
// FUNCTION: fn_05743
void operationFUNC_ADD_SFCT_CONSUME_AMOUNT(CActor* actor, int id, int value, int)
{
	actor->SetEffective(EFST_FIXEDCASTINGTM_REDUCE, id, 1, value, 0, 0);
}

// OFFSET: 0x00509BD9
// FUNCTION: fn_05744
void operationFUNC_ADD_SFCT_CONSUME_PERMILL(CActor* actor, int id, int value, int)
{
	actor->SetEffective(EFST_FIXEDCASTINGTM_REDUCE, id, 1, 0, value, 0);
}

// OFFSET: 0x00509BFD
// FUNCTION: fn_05745
void operationFUNC_ADD_SFCT_EQUIP_AMOUNT(CActor* actor, int id, int value, int applyType)
{
	SKcastingTMvarStuff::CIdentity identity(SKcastingTMvarStuff::IDENTITY_ITEM, id);
	actor->FixedSKcastingTMPropertyAmountAdd(std::tr1::shared_ptr<SKcastingTMvarStuff::CItem>(
		new (std::nothrow) SKcastingTMvarStuff::CItem(identity, CSKCastingApplyObjMgr::GetObj()->GetApplyer(applyType), value)));
}

// OFFSET: 0x00509CC2
// FUNCTION: fn_05746
void operatorFUNC_DEL_SFCT_EQUIP_AMOUNT(CActor* actor, int id, int)
{
	actor->FixedSKcastingTMPropertyAmountRemove(SKcastingTMvarStuff::CIdentity(SKcastingTMvarStuff::IDENTITY_ITEM, id));
}

// OFFSET: 0x00509D03
// FUNCTION: fn_05747
void operatorFUNC_ADD_SFCT_EQUIP_PERMILL(CActor* actor, int id, int value, int applyType)
{
	SKcastingTMvarStuff::CIdentity identity(SKcastingTMvarStuff::IDENTITY_ITEM, id);
	actor->FixedSKcastingTMPropertyPermillAdd(std::tr1::shared_ptr<SKcastingTMvarStuff::CItem>(
		new (std::nothrow) SKcastingTMvarStuff::CItem(identity, CSKCastingApplyObjMgr::GetObj()->GetApplyer(applyType), value)));
}

// OFFSET: 0x00509DC8
// FUNCTION: fn_05748
void operatorFUNC_DEL_SFCT_EQUIP_PERMILL(CActor* actor, int id, int)
{
	actor->FixedSKcastingTMPropertyPermillRemove(SKcastingTMvarStuff::CIdentity(SKcastingTMvarStuff::IDENTITY_ITEM, id));
}
