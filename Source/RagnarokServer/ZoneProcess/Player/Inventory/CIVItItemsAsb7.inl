// The item classes of ASB7 (0x722c2e-0x7242b1, IVItItemAsb7.h), one class after another. Included by CIVItItem.cpp; the
// other CIVIt*.cpp are empty in ASB7. Parameter names are ours.
#include "UIDGenerator.h"

// OFFSET: 0x007239F7
// FUNCTION: fn_20231
void IVItItem::InitVirtual()
{
	InitReal();
}

// OFFSET: 0x0072377B
// FUNCTION: fn_20220
IVItItem::IVItItem()
{
	InitReal();
}

// OFFSET: 0x007239B9
// FUNCTION: fn_20230
void IVItItem::InitReal()  // 0x7239b9
{
	InventoryItem::InitReal();
	m_isIdentified = false;
	m_isBind = false;
	m_isFavorite = false;
	m_count = 1;
	ClearSlot();
	m_index = -1;
	m_unique_identity_number = 0;
	m_hire_expire_date = 0;
	SecureZeroMemory(m_randomOption, sizeof(m_randomOption));
}

// OFFSET: 0x0072369F
// FUNCTION: fn_20214
void IVItItem::SetSlot16(const EQUIPSLOTINFO16& in_Slot)
{
	for (int i = 0; i < 4; ++i)
		m_slotInfo.info[i] = in_Slot.info[i];
}

// OFFSET: 0x007236BF
// FUNCTION: fn_20215
void IVItItem::SetSlot(const EQUIPSLOTINFO& in_Slot)
{
	for (int i = 0; i < 4; ++i)
		m_slotInfo.info[i] = in_Slot.info[i];
}

// OFFSET: 0x007231DF
// FUNCTION: fn_20205
void IVItItem::GetSlot16(EQUIPSLOTINFO16& out_Slot) const
{
	for (int i = 0; i < 4; ++i)
		out_Slot.info[i] = static_cast<unsigned short>(m_slotInfo.info[i]);
}

// OFFSET: 0x00723A45
// FUNCTION: fn_20234
void IVItItem::SetRandomOption(const ITEM_RANDOM_OPTION* in_pOption)  // 0x723a45
{
	*reinterpret_cast<ITEM_RANDOM_OPTIONS*>(m_randomOption) = *reinterpret_cast<const ITEM_RANDOM_OPTIONS*>(in_pOption);
}

// OFFSET: 0x00723978
// FUNCTION: fn_20228
void IVItItem::IBData_Save_Type(CItemDBFmtBuffer& out_Buffer, const bool in_bType)  // 0x723978
{
	if (in_bType == true)
		out_Buffer.Add<unsigned short>(static_cast<unsigned short>(this->GetType()));
}

// OFFSET: 0x007238C8
// FUNCTION: fn_20226
void IVItItem::IBData_Load_AdditionalElement(const IVItItemFlag in_Flag, CReadBufferAddapter& in_Reader)  // 0x7238c8
{
	if (in_Flag.exist_unique_identity_number)
		m_unique_identity_number = *reinterpret_cast<const __int64*>(in_Reader.Get(sizeof(__int64)));
	if (in_Flag.exist_hire_expire_date)
		m_hire_expire_date = *reinterpret_cast<const long*>(in_Reader.Get(sizeof(long)));
	if (in_Flag.exist_random_option)
		memcpy_s(m_randomOption, sizeof(m_randomOption), in_Reader.Get(sizeof(m_randomOption)), sizeof(m_randomOption));
}

// OFFSET: 0x00723927
// FUNCTION: fn_20227
void IVItItem::IBData_Save_AdditionalElement(CItemDBFmtBuffer& out_Buffer, const IVItItemFlag in_Flag)  // 0x723927
{
	if (in_Flag.exist_unique_identity_number)
		out_Buffer.Add<__int64>(m_unique_identity_number);
	if (in_Flag.exist_hire_expire_date)
		out_Buffer.Add<long>(m_hire_expire_date);
	if (in_Flag.exist_random_option)
		out_Buffer.Add<ITEM_RANDOM_OPTIONS>(*reinterpret_cast<const ITEM_RANDOM_OPTIONS*>(m_randomOption));
}

// OFFSET: 0x00723992
// FUNCTION: fn_20229
bool IVItItem::LoadItem(CReadBufferAddapter& in_Reader, const int in_Version)
{
	if (in_Version == 6)
		IBData_SetV6(in_Reader);
	else if (in_Version == 5)
		IBData_SetV5(in_Reader);
	else
		IBData_Set(in_Reader);
	return true;
}

