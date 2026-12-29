// ITP.cpp: the item types' virtual functions (the base build's ITP.obj); the rest are inline in ITP.h.
#include "AegisChanges.h"
#include "ITP.h"
#include <stddef.h>
#include "../../common/packet.h"
#include "Actor.h"
#include "NPC.h"
#include "MapRes.h"
#include "MSGpar.h"
#include "Skills/SK_GN_HELLS_PLANT_ATK.h"
#include "Skills/SK_KO_ZENKAI.h"

short GetThirdJobGroup(short job);


// OFFSET: 0x006F656B
// FUNCTION: fn_19037
void CITP::Init()
{
	m_weight = 0;
	m_price = 0;
	m_isRefinable = 0;
	m_isDamagable = 0;
	m_isMovable = 0;
	m_availableJob = 0;
	m_isBindOnEquip = false;
	m_minLevel = 1;
	m_maxLevel = GetMaxCharacterLevel();
	m_ammoGroup = 0;
}

unsigned short CITP::GetType()
{
	return TYPE_HEAL;
}

// FOLDED: fn_19021
void CITP::GetAttackValue(short& value)
{
	value = 0;
}

// OFFSET: 0x006F6463
// FUNCTION: fn_19021
void CITP::GetDefence(short& value)
{
	value = 0;
}

// FOLDED: fn_00180
WEARLOCATION CITP::GetLocation(short job)
{
	return 0;
}

int CITP::IsApparel()
{
	return 0;
}

// FOLDED: fn_01346
short CITP::PlusDexValue()
{
	return 0;
}

// FOLDED: fn_01346
short CITP::PlusStrValue()
{
	return 0;
}

// FOLDED: fn_01346
short CITP::PlusIntValue()
{
	return 0;
}

// FOLDED: fn_01346
short CITP::PlusLukValue()
{
	return 0;
}

// FOLDED: fn_01346
short CITP::PlusAgiValue()
{
	return 0;
}

// FOLDED: fn_01346
short CITP::PlusVitValue()
{
	return 0;
}

// FOLDED: fn_19021
void CITP::GetMagicDefence(short& value)
{
	value = 0;
}

// FOLDED: fn_01346
int CITP::GetStatus()
{
	return 0;
}

// FOLDED: fn_07692
int CITP::GetAttRange()
{
	return 1;
}

// FOLDED: fn_01346
short CITP::GetClass()
{
	return 0;
}

// FOLDED: fn_00591
void CITPHeal::Init()
{
}

// FOLDED: fn_01346
unsigned short CITPHeal::GetType()
{
	return TYPE_HEAL;
}

// FOLDED: fn_01346
int CITPHeal::IsApparel()
{
	return 0;
}

// OFFSET: 0x006F6553
// FUNCTION: fn_19031
int CITPHeal::GetStatus()
{
	return m_states;
}

// FOLDED: fn_00591
void CITPSpecial::Init()
{
}

// FOLDED: fn_13888
unsigned short CITPSpecial::GetType()
{
	return TYPE_SPECIAL;
}

// FOLDED: fn_01346
int CITPSpecial::IsApparel()
{
	return 0;
}

// FOLDED: fn_00591
void CITPEvent::Init()
{
}

// FOLDED: fn_02598
unsigned short CITPEvent::GetType()
{
	return TYPE_EVENT;
}

// FOLDED: fn_01346
int CITPEvent::IsApparel()
{
	return 0;
}

// FOLDED: fn_00591
void CITPArmor::Init()
{
}

// FOLDED: fn_13889
unsigned short CITPArmor::GetType()
{
	return TYPE_ARMOR;
}

// OFFSET: 0x006F6472
// FUNCTION: fn_19022
void CITPArmor::GetDefence(short& value)
{
	value = m_defencePower;
}

// FOLDED: fn_07692
int CITPArmor::IsApparel()
{
	return 1;
}

// OFFSET: 0x006F6487
// FUNCTION: fn_19024
short CITPArmor::GetClass()
{
	return m_class;
}

