// CITP: an item type's properties (ITP.cpp, base build PDB), one class per item type. CITPMgr (ITPMgr.cpp, no source
// yet) makes them from the item database. Members, virtual functions in their vftable order and the header's inline
// functions (kept in ITPMgr.obj in the base build) as the base build has them.
#pragma once
#include "AegisBuilds.h"
#include "../../common/JobNames.h"
int GetMaxCharacterLevel();  // ExpParameter.h

// the item types (the PDB's anonymous enum): CITP::GetType
enum
{
	TYPE_HEAL = 0,
	TYPE_SCHANGE = 1,
	TYPE_SPECIAL = 2,
	TYPE_EVENT = 3,
	TYPE_ARMOR = 4,
	TYPE_WEAPON = 5,
	TYPE_CARD = 6,
	TYPE_QUEST = 7,
	TYPE_BOW = 8,
	TYPE_BOTHHAND = 9,
	TYPE_ARROW = 10,
	TYPE_ARMORTM = 11,
	TYPE_ARMORTB = 12,
	TYPE_ARMORMB = 13,
	TYPE_ARMORTMB = 14,
	TYPE_GUN = 15,
	TYPE_AMMO = 16,
	TYPE_THROWWEAPON = 17,
	TYPE_CASH_POINT_ITEM = 18,
	TYPE_CANNONBALL = 19,
	TYPE_LAST = 20,
};

// the equipment locations (the PDB's anonymous enum): CITP::GetLocation
enum
{
	LOCATION_NOTHING = 0x0,
	LOCATION_HEAD = 0x1,
	LOCATION_RARM = 0x2,
	LOCATION_ROBE = 0x4,
	LOCATION_ACCESSORY1 = 0x8,
	LOCATION_BODY = 0x10,
	LOCATION_LARM = 0x20,
	LOCATION_SHOES = 0x40,
	LOCATION_ACCESSORY2 = 0x80,
	LOCATION_HEAD2 = 0x100,
	LOCATION_HEAD3 = 0x200,
	LOCATION_COSTUME_HEAD2 = 0x400,
	LOCATION_COSTUME_HEAD3 = 0x800,
	LOCATION_COSTUME_HEAD = 0x1000,
	LOCATION_COSTUME_ROBE = 0x2000,
	LOCATION_COSTUME_FLOOR = 0x4000,
	LOCATION_ARROW = 0x8000,
	LOCATION_ARMOR_SHADOW = 0x10000,
	LOCATION_WEAPON_SHADOW = 0x20000,
	LOCATION_SHIELD_SHADOW = 0x40000,
	LOCATION_SHOES_SHADOW = 0x80000,
	LOCATION_R_ACCESSORY_SHADOW = 0x100000,
	LOCATION_L_ACCESSORY_SHADOW = 0x200000,
	LOCATION_HEAD_TB = 0x101,
	LOCATION_HEAD_TM = 0x300,
	LOCATION_HEAD_MB = 0x201,
	LOCATION_HEAD_TMB = 0x301,
	LOCATION_COSTUME_HEAD_TB = 0x1400,
	LOCATION_COSTUME_HEAD_TM = 0xc00,
	LOCATION_COSTUME_HEAD_MB = 0x1800,
	LOCATION_COSTUME_HEAD_TMB = 0x1c00,
	LOCATION_LAST = 0xffff,
};

class CITP
{
public:
	// OFFSET: 0x006F63E6
	// FUNCTION: fn_19016
	CITP()
	{
		m_isMovable = 0;
		m_bCashItem = false;
		m_isUseEvent = false;
		m_weight = 0;
		m_price = 0;
		m_isRefinable = 0;
		m_isDamagable = 0;
		m_availableJob = 0;
		m_isBindOnEquip = false;
		m_location = 0;
		m_name[0] = '\0';
		m_ammoGroup = 0;
		m_minLevel = 1;
		m_maxLevel = GetMaxCharacterLevel();
	}

