// ASB7 only (AEGIS_ASB7): the bodies of the player, item and state script commands that ASB6 has not. Read from the ASB7
// exe; the address is in front of each function. The function names are ours, made from the commands' names. Included at
// the end of ScriptEventHandlerFunc.cpp.

#include "Achievement/CAchievementMgr.h"
#include "PCItem.h"

extern int w_index;  // specialitemmgr.cpp: the place of the item whose script runs
extern int w_cardSlot;  // and the slot of the card

#pragma pack(push, 1)
struct PACKET_ZC_OPEN_UI_ASB7
{
	short PacketType;  // 0xae2
	unsigned char uiType;
	int data;
};

struct PACKET_ZC_LAPINE_OPEN_ASB7
{
	short PacketType;  // 0xa4e and 0xab4
	int ITID;  // the box item
};

struct PACKET_ZC_CLAIRVOYANCE_ASB7
{
	short PacketType;  // 0xaf5
	bool isOn;
};
#pragma pack(pop)

// OFFSET: 0x006B8904
// FUNCTION: fn_17316
bool CScriptEventHandler::FuncEditAchievement(int in_ID, int in_index, int in_value)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_ownerID, PC_TYPE);
	if (pc != NULL)
		CAchievementMgr::GetObj()->Edit(pc->m_achievementMgr, in_ID, in_index, in_value);
	return true;  // also without a character (0x6b8919)
}

// OFFSET: 0x006BA87B
// FUNCTION: fn_17396
bool CScriptEventHandler::FuncShowAchievement(int in_ID, int in_index, TokenData& ret)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_ownerID, PC_TYPE);
	if (pc != NULL)
		ret = pc->m_achievementMgr.GetCount(in_ID, in_index);
	return true;  // also without a character (0x6ba890)
}

// ASB7 0x6b4bd8: opens one of the client's windows; 1 is the styling shop
// OFFSET: 0x006B4BD8
// FUNCTION: fn_17270
bool CScriptEventHandler::FuncOpenUI(int in_type, int in_data)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_ownerID, PC_TYPE);
	if (pc == NULL)
		return false;
	PACKET_ZC_OPEN_UI_ASB7 packet;
	SecureZeroMemory(&packet, sizeof(packet));
	packet.PacketType = 0xae2;
	packet.uiType = (unsigned char)in_type;
	packet.data = in_data;
	pc->Send(sizeof(packet), (char*)&packet);
	if (in_type == 1)
		pc->m_isStylingShopOpen = true;
	return true;
}

// ASB7 0x6b4b8b: 4 and 5 are the two ways to send the mercenary away
// OFFSET: 0x006B4B8B
// FUNCTION: fn_17269
bool CScriptEventHandler::FuncMercenaryDelete(int in_reason)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_ownerID, PC_TYPE);
	if (pc == NULL || in_reason != 4 && in_reason != 5)
		return false;
	CCharacterMgr::GetObj()->SendMsg(NULL, pc, CM_MERCE_DELETE, pc->m_pcBattle.m_mercenaryID, in_reason, 0, MSGpar::CVar());
	return true;
}

// ASB7 0x6b4c3e
// OFFSET: 0x006B4C3E
// FUNCTION: fn_17271
bool CScriptEventHandler::FuncOpenLapineBox(int in_ITID)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_ownerID, PC_TYPE);
	if (pc == NULL)
		return false;
	PACKET_ZC_LAPINE_OPEN_ASB7 packet;
	packet.PacketType = 0xa4e;
	packet.ITID = in_ITID;
	pc->Send(sizeof(packet), (char*)&packet);
	pc->m_isLapineBoxOpen = true;
	return true;
}

// ASB7 0x6b4c88
// OFFSET: 0x006B4C88
// FUNCTION: fn_17272
bool CScriptEventHandler::FuncOpenLapineUpgradeBox(int in_ITID)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_ownerID, PC_TYPE);
	if (pc == NULL)
		return false;
	PACKET_ZC_LAPINE_OPEN_ASB7 packet;
	packet.PacketType = 0xab4;
	packet.ITID = in_ITID;
	pc->Send(sizeof(packet), (char*)&packet);
	pc->m_isLapineUpgradeOpen = true;
	return true;
}

