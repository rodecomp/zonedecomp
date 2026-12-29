// CScriptEventHandler (base build: ScriptEventHandler.obj): the zone's script runner. Init/Proc/Suspend/Exit drive a
// script; OnMsg answers the dialog and menu messages the player's client sends; OnFunc dispatches the script
// functions (item scripts, below 0x2cc) to the Func* of ScriptEventHandlerFunc.obj (no source: stand-ins in
#define _USE_32BIT_TIME_T  // time_t as the zone has it
#include "AegisBuilds.h"
#include "GameNames.h"
#include <winsock2.h>
#include <windows.h>
#include <stdio.h>
#include <stdarg.h>
#include <time.h>
#include <string>
#include <map>
#include "ScriptEventHandler.h"
#include "CharacterMgr.h"
#include "CMsg.h"
#include "ITZMsg.h"
#include "ZoneEnums.h"
#include "PC.h"
#include "SectionLog.h"
#include "AegisChanges.h"
#include "ScriptFunc.h"
extern int g_EventLog;
extern int g_wrIteNpcEventLog;
extern std::map<int, int> g_mapBabyJob2Normal;

#define NUM(i) parm[i].GetNum()
#define STR(i) parm[i].GetStr()
#define CHECK(n) if (!CheckFixedVarNum(parm, n)) return false

// OFFSET: 0x006B4984
// FUNCTION: fn_17260
CScriptEventHandler::CScriptEventHandler()
{
	Init(0);
	m_interpreter.RegisterHandler(this);
}

// OFFSET: 0x006B4DCA
// FUNCTION: fn_17274
void CScriptEventHandler::Init(int ownerID)
{
	m_ownerID = ownerID;
	m_isQuit = false;
	m_suspendType = -1;
	m_suspendTime = 0;
	m_nParamSize = 0;
	return;
	m_isQuit = false;
	m_suspendTime = 0;
	m_nParamSize = 0;
}

// OFFSET: 0x006B4B23
// FUNCTION: fn_17267
void CScriptEventHandler::Free()
{
	delete this;
}

// empty in the base build (ICF folds it with the other empty one-parameter virtuals, CItemScriptEventHandler::OnError's
// copy at 0x5d4907)
// FOLDED: fn_01372
void CScriptEventHandler::OnError(const char* str)
{
}

// `return true` in the base build (folded with ESTATE::ResetCheckup at 0x53ed58)
// FOLDED: fn_01996
bool CScriptEventHandler::FuncGetPremiumCampaignGrade(int id, TokenData& ret, int grade)
{
	return true;
}

void CScriptEventHandler::EventLog(char* format, ...)
{
	char buf[1024];
	if (g_EventLog != 0)
	{
		va_list args;
		va_start(args, format);
		vsprintf(buf, format, args);
		va_end(args);
		if (g_wrIteNpcEventLog == 1)
			CNpcEventLog::GetObj()->Log("ScriptEventHandler.cpp", 46, "%s", buf);
	}
}
#define EventLog(...) ((void)0)  // none of this file's log texts are in ASB7's exe

// OFFSET: 0x006B7C90
// FUNCTION: fn_17279
unsigned int CScriptEventHandler::Proc(bool quit)
{
	int count = 0;
	while (m_isQuit != true)
	{
		if (m_suspendType != -1)
		{
			if (m_suspendTime < (int)time(NULL))
			{
				Exit();
				return 0;
			}
			return 1;
		}
		if (!quit && count == 50)
			return 2;
		if (!m_interpreter.Proc())
			return 0;
		count++;
	}
	return 0;
}

// OFFSET: 0x006B4AE9
// FUNCTION: fn_17266
void CScriptEventHandler::Exit()
{
	switch (m_suspendType)
	{
	case 0xbd:
	case 0xc3:
	case 0xc4:
	case 0xfc:
	case 0x2ca:
		FuncCloseDialog(0);
		break;
	}
	m_suspendType = -1;
	m_isQuit = true;
}

// OFFSET: 0x006B73C2
// FUNCTION: fn_17277
void CScriptEventHandler::OnMsg(unsigned long msg, PARAMVALUE par1, PARAMVALUE par2, PARAMVALUE par3)
{
	switch (msg)
	{
	case CM_WAIT_DIALOG:
	case CM_WAIT_DIALOG2:
		CheckSuspendType(0xc3);
		break;
	case CM_CLOSE_DIALOG:
		CheckSuspendType(0xc4);
		break;
	case CM_MENU_LIST:
		if (CheckSuspendType(0xbd))
		{
			if (par1 == 0xff)
			{
				Exit();
			}
			else if (!(par1 <= m_nParamSize && par1 > 0))
			{
				Exit();
				BanPlayer();
			}
			else
			{
				std::string key("$case");
				m_varMap->data[std::move(key)] = par1;
			}
		}
		break;
	case CM_INPUT_EDITDLGSTR:
		if (CheckSuspendType(0x110))
			m_inputstr.assign((const char*)(int)par1);
		break;
	case CM_PROGRESSBAR:
		CheckSuspendType(0x1ff);
		break;
	case CM_CLEAR_DIALOG:
		CheckSuspendType(0x28c);
		break;
	}
}

// OFFSET: 0x006B4AC0
// FUNCTION: fn_17265
bool CScriptEventHandler::CheckSuspendType(int type)
{
	if (type != m_suspendType)
	{
		Exit();
		BanPlayer();
		return false;
	}
	m_suspendType = -1;
	return true;
}