	virtual void Init();
	virtual unsigned short GetType();
	virtual void GetAttackValue(short& value);
	virtual void GetDefence(short& value);
	virtual WEARLOCATION GetLocation(short job);
	virtual int IsApparel();
	virtual short PlusDexValue();
	virtual short PlusStrValue();
	virtual short PlusIntValue();
	virtual short PlusLukValue();
	virtual short PlusAgiValue();
	virtual short PlusVitValue();
	virtual void GetMagicDefence(short& value);
	virtual int GetStatus();
	virtual int GetAttRange();
	virtual short GetClass();
	// FOLDED: fn_01346
	virtual int GetItemLevel() { return 0; }
	// FOLDED: fn_17003
	virtual int IsRefinable() { return m_isRefinable; }
	int GetPrice() const { return m_price; }  // name ours
	// FOLDED: fn_17002
	virtual int IsDamagable() { return m_isDamagable; }
	// FOLDED: fn_01346
	virtual int GetMaxSlot() { return 0; }
	// FOLDED: fn_01346
	virtual int GetProperty() { return 0; }
	int IsMovable() { return m_isMovable; }
	// OFFSET: 0x006F6483
	// FUNCTION: fn_19023
	virtual unsigned long GetAvailableJobCode() { return m_availableJob; }
	// OFFSET: 0x006F65B2
	// FUNCTION: fn_19040
	virtual bool IsCashItem() { return m_bCashItem; }
	// FOLDED: fn_01344
	virtual bool IsWeapon() { return false; }
	// FOLDED: fn_01344
	virtual bool IsRangeWeapon() { return false; }
	// FOLDED: fn_01344
	virtual bool IsPickUpNotifyParty() { return false; }
	// FOLDED: fn_01346
	virtual short GetMATK() { return 0; }
	// FOLDED: fn_01344
	virtual bool IsBothHandWeapon() { return false; }
	// FOLDED: fn_00591
	virtual void SetAmmoGroup() {}  // ASB6 vt+0x74; name ours
	void InitAmmoGroup();  // ASB6 0x54ec3b, called by CITPMgr::AddITP; name ours

	void SetUseEvent(bool flag);
	// OFFSET: 0x0048F2A7
	// FUNCTION: fn_04065
	bool IsUsableLevel(const int level) { return level >= m_minLevel && level <= m_maxLevel; }  // 0x48f2a7
	unsigned long GetBitExpressionJob(short job);
	void SetBindOnEquip();
	bool IsBindOnEquip() { return m_isBindOnEquip; } // inlined in the base build (no public)

	ITEMID m_ITID;
	int m_weight;
	int m_price;
	int m_location;
	char m_name[24];
	int m_isRefinable;
	int m_isDamagable;
	int m_isMovable;
	unsigned long m_availableJob;
	bool m_bCashItem;
	bool m_isUseEvent;
	bool m_isBindOnEquip;
	int m_ammoGroup;  // ASB6 +0x40: arrows and ammunition fit the weapons of the same group (IsEquipable 0x4e312b); name ours
	short m_minLevel;
	short m_maxLevel;
};

class CITPHeal : public CITP
{
public:
	virtual void Init();
	virtual unsigned short GetType();
	virtual int IsApparel();
	virtual int GetStatus();

	int m_minHp;
	int m_maxHp;
	int m_minSp;
	int m_maxSp;
	int m_abuse_gause;
	int m_states;
};

class CITPSpecial : public CITP
{
public:
	virtual void Init();
	virtual unsigned short GetType();
	virtual int IsApparel();

	unsigned long m_effect;
};

class CITPEvent : public CITP
{
public:
	virtual void Init();
	virtual unsigned short GetType();
	virtual int IsApparel();
};

class CITPArmor : public CITP
{
public:
	virtual void Init();
	virtual unsigned short GetType();
	virtual void GetDefence(short& value);
	virtual int IsApparel();
	virtual short GetClass();
	virtual WEARLOCATION GetLocation(short job);
	virtual short PlusDexValue();
	virtual short PlusStrValue();
	virtual short PlusIntValue();
	virtual short PlusLukValue();
	virtual short PlusAgiValue();
	virtual short PlusVitValue();
	virtual void GetMagicDefence(short& value);
	// OFFSET: 0x006F645F
	// FUNCTION: fn_19020
	virtual int GetMaxSlot() { return m_maxSlot; }
	// FOLDED: fn_00608
	virtual bool IsPickUpNotifyParty() { return true; }

	int m_defencePower;
	int m_maxSlot;
	int m_str;
	int m_int;
	int m_vit;
	int m_dex;
	int m_agi;
	int m_luk;
	int m_mdef;
	int m_maxHp;
	int m_effect;
	int m_maxSp;
	int m_sex;
	short m_class;
};

