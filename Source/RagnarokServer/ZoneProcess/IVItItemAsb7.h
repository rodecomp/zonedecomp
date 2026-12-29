// The inventory items of ASB7 (0x722c2e-0x7242b1; IVItItem.h includes this instead of its own classes). Item numbers
// and card slots have 4 bytes, an item has five random options, the wear state and the refining level are virtual, and
// every item reads and writes item DB versions 4, 5 and 6. The items' virtual functions come in the vftables' order
// (IVItItem 0x879e68, normal 0x875ff0, arrow 0x876058, equip 0x8760c0, cash 0x876128, quest 0x876190, money 0x8761f8),
// but for the slots 0x8-0x10 (deleted functions) and 0x30 (returns a 64-bit 0 in every class; no caller found).
// The names are the base build's where it has the function, else ours.
#pragma once
#include <unordered_map>
#include "ItemRandomOption/ItemRandomOption.h"

#pragma pack(push, 1)
struct IVItItemData
{
};

struct IVItNormalItemData : public IVItItemData
{
	unsigned short ITID;
	bool IsIdentified;
	short count;
	EQUIPSLOTINFO16 slot;
};

struct IVItEquipItemData : public IVItItemData
{
	unsigned short ITID;
	bool IsIdentified;
	int IdentifyNumber;
	unsigned short WearState;
	bool IsDamaged;
	unsigned char RefiningLevel;
	EQUIPSLOTINFO16 slot;
};

struct IVItNormalArrowItemData : public IVItItemData
{
	unsigned short ITID;
	bool IsIdentified;
	short count;
	unsigned short WearState;
};

struct IVItQuestItemData : public IVItItemData
{
	unsigned short ITID;
	short count;
};

struct IVItItemFlag  // the flag byte of a saved item
{
	unsigned char IsIdentified : 1;
	unsigned char IsBind : 1;
	unsigned char IsFavorite : 1;
	unsigned char exist_random_option : 1;  // five ITEM_RANDOM_OPTION at the end of the record (0x7238c8)
	unsigned char unused : 2;
	unsigned char exist_unique_identity_number : 1;
	unsigned char exist_hire_expire_date : 1;
};

// Item DB format version 4 (the V2 records), 5 (32-bit wear state) and 6 (4-byte item numbers and card slots)
struct IVItItemDataV2
{
	unsigned short ITID;
	IVItItemFlag Flag;
};

struct IVItItemDataV6
{
	unsigned long ITID;
	IVItItemFlag Flag;
};

struct IVItEquipItemDataV2 : public IVItItemDataV2  // 0xf bytes (0x723473)
{
	unsigned short WearState;
	bool IsDamaged;
	unsigned char RefiningLevel;
	EQUIPSLOTINFO16 slot;
};

struct IVItEquipItemDataV5 : public IVItItemDataV2  // 0x11 bytes (0x723502)
{
	unsigned long WearState;
	bool IsDamaged;
	unsigned char RefiningLevel;
	EQUIPSLOTINFO16 slot;
};

struct IVItEquipItemDataV6 : public IVItItemDataV6  // 0x1b bytes (0x72358f)
{
	unsigned long WearState;
	bool IsDamaged;
	unsigned char RefiningLevel;
	EQUIPSLOTINFO slot;
};

struct IVItNormalItemDataV2 : public IVItItemDataV2  // 0xd bytes (0x724075)
{
	short count;
	EQUIPSLOTINFO16 slot;
};

struct IVItNormalItemDataV6 : public IVItItemDataV6  // 0x17 bytes (0x7240d4)
{
	short count;
	EQUIPSLOTINFO slot;
};

struct IVItNormalArrowItemDataV2 : public IVItItemDataV2  // 7 bytes (0x723d84)
{
	short count;
	unsigned short WearState;
};

struct IVItNormalArrowItemDataV5 : public IVItItemDataV2  // 9 bytes (0x723de4)
{
	short count;
	unsigned long WearState;
};

struct IVItNormalArrowItemDataV6 : public IVItItemDataV6  // 0xb bytes (0x723e42)
{
	short count;
	unsigned long WearState;
};

