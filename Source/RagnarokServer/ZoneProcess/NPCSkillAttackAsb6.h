// ASB6 only (AEGIS_ASB6_LOGIC): the monster skills that the base build has not (NPCSkillAttackAsb6.inc). In ASB6 they are
// members of a class without data of its own: every one gets the monster and none reads `this`. The names are ours.
#pragma once
#include <utility>

class CCharacter;
class CNPC;
struct SKILLATTACK_MSG;

// ASB7 has them as members of CNPC (0x5513c1-0x55f0bd: the monster is `this`); the class is ASB6's
#define AEGIS_NPCSKILL(in_Npc, in_Func, ...) (in_Npc)->in_Func(__VA_ARGS__)
