// ASB7 only: the family's skills, the Archbishop's Vituperatum and Convenio (5063-5073). Read from the
// ASB7 exe, 0x4a3d1e-0x4a4178, 0x4b9a18 and 0x4ba65f; the operations have Gravity's names, the helpers' names are
// ours. Included at the end of PCThirdJob.cpp, after PCSoulReaperAsb7.inc.
#include <algorithm>
#include "MAPMOVE_MSG.h"
#include "MyRect.h"
#include "CMyPoint.h"

// 0x4a3cf2: a client message for a skill
void SendZCSkillMsg(CPC* in_pPC, unsigned short in_SKID, int in_Msg)
{
#pragma pack(push, 1)
	struct { short PacketType; unsigned short SKID; int msg; } packet = { 0x7e6, in_SKID, in_Msg };
#pragma pack(pop)
	in_pPC->Send(sizeof(packet), (const char*)&packet);
}

namespace
{
struct WARP_AREA
{
	int x;
	int y;
	int xSize;
	int ySize;
};

struct IsInWarpArea
{
	CMyPoint m_Pos;

	explicit IsInWarpArea(const CMyPoint& in_Pos) : m_Pos(in_Pos) {}
	bool operator()(const WARP_AREA& in_Area) const
	{
		return abs(in_Area.x - m_Pos.x()) <= in_Area.xSize && abs(in_Area.y - m_Pos.y()) <= in_Area.ySize;
	}
};

struct IsInSkillArea
{
	CMyPoint m_Pos;

	explicit IsInSkillArea(const CMyPoint& in_Pos) : m_Pos(in_Pos) {}
	bool operator()(const CMyRect& in_Area) const { return in_Area.IsMyPoint(m_Pos); }
};
}  // namespace

// 0x4a645c: a walkable cell around another where no warp and no ground skill reaches, chosen at random
// OFFSET: 0x004A645C
// FUNCTION: fn_04482
std::pair<bool, CMyPoint> FindFreeCallPos(int in_xPos, int in_yPos, int in_Range, CMapRes* in_cpMapRes, bool in_WithCentre)
{
	std::vector<WARP_AREA> warps;
	const std::vector<CNPC*> warpNpcs = CCharacterMgr::GetObj()->GetWarpNpcList(in_cpMapRes);
	for (std::vector<CNPC*>::const_iterator it = warpNpcs.begin(); it != warpNpcs.end(); ++it)
	{
		CNPC* const npc = *it;
		WARP_AREA area;
		npc->GetParameterValue(VAR_CURXPOS, area.x);
		npc->GetParameterValue(VAR_CURYPOS, area.y);
		npc->GetParameterValue(VAR_NPCXSIZE, area.xSize);
		npc->GetParameterValue(VAR_NPCYSIZE, area.ySize);
		warps.push_back(area);
	}
	std::vector<CMyRect> skills;
	const CMyRect area(in_xPos - in_Range, in_yPos - in_Range, in_Range * 2 + 1, in_Range * 2 + 1);
	const std::vector<CSkill*> skillList = CCharacterMgr::GetObj()->GetSkillList(area, in_cpMapRes, NULL);
	for (std::vector<CSkill*>::const_iterator it = skillList.begin(); it != skillList.end(); ++it)
		skills.push_back((*it)->GetArea());
	std::vector<CMyPoint> cells = in_cpMapRes->GetMovableCells(in_xPos, in_yPos, in_Range, in_WithCentre);
	std::random_shuffle(cells.begin(), cells.end());
	for (std::vector<CMyPoint>::const_iterator cell = cells.begin(); cell != cells.end(); ++cell)
	{
		const CMyPoint pos = *cell;
		if (warps.end() != std::find_if(warps.begin(), warps.end(), IsInWarpArea(*cell)))
			continue;
		if (skills.end() != std::find_if(skills.begin(), skills.end(), IsInSkillArea(pos)))
			continue;
		return std::make_pair(true, pos);
	}
	return std::make_pair(false, CMyPoint(0, 0));
}