// OFFSET: 0x006B7CEE
// FUNCTION: fn_17280
void CScriptEventHandler::Suspend(int type, int seconds)
{
	m_suspendType = type;
	m_suspendTime = (int)time(NULL) + seconds;
}

// OFFSET: 0x006B4DE6
// FUNCTION: fn_17275
bool CScriptEventHandler::OnFunc(int func, ParmQ& parm, TokenData& ret)
{
	switch (func)
	{
	case SF_return:
		break;
	case SF_rand:
		CHECK(2);
		return FuncRand(parm[0], parm[1], ret);
	case SF_IsPcCafe:
		return FuncIsPcCafe(ret);
	case SF_AddexpTime:
		CHECK(2);
		CCharacterMgr::GetObj()->SendMsg(NULL, m_ownerID, CM_SETEFFECTIVE, EFST_CASH_PLUSEXP, NUM(1) * 60000, NUM(0),
			MSGpar::CVar());
		return true;
	case SF_SubexpTime:
		CHECK(1);
		CCharacterMgr::GetObj()->SendMsg(NULL, m_ownerID, CM_SETEFFECTIVE, EFST_CASH_DEATHPENALTY, NUM(0) * 60000, 1,
			MSGpar::CVar());
		return true;
	case SF_AddReceiveItem:
		CHECK(2);
		CCharacterMgr::GetObj()->SendMsg(NULL, m_ownerID, CM_SETEFFECTIVE, EFST_CASH_RECEIVEITEM, NUM(1) * 60000,
			NUM(0), MSGpar::CVar());
		return true;
	case SF_GetAdvEquipIsSuccessRefinery:
		CHECK(1);
		return FuncGetEquipIsSuccessRefinery(parm[0], ret, true);
	case SF_putboss:
	{
		CHECK(10);
		bool flag = false;
		if (parm.size() > 10 && NUM(10) > 0)
			flag = true;
		return FuncPutMob(STR(0), parm[1], parm[2], parm[3], parm[4], parm[5], parm[6], parm[7], parm[8], parm[9], NULL, true,
			flag);
	}
	case SF_ReadBook:
		CHECK(2);
		return FuncReadBook(parm[0], parm[1]);
	case SF_GetAdvEquipPercentRefinery:
		return FuncGetEquipPercentRefinery(parm[0], ret, true);
	case SF_GetWeaponClass:
		return FuncGetWeaponClass(parm[0], ret);
	case SF_GetEquipSlotAmount:
		return FuncGetEquipSlotAmount(parm[0], ret);
	case SF_SetBuff:
	{
		CHECK(3);
		const char* efst = STR(0);
		int time = parm[1];
		int par1 = parm[2];
		int par2 = parm.size() > 3 ? parm[3] : 0;
		int par3 = parm.size() > 4 ? parm[4] : 0;
		return FuncSetBuff(efst, time, par1, par2, par3);
	}
	case SF_GetBuffValue:
		return FuncGetBuffValue(STR(0), ret);
	case SF_LoudSpeaker:
		CHECK(6);
		return FuncLoudSpeaker(STR(0), NUM(1), NUM(2), NUM(3), NUM(4), STR(5));
	case SF_SetTargetAttacked_Buff:
	case SF_ResetTargetAttacked_Buff:
		return FuncTargetAttackedBuff(func, NUM(0), NUM(1), STR(2), NUM(3), NUM(4));
	case SF_GetMapName:
		return FuncGetMapName(ret);
	case SF_IsPremiumPcCafe:
		return FuncIsPremiumPcCafe(ret);
	case SF_GetPetRelationship:
		return FuncGetPetRelationship(ret);
	case SF_IsEffectStatus:
		return FuncIsEffectStatus(parm[0], ret);
	case SF_GetExdEquipIsSuccessRefinery:
		return FuncGetExdEquipIsSuccessRefinery(parm[0], false, ret);
	case SF_GetExdAdvEquipIsSuccessRefinery:
		return FuncGetExdEquipIsSuccessRefinery(parm[0], true, ret);
	case SF_DownRefItem:
		return FuncDownRefItem(parm[0], 3);
	case SF_DownAdvRefItem:
		return FuncDownRefItem(parm[0], 1);
	case SF_SuccessRandomRefItem:
		return FuncSuccessRandomRefItem(parm[0], parm[1], parm[2], false, ret);
	case SF_SuccessRandomAdvRefItem:
		return FuncSuccessRandomRefItem(parm[0], parm[1], parm[2], true, ret);
	case SF_SetEffect:
		CHECK(2);
		return FuncSetEffect(parm[0], parm[1]);
	case SF_ResetEffect:
		CHECK(1);
		return FuncReSetEffect(STR(0));
	case SF_OpenSearchStoreInfo:
		return FuncOpenSearchStorInfo(parm[0], parm[1]);
	case SF_SetReadyMutationHomun:
		return FuncSetReadyMutationHomun(ret);
	case SF_MutationHomun:
		CHECK(1);
		return FuncMutationHomon(NUM(0), ret);
	case SF_CheckHomunLevel:
		return FuncCheckHomunLevel(ret);
	case SF_CheckHomunMutation:
		return FuncCheckHomunMutation(ret);
	case SF_CheckHomunCall:
		return FuncCheckHomunCall(ret);
	case SF_ResetBuff:
		return FuncResetBuff(STR(0));
	case SF_AddState_EFSTATK:
		CHECK(5);
		return FuncAddStateEfstATK(parm[0], parm[1], parm[2], parm[3], parm[4]);
	case SF_SubState_EFSTATK:
		CHECK(4);
		return FuncAddStateEfstATK(parm[0], parm[1], -NUM(2), parm[3], 0);
	case SF_AddHandicapState_Race:
		CHECK(4);
		return FuncAddHandicapState_Race(parm[0], parm[1], NUM(2), parm[3]);  // 0x6b57ef: ASB7 keeps the result
	case SF_SubHandicapState_Race:
		CHECK(4);
		return FuncAddHandicapState_Race(parm[0], parm[1], -NUM(2), parm[3]);
	case SF_SetNumDEF_Race:
		CHECK(4);
		return FuncSetNumDef_Race(parm[0], parm[1], parm[2], parm[3]);
	case SF_ResetNumDEF_Race:
		CHECK(4);
		return FuncSetNumDef_Race(parm[0], parm[1], parm[2], -NUM(3));
	case SF_SetNumMDEF_Race:
		CHECK(4);
		return FuncSetNumMDef_Race(parm[0], parm[1], parm[2], parm[3]);
	case SF_ResetNumMDEF_Race:
		CHECK(4);
		return FuncSetNumMDef_Race(parm[0], parm[1], parm[2], -NUM(3));
	case SF_SetPerDEF_Self:
		CHECK(2);
		return FuncSetPerDef_Self(parm[0], parm[1]);
	case SF_SetPerMDEF_Self:
		CHECK(2);
		return FuncSetPerMDef_Self(parm[0], parm[1]);
	case SF_SetMHPPerDamage_Race:
		CHECK(2);
		return FuncSetMHPPerDamage_Race(parm[0], parm[1]);
	case SF_ReSetMHPPerDamage_Race:
		CHECK(2);
		return FuncSetMHPPerDamage_Race(parm[0], -NUM(1));
	case SF_SetMSPPerDamage_Race:
		CHECK(2);
		return FuncSetMSPPerDamage_Race(parm[0], parm[1]);
	case SF_ReSetMSPPerDamage_Race:
		CHECK(2);
		return FuncSetMSPPerDamage_Race(parm[0], -NUM(1));
	case SF_StartCollection:
		CHECK(1);
		return FuncStartCollection(parm[0]);
	case SF_Montransform:
		CHECK(4);  // 0x62e6ef: a fourth argument, the state's value (0 counts as 1)
		return FuncMontransform(parm[0], parm[1], parm[2], 0 == NUM(3) ? 1 : (int)NUM(3));
	case SF_DeleteAllBodyItem:
		return FuncDeleteAllBodyItem();
	case SF_IncGlobalVar:
		CHECK(2);
		return FuncIncGlobalVar(STR(0), parm[1]);
	case SF_DecGlobalVar:
		CHECK(2);
		return FuncDecGlobalVar(STR(0), parm[1]);
	case SF_GetAgitInvestMsg:
		return FuncGetAgitInvestMsg(ret);
	case SF_GetAgitEconomy:
		CHECK(1);
		return FuncGetAgitEconomy(STR(0), ret);
	case SF_IncAgitEconomy:
		CHECK(2);
		return FuncIncAgitEconomy(STR(0), parm[1]);
	case SF_DecAgitEconomy:
		CHECK(2);
		return FuncDecAgitEconomy(STR(0), parm[1]);
	case SF_EQ_Make:
		CHECK(5);
		return FuncEQMake(STR(0), parm[1], parm[2], parm[3], parm[4]);
	case SF_EQ_CheckUser:
		CHECK(2);
		return FuncEQCheckUser(STR(0), parm[1], ret);
	case SF_EQ_NotifyAdmission:
		CHECK(1);
		return FuncEQNotifyAdmission(STR(0));
	case SF_EQ_IsReady:
		CHECK(1);
		return FuncEQIsReady(STR(0), ret);
	case SF_EQ_MoveToRoom:
		CHECK(4);
		return FuncEQMoveToRoom(STR(0), STR(1), parm[2], parm[3]);
	case SF_EQ_ReturnToPreSpace:
		CHECK(1);
		return FuncEQReturnToPreSpace(STR(0));
	case SF_EQ_MoveToLobby:
		CHECK(3);
		return FuncEQMoveToLobby(STR(0), STR(1), parm[2], ret);
	case SF_Lobby_Make:
		CHECK(1);
		return FuncLobbyMake(STR(0));
	case SF_Lobby_UserCount:
		CHECK(1);
		return FuncLobbyUserCount(STR(0), ret);
	case SF_Lobby_NotifyAdmission:
		CHECK(4);
		return FuncLobbyNotifyAdmission(STR(0), STR(1), parm[2], parm[3]);
	case SF_Lobby_IsReady:
		CHECK(2);
		return FuncLobbyIsReady(STR(0), parm[1], ret);
	case SF_Lobby_MoveToRoom:
		CHECK(4);
		return FuncLobbyMoveToRoom(STR(0), STR(1), parm[2], parm[3]);
	case SF_Lobby_ReturnToPreSpace:
		CHECK(1);
		return FuncLobbyReturnToPreSpace(STR(0));
	case SF_Lobby_Init:
		CHECK(1);
		return FuncLobbyInit(STR(0));
	case SF_Active_Montransform:
		CHECK(1);
		return FuncActiveMontransform(parm[0]);
	case SF_DeActive_Montransform:
		CHECK(1);
		return FuncDeActiveMontransform(parm[0]);
	case SF_CheckJobGroup:
		CHECK(1);
		return FuncCheckJobGroup(parm[0], ret);
	case SF_GetBaseJob:
		return FuncGetBaseJob(ret);
	case SF_GetCategoryJob:
		CHECK(1);
		return FuncGetCategoryJob(parm[0], ret);
	case SF_EQ_JobControl:
		CHECK(2);
		return FuncEQJobControl(STR(0), parm[1]);
	case SF_Lobby_CampCode:
		CHECK(4);
		return FuncLobbyCampCode(STR(0), STR(1), parm[2], parm[3]);
	case SF_InsertAliveMember:
		return FuncInsertAliveMember();
	case SF_EQ_UserInfo_Init:
		return FuncEQUserInfoInit();
	case SF_IsLowLevelSiegeJob:
		return FuncIsLowLevelSiegeJob(ret);
	case SF_ResetBuffLowLevelSiege:
		return FuncResetBuffLowLevelSiege();
	case SF_EQ_MoveToLobbyJobMatching:
		CHECK(3);
		return FuncEQMoveToLobbyJobMatching(STR(0), STR(1), STR(2), ret);
	case SF_GetYear:
		return FuncGetYear(ret);
	case SF_GetMonth:
		return FuncGetMonth(ret);
	case SF_GetDay:
		return FuncGetDay(ret);
	case SF_GetWeekDay:
		return FuncGetWeekDay(ret);
	case SF_MergeItem:
		return FuncMergeItem();
	case SF_store_readonly:  // the same, but the player can only take items out
		CHECK(2);
		return FuncStoreV2(parm[0], STR(1), true);
	case SF_store_V2:
		CHECK(2);
		return FuncStoreV2(parm[0], STR(1), false);
	case SF_WorldStore:
		CHECK(2);
		return FuncWorldStore(NUM(0), STR(1));
	case SF_CheckJobGroup2:
		return FuncGetJobKind(ret);
	case SF_OpenGuildStorage:
		return FuncOpenGuildStorage();
	case SF_OpenGuildStorageLog:
		return FuncOpenGuildStorageLog();
	case SF_IsPremium:  // IsPremium, 0x6b95e2; without the player the result stays as it is
		return FuncIsPremium(ret);
	case SF_callDynamicNPC:  // CallDynamicNPC, for items too (0x6b64c1)
		CHECK(1);
		return FuncCallDynamicNPC(STR(0));
	case SF_EditAchievement:
		CHECK(3);
		return FuncEditAchievement(parm[0], parm[1], parm[2]);
	case SF_ShowAchievement:
		CHECK(2);
		return FuncShowAchievement(parm[0], parm[1], ret);
	case SF_homun_relationship_add:
		CHECK(2);
		return FuncHomunRelationshipAdd(parm[0], parm[1]);
	case SF_OpenUI:  // the exe hands the second argument on only when there are three
		CHECK(1);
		return FuncOpenUI(parm[0], (int)parm.size() - 1 > 1 ? parm[1] : 0);
	case SF_Mercenary_Delete:
		CHECK(1);
		return FuncMercenaryDelete(NUM(0));
	case SF_UI_Open_LapineDdukddakBox:
		CHECK(1);
		return FuncOpenLapineBox(NUM(0));
	case SF_UI_Open_LapineUpgradeBox:
		CHECK(1);
		return FuncOpenLapineUpgradeBox(NUM(0));
	case SF_JPN_GetPCBangGRADE:  // JPN_GetPCBangGRADE: always 0
		CHECK(0);
		return FuncGetPCBangGRADE(ret);
	case SF_SetPeriodBuff:  // SetPeriodBuff: SetBuff with the time in seconds
	{
		CHECK(3);
		const char* efst = STR(0);
		int time = (int)NUM(1) * 1000;
		int par1 = parm[2];
		int par2 = parm.size() > 3 ? parm[3] : 0;
		int par3 = parm.size() > 4 ? parm[4] : 0;
		return FuncSetBuff(efst, time, par1, par2, par3);
	}

	case SF_AddWarpList:
		CHECK(1);
		return FuncAddWarpList(NUM(0));
	case SF_DelWarpList:
		CHECK(1);
		return FuncDelWarpList(NUM(0));
	case SF_GetWarpListStr:
		return FuncGetWarpListStr();
	case SF_GetWarpListChk:
		CHECK(1);
		return FuncGetWarpListChk(parm[0], ret);
	case SF_SetWarpList:
		CHECK(4);
		return FuncSetWarpList(NUM(0), STR(1), NUM(2), NUM(3));
	case SF_GetRandomOptCnt:
		CHECK(1);
		return FuncGetRandomOptCnt(parm[0], ret);
	case SF_BroadcastServerExceptDead:
		CHECK(6);
		return FuncBroadcastExceptDead(STR(0), NUM(1), NUM(2), NUM(3), NUM(4), STR(5));
	case SF_AccountValueSync:
	case SF_AccountValueGet:
	case SF_AccountValueSet:
		break;
	default:
	{
		int result = OnNpcFunc(func, parm, ret);
		if (1 == result)
		return true;
		if (2 == result)
		{
			if (1 == OnItemFunc(func, parm, ret))
		return true;
		}
		break;
	}
	}
	return false;
}

