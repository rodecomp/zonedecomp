// CPCFormula_PhysicsSupport (PCFormula_PhysicsSupport.cpp, base build PDB): a player's physical damage formula steps
// and the action (normal) attack steps. Two pointers, CPCFormula_CommonSupport's actor and player (both the player the
// formula runs for). Signatures from the base build's mangled names (phys43, #230).
#pragma once
#include "PCFormula_CommonSupport.h"

class CPC;
struct PACKET_ZC_NOTIFY_ACT3;

class CPCFormula_PhysicsSupport : public CPCFormula_CommonSupport
{
public:
	void PreWork_BeforeGetPhysicsFinalDamage(int& atkPercent, int& hitPercent, unsigned short skill);
	bool IsPhysicsATKHit(CCharacter* target, int a, int flags, int b, unsigned short& skill);
	int GetPhysicsFinalATKPower(CCharacter* target, int a, int b, int c, int d, int e, int f, unsigned short skill,
		short level);
	bool PreWork_BeforeGetPhysicsBaseATKPower(int type);
	int GetPhysicsStatusPower(CCharacter* target);
	int GetPhysicsItemPower(CCharacter* target, int a, int b, int c, unsigned short skill, int d, bool in_isRange);
	int GetPhysicsExceptionalBaseATKPower(CCharacter* target, int type);
	void ModifyPhysicsFinalATKPowerByTargetDEF(CCharacter* target, int& damage, int a);
	void ModifyPhysicsFinalATKPower_AfterApplyTargetDEF(CCharacter* target, int& damage, int a, int b,
		unsigned short skill);
	bool IsEnableActionAttack(CCharacter* target, int a, bool& out);
	void ResetHidingStateByActionAttack();
	int GetActionAttackATKProperty();
	int GetATKProperty(int in_SKID, int in_Property);
	bool ProcessActionAttackCounter(CCharacter* target, int a, int b);
	bool SetActionAttackStartTime(unsigned long& time);
	void MotivateSkillByActionAttack(CCharacter* target);
	void Check_ALL_LIGHTGUARD(CCharacter* target, int& damage, LEFTDAMAGE& leftDamage);
	void Check_AssassinWeapon(CCharacter* target, int& damage, LEFTDAMAGE& count);
	void Check_Kagerou_OboroWeapon(CCharacter* target, int& damage, LEFTDAMAGE& count);
	void InsertActionImplicitAttackCommandQueue(CCharacter* target, int a, int b, int c, bool d);
	void InsertActionAttackCommandQueue(CCharacter* target, int a, LEFTDAMAGE b, int c, int d, int e, int f , __int64 in_Unknown = 0);
	void PostWork_AfterActionAttack(int a, int b);
	int GetActionAttackDamage(CCharacter* target, int a, PACKET_ZC_NOTIFY_ACT3* packet);
	bool GetActionAttackCount(short& count, int& arrows,
		unsigned long targetAID);  // ASB6 0x52ac03
	explicit CPCFormula_PhysicsSupport(CPC* pc);
private:
	void Check_OVERTHRUST();
	void ModifyPlusATKPercent_PhysicsFinalDamage(int& percent, unsigned short skill);
	void ModifyPlusHITPercent_PhysicsFinalDamage(int& percent);
	void ModifyPhysicsItemPowerByScale(CCharacter* target, int& power, int a);
	int GetPhysicsAtkerSTDValue(CCharacter* target, int a, int b, int c, int d, unsigned short skill, short level,
		bool in_isRange);
public:  // Dragon Breath calls it
	int GetPhysicsTargetSTDValue(CCharacter* target, int power, int a, int b, int d, unsigned short skill, short level,
		bool in_isRange = false);
private:
	int GetPhysicsAtkerSKValue(CCharacter* target, int a, int b, int c, unsigned short skill, short level, int d);
	int GetPhysicsTargetSKValue(CCharacter* target, unsigned short skill, int value, int a);  // folded with the NPC's
};

#include "PC.h"
inline CPCFormula_PhysicsSupport::CPCFormula_PhysicsSupport(CPC* pc) : CPCFormula_CommonSupport(pc) {}