// 0x4a3d1e: the partner and the baby, those on the same map and in the same party
CActor::SKILL_RETURN CPCFriendClass::WE_CALLALLFAMILY(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WE_CALLALLFAMILY* cpSK_WE_CALLALLFAMILY = static_cast<SK_WE_CALLALLFAMILY*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WE_CALLALLFAMILY));
	if (in_cpPC->m_marriageInfo.partnerGID == 0)
		return CActor::SKILL_RETURN_FAIL;
	if (in_cpPC->GetMapRes() == NULL)
		return CActor::SKILL_RETURN_FAIL;
	if (in_cpPC->m_characterInfo.GroupID == 0)
		return CActor::SKILL_RETURN_FAIL;
	int x = 0;
	int y = 0;
	in_cpPC->GetParameterValue(VAR_CURXPOS, x);
	in_cpPC->GetParameterValue(VAR_CURYPOS, y);
	const std::pair<bool, CMyPoint> freePos = FindFreeCallPos(x, y, 0, in_cpPC->GetMapRes(), true);
	if (freePos.first == false)
	{
		SendZCSkillMsg(in_cpPC, SKID_WE_CALLALLFAMILY, 0xb89);
		return CActor::SKILL_RETURN_FAIL;
	}
	x = freePos.second.x();
	y = freePos.second.y();
	std::vector<unsigned long> family;
	family.push_back(in_cpPC->m_marriageInfo.partnerGID);
	if (in_cpPC->m_familyInfo.familyIndex > 0)
	{
		if (in_cpPC->m_familyInfo.baby == in_cpPC->GetCharacterID())
			return CActor::SKILL_RETURN_FAIL;
		family.push_back(in_cpPC->m_familyInfo.baby);
	}
	for (std::vector<unsigned long>::const_iterator it = family.begin(), end = family.end(); it != end; ++it)
	{
		CPC* member = CCharacterMgr::GetObj()->FindPCByGID(*it);
		if (member == NULL)
			continue;
		if (member->GetMapID() != in_cpPC->GetMapID())
			continue;
		if (member->m_characterInfo.GroupID != in_cpPC->m_characterInfo.GroupID)
			continue;
		MAPMOVE_MSG msg;
		memcpy_s(msg.mapName, sizeof(msg.mapName), in_cpPC->GetMapRes()->m_mapName, sizeof(msg.mapName));
		msg.type = 0;
		msg.xPos = (short)x;
		msg.yPos = (short)y;
		if (member->GetState() == CHARACTER_STATE_DEAD)
			continue;
		CCharacterMgr::GetObj()->SendMsg(NULL, member, CM_MAPMOVE, (int)&msg, 3, 0, MSGpar::CVar());
	}
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x4a40a1: raises a dead one of the family
CActor::SKILL_RETURN CPCFriendClass::WE_ONEFOREVER(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_WE_ONEFOREVER* cpSK_WE_ONEFOREVER = static_cast<const SK_WE_ONEFOREVER*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WE_ONEFOREVER));
	if (in_cpTarget->GetType() != PC_TYPE)
		return CActor::SKILL_RETURN_FAIL;
	CPC* target = static_cast<CPC*>(in_cpTarget);
	if (!target->IsDeadState() || in_cpPC->m_marriageInfo.partnerGID == 0)
		return CActor::SKILL_RETURN_FAIL;
	if (in_cpPC->m_familyInfo.familyIndex > 0)
	{
		if (in_cpPC->m_familyInfo.baby == in_cpPC->GetCharacterID()
			|| target->m_familyInfo.familyIndex != in_cpPC->m_familyInfo.familyIndex)
			return CActor::SKILL_RETURN_FAIL;
	}
	else if (target->GetCharacterID() != in_cpPC->m_marriageInfo.partnerGID)
		return CActor::SKILL_RETURN_FAIL;
	if (target->IsRightProperty(PROPERTY_UNDEAD) != 0)
		return CActor::SKILL_RETURN_FAIL;
	CCharacterMgr::GetObj()->SendMsg(in_cpPC, target, CM_RESURRECTION, 30, 0, 0, MSGpar::CVar());  // 0x4a4137
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	RLNotify(in_cpPC, target, in_Data);
	return CActor::SKILL_RETURN_SUCCESS;
}

namespace
{
// 0x4a30de: the family's members in the group
struct WE_CHEERUP_Operation : public SkillStuff::OperationCharacter_BT
{
	CPC* m_cpPC;
	int m_Time;
	int m_SKLevel;

	WE_CHEERUP_Operation(CPC* in_cpPC, int in_Time, int in_SKLevel) : m_cpPC(in_cpPC), m_Time(in_Time), m_SKLevel(in_SKLevel) {}
	virtual void operator()(CCharacter* in_cpCharacter) const
	{
		if (in_cpCharacter == m_cpPC || in_cpCharacter->GetType() != PC_TYPE)
			return;
		CPC* const member = static_cast<CPC*>(in_cpCharacter);
		if (member->m_characterInfo.GroupID != m_cpPC->m_characterInfo.GroupID
			|| member->m_familyInfo.familyIndex != m_cpPC->m_familyInfo.familyIndex)
			return;
		member->SetEffective(EFST_CHEERUP, m_Time, 1, 0, 0, 0);
		m_cpPC->NotifyUseSkill(SKID_WE_CHEERUP, member->GetAccountID(), m_cpPC->GetAccountID(), m_SKLevel, true);
	}
};
}

// 0x4a3f74: the child cheers the family's members in the group
CActor::SKILL_RETURN CPCFriendClass::WE_CHEERUP(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_WE_CHEERUP* cpSK_WE_CHEERUP = static_cast<SK_WE_CHEERUP*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WE_CHEERUP));
	if (in_cpPC->m_familyInfo.familyIndex == 0)
		return CActor::SKILL_RETURN_FAIL;
	if (in_cpPC->m_familyInfo.baby != in_cpPC->GetCharacterID())
		return CActor::SKILL_RETURN_FAIL;
	if (in_cpPC->GetMapRes() == NULL)
		return CActor::SKILL_RETURN_FAIL;
	if (in_cpPC->m_characterInfo.GroupID == 0)
		return CActor::SKILL_RETURN_FAIL;
	const WE_CHEERUP_Operation op(in_cpPC, cpSK_WE_CHEERUP->GetVAL2(in_Data.skLevel), in_Data.skLevel);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(in_cpPC->m_mapRes, in_cpPC->m_pathInfo.m_moveInfo.xPos,
		in_cpPC->m_pathInfo.m_moveInfo.yPos, cpSK_WE_CHEERUP->GetVAL1(in_Data.skLevel)), op);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	return CActor::SKILL_RETURN_SUCCESS;
}

namespace
{
// 0x4b92e0
struct AB_VITUPERATUM_Operation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;

	explicit AB_VITUPERATUM_Operation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	~AB_VITUPERATUM_Operation() {}
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor == NULL || m_cpPC == in_cpActor || in_cpActor->IsTarget(m_cpPC, 0) == 0)
			return;
		if (in_cpActor->GetParameterValue64(VAR_CLASS) == 4 || in_cpActor->GetParameterValue64(VAR_JOB) == 1288
			|| in_cpActor->GetParameterValue64(VAR_ISMAGICIMMUNE) != 0)
			return;
		const PARAMVALUE bodyState = in_cpActor->GetParameterValue64(VAR_BODYSTATE);
		if (bodyState == BODYSTATE_STONECURSE || bodyState == BODYSTATE_FREEZING)
			return;
		in_cpActor->SetEffective(EFST_LEXAETERNA, 9999, 1, 0, 0, 0);
		m_cpPC->NotifyUseSkill(SKID_AB_VITUPERATUM, in_cpActor->GetAccountID(), m_cpPC->GetAccountID(), 0, true);
	}
};
}