// OFFSET: 0x006B6BD6
// FUNCTION: fn_17276
short CScriptEventHandler::OnItemFunc(int func, ParmQ& parm, TokenData& ret)
{
	CITZMsg msg;
	CMsg req;
	CMsg res;
	switch (func)
	{
	case SF_GetMercenaryTotalSummonNum:
	case SF_GetMercenaryFaith:
	{
		req.SetMsgID(func);
		req.par1 = parm[0].GetNum();
		CCharacterMgr::GetObj()->GetVarFromPC(m_ownerID, &req, &res);
		ret = res.par1;
		return 1;
	}
	case SF_get:
	{
		req.SetMsgID(MSG_REQVAR);  // GetVar's parameter branch
		req.par1 = parm[0].GetNum();
		CCharacterMgr::GetObj()->GetVar(m_ownerID, &req, &res);
		ret = res.par1;
		if (req.par1 == 0x13)
		{
			if (g_mapBabyJob2Normal.find(ret.GetNum()) != g_mapBabyJob2Normal.end())
				ret = g_mapBabyJob2Normal[ret.GetNum()];
		}
		return 1;
	}
	case SF_GetSkillLevel:
	{
		req.SetMsgID(func);
		req.par1 = parm[0].GetNum();
		CCharacterMgr::GetObj()->GetVarFromPC(m_ownerID, &req, &res);
		ret = res.par1;
		return 1;
	}
	case SF_GetPureJob:
	{
		req.SetMsgID(func);
		CCharacterMgr::GetObj()->GetVarFromPC(m_ownerID, &req, &res);
		ret = res.par1;
		return 1;
	}
	case SF_GetActivated_Skill:
		return (unsigned char)FuncGetActivatedSkill(ret);
	case SF_GetDeactivated_Skill:
		return (unsigned char)FuncGetDeactivatedSkill(ret);
	case SF_IsSuccessRuneUse:
		return (unsigned char)FuncIsSuccessRuneUse(NUM(0), ret);
	case SF_CallFalcon:
		return FuncCallFalcon();
	case SF_EQUIPMENT_EFFECT:
		if (!CheckFixedVarNum(parm, 3))
			return 0;
		return FuncEquipmentEffect(NUM(0), NUM(1), NUM(2));
	case SF_SetLevelGapHandicapTolerance:  // ASB6 reads the arguments and does nothing
		FuncSetLevelGapHandicapTolerance(NUM(0), NUM(1));
		return 1;
	case SF_ResetLevelGapHandicapTolerance:
		FuncResetLevelGapHandicapTolerance(NUM(0));
		return 1;
	case SF_dressroom_open:
		FuncDressRoomOpen(NUM(0));
		return 1;
	case SF_NormalAtkedAddSP:
		if (!CheckFixedVarNum(parm, 1))
			return 0;
		return FuncNormalAtkedAddSP(NUM(0));
	case SF_NormalAtkedSubSP:
		if (!CheckFixedVarNum(parm, 1))
			return 0;
		return FuncNormalAtkedAddSP(-NUM(0));
	case SF_NoMadogearfuel:
		return FuncNoMadogearFuel(NUM(0));
	case SF_SetEquipTempValue:
		if (!CheckFixedVarNum(parm, 3))
			return 0;
		return FuncSetEquipTempValue(parm[0], parm[1], parm[2]);
	case SF_GetEquipTempValue:
		if (!CheckFixedVarNum(parm, 2))
			return 0;
		return FuncGetEquipTempValue(parm[0], parm[1], ret);
	case SF_Clairvoyance:
		if (!CheckFixedVarNum(parm, 1))
			return 0;
		return FuncClairvoyance(NUM(0));
	case SF_GetItemClass:
		if (!CheckFixedVarNum(parm, 1))
			return 0;
		return FuncGetItemClass(NUM(0), ret);
	case SF_inc: case SF_dec: case SF_EnableSkill: case SF_DisableSkill: case SF_Skill:
	case SF_HealHP: case SF_HealSP: case SF_HealAll: case SF_Condition: case SF_Cure: case SF_AddExtParam: case SF_SubExtParam: case SF_SetMakableWpnItemList: case SF_SetMakableMtlItemList: case SF_RaceAddDamage:
	case SF_RaceSubDamage: case SF_AddAttrTolerace: case SF_SubAttrTolerace: case SF_AddRaceTolerace: case SF_SubRaceTolerace: case SF_AddDamage_Property: case SF_SubDamage_Property: case SF_AddDamage_Size: case SF_SubDamage_Size: case SF_AddDamage_Name:
	case SF_SubDamage_Name: case SF_AddDamage_SKID: case SF_SubDamage_SKID: case SF_AddDamage_CRI: case SF_SubDamage_CRI: case SF_AddState_MLEATK: case SF_SubState_MLEATK: case SF_AddState_MLEAttacked: case SF_SubState_MLEAttacked: case SF_AddHealPercent_ITEM:
	case SF_SubHealPercent_ITEM: case SF_AddHealAmount_Kill: case SF_SubHealAmount_Kill: case SF_IndestructibleArmor: case SF_IndestructibleWeapon: case SF_AddStateTolerace: case SF_SubStateTolerace: case SF_BodyAttribute: case SF_SubRangeAttackDamage: case SF_AddRangeAttackDamage:
	case SF_NoDispell: case SF_AddHPdrain: case SF_SubHPdrain: case SF_Magicimmune: case SF_NoJamstone: case SF_AddSPdrain: case SF_SubSPdrain: case SF_AddMeleeAttackReflect: case SF_SubMeleeAttackReflect: case SF_PerfectDamage:
	case SF_Reincarnation: case SF_SubSpellCastTime: case SF_AddSpellCastTime: case SF_SplashAttack: case SF_SubSPconsumption: case SF_AddSPconsumption: case SF_StartCapture: case SF_Incubation: case SF_AddAtk_DamageWeapon: case SF_SubAtk_DamageWeapon:
	case SF_AddAtk_DamageArmor: case SF_SubAtk_DamageArmor: case SF_AddReceiveItem_Race: case SF_SubReceiveItem_Race: case SF_SetIgnoreDEFRace: case SF_ResetIgnoreDEFRace: case SF_SetIgnoreDEFClass: case SF_ResetIgnoreDEFClass: case SF_SetDisappearHPAmount: case SF_ResetDisappearHPAmount:
	case SF_SetDisappearSPAmount: case SF_ResetDisappearSPAmount: case SF_SetAutoSpell: case SF_AddAtk_ComaRace: case SF_SubAtk_ComaRace: case SF_AddAtk_Coma: case SF_SubAtk_Coma: case SF_SubSPAmount_Action: case SF_AddSPAmount_Action: case SF_SubSPAmount_Attack:
	case SF_AddSPAmount_Attack: case SF_AddSPAmount_AtkRace: case SF_SubSPAmount_AtkRace: case SF_AddDestroySP_Attack: case SF_SubDestroySP_Attack: case SF_AddSPAmount_KillRace: case SF_SubSPAmount_KillRace: case SF_AddEXPPercent_KillRace: case SF_SubEXPPercent_KillRace: case SF_ClassAddDamage:
	case SF_ClassSubDamage: case SF_RaceAddDamageSelf: case SF_RaceSubDamageSelf: case SF_SetInvestigate: case SF_ResetInvestigate: case SF_ModifyDEF_Fraction: case SF_AddGuideAttack: case SF_SubGuideAttack: case SF_AddChangeMonster: case SF_SubChangeMonster:
	case SF_AddCRIPercent_Race: case SF_SubCRIPercent_Race: case SF_SetPushingSkill: case SF_ResetPushingSkill: case SF_GetZeny_Range: case SF_MulticastEffect: case SF_SetExtParamTime:
	case SF_SetReceiveZENY_Kill: case SF_AddCRI_RANGEATK: case SF_SubCRI_RANGEATK: case SF_AddState_RANGEATK: case SF_SubState_RANGEATK: case SF_AddGuildEXP: case SF_SetReceiveItem_Group: case SF_AddReflectMagic: case SF_SubReflectMagic: case SF_ItemCreate:
	case SF_AddGetItem_Kill: case SF_SubGetItem_Kill: case SF_AddParameterValue: case SF_EvolutionHomun: case SF_AddParamTime: case SF_Cooking: case SF_SummonNPC:
	case SF_Partycall: case SF_UseBossPerception: case SF_SkillToMe: case SF_WeaponProperty: case SF_Mercenary_Summon: case SF_Mercenary_HealHP: case SF_Mercenary_HealSP: case SF_SubMercenaryFaith: case SF_AddMercenaryFaith:
	case SF_Mercenary_Condition: case SF_AddNeverknockback: case SF_SubNeverknockback: case SF_AddHealValue: case SF_SubHealValue:
	case SF_AddHPAmount_MAGKill: case SF_SubHPAmount_MAGKill: case SF_AddSPAmount_MAGKill: case SF_SubSPAmount_MAGKill: case SF_AddSpellDelay: case SF_SubSpellDelay: case SF_AddSpecificSpellCastTime: case SF_SubSpecificSpellCastTime: case SF_AddMdamage_Race:
	case SF_SubMdamage_Race: case SF_AddMdamage_Class: case SF_SubMdamage_Class: case SF_SetIgnoreMdefRace: case SF_ResetIgnoreMdefRace: case SF_SetIgnoreMdefClass: case SF_ResetIgnoreMdefClass: case SF_SetHPAmountTime: case SF_ResetHPAmountTime:
	case SF_SetSPAmountTime: case SF_ResetSPAmountTime: case SF_SetIgnoreDefRace_Percent: case SF_ResetIgnoreDefRace_Percent: case SF_SetIgnoreDefClass_Percent: case SF_ResetIgnoreDefClass_Percent:
	case SF_SetAutoWeapon: case SF_ResetAutoWeapon: case SF_SetAutoMweapon: case SF_ResetAutoMweapon: case SF_SetAutoAttacked: case SF_ResetAutoAttacked: case SF_SetAutoMAttacked: case SF_ResetAutoMAttacked: case SF_ResetReceiveItem_Group:
	case SF_AddHealModifyPercent: case SF_SubHealModifyPercent: case SF_SetHPPercentTime: case SF_ResetHPPercentTime: case SF_SetSPPercentTime: case SF_ResetSPPercentTime:
	case SF_AddState_MATK: case SF_SubState_MATK: case SF_AddState_MAttacked: case SF_SubState_MAttacked: case SF_AddHPDrain_100: case SF_SubHPDrain_100: case SF_AddReceiveItem_Equip: case SF_SubReceiveItem_Equip: case SF_AddOnlyJobExpTime:
	case SF_SetSkillAutoSpell: case SF_ResetSkillAutoSpell: case SF_SetSkillActivate: case SF_ResetSkillActivate: case SF_AddState_SKID: case SF_SubState_SKID: case SF_SetAutoSpellMagic: case SF_ResetAutoSpellMagic:
	case SF_SetMakableRuneItemList: case SF_SetMakableNewPoisonList: case SF_AddMDamage_Name: case SF_SubMDamage_Name: case SF_AddReceiveItem_Name: case SF_SubReceiveItem_Name:
	case SF_AddSFCTConsumeAmount: case SF_SubSFCTConsumeAmount: case SF_AddSFCTConsumePermill: case SF_SubSFCTConsumePermill: case SF_AddSFCTEquipAmount: case SF_SubSFCTEquipAmount: case SF_AddSFCTEquipPermill: case SF_SubSFCTEquipPermill: case SF_AddAttrTolerace_Disregard:
	case SF_SubAttrTolerace_Disregard:
	case SF_AddSkillSP: case SF_SubSkillSP: case SF_AddSkillDelay: case SF_SubSkillDelay: case SF_AddStateCastTime: case SF_SubStateCastTime: case SF_AddSkillMDamage: case SF_SubSkillMDamage:
	case SF_ModifyMDEF_Fraction: case SF_AddAllDEF_Fluctuation: case SF_SubAllDEF_Fluctuation: case SF_AddAllMDEF_Fluctuation: case SF_SubAllMDEF_Fluctuation:
	case SF_SetAutoSpell2: case SF_SetAutoSpell2_MLEATKED: case SF_SetAutoSpell2_MLEATKED_Short: case SF_SetAutoSpell2_MLEATKED_Long: case SF_SetAutoSpell2_MAGATKED: case SF_SetAutoSpell2_MLEATK: case SF_SetAutoSpell2_RANGEATK: case SF_ResetAutoSpell2: case SF_ResetAutoSpell2_MLEATKED:
	case SF_ResetAutoSpell2_MLEATKED_Short: case SF_ResetAutoSpell2_MLEATKED_Long: case SF_ResetAutoSpell2_MAGATKED: case SF_ResetAutoSpell2_MLEATK: case SF_ResetAutoSpell2_RANGEATK: case SF_PauseAutoSpell2: case SF_PauseAutoSpell2_MLEATKED: case SF_PauseAutoSpell2_MLEATKED_Short: case SF_PauseAutoSpell2_MLEATKED_Long:
	case SF_PauseAutoSpell2_MAGATKED: case SF_PauseAutoSpell2_MLEATK: case SF_PauseAutoSpell2_RANGEATK: case SF_ResumeAutoSpell2: case SF_ResumeAutoSpell2_MLEATKED: case SF_ResumeAutoSpell2_MLEATKED_Short: case SF_ResumeAutoSpell2_MLEATKED_Long: case SF_ResumeAutoSpell2_MAGATKED: case SF_ResumeAutoSpell2_MLEATK:
	case SF_ResumeAutoSpell2_RANGEATK:
	case SF_AddMDamage_Property: case SF_SubMDamage_Property: case SF_RemoveSFCTEquipAmount: case SF_RemoveSFCTEquipPermill: case SF_AddMDamage_Size: case SF_SubMDamage_Size: case SF_AddBowAttackDamage: case SF_SubBowAttackDamage:
	case SF_SubBaseStatus: case SF_AddReflectTolerace: case SF_SubReflectTolerace:  // SubBaseStatus, AddReflectTolerace, SubReflectTolerace
	case SF_AddHealAmount_KillRange: case SF_SubHealAmount_KillRange: case SF_AddAttackedWeaponPowerRaceTolerance: case SF_SubAttackedWeaponPowerRaceTolerance: case SF_AddAttackRangeWeaponPower: case SF_SubAttackRangeWeaponPower: case SF_AddAttackedRangeWeaponPower: case SF_SubAttackedRangeWeaponPower:
	{
		msg.m_command = func;
		int count = (int)parm.size();
		if (count > 0)
			msg.m_pad0 = NUM(0);
		if (count > 1)
			msg.m_statusID = NUM(1);
		if (count > 2)
			msg.m_amount = NUM(2);
		if (count > 3)
			msg.m_pad3 = NUM(3);
		if (count > 4)
			msg.m_pad4 = NUM(4);
		CCharacterMgr::GetObj()->SendCommand(m_ownerID, &msg);
		return 1;
	}
	}
	return 2;
}

