// Actor3rd1_RuneKnight.obj: the Rune Knight's skills that have a unit of their own (base build PDB; Wind Cutter,
// Ignition Break, Sonic Wave). Death Bound, Dragon Howling and Giant Growth are declared in Actor.h but not defined here.
// Logic read from the cut; the double constants are reconstructed.
#include "../shared/AegisChanges.h"
#include "GameNames.h"
#include "PC.h"
#include "CharacterMgr.h"
#include "MapRes.h"
#include "PosInfo.h"
#include "SkillID.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfoMgr.h"
#include "SKILLATTACK_MSG.h"
#include "MSG_TYPE.h"
#include "PCItemInventoryMgr.h"
#include "ZoneEnums.h"
#include "ZoneProcessStuff.h"
#include "Skills/SK_RK_SONICWAVE.h"
#include "Skills/SK_RK_WINDCUTTER.h"
#include "Skills/SK_RK_IGNITIONBREAK.h"
#include <vector>

namespace SkillStuff
{
const std::vector<CActor*> GetNeighborActorList(CMapRes* in_cpMapRes, int in_xPos, int in_yPos, int in_Range);
}

namespace SkillStuff
{
// the functor the skills hand to an area; the 2013 RTTI names it as the base of every *operation
class Operation_BT
{
public:
	virtual void operator()(CActor* in_cpActor) const = 0;
};
// name ours: Gravity's code walks the list that GetNeighborActorList returns in an inlined helper
inline void ForEachActor(const std::vector<CActor*>& in_List, const Operation_BT& in_Operation)
{
	for (std::vector<CActor*>::const_iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
		in_Operation(*iter);
}
}

namespace
{
struct RK_IGNITIONBREAKoperation : public SkillStuff::Operation_BT
{
	CActor* self;
	int x;
	int y;
	int level;
	int d1;
	int d2;
	int d3;
	int extra;
	virtual void operator()(CActor* target) const
	{
		if (self == target || !target->IsTarget(self, 0))
			return;
		SKILLATTACK_MSG m;
		m.SKID = SKID_RK_IGNITIONBREAK;
		m.targetAID = target->GetAccountID();
		m.m_SKLevel = (short)level;
		m.skLevel = (short)level;
		m.m_Cell1 = (short)x;
		m.m_Cell2 = (short)y;
		m.actionType = ACTION_SPLASH;
		int tx = 0;
		int ty = 0;
		target->GetParameterValue(VAR_CURXPOS, tx);
		target->GetParameterValue(VAR_CURYPOS, ty);
		int dx = abs(x - tx);
		int dy = abs(y - ty);
		if (dx <= 1 && dy <= 1)
			self->SkillAttack(&m, extra + d1, 100, false);
		else if (dx <= 3 && dy <= 3)
			self->SkillAttack(&m, extra + d2, 100, false);
		else if (dx <= 5 && dy <= 5)
			self->SkillAttack(&m, extra + d3, 100, false);
	}
	RK_IGNITIONBREAKoperation(CActor* const in_self, const int in_x, const int in_y, const int in_level, const int in_d1,
		const int in_d2, const int in_d3, const int in_extra)
		: self(in_self), x(in_x), y(in_y), level(in_level), d1(in_d1), d2(in_d2), d3(in_d3), extra(in_extra)
	{
	}
};
}

// OFFSET: 0x0056F51F
// FUNCTION: fn_07647
CActor::SKILL_RETURN CActor::RK_WINDCUTTER(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_RK_WINDCUTTER* cpSK_RK_WINDCUTTER = (SK_RK_WINDCUTTER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RK_WINDCUTTER);
	ReduceSPByUseSkill(in_Data.spCost);
	PosInfo pos;
	pos.x = in_Data.xPos;
	pos.y = in_Data.yPos;
	MSG_TYPE1_TWODWORD msg;
	msg.data1 = SKID_RK_WINDCUTTER;
	msg.data2 = in_Data.skLevel;
	int v = 0;
	GetParameterValue(VAR_CLEVEL, v);
	int dmg = ((in_Data.skLevel + 2) * v * 50) / 100;
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), SKID_RK_WINDCUTTER, in_Data.skLevel);
	SplashAttack2(dmg, pos, 1, 2, 6, &msg, 1, 100, 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x0056F248
// FUNCTION: fn_07645
CActor::SKILL_RETURN CActor::RK_IGNITIONBREAK(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_RK_IGNITIONBREAK* cpSK_RK_IGNITIONBREAK = (SK_RK_IGNITIONBREAK*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RK_IGNITIONBREAK);
	ReduceSPByUseSkill(in_Data.spCost);
	Broadcast_ZC_NOTIFY_SKILL2(GetAccountID(), SKID_RK_IGNITIONBREAK, in_Data.skLevel);
	int v = 0;
	GetParameterValue(VAR_CLEVEL, v);
	float f = (float)((double)(v - 100) / 100.0 + 1.0);
	const int d1 = (int)((float)(in_Data.skLevel * 300) * f);
	const int d2 = (int)((float)(in_Data.skLevel * 250) * f);
	const int d3 = (int)((float)(in_Data.skLevel * 200) * f);
	int extra = 0;
	int prop = GetWeaponProperty(2, 0);
	if (prop == 0 && GetType() == 0)
		((CPC*)this)->m_pcitemInventoryMgr.GetBlacksmithWeaponProperty(2, prop);
	if (prop == 3)
		extra = in_Data.skLevel * 100;
	int x = 0;
	int y = 0;
	GetParameterValue(VAR_CURXPOS, x);
	GetParameterValue(VAR_CURYPOS, y);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(m_mapRes, x, y, 5),
		RK_IGNITIONBREAKoperation(this, x, y, in_Data.skLevel, d1, d2, d3, extra));
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x0056F429
// FUNCTION: fn_07646
CActor::SKILL_RETURN CActor::RK_SONICWAVE(CCharacter* in_Target, MSG_TYPE_SKILLDATA* in_Data, SKILLATTACK_MSG* in_Msg)
{
	static SK_RK_SONICWAVE* cpSK_RK_SONICWAVE = (SK_RK_SONICWAVE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RK_SONICWAVE);
	ReduceSPByUseSkill(in_Data->spCost);
	int v;
	v = (int)GetParameterValue64(VAR_CLEVEL);
	const int dmg = (int)((((float)v - 100.0f) / 100.0f + 1.0f) * (float)((in_Data->skLevel + 7) * 100));
	in_Msg->m_Flag = 1;
	in_Msg->m_HitCount = 3;
	return SkillAttack(in_Msg, dmg, in_Data->skLevel * 7 + 100, false) == 1 ? SKILL_RETURN_SUCCESS : SKILL_RETURN_FAIL;
}
