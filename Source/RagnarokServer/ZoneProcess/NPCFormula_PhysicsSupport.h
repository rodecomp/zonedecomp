// CNPCFormula_PhysicsSupport (NPCFormula_PhysicsSupport.cpp, base build PDB): an NPC's physical damage formula steps
// and its action attack steps. It is two pointers (the base class' actor, the NPC), both the NPC the formula runs for.
// formula44 (#236) declared the one step the player formula calls; formula48 brought the whole unit into source.
#pragma once
#include "ActorFormula_CommonSupport.h"

class CNPC;
class CCharacter;

class CNPCFormula_PhysicsSupport : public CActorFormula_CommonSupport
{
public:
	bool IsPhysicsATKHit(CCharacter* target, int percent, int a, int b, int c);
	int GetPhysicsFinalATKPower(CCharacter* target, int percent, int a, unsigned short skill, int b);
	void ModifyPhysicsFinalATKPowerByTargetDEF(CCharacter* target, int& damage);
	void ModifyPhysicsFinalATKPower_AfterApplyTargetDEF(CCharacter* target, int& damage, unsigned short skill);
	int GetPhysicsStatusPower();
	int GetPhysicsItemPower(CCharacter* target, unsigned short skill, int& property, bool isRange);  // 0x578898
	int GetPhysicsATKProperty(CCharacter* target, int property);
	bool IsEnableRevengeEnemy(CCharacter* target, bool& winkCharm);
	bool ProcessRevengeEnemyNoDamage(CCharacter* target);
	bool ProcessActionAttackCounter(CCharacter* target);
	void PreWork_BeforeActionAttack(CCharacter* target);
	int GetActionAttackDamage(CCharacter* target, int& action, int isRangeAttack);
	explicit CNPCFormula_PhysicsSupport(CNPC* npc);
	void ModifyActionAttackDamage(CCharacter* target, int& damage);  // 0x57859e, name ours
private:
	int GetPhysicsAtkerSTDValue(CCharacter* target, int value, int property);
	int GetPhysicsTargetSTDValue(CCharacter* target, int value, int property, unsigned short skill, bool isRange);  // 0x578944
	int GetPhysicsAtkerSKValue(CCharacter* target, int value, unsigned short skill, int a);
	int GetPhysicsTargetSKValue(CCharacter* target, unsigned short skill, int value, int a);

	CNPC* m_npc;
};

#include "NPC.h"
inline CNPCFormula_PhysicsSupport::CNPCFormula_PhysicsSupport(CNPC* npc) : CActorFormula_CommonSupport(npc), m_npc(npc) {}