// OFFSET: 0x006F6499
// FUNCTION: fn_19027
WEARLOCATION CITPArmor::GetLocation(short job)
{
	return m_location;
}

// OFFSET: 0x006F666F
// FUNCTION: fn_19045
short CITPArmor::PlusDexValue()
{
	return m_dex;
}

// OFFSET: 0x006F6683
// FUNCTION: fn_19049
short CITPArmor::PlusStrValue()
{
	return m_str;
}

// OFFSET: 0x006F6674
// FUNCTION: fn_19046
short CITPArmor::PlusIntValue()
{
	return m_int;
}

// OFFSET: 0x006F666A
// FUNCTION: fn_19044
short CITPArmor::PlusLukValue()
{
	return m_luk;
}

// OFFSET: 0x006F6660
// FUNCTION: fn_19042
short CITPArmor::PlusAgiValue()
{
	return m_agi;
}

// OFFSET: 0x006F6679
// FUNCTION: fn_19047
short CITPArmor::PlusVitValue()
{
	return m_vit;
}

// OFFSET: 0x006F6542
// FUNCTION: fn_19030
void CITPArmor::GetMagicDefence(short& value)
{
	value = m_mdef;
}

// OFFSET: 0x005FCFA4
// FUNCTION: fn_12173
unsigned short CITPArmorTM::GetType()
{
	return TYPE_ARMORTM;
}

// FOLDED: fn_19027
WEARLOCATION CITPArmorTM::GetLocation(short job)
{
	return m_location;
}

// OFFSET: 0x005FCFA0
// FUNCTION: fn_12172
unsigned short CITPArmorTB::GetType()
{
	return TYPE_ARMORTB;
}

// FOLDED: fn_19027
WEARLOCATION CITPArmorTB::GetLocation(short job)
{
	return m_location;
}

// OFFSET: 0x006F6557
// FUNCTION: fn_19032
unsigned short CITPArmorMB::GetType()
{
	return TYPE_ARMORMB;
}

// FOLDED: fn_19027
WEARLOCATION CITPArmorMB::GetLocation(short job)
{
	return m_location;
}

// OFFSET: 0x006F655B
// FUNCTION: fn_19033
unsigned short CITPArmorTMB::GetType()
{
	return TYPE_ARMORTMB;
}

// FOLDED: fn_19027
WEARLOCATION CITPArmorTMB::GetLocation(short job)
{
	return m_location;
}

// FOLDED: fn_00591
void CITPWeapon::Init()
{
}

// FOLDED: fn_13887
unsigned short CITPWeapon::GetType()
{
	return TYPE_WEAPON;
}

// FOLDED: fn_19022
void CITPWeapon::GetAttackValue(short& value)
{
	value = m_ATK;
}

// FOLDED: fn_07692
int CITPWeapon::IsApparel()
{
	return 1;
}

// FOLDED: fn_19024
short CITPWeapon::GetClass()
{
	return m_class;
}

// the assassin jobs wear a weapon in both hands
// OFFSET: 0x006F64D5
// FUNCTION: fn_19029
WEARLOCATION CITPWeapon::GetLocation(short job)
{
	if (JT_ASSASSIN == job || JT_ASSASSIN_H == job || JT_ASSASSIN_B == job || JT_GUILLOTINE_CROSS == job
		|| JT_GUILLOTINE_CROSS_H == job || JT_GUILLOTINE_CROSS_B == job
		|| JT_KAGEROU == job || JT_OBORO == job
		|| JT_GUILLOTINE_CROSS_B == job || JT_KAGEROU == job || JT_OBORO == job || JT_KAGEROU_B == job || JT_OBORO_B == job
		)
		return LOCATION_RARM | LOCATION_LARM;
	return m_location;
}

// FOLDED: fn_19044
short CITPWeapon::PlusDexValue()
{
	return m_dex;
}

// FOLDED: fn_19047
short CITPWeapon::PlusStrValue()
{
	return m_str;
}

