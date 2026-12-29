// CollideInfo (base build PDB, 8 bytes): a character's section before a collide splash pushed it (CPC's and CNPC's
// CollideSplashAttack fill a map of them, keyed by the character, and move each one's section afterwards).
#pragma once
#include <vector>

class CCharacter;

struct CollideInfo
{
	std::vector<CCharacter*>* sectionList;  // +0
	int count;  // +4
};