// ASB7 0x6b9070: the player gets this percentage of the experience that this level needs; at most the player's own level
// OFFSET: 0x006B9070
// FUNCTION: fn_17334
bool CScriptEventHandler::FuncGetExpRatio(int in_level, int in_percent)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_ownerID, PC_TYPE);
	if (pc == NULL)
		return false;
	const PARAMVALUE job = pc->GetParameterValue64(VAR_JOB);
	int level = in_level;
	if (level > pc->GetParameterValue64(VAR_CLEVEL))
		level = (int)pc->GetParameterValue64(VAR_CLEVEL);
	PARAMVALUE exp = g_expParameter.GetNextExp((short)level, (short)job);
	if (0 == exp && (job < 0 || job > 6))
		exp = g_expParameter.GetNextExp((short)level, 0);
	pc->UpdateParameterValue(VAR_EXP, (PARAMVALUE)(in_percent / 100.0 * exp));
	return true;
}

// ASB7 0x6b9d9c: takes off the costume states (wedding, santa, summer and so on) at the next command queue check
// OFFSET: 0x006B9D9C
// FUNCTION: fn_17370
bool CScriptEventHandler::FuncNoCosplay()
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_ownerID, PC_TYPE);
	if (pc == NULL)
		return false;
	pc->InsertCommandNow(72, 0x1000);
	pc->InsertCommandNow(72, 0x40000);
	pc->InsertCommandNow(72, 0x10000);
	pc->InsertCommandNow(72, 0x8000000);
	pc->InsertCommandNow(72, 0x10000000);
	pc->InsertCommandNow(73, 0x358);
	return true;
}

// ASB7 0x6b9e5e: SP for each normal attack that hits the player; negative takes SP
// OFFSET: 0x006B9E5E
// FUNCTION: fn_17372
bool CScriptEventHandler::FuncNormalAtkedAddSP(int in_amount)
{
	CCharacter* pc = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, PC_TYPE);
	if (pc == NULL)
		return false;
	pc->SetEffective(EFST_NORMAL_ATKED_SP, 9999, 1, in_amount, 0, 0);
	return true;
}

// ASB7 0x6b9e0f: 0 takes the effect off again
// OFFSET: 0x006B9E0F
// FUNCTION: fn_17371
bool CScriptEventHandler::FuncNoMadogearFuel(int in_isOn)
{
	CCharacter* pc = CCharacterMgr::GetObj()->FindCharacter(m_ownerID, PC_TYPE);
	if (pc == NULL)
		return false;
	const int count = (int)pc->GetInstantVar(CInstantVar::NO_MADOGEARFUEL_CNT);
	pc->SetInstantVar(CInstantVar::NO_MADOGEARFUEL_CNT, count + (in_isOn == 0 ? -1 : 1));
	return true;
}

// ASB7 0x6b8286: the player sees hidden ones while at least one item gives the effect; the client is told of the changes
// OFFSET: 0x006B8286
// FUNCTION: fn_17294
bool CScriptEventHandler::FuncClairvoyance(int in_isOn)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_ownerID, PC_TYPE);
	if (pc == NULL)
		return false;
	if (in_isOn > 0)
	{
		const int old = pc->m_fvars_Clairvoyance();
		pc->m_fvars_Clairvoyance.Set(1);
		if (old == 0)
		{
			PACKET_ZC_CLAIRVOYANCE_ASB7 packet;
			packet.PacketType = 0xaf5;
			packet.isOn = true;
			pc->Send(sizeof(packet), (char*)&packet);
		}
	}
	else
	{
		pc->m_fvars_Clairvoyance.Set(-1);
		if (pc->m_fvars_Clairvoyance() == 0)
		{
			PACKET_ZC_CLAIRVOYANCE_ASB7 packet;
			packet.PacketType = 0xaf5;
			packet.isOn = false;
			pc->Send(sizeof(packet), (char*)&packet);
		}
	}
	return true;
}

