// CPCFormula_CommonSupport (PCFormula_CommonSupport.cpp, base build PDB): the formula helpers a player's physical and
// magic formulas share. Two pointers, the base class' actor and the player. Signatures and access from the base
// build's mangled names (formula45 #238, formula48 #246).
#pragma once
#include "ActorFormula_CommonSupport.h"

class CPC;

class CPCFormula_CommonSupport : public CActorFormula_CommonSupport
{
public:
	void Check_MonsterType(CCharacter* target, int& damage, LEFTDAMAGE& leftDamage, unsigned short skill, bool isMagic);
	void Check_MAPPROPERTY(CCharacter* target, int& damage, LEFTDAMAGE& leftDamage, int isRangeAttack,
		unsigned short skill, bool isMagic);
	bool Check_BASILICA(CCharacter* target, int& damage);
	bool Check_DIMENSION(int& damage);  // 0x5799ac, name ours
	bool Check_MAGICROD(CCharacter* target, int& damage, unsigned short skill, short level);
	bool Check_TAEKWONCLASS_DODGE(CCharacter* target, int& damage, int a);
	bool Check_First(CCharacter* attacker, int& damage);  // called at 0x57947e; an empty function that says no, name ours
	bool Check_DEVOTION(CCharacter* target, int& damage, int a, int b, unsigned long& c, unsigned short skill);
	bool Check_SHADOWFORM(CCharacter* target, int& damage, int a, int b, unsigned long& c, unsigned short skill);
	bool Check_WATER_SCREEN(CCharacter* target, int& damage, int a, int b, unsigned long& c, unsigned short skill);
	void ProcessAtkerEffectByAttack(CCharacter* target, int damage, int isRangeAttack, bool isSkill);
	void ProcessTargetEffectByAttacked(CCharacter* target, int& damage, int isRangeAttack, int type, int skill,
		int property);
	explicit CPCFormula_CommonSupport(CPC* pc);
private:
	void Check_SetHandicapStateByAttack(CCharacter* target, int isRangeAttack, bool isSkill);
	void Check_SNATCHER(CCharacter* target, int isRangeAttack, bool isSkill);
	void Check_MELTDOWN(CCharacter* target);
	void Check_AtkerSTDByAttack(CCharacter* target);
	void Check_STAR(CCharacter* target);
	void Check_STONEHARDSKIN(CCharacter* target, int a, int b);
	void Check_ENERGYCOAT(CCharacter* target, int& damage);
	void Check_SWORDREJECT(CCharacter* target, int& damage);
	void Check_POISONREACT(CCharacter* target);
	void Check_NINJA(CCharacter* target, int& damage);
	void Check_SetHandicapStateByAttacked(CCharacter* target, int damage);
	void Check_PYROCLASTIC(CCharacter* target, int isRangeAttack, bool isSkill);
public:
	CPC* m_pc;
};

#include "PC.h"
inline CPCFormula_CommonSupport::CPCFormula_CommonSupport(CPC* pc) : CActorFormula_CommonSupport(pc), m_pc(pc) {}