// OFFSET: 0x004293DB
// FUNCTION: fn_01326
ITEMID CItemDBViewITID::operator()(CReadBufferAddapter& in_Reader, const int in_Version)
{
	return in_Version >= 6 ? *reinterpret_cast<const unsigned long*>(in_Reader.View(sizeof(unsigned long)))
		: *reinterpret_cast<const unsigned short*>(in_Reader.View(sizeof(unsigned short)));
}

// OFFSET: 0x00723A5C
// FUNCTION: fn_20235
void IVItItem::SetUniqueIdentityNumV2(const __int64 in_Number)
{
	m_unique_identity_number = in_Number;
}

// OFFSET: 0x00723A23
// FUNCTION: fn_20233
void IVItItem::SetHireExpireDate(const long in_Date)
{
	if (in_Date < 0)
		m_hire_expire_date = time(NULL) + 10000;
	else
		m_hire_expire_date = in_Date;
}

// OFFSET: 0x007238BF
// FUNCTION: fn_20225
void IVItItem::SaveItem(CItemDBFmtBuffer& out_Buffer, const bool in_bType)  // 0x7238bf
{
	IBData_GetV6(out_Buffer, in_bType);
}

// OFFSET: 0x00723870
// FUNCTION: fn_20223
void IVItItem::CopyFromParData(IVItItemData* in_pData)  // 0x723870
{
	IVItNormalItemData* data = static_cast<IVItNormalItemData*>(in_pData);
	m_ID = data->ITID;
	m_isIdentified = data->IsIdentified;
	m_count = data->count;
	SetSlot16(data->slot);
}

// OFFSET: 0x00723897
// FUNCTION: fn_20224
void IVItItem::CopyToParData(IVItItemData* out_pData)  // 0x723897
{
	IVItNormalItemData* data = static_cast<IVItNormalItemData*>(out_pData);
	data->ITID = static_cast<unsigned short>(m_ID);
	data->IsIdentified = m_isIdentified;
	data->count = m_count;
	GetSlot16(data->slot);
}

// OFFSET: 0x00723803
// FUNCTION: fn_20222
void IVItItem::CopyFromOtherItem(IVItItem* in_pOther)  // 0x723803
{
	NCriticalErrorLog::GetObj()->WriteFmt("Player\\Inventory\\CIVItItem.cpp", 209, "No Entering! ITID(%d)",
		in_pOther->m_ID);
	m_ID = in_pOther->m_ID;
	m_isIdentified = in_pOther->m_isIdentified;
	m_count = in_pOther->m_count;
	m_slotInfo = in_pOther->m_slotInfo;
	SetUniqueIdentityNumV2(in_pOther->GetUniqueIdentityNumV2());
	SetHireExpireDate(in_pOther->GetHireExpireDate());
}

// OFFSET: 0x007239FC
// FUNCTION: fn_20232
int IVItItem::IsMovable()  // 0x7239fc
{
	if (m_isBind == true)
		return 239;
	CITP* itp = g_itpMgr.GetITP(m_ID);
	if (itp == NULL)
		return 255;
	return itp->IsMovable();
}

// IVItMoneyItem

// OFFSET: 0x00723A6F
// FUNCTION: fn_20236
IVItMoneyItem::IVItMoneyItem()
{
	InitReal();
}

// OFFSET: 0x00723AA2
// FUNCTION: fn_20237
void IVItMoneyItem::InitReal()
{
	IVItItem::InitReal();
	m_money = 0;
}

// IVItNormalItem

// OFFSET: 0x00723EF1
// FUNCTION: fn_20254
IVItNormalItem::IVItNormalItem()
{
	InitReal();
}

// FOLDED: fn_20193
void IVItNormalItem::InitReal()
{
	IVItItem::InitReal();
	m_isIdentified = true;
}

// OFFSET: 0x00724075
// FUNCTION: fn_20257
void IVItNormalItem::IBData_Set(CReadBufferAddapter& in_Reader)  // 0x724075
{
	const IVItNormalItemDataV2* data =
		reinterpret_cast<const IVItNormalItemDataV2*>(in_Reader.Get(sizeof(IVItNormalItemDataV2)));
	m_ID = data->ITID;
	m_isIdentified = data->Flag.IsIdentified;
	m_count = data->count;
	SetSlot16(data->slot);
	m_isBind = data->Flag.IsBind;
	m_isFavorite = data->Flag.IsFavorite;
	IBData_Load_AdditionalElement(data->Flag, in_Reader);
}

// OFFSET: 0x007240D4
// FUNCTION: fn_20258
void IVItNormalItem::IBData_SetV6(CReadBufferAddapter& in_Reader)  // 0x7240d4
{
	const IVItNormalItemDataV6* data =
		reinterpret_cast<const IVItNormalItemDataV6*>(in_Reader.Get(sizeof(IVItNormalItemDataV6)));
	m_ID = data->ITID;
	m_isIdentified = data->Flag.IsIdentified;
	m_count = data->count;
	SetSlot(data->slot);
	m_isBind = data->Flag.IsBind;
	m_isFavorite = data->Flag.IsFavorite;
	IBData_Load_AdditionalElement(data->Flag, in_Reader);
}

