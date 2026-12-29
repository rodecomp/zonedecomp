// CNPCFormula_SkillAttackSupport (NPCFormula_SkillAttackSupport.cpp, base build PDB): an NPC's skill attack steps.
// It is two pointers (the base class' actor, the NPC), both the NPC the formula runs for.
#pragma once
#include "ActorFormula_CommonSupport.h"

class CNPC;
class CCharacter;
class CSkillTypeInfo;
struct SKILLATTACK_MSG;
struct PACKET_ZC_NOTIFY_SKILL2;

class CNPCFormula_SkillAttackSupport : public CActorFormula_CommonSupport
{
public:
	static bool IsEnableSkillAttack(CNPC* in_cpNPC, CCharacter* target, SKILLATTACK_MSG* msg);  // 0x45109a
	int GetSkillAttackDamage(CCharacter* target, int percent, int baseATK, int& property, int type, int isRangeAttack,
		SKILLATTACK_MSG* msg);
	bool Check_KAITE(CCharacter* target, int damage, PACKET_ZC_NOTIFY_SKILL2* packet, CSkillTypeInfo* info, int type);
	explicit CNPCFormula_SkillAttackSupport(CNPC* npc);

	CNPC* m_npc;
};

#include "NPC.h"
inline CNPCFormula_SkillAttackSupport::CNPCFormula_SkillAttackSupport(CNPC* npc) : CActorFormula_CommonSupport(npc), m_npc(npc) {}
