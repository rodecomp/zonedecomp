// CNpcMob (NpcMob.cpp, base build PDB): a monster, a CNPC (0x854 bytes): what other characters do to it (the stat
// changes, blessings, curses), the boss monsters' regeneration time and the players who watch it, and the tomb an MVP
// leaves.
#pragma once
#include "NPC.h"
#include "BOSS_INFO.h"

class CNpcMob : public CNPC
{
	friend struct AegisSvc46Glue;  // NLuaMonsterAIGlueFunc.cpp sets m_SvrScriptAppID
public:
	// --- pkt39 additions ---
	friend class CPCPacketHandler;  // OnItemCreate's boss info reads m_bossInfo
	CNpcMob();
	virtual ~CNpcMob();
	virtual void Reset();
	virtual void Init();  // 0x567fe5
	virtual void OnProcess();
	virtual int OnMsg(CCharacter* sender, CCharacter* receiver, unsigned long msgID, int par1, int par2, int par3,
		MSGpar::CVar par4);
	virtual bool GetInvincibleTimeInfo(int skill);
	int ChkGndSkillDurability();
	void ResetEffectiveByDispel();
	void SetBossRegenTime(unsigned long term);
	virtual int GetRevivalTerm();
protected:
	virtual void InitCore();
private:
	void OnHealHP(int amount);
	void OnDecreaseDef(CCharacter* from, int amount);
	void OnSetBossInMap();
	void OnRequestBossInfo(CCharacter* requester);
	void OnReqAddBossPCList(CCharacter* pc);
	void OnReqDelBossPCList(CCharacter* pc);
	void OnBlessingFromAcolyte(int a, int b);
	void OnCureFromAcolyte();
	void OnResurrection(int healHP) {}
	void SetInvincibleTimeInfo(unsigned long time, int skill);
	void SetBodyStateTimeInfo(unsigned long restore, unsigned long duration, int state);
	void UpdateBossInfo();
	char* GetBossInfo(bool isAlive);
public:
	int GetSvrScriptAppID() { return m_SvrScriptAppID; }
	CPollTimer m_stateTimer;  // +0x810: InitCore sets it to now + 350, every 350 ms
	BOSS_INFO m_bossInfo;  // +0x818
private:
	void CreateMobTomb(unsigned int id);
public:
	int m_SvrScriptAppID;  // +0x850: its Lua AI app (NLuaMonsterAIMgr)
	// OFFSET: 0x00567F4B
	// FUNCTION: fn_07447
	virtual unsigned long GetMyCreatorPCAID() { return m_creatorPCAID; }  // 0x567f4b
	virtual void SetMyCreatorPCAID(unsigned long in_AID, unsigned long in_LifeTime);  // 0x5688b0
	unsigned long m_lifeTime;  // +0xbac: when the monster leaves; CNPCSkill's in the older builds
	unsigned long m_creatorPCAID;  // +0xbb0
};
