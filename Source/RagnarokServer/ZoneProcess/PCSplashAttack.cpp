// PCSplashAttack.obj: CPC's splash attacks (the skill damage to every target in an area, the push splash, the collide
// splash) and their helpers (base build PDB). The logic is read from the base build's object; the compiler picks the
// registers.
#include "AegisChanges.h"
#include "GameNames.h"
#include "PC.h"
#include "ActorFormula_CommonSupport.h"
#include "NPC.h"
#include "CharacterMgr.h"
#include "CharSkill.h"
#include "MapRes.h"
#include "SectionMgr.h"
#include "MSGpar.h"
#include "PosInfo.h"
#include "CollideInfo.h"
#include "SKILLATTACK_MSG.h"
#include "MSG_TYPE.h"
#include "ZoneEnums.h"
#include "ZoneProcessStuff.h"
#include "Character.h"
#include "SkillTypeInfoMgr.h"
#include "Skills/SK_LG_OVERBRAND_BRANDISH.h"
#include "Skills/SK_NC_FLAMELAUNCHER.h"
#include "Skills/SK_NC_COLDSLOWER.h"
#include "Skills/SK_RK_WINDCUTTER.h"
#include <math.h>
#include "ExpParameter.h"
#include "NpcPet.h"
#include "Skill.h"
#include "PCBattle.h"
#include "PCSkill.h"
#include "PCPacketHandlerPackets.h"
#include "Skills/SK_RA_FIRINGTRAP.h"
#include "Skills/SK_RA_ICEBOUNDTRAP.h"
#include "Skills/SK_SR_EARTHSHAKER.h"
#include "Skills/SK_LG_EARTHDRIVE.h"
#include "Skills/SK_LG_RAYOFGENESIS.h"
#include "Skills/SK_LG_TRAMPLE.h"
#include "Skills/SK_WL_JACKFROST.h"
#include "Skills/SK_WL_FROSTMISTY.h"
#include "CBigMonster.h"
#include "PCFormula_CommonSupport.h"
#define g_characterMgr (*CCharacterMgr::GetObj())
#include <windows.h>
#include <timeapi.h>
#include <algorithm>
#include <list>
#include <map>
#include <vector>
#include <stdlib.h>
#include <string.h>

// Skill-info pointers this unit defines and assigns (globals in the base build).
SK_LG_OVERBRAND_BRANDISH* cpSK_LG_OVERBRAND_BRANDISH;

extern int g_backpedalTable[][2];

namespace SkillStuff
{
const std::vector<CCharacter*> GetNeighborCharacterList(CMapRes* in_cpMapRes, int in_xPos, int in_yPos, int in_Range);
}  // namespace SkillStuff

namespace
{
// The cursed circle's target states (the monster types it may hit)
__declspec(noinline) bool IsTargetSR_CURSEDCIRCLE(int in_Type)
{
	switch (in_Type)
	{
	case 0:
	case 5:
	case 7:
	case 8:
	case 9:
	case 10:
	case 13:
		return true;
	}
	return false;
}

// Overbrand's brandish hits a player only while it has no cart-bound state and skips a homunculus-like type's guard
bool CheckLG_OVERBRAND_BRANDISH(int in_SKID, CCharacter* const in_cpTarget)
{
	if (in_SKID != SKID_LG_OVERBRAND_BRANDISH)
		return true;
	if (in_cpTarget->GetType() == PC_TYPE)
	{
		if (((CPC*)in_cpTarget)->m_pcBattle.m_optionInfo.neverKnockBack > 0)
			return false;
	}
	else if (in_cpTarget->GetType() == NPC_MOB_TYPE && ((CNPC*)in_cpTarget)->m_characterInfo._class == 1)
		return false;
	return true;
}

// A character in a splash area and the index of its cell
class lcMySplashCH
{
public:
	lcMySplashCH(CCharacter* in_ch, int in_idx) : m_ch(in_ch), m_idx(in_idx) {}
	virtual ~lcMySplashCH() {}
	CCharacter* m_ch;
	int m_idx;
};

// A cell of a splash area and its index
class lcMySplashCell
{
public:
	bool operator==(const lcMySplashCell& in_other) const { return m_x == in_other.m_x && m_y == in_other.m_y; }
	lcMySplashCell(int in_x, int in_y, int in_idx) : m_x(in_x), m_y(in_y), m_idx(in_idx) {}
	virtual ~lcMySplashCell() {}
	int m_x;
	int m_y;
	int m_idx;
};

std::vector<lcMySplashCH> GetSplashAttackCHList(CPC* in_cpPC, int in_Kind, PosInfo in_From, PosInfo in_To, int in_Dist,
	int in_Range)
{
	CMapRes* mapRes = in_cpPC->m_mapRes;
	std::vector<lcMySplashCH> result;
	std::vector<lcMySplashCell> cells;
	{
		std::vector<CSplashCellPosInfo> raw = GetCharSkill()->GetSplashCells(in_Kind, in_From, in_To, in_Dist, in_Range);
		int idx = 0;
		for (std::vector<CSplashCellPosInfo>::iterator it = raw.begin(); it != raw.end(); ++it, ++idx)
		{
			if (it->m_bCheck == false || mapRes->IsMovableCell(it->m_x, it->m_y))
				cells.push_back(lcMySplashCell(it->m_x, it->m_y, idx));
		}
	}
	const std::vector<CCharacter*> list = SkillStuff::GetNeighborCharacterList(mapRes, in_From.x, in_From.y, in_Range);
	for (std::vector<CCharacter*>::const_iterator it = list.begin(); it != list.end(); ++it)
	{
		CCharacter* ch = *it;
		if (ch == (CCharacter*)in_cpPC)
			continue;
		if (!ch->IsTarget((CCharacter*)in_cpPC, 0))
			continue;
		int x = 0;
		int y = 0;
		ch->GetParameterValue(VAR_CURXPOS, x);
		ch->GetParameterValue(VAR_CURYPOS, y);
		std::vector<lcMySplashCell>::iterator cell = std::find(cells.begin(), cells.end(), lcMySplashCell(x, y, 0));
		if (cell != cells.end())
			result.push_back(lcMySplashCH(ch, cell->m_idx));
	}
	return result;
}
}
  // namespace

