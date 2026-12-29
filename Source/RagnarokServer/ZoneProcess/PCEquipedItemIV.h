// CPCEquipedItemIV: the equipped items of a player (CPCItemInventoryMgr's member at +0xe8; base build PDB).
#pragma once
#include "PCItemInventory.h"
#include "AegisBuilds.h"

class CITP;
class IVItItem;
class IVItEquipItem;

struct ITEM_PLUSSTATUS_VALUE
{
	short dexValue;
	short strValue;
	short intValue;
	short lukValue;
	short agiValue;
	short vitValue;
};

struct ITEM_PLUSPOWEROFITEM
{
	short rightAttackPower;
	short leftAttackPower;
	short defencePower;
	short magicDefPower;
	short equipedArrowAttPow;
	short rightrefiningAttPower;
	short leftrefiningAttPower;
	short refiningDefPower;
	short matkPower;
};

class CPCEquipedItemIV : public CPCItemInventory
{
public:
	CPCEquipedItemIV();
	virtual ~CPCEquipedItemIV();
	virtual void Init();
	virtual IVItItem* Add(CARItemPtr item, int a, int b);
	virtual CARItemPtr Remove(short index, short count);
	virtual int Delete(short index, short count);
	short GetStatusValueOfEquipedItem(unsigned long var);
	short GetPlusPowerOfItem(unsigned long var);
	int IsEquipable(WEARLOCATION& io_Location, IVItItem* item, unsigned long notify);
	CITP* GetITPEquipedWeapon();
	IVItEquipItem* GetEquipedItem(unsigned long loc);
	CITP* GetITPEquipedArmor();
	CITP* GetITPEquipedArrow();  // ASB6 0x4e3b62; name ours
	void ApplyItemStatus(IVItItem* item);  // ASB6 0x4e29f4: the values ProcessItemProperty adds in the base build; name ours
	void RemoveItemStatus(IVItItem* item);  // ASB6 0x4e2fd7; name ours
	// The special effect, the random options and the cards of a worn item; names ours. in_isAgain: the item stays on, the
	// player's status or level changed (messages 0x13 and 0x14 for 2 and 4).
	void StartItemEffect(IVItItem* item, bool in_isAgain);  // 0x53033a
	void EndItemEffect(IVItItem* item, bool in_isAgain);  // 0x5304d1
	void StartAllItemEffects();  // 0x5304ab
	void EndAllItemEffects();  // 0x53061f
	std::vector<std::pair<unsigned long, unsigned short> > GetEquipedItems(const WEARLOCATION in_location);  // 0x53163e
	IVItItem* GetEquipedArrow();
	void TakeOffAllEquip();
	void TakeOffEquipItem(unsigned long location);
	void DeadPenalty(int percent);
	void DropItem(unsigned long location);
	int GetRefiningAttackValue(IVItItem* item, CITP* itp);
	void MoveBack_NORMALARROWITEM();
	unsigned long GetLocation(const IVItItem* item);
protected:
	void PlusStatus(CITP* itp);
	void MinusStatus(CITP* itp);
	void NotifyItemProperty(CITP* itp);  // ASB6 0x4e2554; name ours
	void SetWeaponLessonStates();  // 0x52eed2
	void OnTakeOffWeapon(CITP* itp);  // 0x531dc6
	void OnTakeOffArmor(CITP* itp);  // 0x531dd9
	int IsAvailablePos(WEARLOCATION& io_Location);
	void SetPos(WEARLOCATION pos, IVItItem* item);
	void ProcessItemPropertyOnTakeOff(IVItItem* item);
	void ProcessItemProperty(IVItItem* item);
	short GetJob();
	int GetLevel();
public:
	void SetItemPointerNull(IVItItem* item);
private:
	void SetPosAvailable(WEARLOCATION& io_Location);
public:
	void ForceChangeSpriteCostume();
	void ForceChangeSpriteNonCostume();
private:
	const bool IsChangeSprite(unsigned long mask) const;
	const bool IsChangeSprite2(unsigned long mask) const;
	void ChangeSpriteNonCostume(unsigned long mask, short job);
	const IVItItem* GetEquipNonCostumeItem(unsigned long mask) const;
	void ResetSprite(unsigned long mask, short job);
	void ResetSprite2(unsigned long mask, short job, bool* flags);

	ITEM_PLUSSTATUS_VALUE m_statusValueOfItem;  // +0x20
	ITEM_PLUSPOWEROFITEM m_plusPowerOfItem;     // +0x2c
	int m_asb6Unknown40;  // ASB6 +0x40: use unknown
	unsigned long m_wearState;  // ASB6 +0x44
	IVItItem* m_head;                           // +0x40
	IVItItem* m_body;
	IVItItem* m_larm;
	IVItItem* m_rarm;
	IVItItem* m_robe;
	IVItItem* m_shoes;
	IVItItem* m_accessory1;
	IVItItem* m_accessory2;
	IVItItem* m_head2;
	IVItItem* m_head3;
	IVItItem* m_arrow;                          // +0x68
	IVItItem* m_costumeHead;                    // +0x70 (position 0x1000)
	IVItItem* m_costumeHead2;                   // +0x74 (0x400)
	IVItItem* m_costumeHead3;                   // +0x78 (0x800)
	IVItItem* m_costumeRobe;                    // +0x7c (0x2000)
	IVItItem* m_armorShadow;  // ASB6 +0x84 (0x10000)
	IVItItem* m_weaponShadow;  // 0x20000
	IVItItem* m_shieldShadow;  // 0x40000
	IVItItem* m_shoesShadow;  // 0x80000
	IVItItem* m_rightAccessoryShadow;  // 0x100000
	IVItItem* m_leftAccessoryShadow;  // ASB6 +0x98 (0x200000)
};
