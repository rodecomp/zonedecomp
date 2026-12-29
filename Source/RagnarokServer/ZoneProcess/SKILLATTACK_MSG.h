// SKILLATTACK_MSG: a skill attack's message (base build PDB, 0x30 bytes). The members the Warlock's skills touch
// keep their names (m_SKLevel is the PDB's level, m_HitCount its count, m_Cell1/2 its xPos/yPos, m_Flag its isDivide,
// m_Kind its isEnableDirectPath); the others are the PDB's.
#pragma once

#include "../shared/AegisChanges.h"
#include "GameNames.h"
struct SKILLATTACK_MSG
{
	// another order there (constructor 0x43dd6d; 0x4d3664 fills nearly all of it), and the damage has 64 bits
	short msgtype;  // +0
	unsigned long targetAID;  // +0x4 (0x4511e7, 0x457cd0 find the target by it)
	unsigned long srcAID;  // +0x8 (0x4511e7: the attacker, unless it is 0)
	unsigned short SKID;  // +0xc
	short skLevel;  // +0xe
	short m_SKLevel;  // +0x10
	char Property;  // +0x12
	short m_Cell1;  // +0x14
	short m_Cell2;  // +0x16
	int m_Flag;  // +0x18
	short m_HitCount;  // +0x1c
	__int64 par1;  // +0x20
	int finalDamage;  // +0x28
	unsigned char actionType;  // +0x2c
	char m_Kind;  // +0x2d
	bool bSilenceSkill;  // +0x2e

	// CharSkill.cpp: +8, +0x14, +0x18, +0x20, +0x24, +0x28 zero, +0xe 1, +0x26 1, +0x2c 0xff00
	SKILLATTACK_MSG();
};

// OFFSET: 0x0043DD6D
// FUNCTION: fn_01933
inline SKILLATTACK_MSG::SKILLATTACK_MSG()
{
	msgtype = 0;
	targetAID = 0;
	srcAID = 0;
	SKID = 0;
	skLevel = 0;
	m_SKLevel = 0;
	Property = -1;
	m_Cell1 = 0;
	m_Cell2 = 0;
	m_Flag = 0;
	m_HitCount = 1;
	par1 = 0;
	finalDamage = 0;
	actionType = ACTION_ATTACK;
	m_Kind = 1;
	bSilenceSkill = false;
}

class CSkillTypeInfo;

// what a skill attack's skill says of it (0x4516b8, 0x458192); name and members ours
struct SKILLATTACK_INFO
{
	CSkillTypeInfo* m_pInfo;  // +0
	bool m_isRangeAttack;  // +0x4
	int m_Pattern;  // +0x8
	int m_Property;  // +0xc
	bool m_isEnable;  // +0x10
	SKILLATTACK_INFO(CSkillTypeInfo* in_pInfo, bool in_isRangeAttack, int in_Pattern, int in_Property, bool in_isEnable)
		: m_pInfo(in_pInfo), m_isRangeAttack(in_isRangeAttack), m_Pattern(in_Pattern), m_Property(in_Property), m_isEnable(in_isEnable) {}
};