struct IVItCashPointItemDataV2 : public IVItItemDataV2  // 3 bytes (0x722eff)
{
};

struct IVItCashPointItemDataV6 : public IVItItemDataV6  // 5 bytes (0x722f3d)
{
};

struct IVItQuestItemDataV2  // 4 bytes (0x724246)
{
	unsigned short ITID;
	short count;
};

struct IVItQuestItemDataV6  // 6 bytes (0x724269)
{
	unsigned long ITID;
	short count;
};
#pragma pack(pop)

// the number of the item that comes next in a buffer of this version (0x4293db: called on an empty temporary; name ours)
class CItemDBViewITID
{
public:
	ITEMID operator()(CReadBufferAddapter& in_Reader, const int in_Version);
};

class InventoryItem
{
public:
	void InitReal() { m_ID = 0; }
	// FOLDED: fn_19035
	virtual unsigned long GetType() { return INVENTORYITEMTYPE_UNNONE; }
	void SetID(ITEMID in_ID) { m_ID = in_ID; }
	ITEMID GetID() { return m_ID; }

	InventoryItem() { InitReal(); }
	virtual ~InventoryItem() {}

	ITEMID m_ID;  // +0x4
};

class IVItItem : public InventoryItem
{
public:
	IVItItem();
	void InitReal();
	// FOLDED: fn_01346
	virtual unsigned long GetType() { return INVENTORYITEMTYPE_ITEM; }
	// +0x8, +0xc, +0x10: a pooled item's user count, called by the item pointer (CARItemPtr, 0x703443, 0x703475); the
	// pools' classes have the bodies. Names ours.
	virtual void AddRef() = 0;
	virtual void Release() = 0;
	virtual int GetRefCount() = 0;
	virtual void InitVirtual();
	virtual void CopyFromParData(IVItItemData* in_pData);
	virtual void CopyToParData(IVItItemData* out_pData);
	virtual void CopyFromOtherItem(IVItItem* in_pOther);
	// FOLDED: fn_01346
	virtual WEARLOCATION GetWearState() { return 0; }
	// FOLDED: fn_01372
	virtual void SetWearState(WEARLOCATION in_WearState) {}
	// FOLDED: fn_01344
	virtual unsigned char GetRefiningLevel() const { return 0; }
	// OFFSET: 0x0052539E
	// FUNCTION: fn_06245
	virtual __int64 GetUnknown30() { return 0; }  // +0x30: 0x52539e, 0 for every item; use unknown, name ours
	// FOLDED: fn_01372
	virtual void IBData_SetV6(CReadBufferAddapter& in_Reader) {}
	// FOLDED: fn_01349
	virtual void IBData_GetV6(CItemDBFmtBuffer& out_Buffer, const bool in_bType) {}
	// OFFSET: 0x00704DF4
	// FUNCTION: fn_19438
	virtual void IBData_SetV5(CReadBufferAddapter& in_Reader) { IBData_Set(in_Reader); }  // 0x704df4
	// OFFSET: 0x00704DEB
	// FUNCTION: fn_19437
	virtual void IBData_GetV5(CItemDBFmtBuffer& out_Buffer, const bool in_bType) { IBData_Get(out_Buffer, in_bType); }
	// FOLDED: fn_01372
	virtual void IBData_Set(CReadBufferAddapter& in_Reader) {}
	// OFFSET: 0x00429E95
	// FUNCTION: fn_01348
	virtual bool IsEffectApplied(const int in_Effect) { return false; }
	// FOLDED: fn_01372
	virtual void SetEffectApplied(const int in_Effect) {}
	// FOLDED: fn_01372
	virtual void ResetEffectApplied(const int in_Effect) {}
	// FOLDED: fn_01349
	virtual void IBData_Get(CItemDBFmtBuffer& out_Buffer, const bool in_bType) {}
	// a script's own values on an equipped item, by number (0x4f0580, 0x4efd1a); names ours
	// FOLDED: fn_01349
	virtual void SetScriptValue(const int in_Key, const int in_Value) {}
	// FOLDED: fn_00180
	virtual int GetScriptValue(const int in_Key) { return 0; }
	// FOLDED: fn_00591
	virtual void ClearScriptValues() {}