// ASB7 0x6b9145
// OFFSET: 0x006B9145
// FUNCTION: fn_17335
bool CScriptEventHandler::FuncGetItemClass(int in_ITID, TokenData& out_ret)
{
	CITP* itp = g_itpMgr.GetITP(in_ITID);
	out_ret = itp != NULL ? itp->GetClass() : 0;
	return true;
}

// ASB7 0x6ba67e: a value that the item's script keeps with the worn item (by card slot) or with its combination
// OFFSET: 0x006BA67E
// FUNCTION: fn_17387
bool CScriptEventHandler::FuncSetEquipTempValue(int in_Key, int in_Value, int in_ITID)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_ownerID, PC_TYPE);
	if (pc != NULL)
		pc->m_pcItem.SetScriptValue(in_ITID, w_index,
			((unsigned short)w_cardSlot << 16) | (unsigned short)in_Key, in_Value);
	return true;
}

// ASB7 0x6b8f12
// OFFSET: 0x006B8F12
// FUNCTION: fn_17331
bool CScriptEventHandler::FuncGetEquipTempValue(int in_Key, int in_ITID, TokenData& out_ret)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_ownerID, PC_TYPE);
	if (pc != NULL)
		out_ret.Set(pc->m_pcItem.GetScriptValue(in_ITID, w_index,
			((unsigned short)w_cardSlot << 16) | (unsigned short)in_Key));
	return true;
}

// commands that do nothing in this build
// FOLDED: fn_01349
void CScriptEventHandler::FuncSetLevelGapHandicapTolerance(int, int)
{
}

// FOLDED: fn_01372
void CScriptEventHandler::FuncResetLevelGapHandicapTolerance(int)
{
}

// FOLDED: fn_00123
bool CScriptEventHandler::FuncAddMagicPenetration(int)
{
	return true;
}

// FOLDED: fn_00123
bool CScriptEventHandler::FuncAddPhysicalPenetration(int)
{
	return true;
}

// FOLDED: fn_17367
bool CScriptEventHandler::FuncMoveNPCto(int, int)
{
	return true;
}

// IsPremium; without the player the result stays as it is
// OFFSET: 0x006B95E2
// FUNCTION: fn_17351
bool CScriptEventHandler::FuncIsPremium(TokenData& out_ret)
{
	CPC* pc = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(m_ownerID, 0));
	if (pc != NULL)
		out_ret = pc->m_PersonalInfo.PremiumType2;
	return true;
}

// JPN_GetPCBangGRADE: always 0
// OFFSET: 0x006B9686
// FUNCTION: fn_17354
bool CScriptEventHandler::FuncGetPCBangGRADE(TokenData& out_ret)
{
	out_ret = 0;
	return true;
}

// the warp list commands do nothing in this build
// FOLDED: fn_00123
bool CScriptEventHandler::FuncAddWarpList(int)
{
	return true;
}

// FOLDED: fn_00123
bool CScriptEventHandler::FuncDelWarpList(int)
{
	return true;
}

// FOLDED: fn_00608
bool CScriptEventHandler::FuncGetWarpListStr()
{
	return true;
}

// OFFSET: 0x006B92A8
// FUNCTION: fn_17340
bool CScriptEventHandler::FuncGetWarpListChk(int, TokenData& out_ret)
{
	out_ret.Set(0);
	return true;
}

// ASB7 0x6b924b: the number of random options up to the last one in use
// OFFSET: 0x006B924B
// FUNCTION: fn_17339
bool CScriptEventHandler::FuncGetRandomOptCnt(int in_EquipType, TokenData& out_ret)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(m_ownerID, PC_TYPE);
	if (pc == NULL)
		return false;
	IVItEquipItem* item = pc->m_pcitemInventoryMgr.GetEquipedItem(GetEquipLocation(in_EquipType));
	if (item == NULL)
		return false;
	out_ret.SetType(0);
	out_ret.Set((int)item->GetRandomOptionCount());
	return true;
}