// 0x4ba65f: Lex Aeterna on everybody around the target
// OFFSET: 0x004BA65F
// FUNCTION: fn_04581
CActor::SKILL_RETURN CPCFriendClass::AB_VITUPERATUM(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_AB_VITUPERATUM* cpSK_AB_VITUPERATUM = static_cast<SK_AB_VITUPERATUM*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_AB_VITUPERATUM));
	if (cpSK_AB_VITUPERATUM == NULL)
		return CActor::SKILL_RETURN_FAIL;
	if (in_cpTarget->GetParameterValue64(VAR_ISMAGICIMMUNE) != 0)
		return CActor::SKILL_RETURN_FAIL_CONDITION;
	const PARAMVALUE bodyState = in_cpTarget->GetParameterValue64(VAR_BODYSTATE);
	if (bodyState == BODYSTATE_STONECURSE || bodyState == BODYSTATE_FREEZING)
		return CActor::SKILL_RETURN_FAIL_CONDITION;
	if (in_Data.spCost != 0)
	{
		if (!in_cpPC->IsExistItem(717, 1, true))
		{
			in_cpPC->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL_BLUEJAMSTONE);
			return CActor::SKILL_RETURN_FAIL_CONDITION;
		}
		in_cpPC->ConsumeItemByUseSkill(717, 1, true);
	}
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	const PARAMVALUE xPos = in_cpTarget->GetParameterValue64(VAR_CURXPOS);
	const PARAMVALUE yPos = in_cpTarget->GetParameterValue64(VAR_CURYPOS);
	const AB_VITUPERATUM_Operation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpTarget->GetMapRes(), xPos, yPos,
		cpSK_AB_VITUPERATUM->GetVAL1(in_Data.skLevel)), op);
	return CActor::SKILL_RETURN_SUCCESS;
}

namespace
{
// 0x4ba7f7, name ours: the living members of the group on the player's map
void PartyOperationInMap(CPC* in_cpPC, const SkillStuff::OperationCharacter_BT& in_Op, bool in_IncludeSelf)
{
	if (in_cpPC->m_groupMember.size() <= 0)
	{
		if (in_IncludeSelf && !in_cpPC->IsDeadState())
			in_Op(in_cpPC);
		return;
	}
	for (std::list<unsigned long>::const_iterator it = in_cpPC->m_groupMember.begin(); it != in_cpPC->m_groupMember.end(); ++it)
	{
		CPC* const member = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(*it, PC_TYPE));
		if (member != NULL && in_cpPC->m_characterInfo.mapID == member->m_characterInfo.mapID && member->IsDeadState() != true)
			in_Op(member);
	}
}

// 0x4b8ef6
struct AB_CONVENIO_Operation : public SkillStuff::OperationCharacter_BT
{
	CPC* m_cpPC;
	int m_xPos;
	int m_yPos;

	AB_CONVENIO_Operation(CPC* in_cpPC, int in_xPos, int in_yPos) : m_cpPC(in_cpPC), m_xPos(in_xPos), m_yPos(in_yPos) {}
	// OFFSET: 0x004B8C1C
	// FUNCTION: fn_04552
	~AB_CONVENIO_Operation() {}
	virtual void operator()(CCharacter* in_cpCharacter) const
	{
		if (in_cpCharacter->GetType() != PC_TYPE || m_cpPC == in_cpCharacter)
			return;
		CPC* const member = static_cast<CPC*>(in_cpCharacter);
		if (member->m_characterInfo.bCallConfig == true)
			return;
		member->CloseGuildStore(false);
		MAPMOVE_MSG msg = { 0 };
		memcpy_s(msg.mapName, sizeof(msg.mapName), m_cpPC->GetMapName(), sizeof(msg.mapName));
		msg.xPos = (short)m_xPos;
		msg.yPos = (short)m_yPos;
		msg.type = 0;
		CCharacterMgr::GetObj()->SendMsg(NULL, member, CM_MAPMOVE, (int)&msg, 3, 0, MSGpar::CVar());
	}
};
}

// 0x4b9a18: the group's master calls the members on the map
// OFFSET: 0x004B9A18
// FUNCTION: fn_04570
CActor::SKILL_RETURN CPCFriendClass::AB_CONVENIO(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	if (in_cpPC->m_characterInfo.isGroupMaster == 0)
		return CActor::SKILL_RETURN_FAIL;
	PARAMVALUE xPos = in_cpPC->GetParameterValue64(VAR_CURXPOS);
	PARAMVALUE yPos = in_cpPC->GetParameterValue64(VAR_CURYPOS);
	const std::pair<bool, CMyPoint> freePos = FindFreeCallPos((int)xPos, (int)yPos, 0, in_cpPC->m_mapRes, true);
	if (freePos.first == false)
		return CActor::SKILL_RETURN_FAIL;
	xPos = freePos.second.x();
	yPos = freePos.second.y();
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	const AB_CONVENIO_Operation op(in_cpPC, (int)xPos, (int)yPos);
	PartyOperationInMap(in_cpPC, op, false);
	return CActor::SKILL_RETURN_SUCCESS;
}

namespace
{
// 0x4a432b
struct MC_LOUD_Operation : public SkillStuff::Operation_BT
{
	mutable std::vector<CActor*> m_List;

	virtual void operator()(CActor* in_cpActor) const { m_List.push_back(in_cpActor); }
};

int VAL1(const MSG_TYPE_SKILLDATA& in_Data) { return SkillValue(in_Data.SKID, 0x2719, in_Data.skLevel); }
int VAL2(const MSG_TYPE_SKILLDATA& in_Data) { return SkillValue(in_Data.SKID, 0x271a, in_Data.skLevel); }
int VAL3(const MSG_TYPE_SKILLDATA& in_Data) { return SkillValue(in_Data.SKID, 0x272c, in_Data.skLevel); }
int VAL4(const MSG_TYPE_SKILLDATA& in_Data) { return SkillValue(in_Data.SKID, 0x272d, in_Data.skLevel); }
}  // namespace

