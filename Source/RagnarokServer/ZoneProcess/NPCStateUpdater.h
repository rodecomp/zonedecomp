// CNPCStateUpdater (NPCStateUpdater.cpp, base build PDB): an NPC's state machine input and output (0x28 bytes, embedded
// in CNPC at +0x7c0).
#pragma once
#include "AegisBuilds.h"
#include <string>

class CCharacter;
class CFSM;
class CItem;
class CNPC;
class CPC;
struct SORTED_PCLIST;

struct NPC_STATEINFO
{
	unsigned long enemyAID;
	unsigned long targetItemAID;
	unsigned long waitStartTime;
	unsigned long reChargeTime;
	unsigned long deadTime;
};

// what IsInputOccured and DispatchInput answer with (the 2005 build's names)
enum
{
	INPUT_OCCURRED = 0,
	INPUT_NOT_OCCURRED = 2,
};

class CNPCStateUpdater
{
public:
	// --- npc65 additions ---
	friend class CNPC;  // CNPC::Revival calls OnRevival
	CNPCStateUpdater();
	virtual ~CNPCStateUpdater();
	void Init();
	void Reset(unsigned long time);
	void SetMyOwner(CNPC* npc);
	int ProcessInput(CCharacter* ch, unsigned long inputType, int par1);
	int DispatchInput(CCharacter* ch, unsigned long& inputType, PARAMVALUE par1);
	void DispatchOutput(CCharacter* ch, unsigned long outputType, unsigned long outputState, unsigned long inputType);
	int DirectPathCheck(CCharacter* pc, CNPC* npc);
	void CheckInput();
	void OnStartWait(unsigned long par);
	void OnAttacked(int attacked);
	CFSM* GetFSM();  // stand-in only; the base build's ICF folded it into CFTToken::GetLine
	void SetFSM(CFSM* fsm);
	void SetItemLostFlag(int lost);
	int IsItemLost();
	ITEMID GetLostItem(int percent, CCharacter* const in_Who);
	void NotifyPickupablePCToItem(CItem* item, SORTED_PCLIST* sortList);
	void Disappear(int type, unsigned long time , int in_unknown1 = 0, int in_unknown2 = 0);
	void OnCallTouchEvent(CPC* pc, unsigned long par);
	void OnCallClickEvent(CPC* pc, unsigned long par);
	void OnCallArenaStart(unsigned long par);
	void OnTradeStart(CPC* pc, unsigned long par);
	void OnCallTouchNpcEvent(CNPC* npc, unsigned long par);
	void OnCallTouchEvent2(CPC* pc, unsigned long par);
	void OnCashTradeStart(CPC* pc, unsigned long par1, unsigned long par2);
	void OnClickMobTombEvent(CPC* pc, unsigned long par);

	NPC_STATEINFO m_npcStateInfo;  // +0x4
private:
	// --- svc46 additions ---
	friend struct AegisSvc46Glue;  // NLuaMonsterAIGlueFunc.cpp calls OnRevengeEnemy
	void GiveQuestDropItem(CPC* pc);
	void OnStartRandomMove(unsigned long par);
	void OnExpelEnemy(CCharacter* ch, unsigned long par1, unsigned long par2);
	int OnRevengeEnemy(CCharacter* ch);
	int RevengeEnemy(CCharacter* ch, unsigned long par);
	typedef std::pair<int, CCharacter*> InputResult;  // INPUT_*, and the one it is about (0x561447 writes both)
	InputResult IsInputOccured(unsigned long inputType);
	void OnSearchEnemy(unsigned long par);
	void OnRevival(unsigned long par);
	void OnMoveToMyOwner(unsigned long par);
	void DropItem(unsigned long time , int in_unknown1 = 0, int in_unknown2 = 0);
	// "G0" is the option group of everything but the monster's own drops
	CItem* CreateItemOnPosition(ITEMID itemID, int count, std::string in_OptGroup = "G0");
	void GiveAllMonsterQuestDropItem(CPC* in_cpKiller);  // 0x56124a, name ours
	void OnMoveToItem(CPC* pc, unsigned long par);
	void OnPickUpItem(CPC* pc, unsigned long par);
	void OnStopMove(CPC* pc, unsigned long par);
	void OnChangeEnemy(CPC* pc, unsigned long par);
	void OnRevengeRandom(unsigned long par);
	bool DisappearBattleFieldMonster(unsigned long time);
	int IsFSMDependent();

	int m_isItemLost;  // +0x18
public:  // ours: CPC's Steal Coin reads and sets it
	int m_isZenyLost;
private:
	CNPC* m_npc;  // +0x20
	CFSM* m_fsm;  // +0x24
};

typedef char AegisNPCStateUpdaterSize[_MSC_VER < 1600 || sizeof(CNPCStateUpdater) == 0x28 ? 1 : -1];
