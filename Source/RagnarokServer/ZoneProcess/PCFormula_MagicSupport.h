// CPCFormula_MagicSupport (PCFormula_MagicSupport.cpp, base build PDB): a player's magic damage formula steps. Two
// pointers, the base class' actor and the player (both the player the formula runs for).
#pragma once
#include "ActorFormula_CommonSupport.h"

class CPC;

class CPCFormula_MagicSupport : public CActorFormula_CommonSupport
{
public:
	void PreWork_BeforeGetMagicFinalDamage(CCharacter* target, int& damage, int skill);
	int GetMagicItemPower();
	void ModifyMagicBaseATKPower(int& power);
	int GetMagicAtkerSTDValue(CCharacter* target, int value, int a);
	int GetMagicTargetSTDValue(CCharacter* target, int value, unsigned short skill, int a);
	int GetMagicAtkerSKValue(CCharacter* target, int value, unsigned short skill);
	int GetMagicTargetSKValue(CCharacter* target, int value, unsigned short skill);  // folded with CNPCFormula_MagicSupport's
	void ModifyMagicFinalATKPowerByTargetMDEF(CCharacter* target, int& damage);
	void ModifyMagicFinalATKPower_AfterApplyTargetMDEF(CCharacter* target, int& damage, unsigned short skill);
	explicit CPCFormula_MagicSupport(CPC* pc);

	CPC* m_pc;
};

#include "PC.h"
inline CPCFormula_MagicSupport::CPCFormula_MagicSupport(CPC* pc) : CActorFormula_CommonSupport(pc), m_pc(pc) {}