// 0x4a449b: the group around, or the player alone
// OFFSET: 0x004A449B
// FUNCTION: fn_04460
CActor::SKILL_RETURN CPC::MC_LOUD(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_MC_LOUD* cpSK_MC_LOUD = static_cast<SK_MC_LOUD*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MC_LOUD));
	this->ReduceSPByUseSkill(in_Data.spCost);
	MC_LOUD_Operation op;
	SkillStuff::PartyOperation(this, 15, op, true);
	const int level = in_Data.skLevel;
	for (std::vector<CActor*>::const_iterator it = op.m_List.begin(); it != op.m_List.end(); ++it)
	{
		CActor* const actor = *it;
		int immune = 0;
		actor->GetParameterValue(VAR_ISMAGICIMMUNE, immune);
		if (immune != 0)
			continue;
		actor->SetEffective(EFST_SHOUT, 300000, 4, 30, 0, 0);
		if (actor->GetType() == PC_TYPE)
			static_cast<CPC*>(actor)->NotifyUseSkill(SKID_MC_LOUD, actor->GetAccountID(), actor->GetAccountID(), this == actor ? level : -1, true);
	}
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x4b7197
// OFFSET: 0x004B7197
// FUNCTION: fn_04536
CActor::SKILL_RETURN CPCFriendClass::RG_BACKSTAP(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_RG_BACKSTAP* cpSK_RG_BACKSTAP = static_cast<SK_RG_BACKSTAP*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RG_BACKSTAP));
	SKILLATTACK_MSG msg;
	msg.SKID = (unsigned short)in_Data.SKID;
	msg.targetAID = in_cpTarget->GetAccountID();
	msg.actionType = ACTION_SKILL;
	msg.m_HitCount = 1;
	msg.m_SKLevel = (short)in_Data.skLevel;
	msg.skLevel = (short)in_Data.skLevel;
	msg.m_Cell1 = (short)in_cpPC->m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)in_cpPC->m_pathInfo.m_moveInfo.yPos;
	CITP* const weapon = in_cpPC->GetITPEquipedWeapon();
	int percent = cpSK_RG_BACKSTAP->GetATKPercent(in_Data.skLevel);
	if (weapon != NULL)
	{
		if (weapon->GetClass() == WEAPONTYPE_BOW)
			percent /= 2;
		if (weapon->GetClass() == WEAPONTYPE_SHORTSWORD)
			msg.m_HitCount = 2;
	}
	CActor::SKILL_RETURN result = CActor::SKILL_RETURN_FAIL;
	PosInfo targetPos;
	targetPos.x = (int)in_cpTarget->GetParameterValue64(VAR_CURXPOS);
	targetPos.y = (int)in_cpTarget->GetParameterValue64(VAR_CURYPOS);
	PosInfo ownPos;
	ownPos.x = (int)in_cpPC->GetParameterValue64(VAR_CURXPOS);
	ownPos.y = (int)in_cpPC->GetParameterValue64(VAR_CURYPOS);
	PosInfo behind;
	const int dir = in_cpPC->GetDirection(ownPos, targetPos);
	in_cpPC->GetForwardPosition(targetPos.x, targetPos.y, dir, 1, behind);
	if (targetPos.x == behind.x && targetPos.y == behind.y)
	{
		in_cpPC->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL_POS);
	}
	else if ((in_cpPC->GetMapRes()->GetTileInfo(behind.x, behind.y) & 1) != 0)
	{
		in_cpPC->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL_POS);
	}
	else
	{
		in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
		in_cpPC->OnMoveStop(behind.x, behind.y, 1, false);
		static_cast<CActor*>(in_cpPC)->SkillAttack(&msg, percent, cpSK_RG_BACKSTAP->GetVAL1(in_Data.skLevel), false);
		result = CActor::SKILL_RETURN_SUCCESS;
	}
	return result;
}

namespace
{
// 0x43f489, the same as other skills'
struct KN_BOWLINGBASH_Operation : public SkillStuff::OperationCharacter_BT
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;

	explicit KN_BOWLINGBASH_Operation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CCharacter* in_cpCharacter) const
	{
		if (in_cpCharacter->IsTarget(m_cpPC, 0) != 0 && m_cpPC != in_cpCharacter)
			m_List.push_back(in_cpCharacter);
	}

	// 0x451a5e: a two-handed sword strikes more often where more stand
	void final(int in_SKLevel, int in_ATKPercent, int in_Distance) const
	{
		if (m_List.empty())
			return;
		PosInfo ownPos;
		ownPos.x = (int)m_cpPC->GetParameterValue64(VAR_CURXPOS);
		ownPos.y = (int)m_cpPC->GetParameterValue64(VAR_CURYPOS);
		int hits = 2;
		CITP* const weapon = m_cpPC->GetITPEquipedWeapon();
		if (weapon != NULL && 3 == weapon->GetClass())
		{
			if (m_List.size() >= 4)
				hits = 4;
			else if (m_List.size() >= 2)
				hits = 3;
		}
		for (std::vector<CCharacter*>::const_iterator it = m_List.begin(); it != m_List.end(); ++it)
		{
			CCharacter* const target = *it;
			SKILLATTACK_MSG msg;
			msg.SKID = SKID_KN_BOWLINGBASH;
			msg.srcAID = m_cpPC->GetAccountID();
			msg.targetAID = target->GetAccountID();
			msg.actionType = ACTION_SPLASH;
			msg.m_SKLevel = (short)in_SKLevel;
			msg.skLevel = (short)in_SKLevel;
			msg.m_HitCount = (short)hits;
			PosInfo targetPos;
			targetPos.x = (int)target->GetParameterValue64(VAR_CURXPOS);
			targetPos.y = (int)target->GetParameterValue64(VAR_CURYPOS);
			PosInfo pushed;
			m_cpPC->GetPushedPosition(ownPos, targetPos, in_Distance, pushed);
			msg.m_Cell1 = (short)pushed.x;
			msg.m_Cell2 = (short)pushed.y;
			if (static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, in_ATKPercent, 100, false) != 0)
				CCharacterMgr::GetObj()->SendMsg(m_cpPC, target, CM_KNOCKBACK, pushed.x, pushed.y, 1, MSGpar::CVar());
		}
	}
};
}