class CITPArmorTM : public CITPArmor
{
public:
	virtual unsigned short GetType();
	virtual WEARLOCATION GetLocation(short job);
};

class CITPArmorTB : public CITPArmor
{
public:
	virtual unsigned short GetType();
	virtual WEARLOCATION GetLocation(short job);
};

class CITPArmorMB : public CITPArmor
{
public:
	virtual unsigned short GetType();
	virtual WEARLOCATION GetLocation(short job);
};

class CITPArmorTMB : public CITPArmor
{
public:
	virtual unsigned short GetType();
	virtual WEARLOCATION GetLocation(short job);
};

class CITPWeapon : public CITP
{
public:
	virtual void Init();
	virtual unsigned short GetType();
	virtual void GetAttackValue(short& value);
	virtual int IsApparel();
	virtual short GetClass();
	virtual WEARLOCATION GetLocation(short job);
	virtual short PlusDexValue();
	virtual short PlusStrValue();
	virtual short PlusIntValue();
	virtual short PlusLukValue();
	virtual short PlusAgiValue();
	virtual short PlusVitValue();
	virtual int GetAttRange();
	// FOLDED: fn_19102
	virtual int GetProperty() { return m_property; }
	// FOLDED: fn_19096
	virtual int GetItemLevel()
	{
		if (m_level < 1 || m_level > 5)
			return 0;
		return m_level;
	}
	// FOLDED: fn_19100
	virtual int GetMaxSlot() { return m_maxSlot; }
	// FOLDED: fn_00608
	virtual bool IsWeapon() { return true; }
	// FOLDED: fn_19117
	virtual bool IsRangeWeapon() { if (m_class == 13 || m_class == 14) return true; return false; }
	// FOLDED: fn_00608
	virtual bool IsPickUpNotifyParty() { return true; }
	// FOLDED: fn_19085
	virtual short GetMATK() { return m_MATK; }
	// OFFSET: 0x006F66E1
	// FUNCTION: fn_19054
	virtual void SetAmmoGroup() { if (13 == m_class || 14 == m_class) m_ammoGroup = 1; }  // ASB6 0x54ec84

	int m_ATK;
	short m_MATK;
	int m_AR;
	int m_maxSlot;
	int m_str;
	int m_int;
	int m_vit;
	int m_dex;
	int m_agi;
	int m_luk;
	int m_effect;
	int m_sex;
	int m_level;
	short m_class;
	int m_property;
};

class CITPBothhand : public CITP
{
public:
	virtual void Init();
	virtual unsigned short GetType();
	virtual void GetAttackValue(short& value);
	virtual int IsApparel();
	virtual short GetClass();
	virtual WEARLOCATION GetLocation(short job);
	virtual short PlusDexValue();
	virtual short PlusStrValue();
	virtual short PlusIntValue();
	virtual short PlusLukValue();
	virtual short PlusAgiValue();
	virtual short PlusVitValue();
	virtual int GetAttRange();
	// OFFSET: 0x006F9DC4
	// FUNCTION: fn_19102
	virtual int GetProperty() { return m_property; }
	// OFFSET: 0x006F9D52
	// FUNCTION: fn_19096
	virtual int GetItemLevel()
	{
		if (m_level < 1 || m_level > 5)
			return 0;
		return m_level;
	}
	// OFFSET: 0x006F9DA6
	// FUNCTION: fn_19100
	virtual int GetMaxSlot() { return m_maxSlot; }
	// FOLDED: fn_00608
	virtual bool IsWeapon() { return true; }
	// OFFSET: 0x006FB0AB
	// FUNCTION: fn_19117
	virtual bool IsRangeWeapon() { if (m_class == 13 || m_class == 14) return true; return false; }
	// FOLDED: fn_00608
	virtual bool IsPickUpNotifyParty() { return true; }
	// FOLDED: fn_19085
	virtual short GetMATK() { return m_MATK; }
	// FOLDED: fn_00608
	virtual bool IsBothHandWeapon() { return true; }

	int m_ATK;
	short m_MATK;
	int m_AR;
	int m_maxSlot;
	int m_str;
	int m_int;
	int m_vit;
	int m_dex;
	int m_agi;
	int m_luk;
	int m_effect;
	int m_sex;
	int m_level;
	short m_class;
	int m_property;
};