	short GetCount() { return m_count; }
	void SetCount(short in_Count) { m_count = in_Count; }
	void SetIndex(unsigned short in_Index) { m_index = in_Index; }
	short GetIndex() { return m_index; }
	// the maker's GID in the last two card slots (MAKELONG(info[2], info[3]))
	unsigned long GetMakerGID()
	{
		return m_slotInfo.info[2] | (m_slotInfo.info[3] << 16);
	}
	int IsMovable();
	void SetUniqueIdentityNumV2(const __int64 in_Number);
	__int64 GetUniqueIdentityNumV2() { return m_unique_identity_number; }
	void SetHireExpireDate(const long in_Date);
	long GetHireExpireDate() { return m_hire_expire_date; }
	void SetRandomOption(const ITEM_RANDOM_OPTION* in_pOption);
	bool IsIdentified() const { return m_isIdentified; }
	bool HasRandomOption() const { return 0 != m_randomOption[0].index; }
	// OFFSET: 0x0048B175
	// FUNCTION: fn_03963
	unsigned short GetRandomOptionCount() const  // 0x48b175, name ours: up to the last option in use
	{
		unsigned short count = 0;
		for (int i = 0; i < MAX_ITEM_RANDOM_OPTION; ++i)
			if (m_randomOption[i].index != 0)
				count = (unsigned short)(i + 1);
		return count;
	}
	void SaveItem(CItemDBFmtBuffer& out_Buffer, const bool in_bType);  // 0x7238bf
	bool LoadItem(CReadBufferAddapter& in_Reader, const int in_Version);  // 0x723992

protected:
	void IBData_Save_AdditionalElement(CItemDBFmtBuffer& out_Buffer, const IVItItemFlag in_Flag);
	void IBData_Save_Type(CItemDBFmtBuffer& out_Buffer, const bool in_bType);
	void IBData_Load_AdditionalElement(const IVItItemFlag in_Flag, CReadBufferAddapter& in_Reader);
	void SetSlot(const EQUIPSLOTINFO& in_Slot);  // 0x7236bf
	void SetSlot16(const EQUIPSLOTINFO16& in_Slot);  // 0x72369f
	void GetSlot16(EQUIPSLOTINFO16& out_Slot) const;  // 0x7231df
	void ClearSlot()
	{
		m_slotInfo.info[0] = 0;
		m_slotInfo.info[1] = 0;
		m_slotInfo.info[2] = 0;
		m_slotInfo.info[3] = 0;
	}

public:
	EQUIPSLOTINFO m_slotInfo;  // +0x8
	bool m_isIdentified;  // +0x18
	short m_count;  // +0x1a
	short m_index;  // +0x1c
	__int64 m_unique_identity_number;  // +0x20
	long m_hire_expire_date;  // +0x28
	bool m_isBind;  // +0x2c
	bool m_isFavorite;  // +0x2d
	ITEM_RANDOM_OPTION m_randomOption[MAX_ITEM_RANDOM_OPTION];  // +0x2e
};

