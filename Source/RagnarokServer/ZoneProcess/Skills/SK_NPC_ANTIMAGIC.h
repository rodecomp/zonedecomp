// SK_NPC_ANTIMAGIC: a skill's type information (base build PDB; inline functions from its copies in SkillTypeBaseInfo, generated
#pragma once

#include "SkillTypeInfo2.h"
#include "../SkillTableAsb7.h"

class SK_NPC_ANTIMAGIC : public CSkillTypeInfo2
{
public:
	// OFFSET: 0x0046C39B
	// FUNCTION: fn_03149
	int GetValue(const int in_Level)  // 0x46c39b, name ours
	{
		static STRUCT_SK_INTVALUE* const table = (STRUCT_SK_INTVALUE*)GetInfo(0x2719);
		return table->value.GetValue(in_Level - 1);
	}
	// OFFSET: 0x0046C227
	// FUNCTION: fn_03146
	int GetValue2(const int in_Level)  // 0x46c227, name ours
	{
		static STRUCT_SK_INTVALUE* const table = (STRUCT_SK_INTVALUE*)GetInfo(0x2719);
		return table->value.GetValue(in_Level - 1);
	}
	// OFFSET: 0x0046C493
	// FUNCTION: fn_03151
	int GetLifeTime(const int in_Level)  // 0x46c493, name ours
	{
		static STRUCT_SK_INTVALUE* const table = (STRUCT_SK_INTVALUE*)GetInfo(0x271a);
		return table->value.GetValue(in_Level - 1);
	}
};
