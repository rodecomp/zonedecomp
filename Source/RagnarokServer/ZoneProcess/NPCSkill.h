// CNPCSkill (NPCSkill.cpp, base build PDB): the skills one monster uses and the timers that gate them (0x78 bytes).
// Members as the PDB declares them; the names of the unknown ones are the older decompilation's.
#pragma once
#include <map>
#include <vector>
#include "NpcAddSkillInfo.h"
#include "AegisBuilds.h"
#include <list>

class CNPC;
class CCharacter;
struct MSG_TYPE1_TWODWORD;

class CNPCSkill
{
public:
	struct PlayingSkillInfo
	{
		unsigned long AID;
		int SKID;
		int DeltaPosX;
		int DeltaPosY;
		PlayingSkillInfo() {}  // the base build puts no stack cookie on it
		PlayingSkillInfo(const unsigned long in_AID, const int in_SKID, const int in_DeltaPosX, const int in_DeltaPosY)
			: AID(in_AID), SKID(in_SKID), DeltaPosX(in_DeltaPosX), DeltaPosY(in_DeltaPosY) {}
		bool operator==(int in_AID) const { return (int)AID == in_AID; }  // for std::find; ours
	};
	void ForceUseSkill(unsigned long aid, unsigned short skill, int a, int b, int c);
	void ForceUseSkill(unsigned short skill, int a, int b, int c);
	CNPCSkill();
	virtual ~CNPCSkill();
	void Init();
	int OnProcess();
	void OnUseSkill(unsigned short skill, int a, int b, int c, int d);
	void OnUseGroundSkill(int skill, int in_xPos, int in_yPos, int a, int b);
	void StartUseSkill();
	void EndUseSkill(unsigned short skill);
	void CancelSkill(int force);
	int IsSkillUsable(unsigned long state);
	int GetSkillLevel(unsigned long skill);
	void SetPostDelayTimer(unsigned long skill);
	void SetFSMReleaseTime(const unsigned long in_Time) { m_fsmReleaseTime = timeGetTime() + in_Time; }
	void ProcessFSMReleaseTime();
	void SetPosPlayingSkill(short x, short y);
	void AddPlayingSkill(unsigned long aid, int skill, int dx, int dy);
	void DeletePlayingSkill(int aid);
	void DestroyPlayingSkill();
	void SetTrigger(int in_Trigger, unsigned long in_AID, int in_Value);  // 0x54e74a
	// ASB6: NPC_MILLENNIUMSHIELD's shields, as CPCSkill's (0x4fab60-0x4faccf; the names follow CPCSkill's)
	void ResetMillenniumShield();
	void AddMillenniumShield(int in_Num);
	void UpdateMillenniumShield();
	void NotifyMillenniumShieldCount();
	bool DamageToMillenniumShield(int in_Damage);
private:
	void ResetAttackedState();
	int IsCondition(CNPC* npc, int condition, int value);
	int IsComradeCondition(CNPC* npc, int ownMob, int value);
	void ProcessPostDelayTimer();
	int GetPostDelayTime(unsigned long skill);
	void ResetTriggerValue();  // 0x54e5e6, name ours
	void ResetTriggerReact();  // 0x54e5bc
	int GetTriggerValue(int in_Trigger) const;  // 0x54cadd
	bool IsTriggerReact(int in_Trigger) const;  // 0x54caab
	unsigned long GetTriggerAID(int in_Trigger) const;  // 0x54cb0f
	void SetTriggerReact(int in_Trigger, bool in_isReact);  // 0x54e719
	NPCSKILLINFO* GetNPCSkillInfo(unsigned long skill);
	int IsAvailableSkill(unsigned long skill, int a) const;
	void ProcessSkillPreDelayTime(NPCSKILLINFO* info);
public:
	int m_isSkillUsing;  // +0x4
	int m_isNoDispel;
	int m_npcJob;
	unsigned long m_lastSkillTime;  // +0x10
	unsigned long m_fsmReleaseTime;
	int m_reactRangeAttack;
	unsigned long m_rangeAttackEnemyID;
	int m_reactRudeAttack;  // +0x20
	unsigned long m_rudeAttackEnemyID;
	int m_isRebirth;
	unsigned long m_myFriendID;
	std::map<unsigned long, unsigned long> m_postDelayTimer;  // +0x30: skill -> end time
	CNPC* m_npc;  // +0x40
	int m_sanctuaryCnt;
	int m_stormGustCnt;
	unsigned short m_spellCastingSKID;
	unsigned long m_trickSkillDelayTime;
	int m_emoticon;
	int m_aiType;  // +0x60
	int m_chatNo;
	std::vector<PlayingSkillInfo> m_PlayingSkillList;  // +0x68
	struct MILLENNIUMSHIELD
	{
		int hp;
		unsigned long time;
	};
	std::list<MILLENNIUMSHIELD> m_millenniumShieldList;  // +0x78
	unsigned long m_playingOwnerAID;  // +0x6c, name ours: one more skill object that moves with the monster (0x54e663). Nothing sets it
	// what the conditions IF_GROUNDATTACKCHECK, IF_JOBCHECK and IF_HEAVYDAMAGE look at (names ours)
	enum
	{
		TRIGGER_GROUNDATTACK,
		TRIGGER_JOB,
		TRIGGER_HEAVYDAMAGE,
		TRIGGER_COUNT
};
	struct TRIGGER_INFO
	{
		unsigned long AID;  // who caused it
		bool isReact;  // the skill being used answers it, so that character is the target
		int value;  // the damage
	};
	std::map<int, TRIGGER_INFO> m_triggers;  // ASB7 +0x70
};