// OFFSET: 0x00723F24
// FUNCTION: fn_20255
void IVItNormalItem::IBData_Get(CItemDBFmtBuffer& out_Buffer, const bool in_bType)  // 0x723f24
{
	IBData_Save_Type(out_Buffer, in_bType);
	IVItNormalItemDataV2 data;
	data.ITID = static_cast<unsigned short>(m_ID);
	data.Flag = IVItItemFlag();
	data.Flag.IsIdentified = m_isIdentified;
	data.Flag.IsBind = m_isBind;
	data.Flag.IsFavorite = m_isFavorite;
	if (0 != m_unique_identity_number)
		data.Flag.exist_unique_identity_number = 1;
	if (0 != m_hire_expire_date)
		data.Flag.exist_hire_expire_date = 1;
	data.count = m_count;
	GetSlot16(data.slot);
	out_Buffer.Add<IVItNormalItemDataV2>(data);
	IBData_Save_AdditionalElement(out_Buffer, data.Flag);
}

// OFFSET: 0x00723FCC
// FUNCTION: fn_20256
void IVItNormalItem::IBData_GetV6(CItemDBFmtBuffer& out_Buffer, const bool in_bType)  // 0x723fcc
{
	IBData_Save_Type(out_Buffer, in_bType);
	IVItNormalItemDataV6 data;
	data.ITID = m_ID;
	data.Flag = IVItItemFlag();
	data.Flag.IsIdentified = m_isIdentified;
	data.Flag.IsBind = m_isBind;
	data.Flag.IsFavorite = m_isFavorite;
	if (0 != m_unique_identity_number)
		data.Flag.exist_unique_identity_number = 1;
	if (0 != m_hire_expire_date)
		data.Flag.exist_hire_expire_date = 1;
	data.count = m_count;
	for (int i = 0; i < 4; ++i)
		data.slot.info[i] = m_slotInfo.info[i];
	out_Buffer.Add<IVItNormalItemDataV6>(data);
	IBData_Save_AdditionalElement(out_Buffer, data.Flag);
}

void IVItNormalItem::CopyFromParData(IVItItemData* in_pData)
{
	IVItItem::CopyFromParData(in_pData);
}

void IVItNormalItem::CopyToParData(IVItItemData* out_pData)
{
	IVItItem::CopyToParData(out_pData);
}

// FOLDED: fn_20188
void IVItNormalItem::CopyFromOtherItem(IVItItem* in_pOther)  // 0x722dd6
{
	m_ID = in_pOther->m_ID;
	m_isIdentified = in_pOther->m_isIdentified;
	m_count = in_pOther->m_count;
	m_slotInfo = in_pOther->m_slotInfo;
	SetUniqueIdentityNumV2(in_pOther->GetUniqueIdentityNumV2());
	SetHireExpireDate(in_pOther->GetHireExpireDate());
}

// IVItNormalArrowItem

// OFFSET: 0x00723B07
// FUNCTION: fn_20241
IVItNormalArrowItem::IVItNormalArrowItem()
{
	InitReal();
}

// OFFSET: 0x00723E9F
// FUNCTION: fn_20251
void IVItNormalArrowItem::InitReal()  // 0x723e9f
{
	IVItNormalItem::InitReal();
	m_effectMask = 0;
	m_wearState = 0;
	m_isIdentified = true;
}

// OFFSET: 0x00723D84
// FUNCTION: fn_20248
void IVItNormalArrowItem::IBData_Set(CReadBufferAddapter& in_Reader)  // 0x723d84
{
	const IVItNormalArrowItemDataV2* data =
		reinterpret_cast<const IVItNormalArrowItemDataV2*>(in_Reader.Get(sizeof(IVItNormalArrowItemDataV2)));
	m_ID = data->ITID;
	m_isIdentified = data->Flag.IsIdentified;
	m_count = data->count;
	SetWearState(data->WearState);
	m_isBind = data->Flag.IsBind;
	m_isFavorite = data->Flag.IsFavorite;
	IBData_Load_AdditionalElement(data->Flag, in_Reader);
}

// OFFSET: 0x00723DE4
// FUNCTION: fn_20249
void IVItNormalArrowItem::IBData_SetV5(CReadBufferAddapter& in_Reader)  // 0x723de4
{
	const IVItNormalArrowItemDataV5* data =
		reinterpret_cast<const IVItNormalArrowItemDataV5*>(in_Reader.Get(sizeof(IVItNormalArrowItemDataV5)));
	m_ID = data->ITID;
	m_isIdentified = data->Flag.IsIdentified;
	m_count = data->count;
	SetWearState(data->WearState);
	m_isBind = data->Flag.IsBind;
	m_isFavorite = data->Flag.IsFavorite;
	IBData_Load_AdditionalElement(data->Flag, in_Reader);
}