class IVItEquipItem : public IVItItem
{
public:
	IVItEquipItem();
	void InitReal();
	// OFFSET: 0x00705260
	// FUNCTION: fn_19447
	virtual void InitVirtual() { InitReal(); }
	// OFFSET: 0x0045225A
	// FUNCTION: fn_02598
	virtual unsigned long GetType() { return INVENTORYITEMTYPE_EQUIPITEM; }
	int AddCardToSlot(ITEMID in_ITID);
	int IsSlotAvailable();
	virtual void CopyFromParData(IVItItemData* in_pData);
	virtual void CopyToParData(IVItItemData* out_pData);
	virtual void CopyFromOtherItem(IVItItem* in_pOther);
	// OFFSET: 0x006F8EB3
	// FUNCTION: fn_19083
	virtual WEARLOCATION GetWearState() { return m_wearState; }
	// OFFSET: 0x0070539C
	// FUNCTION: fn_19458
	virtual void SetWearState(WEARLOCATION in_WearState) { m_wearState = in_WearState; }
	virtual unsigned char GetRefiningLevel() const;
	virtual void IBData_SetV6(CReadBufferAddapter& in_Reader);
	virtual void IBData_GetV6(CItemDBFmtBuffer& out_Buffer, const bool in_bType);
	virtual void IBData_SetV5(CReadBufferAddapter& in_Reader);
	virtual void IBData_GetV5(CItemDBFmtBuffer& out_Buffer, const bool in_bType);
	virtual void IBData_Set(CReadBufferAddapter& in_Reader);
	// OFFSET: 0x0070526F
	// FUNCTION: fn_19450
	virtual bool IsEffectApplied(const int in_Effect) { return (in_Effect & m_effectMask) != 0; }
	// OFFSET: 0x00705360
	// FUNCTION: fn_19455
	virtual void SetEffectApplied(const int in_Effect) { m_effectMask |= in_Effect; }
	// OFFSET: 0x00705342
	// FUNCTION: fn_19453
	virtual void ResetEffectApplied(const int in_Effect) { m_effectMask &= ~in_Effect; }
	virtual void IBData_Get(CItemDBFmtBuffer& out_Buffer, const bool in_bType);
	// OFFSET: 0x0070537A
	// FUNCTION: fn_19457
	virtual void SetScriptValue(const int in_Key, const int in_Value) { m_scriptValues[in_Key] = in_Value; }
	// OFFSET: 0x00704DCC
	// FUNCTION: fn_19436
	virtual int GetScriptValue(const int in_Key) { return m_scriptValues[in_Key]; }
	// OFFSET: 0x00704C45
	// FUNCTION: fn_19428
	virtual void ClearScriptValues() { m_scriptValues.clear(); }
	// OFFSET: 0x00703FFA
	// FUNCTION: fn_19390
	virtual ~IVItEquipItem() {}

	WEARLOCATION m_wearState;  // +0x48
	bool m_isDamaged;  // +0x4c
	unsigned char m_refiningLevel;  // +0x4d
	int m_effectMask;  // +0x50: ITEMEFFECT_* bits
	std::unordered_map<int, int> m_scriptValues;  // +0x54
};

class IVItMoneyItem : public IVItItem
{
public:
	IVItMoneyItem();
	void InitReal();
	// OFFSET: 0x00705265
	// FUNCTION: fn_19448
	virtual void InitVirtual() { InitReal(); }
	// OFFSET: 0x00616F32
	// FUNCTION: fn_13889
	virtual unsigned long GetType() { return INVENTORYITEMTYPE_MONEYITEM; }
	void SetMoney(int in_Money) { m_money = in_Money; }
	int GetMoney() { return m_money; }
	virtual ~IVItMoneyItem() {}

	int m_money;  // +0x48
};

class IVItQuestItem : public IVItItem
{
public:
	IVItQuestItem();
	void InitReal();
	virtual void InitVirtual();
	// OFFSET: 0x00616F36
	// FUNCTION: fn_13890
	virtual unsigned long GetType() { return INVENTORYITEMTYPE_QUESTITEM; }
	virtual void CopyFromParData(IVItItemData* in_pData);
	virtual void CopyToParData(IVItItemData* out_pData);
	virtual void CopyFromOtherItem(IVItItem* in_pOther);
	virtual void IBData_SetV6(CReadBufferAddapter& in_Reader);
	virtual void IBData_GetV6(CItemDBFmtBuffer& out_Buffer, const bool in_bType);
	virtual void IBData_Set(CReadBufferAddapter& in_Reader);
	virtual void IBData_Get(CItemDBFmtBuffer& out_Buffer, const bool in_bType);
	virtual ~IVItQuestItem() {}
};

