// CItemScriptEventHandler (base build: CItemScriptEventHandler.obj); ASB5.5 has it as CItemHandler in specialitemmgr.cpp
#include "../shared/AegisChanges.h"
#include "GameNames.h"
#include "ItemScriptEventHandler.h"
#include "ITPMgr.h"
#include "ITP.h"
#include "ITZMsg.h"
#include "CharacterMgr.h"
#include "CMsg.h"
#include "ItemServer/specialitemmgr.h"
#include "Actor.h"
#include "SKcastingTMvar.h"
#include "ScriptFunc.h"
extern int w_cardItem;
extern int w_index;

// OFFSET: 0x00724612
// FUNCTION: fn_20280
CItemScriptEventHandler::~CItemScriptEventHandler()
{
}

// OFFSET: 0x00724958
// FUNCTION: fn_20285
void CItemScriptEventHandler::Set(CSpecialItemMgr* itemMgr, int* param, int charId, int scanItem, unsigned int identity)
{
	m_ptrItemMgr = itemMgr;
	m_pParam = param;
	m_CharId = charId;
	m_nScanItem = scanItem;
	m_Identity = identity;
	Init(charId);
}

// OFFSET: 0x00724679
// FUNCTION: fn_20282
void CItemScriptEventHandler::Free()
{
	g_itemHandlerPool.Free(this);
}

// OFFSET: 0x00724685
// FUNCTION: fn_20283
bool CItemScriptEventHandler::OnFunc(int func, ParmQ& parm, TokenData& ret)
{
	CMsg res;
	switch (func)
	{
	case SF_Summon:
	case SF_CreateItem:
	case SF_LostItem:
	case SF_CreatePackage:
	{
		CITZMsg msg;
		msg.m_command = func;
		msg.m_pad0 = m_nScanItem;
		CCharacterMgr::GetObj()->SendCommand(m_ownerID, &msg);
		return true;
	}
	case SF_GetRefineLevel:
	{
		CMsg req;
		req.SetMsgID(MSG_REQREFINELEVEL);
		req.par1 = parm[0].GetNum();
		if (w_cardItem != 0)
		{
			CITP* itp = g_itpMgr.GetITP((ITEMID)w_cardItem);
			if (itp != NULL)
			{
				unsigned int location = itp->GetLocation(0);
				if (location == LOCATION_HEAD3)
					req.par1 = 11;  // 0x7247f2
				else if (location == LOCATION_HEAD2)
					req.par1 = 10;  // 0x7247e2
				else if (location == LOCATION_HEAD)
					req.par1 = 1;
			}
		}
		CCharacterMgr::GetObj()->GetVar(m_ownerID, &req, &res);
		ret = res.par1;
		return true;
	}
	case SF_AddDamageTM_Prop:
	case SF_SubDamageTM_Prop:
	{
		CITZMsg msg;
		msg.m_command = func;
		msg.m_pad6 = m_nScanItem;
		int count = (int)parm.size();
		if (count > 0)
			msg.m_pad0 = parm[0].GetNum();
		if (count > 1)
			msg.m_statusID = parm[1].GetNum();
		if (count > 2)
			msg.m_amount = parm[2].GetNum();
		if (count > 3)
			msg.m_pad3 = parm[3].GetNum();
		if (count > 4)
			msg.m_pad4 = parm[4].GetNum();
		CCharacterMgr::GetObj()->SendCommand(m_ownerID, &msg);
		return true;
	}
	case SF_GetLocation:
	{
		CITZMsg msg;
		msg.m_command = SF_GetLocation;
		msg.m_pad0 = w_index;
		CCharacterMgr::GetObj()->SendCommand(m_ownerID, &msg);
		ret = msg.m_statusID;
		return true;
	}
	case SF_SetAutoSpell2:
	case SF_SetAutoSpell2_MLEATKED:
	case SF_SetAutoSpell2_MLEATKED_Short:
	case SF_SetAutoSpell2_MLEATKED_Long:
	case SF_SetAutoSpell2_MAGATKED:
	case SF_SetAutoSpell2_MLEATK:
	case SF_SetAutoSpell2_RANGEATK:
	case SF_ResetAutoSpell2:
	case SF_ResetAutoSpell2_MLEATKED:
	case SF_ResetAutoSpell2_MLEATKED_Short:
	case SF_ResetAutoSpell2_MLEATKED_Long:
	case SF_ResetAutoSpell2_MAGATKED:
	case SF_ResetAutoSpell2_MLEATK:
	case SF_ResetAutoSpell2_RANGEATK:
	case SF_PauseAutoSpell2:
	case SF_PauseAutoSpell2_MLEATKED:
	case SF_PauseAutoSpell2_MLEATKED_Short:
	case SF_PauseAutoSpell2_MLEATKED_Long:
	case SF_PauseAutoSpell2_MAGATKED:
	case SF_PauseAutoSpell2_MLEATK:
	case SF_PauseAutoSpell2_RANGEATK:
	case SF_ResumeAutoSpell2:
	case SF_ResumeAutoSpell2_MLEATKED:
	case SF_ResumeAutoSpell2_MLEATKED_Short:
	case SF_ResumeAutoSpell2_MLEATKED_Long:
	case SF_ResumeAutoSpell2_MAGATKED:
	case SF_ResumeAutoSpell2_MLEATK:
	case SF_ResumeAutoSpell2_RANGEATK:
	case SF_SetEquipTempValue:
	case SF_GetEquipTempValue:
	{
		if (func < SF_SetEquipTempValue)  // 0x724884: the identity and the item for these, only the item for 0x319 and 0x31a
		{
			TokenData data;
			data = (int)m_Identity;
			parm.push_back(data);
		}
		{  // 0x7248b5: the item whose script runs
			TokenData data;
			data = m_nScanItem;
			parm.push_back(data);
		}
		return CScriptEventHandler::OnFunc(func, parm, ret);
	}
	default:
		return CScriptEventHandler::OnFunc(func, parm, ret);
	}
}

