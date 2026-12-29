// ATTACK_INFO (base build PDB, 0x20 bytes): an attack's target and modifiers (CActor::GetAttackFinalDamage)
#pragma once

class CCharacter;

struct ATTACK_INFO
{
	CCharacter* target;
	int position;
	int skillProperty;
	int plusATTPowerPercent;
	int plusATTSuccessPercent;
	int calculateType;
	int isRangeAttack;
	unsigned short SKID;
	short skLevel;
	// OFFSET: 0x004BD2AC
	// FUNCTION: fn_04619
	ATTACK_INFO()  // 0x4bd2ac
		: target(NULL), position(2), skillProperty(0), plusATTPowerPercent(100), plusATTSuccessPercent(100), calculateType(1), isRangeAttack(0),
		SKID(0), skLevel(0)
	{
	}
};