// The percent of a skill's damage to every other player near a cell (the implicit splash)

// OFFSET: 0x0052819E
// FUNCTION: fn_06272
void CPC::SplashImplicitAttack(int in_Percent, short in_x, short in_y, int in_Range, unsigned long in_ExcludeAID, bool in_IsHeal)
{
	if (m_mapRes == NULL)
		return;
	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	m_mapRes->m_sectionMgr.GetNeighborhoodSections(in_x, in_y, in_Range, &sections);
	std::vector<CPC*> list;
	for (int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* section = sections.section[i];
		if (section == NULL)
			continue;
		std::vector<CCharacter*>::iterator it = section->begin();
		while (it != section->end())
		{
			CCharacter* ch = *it++;
			if (ch == NULL)
				continue;
			if (ch->GetAccountID() == this->GetAccountID())
				continue;
			if (ch->GetType() != PC_TYPE)
				continue;
			if (ch->GetAccountID() == in_ExcludeAID)
				continue;
			if (!this->IsTarget(this, 0))
				continue;
			PosInfo pos;
			ch->GetParameterValue(VAR_CURXPOS, pos.x);
			ch->GetParameterValue(VAR_CURYPOS, pos.y);
			if (abs(in_x - pos.x) > in_Range || abs(in_y - pos.y) > in_Range)
				continue;
			list.push_back(static_cast<CPC*>(ch));
		}
	}
	for (std::vector<CPC*>::iterator it = list.begin(); it != list.end(); ++it)
	{
		CPC* ch = *it;
		if (ch == NULL)
			continue;
		unsigned long aid = ch->GetAccountID();
		PACKET_ZC_NOTIFY_ACT3 packet = { 0 };
		packet.PacketType = HEADER_ZC_NOTIFY_ACT3;
		packet.GID = m_characterInfo.accountID;
		packet.targetGID = aid;
		packet.action = 0;
		packet.attackMT = this->GetAttackMotionTime();
		int attackedMT;
		ch->GetParameterValue(VAR_ATTACKEDMT, attackedMT);
		packet.attackedMT = attackedMT;
		COMMAND_QUEUE cmd;
		if (in_IsHeal)
		{
			packet.IsSPDamage = 1;
			int value = 0;
			cmd.commandID = IMPLICIT_ATTACKED_SP_IN;
			ch->GetParameterValue(8, value);
			packet.damage = (int)(float)(value * in_Percent / 100.0);
		}
		else
		{
			int value = 0;
			cmd.commandID = IMPLICIT_ATTACKED_HP_IN;
			ch->GetParameterValue(6, value);
			packet.damage = (int)(float)(value * in_Percent / 100.0);
			const int limitPercent = ch->GetEffective(EFST_ALL_LIGHTGUARD, 0);
			if (limitPercent > 0)
			{
				const int limit = (int)__max(1.0, limitPercent * value / 100.0);
				packet.damage = __min(limit, packet.damage);
			}
		}
		cmd.executionTime = timeGetTime() + packet.attackMT + 10;
		cmd.sender = m_characterInfo.accountID;
		cmd.par1 = packet.damage;
		cmd.par2 = aid;
		ch->InsertCommand(&cmd);
		CCharacterMgr::GetObj()->SendMsg(NULL, this, CM_SEND_DAMAGEPACKET, sizeof(packet), (int)&packet, 0, MSGpar::CVar());
	}
}

// The push splash: the damage to every target on the cells of an area and a push away from its center
// OFFSET: 0x005261FF
// FUNCTION: fn_06270
void CPC::SplashAttack3(int in_Damage, const PosInfo in_Dest, int in_IsPush, int in_SKID, int in_SKLevel, int in_Range, int in_HitCount)
{
	if (m_mapRes == NULL)
		return;
	PosInfo pushed = { 0 };
	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	PosInfo pos;
	PosInfo src;
	src.x = m_pathInfo.m_moveInfo.xPos;
	src.y = m_pathInfo.m_moveInfo.yPos;
	m_mapRes->m_sectionMgr.GetNeighborhoodSections(src.x, src.y, in_Range, &sections);
	PosInfo cells[9];
	memset(cells, 0, sizeof(cells));
	GetSplashCells2(src, in_Dest, in_Range, cells);
	std::vector<CCharacter*> targets;
	for (int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* characters = sections.section[i];
		if (characters == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator iter = characters->begin(); iter != characters->end();)
		{
			CCharacter* target = *iter++;
			if (target == NULL || target == this)
				continue;
			if (target->IsTarget(this, 2) == 0)
				continue;
			target->GetParameterValue(VAR_CURXPOS, pos.x);
			target->GetParameterValue(VAR_CURYPOS, pos.y);
			for (int cell = 0; cell < in_Range; ++cell)
			{
				if (cells[cell].x == pos.x && cells[cell].y == pos.y)
					targets.push_back(target);
			}
		}
	}
	for (std::vector<CCharacter*>::iterator iter = targets.begin(); iter != targets.end(); ++iter)
	{
		CCharacter* target = *iter;
		SKILLATTACK_MSG msg;
		msg.SKID = in_SKID;
		msg.targetAID = target->GetAccountID();
		msg.skLevel = in_SKLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_SKLevel = 1;
		msg.m_HitCount = in_HitCount;
		if (in_IsPush == 1)
		{
			target->GetParameterValue(VAR_CURXPOS, pos.x);
			target->GetParameterValue(VAR_CURYPOS, pos.y);
			GetPushedPosition(src, pos, 6, pushed);
			msg.m_Cell1 = pushed.x;
			msg.m_Cell2 = pushed.y;
		}
		else
		{
			msg.m_Cell1 = src.x;
			msg.m_Cell2 = src.y;
		}
		if (SkillAttack(&msg, in_Damage, 100, false) != 0 && in_IsPush == 1 && IsItPossible(0x1d) == 0)
			CCharacterMgr::GetObj()->SendMsg(this, target, CM_KNOCKBACK, pushed.x, pushed.y, 1, MSGpar::CVar());
	}
}

