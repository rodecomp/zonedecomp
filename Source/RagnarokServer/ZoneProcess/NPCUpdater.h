// CNPCUpdater (NPCUpdater.cpp, base build PDB): what an NPC's neighbors are told, how it walks and who hurt it (0x14
// bytes, embedded in CNPC at +0x5f0).
#pragma once

#include <list>
#include <set>
#include <vector>
#include "AegisBuilds.h"
#include "ATTACK_PC.h"

class CCharacter;
class CNPC;
class CPC;
class CGuild;
struct MVPINFO;

// the three best damage dealers GetPickableSortList hands out (base build PDB name unknown): AID and damage, 12 bytes each
struct SORTED_PCLIST
{
	struct ENTRY
	{
		unsigned long AID;
		int limitTime;  // when it may pick the item up (DropItem sets it)
		int damage;
	};
	ENTRY pc[3];
};

class CNPCUpdater
{
public:
	CNPCUpdater();
	virtual ~CNPCUpdater();
	void SetMyOwner(CNPC* npc);
	int SetAccountID(int AID);
	void SetValidate(int valid);
	int IsMyArea(CCharacter* other, int Range);
	int IsMyArea(CCharacter* other, int xRange, int yRange);
	int AddSectionMgr();
	void RemoveSectionMgr();
	CNPC* GetNeighborFriendNpc(int range, unsigned long state);
	CPC* GetNeighborPc(int range);
	CPC* GetTouchedPC(int in_xRange, int in_yRange) const;
	CPC* GetNeighborPcExceptG(int range);
	CCharacter* GetNeighborEnemyOfCreator(int range);  // 0x564774, name ours
	CPC* GetNeighborLowerLevelPc(int range, int level);
	CCharacter* GetNeighborEnemy(int range);
	CCharacter* GetMyOwnerEnemy(int range);
	void AddEnemy(CCharacter* ch, int damage, int attdamage);
	CCharacter* GetEnemy_AttackMyOwer(int range);
	int InitPosition(int xPos, int yPos, unsigned char dir);
	void GiveExpToPC();
	void NotifyUpdateInfo(CPC* pc);
	void StopMoveSlowly();
	void StopMove(short x, short y, int a, bool b);
	unsigned long GetAccountID();
	CGuild* GetGuild();
	void NotifyStopMove(unsigned long type);
	int IsValid();
	void Stop();
	MVPINFO* GetMVPInfo();
	unsigned long GetMVP();
	void AddBossHuntingLog(unsigned long in_Killer);  // ASB6 0x50e9f6; name ours
	void GetPickableSortList(SORTED_PCLIST* sortList);
	CPC* GetNearestPcMoreThanEnemy(int length, int curEnemyAID);
	void CheckMove();
	void CheckState();
	unsigned long GetNeighborPcNumber(int range);
	CNPC* GetNeighborNPC(int xRange, int yRange);
	void NotifyOptionalInfo(CPC* other, int characterState);
	void NotifyHPBar();  // 0x5656cb, name ours
	// OFFSET: 0x00565596
	// FUNCTION: fn_07373
	bool IsAttackerCID(unsigned long, int in_CID) const { const int CID = in_CID; return m_attackerCIDs.find(CID) != m_attackerCIDs.end(); }  // 0x565596, name ours: the account isn't looked at

private:
	void UpdateCharacter(std::vector<CCharacter*>* section);
	void ResetAttackPCList();

	friend class CNPC;
	CNPC* m_npc;  // +4
	std::list<ATTACK_PC> m_attackPC;  // +8 (12 bytes)
	std::set<int> m_attackerCIDs;  // ASB7 +0x10, name ours: the character IDs of the players who hurt it, or whose pets did
	char m_HPBar;  // ASB7 +0x18, name ours: the HP in 1/20 the players were told last, -1 none yet
};