// OFFSET: 0x00723E42
// FUNCTION: fn_20250
void IVItNormalArrowItem::IBData_SetV6(CReadBufferAddapter& in_Reader)  // 0x723e42
{
	const IVItNormalArrowItemDataV6* data =
		reinterpret_cast<const IVItNormalArrowItemDataV6*>(in_Reader.Get(sizeof(IVItNormalArrowItemDataV6)));
	m_ID = data->ITID;
	m_isIdentified = data->Flag.IsIdentified;
	m_count = data->count;
	SetWearState(data->WearState);
	m_isBind = data->Flag.IsBind;
	m_isFavorite = data->Flag.IsFavorite;
	IBData_Load_AdditionalElement(data->Flag, in_Reader);
}

// OFFSET: 0x00723BDA
// FUNCTION: fn_20245
void IVItNormalArrowItem::IBData_Get(CItemDBFmtBuffer& out_Buffer, const bool in_bType)  // 0x723bda
{
	IBData_Save_Type(out_Buffer, in_bType);
	IVItNormalArrowItemDataV2 data;
	data.ITID = static_cast<unsigned short>(m_ID);
	data.Flag = IVItItemFlag();
	data.Flag.IsIdentified = m_isIdentified;
	data.Flag.IsBind = m_isBind;
	data.Flag.IsFavorite = m_isFavorite;
	if (0 != m_unique_identity_number)
		data.Flag.exist_unique_identity_number = 1;
	if (0 != m_hire_expire_date)
		data.Flag.exist_hire_expire_date = 1;
	data.count = m_count;
	data.WearState = static_cast<unsigned short>(GetWearState());
	out_Buffer.Add<IVItNormalArrowItemDataV2>(data);
	IBData_Save_AdditionalElement(out_Buffer, data.Flag);
}

// OFFSET: 0x00723C68
// FUNCTION: fn_20246
void IVItNormalArrowItem::IBData_GetV5(CItemDBFmtBuffer& out_Buffer, const bool in_bType)  // 0x723c68
{
	IBData_Save_Type(out_Buffer, in_bType);
	IVItNormalArrowItemDataV5 data;
	data.ITID = static_cast<unsigned short>(m_ID);
	data.Flag = IVItItemFlag();
	data.Flag.IsIdentified = m_isIdentified;
	data.Flag.IsBind = m_isBind;
	data.Flag.IsFavorite = m_isFavorite;
	if (0 != m_unique_identity_number)
		data.Flag.exist_unique_identity_number = 1;
	if (0 != m_hire_expire_date)
		data.Flag.exist_hire_expire_date = 1;
	data.count = m_count;
	data.WearState = GetWearState();
	out_Buffer.Add<IVItNormalArrowItemDataV5>(data);
	IBData_Save_AdditionalElement(out_Buffer, data.Flag);
}

// OFFSET: 0x00723CF6
// FUNCTION: fn_20247
void IVItNormalArrowItem::IBData_GetV6(CItemDBFmtBuffer& out_Buffer, const bool in_bType)  // 0x723cf6
{
	IBData_Save_Type(out_Buffer, in_bType);
	IVItNormalArrowItemDataV6 data;
	data.ITID = m_ID;
	data.Flag = IVItItemFlag();
	data.Flag.IsIdentified = m_isIdentified;
	data.Flag.IsBind = m_isBind;
	data.Flag.IsFavorite = m_isFavorite;
	if (0 != m_unique_identity_number)
		data.Flag.exist_unique_identity_number = 1;
	if (0 != m_hire_expire_date)
		data.Flag.exist_hire_expire_date = 1;
	data.count = m_count;
	data.WearState = GetWearState();
	out_Buffer.Add<IVItNormalArrowItemDataV6>(data);
	IBData_Save_AdditionalElement(out_Buffer, data.Flag);
}

// OFFSET: 0x00723B86
// FUNCTION: fn_20243
void IVItNormalArrowItem::CopyFromParData(IVItItemData* in_pData)  // 0x723b86
{
	IVItNormalArrowItemData* data = static_cast<IVItNormalArrowItemData*>(in_pData);
	m_ID = data->ITID;
	m_isIdentified = data->IsIdentified;
	m_count = data->count;
	SetWearState(data->WearState);
}