// The collide splash: the target is pushed one cell at a time away from the source. A character next to its new cell is
// hit too and pushed on in a random direction with one cell less. collideMap counts each character's hits (at most 2).
// At the end the target gets the skill damage at its last cell.
void CPC::CollideSplashAttack(int in_Damage, CCharacter* in_cpSrc, CCharacter* in_cpTarget, int in_Dir, int in_a5,
	unsigned short in_SKID, int in_Count, std::map<CCharacter*, CollideInfo>& in_CollideMap)
{
	if (m_mapRes == NULL)
		return;
	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	SKILLATTACK_MSG msg;
	int half = (in_Count + 1) / 2;
	PosInfo srcPos;
	in_cpSrc->GetParameterValue(VAR_CURXPOS, srcPos.x);
	in_cpSrc->GetParameterValue(VAR_CURYPOS, srcPos.y);
	PosInfo pos;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, pos.x);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, pos.y);
	m_mapRes->GetNeighborhoodSections(srcPos.x, srcPos.y, half, &sections);
	for (int i = 0; i < 4; ++i)
	{
		if (sections.section[i] == NULL)
			continue;
		std::vector<CCharacter*>* section = sections.section[i];
		int hit = 0;
		for (int n = 0; n < half; ++n)
		{
			pos.x += g_backpedalTable[in_Dir][0];
			pos.y += g_backpedalTable[in_Dir][1];
			if (!m_mapRes->IsMovableCell(pos.x, pos.y))
			{
				pos.x -= g_backpedalTable[in_Dir][0];
				pos.y -= g_backpedalTable[in_Dir][1];
				break;
			}
			std::vector<CCharacter*> list;
			for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end(); ++it)
				list.push_back(*it);
			for (std::vector<CCharacter*>::iterator it = list.begin(); it != list.end(); ++it)
			{
				CCharacter* other = *it;
				if (other == NULL || other == (CCharacter*)this || in_cpSrc == in_cpTarget)
					continue;
				if (!other->IsTarget((CCharacter*)this, 0))
					continue;
				PosInfo otherPos;
				other->GetParameterValue(VAR_CURXPOS, otherPos.x);
				other->GetParameterValue(VAR_CURYPOS, otherPos.y);
				if (abs(pos.x - otherPos.x) > 1 || abs(pos.y - otherPos.y) > 1)
					continue;
				std::map<CCharacter*, CollideInfo>::iterator found = in_CollideMap.find(other);
				if (found != in_CollideMap.end())
				{
					if (found->second.count >= 2)
					{
						continue;
					}
					found->second.count++;
					found->second.sectionList = section;
				}
				else
				{
					CollideInfo& info = in_CollideMap[other];
					info.sectionList = section;
					info.count = 1;
				}
				g_characterMgr.SendMsg(this, in_cpTarget, CM_KNOCKBACK, pos.x, pos.y, 0 , MSGpar::CVar());
				this->CollideSplashAttack(in_Damage, in_cpTarget, other, GetServerRandom(0, 20000) % 8, in_a5, in_SKID,
					in_Count - 1, in_CollideMap);
				hit = 1;
			}
			if (hit)
				break;
		}
		msg.SKID = in_SKID;
		msg.targetAID = in_cpTarget->GetAccountID();
		msg.actionType = ACTION_SPLASH;
		short level = m_pcSkill.GetSkillLevel(in_SKID, 0);
		msg.m_SKLevel = level;
		msg.skLevel = level;
		msg.m_Cell1 = (short)pos.x;
		msg.m_Cell2 = (short)pos.y;
		msg.m_HitCount = 1;
		if (static_cast<CActor*>(this)->SkillAttack(&msg, in_Damage, 100, false))
			g_characterMgr.SendMsg(this, in_cpTarget, CM_KNOCKBACK, msg.m_Cell1, msg.m_Cell2, 0 , MSGpar::CVar());
		return;
	}
}