// FOLDED: fn_19045
short CITPWeapon::PlusIntValue()
{
	return m_int;
}

// FOLDED: fn_19048
short CITPWeapon::PlusLukValue()
{
	return m_luk;
}

// FOLDED: fn_19043
short CITPWeapon::PlusAgiValue()
{
	return m_agi;
}

// FOLDED: fn_19042
short CITPWeapon::PlusVitValue()
{
	return m_vit;
}

// FOLDED: fn_19019
int CITPWeapon::GetAttRange()
{
	return m_AR;
}

// FOLDED: fn_00591
void CITPBothhand::Init()
{
}

// FOLDED: fn_13892
unsigned short CITPBothhand::GetType()
{
	return TYPE_BOTHHAND;
}

// FOLDED: fn_19022
void CITPBothhand::GetAttackValue(short& value)
{
	value = m_ATK;
}

// FOLDED: fn_07692
int CITPBothhand::IsApparel()
{
	return 1;
}

// FOLDED: fn_19024
short CITPBothhand::GetClass()
{
	return m_class;
}

// FOLDED: fn_19027
WEARLOCATION CITPBothhand::GetLocation(short job)
{
	return m_location;
}

// FOLDED: fn_19044
short CITPBothhand::PlusDexValue()
{
	return m_dex;
}

// FOLDED: fn_19047
short CITPBothhand::PlusStrValue()
{
	return m_str;
}

// FOLDED: fn_19045
short CITPBothhand::PlusIntValue()
{
	return m_int;
}

// OFFSET: 0x006F667E
// FUNCTION: fn_19048
short CITPBothhand::PlusLukValue()
{
	return m_luk;
}

// OFFSET: 0x006F6665
// FUNCTION: fn_19043
short CITPBothhand::PlusAgiValue()
{
	return m_agi;
}

// FOLDED: fn_19042
short CITPBothhand::PlusVitValue()
{
	return m_vit;
}

// OFFSET: 0x006F645B
// FUNCTION: fn_19019
int CITPBothhand::GetAttRange()
{
	return m_AR;
}

// FOLDED: fn_00591
void CITPBow::Init()
{
}

// FOLDED: fn_19034
unsigned short CITPBow::GetType()
{
	return TYPE_BOW;
}

// FOLDED: fn_19022
void CITPBow::GetAttackValue(short& value)
{
	value = m_ATK;
}

// FOLDED: fn_07692
int CITPBow::IsApparel()
{
	return 1;
}

// OFFSET: 0x006F648C
// FUNCTION: fn_19025
short CITPBow::GetClass()
{
	return m_class;
}

// FOLDED: fn_19027
WEARLOCATION CITPBow::GetLocation(short job)
{
	return m_location;
}

// FOLDED: fn_19042
short CITPBow::PlusDexValue()
{
	return m_dex;
}

// FOLDED: fn_19046
short CITPBow::PlusStrValue()
{
	return m_str;
}

// FOLDED: fn_19047
short CITPBow::PlusIntValue()
{
	return m_int;
}

// FOLDED: fn_19043
short CITPBow::PlusLukValue()
{
	return m_luk;
}

// FOLDED: fn_19044
short CITPBow::PlusAgiValue()
{
	return m_agi;
}

// FOLDED: fn_19045
short CITPBow::PlusVitValue()
{
	return m_vit;
}

// FOLDED: fn_19020
int CITPBow::GetAttRange()
{
	return m_AR;
}

// FOLDED: fn_07692
int CITPGun::IsApparel()
{
	return 1;
}

// FOLDED: fn_19027
WEARLOCATION CITPGun::GetLocation(short job)
{
	return m_location;
}

// FOLDED: fn_00591
void CITPCard::Init()
{
}

// OFFSET: 0x006F6563
// FUNCTION: fn_19035
unsigned short CITPCard::GetType()
{
	return TYPE_CARD;
}

// FOLDED: fn_01346
int CITPCard::IsApparel()
{
	return 0;
}