// 0x451905
// OFFSET: 0x00451905
// FUNCTION: fn_02579
CActor::SKILL_RETURN CPCFriendClass::KN_BOWLINGBASH(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_KN_BOWLINGBASH* cpSK_KN_BOWLINGBASH = static_cast<SK_KN_BOWLINGBASH*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_KN_BOWLINGBASH));
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	const PARAMVALUE xPos = in_cpTarget->GetParameterValue64(VAR_CURXPOS);
	const PARAMVALUE yPos = in_cpTarget->GetParameterValue64(VAR_CURYPOS);
	const int range = cpSK_KN_BOWLINGBASH->GetVAL1(in_Data.skLevel);
	const KN_BOWLINGBASH_Operation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(in_cpPC->m_mapRes, xPos, yPos, range), op);
	const int distance = cpSK_KN_BOWLINGBASH->GetVAL2(in_Data.skLevel);
	op.final(in_Data.skLevel, cpSK_KN_BOWLINGBASH->GetATKPercent(in_Data.skLevel), distance);
	in_cpPC->SetEffective(EFST_NOEQUIPWEAPON, 1000, 1, 0, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x45c53c
// OFFSET: 0x0045C53C
// FUNCTION: fn_02751
CActor::SKILL_RETURN CPCFriendClass::GS_TRACKING(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_GS_TRACKING* cpSK_GS_TRACKING = static_cast<const SK_GS_TRACKING*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GS_TRACKING));
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyUseSkill(SKID_GS_TRACKING, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_GS_TRACKING;
	msg.m_SKLevel = (short)in_Data.skLevel;
	msg.skLevel = (short)in_Data.skLevel;
	msg.srcAID = in_cpPC->GetAccountID();
	msg.actionType = ACTION_SKILL;
	msg.m_HitCount = 1;
	msg.msgtype = 0;
	msg.m_Cell1 = (short)in_cpPC->m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)in_cpPC->m_pathInfo.m_moveInfo.yPos;
	msg.targetAID = in_cpTarget->GetAccountID();
	static_cast<CActor*>(in_cpPC)->SkillAttack(&msg, cpSK_GS_TRACKING->GetATKPercent(in_Data.skLevel), 100, false);
	in_cpPC->m_pcBattle.CheckConsumedArrow(in_cpPC->ConsumeEquipedArrow(1));
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x45c299
// OFFSET: 0x0045C299
// FUNCTION: fn_02749
CActor::SKILL_RETURN CPCFriendClass::GS_RAPIDSHOWER(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_GS_RAPIDSHOWER* cpSK_GS_RAPIDSHOWER = static_cast<const SK_GS_RAPIDSHOWER*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GS_RAPIDSHOWER));
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyUseSkill(SKID_GS_RAPIDSHOWER, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_GS_RAPIDSHOWER;
	msg.m_SKLevel = (short)in_Data.skLevel;
	msg.skLevel = (short)in_Data.skLevel;
	msg.srcAID = in_cpPC->GetAccountID();
	msg.m_HitCount = 5;
	msg.m_Flag = 1;
	msg.actionType = ACTION_SKILL;
	msg.msgtype = 0;
	msg.m_Cell1 = (short)in_cpPC->m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)in_cpPC->m_pathInfo.m_moveInfo.yPos;
	msg.targetAID = in_cpTarget->GetAccountID();
	static_cast<CActor*>(in_cpPC)->SkillAttack(&msg, cpSK_GS_RAPIDSHOWER->GetATKPercent(in_Data.skLevel), 100, false);
	in_cpPC->m_pcBattle.CheckConsumedArrow(in_cpPC->ConsumeEquipedArrow(1));
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x45b9b3
// OFFSET: 0x0045B9B3
// FUNCTION: fn_02742
CActor::SKILL_RETURN CPCFriendClass::GS_DUST(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_GS_DUST* cpSK_GS_DUST = static_cast<const SK_GS_DUST*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GS_DUST));
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyUseSkill(SKID_GS_DUST, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_GS_DUST;
	msg.m_SKLevel = (short)in_Data.skLevel;
	msg.skLevel = (short)in_Data.skLevel;
	msg.srcAID = in_cpPC->GetAccountID();
	msg.actionType = ACTION_SKILL;
	msg.msgtype = 0;
	msg.m_Cell1 = (short)in_cpPC->m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)in_cpPC->m_pathInfo.m_moveInfo.yPos;
	msg.targetAID = in_cpTarget->GetAccountID();
	if (static_cast<CActor*>(in_cpPC)->SkillAttack(&msg, cpSK_GS_DUST->GetATKPercent(in_Data.skLevel), 100, false) != 0)
		in_cpPC->KnuckBack(in_cpTarget, (short)cpSK_GS_DUST->GetVAL1(in_Data.skLevel), 150, 1);
	in_cpPC->m_pcBattle.CheckConsumedArrow(in_cpPC->ConsumeEquipedArrow(1));
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x45bb0c: blinds the player
// OFFSET: 0x0045BB0C
// FUNCTION: fn_02743
CActor::SKILL_RETURN CPCFriendClass::GS_FULLBUSTER(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_GS_FULLBUSTER* cpSK_GS_FULLBUSTER = static_cast<const SK_GS_FULLBUSTER*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GS_FULLBUSTER));
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyUseSkill(SKID_GS_FULLBUSTER, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_GS_FULLBUSTER;
	msg.m_SKLevel = (short)in_Data.skLevel;
	msg.skLevel = (short)in_Data.skLevel;
	msg.srcAID = in_cpPC->GetAccountID();
	msg.actionType = ACTION_SKILL;
	msg.msgtype = 0;
	msg.m_Cell1 = (short)in_cpPC->m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)in_cpPC->m_pathInfo.m_moveInfo.yPos;
	msg.targetAID = in_cpTarget->GetAccountID();
	static_cast<CActor*>(in_cpPC)->SkillAttack(&msg, cpSK_GS_FULLBUSTER->GetATKPercent(in_Data.skLevel), 100, false);
	static_cast<CActor*>(in_cpPC)->SetHandicapState(HEALTH_BLIND, in_cpPC, cpSK_GS_FULLBUSTER->GetVAL1(in_Data.skLevel), 0, 0, 0, 0);
	in_cpPC->m_pcBattle.CheckConsumedArrow(in_cpPC->ConsumeEquipedArrow(2));
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x45c0de: by the kind of gun
// OFFSET: 0x0045C0DE
// FUNCTION: fn_02748
CActor::SKILL_RETURN CPCFriendClass::GS_PIERCINGSHOT(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_GS_PIERCINGSHOT* cpSK_GS_PIERCINGSHOT = static_cast<const SK_GS_PIERCINGSHOT*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GS_PIERCINGSHOT));
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyUseSkill(SKID_GS_PIERCINGSHOT, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_GS_PIERCINGSHOT;
	msg.m_SKLevel = (short)in_Data.skLevel;
	msg.skLevel = (short)in_Data.skLevel;
	msg.srcAID = in_cpPC->GetAccountID();
	msg.actionType = ACTION_SKILL;
	msg.m_HitCount = 1;
	msg.msgtype = 1;
	msg.m_Cell1 = (short)in_cpPC->m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)in_cpPC->m_pathInfo.m_moveInfo.yPos;
	msg.targetAID = in_cpTarget->GetAccountID();
	int percent = 0;
	const short weaponType = in_cpPC->m_pcitemInventoryMgr.GetEquipedWeaponType();
	if (18 == weaponType)
		percent = cpSK_GS_PIERCINGSHOT->GetVAL2(in_Data.skLevel);
	else if (17 == weaponType)
		percent = cpSK_GS_PIERCINGSHOT->GetVAL1(in_Data.skLevel);
	msg.par1 = in_cpPC->GetNormalAttackPower(in_cpTarget, 1, SKID_GS_PIERCINGSHOT, 0, 0, 1) * percent / 100;
	if (static_cast<CActor*>(in_cpPC)->SkillAttack(&msg, 100, 100, false) != 0)
		static_cast<CActor*>(in_cpPC)->SetHandicapState(HEALTH_BLOODING, in_cpTarget, cpSK_GS_PIERCINGSHOT->GetVAL3(in_Data.skLevel), 0, 0, 0, 0);
	in_cpPC->m_pcBattle.CheckConsumedArrow(in_cpPC->ConsumeEquipedArrow(1));
	return CActor::SKILL_RETURN_SUCCESS;
}