class CITPBow : public CITP
{
public:
	virtual void Init();
	virtual unsigned short GetType();
	virtual void GetAttackValue(short& value);
	virtual int IsApparel();
	virtual short GetClass();
	virtual WEARLOCATION GetLocation(short job);
	virtual short PlusDexValue();
	virtual short PlusStrValue();
	virtual short PlusIntValue();
	virtual short PlusLukValue();
	virtual short PlusAgiValue();
	virtual short PlusVitValue();
	virtual int GetAttRange();
	// OFFSET: 0x006F9DCB
	// FUNCTION: fn_19103
	virtual int GetProperty() { return m_property; }
	// OFFSET: 0x006F9D61
	// FUNCTION: fn_19097
	virtual int GetItemLevel()
	{
		if (m_level < 1 || m_level > 5)
			return 0;
		return m_level;
	}
	// FOLDED: fn_19019
	virtual int GetMaxSlot() { return m_maxSlot; }
	// FOLDED: fn_00608
	virtual bool IsWeapon() { return true; }
	// FOLDED: fn_00608
	virtual bool IsRangeWeapon() { return true; }
	// FOLDED: fn_00608
	virtual bool IsPickUpNotifyParty() { return true; }
	// FOLDED: fn_00608
	virtual bool IsBothHandWeapon() { return true; }
	// OFFSET: 0x006F66D1
	// FUNCTION: fn_19052
	virtual void SetAmmoGroup() { m_ammoGroup = 1; }  // ASB6 0x54ec40

	int m_ATK;
	int m_AR;
	int m_maxSlot;
	int m_str;
	int m_int;
	int m_vit;
	int m_dex;
	int m_agi;
	int m_luk;
	int m_effect;
	int m_sex;
	int m_level;
	short m_class;
	int m_property;
};

class CITPGun : public CITP
{
public:
	// FOLDED: fn_00591
	virtual void Init() {}
	// OFFSET: 0x006FA525
	// FUNCTION: fn_19109
	virtual unsigned short GetType() { return TYPE_GUN; }
	// FOLDED: fn_19022
	virtual void GetAttackValue(short& value) { value = m_ATK; }
	virtual int IsApparel();
	// FOLDED: fn_19025
	virtual short GetClass() { return m_class; }
	virtual WEARLOCATION GetLocation(short job);
	// FOLDED: fn_19042
	virtual short PlusDexValue() { return m_dex; }
	// FOLDED: fn_19046
	virtual short PlusStrValue() { return m_str; }
	// FOLDED: fn_19047
	virtual short PlusIntValue() { return m_int; }
	// FOLDED: fn_19043
	virtual short PlusLukValue() { return m_luk; }
	// FOLDED: fn_19044
	virtual short PlusAgiValue() { return m_agi; }
	// FOLDED: fn_19045
	virtual short PlusVitValue() { return m_vit; }
	// FOLDED: fn_19020
	virtual int GetAttRange() { return m_AR; }
	// FOLDED: fn_19103
	virtual int GetProperty() { return m_property; }
	// FOLDED: fn_19097
	virtual int GetItemLevel()
	{
		if (m_level < 1 || m_level > 5)
			return 0;
		return m_level;
	}
	// FOLDED: fn_19019
	virtual int GetMaxSlot() { return m_maxSlot; }
	// FOLDED: fn_00608
	virtual bool IsWeapon() { return true; }
	// FOLDED: fn_00608
	virtual bool IsRangeWeapon() { return true; }
	// FOLDED: fn_00608
	virtual bool IsPickUpNotifyParty() { return true; }
	// FOLDED: fn_00608
	virtual bool IsBothHandWeapon() { return true; }
	// OFFSET: 0x006F66D9
	// FUNCTION: fn_19053
	virtual void SetAmmoGroup() { m_ammoGroup = 2; }  // 0x6f66d9

	int m_ATK;
	int m_AR;
	int m_maxSlot;
	int m_str;
	int m_int;
	int m_vit;
	int m_dex;
	int m_agi;
	int m_luk;
	int m_effect;
	int m_sex;
	int m_level;
	short m_class;
	int m_property;
};

class CITPCard : public CITP
{
public:
	virtual void Init();
	virtual unsigned short GetType();
	virtual int IsApparel();
	// FOLDED: fn_19049
	virtual short GetClass() { return m_class; }  // 0x6f6683
	// FOLDED: fn_19020
	virtual int GetProperty() { return m_property; }

