// CActorFormula_CommonSupport (ActorFormula_CommonSupport.cpp, base build PDB): the formula helpers every actor's
// damage formulas share. Its only member is the actor it works for (0 in a bare one). Signatures and access from the
// base build's mangled names (formula46, #240).
#pragma once
#include "AegisBuilds.h"
#include "Actor.h"

class CPC;
class CSkillTypeInfo;
struct SKILLATTACK_MSG;

class CActorFormula_CommonSupport
{
public:
	CCharacter* ModifyAttackDamage(CCharacter* target, int& damage, int isRangeAttack, unsigned short skill, short level,
		bool isMagic, int type, int property);
	void Check_SAFETYWALL(CCharacter* target, int& damage, LEFTDAMAGE& leftDamage, int isRangeAttack, unsigned short skill,
		bool isMagic, int par);
	void Check_PNEUMA(CCharacter* target, int& damage, LEFTDAMAGE& leftDamage, int isRangeAttack, unsigned short skill,
		bool isMagic, int par);
	void Check_IMITATIONSKILL(CCharacter* target, unsigned short skill, short level);
	void Check_FOGWALL(CCharacter* target, int& damage, int isRangeAttack, unsigned short skill);
	bool Check_TargetDamageToZero(CCharacter* target, int& damage, int type, unsigned short skill, int isRangeAttack);
	void Check_TargetModifyDamage(CCharacter* target, int& damage, int isRangeAttack, int type, unsigned short skill);
	void Check_SPIDERWEB(CCharacter* target, int value, int& out, int property);
	bool Check_WEAPONBLOCKING(CCharacter* attacker, CCharacter* blocker, int isMelee, int b);
	void Check_VOLCANIC_ASH(int& value, int property);
	void Check_ALL_LIGHTGUARD(CCharacter* target, int& damage, LEFTDAMAGE& leftDamage);  // 0x57d181, name ours
	void Check_DAMAGE_HEAL(int& damage, int type);  // 0x57596b, name ours
	void Check_OBOROGENSOU(CCharacter* target, int damage, int skill, int type);  // 0x575d7b, name ours
	void ModifyPhysicsAttackHITPercent(CCharacter* target, int a, int& v, int b);
	void TargetReflectSkillDamage(CCharacter* target, int& damage, SKILLATTACK_MSG* msg, CSkillTypeInfo* info,
		int isRangeAttack, int type, bool& reflected, int b);
	void TargetReflectAttackDamage(CCharacter* target, int& damage, LEFTDAMAGE& leftDamage, int isRangeAttack, int par);
	int GetFinalDamageATKPercent_AfterApplyTargetMDEF(CCharacter* target, unsigned short skill);
	void EXCEPTION_GetSkillAttackDamage_CheckDistinctDamage(CCharacter* target, int& damage, unsigned short skill,
		int isRangeAttack, int b);
	void Check_RaceAddDamageSelf(CPC* pc, CCharacter* attacker, int value, int& out);
	void Check_AddRaceTolerace(CPC* pc, CCharacter* attacker, int value, int& out);
	void Check_ClassAddDamageUSER(CPC* pc, CCharacter* attacker, int value, int& out);
	__int64 Check_ClassAddDamageTARGET(CPC* pc, CCharacter* target, int in_Type, int value, __int64 in_Bonus);
	void Check_AddRangeAttackDamageTARGET(CPC* pc, unsigned short skill, int isRangeAttack, int damage, int& out);
	void Check_AddRangeAttackDamageUSER(CPC* pc, unsigned short skill, int isRangeAttack, int damage, int& out);
	bool IsMagicATKHit(CCharacter* target);
private:
	bool Check_ReflectMagicDamage(CCharacter* target, int damage, SKILLATTACK_MSG* msg, CSkillTypeInfo* info, int par);
	bool Check_PARRYING(CCharacter* target, int& damage, int type);
	bool Check_AUTOGUARD(CCharacter* target, int& damage, int type, unsigned short skill);
	void Check_LG_REFLECTDAMAGE(CCharacter* target, int damage);
	void Check_SHIELDSPELL_DEF(CCharacter* target, int damage, int isRangeAttack, int type);
	void Check_REFLECTSHIELD(CCharacter* target, int damage, int isRangeAttack);
	void Check_DEATHBOUND(CCharacter* target, int& damage, LEFTDAMAGE& leftDamage, int par);
	bool Check_ElementalDefensiveEffect(CCharacter* target, int& damage, LEFTDAMAGE& leftDamage, int par);
	bool Check_NEUTRALBARRIER(CCharacter* target, int& damage, int isRangeAttack, int type);
	void Check_GRANITIC_ARMOR(int& damage);
	void Check_ASSUMPTIO2(int& damage, unsigned short skill);
	bool IsPhysicsAttackExceptionMiss(CCharacter* target, int a, int b);
	bool IsPhysicsAttackExceptionHit(CCharacter* target, int a);
public:
	void Check_LIGHTGUARD(CCharacter* target, int& damage);  // 0x5784f7, name ours
	void Check_ALL_LIGHTGUARD_Skill(CCharacter* target, int& damage, int in_SKID);  // 0x57fb10, name ours
	// the damage with both sides' percent for the skill; ASB7 writes this out at every place (0x4b8649, 0x4bd23b), name ours
	// in the damage's own width: 32 bits at 0x4dc0b7, 0x4d5cac and 0x4a5a25, 64 where the message's own number is used (0x47ee97)
	static __forceinline int ApplySkillDamagePercent(CActor* actor, CCharacter* target, unsigned short skill, int damage)
	{
		return (int)(CActorFormula_CommonSupport(actor).GetFinalDamageATKPercent_AfterApplyTargetMDEF(target, skill) * damage / 100.0);
	}
	static __forceinline __int64 ApplySkillDamagePercent(CActor* actor, CCharacter* target, unsigned short skill, __int64 damage)
	{
		return (__int64)((double)(CActorFormula_CommonSupport(actor).GetFinalDamageATKPercent_AfterApplyTargetMDEF(target, skill) * damage) / 100.0);
	}
	CActorFormula_CommonSupport() : m_actor(0) {}
	explicit CActorFormula_CommonSupport(CActor* actor) : m_actor(actor) {}
	CActor* m_actor;
};