namespace
{
// the list 0x43f489, the attack 0x45eebf
struct GS_SPREADATTACK_Operation : public SkillStuff::OperationCharacter_BT
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;
	explicit GS_SPREADATTACK_Operation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (in_cpTarget->IsTarget(m_cpPC, 0) != 0 && m_cpPC != in_cpTarget)
			m_List.push_back(in_cpTarget);
	}

	void SkillAttack(int in_SKLevel) const
	{
		static const SK_GS_SPREADATTACK* cpSK_GS_SPREADATTACK = static_cast<const SK_GS_SPREADATTACK*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GS_SPREADATTACK));
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_GS_SPREADATTACK;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_HitCount = 1;
		msg.srcAID = m_cpPC->GetAccountID();
		for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CCharacter* target = *iter;
			int xPos = 0;
			int yPos = 0;
			target->GetParameterValue(VAR_CURXPOS, xPos);
			target->GetParameterValue(VAR_CURYPOS, yPos);
			msg.m_Cell1 = (short)xPos;
			msg.m_Cell2 = (short)yPos;
			msg.targetAID = target->GetAccountID();
			const int percent = cpSK_GS_SPREADATTACK->GetATKPercent(in_SKLevel);
			static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, percent, 100, false);
		}
	}
};
}  // namespace

// 0x45c3dc
// OFFSET: 0x0045C3DC
// FUNCTION: fn_02750
CActor::SKILL_RETURN CPCFriendClass::GS_SPREADATTACK(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_GS_SPREADATTACK* cpSK_GS_SPREADATTACK = static_cast<const SK_GS_SPREADATTACK*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GS_SPREADATTACK));
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyUseSkill(SKID_GS_SPREADATTACK, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	int xPos = 0;
	int yPos = 0;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, xPos);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, yPos);
	GS_SPREADATTACK_Operation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(in_cpPC->GetMapRes(), xPos, yPos,
		cpSK_GS_SPREADATTACK->GetVAL1(in_Data.skLevel)), op);
	op.SkillAttack(in_Data.skLevel);
	in_cpPC->m_pcBattle.CheckConsumedArrow(in_cpPC->ConsumeEquipedArrow(5));
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x45bf0e: once more ends it
// OFFSET: 0x0045BF0E
// FUNCTION: fn_02746
CActor::SKILL_RETURN CPCFriendClass::GS_MADNESSCANCEL(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_GS_MADNESSCANCEL* cpSK_GS_MADNESSCANCEL = static_cast<const SK_GS_MADNESSCANCEL*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GS_MADNESSCANCEL));
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->m_pcSkill.MinusSpirits(cpSK_GS_MADNESSCANCEL->GetNeedCoinCount(in_Data.skLevel));
	if (in_cpPC->GetEffective(EFST_GS_MADNESSCANCEL, 0) != 0)
		in_cpPC->ResetEffective(EFST_GS_MADNESSCANCEL, 0);
	else
		in_cpPC->SetEffective(EFST_GS_MADNESSCANCEL, cpSK_GS_MADNESSCANCEL->GetVAL1(in_Data.skLevel),
			cpSK_GS_MADNESSCANCEL->GetVAL4(in_Data.skLevel), cpSK_GS_MADNESSCANCEL->GetVAL3(in_Data.skLevel), 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x45c01b
// OFFSET: 0x0045C01B
// FUNCTION: fn_02747
CActor::SKILL_RETURN CPCFriendClass::GS_MAGICALBULLET(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_GS_MAGICALBULLET* cpSK_GS_MAGICALBULLET = static_cast<const SK_GS_MAGICALBULLET*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GS_MAGICALBULLET));
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->m_pcSkill.MinusSpirits(cpSK_GS_MAGICALBULLET->GetNeedCoinCount(in_Data.skLevel));
	in_cpPC->SetEffective(EFST_GS_MAGICAL_BULLET, cpSK_GS_MAGICALBULLET->GetVAL1(in_Data.skLevel), 1, 0, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// 0x45bc60: the unit by the bullet that is equipped
// OFFSET: 0x0045BC60
// FUNCTION: fn_02744
CActor::SKILL_RETURN CPCFriendClass::GS_GROUNDDRIFT(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_GS_GROUNDDRIFT* cpSK_GS_GROUNDDRIFT = static_cast<const SK_GS_GROUNDDRIFT*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GS_GROUNDDRIFT));
	in_cpPC->NotifyGroundSkillUsing((unsigned short)in_Data.SKID, (short)in_Data.skLevel, (short)in_Data.xPos, (short)in_Data.yPos, timeGetTime());
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	IVItItem* bullet = in_cpPC->m_pcitemInventoryMgr.GetEquipedArrow();
	if (bullet != NULL)
	{
		int unit = 0;
		switch (bullet->GetID())
		{
		case 13228: unit = 194; break;
		case 13229: unit = 190; break;
		case 13230: unit = 193; break;
		case 13231: unit = 192; break;
		case 13232: unit = 191; break;
		default: unit = 264; break;
		}
		in_cpPC->m_pcBattle.CheckConsumedArrow(in_cpPC->ConsumeEquipedArrow(1));
		CCharacterMgr::GetObj()->CreateSkill3(unit, in_cpPC->GetMapRes(), in_Data.xPos, in_Data.yPos,
			CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), -1, in_cpPC->GetAccountID(),
			cpSK_GS_GROUNDDRIFT->GetVAL1(in_Data.skLevel) + timeGetTime(), (short)in_Data.skLevel, SKID_GS_GROUNDDRIFT, 1, 0, 0);
	}
	return CActor::SKILL_RETURN_SUCCESS;
}