// OFFSET: 0x00723BB0
// FUNCTION: fn_20244
void IVItNormalArrowItem::CopyToParData(IVItItemData* out_pData)  // 0x723bb0
{
	IVItNormalArrowItemData* data = static_cast<IVItNormalArrowItemData*>(out_pData);
	data->ITID = static_cast<unsigned short>(m_ID);
	data->IsIdentified = m_isIdentified;
	data->count = m_count;
	data->WearState = static_cast<unsigned short>(GetWearState());
}

// OFFSET: 0x00723B3A
// FUNCTION: fn_20242
void IVItNormalArrowItem::CopyFromOtherItem(IVItItem* in_pOther)  // 0x723b3a
{
	m_ID = in_pOther->m_ID;
	m_isIdentified = in_pOther->m_isIdentified;
	m_count = in_pOther->m_count;
	SetWearState(in_pOther->GetWearState());
	SetUniqueIdentityNumV2(in_pOther->GetUniqueIdentityNumV2());
	SetHireExpireDate(in_pOther->GetHireExpireDate());
}

// IVItCashPointItem: writes the favourite bit but does not read it back

// OFFSET: 0x00722DA3
// FUNCTION: fn_20187
IVItCashPointItem::IVItCashPointItem()
{
	InitReal();
}

// OFFSET: 0x00722F7A
// FUNCTION: fn_20193
void IVItCashPointItem::InitReal()  // 0x722f7a
{
	IVItItem::InitReal();
	m_isIdentified = true;
}

// FOLDED: fn_01372
void IVItCashPointItem::CopyFromParData(IVItItemData* in_pData)
{
}

// FOLDED: fn_01372
void IVItCashPointItem::CopyToParData(IVItItemData* out_pData)
{
}

// OFFSET: 0x00722DD6
// FUNCTION: fn_20188
void IVItCashPointItem::CopyFromOtherItem(IVItItem* in_pOther)  // 0x722dd6, without ASB6's log
{
	m_ID = in_pOther->m_ID;
	m_isIdentified = in_pOther->m_isIdentified;
	m_count = in_pOther->m_count;
	m_slotInfo = in_pOther->m_slotInfo;
	SetUniqueIdentityNumV2(in_pOther->GetUniqueIdentityNumV2());
	SetHireExpireDate(in_pOther->GetHireExpireDate());
}

// OFFSET: 0x00722EFF
// FUNCTION: fn_20191
void IVItCashPointItem::IBData_Set(CReadBufferAddapter& in_Reader)  // 0x722eff
{
	const IVItCashPointItemDataV2* data =
		reinterpret_cast<const IVItCashPointItemDataV2*>(in_Reader.Get(sizeof(IVItCashPointItemDataV2)));
	m_ID = data->ITID;
	m_isIdentified = data->Flag.IsIdentified;
	m_isBind = data->Flag.IsBind;
	IBData_Load_AdditionalElement(data->Flag, in_Reader);
}

// OFFSET: 0x00722F3D
// FUNCTION: fn_20192
void IVItCashPointItem::IBData_SetV6(CReadBufferAddapter& in_Reader)  // 0x722f3d
{
	const IVItCashPointItemDataV6* data =
		reinterpret_cast<const IVItCashPointItemDataV6*>(in_Reader.Get(sizeof(IVItCashPointItemDataV6)));
	m_ID = data->ITID;
	m_isIdentified = data->Flag.IsIdentified;
	m_isBind = data->Flag.IsBind;
	IBData_Load_AdditionalElement(data->Flag, in_Reader);
}

// OFFSET: 0x00722E1E
// FUNCTION: fn_20189
void IVItCashPointItem::IBData_Get(CItemDBFmtBuffer& out_Buffer, const bool in_bType)  // 0x722e1e
{
	IBData_Save_Type(out_Buffer, in_bType);
	IVItCashPointItemDataV2 data;
	data.ITID = static_cast<unsigned short>(m_ID);
	data.Flag = IVItItemFlag();
	data.Flag.IsIdentified = m_isIdentified;
	data.Flag.IsBind = m_isBind;
	data.Flag.IsFavorite = m_isFavorite;
	if (0 != m_unique_identity_number)
		data.Flag.exist_unique_identity_number = 1;
	if (0 != m_hire_expire_date)
		data.Flag.exist_hire_expire_date = 1;
	out_Buffer.Add<IVItCashPointItemDataV2>(data);
	IBData_Save_AdditionalElement(out_Buffer, data.Flag);
}