// FOLDED: fn_01372
void CItemScriptEventHandler::OnError(const char* str)
{
}

// OFFSET: 0x0072493C
// FUNCTION: fn_20284
bool CItemScriptEventHandler::Run(CBinBuf* binBuf, int pos)
{
	if (m_interpreter.Run(binBuf, pos, false))
		return true;
	return false;
}

// folded in the base build, bytes read from its twin
// FOLDED: fn_01372
__declspec(noinline) void CActor::VariableSKcastingTMPropertyAmountAdd(std::tr1::shared_ptr<SKcastingTMvarStuff::CItem>&)
{
}

// FOLDED: fn_01372
__declspec(noinline) void CActor::VariableSKcastingTMPropertyPermillAdd(std::tr1::shared_ptr<SKcastingTMvarStuff::CItem>&)
{
}

// FOLDED: fn_01372
__declspec(noinline) void CActor::VariableSKcastingTMPropertyAmountRemove(const SKcastingTMvarStuff::CIdentity&)
{
}

// FOLDED: fn_01372
__declspec(noinline) void CActor::VariableSKcastingTMPropertyPermillRemove(const SKcastingTMvarStuff::CIdentity&)
{
}

// FOLDED: fn_01372
__declspec(noinline) void CActor::FixedSKcastingTMPropertyAmountAdd(std::tr1::shared_ptr<SKcastingTMvarStuff::CItem>&)
{
}

// FOLDED: fn_01372
__declspec(noinline) void CActor::FixedSKcastingTMPropertyPermillAdd(std::tr1::shared_ptr<SKcastingTMvarStuff::CItem>&)
{
}

// FOLDED: fn_01372
__declspec(noinline) void CActor::FixedSKcastingTMPropertyAmountRemove(const SKcastingTMvarStuff::CIdentity&)
{
}

// FOLDED: fn_01372
__declspec(noinline) void CActor::FixedSKcastingTMPropertyPermillRemove(const SKcastingTMvarStuff::CIdentity&)
{
}

// FOLDED: fn_01372
__declspec(noinline) void CActor::ResetHealthState(short)
{
}

// FOLDED: fn_01372
__declspec(noinline) void CActor::ReduceSPByUseSkill(int)
{
}

// FOLDED: fn_01372
__declspec(noinline) void CActor::ApplyExtraMDEF(int&)
{
}

// FOLDED: fn_01372
__declspec(noinline) void CActor::SetOnShowEFST(int)
{
}

// FOLDED: fn_01372
__declspec(noinline) void CActor::SetOffShowEFST(int)
{
}