namespace
{
// the list 0x43f489, the attack 0x45ecf8: the property and the harm by the unit
struct GS_GROUNDDRIFT_Operation : public SkillStuff::OperationCharacter_BT
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;
	explicit GS_GROUNDDRIFT_Operation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (in_cpTarget->IsTarget(m_cpPC, 0) != 0 && m_cpPC != in_cpTarget)
			m_List.push_back(in_cpTarget);
	}

	void SkillAttack(int in_SKLevel, int in_Unit) const
	{
		static const SK_GS_GROUNDDRIFT* cpSK_GS_GROUNDDRIFT = static_cast<const SK_GS_GROUNDDRIFT*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GS_GROUNDDRIFT));
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_GS_GROUNDDRIFT;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_HitCount = 1;
		msg.srcAID = m_cpPC->GetAccountID();
		int property = PROPERTY_NOTHING;
		int state = 0;
		bool isKnockBack = false;
		switch (in_Unit)
		{
		case 190: state = 3; property = PROPERTY_WIND; break;
		case 191: state = 10; property = PROPERTY_DARKNESS; break;
		case 192: state = 6; property = PROPERTY_POISON; break;
		case 193: state = 2; property = PROPERTY_WATER; break;
		case 194: isKnockBack = true; property = PROPERTY_FIRE; break;
		}
		for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CCharacter* target = *iter;
			int xPos = 0;
			int yPos = 0;
			target->GetParameterValue(VAR_CURXPOS, xPos);
			target->GetParameterValue(VAR_CURYPOS, yPos);
			msg.m_Cell1 = (short)xPos;
			msg.m_Cell2 = (short)yPos;
			msg.targetAID = target->GetAccountID();
			msg.Property = (char)property;
			const int percent = cpSK_GS_GROUNDDRIFT->GetATKPercent(in_SKLevel);
			if (static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, percent, 100, false) == 0)
				continue;
			if (isKnockBack)
				m_cpPC->KnockBack(target, 3);
			else if (state != 0)
				static_cast<CActor*>(m_cpPC)->SetHandicapState(state, target, 500, 0, 0, 0, 0);
		}
	}
};
}  // namespace

// 0x45be05
// OFFSET: 0x0045BE05
// FUNCTION: fn_02745
void CPCFriendClass::GS_GROUNDDRIFT_OnTouched(int in_xPos, int in_yPos, CPC* in_cpPC, unsigned long in_SkillAID, int in_Level, int in_Unit)
{
	static const SK_GS_GROUNDDRIFT* cpSK_GS_GROUNDDRIFT = static_cast<const SK_GS_GROUNDDRIFT*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GS_GROUNDDRIFT));
	GS_GROUNDDRIFT_Operation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(in_cpPC->GetMapRes(), in_xPos, in_yPos,
		cpSK_GS_GROUNDDRIFT->GetVAL2(in_Level)), op);
	op.SkillAttack(in_Level, in_Unit);
	CCharacterMgr::GetObj()->SendMsg(in_cpPC, in_SkillAID, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
}

// 0x4b8788: from a held blade the held one is struck with half as much again
// OFFSET: 0x004B8788
// FUNCTION: fn_04548
int CPCFriendClass::MO_FINGEROFFENSIVE(CPC* in_cpPC, unsigned long in_TargetAID, int in_Level, int in_HitCount)
{
	static SK_MO_FINGEROFFENSIVE* cpSK_MO_FINGEROFFENSIVE = static_cast<SK_MO_FINGEROFFENSIVE*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MO_FINGEROFFENSIVE));
	if (cpSK_MO_FINGEROFFENSIVE != NULL)
	{
		int ATKPercent = cpSK_MO_FINGEROFFENSIVE->GetATKPercent(in_Level);
		unsigned long targetAID = in_cpPC->GetEffective(EFST_BLADESTOP, 0);
		if (targetAID != 0)
		{
			if (targetAID != in_TargetAID)
				return CActor::SKILL_RETURN_FAIL;
			in_cpPC->ResetEffective(EFST_BLADESTOP, 0);
			ATKPercent = (int)((float)ATKPercent * 1.5f);
		}
		else
			targetAID = in_TargetAID;
		SKILLATTACK_MSG attack;
		attack.targetAID = targetAID;
		attack.SKID = SKID_MO_FINGEROFFENSIVE;
		attack.m_HitCount = (short)in_HitCount;
		attack.m_SKLevel = (short)in_Level;
		attack.skLevel = (short)in_Level;
		attack.m_Cell1 = (short)in_cpPC->m_pathInfo.m_moveInfo.xPos;
		attack.m_Cell2 = (short)in_cpPC->m_pathInfo.m_moveInfo.yPos;
		attack.actionType = ACTION_SKILL;
		attack.m_Flag = 1;
		if (in_cpPC->SkillAttack(&attack, ATKPercent, 100, false) != 0)
			in_cpPC->m_pcSkill.MinusSpirits(cpSK_MO_FINGEROFFENSIVE->GetVAL1(in_Level));
	}
	return CActor::SKILL_RETURN_SUCCESS;
}