// The skill's damage to every target in the splash area; a push skill also moves the targets away from the source.
// OFFSET: 0x00525DDD
// FUNCTION: fn_06269
int CPC::SplashAttack2(int in_Damage, PosInfo in_To, int in_bPush, int in_Dist, int in_Range,
	MSG_TYPE1_TWODWORD* in_cpSkillInfo, int in_HitCount, int in_Rate, PosInfo* in_cpFrom)
{
	if (!m_mapRes)
		return 0;
	PosInfo from;
	from.isCheckPos = 0;
	from.x = in_cpFrom ? in_cpFrom->x : m_pathInfo.m_moveInfo.xPos;
	from.y = in_cpFrom ? in_cpFrom->y : m_pathInfo.m_moveInfo.yPos;
	int skid = in_cpSkillInfo->data1;
	int level = in_cpSkillInfo->data2;
	int hitCount = 0;
	std::vector<CCharacter*> pushList;
	std::vector<lcMySplashCH> list = GetSplashAttackCHList(this, skid, from, in_To, in_Dist, in_Range);
	for (std::vector<lcMySplashCH>::iterator it = list.begin(); it != list.end(); ++it)
	{
		CCharacter* ch = it->m_ch;
		SKILLATTACK_MSG msg;
		msg.targetAID = ch->GetAccountID();
		msg.SKID = (unsigned short)skid;
		msg.m_SKLevel = (short)level;
		msg.skLevel = (short)level;
		msg.actionType = ACTION_SPLASH;
		msg.m_HitCount = (short)in_HitCount;
		msg.m_Cell1 = (short)from.x;
		msg.m_Cell2 = (short)from.y;
		int dmg = in_Damage;
		if (skid == SKID_KN_BRANDISHSPEAR)  // ASB7: 0x525ef4: three hits that share the damage, from the level and STR, the same for each row
		{
			dmg = (GetStrValue() + (msg.m_SKLevel + 4) * 20) * 5;
			msg.m_HitCount = 3;
			msg.m_Flag = 1;
		}
		else if (skid == SKID_LG_OVERBRAND_BRANDISH)
			msg.m_SKLevel = -1;
		if (static_cast<CActor*>(this)->SkillAttack(&msg, dmg, in_Rate, false))
		{
			++hitCount;
			if (in_bPush == 1 && !IsItPossible(0x1d) && CheckLG_OVERBRAND_BRANDISH(skid, ch))
				pushList.push_back(ch);
			switch (skid)
			{
			case SKID_RK_WINDCUTTER:
				SK_RK_WINDCUTTER::ApplyFEAR(this, ch, level);
				break;
			case SKID_NC_FLAMELAUNCHER:
				SK_NC_FLAMELAUNCHER::OperationATKSuccess(this, level, ch);
				break;
			default:
				GetCharSkill()->PostApplySkill(this, ch, &msg, 0);
				break;
			}
		}
	}
	if (!pushList.empty())
	{
		int dist = 2;
		if (skid == SKID_LG_OVERBRAND_BRANDISH)
		{
			// the base keeps only the skill pointer static and reads the distance for this level on each call
			static SK_LG_OVERBRAND_BRANDISH* cpOB = (SK_LG_OVERBRAND_BRANDISH*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_LG_OVERBRAND_BRANDISH);
			dist = cpOB->GetKnockBackDistance(level);
		}
		for (std::vector<CCharacter*>::iterator it = pushList.begin(); it != pushList.end(); ++it)
		{
			CCharacter* ch = *it;
			PosInfo pos = { 0 };
			PosInfo result = { 0 };
			ch->GetParameterValue(VAR_CURXPOS, pos.x);
			ch->GetParameterValue(VAR_CURYPOS, pos.y);
			GetPushedPosition(from, pos, dist, result);
			CCharacterMgr::GetObj()->SendMsg(this, ch, CM_KNOCKBACK, result.x, result.y, 1, MSGpar::CVar());
			if (skid == SKID_LG_OVERBRAND_BRANDISH)
			{
				int dx = pos.x - result.x, dy = pos.y - result.y;
				if ((int)sqrt((double)(dx * dx + dy * dy)) < dist)
				{
					COMMAND_QUEUE cmd;
					cmd.commandID = USE_AUTOSPELL_IN;
					cmd.sender = GetAccountID();
					cmd.executionTime = GetAttackMotionTime() + timeGetTime();
					cmd.par1 = 0x9d8;
					cmd.par2 = ch->GetAccountID();
					cmd.par3 = level;
					InsertCommand(&cmd);
				}
			}
		}
	}
	return hitCount > 0;
}

