// CNpcEvt (NpcEvt.cpp, base build PDB): an NPC that runs a script (a shop, a warper, an arena master): the NPC server's
// messages turned into messages to the players. A CNPC (0x84c bytes); members at their PDB offsets.
#pragma once
#include "AegisBuilds.h"
#include <list>
#include <map>
#include <set>
#include <string>
#include <vector>
#include "CashItemShopScript.h"
#include "NPC.h"
#include "MSGpar.h"
#include "QuestProviso2.h"

class CMsg;
class CRoom;

class CNpcEvt : public CNPC
{
public:
	CNpcEvt();
	virtual ~CNpcEvt();
	virtual void OnProcess();
	virtual int OnMsg(CCharacter*, CCharacter*, unsigned long, int, int, int, MSGpar::CVar);
	virtual int GetEmblemVersion();
	// OFFSET: 0x00548B77
	// FUNCTION: fn_06960
	virtual bool IsCinematic() { return m_isCinematic; }  // ASB7 0x548b77, name ours
	// OFFSET: 0x005488F6
	// FUNCTION: fn_06952
	virtual int GetClientType() { return m_npcType == 37 ? 12 : CNPC::GetClientType(); }  // ASB7 0x5488f6, name ours
	void SetCinematic(bool in_isShown);  // ASB7 0x54b15c, name ours
	void ShowCinematic(CPC* pc, bool in_isShown);  // ASB7 0x54b17e, name ours
	void OnMsgFromNPCServer(unsigned long, unsigned long, CMsg*, unsigned long, unsigned long);
	__declspec(noinline) int IsArenaPossible();
	bool IsTouchObject(unsigned long);
	void AddTouchObjects(unsigned long);
	void CheckTouchObjects();
private:
	virtual void InitCore();
	void AddSkill(CMsg* in_pMsg) {}  // nothing in the 2013 build
	__declspec(noinline) void OnMakeWaitingRoom(int, __int64, int);
	__declspec(noinline) void OnWarpWaitingPCTOARENA(CMsg*);
	__declspec(noinline) void OnWarpAllPCInTheMap(CMsg*);
	void OnBroadcastInthemap(CMsg*);
	void OnBroadcast(CMsg*) const;
	void OnOpenDiaLog(CMsg*);
	__declspec(noinline) void OnOpenDiaLog2(CMsg*);
	void OnMapMove(CMsg*);
	void OnDisableItemMove(unsigned long);
	void OnEnableItemMove(unsigned long);
	void OnSuccessRefItem(int, int);
	void OnFailedRefItem(int, int);
	void OnSetEffectState(int, int);
	void OnSetFeeZeny(int, int);
	void OnSetFeeItem(int, int, int);
	void OnSetLevel(int, int, int);
	void OnSetExJob(int, int);
	__declspec(noinline) void OnChangeMoney(int, int);
	void OnResetStat(int);
	void OnResetSkill(int);
	void OnShowImage(unsigned long, int, int);
	void OnChangePalete(unsigned long, int, int);
	void OnCompass(unsigned long, int, int, int, int, int);
	void OnCheckPoint(unsigned long, int, int, __int64);
	void OnWaitDialog(unsigned long);
	__declspec(noinline) void OnWaitDialog2(unsigned long, int);
	void OnCloseDialog(unsigned long);
	void OnSetItem(unsigned long, int, int);
	void OnChangeItem(unsigned long, int, int, int, int, int);
	void OnGetItemSocket(unsigned long, CMsg*, int);
	void OnNonSlotGetItemSocket(unsigned long, CMsg*, int);
	void OnNonSlotGetItemSocket2(unsigned long, CMsg*, int);
	void OnChangeVar(unsigned long, int, int);
	void OnDLG_Write(unsigned long);
	void OnNude(unsigned long);
	void OnCartOn(unsigned long);
	void OnNotifyStoredItem(unsigned long);
	void OnMenu(unsigned long, int, int);
	__declspec(noinline) void OnTradeNpcCommandRegister(unsigned long, int, int);
	void OnShowDigit(unsigned long, int);
	void OnEnableSkill(unsigned long, int, int);
	void OnDisableSkill(unsigned long, int);
	void OnSound(unsigned long, CMsg*);
	void OnDLG_WriteStr(unsigned long);
	void UseSkillToPC(unsigned long, unsigned long, int, int, int, int);
	void OnCashTradeNpcCommandRegister(unsigned long, CMsg*);
public:
	void OnCashItemList(CPC* pc, int in_CashPoint, int in_Point);  // 0x54904f: CPC calls it itself
private:
	__declspec(noinline) void OnReloadMobileEvent(unsigned long, CMsg*);
	__declspec(noinline) void OnEventItem(unsigned long, int, int, int);
	__declspec(noinline) void OnMyMobSkillUse(  CMsg*);
	void OnWideMobSkillUse(unsigned long, CMsg*, int, int);
	__declspec(noinline) void OnWideMobSkillUse2(unsigned long, CMsg*);
	CRoom* GetMyRoom();
	__declspec(noinline) void OnPurchaseItem(CCharacter*);
	void OnZNCloseDialog(int);
	void OnInputEditDlg(int, unsigned long);
	void OnInputEditDlgStr(int, unsigned long);
	void OnWarpCharBetweenServer(unsigned long);
	__declspec(noinline) void MulticastRoomNewEntry(unsigned long);
	void MobTombClick(unsigned int);
	__declspec(noinline) void Dialog(const char*, unsigned int);
public:
	bool m_isSecertChshShop;  // +0x810
#pragma pack(push, 1)
	struct MARKET_ITEM  // as packet 0x9d5 has it, 15 bytes
	{
		int ITID;
		unsigned char type;
		int price;
		int stock;  // -1 never ends
		short weight;
	};
#pragma pack(pop)
	std::multimap<int, MARKET_ITEM> m_marketList;  // ASB7 +0xb70
	std::multimap<int, int> m_tradeList;  // ASB7 +0xb78: takes m_sellList's place, which is shop 0
	std::vector<CCashItemShopScript::CProduct> m_cashMap;  // +0x820
	int m_isArenaPossible;  // +0x830
	int m_arenaEventSize;  // +0x834
	int m_flagGraffitiNum;  // +0x838
	std::set<unsigned long> m_touchObjects;  // +0x83c
	bool m_isCinematic;  // ASB7 +0xba0: each player sees or misses this NPC on their own (script SetCinematicNpc)
	void BeginQuestCondition(unsigned long questID, short effectType, unsigned char minimapType);  // ASB7 0x548a92, name ours
	CQuestProviso2::TPROVISO m_questCondition;  // ASB7 +0xba4, name ours: the quest condition a script is building
	// a player's look for the NPC (script PickToNpc), names ours; the entry packets send them
	int m_lookAccessory2;  // ASB7 +0xbf8
	int m_lookAccessory3;  // ASB7 +0xbfc
	int m_lookRobe;  // ASB7 +0xc00
	int m_lookHeadPalette;  // ASB7 +0xc04
	int m_lookBodyPalette;  // ASB7 +0xc08
	void OnNonSlotGetItemSocket2(unsigned long aid, ITEMID itemID, int refLevel, int card1, int card2, int card3, int card4, int key);

	// NpcEvtAsb7.inc: shops and markets by number, names ours
	int IsSellItem(int in_ITID, int in_number);
	int GetTradeItemCount(int in_number);
	void ClearTradeItem(int in_number);
	void AddTradeItem(int in_number, int in_ITID);
	void AddMarketItem(int in_number, int in_ITID, int in_price, int in_stock);
	std::pair<bool, int> GetMarketPrice(int in_ITID, int in_count, int in_number);
	void TakeMarketStock(int in_ITID, int in_count, int in_number);
	void OnPurchaseItem(CCharacter* pc, int in_number);
	void OnTradeBuy(unsigned long in_AID, int in_number);
	void OnTradeSell(unsigned long in_AID);
	void OnMarketOpen(CCharacter* pc, int in_number);
	void OnSeparateCard(unsigned long in_AID, CMsg* in_pMsg, int in_key);
	void OnMergeCard(unsigned long in_AID, unsigned long in_location, int in_slot, int in_ITID, int in_key);
};
