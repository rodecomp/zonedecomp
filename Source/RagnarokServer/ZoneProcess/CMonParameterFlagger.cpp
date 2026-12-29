#include "CMonParameterFlagger.h"
#include <new>
#include <stdio.h>

namespace
{
struct FLAG_NAME
{
	char name[68];
	unsigned int flag;
};

const FLAG_NAME g_flagNames[] = {  // 0x945008
	{ "SIZE_SMALL", 0x10 },
	{ "SIZE_MEDIUM", 0x20 },
	{ "SIZE_LARGE", 0x40 },
	{ "GENUS_HUMAN", 0x80 },
	{ "GENUS_ANIMAL", 0x100 },
	{ "GENUS_INSECT", 0x200 },
	{ "GENUS_FISH", 0x400 },
	{ "GENUS_PLANT", 0x800 },
	{ "GENUS_DEMON", 0x1000 },
	{ "GENUS_ANGEL", 0x2000 },
	{ "GENUS_UNDEAD", 0x4000 },
	{ "GENUS_NOTHING", 0x8000 },
	{ "GENUS_DRAGON", 0x10000 },
	{ "INTRINSIC_WATER", 0x20000 },
	{ "INTRINSIC_WIND", 0x40000 },
	{ "INTRINSIC_GROUND", 0x80000 },
	{ "INTRINSIC_FIRE", 0x100000 },
	{ "INTRINSIC_DARKNESS", 0x200000 },
	{ "INTRINSIC_SAINT", 0x400000 },
	{ "INTRINSIC_POISON", 0x800000 },
	{ "INTRINSIC_TELEKINESIS", 0x1000000 },
	{ "INTRINSIC_NOTHING", 0x2000000 },
	{ "INTRINSIC_UNDEAD", 0x4000000 },
	{ "PLAYER_KILL", 0x8000000 },  // no monster gets it
};
}

CMonParameterFlagger* CMonParameterFlagger::m_cpSelf = NULL;

// OFFSET: 0x0044AFBA
// FUNCTION: fn_02420
CMonParameterFlagger::CMonParameterFlagger() : m_isOK(false)
{
	m_isOK = true;
}

// OFFSET: 0x0044B053
// FUNCTION: fn_02422
bool CMonParameterFlagger::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new(std::nothrow) CMonParameterFlagger;
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_isOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x0044B0C7
// FUNCTION: fn_02423
void CMonParameterFlagger::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0044B0EC
// FUNCTION: fn_02424
bool CMonParameterFlagger::InitFlagTable()
{
	m_flagTable.clear();
	int i = (int)(sizeof(g_flagNames) / sizeof(g_flagNames[0]));
	do
	{
		--i;
		m_flagTable.insert(std::pair<const char*, unsigned int>(g_flagNames[i].name, g_flagNames[i].flag));
	} while (i != 0);
	return !m_flagTable.empty();
}

// OFFSET: 0x0044B172
// FUNCTION: fn_02426
unsigned int CMonParameterFlagger::GetFlag(const char* in_pName) const
{
	std::map<std::string, unsigned int>::const_iterator iter = m_flagTable.find(in_pName);
	if (m_flagTable.end() == iter)
		return 0;
	return iter->second;
}

// OFFSET: 0x0044B1C3
// FUNCTION: fn_02427
unsigned int CMonParameterFlagger::GetMonsterFlag(int in_Job) const
{
	std::map<unsigned long, unsigned int>::const_iterator iter = m_monster.find(in_Job);
	return iter != m_monster.end() ? iter->second : 0;
}

// OFFSET: 0x0044B1F8
// FUNCTION: fn_02428
bool CMonParameterFlagger::SetMonsterFlag(unsigned long in_Job, int in_Property, int in_Scale, int in_Race)
{
	unsigned int flag = 0;
	switch (in_Property % 10)  // the tens are the property's level
	{
	case 0: flag = 0x2000000; break;
	case 1: flag = 0x20000; break;
	case 2: flag = 0x80000; break;
	case 3: flag = 0x100000; break;
	case 4: flag = 0x40000; break;
	case 5: flag = 0x800000; break;
	case 6: flag = 0x400000; break;
	case 7: flag = 0x200000; break;
	case 8: flag = 0x1000000; break;
	case 9: flag = 0x4000000; break;
	}
	switch (in_Scale)
	{
	case 0: flag |= 0x10; break;
	case 1: flag |= 0x20; break;
	case 2: flag |= 0x40; break;
	}
	switch (in_Race)  // nothing, undead, animal, plant, insect, fish, demon, human, angel, dragon
	{
	case 0: flag |= 0x8000; break;
	case 1: flag |= 0x4000; break;
	case 2: flag |= 0x100; break;
	case 3: flag |= 0x800; break;
	case 4: flag |= 0x200; break;
	case 5: flag |= 0x400; break;
	case 6: flag |= 0x1000; break;
	case 7: flag |= 0x80; break;
	case 8: flag |= 0x2000; break;
	case 9: flag |= 0x10000; break;
	}
	if (flag == 0)
	{
		printf("!! ERROR TYPE IS ZERO\n");  // 0x44b38f
		return false;
	}
	m_monster.insert(std::make_pair(in_Job, flag));
	return true;
}