// OFFSET: 0x00722E8F
// FUNCTION: fn_20190
void IVItCashPointItem::IBData_GetV6(CItemDBFmtBuffer& out_Buffer, const bool in_bType)  // 0x722e8f
{
	IBData_Save_Type(out_Buffer, in_bType);
	IVItCashPointItemDataV6 data;
	data.ITID = m_ID;
	data.Flag = IVItItemFlag();
	data.Flag.IsIdentified = m_isIdentified;
	data.Flag.IsBind = m_isBind;
	data.Flag.IsFavorite = m_isFavorite;
	if (0 != m_unique_identity_number)
		data.Flag.exist_unique_identity_number = 1;
	if (0 != m_hire_expire_date)
		data.Flag.exist_hire_expire_date = 1;
	out_Buffer.Add<IVItCashPointItemDataV6>(data);
	IBData_Save_AdditionalElement(out_Buffer, data.Flag);
}

// IVItQuestItem

// FOLDED: fn_19446
void IVItQuestItem::InitVirtual()
{
	InitReal();
}

// OFFSET: 0x0072414F
// FUNCTION: fn_20260
IVItQuestItem::IVItQuestItem()
{
	InitReal();
}

// FOLDED: fn_20193
void IVItQuestItem::InitReal()
{
	IVItItem::InitReal();
	m_isIdentified = true;
}

// OFFSET: 0x00724246
// FUNCTION: fn_20266
void IVItQuestItem::IBData_Set(CReadBufferAddapter& in_Reader)  // 0x724246
{
	const IVItQuestItemDataV2* data =
		reinterpret_cast<const IVItQuestItemDataV2*>(in_Reader.Get(sizeof(IVItQuestItemDataV2)));
	m_ID = data->ITID;
	m_count = data->count;
}

// OFFSET: 0x00724269
// FUNCTION: fn_20267
void IVItQuestItem::IBData_SetV6(CReadBufferAddapter& in_Reader)  // 0x724269
{
	const IVItQuestItemDataV6* data =
		reinterpret_cast<const IVItQuestItemDataV6*>(in_Reader.Get(sizeof(IVItQuestItemDataV6)));
	m_ID = data->ITID;
	m_count = data->count;
}

// OFFSET: 0x007241E6
// FUNCTION: fn_20264
void IVItQuestItem::IBData_Get(CItemDBFmtBuffer& out_Buffer, const bool in_bType)  // 0x7241e6
{
	IBData_Save_Type(out_Buffer, in_bType);
	IVItQuestItemDataV2 data;
	data.ITID = static_cast<unsigned short>(m_ID);
	data.count = m_count;
	out_Buffer.Add<IVItQuestItemDataV2>(data);
}

// OFFSET: 0x00724217
// FUNCTION: fn_20265
void IVItQuestItem::IBData_GetV6(CItemDBFmtBuffer& out_Buffer, const bool in_bType)  // 0x724217
{
	IBData_Save_Type(out_Buffer, in_bType);
	IVItQuestItemDataV6 data;
	data.ITID = m_ID;
	data.count = m_count;
	out_Buffer.Add<IVItQuestItemDataV6>(data);
}

// OFFSET: 0x007241B5
// FUNCTION: fn_20262
void IVItQuestItem::CopyFromParData(IVItItemData* in_pData)  // 0x7241b5
{
	IVItQuestItemData* data = static_cast<IVItQuestItemData*>(in_pData);
	m_ID = data->ITID;
	m_count = data->count;
}

// OFFSET: 0x007241CD
// FUNCTION: fn_20263
void IVItQuestItem::CopyToParData(IVItItemData* out_pData)  // 0x7241cd
{
	IVItQuestItemData* data = static_cast<IVItQuestItemData*>(out_pData);
	data->ITID = static_cast<unsigned short>(m_ID);
	data->count = m_count;
}

// OFFSET: 0x00724182
// FUNCTION: fn_20261
void IVItQuestItem::CopyFromOtherItem(IVItItem* in_pOther)  // 0x724182
{
	m_ID = in_pOther->m_ID;
	m_count = in_pOther->m_count;
	SetUniqueIdentityNumV2(in_pOther->GetUniqueIdentityNumV2());
	SetHireExpireDate(in_pOther->GetHireExpireDate());
}

// IVItEquipItem: a loaded item without a unique number gets one, in every format version

// OFFSET: 0x00723069
// FUNCTION: fn_20199
IVItEquipItem::IVItEquipItem()  // 0x723069
{
	InitReal();
}

// OFFSET: 0x0072361B
// FUNCTION: fn_20212
void IVItEquipItem::InitReal()  // 0x72361b
{
	IVItItem::InitReal();
	m_isDamaged = false;
	m_refiningLevel = 0;
	m_effectMask = 0;
	ClearSlot();
	m_wearState = 0;
	ClearScriptValues();
}

// OFFSET: 0x007231D0
// FUNCTION: fn_20204
unsigned char IVItEquipItem::GetRefiningLevel() const  // 0x7231d0
{
	return m_refiningLevel > 20 ? static_cast<unsigned char>(0) : m_refiningLevel;
}

