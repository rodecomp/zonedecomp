// CPCFormula_SkillAttackSupport (PCFormula_SkillAttackSupport.cpp, base build PDB): a player's skill attack steps.
// It is two pointers (the base class' actor, the player), both the player the formula runs for.
#pragma once
#include "ActorFormula_CommonSupport.h"

class CPC;
class CCharacter;
class CSkillTypeInfo;
struct SKILLATTACK_MSG;
struct PACKET_ZC_NOTIFY_SKILL2;

class CPCFormula_SkillAttackSupport : public CActorFormula_CommonSupport
{
public:
	static bool IsEnableSkillAttack(CPC* in_cpPC, CCharacter* target, SKILLATTACK_MSG* msg);  // 0x457b0d
	int GetSkillAttackProperty(SKILLATTACK_MSG* msg, CSkillTypeInfo* info);
	int GetSkillAttackPattern(SKILLATTACK_MSG* msg, CSkillTypeInfo* info);
	int GetSkillAttackDamage(CCharacter* target, int percent, int hitPercent, int& property, int type, int isRangeAttack,
		SKILLATTACK_MSG* msg);
	bool Check_KAITE(CCharacter* target, int damage, PACKET_ZC_NOTIFY_SKILL2* packet, CSkillTypeInfo* info, int type);
	void InsertSkillAttackCommandQueue(CCharacter* target, SKILLATTACK_MSG* msg, int damage, int b, int c, int d);
	explicit CPCFormula_SkillAttackSupport(CPC* pc) : CActorFormula_CommonSupport(reinterpret_cast<CActor*>(pc)), m_pc(pc) {}
private:
	// GetSkillAttackDamage's two halves, names ours
	int GetGivenSkillAttackDamage(CCharacter* target, int percent, int hitPercent, int& property, int type, int isRangeAttack,
		SKILLATTACK_MSG* msg);  // 0x57fda7
	int GetFormulaSkillAttackDamage(CCharacter* target, int percent, int hitPercent, int property, int type, int isRangeAttack,
		SKILLATTACK_MSG* msg);  // 0x57fee1
	int GetSkillAttackDamageCalculateType(CCharacter* target, SKILLATTACK_MSG* msg, const bool in_isRange);
public:
	CPC* m_pc;
};