	unsigned long m_effect;

	int GetCompositionType() { return m_compositionType; }
	int GetCompositionPos() { return m_compositionPos; }
	int IsCompositionable(CITP* item);
	// FOLDED: fn_00608
	virtual bool IsPickUpNotifyParty() { return true; }

	int m_property;
	int m_class;
	int m_compositionType;
	int m_compositionPos;
};

class CITPQuest : public CITP
{
public:
	virtual void Init();
	virtual unsigned short GetType();
	virtual int IsApparel();
};

class CITPArrow : public CITP
{
public:
	virtual void Init();
	virtual unsigned short GetType();
	virtual int IsApparel();
	// FOLDED: fn_19022
	virtual void GetAttackValue(short& value) { value = m_ATK; }
	virtual WEARLOCATION GetLocation(short job);
	// FOLDED: fn_19020
	virtual int GetProperty() { return m_property; }
	// OFFSET: 0x006F66BD
	// FUNCTION: fn_19051
	virtual void SetAmmoGroup() { m_ammoGroup = m_ITID != 0x6eb ? 1 : 4; }  // 0x6f66bd: the venom knife is no bow's arrow

	int m_ATK;
	int m_property;
};

class CITPAmmo : public CITP
{
public:
	// OFFSET: 0x006FA51D
	// FUNCTION: fn_19107
	virtual unsigned short GetType() { return TYPE_AMMO; }
	// FOLDED: fn_01346
	virtual int IsApparel() { return 0; }
	// FOLDED: fn_19022
	virtual void GetAttackValue(short& value) { value = m_ATK; }
	virtual WEARLOCATION GetLocation(short job);
	// FOLDED: fn_19020
	virtual int GetProperty() { return m_property; }
	// OFFSET: 0x006F7C73
	// FUNCTION: fn_19076
	virtual unsigned long GetAvailableJobCode() { return 73; }
	// OFFSET: 0x006F6688
	// FUNCTION: fn_19050
	virtual void SetAmmoGroup()  // ASB6 0x54ec59
	{
		m_ammoGroup = 2;
		switch (m_ITID)
		{
		case 13203: case 13204: case 13205: case 13206: case 13207:
		case 13223: case 13224: case 13225: case 13226: case 13227:
		case 13210: case 13211: case 13212: case 13213: case 13214:
			m_ammoGroup = 0;
			break;
		}
	}

	int m_ATK;
	int m_property;
};

class CITPThrow : public CITP
{
public:
	// OFFSET: 0x006FA529
	// FUNCTION: fn_19110
	virtual unsigned short GetType() { return TYPE_THROWWEAPON; }
	// FOLDED: fn_01346
	virtual int IsApparel() { return 0; }
	// FOLDED: fn_19022
	virtual void GetAttackValue(short& value) { value = m_ATK; }
	// FOLDED: fn_19026
	virtual WEARLOCATION GetLocation(short job) { return LOCATION_ARROW; }
	// FOLDED: fn_19020
	virtual int GetProperty() { return m_property; }

	int m_ATK;
	int m_property;
};

class CITPCannonball : public CITP
{
public:
	// OFFSET: 0x006FA521
	// FUNCTION: fn_19108
	virtual unsigned short GetType() { return TYPE_CANNONBALL; }
	// FOLDED: fn_01346
	virtual int IsApparel() { return 0; }
	// FOLDED: fn_19022
	virtual void GetAttackValue(short& value) { value = m_ATK; }
	virtual WEARLOCATION GetLocation(short job);
	// FOLDED: fn_19020
	virtual int GetProperty() { return m_property; }
	// OFFSET: 0x006F7C77
	// FUNCTION: fn_19077
	virtual unsigned long GetAvailableJobCode() { return JT_MECHANIC; }

	int m_ATK;
	int m_property;
};

class CITPCashPointItem : public CITP
{
public:
	virtual void Init();
	virtual unsigned short GetType();
	virtual int IsApparel();
	// FOLDED: fn_19083
	virtual int GetChangeItemID() { return m_ChangeItemID; }  // 0x6f8eb3
	// OFFSET: 0x006F8EF2
	// FUNCTION: fn_19085
	virtual short GetCount() { return m_Count; }

	int m_ChangeItemID;
	int m_Count;

	virtual ~CITPCashPointItem() {}
};