// OFFSET: 0x007230A8
// FUNCTION: fn_20200
int IVItEquipItem::AddCardToSlot(ITEMID in_ITID)  // 0x7230a8: the slot, or -1 when none is empty
{
	for (int slot = 0; slot < 4; ++slot)
	{
		if (m_slotInfo.info[slot] == 0)
		{
			m_slotInfo.info[slot] = in_ITID;
			return slot;
		}
	}
	return -1;
}

// OFFSET: 0x00723643
// FUNCTION: fn_20213
int IVItEquipItem::IsSlotAvailable()  // 0x723643
{
	CITP* itp = g_itpMgr.GetITP(GetID());
	if (itp == NULL)
		return FALSE;
	if (m_slotInfo.info[0] == 0xff || m_slotInfo.info[0] == 0xfe)
		return FALSE;
	for (int i = 0; i < itp->GetMaxSlot(); ++i)
	{
		if (i >= 4)
			return FALSE;
		if (m_slotInfo.info[i] == 0)
			return TRUE;
	}
	return FALSE;
}

// OFFSET: 0x00723473
// FUNCTION: fn_20209
void IVItEquipItem::IBData_Set(CReadBufferAddapter& in_Reader)  // 0x723473
{
	const IVItEquipItemDataV2* data =
		reinterpret_cast<const IVItEquipItemDataV2*>(in_Reader.Get(sizeof(IVItEquipItemDataV2)));
	m_ID = data->ITID;
	m_isIdentified = data->Flag.IsIdentified;
	SetWearState(data->WearState);
	m_isDamaged = data->IsDamaged;
	m_refiningLevel = data->RefiningLevel;
	SetSlot16(data->slot);
	m_isBind = data->Flag.IsBind;
	m_isFavorite = data->Flag.IsFavorite;
	IBData_Load_AdditionalElement(data->Flag, in_Reader);
	if (0 == m_unique_identity_number)
		SetUniqueIdentityNumV2(CUIDGenerator::GetObj()->Get());
}

// OFFSET: 0x00723502
// FUNCTION: fn_20210
void IVItEquipItem::IBData_SetV5(CReadBufferAddapter& in_Reader)  // 0x723502
{
	const IVItEquipItemDataV5* data =
		reinterpret_cast<const IVItEquipItemDataV5*>(in_Reader.Get(sizeof(IVItEquipItemDataV5)));
	m_ID = data->ITID;
	m_isIdentified = data->Flag.IsIdentified;
	SetWearState(data->WearState);
	m_isDamaged = data->IsDamaged;
	m_refiningLevel = data->RefiningLevel;
	SetSlot16(data->slot);
	m_isBind = data->Flag.IsBind;
	m_isFavorite = data->Flag.IsFavorite;
	IBData_Load_AdditionalElement(data->Flag, in_Reader);
	if (0 == m_unique_identity_number)
		SetUniqueIdentityNumV2(CUIDGenerator::GetObj()->Get());
}

// OFFSET: 0x0072358F
// FUNCTION: fn_20211
void IVItEquipItem::IBData_SetV6(CReadBufferAddapter& in_Reader)  // 0x72358f
{
	const IVItEquipItemDataV6* data =
		reinterpret_cast<const IVItEquipItemDataV6*>(in_Reader.Get(sizeof(IVItEquipItemDataV6)));
	m_ID = data->ITID;
	m_isIdentified = data->Flag.IsIdentified;
	SetWearState(data->WearState);
	m_isDamaged = data->IsDamaged;
	m_refiningLevel = data->RefiningLevel;
	SetSlot(data->slot);
	m_isBind = data->Flag.IsBind;
	m_isFavorite = data->Flag.IsFavorite;
	IBData_Load_AdditionalElement(data->Flag, in_Reader);
	if (0 == m_unique_identity_number)
		SetUniqueIdentityNumV2(CUIDGenerator::GetObj()->Get());
}

// OFFSET: 0x00723200
// FUNCTION: fn_20206
void IVItEquipItem::IBData_Get(CItemDBFmtBuffer& out_Buffer, const bool in_bType)  // 0x723200
{
	IBData_Save_Type(out_Buffer, in_bType);
	IVItEquipItemDataV2 data;
	data.ITID = static_cast<unsigned short>(m_ID);
	data.Flag.IsIdentified = m_isIdentified;
	data.Flag.IsBind = m_isBind;
	data.Flag.IsFavorite = m_isFavorite;
	data.Flag.exist_random_option = HasRandomOption();
	data.Flag.unused = 0;
	data.Flag.exist_unique_identity_number = 0;
	data.Flag.exist_hire_expire_date = 0;
	if (0 != m_unique_identity_number)
		data.Flag.exist_unique_identity_number = 1;
	if (0 != m_hire_expire_date)
		data.Flag.exist_hire_expire_date = 1;
	data.WearState = static_cast<unsigned short>(GetWearState());
	data.IsDamaged = m_isDamaged;
	data.RefiningLevel = GetRefiningLevel();
	GetSlot16(data.slot);
	out_Buffer.Add<IVItEquipItemDataV2>(data);
	IBData_Save_AdditionalElement(out_Buffer, data.Flag);
}