// OFFSET: 0x006B74DA
// FUNCTION: fn_17278
short CScriptEventHandler::OnNpcFunc(int func, ParmQ& parm, TokenData& ret)
{
	switch (func)
	{
	case SF_ProvideExp:
		if (!CheckFixedVarNum(parm, 4))
			return 0;
		return FuncProvideExp(parm[0], parm[1], parm[2], parm[3]);
	case SF_Getexp_ratio:
		if (!CheckFixedVarNum(parm, 2))
			return 0;
		return FuncGetExpRatio(parm[0], parm[1]);
	case SF_NoCosplay:
		return FuncNoCosplay();
	case SF_AddMagicPenetration:  // AddMagicPenetration, SubMagicPenetration
	case SF_SubMagicPenetration:
	{
		if (!CheckFixedVarNum(parm, 1))
			return 0;
		__int64 value = NUM(0);
		if (func == SF_SubMagicPenetration)
			value = -value;
		return FuncAddMagicPenetration(value);
	}
	case SF_AddPhysicalPenetration:  // AddPhysicalPenetration, SubPhysicalPenetration
	case SF_SubPhysicalPenetration:
	{
		if (!CheckFixedVarNum(parm, 1))
			return 0;
		__int64 value = NUM(0);
		if (func == SF_SubPhysicalPenetration)
			value = -value;
		return FuncAddPhysicalPenetration(value);
	}
	case SF_moveNPCto:  // moveNPCto: has no code of its own, and with its two arguments the next check fails
		if (!CheckFixedVarNum(parm, 2))
			return 0;
		return FuncMoveNPCto(parm[0], parm[1]);
	case SF_moveto:
		if (CheckFixedVarNum(parm, 3))
			return FuncMapMove(parm[0], parm[1], parm[2]);
		return 0;
	case SF_dialog:
		if (!CheckFixedVarNum(parm, 1))
			return 0;
		return FuncDialog(STR(0), 0);
	case SF_PcName:
		return FuncPcName(ret);
	case SF_GetEquipWeaponLv:
		return FuncGetEquipWeaponLv(parm[0], ret);
	case SF_GetEquipItemIdx:
		if (!CheckFixedVarNum(parm, 1))
			return 0;
		return FuncGetEquipItemIdx(parm[0], ret);
	case SF_GetEquipName:
		if (!CheckFixedVarNum(parm, 1))
			return 0;
		return FuncGetEquipName(parm[0], ret);
	case SF_SetEffectStatus:
		if (!CheckFixedVarNum(parm, 1))
			return 0;
		return FuncSetEffectStatus(parm[0]);
	case SF_showimage:
		if (!CheckFixedVarNum(parm, 2))
			return 0;
		return FuncShowImage(STR(0), parm[1]);
	case SF_inputstr:
		return FuncInputStr(ret);
	case SF_store:
		CCharacterMgr::GetObj()->SendMsg(NULL, m_ownerID, CM_NOTIFY_STOREDITEM, 0, 0, 0, MSGpar::CVar());
		return 1;
	case SF_close:
		return FuncCloseDialog(0);
	case SF_wait:
		return FuncWaitDialog(0);
	case SF_ResetSkill:
		return FuncResetSkill();
	case SF_StripPC2:
		if (!CheckFixedVarNum(parm, 1))
			return 0;
		return FuncStriptPC2(parm[0]);
	case SF_PlayBGM:
		if (!CheckFixedVarNum(parm, 1))
			return 0;
		return FuncPlayBGM(STR(0));
	case SF_ShowEffect:
		if (!CheckFixedVarNum(parm, 2))
			return 0;
		CCharacterMgr::GetObj()->SendMsg(NULL, m_ownerID, CM_SHOWEFFECT, NUM(1), 0, 0, MSGpar::CVar());
		return 1;
	case SF_dlgwritestr:
		return FuncDlgWriteStr(0);
	case SF_broadcastserver:
		if (!CheckFixedVarNum(parm, 6))
			return 0;
		return FuncBroadcastServer(STR(0), NUM(1), NUM(2), NUM(3), NUM(4), STR(5));
	case SF_menu:
	case SF_menu2:
		return FuncMenu(parm, 0);
	case SF_ShowScript:
		if (!CheckFixedVarNum(parm, 2))
			return 0;
		CCharacterMgr::GetObj()->SendMsg(NULL, m_ownerID, CM_SHOWSCRIPT, (int)STR(1), 0, 0, MSGpar::CVar());
		return 1;
	case SF_ShowEmotion:
		if (!CheckFixedVarNum(parm, 2))
			return 0;
		CCharacterMgr::GetObj()->SendMsg(NULL, m_ownerID, CM_EMOTION, NUM(1), 0, 0, MSGpar::CVar());
		return 1;
	case SF_wait2:
		if (!CheckFixedVarNum(parm, 1))
			return 0;
		return FuncWaitDialog2(parm[0], 0);
	case SF_dialog2:
		if (!CheckFixedVarNum(parm, 2))
			return 0;
		return FuncDialog2(STR(0), parm[1], 0);
	case SF_GetPremiumCampaign_Grade:
		if (!CheckFixedVarNum(parm, 1))
			return 0;
		return FuncGetPremiumCampaignGrade(parm[0], ret, 0);
	case SF_Navigation_Active:
		if (!CheckFixedVarNum(parm, 6))
			return 0;
		return FuncNavigationActive(STR(0), NUM(1), NUM(2), NUM(3), NUM(4), NUM(5), STR(6));
	case SF_clear:
		return FuncClearDialog(0);
	}
	return 2;
}