namespace
{
// 0x4a4d89
struct HW_GRAVITATIONoperation : public SkillStuff::OperationCharacter_BT
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;

	explicit HW_GRAVITATIONoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CCharacter* in_cpCharacter) const
	{
		if (in_cpCharacter->IsTarget(m_cpPC, 0) == 0 || m_cpPC == in_cpCharacter)
			return;
		int monsterClass;
		in_cpCharacter->GetParameterValue(VAR_CLASS, monsterClass);
		if (monsterClass == 4)
			return;
		int bodyState = BODYSTATE_NORMAL;
		in_cpCharacter->GetParameterValue(VAR_BODYSTATE, bodyState);
		if (bodyState == BODYSTATE_IMPRISON)
			CCharacterMgr::GetObj()->SendMsg(m_cpPC, in_cpCharacter, CM_SETINVINCIBLE, 500, SKID_HW_GRAVITATION, 0, MSGpar::CVar());
		else
			m_List.push_back(in_cpCharacter);
	}

	// 0x4b1df6
	void final(int in_SKLevel, int in_ATKPercent, int in_HitCount) const
	{
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_HW_GRAVITATION;
		msg.actionType = ACTION_SPLASH;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.m_Cell1 = (short)m_cpPC->m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_cpPC->m_pathInfo.m_moveInfo.yPos;
		msg.Property = 0;
		msg.srcAID = m_cpPC->GetAccountID();
		msg.m_HitCount = (short)in_HitCount;
		for (std::vector<CCharacter*>::const_iterator it = m_List.begin(); it != m_List.end(); ++it)
		{
			int percent = in_ATKPercent;
			int job;
			(*it)->GetParameterValue(VAR_JOB, job);
			if (job == JT_EMPELIUM)
				percent = m_cpPC->GetGuildSkillLevel(SKID_GD_APPROVAL) >= 1 ? 400 : 0;
			if ((*it)->GetType() == NPC_MOB_TYPE && percent > 1)
			{
				if (static_cast<CNPC*>(*it)->IsMustDamageOne(0, 1))
					percent = 1;
			}
			CCharacter* target = *it;
			msg.targetAID = target->GetAccountID();
			std::vector<CSkill*> skills;
			CCharacterMgr::GetObj()->GetSkillList((int)target->GetParameterValue64(VAR_CURXPOS), (int)target->GetParameterValue64(VAR_CURYPOS),
				skills, NULL, target->GetMapRes());
			for (std::vector<CSkill*>::const_iterator skill = skills.begin(); skill != skills.end(); ++skill)
			{
				CSkill* ground = *skill;
				if (SKID_SA_LANDPROTECTOR == ground->GetSKID() && !CSkill::IsIgnoreLANDPROTECTOR(SKID_HW_GRAVITATION))
					return;  // the others are spared too
				if (SKID_SU_CN_POWDERING == ground->GetSKID())
					CCharacterMgr::GetObj()->SendMsg(NULL, ground, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
			}
			static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, percent, 100, false);
		}
	}
};
}

// 0x4a7f48's own part: Gravitation Field strikes once, when it is cast; no gemstone
void CPCFriendClass::HW_GRAVITATION(CPC* in_cpPC, int in_xPos, int in_yPos, int in_Level, int in_Hits)
{
	const int value = g_skillTypeInfoMgr.SendMsg(NULL, SKID_HW_GRAVITATION, SM_GETINFO_SKILL, in_Level, 0, 0, MSGpar::CVar());
	const int clevel = RLLevelOf(in_cpPC) > 100 ? RLLevelOf(in_cpPC) : 100;
	const int percent = (int)(clevel / 100.0 * value);
	const HW_GRAVITATIONoperation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(in_cpPC->m_mapRes, in_xPos, in_yPos, 2), op);
	op.final(in_Level, percent, in_Hits);
}

// 0x4b832b: without the spheres it needs nothing happens; no SP is taken
// OFFSET: 0x004B832B
// FUNCTION: fn_04545
CActor::SKILL_RETURN CPCFriendClass::MO_BLADESTOP(CPC* in_cpPC, const MSG_TYPE4_FIVEDWORD& in_Data)
{
	if (in_cpPC->GetEffective(EFST_BLADESTOP, 0) > 0)
		return CActor::SKILL_RETURN_SUCCESS;
	static SK_MO_BLADESTOP* cpSK_MO_BLADESTOP = static_cast<SK_MO_BLADESTOP*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MO_BLADESTOP));
	if (cpSK_MO_BLADESTOP != NULL)
	{
		const int level = (int)in_Data.data5;
		const int spirits = cpSK_MO_BLADESTOP->GetNeedSpiritCount(level);
		const int time = cpSK_MO_BLADESTOP->GetReadyTime(level);
		if (spirits > in_cpPC->m_pcSkill.GetNumOfSpirits())
			return CActor::SKILL_RETURN_FAIL_CONDITION;
		in_cpPC->m_pcSkill.MinusSpirits(spirits);
		in_cpPC->SetEffective(EFST_BLADESTOPREADY, time, level, 0, 0, 0);
	}
	return CActor::SKILL_RETURN_SUCCESS;
}
