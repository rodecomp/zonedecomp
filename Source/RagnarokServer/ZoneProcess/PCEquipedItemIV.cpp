#include "stdafx.h"
#include <winsock2.h>
#include <mmsystem.h>
#undef GetJob
short GetThirdJobGroup(short job);
#include "PCEquipedItemIV.h"
#include "AegisChanges.h"
#include "GameNames.h"
#include "PartyBookingPacket.h"
#include "InventoryType.h"
#include "PCItemInventoryMgr.h"
#include "PC.h"
#include "ITP.h"
#include "ITPMgr.h"
#include "Item.h"
#include "ZoneProcessStuff.h"
#include "JobCodeForItem.h"
#include "ZoneEnums.h"
#include "ItemServer/specialitemmgr.h"
#include "ItemRandomOption/CItemRandomOptMgr.h"

// Parameter 77 (0x4d): the right hand's item with the left hand's in the upper half. ASB7 has both item numbers whole, in
// a request of their own (0x18).

static const unsigned long HEAD_INFO[3] = { 1, 0x100, 0x200 };
static const unsigned long HEAD_COSTUME_INFO[3] = { 0x1000, 0x400, 0x800 };
unsigned long location[10] = { 1, 0x10, 0x20, 2, 4, 0x40, 8, 0x80, 0x100, 0x200 };

namespace
{
	const int GetVARInLocation(unsigned long loc, unsigned short type);
	int GetRefiningDefPowerValue(int r);
}

namespace
{
	// OFFSET: 0x0052F8B5
	// FUNCTION: fn_06399
	const int GetVARInLocation(unsigned long loc, unsigned short type)
	{
		switch (loc)
		{
		case LOCATION_HEAD:
		case LOCATION_COSTUME_HEAD:
		case LOCATION_COSTUME_HEAD_TMB:
			return 0x4e;
		case LOCATION_HEAD2:
		case LOCATION_COSTUME_HEAD2:
		case LOCATION_COSTUME_HEAD_TM:
		case LOCATION_COSTUME_HEAD_TB:
			return 0x38;
		case LOCATION_HEAD3:
		case LOCATION_COSTUME_HEAD3:
		case LOCATION_COSTUME_HEAD_MB:
			return 0x39;
		default:
			switch (type)
			{
			case 0xb:
			case 0xc:
				return 0x38;
			case 0xd:
				return 0x39;
			case 0xe:
				return 0x4e;
			default:
				return 0;
			}
		case LOCATION_ROBE:
		case LOCATION_COSTUME_ROBE:
			return 0xce;
		}
	}

	// OFFSET: 0x0052F84C
	// FUNCTION: fn_06397
	AEGIS_NOINLINE int GetRefiningDefPowerValue(int r)
	{
		static const int table[20] = { 1, 2, 3, 4, 6, 8, 10, 12, 15, 18, 21, 24, 28, 32, 36, 40, 45, 50, 55, 60 };
		if (r < 1 || r > 20)
			return 0;
		return table[r - 1];
	}
}

// OFFSET: 0x0052ED0C
// FUNCTION: fn_06374
CPCEquipedItemIV::CPCEquipedItemIV()
{
}

// OFFSET: 0x0052ED38
// FUNCTION: fn_06375
CPCEquipedItemIV::~CPCEquipedItemIV()
{
}

// Base 0x4c171d also clears matkPower (+0x3c) and the costume slots (+0x70..+0x7c); a pool PC's heap is not zeroed.
// OFFSET: 0x0052F96B
// FUNCTION: fn_06401
void CPCEquipedItemIV::Init()
{
	m_wearState = 0;
	CPCItemInventory::Init();
	m_statusValueOfItem.agiValue = 0;
	m_statusValueOfItem.dexValue = 0;
	m_statusValueOfItem.intValue = 0;
	m_statusValueOfItem.lukValue = 0;
	m_statusValueOfItem.strValue = 0;
	m_statusValueOfItem.vitValue = 0;
	m_plusPowerOfItem.rightAttackPower = 0;
	m_plusPowerOfItem.leftAttackPower = 0;
	m_plusPowerOfItem.defencePower = 0;
	m_plusPowerOfItem.magicDefPower = 0;
	m_plusPowerOfItem.equipedArrowAttPow = 0;
	m_plusPowerOfItem.leftrefiningAttPower = 0;
	m_plusPowerOfItem.rightrefiningAttPower = 0;
	m_plusPowerOfItem.refiningDefPower = 0;
	m_plusPowerOfItem.matkPower = 0;
	m_head = 0;
	m_body = 0;
	m_larm = 0;
	m_rarm = 0;
	m_robe = 0;
	m_shoes = 0;
	m_accessory1 = 0;
	m_accessory2 = 0;
	m_arrow = 0;
	m_head2 = 0;
	m_head3 = 0;
	m_costumeHead = 0;
	m_costumeHead2 = 0;
	m_costumeHead3 = 0;
	m_costumeRobe = 0;
	m_armorShadow = 0;
	m_weaponShadow = 0;
	m_shieldShadow = 0;
	m_shoesShadow = 0;
	m_rightAccessoryShadow = 0;
	m_leftAccessoryShadow = 0;
}

#pragma pack(push, 1)
struct PACKET_ZC_NOTIFY_BIND_ON_EQUIP
{
	short PacketType;
	short index;
};
#pragma pack(pop)

// INLINED
static inline CARItemPtr EmptyItemPtr()
{
	return CARItemPtr(NULL);
}