// OFFSET: 0x006B4AAD
// FUNCTION: fn_17264
bool CScriptEventHandler::CheckFixedVarNum(ParmQ& parm, int num)
{
	if ((int)parm.size() < num)
	{
		EventLog("CNpcEvent::CheckFixedVarNum %d < %d\n", (int)parm.size(), num);
		return false;
	}
	return true;
}

// OFFSET: 0x006B4A92
// FUNCTION: fn_17263
void CScriptEventHandler::BanPlayer()
{
	CCharacterMgr::GetObj()->SendMsg(NULL, m_ownerID, CM_BAN, 0, 0, 0, MSGpar::CVar());
	EventLog("BanPlayer %d \n", m_ownerID);
}

// OFFSET: 0x006B4CD2
// FUNCTION: fn_17273
int GetEquipLocation(int equipType)
{
	switch (equipType)
	{
	case 1:
		return 1;
	case 2:
		return 0x10;
	case 3:
		return 0x20;
	case 4:
		return 2;
	case 5:
		return 4;
	case 6:
		return 0x40;
	case 7:
		return 8;
	case 8:
		return 0x80;
	case 10:
		return 0x100;
	case 11:
		return 0x200;
	case 20:  // 0x6b4d23: the costume slots
		return 0x400;
	case 21:
		return 0x800;
	case 22:
		return 0x1000;
	case 23:
		return 0x2000;
	// 0x6301db: the shadow slots; the costume slots (20-23) are not here
	case 30:
		return 0x10000;
	case 31:
		return 0x20000;
	case 32:
		return 0x40000;
	case 33:
		return 0x80000;
	case 34:
		return 0x100000;
	case 35:
		return 0x200000;
	}
	return 0;
}
