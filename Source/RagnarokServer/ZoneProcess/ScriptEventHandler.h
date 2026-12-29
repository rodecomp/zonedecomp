#pragma once
// CScriptEventHandler (base build: ScriptEventHandler.obj, no source yet): the zone's script runner. Layout from the
// base build's PDB; the virtual table order from CEfstScriptEventHandler's vftable.
#include "AegisBuilds.h"
#include <winsock2.h>
#include <windows.h>
#include "../ScriptLib/Interpreter.h"

class CNPC;
#define NpcSvrNpcInfo NpcSvrNpcInfo2  // the name in ASB7's RTTI
struct NpcSvrNpcInfo;

class CScriptEventHandler : public CInterpretHandler
{
public:
	CScriptEventHandler();
	virtual bool OnFunc(int func, ParmQ& parm, TokenData& ret);
	virtual void OnError(const char* str);
	virtual void Free();
	virtual unsigned int Proc(bool quit);
	void OnMsg(unsigned long msg, PARAMVALUE par1, PARAMVALUE par2, PARAMVALUE par3);
	void Init(int ownerID);
protected:
	int GetOwnerID() { return m_ownerID; }
	bool CheckFixedVarNum(ParmQ& parm, int num);
	void BanPlayer();
	bool FuncPutMob(const char*, int, int, int, int, int, int, int, int, int, char*, bool, bool);
	bool FuncGetEquipIsSuccessRefinery(int, TokenData&, bool);
	bool FuncResetSkill();
	bool FuncShowImage(char*, int);
	bool FuncPcName(TokenData&);
	bool FuncInputStr(TokenData&);
	bool FuncBroadcastServer(char*, int, int, int, int, char*);
	bool FuncReadBook(int, int);
	bool FuncGetEquipPercentRefinery(int, TokenData&, bool);
	bool FuncGetEquipWeaponLv(int, TokenData&);
	bool FuncGetWeaponClass(int, TokenData&);
	bool FuncGetEquipSlotAmount(int, TokenData&);
	bool FuncSetBuff(const char*, int, int, int, int);
	bool FuncGetBuffValue(char*, TokenData&);
	bool FuncLoudSpeaker(char*, int, int, int, int, char*);
	bool FuncTargetAttackedBuff(int, int, int, char*, int, int);
	bool FuncGetMapName(TokenData&);
	bool FuncGetActivatedSkill(TokenData&);
	bool FuncGetDeactivatedSkill(TokenData&);
	bool FuncIsSuccessRuneUse(int, TokenData&);
	bool FuncGetPetRelationship(TokenData&);
	bool FuncIsEffectStatus(int, TokenData&);
	bool FuncRand(int, int, TokenData&);
	bool FuncIsPcCafe(TokenData&);
	bool FuncIsPremiumPcCafe(TokenData&);
	bool FuncProvideExp(int in_par0, int in_par1, int in_par2, int in_minutes);
	bool FuncGetExdEquipIsSuccessRefinery(int, bool, TokenData&);
	bool FuncDownRefItem(int, int);
	bool FuncSuccessRandomRefItem(int, int, int, bool, TokenData&);
	bool FuncPlayBGM(const char*);
	bool FuncStriptPC2(int);
	bool FuncGetEquipName(int, TokenData&);
	bool FuncGetEquipItemIdx(int, TokenData&);
	bool FuncSetEffect(const char*, int);
	bool FuncReSetEffect(const char*);
	bool FuncOpenSearchStorInfo(int, int);
	bool FuncSetReadyMutationHomun(TokenData&);
	bool FuncMutationHomon(int, TokenData&);
	bool FuncCheckHomunLevel(TokenData&);
	bool FuncCheckHomunMutation(TokenData&);
	bool FuncCheckHomunCall(TokenData&);
	bool FuncResetBuff(const char*);
	bool FuncAddStateEfstATK(int, const char*, int, int, int);
	bool FuncStartCollection(int);
	// ScriptEventHandlerAsb7.inc
	bool FuncOpenUI(int in_type, int in_data);
	bool FuncEditAchievement(int in_ID, int in_index, int in_value);  // 0x6b8904
	bool FuncShowAchievement(int in_ID, int in_index, TokenData& ret);  // 0x6ba87b
	bool FuncMercenaryDelete(int in_reason);
	bool FuncOpenLapineBox(int in_ITID);
	bool FuncGetJobKind(TokenData& out_ret);  // 0x6bad26
	bool FuncSetWarpList(int, std::string, int, int);  // 0x6ba859
	bool FuncWorldStore(int, std::string);  // 0x6bad04
	bool FuncBroadcastExceptDead(std::string, int, int, int, int, std::string);  // 0x6b7f04
	void FuncDressRoomOpen(int in_view);  // 0x6b861c, name ours
	bool FuncOpenLapineUpgradeBox(int in_ITID);
	bool FuncGetExpRatio(int in_level, int in_percent);
	bool FuncNoCosplay();
	bool FuncNormalAtkedAddSP(int in_amount);
	bool FuncNoMadogearFuel(int in_isOn);
	bool FuncClairvoyance(int in_isOn);
	bool FuncGetItemClass(int in_ITID, TokenData& out_ret);
	bool FuncSetEquipTempValue(int in_Key, int in_Value, int in_ITID);  // 0x6ba67e
	bool FuncGetEquipTempValue(int in_Key, int in_ITID, TokenData& out_ret);  // 0x6b8f12
	bool FuncGetRandomOptCnt(int in_EquipType, TokenData& out_ret);  // 0x6b924b
	void FuncSetLevelGapHandicapTolerance(int, int);  // these five do nothing: 0x429e9a
	void FuncResetLevelGapHandicapTolerance(int);  // 0x42aa08
	bool FuncAddMagicPenetration(int);  // 0x40258d
	bool FuncAddPhysicalPenetration(int);  // 0x40258d
	bool FuncMoveNPCto(int, int);  // 0x6b9cd2
	bool FuncIsPremium(TokenData& out_ret);  // 0x6b95e2
	bool FuncGetPCBangGRADE(TokenData& out_ret);  // 0x6b9686
	bool FuncAddWarpList(int);  // 0x40258d
	bool FuncDelWarpList(int);  // 0x40258d
	bool FuncGetWarpListStr();  // 0x410561
	bool FuncGetWarpListChk(int, TokenData& out_ret);  // 0x6b92a8
	bool FuncMontransform(int, int, const char*, int);
	bool FuncDeleteAllBodyItem();
	bool FuncIncGlobalVar(const char*, int);
	bool FuncDecGlobalVar(const char*, int);
	bool FuncGetAgitInvestMsg(TokenData&);
	bool FuncGetAgitEconomy(const char*, TokenData&);
	bool FuncIncAgitEconomy(const char*, int);
	bool FuncDecAgitEconomy(const char*, int);
	bool FuncEQMake(const char*, int, int, int, int);
	bool FuncEQCheckUser(const char*, int, TokenData&);
	bool FuncEQNotifyAdmission(const char*);
	bool FuncEQIsReady(const char*, TokenData&);
	bool FuncEQMoveToRoom(const char*, const char*, int, int);
	bool FuncEQReturnToPreSpace(const char*);
	bool FuncEQMoveToLobby(const char*, const char*, int, TokenData&);
	bool FuncLobbyMake(const char*);
	bool FuncLobbyUserCount(const char*, TokenData&);
	bool FuncLobbyNotifyAdmission(const char*);
	bool FuncLobbyNotifyAdmission(const char*, const char*, int, int);
	bool FuncLobbyIsReady(const char*, int, TokenData&);
	bool FuncLobbyMoveToRoom(const char*, const char*, int, int);
	bool FuncLobbyReturnToPreSpace(const char*);
	bool FuncLobbyInit(const char*);
	bool FuncActiveMontransform(int);
	bool FuncDeActiveMontransform(int);
	bool FuncCheckJobGroup(int, TokenData&);
	bool FuncGetBaseJob(TokenData&);
	bool FuncGetCategoryJob(int, TokenData&);
	bool FuncEQJobControl(const char*, int);
	bool FuncLobbyCampCode(const char*, const char*, int, int);
	bool FuncInsertAliveMember();
	bool FuncEQUserInfoInit();
	bool FuncIsLowLevelSiegeJob(TokenData&);
	bool FuncResetBuffLowLevelSiege();
	bool FuncEQMoveToLobbyJobMatching(const char*, const char*, const char*, TokenData&);
	bool FuncGetYear(TokenData&);
	bool FuncGetMonth(TokenData&);
	bool FuncGetDay(TokenData&);
	bool FuncGetWeekDay(TokenData&);
	bool FuncOpenGuildStorage();  // names from ASB6's script function names
	bool FuncOpenGuildStorageLog();
	bool FuncCallFalcon();
	bool FuncEquipmentEffect(int in_Key, int in_Effect, int in_isOn);
	bool FuncHomunRelationshipAdd(int in_Min, int in_Max);
	bool FuncStoreV2(int in_Number, const char* in_Name, bool in_TakeOnly);
	bool FuncStoreV2(int, const char*);
	bool FuncAddHandicapState_Race(int, int, int, int);
	bool FuncSetNumDef_Race(int, int, int, int);
	bool FuncSetNumMDef_Race(int, int, int, int);
	bool FuncSetPerMDef_Self(int, int);
	bool FuncSetPerDef_Self(int, int);
	bool FuncSetMHPPerDamage_Race(int, int);
	bool FuncSetMSPPerDamage_Race(int, int);
	bool FuncMergeItem();
	virtual bool FuncClearDialog(int id);
	virtual bool FuncDialog(char* text, int id);
	virtual bool FuncDialog2(const char* const text, int id, int type);
	virtual bool FuncCloseDialog(int id);
	virtual bool FuncWaitDialog(int id);
	virtual bool FuncWaitDialog2(int id, int type);
	virtual bool FuncDlgWriteStr(int id);
	virtual bool FuncMenu(ParmQ& parm, int id);
	virtual bool FuncMapMove(const char* map, int x, int y);
	virtual bool FuncSetEffectStatus(int status);
	virtual bool FuncNavigationActive(const char* map, int a, int b, int c, int d, int e, const char* f);
	virtual bool FuncGetPremiumCampaignGrade(int id, TokenData& ret, int grade);
	CNPC* AddNpc(int in_AID, std::string in_mapName, NpcSvrNpcInfo* in_info);  // 0x6b7d2b
	bool FuncCallDynamicNPC(const char* in_callName);  // 0x6b7fc2

	friend class CScriptEventMgr;
	void EventLog(char* format, ...);

	int m_ownerID;
	CInterpreter m_interpreter;
	string m_inputstr;
	int m_nParamSize;
	int m_suspendType;
	int m_suspendTime;
	bool m_isQuit;
private:
	void Exit();
	bool CheckSuspendType(int type);
	void Suspend(int type, int seconds);
	short OnItemFunc(int func, ParmQ& parm, TokenData& ret);
	short OnNpcFunc(int func, ParmQ& parm, TokenData& ret);
};

// the equipment slot (EQP_*) bit of an equipment kind of the equip scripts
int GetEquipLocation(int equipType);