// OFFSET: 0x00526542
// FUNCTION: fn_06271
short CPC::SplashAttack(__int64 damage, short x, short y, int isPush, int range, int fullRange,
	unsigned long exceptAID, void* skillInfo, __int64 splashDamage, int count)
{
	const MSG_TYPE2_THREEDWORD* const skill = static_cast<const MSG_TYPE2_THREEDWORD*>(skillInfo);
	int processed = 0;
	int hitCount = 0;
	if (m_mapRes == NULL)
		return 0;
	int magicImmune = 0;
	PosInfo from;
	PosInfo to;
	PosInfo pushed;
	from.x = x;
	from.y = y;
	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	m_mapRes->m_sectionMgr.GetNeighborhoodSections(from.x, from.y, range, &sections);
	int pushDist = 2;
	int delay = skill->data1 == SKID_SM_MAGNUM ? g_skillTypeInfoMgr.SendMsg(NULL, SKID_SM_MAGNUM, SM_GETINFO_SKILL1, skill->data2, 0, 0, MSGpar::CVar()) : 100;
	{
		std::vector<CCharacter*> targets;
		for (int i = 0; i < 4; ++i)
		{
			std::vector<CCharacter*>* const characters = sections.section[i];
			if (characters == NULL)
				continue;
			std::vector<CCharacter*>& list = *characters;
			for (std::vector<CCharacter*>::iterator iter = list.begin(); iter != list.end();)
			{
				CCharacter* target = *iter++;
				if (target == NULL)
					continue;
				const int type = target->GetType();
				const unsigned long aid = target->GetAccountID();
				if (type == NPC_PET_TYPE || type == NPC_EVT_TYPE || aid == exceptAID || type == ITEM_TYPE)
					continue;
				if (skill->data1 == 0 && aid == GetAccountID())
					continue;
				target->GetParameterValue(VAR_ISMAGICIMMUNE, magicImmune);
				target->GetParameterValue(VAR_CURXPOS, to.x);
				target->GetParameterValue(VAR_CURYPOS, to.y);
				if (abs(from.x - to.x) > InstanceCBigMonster()->GetRadius(target) + range)
					continue;
				if (abs(y - to.y) > InstanceCBigMonster()->GetRadius(target) + range)
					continue;
				targets.push_back(target);
			}
		}
		for (std::vector<CCharacter*>::iterator it = targets.begin(); it != targets.end(); ++it)
		{
			bool bFlag = false;
			CCharacter* ch = *it;
			if (ch == NULL)
				continue;
			int type2 = ch->GetType();
			int aid = ch->GetAccountID();
			SKILLATTACK_MSG msg;
			msg.actionType = ACTION_SPLASH;
			msg.SKID = (unsigned short)skill->data1;
			msg.targetAID = aid;
			msg.m_SKLevel = (skill->data1 == 0) ? -1 : (short)skill->data2;
			msg.skLevel = (short)skill->data2;
			msg.m_HitCount = (short)count;
			msg.m_Cell1 = x;
			msg.m_Cell2 = y;
			ch->GetParameterValue(VAR_CURXPOS, to.x);
			ch->GetParameterValue(VAR_CURYPOS, to.y);
			switch (skill->data1)
			{
			case SKID_WZ_FROSTNOVA:
				if (to.x == from.x && to.y == y)
					continue;
				break;
			case SKID_WZ_SIGHTRASHER:
				if (abs(from.x - to.x) <= fullRange && abs(y - to.y) <= fullRange)
					break;
				break;
			case SKID_WZ_FIREPILLAR:
				msg.m_SKLevel = -1;
				msg.par1 = damage;
				msg.par1 -= GetModifiedTargetTotalMDEF(ch);
				msg.srcAID = exceptAID;
				msg.m_Flag = 1;
				msg.msgtype = 1;
				break;
			case SKID_PR_BENEDICTIO:
			{
				int race;
				ch->GetParameterValue(VAR_RACE, race);
				if (!ch->IsRightProperty(PROPERTY_UNDEAD) && race != RACETYPE_DEVIL)
				{
					if (type2 == 0 && magicImmune == 0)
					{
						ch->SetEffective(EFST_BENEDICTIO, splashDamage, 1, 0, 0, 0);
						static_cast<CPC*>(ch)->SetCurrentState(6);
					}
					continue;
				}
				msg.par1 = damage / 2;
				msg.msgtype = 1;
				break;
			}
			case SKID_MG_NAPALMBEAT:
				if (!ch->IsTarget(this, 2))
					continue;
				msg.par1 = damage - GetModifiedTargetTotalMDEF(ch);
				if (msg.par1 < 1)
					msg.par1 = 1;
				msg.msgtype = 1;
				break;
			case SKID_BS_HAMMERFALL:
			{
				int grade;
				if (!ch->IsTarget(this, 0))
					continue;
				if (ch->GetParameterValue(VAR_CLASS, grade) && grade == 1)
					continue;
				SetHandicapState(BODY_STUN, ch, splashDamage, 1000, 0, 0, 0);
				m_pcBattle.CheckSkillHandicap(0x6e, ch, 1);
				continue;
			}
			case SKID_RK_DRAGONHOWLING:
				if (!ch->IsTarget(this, 0))
					continue;
				SetHandicapState(HEALTH_FEAR, ch, damage, 0, 0, 0, 0);
				continue;
			case SKID_HT_SANDMAN:
			{
				int grade;
				if (!ch->IsTarget(this, 4))
					continue;
				if (ch->GetParameterValue(VAR_CLASS, grade) && grade == 1)
					continue;
				SetHandicapState(BODY_SLEEP, ch, splashDamage, 1000, 0, 0, 0);
				continue;
			}
			case SKID_AS_SPLASHER:
				if (!ch->IsTarget(this, 4))
					continue;
				SetHandicapState(HEALTH_POISON, ch, 1000, 0, 0, 0, 0);
				msg.m_SKLevel = (aid != (int)skill->data3) - 2;
				delay += 0x1388;
				break;
			case SKID_HT_BLITZBEAT:
				msg.par1 = (__int64)(CActorFormula_CommonSupport(this).GetFinalDamageATKPercent_AfterApplyTargetMDEF(ch, 0x81) * damage / 100.0);
				if (splashDamage == 0)
					msg.m_SKLevel = -1;
				msg.msgtype = 1;
				break;
			case SKID_HT_BLASTMINE:
			case SKID_HT_CLAYMORETRAP:
				if (type2 == 3)
				{
					if (!(static_cast<CSkill*>(ch)->m_property & 1))
						break;
					ch->UpdateParameterValue(VAR_JOB, 0x8c);
					static_cast<CSkill*>(ch)->SetExpireTime(0x5dc);
					continue;
				}
				msg.par1 = damage;
				msg.msgtype = 1;
				break;
			case SKID_LG_TRAMPLE:
			{
				if (ch->GetType() == SKILL_TYPE)
				{
					// GLOBAL: gl_03892
					static SK_LG_TRAMPLE* cpSK_LG_TRAMPLE = static_cast<SK_LG_TRAMPLE*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_LG_TRAMPLE));
					const int percent = cpSK_LG_TRAMPLE->GetSuccessPercent(skill->data2);
					if (GetServerRandom(0, 0x4e20) % 100 >= percent)
						continue;
					CSkill* sk = (CSkill*)ch;
					if (!g_skillTypeInfoMgr.IsSkillCategory(sk->GetSKID(), 0))
						continue;
					if (g_skillTypeInfoMgr.IsSkillCategory(sk->GetSKID(), 8) && GetServerRandom(0, 0x4e20) % 100 >= damage)
					{
						COMMAND_QUEUE cmd;
						cmd.commandID = TRAP_TOUCHED_IN;
						cmd.executionTime = timeGetTime();
						cmd.sender = GetAccountID();
						cmd.par1 = to.x;
						cmd.par2 = to.y;
						ch->InsertCommand(&cmd);
						continue;
					}
					CCharacterMgr::GetObj()->SendMsg(this, ch, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
				}
				else
					ch->ResetEffective(EFST_SV_ROOTTWIST, 0);
				continue;
			}
			case SKID_NPC_EARTHQUAKE_K:
			{
				// GLOBAL: gl_03893
				static CSkillTypeInfo2* cpSK_NPC_EARTHQUAKE_K = static_cast<CSkillTypeInfo2*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_EARTHQUAKE_K));
				damage = (__int64)(GetNormalAttackPower(ch, 4, 0, 0, 0, 0) * cpSK_NPC_EARTHQUAKE_K->GetATKPercent(skill->data2) / 100.0 / skill->data3);
				break;
			}
			case SKID_MC_CARTREVOLUTION:
			{
				int power = GetNormalAttackPower(ch, 1, SKID_MC_CARTREVOLUTION, 0, 0, 0);
				int a = (int)(damage / 100.0 * power);
				const int weight = m_pcitemInventoryMgr.m_cartItem.m_weight;
				const int maxWeight = GetCartMaxItemWeight();
				int b = (int)((float)weight / (float)maxWeight * power);
				int c = (int)(m_pcBattle.GetDamagePercent_SKID(SKID_MC_CARTREVOLUTION, 1) / 100.0 * b);
				msg.par1 = c + b + a - GetModifiedTargetTotalDEF(ch);
				delay += GetEffective(EFST_GN_REMODELING_CART, 1);
				msg.msgtype = 1;
				break;
			}
			case SKID_BA_FROSTJOKER:
				if (ch->IsTarget(this, 0))
				{
					if (!ch->GetEffective(EFST_DA_EARPLUG, 0))
						SetHandicapState(BODY_FREEZING, ch, splashDamage, 0, 0, 0, 0);
				}
				else if (m_mapRes->m_mapType != MAPTYPE_VILLAGE && m_mapRes->m_mapType != MAPTYPE_VILLAGE_IN && IsMyPartyMember(aid)
					&& !ch->GetEffective(EFST_DA_EARPLUG, 0))
					SetHandicapState(BODY_FREEZING, ch, splashDamage / 4, 0, 0x3a98, 0, 0);
				continue;
			case SKID_DC_SCREAM:
				if (ch->IsTarget(this, 0))
				{
					if (!ch->GetEffective(EFST_DA_EARPLUG, 0))
						SetHandicapState(BODY_STUN, ch, splashDamage, 0, 0, 0, 0);
				}
				else if (m_mapRes->m_mapType != MAPTYPE_VILLAGE && m_mapRes->m_mapType != MAPTYPE_VILLAGE_IN && IsMyPartyMember(aid)
					&& !ch->GetEffective(EFST_DA_EARPLUG, 0))
					SetHandicapState(BODY_STUN, ch, splashDamage / 4, 0, 0, 0, 0);
				continue;
			case SKID_TK_STORMKICK:
				msg.m_HitCount = 3;
				msg.m_Flag = 1;
				break;
			case SKID_TK_TURNKICK:
			{
				if (!ch->IsTarget(this, 0))
					continue;
				if (type2 != 5)
					continue;
				GetPushedPosition(from, to, 2, pushed);
				SetHandicapState(BODY_STUN, ch, 0x7d0, 0, 0, 0, 0);
				ch->OnShowEffect(0x19e);
				ch->SetEffective(EFST_NOACTION, 0x7d0, 1, 0, 0, 0);
				CCharacterMgr::GetObj()->SendMsg(this, ch, CM_KNOCKBACK, pushed.x, pushed.y, 1, MSGpar::CVar());
				continue;
			}
			case SKID_GS_GROUNDDRIFT:
				if (splashDamage == 0xc2)
				{
					isPush = 1;
					pushDist = 3;
				}
				else
					isPush = 0;
				msg.par1 = splashDamage;
				break;
			case SKID_NJ_HUUMA:
				msg.m_SKLevel = -1;
				msg.m_Flag = 1;
				break;
			case SKID_DA_CLOUD:
			{
				if (!ch->IsTarget(this, 0))
					continue;
				int hp;
				if (type2 == 5)
				{
					ch->GetParameterValue(VAR_HP, hp);
					int amount = hp * damage / 100;
					if (ch->GetEffective(EFST_SWOO, 0))
						amount *= 2;
					ch->UpdateParameterValue(VAR_HP, -amount);
					ch->OnShowEffect3(0x293, amount);
					if (GetServerRandom(0, 0x4e20) % 100 < splashDamage)
						SetHandicapState(HEALTH_SILENCE, ch, 0x8235, 0, 0x7530, 0, 0);
				}
				else if (type2 == 0)
				{
					ch->GetParameterValue(VAR_HP, hp);
					ch->UpdateParameterValue(VAR_HP, hp * damage / -100);
					ch->OnShowEffect3(0x293, hp * damage / 100);
					if (GetServerRandom(0, 0x4e20) % 100 < splashDamage * 2)
						SetHandicapState(HEALTH_SILENCE, ch, 0x8235, 0, 0x7530, 0, 0);
				}
				continue;
			}
			case SKID_DA_DREAM:
				if (!ch->IsTarget(this, 0))
					continue;
				if (type2 != 5)
					continue;
				if (ch->GetEffective(EFST_SWOO, 0))
					msg.m_HitCount = 2;
				break;
			case SKID_WZ_SIGHTBLASTER:
				pushDist = (int)splashDamage;
				break;
			case SKID_RK_STORMBLAST:
				pushDist = (int)splashDamage;
				break;
			case SKID_RA_ARROWSTORM:
				if (!IsTarget(ch, 0))
					continue;
				msg.m_HitCount = 3;
				msg.m_Flag = 1;
				break;
			case SKID_AB_JUDEX:
				if (!ch->IsTarget(this, 0))
					continue;
				msg.m_HitCount = 3;
				msg.m_Flag = 1;
				break;
			case SKID_WL_SOULEXPANSION:
				msg.m_HitCount = 2;
				msg.m_Flag = 1;
				break;
			case SKID_WL_FROSTMISTY:
				if (!SK_WL_FROSTMISTY::OperationSplashAttack(skill->data2, this, ch, msg))
					continue;
				break;
			case SKID_WL_JACKFROST:
				if (!SK_WL_JACKFROST::OperationSplashAttackCheckup(this, ch, msg, damage))
					continue;
				break;
			case SKID_RA_FIRINGTRAP:
			case SKID_RA_ICEBOUNDTRAP:
				if (ch == this)
					continue;
				msg.par1 = GetAttackFinalDamage(ch, 2, PROPERTY_NOTHING, damage, 100, 1, 0, 0, 0) + splashDamage;
				msg.par1 += static_cast<int>(m_InstantVar(CInstantVar::RA_RESEARCHTRAP_PLUSATK));
				msg.msgtype = 1;
				bFlag = true;
				break;
			case SKID_NC_SELFDESTRUCTION:
				if (!IsTarget(ch, 0))
					continue;
				msg.par1 = damage - GetModifiedTargetTotalDEF(ch);
				if (msg.par1 < 0)
					msg.par1 = 0;
				msg.msgtype = 1;
				break;
			case SKID_NC_AXETORNADO:
				if (!IsTarget(ch, 0))
					continue;
				msg.m_HitCount = 6;
				msg.m_Flag = 1;
				break;
			case SKID_LG_REFLECTDAMAGE:
			{
				if (ch->IsTarget(this, 0))
				{
					CPCFormula_CommonSupport common(this);
					int reflect = damage;
					LEFTDAMAGE leftDamage = 0;
					common.Check_MonsterType(ch, reflect, leftDamage, 0x907, true);
					if (reflect > 0)
						m_pcBattle.ReflectDamage(ch, reflect);
				}
				continue;
			}
			case SKID_LG_SHIELDSPELL:
			{
				int healthState;
				if (GetEffective(EFST_SHIELDSPELL_MDEF, 0) != 2)
					break;
				if (!ch->IsTarget(this, 1))
					continue;
				if (IsEnableThirdJobSkillOperate(SKID_LG_SHIELDSPELL, ch, NULL) != true)
					continue;
				ch->GetParameterValue(VAR_HEALTHSTATE, healthState);
				if (healthState & 4)
					CCharacterMgr::GetObj()->SendMsg(this, ch, CM_TIME_HEALTHSTATE, 0, 0, 4, MSGpar::CVar());
				else
					SetHandicapState(HEALTH_SILENCE, ch, 0x3e8, 0, 0, 0, 0);
				continue;
			}
			case SKID_LG_MOONSLASHER:
				if (ch->GetEffective(EFST_HOVERING, 0) != 0)
					continue;
				break;
			case SKID_LG_EARTHDRIVE:
				if (ch->GetType() == SKILL_TYPE)
				{
					CCharacterMgr::GetObj()->SendMsg(this, ch, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
					continue;
				}
				if (this == ch)
					continue;
				if (!IsTarget(ch, 0))
					continue;
				msg.m_HitCount = (short)splashDamage;
				msg.m_Flag = 1;
				break;
			case SKID_SR_SKYNETBLOW:
				if (this == ch)
					continue;
				if (!IsTarget(ch, 0))
					continue;
				pushDist = 3;
				msg.m_HitCount = 3;
				msg.m_Flag = 1;
				break;
			case SKID_SR_EARTHSHAKER:
			{
				int a = 0;
				GetParameterValue(VAR_CLEVEL, a);
				int b = 0;
				GetParameterValue(VAR_INT, b);
				bool hid = DetectAndReleaseHidingState(ch);
				if (hid == true)
					damage = (__int64)(skill->data2 * 150 * (a / 100.0) + b * 3);
				else
					damage = (__int64)(skill->data2 * 50 * (a / 100.0) + b * 2);
				break;
			}
			case SKID_SR_TIGERCANNON:
				msg.msgtype = 1;
				msg.par1 = skill->data3;
				break;
			case SKID_SR_CURSEDCIRCLE:
				if (ch != this)
				{
					if (!IsTargetSR_CURSEDCIRCLE(ch->GetType()))
						continue;
					if (!IsTarget(ch, 1))
						continue;
				}
				if (m_pcSkill.GetNumOfSpirits() < 1)
					continue;
				if (ch->GetEffective(EFST_ONAIR, 0) != 0)
					continue;
				if (ch->GetType() == PC_TYPE && static_cast<CPC*>(ch)->IsInvincibleTime() == 1)
					continue;
				if (ch->GetEffective(EFST_CURSEDCIRCLE_TARGET, 0) == 0)
				{
					ch->SetEffective(EFST_CURSEDCIRCLE_TARGET, damage, GetAccountID(), 0, 0, 0);
					InsertAddEffectTarget(EFST_CURSEDCIRCLE_TARGET, ch->GetAccountID());
					m_pcSkill.MinusSpirits(1);
				}
				continue;
			case SKID_SR_WINDMILL:
				if (ch->GetEffective(EFST_HOVERING, 0) != 0)
					continue;
				break;
			case SKID_SR_ASSIMILATEPOWER:
			{
				if (ch->GetType() != PC_TYPE)
					continue;
				if (IsSpiritJobOfItsOwn(static_cast<CPC*>(ch)->m_characterInfo.job))
					continue;
				int sp = static_cast<CPC*>(ch)->m_pcSkill.GetNumOfSpirits();
				if (sp <= 0)
					continue;
				UpdateParameterValue(VAR_SP, sp * damage);
				static_cast<CPC*>(ch)->m_pcSkill.ResetSpirits();
				continue;
			}
			default:
				if (!GetCharSkill()->PreApplySkill(this, ch, &msg, skill->data3))
					continue;
				break;
			}

			++processed;
			int ret;
			if (abs(from.x - to.x) <= fullRange && abs(y - to.y) <= fullRange)
				ret = SkillAttack(&msg, (int)damage, delay, bFlag);
			else
				ret = SkillAttack(&msg, (int)splashDamage, delay, bFlag);
			if (isPush == 1)
			{
				if (!ret)
					continue;
				if (!IsItPossible(0x1d))
				{
					GetPushedPosition(from, to, pushDist, pushed);
					CCharacterMgr::GetObj()->SendMsg(this, ch, CM_KNOCKBACK, pushed.x, pushed.y, 1, MSGpar::CVar());
				}
			}
			if (ret == 0)
				continue;
			if (!ch->IsTarget(this, 0))
				continue;
			++hitCount;
			switch (skill->data1)
			{
			case SKID_RG_RAID:
			{
				int t = GetAttackMotionTime();
				SetHandicapState(HEALTH_BLIND, ch, splashDamage, t, 0, 0, 0);
				ch->SetEffective(EFST_RAID, 10000, 1, 0, 0, 0);
				if ((short)hitCount <= 10)
					SetHandicapState(BODY_STUN, ch, splashDamage, t, 0, 0, 0);
				break;
			}
			case SKID_AS_GRIMTOOTH:
			{
				int grade;
				if (type2 != 5)
					break;
				ch->GetParameterValue(VAR_CLASS, grade);
				if (grade == 1 || grade == 2)
					break;
				CCharacterMgr::GetObj()->SendMsg(this, ch, CM_SETEFFECTIVE, 8, 0x3e8, -0x32, MSGpar::CVar());
				break;
			}
			case SKID_WZ_FROSTNOVA:
			case SKID_HT_FREEZINGTRAP:
			{
				int percent = 1000;
				int kind = 0;
				if (skill->data1 == SKID_WZ_FROSTNOVA)
				{
					kind = 1;
					percent = m_pcSkill.GetSkillLevel((unsigned short)skill->data1, 0) * 30 + 350;
				}
				SetHandicapState(BODY_FREEZING, ch, percent, GetAttackMotionTime() + 100, splashDamage, kind, 0);
				break;
			}
			case SKID_ASC_METEORASSAULT:
			{
				const int kinds[3] = { 3, 0xa, 0xc };
				SetHandicapState(kinds[GetServerRandom(0, 0x4e20) % 3], ch, splashDamage, GetAttackMotionTime(), 0, 0, 0);
				break;
			}
			case SKID_GS_GROUNDDRIFT:
			{
				int s;
				switch (splashDamage)
				{
				case 0xbe: s = 3; break;
				case 0xbf: s = 0xa; break;
				case 0xc0: s = 6; break;
				case 0xc1: s = 2; break;
				default: continue;
				}
				SetHandicapState(s, ch, 0x1f4, 0, 0, 0, 0);
				break;
			}
			case SKID_MB_PETPITCHER:
			{
				CNpcPet* pet = GetMyPetObject();
				if (!pet)
					goto fail;
				pet->ModifyLocation(to.x, to.y);
				pet->ModifyRelationship(-1);
				SetHandicapState(BODY_STUN, ch, 0x7d0, 0, 0x7d0, 0, 0);
				return 1;
			}
			case SKID_WZ_SIGHTBLASTER:
				ResetEffective(EFST_WZ_SIGHTBLASTER, 0);
				break;
			case SKID_WL_JACKFROST:
				SK_WL_JACKFROST::OperationSplashAttackComplete(skill->data2, this, ch);
				break;
			case SKID_RA_FIRINGTRAP:
			{
				if ((short)msg.skLevel <= 0)
					break;
				// GLOBAL: gl_03894
				static SK_RA_FIRINGTRAP* cpSK_RA_FIRINGTRAP = static_cast<SK_RA_FIRINGTRAP*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RA_FIRINGTRAP));
				SetHandicapState(BODY_BURNNING, ch, cpSK_RA_FIRINGTRAP->GetApplyEFSTPercent((short)msg.skLevel) * 10, 0, 0, 0, 0);
				break;
			}
			case SKID_RA_ICEBOUNDTRAP:
			{
				if ((short)msg.skLevel <= 0)
					break;
				// GLOBAL: gl_03895
				static SK_RA_ICEBOUNDTRAP* cpSK_RA_ICEBOUNDTRAP = static_cast<SK_RA_ICEBOUNDTRAP*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RA_ICEBOUNDTRAP));
				int p = cpSK_RA_ICEBOUNDTRAP->GetApplyEFSTPercent((short)msg.skLevel);
				if (GetServerRandom(0, 0x4e20) % 100 >= p)
					break;
				ch->SetEffective(EFST_FROSTMISTY, 0x4e20, 1, 0, 0, 0);
				break;
			}
			case SKID_NC_COLDSLOWER:
				SK_NC_COLDSLOWER::OperationATKSuccess(this, skill->data2, ch);
				break;
			case SKID_LG_MOONSLASHER:
			{
				if (GetServerRandom(0, 0x4e20) % 100 >= (int)splashDamage)
					break;
				if (ch->GetType() == PC_TYPE)
				{
					int motionTime;
					ch->GetParameterValue(VAR_ATTACKEDMT, motionTime);
					int t = GetAttackMotionTime();
					if (motionTime >= t)
						t = motionTime;
					COMMAND_QUEUE cmd;
					cmd.commandID = REQUEST_SIT_IN;
					cmd.executionTime = timeGetTime() + t + 100;
					cmd.sender = GetAccountID();
					ch->InsertCommand(&cmd);
				}
				else
					ch->SetEffective(EFST_DISABLEMOVE, (GetServerRandom(0, 0x4e20) % 3) * 1000, 1, 0, 0, 0);
				break;
			}
			case SKID_SR_WINDMILL:
				if (ch->GetType() == PC_TYPE)
				{
					COMMAND_QUEUE cmd;
					cmd.commandID = REQUEST_SIT_IN;
					cmd.executionTime = timeGetTime() + GetAttackMotionTime() + 0x14;
					cmd.sender = GetAccountID();
					ch->InsertCommand(&cmd);
				}
				else if (ch->GetType() == NPC_MOB_TYPE)
				{
					int grade = 0;
					[&]() { ch->GetParameterValue(VAR_CLASS, grade); }();
					if (grade != 1)
						SetHandicapState(BODY_STUN, ch, 1000, 100, GetServerRandom(1000, 0xfa0), 0, 0);
				}
				break;
			case SKID_SR_TIGERCANNON:
				if (ch->GetType() != NPC_MOB_TYPE)
					ch->UpdateParameterValue(VAR_SP, msg.finalDamage / -10);
				break;
			case SKID_LG_EARTHDRIVE:
			{
				// GLOBAL: gl_03896
				static SK_LG_EARTHDRIVE* cpSK_LG_EARTHDRIVE = static_cast<SK_LG_EARTHDRIVE*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_LG_EARTHDRIVE));
				ch->SetEffective(EFST_EARTHDRIVE, cpSK_LG_EARTHDRIVE->GetDelayTime(skill->data2), cpSK_LG_EARTHDRIVE->GetPenaltyPercent(skill->data2), 0, 0, 0);
				break;
			}
			case SKID_SR_EARTHSHAKER:
			{
				// GLOBAL: gl_03897
				static SK_SR_EARTHSHAKER* cpSK_SR_EARTHSHAKER = (SK_SR_EARTHSHAKER*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SR_EARTHSHAKER);
				SetHandicapState(BODY_STUN, ch, cpSK_SR_EARTHSHAKER->GetStunPercent(skill->data2), GetAttackMotionTime(), cpSK_SR_EARTHSHAKER->GetStunDelayTime(skill->data2), 0, 0);
				break;
			}
			default:
				GetCharSkill()->PostApplySkill(this, ch, &msg, skill->data3);
				break;
			}
		}
	}
	return (short)processed;

fail:
	return 0;
}