// OFFSET: 0x007232CD
// FUNCTION: fn_20207
void IVItEquipItem::IBData_GetV5(CItemDBFmtBuffer& out_Buffer, const bool in_bType)  // 0x7232cd
{
	IBData_Save_Type(out_Buffer, in_bType);
	IVItEquipItemDataV5 data;
	data.ITID = static_cast<unsigned short>(m_ID);
	data.Flag = IVItItemFlag();
	data.Flag.IsIdentified = m_isIdentified;
	data.Flag.IsBind = m_isBind;
	data.Flag.IsFavorite = m_isFavorite;
	if (0 != m_unique_identity_number)
		data.Flag.exist_unique_identity_number = 1;
	if (0 != m_hire_expire_date)
		data.Flag.exist_hire_expire_date = 1;
	data.WearState = GetWearState();
	data.Flag.exist_random_option = HasRandomOption();
	data.IsDamaged = m_isDamaged;
	data.RefiningLevel = GetRefiningLevel();
	GetSlot16(data.slot);
	out_Buffer.Add<IVItEquipItemDataV5>(data);
	IBData_Save_AdditionalElement(out_Buffer, data.Flag);
}

// OFFSET: 0x007233A0
// FUNCTION: fn_20208
void IVItEquipItem::IBData_GetV6(CItemDBFmtBuffer& out_Buffer, const bool in_bType)  // 0x7233a0
{
	IBData_Save_Type(out_Buffer, in_bType);
	IVItEquipItemDataV6 data;
	data.ITID = m_ID;
	data.Flag = IVItItemFlag();
	data.Flag.IsIdentified = m_isIdentified;
	data.Flag.IsBind = m_isBind;
	data.Flag.IsFavorite = m_isFavorite;
	if (0 != m_unique_identity_number)
		data.Flag.exist_unique_identity_number = 1;
	if (0 != m_hire_expire_date)
		data.Flag.exist_hire_expire_date = 1;
	data.WearState = GetWearState();
	data.Flag.exist_random_option = HasRandomOption();
	data.IsDamaged = m_isDamaged;
	data.RefiningLevel = GetRefiningLevel();
	for (int i = 0; i < 4; ++i)
		data.slot.info[i] = m_slotInfo.info[i];
	out_Buffer.Add<IVItEquipItemDataV6>(data);
	IBData_Save_AdditionalElement(out_Buffer, data.Flag);
}

// OFFSET: 0x0072313F
// FUNCTION: fn_20202
void IVItEquipItem::CopyFromParData(IVItItemData* in_pData)  // 0x72313f
{
	IVItEquipItemData* data = static_cast<IVItEquipItemData*>(in_pData);
	m_ID = data->ITID;
	m_isIdentified = data->IsIdentified;
	SetUniqueIdentityNumV2(data->IdentifyNumber);
	SetWearState(data->WearState);
	m_isDamaged = data->IsDamaged;
	m_refiningLevel = data->RefiningLevel;
	SetSlot16(data->slot);
}

// OFFSET: 0x00723189
// FUNCTION: fn_20203
void IVItEquipItem::CopyToParData(IVItItemData* out_pData)  // 0x723189
{
	IVItEquipItemData* data = static_cast<IVItEquipItemData*>(out_pData);
	data->ITID = static_cast<unsigned short>(m_ID);
	data->IsIdentified = m_isIdentified;
	data->IdentifyNumber = static_cast<int>(m_unique_identity_number);
	data->WearState = static_cast<unsigned short>(GetWearState());
	data->IsDamaged = m_isDamaged;
	data->RefiningLevel = GetRefiningLevel();
	GetSlot16(data->slot);
}

// OFFSET: 0x007230D2
// FUNCTION: fn_20201
void IVItEquipItem::CopyFromOtherItem(IVItItem* in_pOther)  // 0x7230d2
{
	IVItEquipItem* other = static_cast<IVItEquipItem*>(in_pOther);
	m_ID = other->m_ID;
	m_isIdentified = other->m_isIdentified;
	SetUniqueIdentityNumV2(other->GetUniqueIdentityNumV2());
	SetWearState(other->GetWearState());
	m_isDamaged = other->m_isDamaged;
	m_refiningLevel = other->GetRefiningLevel();
	m_slotInfo = other->m_slotInfo;
	SetHireExpireDate(other->GetHireExpireDate());
	SetRandomOption(other->m_randomOption);
}