// a weapon card (composition type 1) goes into weapons only; an armour card (2) into what has its location; any
// other into what isn't a weapon and has its location
namespace
{
	struct IsWeaponType  // 0x6f6425, name ours
	{
		bool operator()(unsigned short in_Type) const
		{
			return TYPE_WEAPON == in_Type || TYPE_BOW == in_Type || TYPE_BOTHHAND == in_Type || TYPE_GUN == in_Type;
		}
	};
}

// types 3 to 5 want the very location: 3 for what isn't a weapon (0x6f6604), 4 for weapons (0x6f65ed), 5 for both
// OFFSET: 0x006F65B6
// FUNCTION: fn_19041
int CITPCard::IsCompositionable(CITP* item)
{
	if (item == NULL)
		return 0;
	switch (m_compositionType)
	{
	case 0:
		if (IsWeaponType()(item->GetType()) != true && (m_compositionPos & item->m_location))
			return 1;
		break;
	case 1:
		if (IsWeaponType()(item->GetType()) == true)
			return 1;
		break;
	case 2:
		if ((m_compositionPos & item->m_location))
			return 1;
		break;
	case 3:
		if (IsWeaponType()(item->GetType()) != true && item->m_location == m_compositionPos)
			return 1;
		break;
	case 4:
		if (IsWeaponType()(item->GetType()) && item->m_location == m_compositionPos)
			return 1;
		break;
	case 5:
		if (item->m_location == m_compositionPos)
			return 1;
		break;
	}
	return 0;
}

// OFFSET: 0x006F65A1
// FUNCTION: fn_19039
void CITPQuest::Init()
{
	CITP::Init();
	m_isMovable = 255;
}

// FOLDED: fn_13890
unsigned short CITPQuest::GetType()
{
	return TYPE_QUEST;
}

// FOLDED: fn_01346
int CITPQuest::IsApparel()
{
	return 0;
}

// FOLDED: fn_00591
void CITPArrow::Init()
{
}

// FOLDED: fn_12171
unsigned short CITPArrow::GetType()
{
	return TYPE_ARROW;
}

// FOLDED: fn_01346
int CITPArrow::IsApparel()
{
	return 0;
}

// FOLDED: fn_19026
WEARLOCATION CITPArrow::GetLocation(short job)
{
	return LOCATION_ARROW;
}

// OFFSET: 0x006F6491
// FUNCTION: fn_19026
WEARLOCATION CITPAmmo::GetLocation(short job)
{
	return LOCATION_ARROW;
}

// the cannonballs are for the mechanic and genetic jobs
// OFFSET: 0x006F649F
// FUNCTION: fn_19028
WEARLOCATION CITPCannonball::GetLocation(short job)
{
	if (JT_MECHANIC == GetThirdJobGroup(job) || JT_GENETIC == GetThirdJobGroup(job))
		return LOCATION_ARROW;
	return 0;
}

// OFFSET: 0x006F659C
// FUNCTION: fn_19038
void CITPCashPointItem::Init()
{
	CITP::Init();
}

// OFFSET: 0x006F6567
// FUNCTION: fn_19036
unsigned short CITPCashPointItem::GetType()
{
	return TYPE_CASH_POINT_ITEM;
}

// FOLDED: fn_01346
int CITPCashPointItem::IsApparel()
{
	return 0;
}

// folded in the base build, bytes read from its twin
// FOLDED: fn_00591
__declspec(noinline) void CNPC::OnProcess()
{
}

// FOLDED: fn_00591
__declspec(noinline) void CNPC::ResetEffective_after_EFST_DEFENDER()
{
}

// folded in the base build, empty body
// FOLDED: fn_00591
void SK_GN_HELLS_PLANT_ATK::Init()
{
}

// FOLDED: fn_00591
void SK_KO_ZENKAI::Init()
{
}

// FOLDED: fn_00591
void CMapRes::OnTimer()
{
}

// the base build has it as one ret (1 byte), folded into CGuildMgr::Init's