// The effects of an item go in force one by one (its status values, its special effect, each card) and are marked in
// its effect mask, so that Remove undoes just those (0x4e1f8f, 0x4e2159, 0x4e2b64).
// OFFSET: 0x0052ED9F
// FUNCTION: fn_06377
IVItItem* CPCEquipedItemIV::Add(CARItemPtr item, int a, int b)
{
	IVItItem* const p = item;
	if (p == 0)
		return 0;
	p->ClearScriptValues();  // 0x52edc1
	if (p->GetType() == INVENTORYITEMTYPE_NORMALARROWITEM)
		p->SetWearState(a);
	else if (p->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
		p->SetWearState(a);
	if (!IsMapPropertyIneffectiveEquipItem(m_owner->m_owner, p->m_ID))
	{
		ApplyItemStatus(p);
		p->SetEffectApplied(ITEMEFFECT_STATUS);
	}
	ProcessItemProperty(p);
	IVItItem* r = CPCItemInventory::Add(item, a, 0);
	if (r != 0)
	{
		StartItemEffect(r, false);
		m_owner->HireItemCheckAdd(EQUIPMENT, r);
		if (!r->m_isBind)
		{
			CITP* itp = g_itpMgr.GetITP(r->m_ID);
			if (itp != 0 && itp->IsBindOnEquip())
			{
				r->m_isBind = true;
				PACKET_ZC_NOTIFY_BIND_ON_EQUIP packet;
				packet.PacketType = HEADER_ZC_NOTIFY_BIND_ON_EQUIP;
				packet.index = r->m_index;
				m_owner->m_owner->Send(sizeof(packet), (char*)&packet);
			}
		}
	}
	return r;
}

// OFFSET: 0x005313A3
// FUNCTION: fn_06417
CARItemPtr CPCEquipedItemIV::Remove(short index, short count)
{
	IVItItem* item = SearchItemByIndex(index);
	if (item == 0)
		return CARItemPtr();
	if (item != 0)
	{
		EndItemEffect(item, false);
		if (item->IsEffectApplied(ITEMEFFECT_STATUS) == true)
		{
			RemoveItemStatus(item);
			item->ResetEffectApplied(ITEMEFFECT_STATUS);
		}
		ProcessItemPropertyOnTakeOff(item);
		if (g_itpMgr.GetITP(item->m_ID) != 0)
		{
			if (item->GetType() == INVENTORYITEMTYPE_NORMALARROWITEM)
				item->SetWearState(0);
			else if (item->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
				item->SetWearState(0);
		}
	}
	return CPCItemInventory::Remove(index, count);
}

// OFFSET: 0x0052F58A
// FUNCTION: fn_06392
short CPCEquipedItemIV::GetJob()
{
	Request req;
	req.SetID(6);
	req.par1 = VAR_JOB;
	m_owner->OnMediatorRequest(&req);
	return (short)req.par2;
}

// OFFSET: 0x0052F5B0
// FUNCTION: fn_06393
int CPCEquipedItemIV::GetLevel()
{
	Request req;
	req.SetID(6);
	req.par1 = VAR_CLEVEL;
	m_owner->OnMediatorRequest(&req);
	return req.par2;
}

// OFFSET: 0x0052F867
// FUNCTION: fn_06398
short CPCEquipedItemIV::GetStatusValueOfEquipedItem(unsigned long var)
{
	switch (var)
	{
	case VAR_STR:
		return m_statusValueOfItem.strValue;
	case VAR_AGI:
		return m_statusValueOfItem.agiValue;
	case VAR_DEX:
		return m_statusValueOfItem.dexValue;
	case VAR_VIT:
		return m_statusValueOfItem.vitValue;
	case VAR_INT:
		return m_statusValueOfItem.intValue;
	case VAR_LUK:
		return m_statusValueOfItem.lukValue;
	default:
		return 0;
	}
}

// OFFSET: 0x00531285
// FUNCTION: fn_06416
void CPCEquipedItemIV::PlusStatus(CITP* itp)
{
	if (itp != 0)
	{
		Request req;
		req.SetID(7);
		if (itp->PlusDexValue() != 0)
		{
			m_statusValueOfItem.dexValue += itp->PlusDexValue();
			req.par1 = VAR_DEX;
			m_owner->OnMediatorRequest(&req);
		}
		if (itp->PlusStrValue() != 0)
		{
			m_statusValueOfItem.strValue += itp->PlusStrValue();
			req.par1 = VAR_STR;
			m_owner->OnMediatorRequest(&req);
		}
		if (itp->PlusIntValue() != 0)
		{
			m_statusValueOfItem.intValue += itp->PlusIntValue();
			req.par1 = VAR_INT;
			m_owner->OnMediatorRequest(&req);
		}
		if (itp->PlusLukValue() != 0)
		{
			m_statusValueOfItem.lukValue += itp->PlusLukValue();
			req.par1 = VAR_LUK;
			m_owner->OnMediatorRequest(&req);
		}
		if (itp->PlusAgiValue() != 0)
		{
			m_statusValueOfItem.agiValue += itp->PlusAgiValue();
			req.par1 = VAR_AGI;
			m_owner->OnMediatorRequest(&req);
		}
		if (itp->PlusVitValue() != 0)
		{
			m_statusValueOfItem.vitValue += itp->PlusVitValue();
			req.par1 = VAR_VIT;
			m_owner->OnMediatorRequest(&req);
		}
	}
}

// OFFSET: 0x005301AF
// FUNCTION: fn_06406
void CPCEquipedItemIV::MinusStatus(CITP* itp)
{
	if (itp != 0)
	{
		Request req;
		req.SetID(7);
		if (itp->PlusDexValue() != 0)
		{
			m_statusValueOfItem.dexValue -= itp->PlusDexValue();
			req.par1 = VAR_DEX;
			m_owner->OnMediatorRequest(&req);
		}
		if (itp->PlusStrValue() != 0)
		{
			m_statusValueOfItem.strValue -= itp->PlusStrValue();
			req.par1 = VAR_STR;
			m_owner->OnMediatorRequest(&req);
		}
		if (itp->PlusIntValue() != 0)
		{
			m_statusValueOfItem.intValue -= itp->PlusIntValue();
			req.par1 = VAR_INT;
			m_owner->OnMediatorRequest(&req);
		}
		if (itp->PlusLukValue() != 0)
		{
			m_statusValueOfItem.lukValue -= itp->PlusLukValue();
			req.par1 = VAR_LUK;
			m_owner->OnMediatorRequest(&req);
		}
		if (itp->PlusAgiValue() != 0)
		{
			m_statusValueOfItem.agiValue -= itp->PlusAgiValue();
			req.par1 = VAR_AGI;
			m_owner->OnMediatorRequest(&req);
		}
		if (itp->PlusVitValue() != 0)
		{
			m_statusValueOfItem.vitValue -= itp->PlusVitValue();
			req.par1 = VAR_VIT;
			m_owner->OnMediatorRequest(&req);
		}
	}
}

// OFFSET: 0x0052EEAF
// FUNCTION: fn_06378
void CPCEquipedItemIV::NotifyItemProperty(CITP* itp)
{
	if (itp != 0)
	{
		Request req;
		req.SetID(0xb);
		m_owner->OnMediatorRequest(&req);
	}
}

// OFFSET: 0x0052F7CE
// FUNCTION: fn_06396
int CPCEquipedItemIV::GetRefiningAttackValue(IVItItem* item, CITP* itp)
{
	if (item != 0 && itp != 0 && item->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
	{
		int level = itp->GetItemLevel();
		int refining = ((IVItEquipItem*)item)->GetRefiningLevel();
		if (refining <= 15)
		{
			switch (level)
			{
			case 1: return refining * 2;
			case 2: return refining * 3;
			case 3: return refining * 5;
			case 4: return refining * 7;
			}
		}
		else
		{
			switch (level)
			{
			case 1: return refining * 3;
			case 2: return refining * 5;
			case 3: return refining * 7;
			case 4: return refining * 10;
			}
		}
	}
	return 0;
}

// 0x52eed2, name ours: with a weapon in the hand the states of three passive skills start again (taking it off ends them)
// OFFSET: 0x00531DC6
// FUNCTION: fn_06425
void CPCEquipedItemIV::OnTakeOffWeapon(CITP* itp)
{
	if (itp == NULL)
		return;
	itp->GetClass();  // the results are not used: what used them is gone
}

// OFFSET: 0x00531DD9
// FUNCTION: fn_06426
void CPCEquipedItemIV::OnTakeOffArmor(CITP* itp)
{
	if (itp == NULL)
		return;
	itp->GetLocation(GetJob());
	itp->GetType();
}

// OFFSET: 0x0052EED2
// FUNCTION: fn_06379
void CPCEquipedItemIV::SetWeaponLessonStates()
{
	const int dancing = m_owner->m_owner->m_pcSkill.GetSkillLevel(SKID_DC_DANCINGLESSON, 0);
	if (dancing != 0)
		m_owner->m_owner->SetEffective(EFST_DANCINGLESSON_EQUIPPED, 9999, dancing, 0, 0, 0);
	const int musical = m_owner->m_owner->m_pcSkill.GetSkillLevel(SKID_BA_MUSICALLESSON, 0);
	if (musical != 0)
		m_owner->m_owner->SetEffective(EFST_MUSICALLESSON_EQUIPPED, 9999, musical, 0, 0, 0);
	const int mace = m_owner->m_owner->m_pcSkill.GetSkillLevel(SKID_PR_MACEMASTERY, 0);
	if (mace != 0)
		m_owner->m_owner->SetEffective(EFST_MACEMASTERY_EQUIPPED, 9999, mace * 10, 0, 0, 0);
}

// OFFSET: 0x00530E1D
// FUNCTION: fn_06415
void CPCEquipedItemIV::ProcessItemProperty(IVItItem* item)
{
	if (item == 0)
		return;
	CITP* itp = g_itpMgr.GetITP(item->m_ID);
	if (itp == 0)
		return;

	short job = GetJob();
	unsigned short type = itp->GetType();
	Request req;
	req.SetID(10);
	// the cut's jump table: 5 and 9 are the weapons, 8 and 15 the two-handed ones, 10, 16, 17 and 19 the ammunition,
	// 4 and 11 to 14 the armours; the rest (6, 7, 18) do nothing
	switch (type)
	{
	case 5:
	case 9:
	{
		const WEARLOCATION pos = item->GetWearState();
		req.SetID(0x18);
		req.par1 = 0x4d;
		if (pos == LOCATION_LARM)
		{
			IVItEquipItem* right = GetEquipedItem(LOCATION_RARM);
			const ITEMID other = right != 0 ? right->m_ID : 0;
			req.par2 = item->m_ID;
			req.par3 = other;
		}
		else
		{
			IVItEquipItem* left = GetEquipedItem(LOCATION_LARM);
			const ITEMID other = left != 0 ? left->m_ID : 0;
			req.par2 = other;
			req.par3 = item->m_ID;
		}
		m_owner->OnMediatorRequest(&req);
		if (9 == type)
		{
			SetPos(LOCATION_LARM, item);
			SetPos(LOCATION_RARM, item);
		}
		else
		{
			SetPos(pos, item);
		}
		NotifyItemProperty(itp);
		SetWeaponLessonStates();
		return;
	}
	case 8:
	case 15:
		req.par1 = 0x4d;
		req.par2 = itp->m_ITID;
		m_owner->OnMediatorRequest(&req);
		SetPos(LOCATION_LARM, item);
		SetPos(LOCATION_RARM, item);
		NotifyItemProperty(itp);
		return;
	case 10:
	case 16:
	case 17:
	case 19:
	{
		Request arrowReq;
		arrowReq.SetID(8);
		arrowReq.par1 = item->m_index;
		m_owner->OnMediatorRequest(&arrowReq);
		SetPos(LOCATION_ARROW, item);
		return;
	}
	case 4:
	case 0xb:
	case 0xc:
	case 0xd:
	case 0xe:
		break;
	default:
		return;
	}

	unsigned long loc = itp->GetLocation(job);
	if (itp->GetLocation(job) != 0)
	{
		req.par1 = 0;
		req.par2 = itp->GetClass();
		if (4 == type && loc == LOCATION_LARM)
		{
			req.SetID(0x18);
			req.par1 = 0x4d;
			IVItEquipItem* right = GetEquipedItem(LOCATION_RARM);
			const ITEMID other = right != 0 ? right->m_ID : 0;
			req.par2 = item->m_ID;
			req.par3 = other;
			m_owner->OnMediatorRequest(&req);
		}
		else if (4 == type && loc == LOCATION_SHOES)
		{
			req.par1 = 0xa3;
			req.par2 = itp->m_ITID;
			SetPos(LOCATION_SHOES, item);
			m_owner->OnMediatorRequest(&req);
		}
		else
		{
			// the cut sends the request whenever the sprite changes, also with par1 0 (a location it doesn't know)
			bool flag = true;
			if (!m_owner->m_owner->IsItPossible(0x14))
			{
				flag = IsChangeSprite(loc);
				if (flag)
					ResetSprite(loc, job);
			}
			else if (g_itpMgr.IsCostumeItem(loc))
				flag = false;
			// each case sets its own sprite part (0 for a location it doesn't know), not GetVARInLocation's: that one also
			// knows the joined head locations and goes by the location before the type
			switch (type)
			{
			case 4:
				if (loc == LOCATION_HEAD)
				{
					req.par1 = 0x4e;
					SetPos(LOCATION_HEAD, item);
				}
				else if (loc == LOCATION_HEAD2)
				{
					req.par1 = 0x38;
					SetPos(LOCATION_HEAD2, item);
				}
				else if (loc == LOCATION_HEAD3)
				{
					req.par1 = 0x39;
					SetPos(LOCATION_HEAD3, item);
				}
				else if (loc == LOCATION_COSTUME_HEAD)
				{
					req.par1 = 0x4e;
					SetPos(LOCATION_COSTUME_HEAD, item);
				}
				else if (loc == LOCATION_COSTUME_HEAD2)
				{
					req.par1 = 0x38;
					SetPos(LOCATION_COSTUME_HEAD2, item);
				}
				else if (loc == LOCATION_COSTUME_HEAD3)
				{
					req.par1 = 0x39;
					SetPos(LOCATION_COSTUME_HEAD3, item);
				}
				else if (loc == LOCATION_COSTUME_ROBE)
				{
					req.par1 = 0xce;
					SetPos(LOCATION_COSTUME_ROBE, item);
				}
				else if (loc == LOCATION_ROBE)
				{
					req.par1 = 0xce;
					SetPos(LOCATION_ROBE, item);
				}
				break;
			case 0xb:
				req.par1 = 0x38;
				if (g_itpMgr.IsCostumeItem(loc)) { SetPos(LOCATION_COSTUME_HEAD2, item); SetPos(LOCATION_COSTUME_HEAD3, item); }
				else { SetPos(LOCATION_HEAD2, item); SetPos(LOCATION_HEAD3, item); }
				break;
			case 0xc:
				req.par1 = 0x38;
				if (g_itpMgr.IsCostumeItem(loc)) { SetPos(LOCATION_COSTUME_HEAD2, item); SetPos(LOCATION_COSTUME_HEAD, item); }
				else { SetPos(LOCATION_HEAD2, item); SetPos(LOCATION_HEAD, item); }
				break;
			case 0xd:
				req.par1 = 0x39;
				if (g_itpMgr.IsCostumeItem(loc)) { SetPos(LOCATION_COSTUME_HEAD3, item); SetPos(LOCATION_COSTUME_HEAD, item); }
				else { SetPos(LOCATION_HEAD3, item); SetPos(LOCATION_HEAD, item); }
				break;
			case 0xe:
				req.par1 = 0x4e;
				if (g_itpMgr.IsCostumeItem(loc))
				{
					SetPos(LOCATION_COSTUME_HEAD, item);
					SetPos(LOCATION_COSTUME_HEAD2, item);
					SetPos(LOCATION_COSTUME_HEAD3, item);
				}
				else { SetPos(LOCATION_HEAD, item); SetPos(LOCATION_HEAD2, item); SetPos(LOCATION_HEAD3, item); }
				break;
			}
			if (flag)
				m_owner->OnMediatorRequest(&req);
		}
	}
	SetPos(item->GetWearState(), item);
	NotifyItemProperty(itp);
}

// OFFSET: 0x0052F12E
// FUNCTION: fn_06382
int CPCEquipedItemIV::Delete(short index, short count)
{
	IVItItem* item = SearchItemByIndex(index);
	if (item != 0 && item->m_count == count)
	{
		if (item->IsEffectApplied(ITEMEFFECT_STATUS) == true)
		{
			RemoveItemStatus(item);
			item->ResetEffectApplied(ITEMEFFECT_STATUS);
		}
		ProcessItemPropertyOnTakeOff(item);
	}
	return CPCItemInventory::Delete(index, count);
}

// OFFSET: 0x005307D9
// FUNCTION: fn_06413
void CPCEquipedItemIV::ProcessItemPropertyOnTakeOff(IVItItem* item)
{
	if (item == 0)
		return;
	CITP* itp = g_itpMgr.GetITP(item->m_ID);
	if (itp == 0)
		return;
	unsigned short type = itp->GetType();
	Request req;
	req.SetID(10);
	// the same jump table as ProcessItemProperty's
	switch (type)
	{
	case 5:
	case 9:
	{
		const WEARLOCATION pos = item->GetWearState();
		if (pos == LOCATION_LARM)
			m_plusPowerOfItem.leftAttackPower = 0;
		else
			m_plusPowerOfItem.rightAttackPower = 0;
		req.SetID(0x18);
		req.par1 = 0x4d;
		if (pos == (LOCATION_LARM | LOCATION_RARM))
		{
			req.par2 = 0;
			req.par3 = 0;
		}
		else if (pos == LOCATION_LARM)
		{
			IVItEquipItem* right = GetEquipedItem(LOCATION_RARM);
			const ITEMID other = right != 0 ? right->m_ID : 0;
			req.par2 = 0;
			req.par3 = other;
		}
		else if (pos == LOCATION_RARM)
		{
			IVItEquipItem* left = GetEquipedItem(LOCATION_LARM);
			const ITEMID other = left != 0 ? left->m_ID : 0;
			req.par2 = other;
			req.par3 = 0;
		}
		m_owner->OnMediatorRequest(&req);
		if (9 == type)
		{
			SetPos(LOCATION_LARM, 0);
			SetPos(LOCATION_RARM, 0);
		}
		else
		{
			SetPos(pos, 0);
		}
		NotifyItemProperty(itp);
		m_owner->m_owner->ResetEffective(EFST_ENCHANTPOISON, 0);
		m_owner->m_owner->ResetEffective(EFST_ASPERSIO, 0);
		m_owner->m_owner->ResetEffective(EFST_WEAPONPROPERTY, 0);
		m_owner->m_owner->ResetEffective(EFST_SA_WEAPON_PROPERTY, 0);
		m_owner->m_owner->ResetEffective(EFST_HEAT_BARREL, 0);
		m_owner->m_owner->ResetEffective(EFST_DANCINGLESSON_EQUIPPED, 0);
		m_owner->m_owner->ResetEffective(EFST_MUSICALLESSON_EQUIPPED, 0);
		m_owner->m_owner->ResetEffective(EFST_MACEMASTERY_EQUIPPED, 0);
		OnTakeOffWeapon(itp);
		break;
	}
	case 8:
	case 15:
		req.par1 = 0x4d;
		req.par2 = 0;
		m_owner->OnMediatorRequest(&req);
		SetPos(LOCATION_LARM, 0);
		SetPos(LOCATION_RARM, 0);
		NotifyItemProperty(itp);
		m_owner->m_owner->ResetEffective(EFST_ENCHANTPOISON, 0);
		m_owner->m_owner->ResetEffective(EFST_ASPERSIO, 0);
		m_owner->m_owner->ResetEffective(EFST_WEAPONPROPERTY, 0);
		m_owner->m_owner->ResetEffective(EFST_HEAT_BARREL, 0);
		break;
	case 10:
	case 16:
	case 17:
	case 19:
	{
		Request arrowReq;
		arrowReq.SetID(8);
		arrowReq.par1 = 0;
		m_owner->OnMediatorRequest(&arrowReq);
		SetPos(LOCATION_ARROW, 0);
		return;
	}
	case 4:
	case 0xb:
	case 0xc:
	case 0xd:
	case 0xe:
	{
		short job = GetJob();
		unsigned long loc = itp->GetLocation(job);
		if (itp->GetClass() != WEAPONTYPE_NONE)
		{
			req.par2 = 0;
			if (4 == type && loc == LOCATION_LARM)
			{
				req.SetID(0x18);
				req.par1 = 0x4d;
				IVItEquipItem* right = GetEquipedItem(LOCATION_RARM);
				const ITEMID other = right != 0 ? right->m_ID : 0;
				req.par3 = other;
				m_owner->OnMediatorRequest(&req);
			}
			else
			{
				req.par1 = GetVARInLocation(loc, type);
				if (!m_owner->m_owner->IsItPossible(0x14))
				{
					if (!g_itpMgr.IsCostumeItem(loc) && !IsChangeSprite(loc))
						req.par1 = 0;
				}
				else if (g_itpMgr.IsCostumeItem(loc))
					req.par1 = 0;
				if (req.par1 != 0)
					m_owner->OnMediatorRequest(&req);
			}
		}
		else if (4 == type && loc == LOCATION_SHOES)
		{
			req.par1 = 0xa3;
			req.par2 = 0;
			m_owner->OnMediatorRequest(&req);
		}
		if (4 == type)
		{
			SetPos(item->GetWearState(), 0);
		}
		else
		{
			WEARLOCATION wear = item->GetWearState();
			if (wear & 0x100)
				SetPos(LOCATION_HEAD2, 0);
			if (wear & 0x200)
				SetPos(LOCATION_HEAD3, 0);
			if (wear & 1)
				SetPos(LOCATION_HEAD, 0);
			if (wear & 0x400)
				SetPos(LOCATION_COSTUME_HEAD2, 0);
			if (wear & 0x800)
				SetPos(LOCATION_COSTUME_HEAD3, 0);
			if (wear & 0x1000)
				SetPos(LOCATION_COSTUME_HEAD, 0);
			if (wear & 0x2000)
				SetPos(LOCATION_COSTUME_ROBE, 0);
		}
		NotifyItemProperty(itp);
		OnTakeOffArmor(itp);
		if (!m_owner->m_owner->IsItPossible(0x14) && g_itpMgr.IsCostumeItem(loc))
			ChangeSpriteNonCostume(loc, job);
		return;
	}
	default:
		return;
	}
}

// OFFSET: 0x0053033A
// FUNCTION: fn_06408
void CPCEquipedItemIV::StartItemEffect(IVItItem* item, bool in_isAgain)
{
	if (IsMapPropertyIneffectiveEquipItem(m_owner->m_owner, item->GetID()))
		return;
	CPC* const owner = m_owner->m_owner;
	if (!owner->IsMapPropertyBlockEquipItem(item->GetID()))
	{
		if (in_isAgain == true)
		{
			CPC* const pc = m_owner->m_owner;
			g_specialItmMgr.SendMsg(item->GetID(), 0x13, pc->GetAccountID(), item->GetIndex());
		}
		else
		{
			CPC* const pc = m_owner->m_owner;
			g_specialItmMgr.SendMsg(item->GetID(), 2, pc->GetAccountID(), item->GetIndex());
		}
		item->SetEffectApplied(ITEMEFFECT_SPECIAL);
		CPC* const pc = m_owner->m_owner;
		CItemRandomOptMgr::GetObj()->StartEquip(pc->GetCharacterID(), item);
	}
	if (item->GetType() != INVENTORYITEMTYPE_EQUIPITEM || item->m_slotInfo.info[0] == 0xff || item->m_slotInfo.info[0] == 0xfe)
		return;
	for (size_t i = 0; i < 4; i++)
	{
		if (item->m_slotInfo.info[i] == 0)
			continue;
		CPC* const owner = m_owner->m_owner;
		if (owner->IsMapPropertyBlockEquipItem(item->m_slotInfo.info[i]))
			continue;
		if (in_isAgain == true)
		{
			CPC* const pc = m_owner->m_owner;
			g_specialItmMgr.SendMsg(item->m_slotInfo.info[i], 0x13, pc->GetAccountID(), item->GetIndex(), (int)i + 1);
		}
		else
		{
			CPC* const pc = m_owner->m_owner;
			g_specialItmMgr.SendMsg(item->m_slotInfo.info[i], 2, pc->GetAccountID(), item->GetIndex(), (int)i + 1);
		}
		item->SetEffectApplied(GetCardItemEffect((int)i));
	}
}

// OFFSET: 0x005304D1
// FUNCTION: fn_06410
void CPCEquipedItemIV::EndItemEffect(IVItItem* item, bool in_isAgain)
{
	if (item->IsEffectApplied(ITEMEFFECT_SPECIAL))
	{
		if (in_isAgain == true)
		{
			CPC* const pc = m_owner->m_owner;
			g_specialItmMgr.SendMsg(item->GetID(), 0x14, pc->GetAccountID(), item->GetIndex());
		}
		else
		{
			CPC* const pc = m_owner->m_owner;
			g_specialItmMgr.SendMsg(item->GetID(), 4, pc->GetAccountID(), item->GetIndex());
		}
		item->ResetEffectApplied(ITEMEFFECT_SPECIAL);
		if (item->HasRandomOption())
		{
			CPC* const pc = m_owner->m_owner;
			CItemRandomOptMgr::GetObj()->EndEquip(pc->GetCharacterID(), item);
		}
	}
	if (item->GetType() != INVENTORYITEMTYPE_EQUIPITEM)
		return;
	for (size_t i = 0; i < 4; i++)
	{
		if (item->IsEffectApplied(GetCardItemEffect((int)i)) != true)
			continue;
		if (in_isAgain == true)
		{
			CPC* const pc = m_owner->m_owner;
			g_specialItmMgr.SendMsg(item->m_slotInfo.info[i], 0x14, pc->GetAccountID(), item->GetIndex(), (int)i + 1);
		}
		else
		{
			CPC* const pc = m_owner->m_owner;
			g_specialItmMgr.SendMsg(item->m_slotInfo.info[i], 4, pc->GetAccountID(), item->GetIndex(), (int)i + 1);
		}
		item->ResetEffectApplied(GetCardItemEffect((int)i));
	}
}

// OFFSET: 0x005304AB
// FUNCTION: fn_06409
void CPCEquipedItemIV::StartAllItemEffects()
{
	for (std::vector<CARItemPtr>::iterator it = m_itemData.begin(); it != m_itemData.end(); ++it)
	{
		if (*it != NULL)
			StartItemEffect(*it, true);
	}
}

// OFFSET: 0x0053061F
// FUNCTION: fn_06411
void CPCEquipedItemIV::EndAllItemEffects()
{
	for (std::vector<CARItemPtr>::iterator it = m_itemData.begin(); it != m_itemData.end(); ++it)
	{
		if (*it != NULL)
			EndItemEffect(*it, true);
	}
}

// The values of an item in force: attack, matk, refining, defence and status. A map can take them off while the item
// stays on (CPC::CheckBlockEquipItem).
namespace
{
// 0x52f945: the attack power of a forged weapon's star crumbs; the name is ours
// OFFSET: 0x0052F945
// FUNCTION: fn_06400
int GetStarAttackValue(int in_star)
{
	switch (in_star)
	{
	case 5:
		return 10;
	case 10:
		return 20;
	case 15:
		return 60;
	}
	return 0;
}
}

// OFFSET: 0x00530C6D
// FUNCTION: fn_06414
void CPCEquipedItemIV::ApplyItemStatus(IVItItem* item)
{
	if (item == 0)
		return;
	CITP* itp = g_itpMgr.GetITP(item->m_ID);
	if (itp == 0)
		return;
	switch (itp->GetType())
	{
	case TYPE_WEAPON:
	case TYPE_BOTHHAND:
	{
		short attack = 0;
		itp->GetAttackValue(attack);
		unsigned long pos = item->GetWearState();
		if (pos == 0x20)
			m_plusPowerOfItem.leftAttackPower += attack;
		else
			m_plusPowerOfItem.rightAttackPower += attack;
		m_plusPowerOfItem.matkPower += GetRefiningAttackValue(item, itp) + itp->GetMATK();
		PlusStatus(itp);
		if (pos == 0x20)
			m_plusPowerOfItem.leftrefiningAttPower += GetRefiningAttackValue(item, itp);
		else
			m_plusPowerOfItem.rightrefiningAttPower += GetRefiningAttackValue(item, itp);
		if (item->m_slotInfo.info[0] == 0xff)  // 0x530d2d
		{
			const int star = (int)item->m_slotInfo.info[1] >> 8;
			if (star != 0)
				m_owner->m_owner->UpdateParameterValue(VAR_ATTPOWER, GetStarAttackValue(star));
		}
		return;
	}
	case TYPE_BOW:
	case TYPE_GUN:
		itp->GetAttackValue(m_plusPowerOfItem.rightAttackPower);
		PlusStatus(itp);
		m_plusPowerOfItem.rightrefiningAttPower += GetRefiningAttackValue(item, itp);
		return;
	case TYPE_ARROW:
	case TYPE_AMMO:
	case TYPE_THROWWEAPON:
	case TYPE_CANNONBALL:
		itp->GetAttackValue(m_plusPowerOfItem.equipedArrowAttPow);
		return;
	case TYPE_ARMOR:
	case TYPE_ARMORTM:
	case TYPE_ARMORTB:
	case TYPE_ARMORMB:
	case TYPE_ARMORTMB:
	{
		short defence;
		short magicDefence;
		itp->GetDefence(defence);
		itp->GetMagicDefence(magicDefence);
		m_plusPowerOfItem.defencePower += defence;
		m_plusPowerOfItem.magicDefPower += magicDefence;
		PlusStatus(itp);
		if (!g_itpMgr.IsShadowLocation(item->GetWearState()))
			m_plusPowerOfItem.refiningDefPower += GetRefiningDefPowerValue(((IVItEquipItem*)item)->GetRefiningLevel());
		return;
	}
	}
}

// OFFSET: 0x00530645
// FUNCTION: fn_06412
void CPCEquipedItemIV::RemoveItemStatus(IVItItem* item)
{
	if (item == 0)
		return;
	CITP* itp = g_itpMgr.GetITP(item->m_ID);
	if (itp == 0)
		return;
	switch (itp->GetType())
	{
	case TYPE_WEAPON:
	case TYPE_BOTHHAND:
	{
		unsigned long pos = item->GetWearState();
		if (pos == 0x20)
			m_plusPowerOfItem.leftAttackPower = 0;
		else
			m_plusPowerOfItem.rightAttackPower = 0;
		m_plusPowerOfItem.matkPower = m_plusPowerOfItem.matkPower - itp->GetMATK() - GetRefiningAttackValue(item, itp);
		MinusStatus(itp);
		if (pos == 0x20)
			m_plusPowerOfItem.leftrefiningAttPower = 0;
		else
			m_plusPowerOfItem.rightrefiningAttPower = 0;
		if (item->m_slotInfo.info[0] == 0xff)  // 0x5306f2
		{
			const int star = (int)item->m_slotInfo.info[1] >> 8;
			if (star != 0)
				m_owner->m_owner->UpdateParameterValue(VAR_ATTPOWER, -GetStarAttackValue(star));
		}
		return;
	}
	case TYPE_BOW:
	case TYPE_GUN:
		m_plusPowerOfItem.rightAttackPower = 0;
		MinusStatus(itp);
		m_plusPowerOfItem.rightrefiningAttPower -= GetRefiningAttackValue(item, itp);
		return;
	case TYPE_ARROW:
	case TYPE_AMMO:
	case TYPE_THROWWEAPON:
	case TYPE_CANNONBALL:
		m_plusPowerOfItem.equipedArrowAttPow = 0;
		return;
	case TYPE_ARMOR:
	case TYPE_ARMORTM:
	case TYPE_ARMORTB:
	case TYPE_ARMORMB:
	case TYPE_ARMORTMB:
	{
		short defence;
		short magicDefence;
		itp->GetDefence(defence);
		itp->GetMagicDefence(magicDefence);
		m_plusPowerOfItem.defencePower -= defence;
		m_plusPowerOfItem.magicDefPower -= magicDefence;
		MinusStatus(itp);
		if (!g_itpMgr.IsShadowLocation(item->GetWearState()))
			m_plusPowerOfItem.refiningDefPower -= GetRefiningDefPowerValue(((IVItEquipItem*)item)->GetRefiningLevel());
		return;
	}
	}
}

namespace
{
	// PACKET_ZC_FORMATSTRING_MSG_COLOR
	void SendFormatStringMsgColor(CPC* pc, unsigned short msg)
	{
#pragma pack(push, 1)
		struct
		{
			unsigned short PacketType;
			unsigned short msg;
			unsigned long color;
		} packet = { 0 };
#pragma pack(pop)
		packet.PacketType = 0x9cd;
		packet.msg = msg;
		packet.color = 0xff;
		pc->Send(sizeof(packet), (char*)&packet);
	}
}

// OFFSET: 0x0052FC51
// FUNCTION: fn_06405
int CPCEquipedItemIV::IsEquipable(WEARLOCATION& io_Location, IVItItem* item, unsigned long notify)
{
	if (item == 0 || !item->m_isIdentified)
		return 0;
	if (item->GetType() == INVENTORYITEMTYPE_EQUIPITEM && ((IVItEquipItem*)item)->m_isDamaged)
		return 0;
	ITEMID id = item->m_ID;
	CITP* itp = g_itpMgr.GetITP(id);
	if (itp == 0 || io_Location == 0xff)
		return 0;
	short job = GetJob();
	switch (itp->GetType())
	{
	default:
		if (!g_jobCodeForItem.IsJobForEquip(job, itp->GetAvailableJobCode()))
			return 0;
		break;
	case TYPE_ARROW:
		if (!g_jobCodeForItem.IsJobForArrow(job))
			return 0;
		switch (itp->m_ammoGroup)
		{
		case 1:
		{
			CITP* weapon = GetITPEquipedWeapon();
			if (weapon == 0 || itp->m_ammoGroup != weapon->m_ammoGroup)
			{
#pragma pack(push, 1)
				struct { unsigned short PacketType; unsigned short msg; unsigned long color; } packet = { 0x9cd, MSI_FAIL_NEED_EQUIPPED_BOW, 0xff };
#pragma pack(pop)
				m_owner->m_owner->Send(sizeof(packet), (char*)&packet);
				return 0;
			}
			break;
		}
		case 4:
			if (0 >= m_owner->m_owner->m_pcSkill.GetSkillLevel(SKID_AS_VENOMKNIFE, 0))
				return 0;
			break;
		default:
			return 0;
		}
		break;
	case TYPE_CANNONBALL:
		if (!(notify & 1))
		{
			CPC* pc = m_owner->m_owner;
			if (JT_MECHANIC == GetThirdJobGroup((unsigned short)pc->m_characterInfo.job))
			{
				if (!(pc->GetEffectState() & EFFECTSTATE_MADOGEAR))
				{
					pc->SendZCMsg(MSI_USESKILL_FAIL_MADOGEAR);
					return 0;
				}
			}
			else if (JT_GENETIC == GetThirdJobGroup(job))
			{
				int v = 0;
				pc->GetParameterValue(VAR_ISCARTON, v);
				if (v == 0)
				{
					pc->SendZCMsg(MSI_USESKILL_FAIL_CART);
					return 0;
				}
			}
		}
		break;
	case TYPE_AMMO:
	{
		// the ammunition 0x3393..0x3397 only with a weapon of class 0x15, and only it
		CITP* weapon = GetITPEquipedWeapon();
		if (weapon == 0 || !g_jobCodeForItem.IsJobForEquip(job, itp->GetAvailableJobCode())
			|| weapon->m_ammoGroup != itp->m_ammoGroup)
		{
#pragma pack(push, 1)
			struct { unsigned short PacketType; unsigned short msg; unsigned long color; } packet = { 0x9cd, MSI_WRONG_BULLET, 0xff };
#pragma pack(pop)
			m_owner->m_owner->Send(sizeof(packet), (char*)&packet);
			return 0;
		}
		break;
	}
	case TYPE_GUN:
	{
		if (!g_jobCodeForItem.IsJobForEquip(job, itp->GetAvailableJobCode()))
			return 0;
		if (m_owner->m_owner->m_pcSkill.m_spellCastingSKID != 0)
			return 0;
		break;
	}
	}
	WEARLOCATION loc = itp->GetLocation(job);
	if (loc == 0)
		return 0;
	// the cut narrows the caller's location in place, also when it then refuses
	io_Location &= loc;
	if (io_Location == 0)
		return 0;
	if (!itp->IsUsableLevel(GetLevel()))
	{
		m_owner->m_owner->SendZCMsg(MSI_CANNOT_EQUIP_ITEM_LEVEL);
		return 0;
	}
	unsigned short type = itp->GetType();
	CPC* pc = m_owner->m_owner;
	if (pc != 0)
	{
		switch (type)
		{
		case 4:
			if (loc == LOCATION_LARM)
			{
				if (pc->GetEffective(EFST_NOEQUIPSHIELD, 0))
					return 0;
			}
			else if (loc == LOCATION_BODY)
			{
				if (pc->GetEffective(EFST_NOEQUIPARMOR, 0))
					return 0;
			}
			else if (loc == LOCATION_HEAD2)
			{
				if (pc->GetEffective(EFST_NOEQUIPHELM, 0))
					return 0;
			}
			else if ((loc & (LOCATION_ACCESSORY1 | LOCATION_ACCESSORY2)) && pc->GetEffective(EFST_NOEQUIPACCESSARY, 0))
				return 0;
			break;
		case 5:
		case 8:
		case 9:
		case 0xf:
			if (pc->GetEffective(EFST_NOEQUIPWEAPON, 0) || pc->GetEffective(EFST_PYROCLASTIC, 0))
				return 0;
			break;
		case 0xb:
		case 0xc:
		case 0xd:
		case 0xe:
			if (pc->GetEffective(EFST_NOEQUIPHELM, 0) && !g_itpMgr.IsCostumeItem(loc))
				return 0;
			break;
		}
	}
	if (type == TYPE_BOTHHAND || type == TYPE_BOW || type == TYPE_GUN)
	{
		WEARLOCATION left = 0x20;
		WEARLOCATION right = 2;
		SetPosAvailable(left);
		SetPosAvailable(right);
		io_Location = 0x22;
		return 1;
	}
	WEARLOCATION a = 1;
	WEARLOCATION b = 0x100;
	WEARLOCATION c = 0x200;
	WEARLOCATION costumeHead = 0x1000;
	WEARLOCATION costumeMid = 0x400;
	WEARLOCATION costumeUpper = 0x800;
	switch (type)
	{
	case 0xb:
		if (g_itpMgr.IsCostumeItem(loc)) { SetPosAvailable(costumeMid); SetPosAvailable(costumeUpper); io_Location = 0xc00; }
		else { SetPosAvailable(b); SetPosAvailable(c); io_Location = 0x300; }
		break;
	case 0xc:
		if (g_itpMgr.IsCostumeItem(loc)) { SetPosAvailable(costumeMid); SetPosAvailable(costumeHead); io_Location = 0x1400; }
		else { SetPosAvailable(b); SetPosAvailable(a); io_Location = 0x101; }
		break;
	case 0xd:
		if (g_itpMgr.IsCostumeItem(loc)) { SetPosAvailable(costumeUpper); SetPosAvailable(costumeHead); io_Location = 0x1800; }
		else { SetPosAvailable(c); SetPosAvailable(a); io_Location = 0x201; }
		break;
	case 0xe:
		if (g_itpMgr.IsCostumeItem(loc))
		{
			SetPosAvailable(costumeMid); SetPosAvailable(costumeUpper); SetPosAvailable(costumeHead); io_Location = 0x1c00;
		}
		else { SetPosAvailable(b); SetPosAvailable(c); SetPosAvailable(a); io_Location = 0x301; }
		break;
	default:
		if (!IsAvailablePos(io_Location))
			SetPosAvailable(io_Location);
		break;
	}
	return 1;
}

// OFFSET: 0x00531840
// FUNCTION: fn_06422
void CPCEquipedItemIV::SetPosAvailable(WEARLOCATION& pos)
{
	WEARLOCATION & want = pos;
	Request req;
	req.SetID(0xc);
	if ((want & 1) && m_head != 0)
	{
		req.par1 = m_head->m_index;
		m_owner->OnDispatchClientRequest(&req);
		pos = 1;
		SetItemPointerNull(m_head);
		return;
	}
	if ((want & 0x10) && m_body != 0)
	{
		req.par1 = m_body->m_index;
		m_owner->OnDispatchClientRequest(&req);
		pos = 0x10;
		SetItemPointerNull(m_body);
		return;
	}
	if ((want & 0x20) && m_larm != 0)
	{
		req.par1 = m_larm->m_index;
		m_owner->OnDispatchClientRequest(&req);
		pos = 0x20;
		SetItemPointerNull(m_larm);
		return;
	}
	if ((want & 2) && m_rarm != 0)
	{
		req.par1 = m_rarm->m_index;
		m_owner->OnDispatchClientRequest(&req);
		pos = 2;
		SetItemPointerNull(m_rarm);
		return;
	}
	if ((want & 4) && m_robe != 0)
	{
		req.par1 = m_robe->m_index;
		m_owner->OnDispatchClientRequest(&req);
		pos = 4;
		SetItemPointerNull(m_robe);
		return;
	}
	if ((want & 0x40) && m_shoes != 0)
	{
		req.par1 = m_shoes->m_index;
		m_owner->OnDispatchClientRequest(&req);
		pos = 0x40;
		SetItemPointerNull(m_shoes);
		return;
	}
	if ((want & 8) && m_accessory1 != 0)
	{
		req.par1 = m_accessory1->m_index;
		m_owner->OnDispatchClientRequest(&req);
		pos = 8;
		SetItemPointerNull(m_accessory1);
		return;
	}
	if ((want & 0x80) && m_accessory2 != 0)
	{
		req.par1 = m_accessory2->m_index;
		m_owner->OnDispatchClientRequest(&req);
		pos = 0x80;
		SetItemPointerNull(m_accessory2);
		return;
	}
	if ((want & 0x8000) && m_arrow != 0)
	{
		req.par1 = m_arrow->m_index;
		m_owner->OnDispatchClientRequest(&req);
		pos = 0x8000;
		SetItemPointerNull(m_arrow);
		return;
	}
	if ((want & 0x100) && m_head2 != 0)
	{
		req.par1 = m_head2->m_index;
		m_owner->OnDispatchClientRequest(&req);
		pos = 0x100;
		SetItemPointerNull(m_head2);
		return;
	}
	if ((want & 0x200) && m_head3 != 0)
	{
		req.par1 = m_head3->m_index;
		m_owner->OnDispatchClientRequest(&req);
		pos = 0x200;
		SetItemPointerNull(m_head3);
		return;
	}
	if ((want & 0x400) && m_costumeHead2 != 0)
	{
		req.par1 = m_costumeHead2->m_index;
		m_owner->OnDispatchClientRequest(&req);
		pos = 0x400;
		SetItemPointerNull(m_costumeHead2);
		return;
	}
	if ((want & 0x800) && m_costumeHead3 != 0)
	{
		req.par1 = m_costumeHead3->m_index;
		m_owner->OnDispatchClientRequest(&req);
		pos = 0x800;
		SetItemPointerNull(m_costumeHead3);
		return;
	}
	if ((want & 0x1000) && m_costumeHead != 0)
	{
		req.par1 = m_costumeHead->m_index;
		m_owner->OnDispatchClientRequest(&req);
		pos = 0x1000;
		SetItemPointerNull(m_costumeHead);
		return;
	}
	if ((want & 0x2000) && m_costumeRobe != 0)
	{
		req.par1 = m_costumeRobe->m_index;
		m_owner->OnDispatchClientRequest(&req);
		pos = 0x2000;
		SetItemPointerNull(m_costumeRobe);
		return;
	}
	if ((want & LOCATION_ARMOR_SHADOW) && m_armorShadow != 0)
	{
		req.par1 = m_armorShadow->m_index;
		m_owner->OnDispatchClientRequest(&req);
		pos = LOCATION_ARMOR_SHADOW;
		SetItemPointerNull(m_armorShadow);
		return;
	}
	if ((want & LOCATION_WEAPON_SHADOW) && m_weaponShadow != 0)
	{
		req.par1 = m_weaponShadow->m_index;
		m_owner->OnDispatchClientRequest(&req);
		pos = LOCATION_WEAPON_SHADOW;
		SetItemPointerNull(m_weaponShadow);
		return;
	}
	if ((want & LOCATION_SHIELD_SHADOW) && m_shieldShadow != 0)
	{
		req.par1 = m_shieldShadow->m_index;
		m_owner->OnDispatchClientRequest(&req);
		pos = LOCATION_SHIELD_SHADOW;
		SetItemPointerNull(m_shieldShadow);
		return;
	}
	if ((want & LOCATION_SHOES_SHADOW) && m_shoesShadow != 0)
	{
		req.par1 = m_shoesShadow->m_index;
		m_owner->OnDispatchClientRequest(&req);
		pos = LOCATION_SHOES_SHADOW;
		SetItemPointerNull(m_shoesShadow);
		return;
	}
	if ((want & LOCATION_R_ACCESSORY_SHADOW) && m_rightAccessoryShadow != 0)
	{
		req.par1 = m_rightAccessoryShadow->m_index;
		m_owner->OnDispatchClientRequest(&req);
		pos = LOCATION_R_ACCESSORY_SHADOW;
		SetItemPointerNull(m_rightAccessoryShadow);
		return;
	}
	if ((want & LOCATION_L_ACCESSORY_SHADOW) && m_leftAccessoryShadow != 0)
	{
		req.par1 = m_leftAccessoryShadow->m_index;
		m_owner->OnDispatchClientRequest(&req);
		pos = LOCATION_L_ACCESSORY_SHADOW;
		SetItemPointerNull(m_leftAccessoryShadow);
		return;
	}
}

// OFFSET: 0x0052F9E8
// FUNCTION: fn_06402
int CPCEquipedItemIV::IsAvailablePos(WEARLOCATION& pos)
{
	WEARLOCATION want = pos;
	if ((want & 1) && m_head == 0)
	{
		pos = 1;
		return 1;
	}
	if ((want & 0x10) && m_body == 0)
	{
		pos = 0x10;
		return 1;
	}
	if ((want & 2) && m_rarm == 0)
	{
		pos = 2;
		return 1;
	}
	if ((want & 0x20) && m_larm == 0)
	{
		pos = 0x20;
		return 1;
	}
	if ((want & 4) && m_robe == 0)
	{
		pos = 4;
		return 1;
	}
	if ((want & 0x40) && m_shoes == 0)
	{
		pos = 0x40;
		return 1;
	}
	if ((want & 8) && m_accessory1 == 0)
	{
		pos = 8;
		return 1;
	}
	if ((want & 0x80) && m_accessory2 == 0)
	{
		pos = 0x80;
		return 1;
	}
	if ((want & 0x8000) && m_arrow == 0)
	{
		pos = 0x8000;
		return 1;
	}
	if ((want & 0x100) && m_head2 == 0)
	{
		pos = 0x100;
		return 1;
	}
	if ((want & 0x200) && m_head3 == 0)
	{
		pos = 0x200;
		return 1;
	}
	if ((want & 0x400) && m_costumeHead2 == 0)
	{
		pos = 0x400;
		return 1;
	}
	if ((want & 0x800) && m_costumeHead3 == 0)
	{
		pos = 0x800;
		return 1;
	}
	if ((want & 0x1000) && m_costumeHead == 0)
	{
		pos = 0x1000;
		return 1;
	}
	if ((want & 0x2000) && m_costumeRobe == 0)
	{
		pos = 0x2000;
		return 1;
	}
	if ((want & LOCATION_ARMOR_SHADOW) && m_armorShadow == 0)
	{
		pos = LOCATION_ARMOR_SHADOW;
		return 1;
	}
	if ((want & LOCATION_WEAPON_SHADOW) && m_weaponShadow == 0)
	{
		pos = LOCATION_WEAPON_SHADOW;
		return 1;
	}
	if ((want & LOCATION_SHIELD_SHADOW) && m_shieldShadow == 0)
	{
		pos = LOCATION_SHIELD_SHADOW;
		return 1;
	}
	if ((want & LOCATION_SHOES_SHADOW) && m_shoesShadow == 0)
	{
		pos = LOCATION_SHOES_SHADOW;
		return 1;
	}
	if ((want & LOCATION_R_ACCESSORY_SHADOW) && m_rightAccessoryShadow == 0)
	{
		pos = LOCATION_R_ACCESSORY_SHADOW;
		return 1;
	}
	if ((want & LOCATION_L_ACCESSORY_SHADOW) && m_leftAccessoryShadow == 0)
	{
		pos = LOCATION_L_ACCESSORY_SHADOW;
		return 1;
	}
	return 0;
}

// OFFSET: 0x005316BF
// FUNCTION: fn_06421
void CPCEquipedItemIV::SetPos(WEARLOCATION pos, IVItItem* item)
{
	switch (pos)
	{
	case LOCATION_HEAD:
		m_head = item;
		break;
	case LOCATION_BODY:
		m_body = item;
		break;
	case LOCATION_RARM:
		m_rarm = item;
		break;
	case LOCATION_ROBE:
		m_robe = item;
		break;
	case LOCATION_ACCESSORY1:
		m_accessory1 = item;
		break;
	case LOCATION_LARM:
		m_larm = item;
		break;
	case LOCATION_SHOES:
		m_shoes = item;
		break;
	case LOCATION_ACCESSORY2:
		m_accessory2 = item;
		break;
	case LOCATION_HEAD2:
		m_head2 = item;
		break;
	case LOCATION_HEAD3:
		m_head3 = item;
		break;
	case LOCATION_COSTUME_HEAD2:
		m_costumeHead2 = item;
		break;
	case LOCATION_COSTUME_HEAD3:
		m_costumeHead3 = item;
		break;
	case LOCATION_COSTUME_HEAD:
		m_costumeHead = item;
		break;
	case LOCATION_COSTUME_ROBE:
		m_costumeRobe = item;
		break;
	case LOCATION_ARROW:
		m_arrow = item;
		break;
	case LOCATION_ARMOR_SHADOW:
		m_armorShadow = item;
		break;
	case LOCATION_WEAPON_SHADOW:
		m_weaponShadow = item;
		break;
	case LOCATION_SHIELD_SHADOW:
		m_shieldShadow = item;
		break;
	case LOCATION_SHOES_SHADOW:
		m_shoesShadow = item;
		break;
	case LOCATION_R_ACCESSORY_SHADOW:
		m_rightAccessoryShadow = item;
		break;
	case LOCATION_L_ACCESSORY_SHADOW:
		m_leftAccessoryShadow = item;
		break;
	}
}

// OFFSET: 0x0052F751
// FUNCTION: fn_06395
short CPCEquipedItemIV::GetPlusPowerOfItem(unsigned long var)
{
	switch (var)
	{
	case 0x95:
		return m_plusPowerOfItem.rightAttackPower;
	case 0x96:
		return m_plusPowerOfItem.leftAttackPower;
	case 0x7e:
		return 0;
	case 0x7f:
		return m_plusPowerOfItem.defencePower;
	case 0x80:
		return m_plusPowerOfItem.magicDefPower;
	case 0x81:
		return m_plusPowerOfItem.equipedArrowAttPow;
	case 0x97:
		return m_plusPowerOfItem.rightrefiningAttPower;
	case 0x98:
		return m_plusPowerOfItem.leftrefiningAttPower;
	case 0x82:
	default:
		return 0;
	case 0x83:
		return m_plusPowerOfItem.refiningDefPower;
	case 0xc4:
		return m_plusPowerOfItem.matkPower;
	}
}

// OFFSET: 0x0052F572
// FUNCTION: fn_06391
CITP* CPCEquipedItemIV::GetITPEquipedWeapon()
{
	if (m_rarm != 0)
		return g_itpMgr.GetITP(m_rarm->m_ID);
	return 0;
}

// OFFSET: 0x0052F542
// FUNCTION: fn_06389
CITP* CPCEquipedItemIV::GetITPEquipedArmor()
{
	if (m_body != 0)
		return g_itpMgr.GetITP(m_body->m_ID);
	return 0;
}

// OFFSET: 0x0052F55A
// FUNCTION: fn_06390
CITP* CPCEquipedItemIV::GetITPEquipedArrow()
{
	if (m_arrow != 0)
		return g_itpMgr.GetITP(m_arrow->m_ID);
	return 0;
}

// OFFSET: 0x0052F404
// FUNCTION: fn_06387
IVItItem* CPCEquipedItemIV::GetEquipedArrow()
{
	return m_arrow;
}

// OFFSET: 0x00531C2E
// FUNCTION: fn_06423
void CPCEquipedItemIV::TakeOffAllEquip()
{
	unsigned long pos;
	pos = 1;
	SetPosAvailable((WEARLOCATION&)pos);
	pos = 0x100;
	SetPosAvailable((WEARLOCATION&)pos);
	pos = 0x200;
	SetPosAvailable((WEARLOCATION&)pos);
	pos = 0x10;
	SetPosAvailable((WEARLOCATION&)pos);
	pos = 0x20;
	SetPosAvailable((WEARLOCATION&)pos);
	pos = 2;
	SetPosAvailable((WEARLOCATION&)pos);
	pos = 4;
	SetPosAvailable((WEARLOCATION&)pos);
	pos = 0x40;
	SetPosAvailable((WEARLOCATION&)pos);
	pos = 8;
	SetPosAvailable((WEARLOCATION&)pos);
	pos = 0x80;
	SetPosAvailable((WEARLOCATION&)pos);
	pos = 0x8000;
	SetPosAvailable((WEARLOCATION&)pos);
	pos = 0x1000;
	SetPosAvailable((WEARLOCATION&)pos);
	pos = 0x400;
	SetPosAvailable((WEARLOCATION&)pos);
	pos = 0x800;
	SetPosAvailable((WEARLOCATION&)pos);
	pos = 0x2000;
	SetPosAvailable((WEARLOCATION&)pos);
	pos = LOCATION_ARMOR_SHADOW;
	SetPosAvailable(pos);
	pos = LOCATION_WEAPON_SHADOW;
	SetPosAvailable(pos);
	pos = LOCATION_SHIELD_SHADOW;
	SetPosAvailable(pos);
	pos = LOCATION_SHOES_SHADOW;
	SetPosAvailable(pos);
	pos = LOCATION_R_ACCESSORY_SHADOW;
	SetPosAvailable(pos);
	pos = LOCATION_L_ACCESSORY_SHADOW;
	SetPosAvailable(pos);
}

// OFFSET: 0x0052F408
// FUNCTION: fn_06388
IVItEquipItem* CPCEquipedItemIV::GetEquipedItem(unsigned long pos)
{
	switch (pos)
	{
	case LOCATION_HEAD:
		return (IVItEquipItem*)m_head;
	case LOCATION_BODY:
		return (IVItEquipItem*)m_body;
	case LOCATION_RARM:
		return (IVItEquipItem*)m_rarm;
	case LOCATION_ROBE:
		return (IVItEquipItem*)m_robe;
	case LOCATION_ACCESSORY1:
		return (IVItEquipItem*)m_accessory1;
	case LOCATION_LARM:
		return (IVItEquipItem*)m_larm;
	case LOCATION_SHOES:
		return (IVItEquipItem*)m_shoes;
	case LOCATION_ACCESSORY2:
		return (IVItEquipItem*)m_accessory2;
	case LOCATION_HEAD2:
		return (IVItEquipItem*)m_head2;
	case LOCATION_HEAD3:
		return (IVItEquipItem*)m_head3;
	case LOCATION_COSTUME_HEAD2:
		return (IVItEquipItem*)m_costumeHead2;
	case LOCATION_COSTUME_HEAD3:
		return (IVItEquipItem*)m_costumeHead3;
	case LOCATION_COSTUME_HEAD:
		return (IVItEquipItem*)m_costumeHead;
	case LOCATION_COSTUME_ROBE:
		return (IVItEquipItem*)m_costumeRobe;
	case LOCATION_ARMOR_SHADOW:
		return (IVItEquipItem*)m_armorShadow;
	case LOCATION_WEAPON_SHADOW:
		return (IVItEquipItem*)m_weaponShadow;
	case LOCATION_SHIELD_SHADOW:
		return (IVItEquipItem*)m_shieldShadow;
	case LOCATION_SHOES_SHADOW:
		return (IVItEquipItem*)m_shoesShadow;
	case LOCATION_R_ACCESSORY_SHADOW:
		return (IVItEquipItem*)m_rightAccessoryShadow;
	case LOCATION_L_ACCESSORY_SHADOW:
		return (IVItEquipItem*)m_leftAccessoryShadow;
	}
	return 0;
}

// OFFSET: 0x00531DB0
// FUNCTION: fn_06424
void CPCEquipedItemIV::TakeOffEquipItem(unsigned long pos)
{
	WEARLOCATION want = (WEARLOCATION)pos;
	SetPosAvailable(want);
}

// OFFSET: 0x0052F0CD
// FUNCTION: fn_06381
void CPCEquipedItemIV::DeadPenalty(int rate)
{
	if (GetServerRandom(1, 1000) <= rate)
	{
		int i = GetServerRandom(0, 9);
		for (int n = 0; n < 10; n++)
		{
			if (i == 10)
				i = 0;
			if (GetEquipedItem(location[i]) != 0)
			{
				DropItem(location[i]);
				break;
			}
			i++;
		}
	}
}

struct AegisSvc48Glue
{
	static void SetPickupTime(CItem* item, unsigned long t) { item->m_pickupTime = t; }
	static void SetPickupParty(CItem* item, int party)
	{
		item->m_pickableType = 1;
		item->m_pickablePARTYID = party;
	}
};

// OFFSET: 0x0052F185
// FUNCTION: fn_06383
void CPCEquipedItemIV::DropItem(unsigned long pos)
{
	IVItItem* item = GetEquipedItem(pos);
	if (item == 0)
		return;
	short index = item->m_index;
	TakeOffEquipItem(pos);
	CItem* thrown = m_owner->OnThrowItem(index, 1, 1);
	if (thrown != 0)
	{
		AegisSvc48Glue::SetPickupTime(thrown, 0xbb8);
		CPC* pc = m_owner->m_owner;
		if (pc != 0)
		{
			int party;
			pc->GetParameterValue(VAR_GROUPID, party);
			if (party != 0)
			{
				AegisSvc48Glue::SetPickupParty(thrown, party);
			}
			else
			{
				pc->OnMsg(thrown, pc, CM_AUTHORIZE_ITEM, (int)thrown, 0, 0, MSGpar::CVar());
			}
		}
	}
}

// OFFSET: 0x005302CD
// FUNCTION: fn_06407
void CPCEquipedItemIV::MoveBack_NORMALARROWITEM()
{
	for (std::vector<CARItemPtr>::iterator it = m_itemData.begin(); it != m_itemData.end(); ++it)
	{
		CARItemPtr tmp = *it;
		if (tmp->GetType() == 2)
		{
			m_itemData.erase(it);
			m_itemData.push_back(tmp);
			break;
		}
	}
}

// OFFSET: 0x0052F5D5
// FUNCTION: fn_06394
unsigned long CPCEquipedItemIV::GetLocation(const IVItItem* item)
{
	unsigned long location = 0;
	if (m_head && item == m_head) location = LOCATION_HEAD;
	else if (m_body && item == m_body) location = LOCATION_BODY;
	else if (m_larm && item == m_larm) location = LOCATION_LARM;
	else if (m_rarm && item == m_rarm) location = LOCATION_RARM;
	else if (m_robe && item == m_robe) location = LOCATION_ROBE;
	else if (m_shoes && item == m_shoes) location = LOCATION_SHOES;
	else if (m_accessory1 && item == m_accessory1) location = LOCATION_ACCESSORY1;
	else if (m_accessory2 && item == m_accessory2) location = LOCATION_ACCESSORY2;
	else if (m_head2 && item == m_head2) location = LOCATION_HEAD2;
	else if (m_head3 && item == m_head3) location = LOCATION_HEAD3;
	else if (m_costumeHead && item == m_costumeHead) location = LOCATION_COSTUME_HEAD;
	else if (m_costumeHead2 && item == m_costumeHead2) location = LOCATION_COSTUME_HEAD2;
	else if (m_costumeHead3 && item == m_costumeHead3) location = LOCATION_COSTUME_HEAD3;
	else if (m_costumeRobe && item == m_costumeRobe) location = LOCATION_COSTUME_ROBE;
	else if (m_armorShadow && item == m_armorShadow) location = LOCATION_ARMOR_SHADOW;
	else if (m_weaponShadow && item == m_weaponShadow) location = LOCATION_WEAPON_SHADOW;
	else if (m_shieldShadow && item == m_shieldShadow) location = LOCATION_SHIELD_SHADOW;
	else if (m_shoesShadow && item == m_shoesShadow) location = LOCATION_SHOES_SHADOW;
	else if (m_rightAccessoryShadow && item == m_rightAccessoryShadow) location = LOCATION_R_ACCESSORY_SHADOW;
	else if (m_leftAccessoryShadow && item == m_leftAccessoryShadow) location = LOCATION_L_ACCESSORY_SHADOW;
	return location;
}

// OFFSET: 0x0052FBFC
// FUNCTION: fn_06404
const bool CPCEquipedItemIV::IsChangeSprite(unsigned long loc) const
{
	for (int i = 0; i < 3; i++)
	{
		if (loc & HEAD_INFO[i])
		{
			if (HEAD_INFO[i] == 1)
			{
				if (m_costumeHead)
					return false;
			}
			else if (HEAD_INFO[i] == 0x100)
			{
				if (m_costumeHead2)
					return false;
			}
			else if (HEAD_INFO[i] == 0x200)
			{
				if (m_costumeHead3)
					return false;
			}
		}
	}
	if (loc == LOCATION_ROBE && m_costumeRobe)
		return false;
	return true;
}

// OFFSET: 0x0052FB71
// FUNCTION: fn_06403
const bool CPCEquipedItemIV::IsChangeSprite2(unsigned long loc) const
{
	bool result = false;
	switch (loc)
	{
	case LOCATION_HEAD3:
		if (m_costumeHead3 == NULL)
			result = true;
		break;
	case LOCATION_HEAD2:
		if (m_costumeHead2 == NULL)
			result = true;
		break;
	case LOCATION_HEAD:
		if (m_costumeHead == NULL)
			result = true;
		break;
	case LOCATION_HEAD_TM:
		if (m_costumeHead2 == NULL && m_costumeHead3 == NULL)
			result = true;
		break;
	case LOCATION_HEAD_TB:
		if (m_costumeHead2 == NULL && m_costumeHead == NULL)
			result = true;
		break;
	case LOCATION_HEAD_MB:
		if (m_costumeHead3 == NULL && m_costumeHead == NULL)
			result = true;
		break;
	case LOCATION_HEAD_TMB:
		if (m_costumeHead3 == NULL && m_costumeHead2 == NULL && m_costumeHead == NULL)
			result = true;
		break;
	case LOCATION_ROBE:
		if (m_costumeRobe == NULL)
			result = true;
		break;
	}
	return result;
}

// OFFSET: 0x0052F3C8
// FUNCTION: fn_06386
const IVItItem* CPCEquipedItemIV::GetEquipNonCostumeItem(unsigned long loc) const
{
	switch (loc)
	{
	case LOCATION_COSTUME_HEAD2: return m_head2;
	case LOCATION_COSTUME_HEAD3: return m_head3;
	case LOCATION_COSTUME_HEAD: return m_head;
	case LOCATION_COSTUME_ROBE: return m_robe;
	}
	return 0;
}

// OFFSET: 0x0052F212
// FUNCTION: fn_06384
void CPCEquipedItemIV::ForceChangeSpriteCostume()
{
	Request req;
	req.par2 = 0;
	req.SetID(0xa);
	short job = GetJob();
	bool b[3] = { false, false, false };
	for (std::vector<CARItemPtr>::iterator it = m_itemData.begin(); it != m_itemData.end(); ++it)
	{
		IVItItem* item = *it;
		if (item == 0)
			continue;
		CITP* itp = g_itpMgr.GetITP(item->m_ID);
		if (itp == 0)
			continue;
		unsigned long loc = itp->GetLocation(job);
		if (!g_itpMgr.IsCostumeItem(loc))
			continue;
		ResetSprite2(loc, job, b);
		req.par1 = GetVARInLocation(loc, 0);
		req.par2 = (short)itp->GetClass();
		m_owner->OnMediatorRequest(&req);
	}
}

// OFFSET: 0x0052F2BA
// FUNCTION: fn_06385
void CPCEquipedItemIV::ForceChangeSpriteNonCostume()
{
	Request req;
	req.SetID(0xa);
	req.par1 = 0xcd;
	req.par2 = 0;
	m_owner->OnMediatorRequest(&req);
	short job = GetJob();
	IVItItem* arr[3] = { m_head, m_head2, m_head3 };
	for (unsigned int i = 0; i < 3; i++)
	{
		if (arr[i] == 0)
			continue;
		CITP* itp = g_itpMgr.GetITP(arr[i]->m_ID);
		if (itp == 0 || 0 == itp->GetClass())
			continue;
		req.par1 = GetVARInLocation(itp->GetLocation(job), itp->GetType());
		req.par2 = (short)itp->GetClass();
		m_owner->OnMediatorRequest(&req);
	}
	if (m_robe != 0)
	{
		CITP* itp = g_itpMgr.GetITP(m_robe->m_ID);
		if (itp != 0 && 0 != itp->GetClass())
		{
			req.par1 = 0xce;
			req.par2 = (short)itp->GetClass();
			m_owner->OnMediatorRequest(&req);
		}
	}
}

// OFFSET: 0x0052EFA3
// FUNCTION: fn_06380
void CPCEquipedItemIV::ChangeSpriteNonCostume(unsigned long loc, short job)
{
	IVItItem* it = 0;  // kept from one place to the next: the base sends the same item again
	for (int i = 0; i < 3; i++)
	{
		if (loc & HEAD_COSTUME_INFO[i])
		{
			switch (HEAD_COSTUME_INFO[i])
			{
			case 0x1000: it = m_head; break;
			case 0x800: it = m_head3; break;
			case 0x400: it = m_head2; break;
			}
		}
		if (it == 0)
			continue;
		CITP* itp = g_itpMgr.GetITP(it->m_ID);
		if (itp != 0 && IsChangeSprite2(itp->GetLocation(job)))
		{
			Request req;
			req.SetID(0xa);
			req.par1 = GetVARInLocation(itp->GetLocation(job), itp->GetType());
			req.par2 = (short)itp->GetClass();
			m_owner->OnMediatorRequest(&req);
		}
	}
	if (loc == LOCATION_COSTUME_ROBE && IsChangeSprite2(4) && m_robe != 0)
	{
		CITP* itp = g_itpMgr.GetITP(m_robe->m_ID);
		if (itp != 0 && itp->GetClass() != WEAPONTYPE_NONE)
		{
			Request req;
			req.SetID(0xa);
			req.par1 = 0xce;
			req.par2 = (short)itp->GetClass();
			m_owner->OnMediatorRequest(&req);
		}
	}
}

// OFFSET: 0x00531572
// FUNCTION: fn_06419
void CPCEquipedItemIV::ResetSprite(unsigned long loc, short job)
{
	Request req;
	req.SetID(0xa);
	for (int i = 0; i < 3; i++)
	{
		if (loc & HEAD_COSTUME_INFO[i])
		{
			const IVItItem* item = GetEquipNonCostumeItem(HEAD_COSTUME_INFO[i]);
			if (item == 0)
				continue;
			CITP* itp = g_itpMgr.GetITP(item->m_ID);
			if (itp == 0)
				continue;
			short l = (short)(unsigned short)itp->GetLocation(job);
			if (!IsChangeSprite(l))
				continue;
			const int var = GetVARInLocation(l, (unsigned short)itp->GetType());
			req.par2 = 0;
			req.par1 = var;
			m_owner->OnMediatorRequest(&req);
		}
	}
	if (loc == LOCATION_COSTUME_ROBE && IsChangeSprite(0x2000) && GetEquipNonCostumeItem(0x2000) == 0)
	{
		req.par2 = 0;
		req.par1 = 0xce;
		m_owner->OnMediatorRequest(&req);
	}
}

// OFFSET: 0x0053146B
// FUNCTION: fn_06418
void CPCEquipedItemIV::ResetSprite2(unsigned long loc, short job, bool* b)
{
	Request req;
	req.SetID(0xa);
	if (loc & LOCATION_COSTUME_ROBE)
	{
		req.par1 = 0xce;
		req.par2 = 0;
		m_owner->OnMediatorRequest(&req);
		return;
	}
	for (int i = 0; i < 3; i++)
	{
		if (loc & HEAD_COSTUME_INFO[i])
		{
			const IVItItem* item = GetEquipNonCostumeItem(HEAD_COSTUME_INFO[i]);
			if (item == 0)
				continue;
			CITP* itp = g_itpMgr.GetITP(item->m_ID);
			if (itp == 0)
				continue;
			short l = (short)itp->GetLocation(job);
			int v = GetVARInLocation(l, itp->GetType());
			switch (v)
			{
			case 0x38: if (b[1]) return; b[1] = true; req.par1 = 0x38; break;
			case 0x39: if (b[2]) return; b[2] = true; req.par1 = 0x39; break;
			case 0x4e: if (b[0]) return; b[0] = true; req.par1 = 0x4e; break;
			default: return;
			}
			req.par2 = 0;
			m_owner->OnMediatorRequest(&req);
		}
	}
}

