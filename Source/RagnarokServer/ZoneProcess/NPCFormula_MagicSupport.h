// CNPCFormula_MagicSupport (NPCFormula_MagicSupport.cpp, base build PDB): an NPC's magic damage formula steps.
// It is two pointers (the base class' actor, the NPC), both the NPC the formula runs for.
#pragma once
#include "ActorFormula_CommonSupport.h"

class CNPC;

class CNPCFormula_MagicSupport : public CActorFormula_CommonSupport
{
public:
	int GetMagicAtkerSTDValue(CCharacter* target, int a, int b);
	int GetMagicTargetSTDValue(CCharacter* target, int value, unsigned short skill, int b);
	int GetMagicTargetSKValue(CCharacter* target, int value, unsigned short skill);
	void ModifyMagicFinalATKPowerByTargetMDEF(CCharacter* target, int& damage);
	void ModifyMagicFinalATKPower_AfterApplyTargetMDEF(CCharacter* target, int& damage, unsigned short skill);
	explicit CNPCFormula_MagicSupport(CNPC* npc);

	CNPC* m_npc;
};

#include "NPC.h"
inline CNPCFormula_MagicSupport::CNPCFormula_MagicSupport(CNPC* npc) : CActorFormula_CommonSupport(npc), m_npc(npc) {}
