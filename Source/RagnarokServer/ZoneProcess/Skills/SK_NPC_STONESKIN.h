// SK_NPC_STONESKIN: a skill's type information (base build PDB; inline functions from its copies in SkillTypeBaseInfo, generated
#pragma once

#include "SkillTypeInfo2.h"
#include "../SkillTableAsb7.h"

class SK_NPC_STONESKIN : public CSkillTypeInfo2
{
public:
	// OFFSET: 0x0046C31F
	// FUNCTION: fn_03148
	int GetValue(const int in_Level)  // 0x46c31f, name ours
	{
		static STRUCT_SK_INTVALUE* const table = (STRUCT_SK_INTVALUE*)GetInfo(0x2719);
		return table->value.GetValue(in_Level - 1);
	}
	// OFFSET: 0x0046C2A3
	// FUNCTION: fn_03147
	int GetValue2(const int in_Level)  // 0x46c2a3, name ours
	{
		static STRUCT_SK_INTVALUE* const table = (STRUCT_SK_INTVALUE*)GetInfo(0x2719);
		return table->value.GetValue(in_Level - 1);
	}
	// OFFSET: 0x0046C50F
	// FUNCTION: fn_03152
	int GetLifeTime(const int in_Level)  // 0x46c50f, name ours
	{
		static STRUCT_SK_INTVALUE* const table = (STRUCT_SK_INTVALUE*)GetInfo(0x271a);
		return table->value.GetValue(in_Level - 1);
	}
};