class IVItNormalItem : public IVItItem
{
public:
	IVItNormalItem();
	void InitReal();
	// FOLDED: fn_19446
	virtual void InitVirtual() { InitReal(); }
	// FOLDED: fn_07692
	virtual unsigned long GetType() { return INVENTORYITEMTYPE_NORMALITEM; }
	virtual void CopyFromParData(IVItItemData* in_pData);
	virtual void CopyToParData(IVItItemData* out_pData);
	virtual void CopyFromOtherItem(IVItItem* in_pOther);
	virtual void IBData_SetV6(CReadBufferAddapter& in_Reader);
	virtual void IBData_GetV6(CItemDBFmtBuffer& out_Buffer, const bool in_bType);
	virtual void IBData_Set(CReadBufferAddapter& in_Reader);
	virtual void IBData_Get(CItemDBFmtBuffer& out_Buffer, const bool in_bType);
	virtual ~IVItNormalItem() {}
};

class IVItNormalArrowItem : public IVItNormalItem
{
public:
	IVItNormalArrowItem();
	void InitReal();
	// OFFSET: 0x0070526A
	// FUNCTION: fn_19449
	virtual void InitVirtual() { InitReal(); }
	// FOLDED: fn_13888
	virtual unsigned long GetType() { return INVENTORYITEMTYPE_NORMALARROWITEM; }
	virtual void CopyFromParData(IVItItemData* in_pData);
	virtual void CopyToParData(IVItItemData* out_pData);
	virtual void CopyFromOtherItem(IVItItem* in_pOther);
	// FOLDED: fn_19083
	virtual WEARLOCATION GetWearState() { return m_wearState; }
	// FOLDED: fn_19458
	virtual void SetWearState(WEARLOCATION in_WearState) { m_wearState = in_WearState; }
	virtual void IBData_SetV6(CReadBufferAddapter& in_Reader);
	virtual void IBData_GetV6(CItemDBFmtBuffer& out_Buffer, const bool in_bType);
	virtual void IBData_SetV5(CReadBufferAddapter& in_Reader);
	virtual void IBData_GetV5(CItemDBFmtBuffer& out_Buffer, const bool in_bType);
	virtual void IBData_Set(CReadBufferAddapter& in_Reader);
	// OFFSET: 0x0070527F
	// FUNCTION: fn_19451
	virtual bool IsEffectApplied(const int in_Effect) { return (in_Effect & m_effectMask) != 0; }
	// OFFSET: 0x0070536D
	// FUNCTION: fn_19456
	virtual void SetEffectApplied(const int in_Effect) { m_effectMask |= in_Effect; }
	// OFFSET: 0x00705351
	// FUNCTION: fn_19454
	virtual void ResetEffectApplied(const int in_Effect) { m_effectMask &= ~in_Effect; }
	virtual void IBData_Get(CItemDBFmtBuffer& out_Buffer, const bool in_bType);
	virtual ~IVItNormalArrowItem() {}

	WEARLOCATION m_wearState;  // +0x48
	int m_effectMask;  // +0x4c
};

class IVItCashPointItem : public IVItItem
{
public:
	IVItCashPointItem();
	void InitReal();
	// OFFSET: 0x0070525B
	// FUNCTION: fn_19446
	virtual void InitVirtual() { InitReal(); }
	// OFFSET: 0x006F655F
	// FUNCTION: fn_19034
	virtual unsigned long GetType() { return INVENTORYITEMTYPE_CASHPOINTITEM; }
	virtual void CopyFromParData(IVItItemData* in_pData);
	virtual void CopyToParData(IVItItemData* out_pData);
	virtual void CopyFromOtherItem(IVItItem* in_pOther);
	virtual void IBData_SetV6(CReadBufferAddapter& in_Reader);
	virtual void IBData_GetV6(CItemDBFmtBuffer& out_Buffer, const bool in_bType);
	virtual void IBData_Set(CReadBufferAddapter& in_Reader);
	virtual void IBData_Get(CItemDBFmtBuffer& out_Buffer, const bool in_bType);
	// OFFSET: 0x00703FB5
	// FUNCTION: fn_19389
	virtual ~IVItCashPointItem() {}
};
