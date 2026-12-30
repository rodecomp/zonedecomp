// ASB7 only: the operations of its skills over the characters around a cell.
#pragma once
#include <vector>
class CActor;
class CCharacter;
class CMapRes;

// what the skills that destroy an ice wall may hit: an actor, or the skill unit of an ice wall (0x451f16, 0x45b902,
// 0x4c28b1, 0x4ce1d4); needs Skill.h, SkillID.h and ZoneEnums.h
#define AEGIS_ACTOR_OR_ICEWALL(ch) ((ch)->GetType() == SKILL_TYPE \
	? SKID_WZ_ICEWALL == reinterpret_cast<CSkill*>(ch)->GetSKID() : (ch)->IsActor() != 0)

namespace SkillStuff
{
const std::vector<CCharacter*> GetNeighborCharacterList(CMapRes* in_cpMapRes, int in_xPos, int in_yPos, int in_Range);

// all characters for an operation that is written for actors; the operation asks AEGIS_ACTOR_OR_ICEWALL; name ours
inline const std::vector<CActor*>& AsActors(const std::vector<CCharacter*>& in_List)
{
	return reinterpret_cast<const std::vector<CActor*>&>(in_List);
}

struct Operation_BT
{
	virtual void operator()(CActor*) const = 0;
};
const std::vector<CActor*> GetNeighborActorList(CMapRes* in_cpMapRes, int in_xPos, int in_yPos, int in_Range);
// OFFSET: 0x004400E9
// FUNCTION: fn_02046
inline void ForEachActor(const std::vector<CActor*>& in_List, const Operation_BT& in_Operation)
{
	for (std::vector<CActor*>::const_iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
		in_Operation(*iter);
}

struct Operation_BT_V2
{
	virtual void operator()(CCharacter*) const = 0;
};
// FOLDED: fn_02046
inline void ForEachActor(const std::vector<CCharacter*>& in_List, const Operation_BT_V2& in_Operation)
{
	for (std::vector<CCharacter*>::const_iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
		in_Operation(*iter);
}
}  // namespace SkillStuff
