// PCThirdJob.obj: the third job skill dispatch of CPC (to a character, to a character with an effect, to the ground),
// the elemental's target test and the weapon and equipment tests (base build PDB).
#include "AegisChanges.h"
#include "GameNames.h"
#include "PC.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfo2.h"
#include "SkillTypeInfoMgr.h"
#include "SKILLATTACK_MSG.h"
#include "MSG_TYPE.h"
#include "MSGpar.h"
#include "SkillID.h"
#include "ZoneProcessStuff.h"
#include "CPCFriendClass.h"
#include "ITP.h"
#include "CharacterMgr.h"
#include "PCStuff.h"
#define g_characterMgr (*InstanceCCharacterMgr())
#include "PCBattle.h"
#include "CStoreAssistant.h"
#include <vector>
#include <timeapi.h>
#include <math.h>
#include "CMyPoint.h"
#include "EFFECTIVE_INFO.h"
#include "ITPMgr.h"
#include "IVItItem.h"
#include "Skill.h"
#include "Skills/SkillTypeInfoAsb6.h"
#include "ActorFormula_CommonSupport.h"
#include "TimeEventNotify.h"
#include <algorithm>
#include "MAPMOVE_MSG.h"
#include "MyRect.h"
#include <memory>
#include <new>
#include "ActorScheduler.h"
#include "CInstantVar.h"
#include "MapRes.h"
#include "NPC.h"
#include "NPCElemental.h"
#include "PACKET_ZC_NOTIFY_SKILL2.h"
#include "PCFormula_PhysicsSupport.h"
#include "PCSkill.h"
#include "SkillOperationAsb7.h"
#include "ZoneSkillGroupUniqueIDGenerator.h"
#include "Skills/SK_RK_DRAGONTRAINING.h"
#include "CBigMonster.h"
#include "SectionMgr.h"
#include <cmath>
#include "ZoneEnums.h"
bool IsOn_SA_LANDPROTECTOR(CCharacter* in_cpCharacter);
namespace SkillStuff
{
const std::vector<CCharacter*> GetNeighborCharacterList(CMapRes* in_cpMapRes, int in_xPos, int in_yPos, int in_Range);
}  // namespace SkillStuff

namespace
{
// The ground skill's crowd test: a skill of category 0 needs a free cell (monsters and players block it, except for the
// 0x8c9..0x8ce skills, which do not count actors)
bool EXCEPTION_OnThirdJobSkillToGround_IsEnableCreateSkill(CPC* self, unsigned short in_SKID, int in_X, int in_Y)
{
	if (g_skillTypeInfoMgr.IsSkillCategory(in_SKID, 0))
	{
		CMapRes* mapRes = self->m_mapRes;
		const std::vector<CCharacter*> list = SkillStuff::GetNeighborCharacterList(mapRes, in_X, in_Y, 1);
		int count = (int)list.size();
		int countActors = 1;
		switch (in_SKID)
		{
		case SKID_RA_MAGENTATRAP: case SKID_RA_COBALTTRAP: case SKID_RA_MAIZETRAP: case SKID_RA_VERDURETRAP: case SKID_RA_FIRINGTRAP: case SKID_RA_ICEBOUNDTRAP:
			countActors = 0;
			break;
		}
		for (std::vector<CCharacter*>::const_iterator it = list.begin(); it != list.end(); ++it)
		{
			CCharacter* c = *it;
			switch (c->GetType())
			{
			case ITEM_TYPE:
				--count;
				break;
			case SKILL_TYPE:
				if (c->IsTarget(self, 2) == 0)
					--count;
				break;
			default:
				if (c->IsActor() && countActors == 0)
					--count;
				break;
			}
		}
		if (count > 0)
		{
			self->SkillUseAck(in_SKID, 0, false, USESKILL_FAIL);
			return false;
		}
	}
	return true;
}
}

// FOLDED: fn_02598
CActor::SKILL_RETURN Skill5069(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	return CActor::SKILL_RETURN_SUCCESS;
}

// FOLDED: fn_02598
CActor::SKILL_RETURN Skill5070(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	return CActor::SKILL_RETURN_SUCCESS;
}

// FOLDED: fn_02598
CActor::SKILL_RETURN Skill5071(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	return CActor::SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00528C26
// FUNCTION: fn_06291
void CPC::OnThirdJobSkillAttackToCharacter(unsigned short in_SKID, int in_TargetAID, MSG_TYPE_SKILLDATA* in_pMsg,
	int in_Var)
{
	if (!m_mapRes)
		return;
	CCharacter* target = g_characterMgr.FastFindCharacter(in_TargetAID);
	if (!IsEnableThirdJobSkillAttack(in_SKID, target))
	{
		if (MSGpar::IsNotifySkillAck(in_SKID, in_Var))
			SkillUseAck(in_SKID, 0, false, USESKILL_FAIL);
		return;
	}
	CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo(in_SKID);
	if (!info)
	{
		SkillUseAck(in_SKID, 0, false, USESKILL_FAIL);
		return;
	}
	std::pair<bool, int> r = info->IsSpellConditionGratify2nd(this, target, in_pMsg->skLevel, in_pMsg->spCost);
	if (!r.first)
	{
		SkillUseAck((unsigned short)in_pMsg->SKID, 0, false, (unsigned char)r.second);
		return;
	}
	SKILLATTACK_MSG am;
	am.SKID = in_SKID;
	am.targetAID = in_TargetAID;
	am.m_SKLevel = (short)in_pMsg->skLevel;
	am.skLevel = (short)in_pMsg->skLevel;
	am.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
	am.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
	am.actionType = ACTION_SKILL;
	SKILL_RETURN result = SKILL_RETURN_UNKNOWN;
	switch (in_SKID)
	{
	case SKID_GC_VENOMPRESSURE:
		result = GC_VENOMPRESSURE(target, *in_pMsg, am);
		break;
	case SKID_GC_DARKILLUSION:
		result = GC_DARKILLUSION(target, *in_pMsg, am);
		break;
	case SKID_GC_CROSSIMPACT:
		result = GC_CROSSIMPACT(target, *in_pMsg, am);
		break;
	case SKID_GC_CROSSRIPPERSLASHER:
		result = GC_CROSSRIPPERSLASHER(target, *in_pMsg, am);
		break;
	case SKID_AB_DUPLELIGHT_MELEE:
		result = AB_DUPLELIGHT_MELEE(target, *in_pMsg, am);
		break;
	case SKID_AB_ADORAMUS:
		result = AB_ADORAMUS(target, *in_pMsg, am);
		break;
	case SKID_AB_DUPLELIGHT_MAGIC:
		result = AB_DUPLELIGHT_MAGIC(target, *in_pMsg, am);
		break;
	case SKID_WL_SOULEXPANSION:
		result = WL_SOULEXPANSION(target, *in_pMsg, am);
		break;
	case SKID_WL_SIENNAEXECRATE:
		result = WL_SIENNAEXECRATE(target, *in_pMsg, am);
		break;
	case SKID_WL_DRAINLIFE:
		result = WL_DRAINLIFE(target, *in_pMsg, am);
		break;
	case SKID_WL_CRIMSONROCK:
		result = WL_CRIMSONROCK(target, *in_pMsg, am);
		break;
	case SKID_WL_HELLINFERNO:
		result = WL_HELLINFERNO(target, *in_pMsg, am);
		break;
	case SKID_WL_CHAINLIGHTNING:
		result = WL_CHAINLIGHTNING(target, *in_pMsg, am);
		break;
	case SKID_RA_ARROWSTORM:
		result = RA_ARROWSTORM(target, in_pMsg);
		break;
	case SKID_RA_AIMEDBOLT:
		result = RA_AIMEDBOLT(target, *in_pMsg, am);
		break;
	case SKID_RA_WUGSTRIKE:
		result = RA_WUGSTRIKE(target, *in_pMsg, am);
		break;
	case SKID_RA_WUGBITE:
		result = RA_WUGBITE(target, in_pMsg, &am);
		break;
	case SKID_NC_BOOSTKNUCKLE:
		result = NC_BOOSTKNUCKLE(target, *in_pMsg, am);
		break;
	case SKID_NC_PILEBUNKER:
		result = NC_PILEBUNKER(target, *in_pMsg, am);
		break;
	case SKID_NC_VULCANARM:
		result = NC_VULCANARM(target, *in_pMsg, am);
		break;
	case SKID_NC_FLAMELAUNCHER:
		result = NC_FLAMELAUNCHER(target, *in_pMsg, am);
		break;
	case SKID_NC_ANALYZE:
		result = NC_ANALYZE(target, *in_pMsg);
		break;
	case SKID_NC_POWERSWING:
		result = NC_POWERSWING(target, *in_pMsg, am);
		break;
	case SKID_NC_AXEBOOMERANG:
		result = NC_AXEBOOMERANG(target, *in_pMsg, am);
		break;
	case SKID_NC_ARMSCANNON:
		result = NC_ARMSCANNON(target, *in_pMsg);
		break;
	case SKID_WL_CHAINLIGHTNING_ATK:
		result = WL_CHAINLIGHTNING_ATK(target, *in_pMsg, am, in_Var);
		break;
	case SKID_WL_TETRAVORTEX:
		result = WL_TETRAVORTEX(target, *in_pMsg, am, in_Var);
		break;
	case SKID_WL_SUMMON_ATK_FIRE:
		result = WL_SUMMON_ATK_FIRE(target, *in_pMsg, am);
		break;
	case SKID_WL_SUMMON_ATK_WIND:
		result = WL_SUMMON_ATK_WIND(target, *in_pMsg, am);
		break;
	case SKID_WM_METALICSOUND:
		result = WM_METALICSOUND(target, *in_pMsg, am);
		break;
	case SKID_SO_POISON_BUSTER:
		result = SO_POISON_BUSTER(target, *in_pMsg, am);
		break;
	case SKID_SO_VARETYR_SPEAR:
		result = SO_VARETYR_SPEAR(target, *in_pMsg, am);
		break;
	case SKID_GN_SPORE_EXPLOSION:
		result = GN_SPORE_EXPLOSION(target, *in_pMsg, am);
		break;
	case SKID_GN_BLOOD_SUCKER:
		result = GN_BLOOD_SUCKER(target, *in_pMsg, am);
		break;
	case SKID_GN_CARTCANNON:
		result = GN_CARTCANNON(target, *in_pMsg, am);
		break;
	case SKID_GN_FIRE_EXPANSION_ACID:
		result = GN_FIRE_EXPANSION_ACID(target, *in_pMsg, am);
		break;
	case SKID_AB_JUDEX:
		result = AB_JUDEX(target, *in_pMsg, am);
		break;
	case SKID_WL_MARSHOFABYSS:
		result = WL_MARSHOFABYSS(target, *in_pMsg, am);
		break;
	case SKID_RK_HUNDREDSPEAR:
		result = RK_HUNDREDSPEAR(target, in_pMsg, &am);
		break;
	case SKID_WL_SUMMON_ATK_WATER:
		result = WL_SUMMON_ATK_WATER(target, *in_pMsg, am);
		break;
	case SKID_WL_SUMMON_ATK_GROUND:
		result = WL_SUMMON_ATK_GROUND(target, *in_pMsg, am);
		break;
	case SKID_WL_RELEASE:
		result = WL_RELEASE(target, *in_pMsg, am);
		break;
	case SKID_SC_FATALMENACE:
		result = SC_FATALMENACE(target, *in_pMsg, am);
		break;
	case SKID_SC_TRIANGLESHOT:
		result = SC_TRIANGLESHOT(target, *in_pMsg, am);
		break;
	case SKID_LG_CANNONSPEAR:
		result = LG_CANNONSPEAR(target, in_pMsg, &am);
		break;
	case SKID_LG_BANISHINGPOINT:
		result = LG_BANISHINGPOINT(target, in_pMsg, &am);
		break;
	case SKID_SR_GATEOFHELL:
		result = SR_GATEOFHELL(target, in_pMsg, &am);
		break;
	case SKID_SR_KNUCKLEARROW:
		result = SR_KNUCKLEARROW(target, in_pMsg, &am);
		break;
	case SKID_SR_GENTLETOUCH_QUIET:
		result = SR_GENTLETOUCH_QUIET(target, in_pMsg, &am);
		break;
	case SKID_SR_DRAGONCOMBO:
		result = SR_DRAGONCOMBO(target, in_pMsg, &am, false);
		break;
	case SKID_SR_TIGERCANNON:
		result = SR_TIGERCANNON(target, in_pMsg, &am, false);
		break;
	case SKID_SR_FALLENEMPIRE:
		result = SR_FALLENEMPIRE(target, in_pMsg, &am, false);
		break;
	case SKID_LG_SHIELDPRESS:
		result = LG_SHIELDPRESS(target, in_pMsg, &am);
		break;
	case SKID_LG_PINPOINTATTACK:
		result = LG_PINPOINTATTACK(target, in_pMsg, &am);
		break;
	case SKID_LG_RAGEBURST:
		result = LG_RAGEBURST(target, in_pMsg, &am);
		break;
	case SKID_LG_HESPERUSLIT:
		result = LG_HESPERUSLIT(target, in_pMsg, &am);
		break;
	case SKID_KO_JYUMONJIKIRI:
		result = CPCFriendClass::KO_JYUMONJIKIRI(this, target, *in_pMsg, am);
		break;
	case SKID_KO_KAIHOU:
		result = CPCFriendClass::KO_KAIHOU(this, target, *in_pMsg, am);
		break;
	case SKID_KO_SETSUDAN:
		result = CPCFriendClass::KO_SETSUDAN(this, target, *in_pMsg, am);
		break;
	case SKID_OB_AKAITSUKI:
		result = CPCFriendClass::OB_AKAITSUKI(this, target, *in_pMsg);
		break;
	case SKID_KG_KYOMU:
		result = CPCFriendClass::KG_KYOMU(this, target, *in_pMsg);
		break;
	case SKID_KO_GENWAKU:
		result = CPCFriendClass::KO_GENWAKU(this, target, *in_pMsg);
		break;
	case SKID_KO_JYUSATSU:
		result = CPCFriendClass::KO_JYUSATSU(this, target, *in_pMsg);
		break;
	case SKID_KO_KYOUGAKU:
		result = CPCFriendClass::KO_KYOUGAKU(this, target, *in_pMsg);
		break;
	case SKID_LG_OVERBRAND_PLUSATK:
		result = LG_OVERBRAND_PLUSATK(target, in_pMsg, &am);
		break;
	case SKID_WM_REVERBERATION_MELEE:
		result = WM_REVERBERATION_MELEE(target, *in_pMsg, am, MSGpar::GetInt(in_Var));
		break;
	case SKID_WM_REVERBERATION_MAGIC:
		result = WM_REVERBERATION_MAGIC(target, *in_pMsg, am, MSGpar::GetInt(in_Var));
		break;
	case SKID_WM_SEVERE_RAINSTORM_MELEE:
		result = WM_SEVERE_RAINSTORM_MELEE(target, *in_pMsg, am, MSGpar::GetInt(in_Var));
		break;
	case SKID_GN_SLINGITEM_RANGEMELEEATK:
		result = GN_SLINGITEM_RANGEMELEEATK(target, *in_pMsg, am, in_Var);
		break;
	case SKID_RL_MASS_SPIRAL: result = CPCFriendClass::RL_MASS_SPIRAL(this, target, *in_pMsg); break;
	case SKID_RL_BANISHING_BUSTER: result = CPCFriendClass::RL_BANISHING_BUSTER(this, target, *in_pMsg); break;
	case SKID_RL_S_STORM: result = CPCFriendClass::RL_S_STORM(this, target, *in_pMsg); break;
	case SKID_RL_C_MARKER: result = CPCFriendClass::RL_C_MARKER(this, target, *in_pMsg); break;
	case SKID_RL_AM_BLAST: result = CPCFriendClass::RL_AM_BLAST(this, target, *in_pMsg); break;
	case SKID_RL_SLUGSHOT: result = CPCFriendClass::RL_SLUGSHOT(this, target, *in_pMsg); break;
	case SKID_RL_HAMMER_OF_GOD: result = CPCFriendClass::RL_HAMMER_OF_GOD(this, target, *in_pMsg); break;
	case SKID_RL_R_TRIP_PLUSATK: result = CPCFriendClass::RL_R_TRIP_PLUSATK(this , *in_pMsg, am); break;
	case SKID_GC_DARKCROW: result = CPCFriendClass::GC_DARKCROW(this, target, *in_pMsg); break;
	case SKID_GN_ILLUSIONDOPING: result = CPCFriendClass::GN_ILLUSIONDOPING(this, target, *in_pMsg); break;
	case SKID_SR_FLASHCOMBO: result = CPCFriendClass::SR_FLASHCOMBO(this, target, *in_pMsg); break;
	case SKID_BA_MUSICALSTRIKE: result = CPCFriendClass::BA_MUSICALSTRIKE(this, target, *in_pMsg); break;
	case SKID_DC_THROWARROW: result = CPCFriendClass::DC_THROWARROW(this, target, *in_pMsg); break;
	case SKID_BA_PANGVOICE: result = CPCFriendClass::BA_PANGVOICE(this, target, *in_pMsg); break;
	case SKID_DC_WINKCHARM: result = CPCFriendClass::DC_WINKCHARM(this, target, *in_pMsg); break;
	case SKID_RG_BACKSTAP: result = CPCFriendClass::RG_BACKSTAP(this, target, *in_pMsg); break;
	case SKID_KN_BOWLINGBASH: result = CPCFriendClass::KN_BOWLINGBASH(this, target, *in_pMsg); break;
	case SKID_GS_TRACKING: result = CPCFriendClass::GS_TRACKING(this, target, *in_pMsg); break;
	case SKID_GS_PIERCINGSHOT: result = CPCFriendClass::GS_PIERCINGSHOT(this, target, *in_pMsg); break;
	case SKID_GS_RAPIDSHOWER: result = CPCFriendClass::GS_RAPIDSHOWER(this, target, *in_pMsg); break;
	case SKID_GS_DUST: result = CPCFriendClass::GS_DUST(this, target, *in_pMsg); break;
	case SKID_GS_FULLBUSTER: result = CPCFriendClass::GS_FULLBUSTER(this, target, *in_pMsg); break;
	case SKID_GS_SPREADATTACK: result = CPCFriendClass::GS_SPREADATTACK(this, target, *in_pMsg); break;
	case SKID_SP_SOULEXPLOSION: result = CPCFriendClass::SP_SOULEXPLOSION(this, target, *in_pMsg); break;
	case SKID_SP_SWHOO: result = CPCFriendClass::SP_SWHOO(this, target, *in_pMsg); break;
	case SKID_SP_SHA: result = CPCFriendClass::SP_SHA(this, target, *in_pMsg); break;
	case SKID_SP_SPA: result = CPCFriendClass::SP_SPA(this, target, *in_pMsg); break;
	case SKID_SP_CURSEEXPLOSION: result = CPCFriendClass::SP_CURSEEXPLOSION(this, target, *in_pMsg); break;
	case SKID_SJ_FLASHKICK: result = CPCFriendClass::SJ_FLASHKICK(this, target, *in_pMsg); break;
	case SKID_SJ_NOVAEXPLOSING: result = CPCFriendClass::SJ_NOVAEXPLOSING(this, target, *in_pMsg); break;
	case SKID_SJ_PROMINENCEKICK: result = CPCFriendClass::SJ_PROMINENCEKICK(this, target, *in_pMsg); break;
	case SKID_SJ_FALLINGSTAR_ATK2: result = CPCFriendClass::SJ_FALLINGSTAR_ATK2(this, target, *in_pMsg); break;
	case SKID_SU_BITE: result = CPCFriendClass::SU_BITE(this, target, *in_pMsg); break;
	case SKID_SU_SCRATCH: result = CPCFriendClass::SU_SCRATCH(this, target, *in_pMsg); break;
	case SKID_SU_CN_POWDERING: result = CPCFriendClass::SU_CN_POWDERING(this, target, *in_pMsg); break;
	case SKID_SU_SV_STEMSPEAR: result = CPCFriendClass::SU_SV_STEMSPEAR(this, target, *in_pMsg); break;
	case SKID_SU_SV_ROOTTWIST: result = CPCFriendClass::SU_SV_ROOTTWIST(this, target, *in_pMsg); break;
	case SKID_SU_SCAROFTAROU: result = CPCFriendClass::SU_SCAROFTAROU(this, target, *in_pMsg); break;
	case SKID_SU_PICKYPECK: result = CPCFriendClass::SU_PICKYPECK(this, target, *in_pMsg); break;
	case SKID_SU_LUNATICCARROTBEAT: result = CPCFriendClass::SU_LUNATICCARROTBEAT(this, target, *in_pMsg); break;
	case SKID_SU_SVG_SPIRIT: result = CPCFriendClass::SU_SVG_SPIRIT(this, target, *in_pMsg); break;
	default:
		result = Actor_ThirdJobSkillAttackToCharacter(in_SKID, target, in_pMsg, &am);
		break;
	}
	switch (result)
	{
	case SKILL_RETURN_SUCCESS:
		m_pcBattle.CheckPushingSkill(in_SKID, target);
		m_pcBattle.CheckSkillSpecialOption(in_SKID, target, 0, 0);
	case SKILL_RETURN_FAIL:
		BeginSkillPostDelay(in_SKID, in_pMsg->skLevel);
		break;
	}
}

// OFFSET: 0x005297BC
// FUNCTION: fn_06292
void CPC::OnThirdJobSkillOperateToCharacter(unsigned short in_SKID, int in_TargetAID, MSG_TYPE_SKILLDATA* in_pMsg,
	int in_Var)
{
	if (!m_mapRes)
		return;
	SKILL_RETURN result = SKILL_RETURN_UNKNOWN;
	CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo(in_SKID);
	if (!info)
	{
		SkillUseAck(in_SKID, 0, false, USESKILL_FAIL);
		return;
	}
	CCharacter* target = g_characterMgr.FastFindCharacter(in_TargetAID);
	if (!IsEnableThirdJobSkillOperate(in_SKID, target, info))
	{
		SkillUseAck(in_SKID, 0, false, USESKILL_FAIL);
		return;
	}
	std::pair<bool, int> r = info->IsSpellConditionGratify2nd(this, target, in_pMsg->skLevel, in_pMsg->spCost);
	if (!r.first)
	{
		SkillUseAck((unsigned short)in_pMsg->SKID, 0, false, (unsigned char)r.second);
		return;
	}
	switch (in_SKID)
	{
	case SKID_RK_ENCHANTBLADE:
		result = RK_ENCHANTBLADE(target, *in_pMsg);
		break;
	case SKID_RK_MILLENNIUMSHIELD:
		result = RK_MILLENNIUMSHIELD(180000);
		break;
	case SKID_RK_CRUSHSTRIKE:
		result = RK_CRUSHSTRIKE(*in_pMsg);
		break;
	case SKID_RK_REFRESH:
		result = RK_REFRESH(*in_pMsg);
		break;
	case SKID_RK_STONEHARDSKIN:
		result = RK_STONEHARDSKIN(in_pMsg);
		break;
	case SKID_RK_VITALITYACTIVATION:
		result = RK_VITALITYACTIVATION(in_pMsg);
		break;
	case SKID_RK_STORMBLAST:
		result = RK_STORMBLAST(in_pMsg);
		break;
	case SKID_RK_FIGHTINGSPIRIT:
		result = RK_FIGHTINGSPIRIT(in_pMsg);
		break;
	case SKID_RK_ABUNDANCE:
		result = RK_ABUNDANCE(in_pMsg);
		break;
	case SKID_RK_PHANTOMTHRUST:
		result = RK_PHANTOMTHRUST(target, in_pMsg);
		break;
	case SKID_GC_VENOMIMPRESS:
		result = GC_VENOMIMPRESS(target, *in_pMsg);
		break;
	case SKID_GC_CREATENEWPOISON:
		result = GC_CREATENEWPOISON(*in_pMsg);
		break;
	case SKID_GC_WEAPONBLOCKING:
		result = GC_WEAPONBLOCKING(*in_pMsg);
		break;
	case SKID_GC_COUNTERSLASH:
		result = GC_COUNTERSLASH(*in_pMsg);
		break;
	case SKID_GC_WEAPONCRUSH:
		result = GC_WEAPONCRUSH(*in_pMsg);
		break;
	case SKID_GC_ROLLINGCUTTER:
		result = GC_ROLLINGCUTTER(*in_pMsg);
		break;
	case SKID_GC_ANTIDOTE:
		result = GC_ANTIDOTE(target, *in_pMsg);
		break;
	case SKID_GC_POISONINGWEAPON:
		result = GC_POISONINGWEAPON(*in_pMsg);
		break;
	case SKID_AB_ANCILLA:
		result = AB_ANCILLA(*in_pMsg);
		break;
	case SKID_AB_CLEMENTIA:
		result = AB_CLEMENTIA(*in_pMsg);
		break;
	case SKID_AB_CANTO:
		result = AB_CANTO(*in_pMsg);
		break;
	case SKID_AB_CHEAL:
		result = AB_CHEAL(*in_pMsg);
		break;
	case SKID_AB_PRAEFATIO:
		result = AB_PRAEFATIO(target, *in_pMsg);
		break;
	case SKID_AB_ORATIO:
		result = AB_ORATIO(target, *in_pMsg);
		break;
	case SKID_AB_LAUDAAGNUS:
		result = AB_LAUDAAGNUS(target, *in_pMsg);
		break;
	case SKID_AB_LAUDARAMUS:
		result = AB_LAUDARAMUS(target, *in_pMsg);
		break;
	case SKID_AB_RENOVATIO:
		result = AB_RENOVATIO(target, *in_pMsg);
		break;
	case SKID_AB_CLEARANCE:
		result = AB_CLEARANCE(target, *in_pMsg);
		break;
	case SKID_AB_EXPIATIO:
		result = AB_EXPIATIO(target, *in_pMsg);
		break;
	case SKID_AB_DUPLELIGHT:
		result = AB_DUPLELIGHT(target, *in_pMsg);
		break;
	case SKID_AB_SILENTIUM:
		result = AB_SILENTIUM(target, *in_pMsg);
		break;
	case SKID_WL_WHITEIMPRISON:
		result = WL_WHITEIMPRISON(target, *in_pMsg);
		break;
	case SKID_WL_FROSTMISTY:
		result = WL_FROSTMISTY(target, *in_pMsg);
		break;
	case SKID_WL_JACKFROST:
		result = WL_JACKFROST(target, *in_pMsg);
		break;
	case SKID_WL_RECOGNIZEDSPELL:
		result = WL_RECOGNIZEDSPELL(target, *in_pMsg);
		break;
	case SKID_WL_STASIS:
		result = WL_STASIS(target, *in_pMsg);
		break;
	case SKID_WL_SUMMONFB:
		result = WL_SUMMONFB(target, *in_pMsg);
		break;
	case SKID_WL_SUMMONBL:
		result = WL_SUMMONBL(target, *in_pMsg);
		break;
	case SKID_WL_SUMMONWB:
		result = WL_SUMMONWB(target, *in_pMsg);
		break;
	case SKID_WL_SUMMONSTONE:
		result = WL_SUMMONSTONE(target, *in_pMsg);
		break;
	case SKID_WL_READING_SB:
		result = WL_READING_SB(target, *in_pMsg);
		break;
	case SKID_RA_FEARBREEZE:
		result = RA_FEARBREEZE(*in_pMsg);
		break;
	case SKID_RA_WUGRIDER:
		result = RA_WUGRIDER(in_pMsg);
		break;
	case SKID_RA_WUGDASH:
		result = RA_WUGDASH(in_pMsg);
		break;
	case SKID_RA_SENSITIVEKEEN:
		result = RA_SENSITIVEKEEN(*in_pMsg);
		break;
	case SKID_RA_CAMOUFLAGE:
		result = RA_CAMOUFLAGE(in_pMsg);
		break;
	case SKID_RA_WUGMASTERY:
		result = RA_WUGMASTERY(*in_pMsg);
		break;
	case SKID_NC_F_SIDESLIDE:
		result = NC_F_SIDESLIDE(*in_pMsg);
		break;
	case SKID_NC_B_SIDESLIDE:
		result = NC_B_SIDESLIDE(*in_pMsg);
		break;
	case SKID_NC_ACCELERATION:
		result = NC_ACCELERATION(*in_pMsg);
		break;
	case SKID_NC_HOVERING:
		result = NC_HOVERING(*in_pMsg);
		break;
	case SKID_NC_SELFDESTRUCTION:
		result = NC_SELFDESTRUCTION(*in_pMsg);
		break;
	case SKID_NC_SHAPESHIFT:
		result = NC_SHAPESHIFT(*in_pMsg);
		break;
	case SKID_NC_EMERGENCYCOOL:
		result = NC_EMERGENCYCOOL(*in_pMsg);
		break;
	case SKID_NC_INFRAREDSCAN:
		result = NC_INFRAREDSCAN(*in_pMsg);
		break;
	case SKID_NC_MAGNETICFIELD:
		result = NC_MAGNETICFIELD(*in_pMsg);
		break;
	case SKID_NC_NEUTRALBARRIER:
		result = NC_NEUTRALBARRIER(*in_pMsg);
		break;
	case SKID_NC_STEALTHFIELD:
		result = NC_STEALTHFIELD(*in_pMsg);
		break;
	case SKID_NC_REPAIR:
		result = NC_REPAIR(target, *in_pMsg);
		break;
	case SKID_NC_AXETORNADO:
		result = NC_AXETORNADO(*in_pMsg);
		break;
	case SKID_NC_DISJOINT:
		result = NC_DISJOINT(target, *in_pMsg);
		break;
	case SKID_SC_REPRODUCE:
		result = SC_REPRODUCE(*in_pMsg);
		break;
	case SKID_SC_AUTOSHADOWSPELL:
		result = SC_AUTOSHADOWSPELL(*in_pMsg);
		break;
	case SKID_SC_BODYPAINT:
		result = SC_BODYPAINT(*in_pMsg);
		break;
	case SKID_SC_INVISIBILITY:
		result = SC_INVISIBILITY(*in_pMsg);
		break;
	case SKID_SC_DEADLYINFECT:
		result = SC_DEADLYINFECT(*in_pMsg);
		break;
	case SKID_SC_FEINTBOMB:
		result = SC_FEINTBOMB(*in_pMsg);
		break;
	case SKID_WA_SWING_DANCE:
		result = WA_SWING_DANCE(*in_pMsg);
		break;
	case SKID_WA_SYMPHONY_OF_LOVER:
		result = WA_SYMPHONY_OF_LOVER(*in_pMsg);
		break;
	case SKID_MI_RUSH_WINDMILL:
		result = MI_RUSH_WINDMILL(*in_pMsg);
		break;
	case SKID_MI_ECHOSONG:
		result = MI_ECHOSONG(*in_pMsg);
		break;
	case SKID_MI_HARMONIZE:
		result = MI_HARMONIZE(target, *in_pMsg);
		break;
	case SKID_WA_MOONLIT_SERENADE:
		result = WA_MOONLIT_SERENADE(*in_pMsg);
		break;
	case SKID_LG_REFLECTDAMAGE:
		result = LG_REFLECTDAMAGE(in_pMsg);
		break;
	case SKID_LG_TRAMPLE:
		result = LG_TRAMPLE(in_pMsg);
		break;
	case SKID_LG_FORCEOFVANGUARD:
		result = LG_FORCEOFVANGUARD(in_pMsg);
		break;
	case SKID_LG_SHIELDSPELL:
		result = LG_SHIELDSPELL(in_pMsg);
		break;
	case SKID_LG_EXEEDBREAK:
		result = LG_EXEEDBREAK(in_pMsg);
		break;
	case SKID_LG_PRESTIGE:
		result = LG_PRESTIGE(in_pMsg);
		break;
	case SKID_LG_BANDING:
		result = LG_BANDING(in_pMsg);
		break;
	case SKID_LG_MOONSLASHER:
		result = LG_MOONSLASHER(in_pMsg);
		break;
	case SKID_LG_PIETY:
		result = LG_PIETY(target, in_pMsg);
		break;
	case SKID_LG_EARTHDRIVE:
		result = LG_EARTHDRIVE(in_pMsg);
		break;
	case SKID_LG_INSPIRATION:
		result = LG_INSPIRATION(in_pMsg);
		break;
	case SKID_SR_SKYNETBLOW:
		result = SR_SKYNETBLOW(in_pMsg);
		break;
	case SKID_SR_EARTHSHAKER:
		result = SR_EARTHSHAKER(in_pMsg);
		break;
	case SKID_SR_RAMPAGEBLASTER:
		result = SR_RAMPAGEBLASTER(in_pMsg);
		break;
	case SKID_SR_CRESCENTELBOW:
		result = SR_CRESCENTELBOW(in_pMsg);
		break;
	case SKID_SR_CRESCENTELBOW_AUTOSPELL:
		result = SR_CRESCENTELBOW_AUTOSPELL(target, in_pMsg, MSGpar::GetInt(in_Var));
		break;
	case SKID_SR_WINDMILL:
		result = SR_WINDMILL(in_pMsg);
		break;
	case SKID_SR_CURSEDCIRCLE:
		result = SR_CURSEDCIRCLE(in_pMsg);
		break;
	case SKID_SR_LIGHTNINGWALK:
		result = SR_LIGHTNINGWALK(in_pMsg);
		break;
	case SKID_SR_RAISINGDRAGON:
		result = SR_RAISINGDRAGON(in_pMsg);
		break;
	case SKID_SR_GENTLETOUCH_ENERGYGAIN:
		result = SR_GENTLETOUCH_ENERGYGAIN(in_pMsg);
		break;
	case SKID_SR_GENTLETOUCH_CHANGE:
		result = SR_GENTLETOUCH_CHANGE(target, in_pMsg);
		break;
	case SKID_SR_GENTLETOUCH_REVITALIZE:
		result = SR_GENTLETOUCH_REVITALIZE(target, in_pMsg);
		break;
	case SKID_SR_ASSIMILATEPOWER:
		result = SR_ASSIMILATEPOWER(in_pMsg);
		break;
	case SKID_SR_POWERVELOCITY:
		result = SR_POWERVELOCITY(target, in_pMsg);
		break;
	case SKID_SC_SHADOWFORM:
		result = SC_SHADOWFORM(target, *in_pMsg);
		break;
	case SKID_SC_ENERVATION:
		result = SC_ENERVATION(target, *in_pMsg);
		break;
	case SKID_SC_GROOMY:
		result = SC_GROOMY(target, *in_pMsg);
		break;
	case SKID_SC_IGNORANCE:
		result = SC_IGNORANCE(target, *in_pMsg);
		break;
	case SKID_SC_LAZINESS:
		result = SC_LAZINESS(target, *in_pMsg);
		break;
	case SKID_SC_UNLUCKY:
		result = SC_UNLUCKY(target, *in_pMsg);
		break;
	case SKID_SC_WEAKNESS:
		result = SC_WEAKNESS(target, *in_pMsg);
		break;
	case SKID_SC_STRIPACCESSARY:
		result = SC_STRIPACCESSARY(target, *in_pMsg);
		break;
	case SKID_WM_DEADHILLHERE:
		result = WM_DEADHILLHERE(target, *in_pMsg);
		break;
	case SKID_WM_SIRCLEOFNATURE:
		result = WM_SIRCLEOFNATURE(*in_pMsg);
		break;
	case SKID_WM_LULLABY_DEEPSLEEP:
		result = WM_LULLABY_DEEPSLEEP(*in_pMsg);
		break;
	case SKID_WM_RANDOMIZESPELL:
		result = WM_RANDOMIZESPELL(*in_pMsg, target);
		break;
	case SKID_WM_SONG_OF_MANA:
		result = WM_SONG_OF_MANA(*in_pMsg);
		break;
	case SKID_WM_DANCE_WITH_WUG:
		result = WM_DANCE_WITH_WUG(*in_pMsg);
		break;
	case SKID_WM_GLOOMYDAY:
		result = WM_GLOOMYDAY(target, *in_pMsg);
		break;
	case SKID_WM_SATURDAY_NIGHT_FEVER:
		result = WM_SATURDAY_NIGHT_FEVER(*in_pMsg);
		break;
	case SKID_WM_LERADS_DEW:
		result = WM_LERADS_DEW(*in_pMsg);
		break;
	case SKID_WM_MELODYOFSINK:
		result = WM_MELODYOFSINK(*in_pMsg);
		break;
	case SKID_WM_BEYOND_OF_WARCRY:
		result = WM_BEYOND_OF_WARCRY(*in_pMsg);
		break;
	case SKID_WM_UNLIMITED_HUMMING_VOICE:
		result = WM_UNLIMITED_HUMMING_VOICE(*in_pMsg);
		break;
	case SKID_SO_STRIKING:
		result = SO_STRIKING(target, *in_pMsg);
		break;
	case SKID_SO_FIREWALK:
		result = SO_PROPERTYWALK(*in_pMsg, 0xdc);
		break;
	case SKID_SO_ELECTRICWALK:
		result = SO_PROPERTYWALK(*in_pMsg, 0xdd);
		break;
	case SKID_SO_SPELLFIST:
		result = SO_SPELLFIST(*in_pMsg);
		break;
	case SKID_SO_EL_CONTROL:
		result = SO_EL_CONTROL(*in_pMsg);
		break;
	case SKID_SO_SUMMON_AGNI:
		result = SO_SUMMON_AGNI(*in_pMsg);
		break;
	case SKID_SO_SUMMON_AQUA:
		result = SO_SUMMON_AQUA(*in_pMsg);
		break;
	case SKID_SO_SUMMON_VENTUS:
		result = SO_SUMMON_VENTUS(*in_pMsg);
		break;
	case SKID_SO_SUMMON_TERA:
		result = SO_SUMMON_TERA(*in_pMsg);
		break;
	case SKID_SO_EL_ACTION:
		result = SO_EL_ACTION(target, *in_pMsg);
		break;
	case SKID_SO_EL_ANALYSIS:
		result = SO_EL_ANALYSIS(*in_pMsg);
		break;
	case SKID_KO_MAKIBISHI:
		in_pMsg->xPos = m_pathInfo.m_moveInfo.xPos;
		in_pMsg->yPos = m_pathInfo.m_moveInfo.yPos;
		result = CPCFriendClass::KO_MAKIBISHI(this, *in_pMsg);
		break;
	case SKID_OB_ZANGETSU:
		result = CPCFriendClass::OB_ZANGETSU(this, target, *in_pMsg);
		break;
	case SKID_KG_KAGEMUSYA:
		result = CPCFriendClass::KG_KAGEMUSYA(this, target, *in_pMsg);
		break;
	case SKID_KO_HAPPOKUNAI:
		result = CPCFriendClass::KO_HAPPOKUNAI(this, *in_pMsg);
		break;
	case SKID_KO_MEIKYOUSISUI:
		result = CPCFriendClass::KO_MEIKYOUSISUI(this, *in_pMsg);
		break;
	case SKID_KO_KAHU_ENTEN:
		result = CPCFriendClass::KO_KAHU_ENTEN(this, *in_pMsg);
		break;
	case SKID_KO_HYOUHU_HUBUKI:
		result = CPCFriendClass::KO_HYOUHU_HUBUKI(this, *in_pMsg);
		break;
	case SKID_KO_YAMIKUMO:
		result = CPCFriendClass::KO_YAMIKUMO(this, *in_pMsg);
		break;
	case SKID_KO_KAZEHU_SEIRAN:
		result = CPCFriendClass::KO_KAZEHU_SEIRAN(this, *in_pMsg);
		break;
	case SKID_KO_DOHU_KOUKAI:
		result = CPCFriendClass::KO_DOHU_KOUKAI(this, *in_pMsg);
		break;
	case SKID_SO_EL_CURE:
		result = SO_EL_CURE(*in_pMsg);
		break;
	case SKID_KO_ZANZOU:
		result = CPCFriendClass::KO_ZANZOU(this, *in_pMsg);
		break;
	case SKID_KO_IZAYOI:
		result = CPCFriendClass::KO_IZAYOI(this, *in_pMsg);
		break;
	case SKID_KG_KAGEHUMI:
		result = CPCFriendClass::KG_KAGEHUMI(this, *in_pMsg);
		break;
	case SKID_OB_OBOROGENSOU:
		result = CPCFriendClass::OB_OBOROGENSOU(this, target, *in_pMsg);
		break;
	case SKID_SR_GENTLETOUCH_CURE:
		result = SR_GENTLETOUCH_CURE(target, *in_pMsg);
		break;
	case SKID_WM_VOICEOFSIREN:
		result = WM_VOICEOFSIREN(*in_pMsg);
		break;
	case SKID_GN_WALLOFTHORN:
		result = GN_WALLOFTHORN(target, *in_pMsg);
		break;
	case SKID_ALL_RAY_OF_PROTECTION:
		result = ALL_RAY_OF_PROTECTION(*in_pMsg);
		break;
	case SKID_AB_SECRAMENT:
		result = AB_SECRAMENT(target, *in_pMsg);
		break;
	case SKID_SR_HOWLINGOFLION:
		result = SR_HOWLINGOFLION(*in_pMsg);
		break;
	case SKID_GN_MANDRAGORA:
		result = GN_MANDRAGORA(*in_pMsg);
		break;
	case SKID_GN_SLINGITEM:
		result = GN_SLINGITEM(target, *in_pMsg);
		break;
	case SKID_GN_CHANGEMATERIAL:
		result = GN_CHANGEMATERIAL(*in_pMsg);
		break;
	case SKID_GN_MIX_COOKING:
		result = GN_MIX_COOKING(*in_pMsg);
		break;
	case SKID_GN_MAKEBOMB:
		result = GN_MAKEBOMB(*in_pMsg);
		break;
	case SKID_GN_S_PHARMACY:
		result = GN_S_PHARMACY(*in_pMsg);
		break;
	case SKID_MC_CARTDECORATE:
		result = MC_CARTDECORATE(*in_pMsg);
		break;
	case SKID_GN_CART_TORNADO:
		result = GN_CART_TORNADO(*in_pMsg);
		break;
	case SKID_GN_CARTBOOST:
		result = GN_CARTBOOST(*in_pMsg);
		break;
	case 5071: result = Skill5071(this, *in_pMsg); break;
	case SKID_SU_HIDE: result = CPCFriendClass::SU_HIDE(this, *in_pMsg); break;
	case SKID_BA_WHISTLE: result = CPCFriendClass::BA_WHISTLE(this, *in_pMsg); break;
	case SKID_BA_ASSASSINCROSS: result = CPCFriendClass::BA_ASSASSINCROSS(this, *in_pMsg); break;
	case SKID_BA_POEMBRAGI: result = CPCFriendClass::BA_POEMBRAGI(this, *in_pMsg); break;
	case SKID_BA_APPLEIDUN: result = CPCFriendClass::BA_APPLEIDUN(this, *in_pMsg); break;
	case SKID_DC_HUMMING: result = CPCFriendClass::DC_HUMMING(this, *in_pMsg); break;
	case SKID_DC_FORTUNEKISS: result = CPCFriendClass::DC_FORTUNEKISS(this, *in_pMsg); break;
	case SKID_DC_SERVICEFORYOU: result = CPCFriendClass::DC_SERVICEFORYOU(this, *in_pMsg); break;
	case SKID_BD_RICHMANKIM: result = CPCFriendClass::BD_RICHMANKIM(this, *in_pMsg); break;
	case SKID_BD_DRUMBATTLEFIELD: result = CPCFriendClass::BD_DRUMBATTLEFIELD(this, *in_pMsg); break;
	case SKID_BD_RINGNIBELUNGEN: result = CPCFriendClass::BD_RINGNIBELUNGEN(this, *in_pMsg); break;
	case SKID_BD_INTOABYSS: result = CPCFriendClass::BD_INTOABYSS(this, *in_pMsg); break;
	case SKID_BD_SIEGFRIED: result = CPCFriendClass::BD_SIEGFRIED(this, *in_pMsg); break;
	case SKID_BD_ETERNALCHAOS: result = CPCFriendClass::BD_ETERNALCHAOS(this, *in_pMsg); break;
	case SKID_BD_ROKISWEIL: result = CPCFriendClass::BD_ROKISWEIL(this, *in_pMsg); break;
	case SKID_BA_DISSONANCE: result = CPCFriendClass::BA_DISSONANCE(this, *in_pMsg); break;
	case SKID_DC_UGLYDANCE: result = CPCFriendClass::DC_UGLYDANCE(this, *in_pMsg); break;
	case SKID_DC_DONTFORGETME: result = CPCFriendClass::DC_DONTFORGETME(this, *in_pMsg); break;
	case SKID_BD_ADAPTATION: result = CPCFriendClass::BD_ADAPTATION(this, *in_pMsg); break;
	case SKID_BD_LULLABY: result = CPCFriendClass::BD_LULLABY(this, *in_pMsg); break;
	case SKID_MC_LOUD: result = MC_LOUD(*in_pMsg); break;
	case SKID_GS_MADNESSCANCEL: result = CPCFriendClass::GS_MADNESSCANCEL(this, *in_pMsg); break;
	case SKID_GS_MAGICALBULLET: result = CPCFriendClass::GS_MAGICALBULLET(this, *in_pMsg); break;
	case SKID_SU_STOOP: result = CPCFriendClass::SU_STOOP(this, *in_pMsg); break;
	case SKID_SU_ARCLOUSEDASH: result = CPCFriendClass::SU_ARCLOUSEDASH(this, target, *in_pMsg); break;
	case SKID_SU_TUNABELLY: result = CPCFriendClass::SU_TUNABELLY(this, target, *in_pMsg); break;
	case SKID_SU_TUNAPARTY: result = CPCFriendClass::SU_TUNAPARTY(this, target, *in_pMsg); break;
	case SKID_SU_BUNCHOFSHRIMP: result = CPCFriendClass::SU_BUNCHOFSHRIMP(this, *in_pMsg); break;
	case SKID_SU_FRESHSHRIMP: result = CPCFriendClass::SU_FRESHSHRIMP(this, target, *in_pMsg); break;
	case SKID_GM_ITEM_ATKMAX: result = GM_ITEM_ATKMAX(*in_pMsg); break;
	case SKID_GM_ITEM_ATKMIN: result = GM_ITEM_ATKMIN(*in_pMsg); break;
	case SKID_GM_ITEM_MATKMAX: result = GM_ITEM_MATKMAX(*in_pMsg); break;
	case SKID_GM_ITEM_MATKMIN: result = GM_ITEM_MATKMIN(*in_pMsg); break;
	case SKID_RL_RICHS_COIN: result = CPCFriendClass::RL_RICHS_COIN(this, *in_pMsg); break;
	case SKID_RL_B_TRAP: result = CPCFriendClass::RL_B_TRAP(this, *in_pMsg); break;
	case SKID_RL_FLICKER: result = CPCFriendClass::RL_FLICKER(this, *in_pMsg); break;
	case SKID_RL_E_CHAIN: result = CPCFriendClass::RL_E_CHAIN(this, *in_pMsg); break;
	case SKID_RL_QD_SHOT: result = CPCFriendClass::RL_QD_SHOT(this, *in_pMsg); break;
	case SKID_RL_FIREDANCE: result = CPCFriendClass::RL_FIREDANCE(this , target, *in_pMsg); break;
	case SKID_RL_H_MINE: result = CPCFriendClass::RL_H_MINE(this, target, *in_pMsg); break;
	case SKID_RL_P_ALTER: result = CPCFriendClass::RL_P_ALTER(this, *in_pMsg); break;
	case SKID_RL_D_TAIL: result = CPCFriendClass::RL_D_TAIL(this, *in_pMsg); break;
	case SKID_RL_HEAT_BARREL: result = CPCFriendClass::RL_HEAT_BARREL(this, *in_pMsg); break;
	case SKID_RL_R_TRIP: result = CPCFriendClass::RL_R_TRIP(this, *in_pMsg); break;
	case SKID_SJ_LIGHTOFMOON: result = CPCFriendClass::SJ_LIGHTOFMOON(this, *in_pMsg); break;
	case SKID_SJ_FULLMOONKICK: result = CPCFriendClass::SJ_FULLMOONKICK(this, *in_pMsg); break;
	case SKID_SJ_NEWMOONKICK: result = CPCFriendClass::SJ_NEWMOONKICK(this, *in_pMsg); break;
	case SKID_SJ_LUNARSTANCE: result = CPCFriendClass::SJ_LUNARSTANCE(this, *in_pMsg); break;
	case SKID_SJ_DOCUMENT: result = CPCFriendClass::SJ_DOCUMENT(this, *in_pMsg); break;
	case SKID_SJ_UNIVERSESTANCE: result = CPCFriendClass::SJ_UNIVERSESTANCE(this, *in_pMsg); break;
	case SKID_SJ_STAREMPEROR: result = CPCFriendClass::SJ_STAREMPEROR(this, *in_pMsg); break;
	case SKID_SJ_SUNSTANCE: result = CPCFriendClass::SJ_SUNSTANCE(this, *in_pMsg); break;
	case SKID_SJ_LIGHTOFSTAR: result = CPCFriendClass::SJ_LIGHTOFSTAR(this, *in_pMsg); break;
	case SKID_SJ_BOOKOFDIMENSION: result = CPCFriendClass::SJ_BOOKOFDIMENSION(this, *in_pMsg); break;
	case SKID_SJ_FALLINGSTAR: result = CPCFriendClass::SJ_FALLINGSTAR(this, *in_pMsg); break;
	case SKID_SJ_FALLINGSTAR_ATK: result = CPCFriendClass::SJ_FALLINGSTAR_ATK(this, *in_pMsg); break;
	case SKID_SU_POWEROFFLOCK: result = CPCFriendClass::SU_POWEROFFLOCK(this, *in_pMsg); break;
	case SKID_SU_HISS: result = CPCFriendClass::SU_HISS(this, *in_pMsg); break;
	case SKID_SU_CHATTERING: result = CPCFriendClass::SU_CHATTERING(this, *in_pMsg); break;
	case SKID_SU_MEOWMEOW: result = CPCFriendClass::SU_MEOWMEOW(this, *in_pMsg); break;
	case SKID_SU_GROOMING: result = CPCFriendClass::SU_GROOMING(this, *in_pMsg); break;
	case SKID_SU_PURRING: result = CPCFriendClass::SU_PURRING(this, *in_pMsg); break;
	case SKID_SU_SHRIMPARTY: result = CPCFriendClass::SU_SHRIMPARTY(this, *in_pMsg); break;
	case SKID_ALL_ASSISTANT_VENDING: result = StoreAssistant::UseVendingSkill(this, *in_pMsg); break;
	case SKID_ALL_ASSISTANT_BUYING: result = StoreAssistant::UseBuyingSkill(this, *in_pMsg); break;
	case SKID_WE_CALLALLFAMILY: result = CPCFriendClass::WE_CALLALLFAMILY(this, *in_pMsg); break;
	case SKID_WE_ONEFOREVER: result = CPCFriendClass::WE_ONEFOREVER(this, target, *in_pMsg); break;
	case SKID_WE_CHEERUP: result = CPCFriendClass::WE_CHEERUP(this, *in_pMsg); break;
	case 5069: result = Skill5069(this, *in_pMsg); break;
	case 5070: result = Skill5070(this, *in_pMsg); break;
	case SKID_SJ_GRAVITYCONTROL: result = CPCFriendClass::SJ_GRAVITYCONTROL(this, target, *in_pMsg); break;
	case SKID_SJ_SOLARBURST: result = CPCFriendClass::SJ_SOLARBURST(this, *in_pMsg); break;
	case SKID_SJ_STARSTANCE: result = CPCFriendClass::SJ_STARSTANCE(this, *in_pMsg); break;
	case SKID_SJ_LIGHTOFSUN: result = CPCFriendClass::SJ_LIGHTOFSUN(this, *in_pMsg); break;
	case SKID_SP_SOULCOLLECT: result = CPCFriendClass::SP_SOULCOLLECT(this, *in_pMsg); break;
	case SKID_SP_SOULGOLEM: result = CPCFriendClass::SP_SOULGOLEM(this, target, *in_pMsg); break;
	case SKID_SP_SOULSHADOW: result = CPCFriendClass::SP_SOULSHADOW(this, target, *in_pMsg); break;
	case SKID_SP_SOULFALCON: result = CPCFriendClass::SP_SOULFALCON(this, target, *in_pMsg); break;
	case SKID_SP_SOULFAIRY: result = CPCFriendClass::SP_SOULFAIRY(this, target, *in_pMsg); break;
	case SKID_SP_SOULUNITY: result = CPCFriendClass::SP_SOULUNITY(this, *in_pMsg); break;
	case SKID_SP_SOULCURSE: result = CPCFriendClass::SP_SOULCURSE(this, target, *in_pMsg); break;
	case SKID_SP_SOULDIVISION: result = CPCFriendClass::SP_SOULDIVISION(this, target, *in_pMsg); break;
	case SKID_SP_SOULREAPER: result = CPCFriendClass::SP_SOULREAPER(this, *in_pMsg); break;
	case SKID_SP_SOULREVOLVE: result = CPCFriendClass::SP_SOULREVOLVE(this, target, *in_pMsg); break;
	case SKID_SP_KAUTE: result = CPCFriendClass::SP_KAUTE(this, target, *in_pMsg); break;
	case SKID_ECL_SNOWFLIP: result = CPCFriendClass::ECL_SNOWFLIP(this, target, *in_pMsg); break;
	case SKID_ECL_PEONYMAMY: result = CPCFriendClass::ECL_PEONYMAMY(this, target, *in_pMsg); break;
	case SKID_ECL_SADAGUI: result = CPCFriendClass::ECL_SADAGUI(this, target, *in_pMsg); break;
	case SKID_ECL_SEQUOIADUST: result = CPCFriendClass::ECL_SEQUOIADUST(this, target, *in_pMsg); break;
	case SKID_RA_UNLIMIT: result = CPCFriendClass::RA_UNLIMIT(this, *in_pMsg); break;
	case SKID_RK_LUXANIMA: result = CPCFriendClass::RK_LUXANIMA(this); break;
	case SKID_WM_FRIGG_SONG: result = CPCFriendClass::WM_FRIGG_SONG(this, *in_pMsg); break;
	case SKID_SO_ELEMENTAL_SHIELD: result = CPCFriendClass::SO_ELEMENTAL_SHIELD(this, *in_pMsg); break;
	case SKID_SC_ESCAPE: result = CPCFriendClass::SC_ESCAPE(this, *in_pMsg); break;
	case SKID_AB_OFFERTORIUM: result = CPCFriendClass::AB_OFFERTORIUM(this, *in_pMsg); break;
	case SKID_WL_TELEKINESIS_INTENSE: result = CPCFriendClass::WL_TELEKINESIS_INTENSE(this, *in_pMsg); break;
	case SKID_LG_KINGS_GRACE: result = CPCFriendClass::LG_KINGS_GRACE(this, *in_pMsg); break;
	case SKID_ALL_FULL_THROTTLE: result = CPCFriendClass::ALL_FULL_THROTTLE(this, *in_pMsg); break;
	case SKID_CG_SPECIALSINGER: result = CPCFriendClass::CG_SPECIALSINGER(this, *in_pMsg); break;
	case SKID_AB_VITUPERATUM: result = CPCFriendClass::AB_VITUPERATUM(this, target, *in_pMsg); break;
	case SKID_AB_CONVENIO: result = CPCFriendClass::AB_CONVENIO(this, *in_pMsg); break;
	case SKID_AB_EUCHARISTICA:
	case SKID_WL_RADIUS:
	case SKID_WL_FREEZE_SP:
		break;
	default:
		result = Actor_ThirdJobSkillOperateToCharacter(in_SKID, target, in_pMsg);
		break;
	}
	switch (result)
	{
	case SKILL_RETURN_SUCCESS:
		if (in_SKID == SKID_GC_CLOAKINGEXCEED)
			NotifyUseSkill(SKID_GC_CLOAKINGEXCEED, in_TargetAID, GetAccountID(), -1, true);
		else if (MSGpar::IsNotifySkillAck(in_SKID, in_Var))
			NotifyUseSkill(in_SKID, in_TargetAID, GetAccountID(), in_pMsg->skLevel, true);
		BeginSkillPostDelay(in_SKID, in_pMsg->skLevel);
		m_pcBattle.CheckPushingSkill(in_SKID, target);
		m_pcBattle.CheckSkillSpecialOption(in_SKID, target, 0, 0);
		break;
	case SKILL_RETURN_FAILED_POSTDEALY:
		BeginSkillPostDelay(in_SKID, in_pMsg->skLevel);
		break;
	}
}

void CPC::OnThirdJobSkillToGround(unsigned short in_SKID, MSG_TYPE_SKILLDATA* in_pMsg, MSGpar::CVar in_Var)
{
	OnThirdJobSkillToGround(in_SKID, in_pMsg, MSGpar::GetInt(in_Var));
}

// OFFSET: 0x0052AEC6
// FUNCTION: fn_06293
void CPC::OnThirdJobSkillToGround(unsigned short in_SKID, MSG_TYPE_SKILLDATA* in_pMsg, int in_Dir)
{
	unsigned short skid = in_SKID;
	MSG_TYPE_SKILLDATA* msg = in_pMsg;
	if (!m_mapRes)
		return;
	CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo(skid);
	if (!info)
	{
		SkillUseAck(skid, 0, false, USESKILL_FAIL);
		return;
	}
	std::pair<bool, int> r = info->IsSpellConditionGratify2nd(this, this, msg->skLevel, msg->spCost);
	if (!r.first)
	{
		SkillUseAck((unsigned short)msg->SKID, 0, false, (unsigned char)r.second);
		return;
	}
	if (!EXCEPTION_OnThirdJobSkillToGround_IsEnableCreateSkill(this, skid, msg->xPos, msg->yPos))
		return;
	SKILL_RETURN result = SKILL_RETURN_UNKNOWN;
	switch (skid)
	{
	case SKID_RK_DRAGONBREATH:
		result = RK_DRAGONBREATH(msg);
		break;
	case SKID_GC_POISONSMOKE:
		result = GC_POISONSMOKE(*msg);
		break;
	case SKID_AB_EPICLESIS:
		result = AB_EPICLESIS(*msg);
		break;
	case SKID_WL_COMET:
		result = WL_COMET(*msg);
		break;
	case SKID_WL_EARTHSTRAIN:
		result = WL_EARTHSTRAIN(*msg);
		break;
	case SKID_RA_DETONATOR:
		result = RA_DETONATOR(msg);
		break;
	case SKID_RA_ELECTRICSHOCKER:
		result = RA_ELECTRICSHOCKER(*msg);
		break;
	case SKID_RA_CLUSTERBOMB:
		result = RA_CLUSTERBOMB(*msg);
		break;
	case SKID_RA_MAGENTATRAP:
		result = RA_MAGENTATRAP(*msg);
		break;
	case SKID_RA_COBALTTRAP:
		result = RA_COBALTTRAP(*msg);
		break;
	case SKID_RA_MAIZETRAP:
		result = RA_MAIZETRAP(*msg);
		break;
	case SKID_RA_VERDURETRAP:
		result = RA_VERDURETRAP(*msg);
		break;
	case SKID_RA_FIRINGTRAP:
		result = RA_FIRINGTRAP(*msg);
		break;
	case SKID_RA_ICEBOUNDTRAP:
		result = RA_ICEBOUNDTRAP(*msg);
		break;
	case SKID_NC_COLDSLOWER:
		result = NC_COLDSLOWER(*msg);
		break;
	case SKID_NC_SILVERSNIPER:
		result = NC_SILVERSNIPER(*msg);
		break;
	case SKID_NC_MAGICDECOY:
		result = NC_MAGICDECOY(*msg);
		break;
	case SKID_SC_MANHOLE:
		result = SC_MANHOLE(*msg);
		break;
	case SKID_SC_DIMENSIONDOOR:
		result = SC_DIMENSIONDOOR(*msg);
		break;
	case SKID_SC_CHAOSPANIC:
		result = SC_CHAOSPANIC(*msg);
		break;
	case SKID_SC_MAELSTROM:
		result = SC_MAELSTROM(*msg);
		break;
	case SKID_SC_BLOODYLUST:
		result = SC_BLOODYLUST(*msg);
		break;
	case SKID_LG_OVERBRAND:
		result = LG_OVERBRAND(msg);
		break;
	case SKID_LG_RAYOFGENESIS:
		result = LG_RAYOFGENESIS(msg);
		break;
	case SKID_WM_REVERBERATION:
		result = WM_REVERBERATION(*msg);
		break;
	case SKID_WM_DOMINION_IMPULSE:
		result = WM_DOMINION_IMPULSE(*msg);
		break;
	case SKID_WM_SEVERE_RAINSTORM:
		result = WM_SEVERE_RAINSTORM(*msg);
		break;
	case SKID_WM_POEMOFNETHERWORLD:
		result = WM_POEMOFNETHERWORLD(*msg);
		break;
	case SKID_WM_GREAT_ECHO:
		result = WM_GREAT_ECHO(*msg);
		break;
	case SKID_WM_SOUND_OF_DESTRUCTION:
		result = WM_SOUND_OF_DESTRUCTION(*msg);
		break;
	case SKID_SO_PSYCHIC_WAVE:
		result = SO_PSYCHIC_WAVE(*msg);
		break;
	case SKID_SO_CLOUD_KILL:
		result = SO_CLOUD_KILL(*msg);
		break;
	case SKID_SO_EARTHGRAVE:
		result = SO_EARTHGRAVE(*msg);
		break;
	case SKID_SO_DIAMONDDUST:
		result = SO_DIAMONDDUST(*msg);
		break;
	case SKID_SO_WARMER:
		result = SO_WARMER(*msg);
		break;
	case SKID_SO_VACUUM_EXTREME:
		result = SO_VACUUM_EXTREME(*msg);
		break;
	case SKID_SO_ARRULLO:
		result = SO_ARRULLO(*msg);
		break;
	case SKID_SO_FIRE_INSIGNIA:
		result = SO_FIRE_INSIGNIA(*msg);
		break;
	case SKID_SO_WATER_INSIGNIA:
		result = SO_WATER_INSIGNIA(*msg);
		break;
	case SKID_SO_WIND_INSIGNIA:
		result = SO_WIND_INSIGNIA(*msg);
		break;
	case SKID_SO_EARTH_INSIGNIA:
		result = SO_EARTH_INSIGNIA(*msg);
		break;
	case SKID_GN_THORNS_TRAP:
		result = GN_THORNS_TRAP(*msg);
		break;
	case SKID_GN_CRAZYWEED:
		result = GN_CRAZYWEED(*msg);
		break;
	case SKID_GN_CRAZYWEED_ATK:
		result = GN_CRAZYWEED_ATK(*msg);
		break;
	case SKID_GN_DEMONIC_FIRE:
		result = GN_DEMONIC_FIRE(*msg);
		break;
	case SKID_GN_FIRE_EXPANSION:
		result = GN_FIRE_EXPANSION(*msg);
		break;
	case SKID_GN_HELLS_PLANT:
		result = GN_HELLS_PLANT(*msg);
		break;
	case SKID_SR_RIDEINLIGHTNING:
		result = SR_RIDEINLIGHTNING(*msg);
		break;
	case SKID_LG_OVERBRAND_BRANDISH:
		result = LG_OVERBRAND_BRANDISH(msg);
		break;
	case SKID_KO_BAKURETSU:
		result = CPCFriendClass::KO_BAKURETSU(this, *msg);
		break;
	case SKID_KO_MUCHANAGE:
		result = CPCFriendClass::KO_MUCHANAGE(this, *msg);
		break;
	case SKID_KO_HUUMARANKA:
		result = CPCFriendClass::KO_HUUMARANKA(this, *msg);
		break;
	case SKID_KO_ZENKAI:
		result = CPCFriendClass::KO_ZENKAI(this, *msg);
		break;
	case SKID_SJ_BOOKOFCREATINGSTAR: result = CPCFriendClass::SJ_BOOKOFCREATINGSTAR(this, *msg); break;
	case SKID_GS_GROUNDDRIFT: result = CPCFriendClass::GS_GROUNDDRIFT(this, *msg); break;
	case SKID_SU_LOPE: result = CPCFriendClass::SU_LOPE(this, *msg); break;
	case SKID_SU_CN_METEOR:
	case SKID_SU_CN_METEOR2:  // 0x52b438
		result = CPCFriendClass::SU_CN_METEOR(this, *msg); break;
	case SKID_SU_NYANGGRASS: result = CPCFriendClass::SU_NYANGGRASS(this, *msg); break;
	case SKID_RL_FALLEN_ANGEL: result = CPCFriendClass::RL_FALLEN_ANGEL(this, *msg, in_Dir); break;
	case SKID_RL_FIRE_RAIN: result = CPCFriendClass::RL_FIRE_RAIN(this, *msg); break;
	case SKID_GM_FORCE_TRANSFER: result = CPCFriendClass::GM_FORCE_TRANSFER(this, *msg); break;
	case SKID_GM_WIDE_RESURRECTION: result = CPCFriendClass::GM_WIDE_RESURRECTION(this, *msg); break;
	case SKID_RK_DRAGONBREATH_WATER: result = CPCFriendClass::RK_DRAGONBREATH_WATER(this, *msg); break;
	case SKID_NC_MAGMA_ERUPTION: result = CPCFriendClass::NC_MAGMA_ERUPTION(this, *msg); break;
	default:
		result = Actor_ThirdJobSkillToGround(skid, msg);
		break;
	}
	if (result == SKILL_RETURN_SUCCESS)
	{
		BeginSkillPostDelay(skid, msg->skLevel);
		m_pcBattle.CheckSkillSpecialOption(skid, this, (short)msg->xPos, (short)msg->yPos);
	}
}

// OFFSET: 0x00528B19
// FUNCTION: fn_06288
bool CPC::IsEnableThirdJobSkillAttack(unsigned short in_SKID, CCharacter* in_Target)
{
	if (in_Target && in_Target->IsTarget(this, 0))
		return true;
	return false;
}

// FOLDED: fn_06289
bool CPC::IsEnableThirdJobSkillOperate(int in_SKID, CCharacter* in_Target, CSkillTypeInfo* in_Info)
{
	if (!in_Target)
		return false;
	if (!in_Info)
	{
		in_Info = g_skillTypeInfoMgr.SearchSkillTypeInfo(in_SKID);
		if (!in_Info)
			return false;
	}
	if (in_Info->GetType() != SKILLTYPE_TOME && in_Info->GetPattern() == 2)
	{
		int isMagicImmune = 0;
		in_Target->GetParameterValue(VAR_ISMAGICIMMUNE, isMagicImmune);
		if (isMagicImmune != 0)
			return false;
	}
	int type = in_Target->GetType();
	if (type == NPC_PET_TYPE || type == NPC_EVT_TYPE)
		return false;
	if (type == PC_TYPE && in_Target->GetEffective(EFST_BASILICA, 0) != 0)
		return false;
	int job = 0;
	in_Target->GetParameterValue(VAR_JOB, job);
	if (job == JT_EMPELIUM)
		return false;
	int _class = 0;
	in_Target->GetParameterValue(VAR_CLASS, _class);
	if (_class == 4)
		return false;
	return true;
}

// OFFSET: 0x00528BF4
// FUNCTION: fn_06290
bool CPC::IsRightWeaponItemClass(short in_A, short in_B, short in_C)
{
	CITP* itp = GetITPEquipedWeapon();
	if (!itp)
		return false;
	short id = (short)itp->GetClass();
	if (id == in_A || id == in_B || id == in_C)
		return true;
	return false;
}

// OFFSET: 0x00528AC6
// FUNCTION: fn_06286
bool CPC::IsCurrentEquipItemID(int in_Pos, int in_ID)
{
	IVItEquipItem* item = m_pcitemInventoryMgr.GetEquipedItem(in_Pos);
	if (item != NULL && item->GetID() == in_ID)
		return true;
	return false;
}

// OFFSET: 0x00528AED
// FUNCTION: fn_06287
bool CPC::IsCurrentEquipOrHaveItemID(int in_Pos, int in_ID)
{
	if (true == IsCurrentEquipItemID(in_Pos, in_ID))
		return true;
	return m_pcitemInventoryMgr.IsHaveBodyItem(in_ID, true);  // 0x528b04
}

#include "Skills/SK_HT_ANKLESNARE.h"

namespace
{
struct GM_FORCE_TRANSFERoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;

	// INLINED
	explicit GM_FORCE_TRANSFERoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpActor) const;
};

struct GM_WIDE_RESURRECTIONoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;

	// INLINED
	explicit GM_WIDE_RESURRECTIONoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// OFFSET: 0x004630A8
	// FUNCTION: fn_02838
	virtual void operator()(CActor* in_cpActor) const
	{
		if (m_cpPC != in_cpActor && in_cpActor->GetType() == PC_TYPE && ((CPC*)in_cpActor)->IsDeadState() && in_cpActor->IsRightProperty(PROPERTY_UNDEAD) == 0
			&& m_List.size() < 30)
			m_List.push_back(in_cpActor);
	}
	// INLINED
	void final() const
	{
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CActor* target = *iter;
			CCharacterMgr::GetObj()->SendMsg(m_cpPC, target, CM_RESURRECTION, 100, 0, 0, MSGpar::CVar());
		}
	}
};

struct GN_ILLUSIONDOPINGoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;

	// INLINED
	explicit GN_ILLUSIONDOPINGoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CActor* in_cpActor) const;
	// OFFSET: 0x0045407B
	// FUNCTION: fn_02619
	void final(int in_SKLevel, int in_Percent) const
	{
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_GN_ILLUSIONDOPING;
		msg.actionType = ACTION_SPLASH;
		msg.m_HitCount = 1;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.srcAID = m_cpPC->GetAccountID();
		msg.m_Cell1 = (short)m_cpPC->m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_cpPC->m_pathInfo.m_moveInfo.yPos;
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CActor* target = *iter;
			msg.targetAID = target->GetAccountID();
			static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, 100, 100, false);
			m_cpPC->GetAttackMotionTime();
			if (target->GetType() == PC_TYPE)
			{
				if (GetServerRandom(0, 20000) % 1000 < in_Percent)
				{
					target->SetEffective(EFST_ILLUSION, 10000, 1, 0, 0, 0);
					target->SetEffective(EFST_ILLUSIONDOPING, 10000, 1, 0, 0, 0);
				}
			}
			else
			{
				if (GetServerRandom(0, 20000) % 1000 < in_Percent)
					target->SetEffective(EFST_ILLUSIONDOPING, 10000, 1, 0, 0, 0);
			}
		}
	}
};

struct LG_KINGS_GRACEoperation : public SkillStuff::Operation_BT
{
	int m_Time;
	int m_Val;

	// INLINED
	LG_KINGS_GRACEoperation(int in_Time, int in_Val) : m_Time(in_Time), m_Val(in_Val) {}
	// OFFSET: 0x00451DF8
	// FUNCTION: fn_02588
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->GetType() == NPC_MOB_TYPE || IsOn_SA_LANDPROTECTOR(in_cpActor))
			return;
		if (in_cpActor->GetEffective(EFST_VACUUM_EXTREME, 0) != 0 || in_cpActor->GetEffective(EFST_MANHOLE, 0) != 0)
			return;
		in_cpActor->SetEffective(EFST_KINGS_GRACE, m_Time, m_Val, 0, 0, 0);
	}
};

struct LG_KINGS_GRACEoperationInPVPMap : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	int m_Time;
	int m_Val;

	// INLINED
	LG_KINGS_GRACEoperationInPVPMap(CPC* in_cpPC, int in_Time, int in_Val) : m_cpPC(in_cpPC), m_Time(in_Time), m_Val(in_Val) {}
	// OFFSET: 0x00451E66
	// FUNCTION: fn_02589
	virtual void operator()(CActor* in_cpActor) const
	{
		if (IsOn_SA_LANDPROTECTOR(in_cpActor))
			return;
		if (in_cpActor->GetEffective(EFST_VACUUM_EXTREME, 0) != 0 || in_cpActor->GetEffective(EFST_MANHOLE, 0) != 0)
			return;
		int type = in_cpActor->GetType();
		switch (type)
		{
		case PC_TYPE:
			if (m_cpPC != in_cpActor && CPCFriendClass::IsPartyMember(m_cpPC, in_cpActor->GetAccountID()) == 0)
				return;
			break;
		case NPC_HO_TYPE:
		case NPC_MERSOL_TYPE:
		case NPC_ELEMENTAL_TYPE:
		case NPC_ABR_TYPE:
			{
				CCharacter* owner = ((CNPC*)in_cpActor)->GetMyOwner();
				if (owner == NULL)
					return;
				if (CPCFriendClass::IsPartyMember(m_cpPC, owner->GetAccountID()) == 0)
					return;
			}
			break;
		default:
			return;
		}
		in_cpActor->SetEffective(EFST_KINGS_GRACE, m_Time, m_Val, 0, 0, 0);
	}
};

struct NC_MAGMA_ERUPTIONoperation : public SkillStuff::Operation_BT_V2
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;

	// INLINED
	explicit NC_MAGMA_ERUPTIONoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CCharacter* in_cpCharacter) const;
	// OFFSET: 0x00453CCE
	// FUNCTION: fn_02616
	void final(int in_SKLevel, int in_xPos, int in_yPos, int in_ATKPercent, int in_StunPercent) const
	{
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_NC_MAGMA_ERUPTION;
		msg.actionType = ACTION_SPLASH;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.m_Cell1 = (short)in_xPos;
		msg.m_Cell2 = (short)in_yPos;
		for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CActor* target = static_cast<CActor*>(*iter);
			msg.targetAID = target->GetAccountID();
			if (static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, in_ATKPercent, 100, false) != 0)
				m_cpPC->SetHandicapState(BODY_STUN, target, in_StunPercent, m_cpPC->GetAttackMotionTime(), 0, 0, 0);
		}
	}
};

struct RK_DRAGONBREATH_WATERoperation : public SkillStuff::Operation_BT_V2
{
	CPC* m_cpPC;
	typedef CCharacter TargetType;
	mutable std::vector<TargetType*> m_List;

	// INLINED
	explicit RK_DRAGONBREATH_WATERoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// OFFSET: 0x00451F6D
	// FUNCTION: fn_02591
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (in_cpTarget == m_cpPC || in_cpTarget->IsTarget(m_cpPC, 0) == 0)
			return;
		if (in_cpTarget->GetType() == SKILL_TYPE)
		{
			if (SKID_WZ_ICEWALL != static_cast<CSkill*>(in_cpTarget)->GetSKID())
				return;
		}
		else if (!in_cpTarget->IsActor())
			return;
		m_List.push_back(in_cpTarget);
	}
	// OFFSET: 0x00453D63
	// FUNCTION: fn_02617
	void final(int in_xPos, int in_yPos, int in_SKLevel, int in_Damage, int in_Property) const
	{
		if (m_List.empty())
			return;
		for (std::vector<TargetType*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			TargetType* target = *iter;
			SKILLATTACK_MSG msg;
			msg.SKID = SKID_RK_DRAGONBREATH_WATER;
			msg.srcAID = m_cpPC->GetAccountID();
			msg.targetAID = target->GetAccountID();
			msg.actionType = ACTION_SPLASH;
			msg.m_SKLevel = (short)in_SKLevel;
			msg.skLevel = (short)in_SKLevel;
			msg.m_HitCount = 1;
			msg.m_Cell1 = (short)in_xPos;
			msg.m_Cell2 = (short)in_yPos;
			msg.msgtype = 1;
			CPCFormula_PhysicsSupport formula(m_cpPC);
			msg.par1 = formula.GetPhysicsTargetSTDValue(target, in_Damage, in_Property, 1, PROPERTY_GROUND, SKID_RK_DRAGONBREATH_WATER, (short)in_SKLevel) + in_Damage;
			msg.par1 -= m_cpPC->GetModifiedTargetTotalDEF(target);
			const int percent = CActorFormula_CommonSupport(m_cpPC).GetFinalDamageATKPercent_AfterApplyTargetMDEF(target, SKID_RK_DRAGONBREATH_WATER);
			msg.par1 = (__int64)((double)(percent * msg.par1) / 100.0);
			if (static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, 100, 100, false) != 0)
				m_cpPC->SetHandicapState(HANDICAPSTATE_FROSTMISTY, target, 150, 0, 0, 0, 0);
		}
	}
};

struct SO_ELEMENTAL_SHIELDoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;

	// INLINED
	explicit SO_ELEMENTAL_SHIELDoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// OFFSET: 0x00451FE2
	// FUNCTION: fn_02593
	virtual void operator()(CActor* in_cpActor) const
	{
		if (!IsOn_SA_LANDPROTECTOR(in_cpActor))
			m_List.push_back(in_cpActor);
	}
	void final(int in_SKLevel) const;
};

struct WM_FRIGG_SONGoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	int m_Val1;
	int m_Val2;

	// INLINED
	WM_FRIGG_SONGoperation(CPC* in_cpPC, int in_Val1, int in_Val2) : m_cpPC(in_cpPC), m_Val1(in_Val1), m_Val2(in_Val2) {}
	// OFFSET: 0x0045200C
	// FUNCTION: fn_02594
	virtual void operator()(CActor* in_cpActor) const
	{
		int type = in_cpActor->GetType();
		switch (type)
		{
		case PC_TYPE:
		case NPC_HO_TYPE:
		case NPC_MERSOL_TYPE:
		case NPC_ELEMENTAL_TYPE:
		case NPC_ABR_TYPE:
			in_cpActor->SetEffective(EFST_FRIGG_SONG, 60500, m_Val1, m_Val2, 0, 0);
			break;
		}
	}
};

class RK_LUXANIMAoperation : public SkillStuff::Operation_BT
{
public:
	CPC* m_cpPC;
	mutable std::vector<CPC*> m_List;

	// INLINED
	explicit RK_LUXANIMAoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// OFFSET: 0x00451FC4
	// FUNCTION: fn_02592
	virtual void operator()(CActor* in_cpActor) const
	{
		if (m_cpPC != in_cpActor)
			m_List.push_back(static_cast<CPC*>(in_cpActor));
	}
	// INLINED
	void final(int in_Rune, int in_Time) const
	{
		for (std::vector<CPC*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
			CPCFriendClass::LuxAnimaApply(m_cpPC, *iter, in_Rune, in_Time);
	}
};
}

#include "PCThirdJobAsb6.inl"
#include "PCSkillHelpersAsb7.inl"

namespace
{
struct RL_B_TRAP_OnTouched2operation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;

	// INLINED
	explicit RL_B_TRAP_OnTouched2operation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// FOLDED: fn_02013
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->IsTarget(m_cpPC, 0) != 0 && m_cpPC != in_cpActor)
			m_List.push_back(in_cpActor);
	}
	// OFFSET: 0x0045EFE0
	// FUNCTION: fn_02779
	void final(int in_SKLevel, int in_xPos, int in_yPos) const
	{
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_RL_B_TRAP;
		msg.actionType = ACTION_SPLASH;
		msg.msgtype = 1;
		msg.m_SKLevel = 1;
		msg.skLevel = 1;
		msg.m_HitCount = 1;
		msg.srcAID = m_cpPC->GetAccountID();
		msg.m_Cell1 = (short)in_xPos;
		msg.m_Cell2 = (short)in_yPos;
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CActor* target = *iter;
			msg.targetAID = target->GetAccountID();
			int hp = 0;
			target->GetParameterValue(VAR_HP, hp);
			msg.par1 = m_cpPC->GetDexValue() * 10 + hp * in_SKLevel * 3 / 100;
			if (static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, 100, 100, false) != 0)
				target->ResetEffective(EFST_B_TRAP, 0);
		}
	}
};

struct RL_D_TAILoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;

	// INLINED
	explicit RL_D_TAILoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// OFFSET: 0x0045B8AF
	// FUNCTION: fn_02739
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->IsTarget(m_cpPC, 0) != 0 && m_cpPC != in_cpActor
			&& m_cpPC->GetAccountID() == in_cpActor->GetEffective(EFST_C_MARKER, 0))
			m_List.push_back(in_cpActor);
	}
	// OFFSET: 0x0045F0C3
	// FUNCTION: fn_02780
	void final(int in_SKLevel) const
	{
		// GLOBAL: gl_03703
		static const SK_RL_D_TAIL* cpSK_RL_D_TAIL = static_cast<const SK_RL_D_TAIL*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RL_D_TAIL));
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_RL_D_TAIL;
		msg.actionType = ACTION_SPLASH;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.srcAID = m_cpPC->GetAccountID();
		msg.m_Cell1 = (short)m_cpPC->m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_cpPC->m_pathInfo.m_moveInfo.yPos;
		int percent = cpSK_RL_D_TAIL->GetATKPercent(in_SKLevel);
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			msg.targetAID = (*iter)->GetAccountID();
			static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, percent, 100, false);
		}
	}
};

struct RL_FIREDANCEoperation : public SkillStuff::Operation_BT_V2
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;

	// INLINED
	explicit RL_FIREDANCEoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// FOLDED: fn_02740
	virtual void operator()(CCharacter* in_cpActor) const
	{
		if (!in_cpActor->IsTarget(m_cpPC, 0) || m_cpPC == in_cpActor)
			return;
		if (in_cpActor->GetType() == SKILL_TYPE)
		{
			if (SKID_WZ_ICEWALL != static_cast<CSkill*>(in_cpActor)->GetSKID())
				return;
		}
		else if (!in_cpActor->IsActor())
			return;
		m_List.push_back(in_cpActor);
	}
	// OFFSET: 0x0045F1BE
	// FUNCTION: fn_02781
	void final(int in_xPos, int in_yPos, int in_SKLevel) const
	{
		if (m_List.empty())
			return;
		// GLOBAL: gl_03699
		static SK_RL_FIREDANCE* cpSK_RL_FIREDANCE = static_cast<SK_RL_FIREDANCE*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RL_FIREDANCE));
		const short desperadoLevel = m_cpPC->m_pcSkill.GetSkillLevel(SKID_GS_DESPERADO, 0);
		int percent = cpSK_RL_FIREDANCE->GetATKPercent(in_SKLevel)
			+ desperadoLevel * cpSK_RL_FIREDANCE->GetNeedCoinCount(in_SKLevel);
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_RL_FIREDANCE;
		msg.actionType = ACTION_SPLASH;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.srcAID = m_cpPC->GetAccountID();
		msg.m_Cell1 = (short)in_xPos;
		msg.m_Cell2 = (short)in_yPos;
		for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			msg.targetAID = (*iter)->GetAccountID();
			static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, percent, 100, false);
		}
	}
};

struct RL_HAMMER_OF_GODoperation2 : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;

	// INLINED
	explicit RL_HAMMER_OF_GODoperation2(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// FOLDED: fn_02013
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->IsTarget(m_cpPC, 0) != 0 && m_cpPC != in_cpActor)
			m_List.push_back(in_cpActor);
	}
	// OFFSET: 0x0045F2EE
	// FUNCTION: fn_02782
	void final(int in_SKLevel, int in_ATKPercent, int in_StunTM) const
	{
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_RL_HAMMER_OF_GOD;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.srcAID = m_cpPC->GetAccountID();
		msg.actionType = ACTION_SPLASH;
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CActor* target = *iter;
			int xPos = 0;
			int yPos = 0;
			target->GetParameterValue(VAR_CURXPOS, xPos);
			target->GetParameterValue(VAR_CURYPOS, yPos);
			msg.m_Cell1 = (short)xPos;
			msg.m_Cell2 = (short)yPos;
			msg.targetAID = target->GetAccountID();
			if (static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, in_ATKPercent, 100, false) != 0)
				m_cpPC->SetHandicapState(BODY_STUN, target, 1000, m_cpPC->GetAttackMotionTime() + 10, in_StunTM, 1, 1);
		}
	}
};

struct RL_QD_SHOToperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;

	// INLINED
	explicit RL_QD_SHOToperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// FOLDED: fn_02739
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->IsTarget(m_cpPC, 0) != 0 && m_cpPC != in_cpActor
			&& m_cpPC->GetAccountID() == in_cpActor->GetEffective(EFST_C_MARKER, 0))
			m_List.push_back(in_cpActor);
	}
	// OFFSET: 0x0045F3CB
	// FUNCTION: fn_02783
	void final(const unsigned long in_TargetAID, int in_HitCount) const
	{
		CCharacter* target = CCharacterMgr::GetObj()->FindCharacter(in_TargetAID, 4);
		if (target != NULL && target->IsActor()
			&& m_List.end() == std::find(m_List.begin(), m_List.end(), target))
			m_List.push_back(static_cast<CActor*>(target));
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_RL_QD_SHOT;
		msg.actionType = ACTION_SPLASH;
		msg.m_Flag = 0;
		msg.m_SKLevel = 1;
		msg.skLevel = 1;
		msg.m_HitCount = (short)in_HitCount;
		msg.srcAID = m_cpPC->GetAccountID();
		msg.m_Cell1 = (short)m_cpPC->m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_cpPC->m_pathInfo.m_moveInfo.yPos;
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			msg.targetAID = (*iter)->GetAccountID();
			static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, 100, 100, false);
		}
	}
};

struct RL_S_STORMoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;

	// INLINED
	explicit RL_S_STORMoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// FOLDED: fn_02013
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->IsTarget(m_cpPC, 0) != 0 && m_cpPC != in_cpActor)
			m_List.push_back(in_cpActor);
	}
	void final(int in_SKLevel, int in_xPos, int in_yPos, int in_ATKPercent  ) const;
};
}

#include "PCRebellionAsb6.inl"

namespace
{
struct PO_SCRATCHoperation : public SkillStuff::Operation_BT_V2
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;
	// INLINED
	explicit PO_SCRATCHoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CCharacter* in_cpCharacter) const;
	// OFFSET: 0x0045B11E
	// FUNCTION: fn_02731
	void final(int in_SKLevel, int in_ATKPercent, int in_BleedingTime) const
	{
		for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CCharacter* target = *iter;
			SKILLATTACK_MSG msg;
			msg.SKID = SKID_SU_SCRATCH;
			msg.srcAID = m_cpPC->GetAccountID();
			msg.targetAID = target->GetAccountID();
			msg.m_SKLevel = in_SKLevel;
			msg.skLevel = in_SKLevel;
			msg.actionType = ACTION_SPLASH;
			msg.m_HitCount = 1;
			msg.m_Cell1 = (short)m_cpPC->m_pathInfo.m_moveInfo.xPos;
			msg.m_Cell2 = (short)m_cpPC->m_pathInfo.m_moveInfo.yPos;
			if (static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, in_ATKPercent, 100, false) != 0)
			{
				const int delay = m_cpPC->GetAttackMotionTime() + 200;
				m_cpPC->SetHandicapState(HEALTH_BLOODING, target, in_BleedingTime, delay, 0, 0, 0);
			}
		}
	}
};

struct SU_PWOEROFFLOCKoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	int m_Time;
	// INLINED
	SU_PWOEROFFLOCKoperation(CPC* in_cpPC, int in_Time) : m_cpPC(in_cpPC), m_Time(in_Time) {}
	// OFFSET: 0x004585A6
	// FUNCTION: fn_02694
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor != m_cpPC && in_cpActor->IsTarget(m_cpPC, 0) != 0)
		{
			m_cpPC->SetHandicapState(HEALTH_FEAR, in_cpActor, m_Time, 100, 0, 0, 0);
			m_cpPC->SetHandicapState(BODY_FREEZING, in_cpActor, m_Time, 100, 0, 0, 0);
		}
	}
};

struct SU_SVG_SPIRIToperation : public SkillStuff::Operation_BT_V2
{
public:
	// OFFSET: 0x00458372
	// FUNCTION: fn_02688
	SU_SVG_SPIRIToperation(CPC* in_cpPC, const int in_xPos, const int in_yPos)
		: m_cpPC(in_cpPC), m_cpMapRes(in_cpPC->m_mapRes), m_xEnd(in_xPos), m_yEnd(in_yPos)
	{
		in_cpPC->GetParameterValue(VAR_CURXPOS, m_xPos);
		in_cpPC->GetParameterValue(VAR_CURYPOS, m_yPos);
		const float distance = (float)sqrt(std::pow(m_xPos - m_xEnd, 2) + (m_yPos - m_yEnd, 2));
		const float xStep = (m_xEnd - m_xPos) / distance;
		const float yStep = (m_yEnd - m_yPos) / distance;
		m_xEnd = (int)((distance + 1.0f) * xStep + m_xPos);
		m_yEnd = (int)((distance + 1.0f) * yStep + m_yPos);
	}
	virtual void operator()(CCharacter* in_cpCharacter) const;
	// OFFSET: 0x0045B339
	// FUNCTION: fn_02733
	void final(const int in_SKLevel, const int in_Percent)
	{
		if (m_targets.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_SU_SVG_SPIRIT;
		msg.srcAID = m_cpPC->GetAccountID();
		msg.m_SKLevel = in_SKLevel;
		msg.skLevel = in_SKLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_HitCount = 1;
		msg.m_Cell1 = (short)m_cpPC->m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_cpPC->m_pathInfo.m_moveInfo.yPos;
		for (std::vector<CActor*>::const_iterator iter = m_targets.begin(); iter != m_targets.end(); ++iter)
		{
			msg.targetAID = (*iter)->GetAccountID();
			static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, in_Percent, 100, false);
		}
	}

private:
	CPC* const m_cpPC;
	mutable std::vector<CActor*> m_targets;
	CMapRes* const m_cpMapRes;
	int m_xPos;
	int m_yPos;
	int m_xEnd;
	int m_yEnd;
};
}

#include "PCDoramAsb7.inl"

namespace
{
struct SJ_FALLINGSTAR_ATK2operation : public SkillStuff::Operation_BT_V2
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;
	// INLINED
	explicit SJ_FALLINGSTAR_ATK2operation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// OFFSET: 0x00461041
	// FUNCTION: fn_02807
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (m_cpPC == in_cpTarget || in_cpTarget->IsTarget(m_cpPC, 0) == 0)
			return;
		if (in_cpTarget->GetType() == SKILL_TYPE)
		{
			if (SKID_WZ_ICEWALL != static_cast<CSkill*>(in_cpTarget)->GetSKID())
				return;
		}
		else if (!in_cpTarget->IsActor())
			return;
		m_List.push_back(in_cpTarget);
	}

	// OFFSET: 0x00462BFE
	// FUNCTION: fn_02831
	void SkillAttack(int in_SKLevel, int in_ATKPercent, int in_xPos, int in_yPos) const
	{
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_SJ_FALLINGSTAR_ATK2;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_Cell1 = (short)in_xPos;
		msg.m_Cell2 = (short)in_yPos;
		msg.srcAID = m_cpPC->GetAccountID();
		msg.m_Flag = 1;
		msg.m_HitCount = 3;
		for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			msg.targetAID = (*iter)->GetAccountID();
			static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, in_ATKPercent, 100, false);
		}
	}
};

struct SJ_FALLINGSTAR_ATKoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;
	// INLINED
	explicit SJ_FALLINGSTAR_ATKoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// OFFSET: 0x00461098
	// FUNCTION: fn_02808
	virtual void operator()(CActor* in_cpTarget) const
	{
		if (m_cpPC != in_cpTarget && in_cpTarget->GetEffective(EFST_FLASHKICK, 0) != 0 && in_cpTarget->IsTarget(m_cpPC, 0) != 0)
			m_List.push_back(in_cpTarget);
	}

	// OFFSET: 0x00462C8D
	// FUNCTION: fn_02832
	void SkillAttack(int in_SKLevel, int in_ATKPercent, int in_xPos, int in_yPos) const
	{
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_SJ_FALLINGSTAR_ATK;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_Cell1 = (short)in_xPos;
		msg.m_Cell2 = (short)in_yPos;
		msg.srcAID = m_cpPC->GetAccountID();
		msg.m_Flag = 1;
		msg.m_HitCount = 3;
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			msg.targetAID = (*iter)->GetAccountID();
			if (static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, in_ATKPercent, 100, false) != 0)
				TIME_EVENT_NOTIFY::CTimeEventNotifyMgr::GetObj()->AddEvent(300, TIME_EVENT_NOTIFY::EVENT_FALLING_STAR,
					m_cpPC->GetAccountID(), msg.targetAID, in_SKLevel);
		}
	}
};

struct SJ_FULLMOONKICKoperation : public SkillStuff::Operation_BT_V2
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;
	// INLINED
	explicit SJ_FULLMOONKICKoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// FOLDED: fn_02740
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (!in_cpTarget->IsTarget(m_cpPC, 0) || m_cpPC == in_cpTarget)
			return;
		if (in_cpTarget->GetType() == SKILL_TYPE)
		{
			if (SKID_WZ_ICEWALL != static_cast<CSkill*>(in_cpTarget)->GetSKID())
				return;
		}
		else if (!in_cpTarget->IsActor())
			return;
		m_List.push_back(in_cpTarget);
	}

	// OFFSET: 0x00462D52
	// FUNCTION: fn_02833
	void SkillAttack(int in_SKLevel, int in_ATKPercent, int in_BlindTime, int in_xPos, int in_yPos) const
	{
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_SJ_FULLMOONKICK;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_Cell1 = (short)in_xPos;
		msg.m_Cell2 = (short)in_yPos;
		msg.srcAID = m_cpPC->GetAccountID();
		for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CCharacter* target = *iter;
			msg.targetAID = target->GetAccountID();
			if (static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, in_ATKPercent, 100, false) != 0)
				static_cast<CActor*>(m_cpPC)->SetHandicapState(HEALTH_BLIND, target, in_BlindTime, m_cpPC->GetAttackedMotionTime() + 100, 0, 0, 0);
		}
	}
};

struct SJ_NEWMOONKICKoperation : public SkillStuff::Operation_BT_V2
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;
	// INLINED
	explicit SJ_NEWMOONKICKoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// FOLDED: fn_02807
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (m_cpPC == in_cpTarget || in_cpTarget->IsTarget(m_cpPC, 0) == 0)
			return;
		if (in_cpTarget->GetType() == SKILL_TYPE)
		{
			if (SKID_WZ_ICEWALL != static_cast<CSkill*>(in_cpTarget)->GetSKID())
				return;
		}
		else if (!in_cpTarget->IsActor())
			return;
		m_List.push_back(in_cpTarget);
	}

	// INLINED
	void SkillAttack(int in_SKLevel, int in_ATKPercent, int in_xPos, int in_yPos) const
	{
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_SJ_NEWMOONKICK;
		msg.actionType = ACTION_SPLASH;
		msg.srcAID = m_cpPC->GetAccountID();
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.m_Cell1 = (short)in_xPos;
		msg.m_Cell2 = (short)in_yPos;
		for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			msg.targetAID = (*iter)->GetAccountID();
			static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, in_ATKPercent, 100, false);
		}
	}
};

struct SJ_PROMINENCEKICKoperation : public SkillStuff::Operation_BT_V2
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;
	// INLINED
	explicit SJ_PROMINENCEKICKoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// FOLDED: fn_02591
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (in_cpTarget == m_cpPC || in_cpTarget->IsTarget(m_cpPC, 0) == 0)
			return;
		if (in_cpTarget->GetType() == SKILL_TYPE)
		{
			if (SKID_WZ_ICEWALL != static_cast<CSkill*>(in_cpTarget)->GetSKID())
				return;
		}
		else if (!in_cpTarget->IsActor())
			return;
		m_List.push_back(in_cpTarget);
	}

	// OFFSET: 0x00462E01
	// FUNCTION: fn_02834
	void SkillAttack(int in_SKLevel, int in_ATKPercent, int in_xPos, int in_yPos) const
	{
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_SJ_PROMINENCEKICK;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_Cell1 = (short)in_xPos;
		msg.m_Cell2 = (short)in_yPos;
		msg.Property = (char)m_cpPC->GetEffective(EFST_TK_SEVENWIND, 0);
		msg.srcAID = m_cpPC->GetAccountID();
		for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			msg.targetAID = (*iter)->GetAccountID();
			m_cpPC->SkillAttack_Manual(&msg, in_ATKPercent, 100);
		}
	}
};

struct SJ_SOLARBURSToperation : public SkillStuff::Operation_BT_V2
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;
	// INLINED
	explicit SJ_SOLARBURSToperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// FOLDED: fn_02591
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (in_cpTarget == m_cpPC || in_cpTarget->IsTarget(m_cpPC, 0) == 0)
			return;
		if (in_cpTarget->GetType() == SKILL_TYPE)
		{
			if (SKID_WZ_ICEWALL != static_cast<CSkill*>(in_cpTarget)->GetSKID())
				return;
		}
		else if (!in_cpTarget->IsActor())
			return;
		m_List.push_back(in_cpTarget);
	}

	// OFFSET: 0x00462E92
	// FUNCTION: fn_02835
	void SkillAttack(int in_SKLevel, int in_xPos, int in_yPos) const
	{
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_SJ_SOLARBURST;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.m_Cell1 = (short)in_xPos;
		msg.m_Cell2 = (short)in_yPos;
		msg.actionType = ACTION_SPLASH;
		msg.m_HitCount = 3;
		msg.m_Flag = 1;
		msg.srcAID = m_cpPC->GetAccountID();
		msg.Property = (char)m_cpPC->GetEffective(EFST_TK_SEVENWIND, 0);
		const int clevel = max(100, m_cpPC->GetParameterValue64(VAR_CLEVEL));
		const int percent = (int)((in_SKLevel + 9) * 100 * (clevel / 100.0));
		for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			msg.targetAID = (*iter)->GetAccountID();
			m_cpPC->SkillAttack_Manual(&msg, percent, 100);
		}
	}
};

struct SJ_STAREMPERORoperation : public SkillStuff::Operation_BT_V2
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;
	// INLINED
	explicit SJ_STAREMPERORoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// FOLDED: fn_02591
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (in_cpTarget == m_cpPC || in_cpTarget->IsTarget(m_cpPC, 0) == 0)
			return;
		if (in_cpTarget->GetType() == SKILL_TYPE)
		{
			if (SKID_WZ_ICEWALL != static_cast<CSkill*>(in_cpTarget)->GetSKID())
				return;
		}
		else if (!in_cpTarget->IsActor())
			return;
		m_List.push_back(in_cpTarget);
	}

	// OFFSET: 0x00462F81
	// FUNCTION: fn_02836
	void SkillAttack(int in_SKLevel, int in_ATKPercent, int in_xPos, int in_yPos, int in_Val1, int in_Time) const
	{
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_SJ_STAREMPEROR;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_Cell1 = (short)in_xPos;
		msg.m_Cell2 = (short)in_yPos;
		msg.srcAID = m_cpPC->GetAccountID();
		for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CCharacter* target = *iter;
			msg.targetAID = target->GetAccountID();
			static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, in_ATKPercent, 100, false);
			if (target->IsActor())
				static_cast<CActor*>(target)->SetHandicapState(HEALTH_SILENCE, target, in_Time, 0, in_Val1, 0, 0);
		}
	}
};
}

#include "PCStarEmperorAsb7.inl"

namespace
{
struct SP_CURSEEXPLOSIONoperation : public SkillStuff::Operation_BT_V2
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;
	// INLINED
	explicit SP_CURSEEXPLOSIONoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// FOLDED: fn_02591
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (in_cpTarget == m_cpPC || in_cpTarget->IsTarget(m_cpPC, 0) == 0)
			return;
		if (in_cpTarget->GetType() == SKILL_TYPE)
		{
			if (SKID_WZ_ICEWALL != static_cast<CSkill*>(in_cpTarget)->GetSKID())
				return;
		}
		else if (!in_cpTarget->IsActor())
			return;
		m_List.push_back(in_cpTarget);
	}

	// OFFSET: 0x00460DE2
	// FUNCTION: fn_02804
	void SkillAttack(int in_SKLevel, int in_xPos, int in_yPos, int in_ATKPercent, int in_PlusPercent) const
	{
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_SP_CURSEEXPLOSION;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.m_Cell1 = (short)in_xPos;
		msg.m_Cell2 = (short)in_yPos;
		msg.actionType = ACTION_SPLASH;
		msg.m_HitCount = 7;
		msg.srcAID = m_cpPC->GetAccountID();
		msg.m_Flag = 1;
		for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CCharacter* target = *iter;
			int percent = in_ATKPercent;
			if (target->IsActor() == true && static_cast<CActor*>(target)->IsHandicapState(HEALTH_CURSE) == true)
				percent = in_ATKPercent + in_PlusPercent;
			msg.targetAID = target->GetAccountID();
			static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, percent, 100, false);
		}
	}
};

struct SP_SOULCURSEoperation : public SkillStuff::Operation_BT_V2
{
	CPC* m_cpPC;
	mutable std::vector<CActor*> m_List;
	// INLINED
	explicit SP_SOULCURSEoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// OFFSET: 0x0045F85C
	// FUNCTION: fn_02786
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (in_cpTarget != m_cpPC && in_cpTarget->IsTarget(m_cpPC, 0) != 0 && in_cpTarget->IsActor())
			m_List.push_back(static_cast<CActor*>(in_cpTarget));
	}

	// INLINED
	void SetHandicapState(int in_Time) const
	{
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
			static_cast<CActor*>(m_cpPC)->SetHandicapState(HEALTH_CURSE, *iter, in_Time, 0, 0, 0, 0);
	}
};
}

struct SP_SHAoperation : public SkillStuff::Operation_BT_V2
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;
	// INLINED
	explicit SP_SHAoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// OFFSET: 0x0045B902
	// FUNCTION: fn_02740
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (in_cpTarget->IsTarget(m_cpPC, 0) == 0 || m_cpPC == in_cpTarget)
			return;
		if (in_cpTarget->GetType() == SKILL_TYPE)
		{
			if (SKID_WZ_ICEWALL != static_cast<CSkill*>(in_cpTarget)->GetSKID())
				return;
		}
		else if (!in_cpTarget->IsActor())
			return;
		m_List.push_back(in_cpTarget);
	}

	// OFFSET: 0x00460EA3
	// FUNCTION: fn_02805
	void SkillAttack(int in_SKLevel, int in_SlowTime, int in_ATKPercent) const
	{
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_SP_SHA;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_HitCount = 1;
		msg.m_Cell1 = (short)m_cpPC->m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_cpPC->m_pathInfo.m_moveInfo.yPos;
		msg.Property = 0;
		msg.srcAID = m_cpPC->GetAccountID();
		bool isPlayerHit = false;
		for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CCharacter* target = *iter;
			msg.targetAID = target->GetAccountID();
			if (static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, in_ATKPercent, 100, false) != 0 && target->GetType() != PC_TYPE)
				target->SetEffective(EFST_SP_SHA, in_SlowTime, 1, 0, 0, 0);
			if (target->GetType() == PC_TYPE)
				isPlayerHit = true;
		}
		if (isPlayerHit)
			static_cast<CActor*>(m_cpPC)->SetHandicapState(BODY_STUN, m_cpPC, 1000, 0, 0, 0, 0);
	}
};

struct SP_SWHOOoperation : public SkillStuff::Operation_BT_V2
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;
	// INLINED
	explicit SP_SWHOOoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// OFFSET: 0x0045F89B
	// FUNCTION: fn_02787
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (in_cpTarget->GetType() == PC_TYPE || in_cpTarget->IsTarget(m_cpPC, 0) == 0 || m_cpPC == in_cpTarget)
			return;
		if (in_cpTarget->GetType() == SKILL_TYPE)
		{
			if (SKID_WZ_ICEWALL != static_cast<CSkill*>(in_cpTarget)->GetSKID())
				return;
		}
		else if (!in_cpTarget->IsActor())
			return;
		m_List.push_back(in_cpTarget);
	}

	// OFFSET: 0x00460FA5
	// FUNCTION: fn_02806
	void SkillAttack(int in_SKLevel, int in_ATKPercent) const
	{
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_SP_SWHOO;
		msg.actionType = ACTION_SPLASH;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.m_Cell1 = (short)m_cpPC->m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_cpPC->m_pathInfo.m_moveInfo.yPos;
		msg.Property = 0;
		msg.m_HitCount = 5;
		msg.m_Flag = 1;
		msg.srcAID = m_cpPC->GetAccountID();
		for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			msg.targetAID = (*iter)->GetAccountID();
			static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, in_ATKPercent, 100, false);
		}
	}
};

#include "PCSoulReaperAsb7.inl"
#include "Skills/SK_MC_LOUD.h"
#include "Skills/SkillTypeInfoScriptAsb7.h"

namespace
{
struct AB_CONVENIOoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	int m_xPos;
	int m_yPos;

	// INLINED
	AB_CONVENIOoperation(CPC* in_cpPC, int in_xPos, int in_yPos) : m_cpPC(in_cpPC), m_xPos(in_xPos), m_yPos(in_yPos) {}
	// OFFSET: 0x004B8C1C
	// FUNCTION: fn_04552
	~AB_CONVENIOoperation() {}
	virtual void operator()(CActor* in_cpActor) const;
};

struct AB_VITUPERATUMoperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;

	// INLINED
	explicit AB_VITUPERATUMoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// OFFSET: 0x004B8C23
	// FUNCTION: fn_04553
	~AB_VITUPERATUMoperation() {}
	// OFFSET: 0x004B92E0
	// FUNCTION: fn_04562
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

struct GS_GROUNDDRIFTDoperation : public SkillStuff::Operation_BT_V2
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;
	// INLINED
	explicit GS_GROUNDDRIFTDoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// OFFSET: 0x0043F489
	// FUNCTION: fn_02013
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (in_cpTarget->IsTarget(m_cpPC, 0) != 0 && m_cpPC != in_cpTarget)
			m_List.push_back(in_cpTarget);
	}

	// OFFSET: 0x0045ECF8
	// FUNCTION: fn_02777
	void SkillAttack(int in_SKLevel, int in_Unit) const
	{
		// GLOBAL: gl_03720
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

struct GS_SPREADATTACKoperation : public SkillStuff::Operation_BT_V2
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;
	// INLINED
	explicit GS_SPREADATTACKoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// FOLDED: fn_02013
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (in_cpTarget->IsTarget(m_cpPC, 0) != 0 && m_cpPC != in_cpTarget)
			m_List.push_back(in_cpTarget);
	}

	// OFFSET: 0x0045EEBF
	// FUNCTION: fn_02778
	void SkillAttack(int in_SKLevel) const
	{
		// GLOBAL: gl_03718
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

struct KN_BOWLINGBASHoperation : public SkillStuff::Operation_BT_V2
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;

	// INLINED
	explicit KN_BOWLINGBASHoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	// FOLDED: fn_02577
	virtual void operator()(CCharacter* in_cpCharacter) const
	{
		if (m_cpPC != in_cpCharacter && in_cpCharacter->IsTarget(m_cpPC, 0) != 0)
			m_List.push_back(in_cpCharacter);
	}

	// OFFSET: 0x00451A5E
	// FUNCTION: fn_02580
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

struct MC_LOUDoperation : public SkillStuff::Operation_BT
{
	mutable std::vector<CActor*> m_List;

	// FOLDED: fn_04458
	virtual void operator()(CActor* in_cpActor) const { m_List.push_back(in_cpActor); }
};

struct WE_CHERRUPoperation : public SkillStuff::Operation_BT_V2
{
	CPC* m_cpPC;
	int m_Time;
	int m_SKLevel;

	// INLINED
	WE_CHERRUPoperation(CPC* in_cpPC, int in_Time, int in_SKLevel) : m_cpPC(in_cpPC), m_Time(in_Time), m_SKLevel(in_SKLevel) {}
	// OFFSET: 0x004A30DE
	// FUNCTION: fn_04434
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

#include "PCCommonSkillsAsb7.inl"

namespace
{
// OFFSET: 0x004B8EF6
// FUNCTION: fn_04558
void AB_CONVENIOoperation::operator()(CActor* in_cpActor) const
{
	if (in_cpActor->GetType() != PC_TYPE || m_cpPC == in_cpActor)
		return;
	CPC* const member = static_cast<CPC*>(in_cpActor);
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

// OFFSET: 0x004BA7F7
// FUNCTION: fn_04582
void PartyOperationInMap(CPC* in_cpPC, const SkillStuff::Operation_BT& in_Op, bool in_IncludeSelf)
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
}

#include "PCSongsAsb7.inl"

namespace
{
// OFFSET: 0x00451F16
// FUNCTION: fn_02590
void NC_MAGMA_ERUPTIONoperation::operator()(CCharacter* in_cpCharacter) const
{
	if (in_cpCharacter->IsTarget(m_cpPC, 0) == 0 || in_cpCharacter == m_cpPC)
		return;
	if (in_cpCharacter->GetType() == SKILL_TYPE)
	{
		if (SKID_WZ_ICEWALL != static_cast<CSkill*>(in_cpCharacter)->GetSKID())
			return;
	}
	else if (!in_cpCharacter->IsActor())
		return;
	m_List.push_back(in_cpCharacter);
}

// OFFSET: 0x0045F4A4
// FUNCTION: fn_02784
void RL_S_STORMoperation::final(int in_SKLevel, int in_xPos, int in_yPos, int in_ATKPercent) const
{
	if (m_List.empty())
		return;
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_RL_S_STORM;
	msg.actionType = ACTION_SPLASH;
	msg.m_SKLevel = (short)in_SKLevel;
	msg.skLevel = (short)in_SKLevel;
	msg.m_HitCount = 1;
	msg.srcAID = m_cpPC->GetAccountID();
	msg.m_Cell1 = (short)in_xPos;
	msg.m_Cell2 = (short)in_yPos;
	for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
	{
		CActor* target = *iter;
		msg.targetAID = target->GetAccountID();
		if (static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, in_ATKPercent, 100, false) != 0)
		{
			int targetLevel = 0;
			int targetAgi = 0;
			int dex = 0;
			target->GetParameterValue(VAR_CLEVEL, targetLevel);
			target->GetParameterValue(VAR_AGI, targetAgi);
			m_cpPC->GetParameterValue(VAR_DEX, dex);
			const int dexBonus = (dex - 100) / 4;
			const int agiBonus = (targetAgi - 100) / 4;
			const int percent = max(in_SKLevel * 5, max(0, dexBonus) - max(0, agiBonus) - targetLevel / 10 + in_SKLevel * 5);
			if (GetServerRandom(0, 20000) % 100 < percent)
			{
				CCharacterMgr::GetObj()->SendMsg(NULL, target, CM_DAMAGE_EQUIPMENT, 0x100, 0, 0, MSGpar::CVar());
			}
		}
	}
}

// OFFSET: 0x00453E87
// FUNCTION: fn_02618
void SO_ELEMENTAL_SHIELDoperation::final(int in_SKLevel) const
{
	// GLOBAL: gl_03935
	static const SK_SO_ELEMENTAL_SHIELD* cpSK_SO_ELEMENTAL_SHIELD = static_cast<const SK_SO_ELEMENTAL_SHIELD*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SO_ELEMENTAL_SHIELD));
	if (m_List.empty())
		return;
	CPC* pc = m_cpPC;
	const int maxSP = pc->GetMaxSP();
	const int shieldHP = cpSK_SO_ELEMENTAL_SHIELD->GetShieldHP(in_SKLevel);
	const int base = shieldHP + maxSP;
	int intel = pc->m_characterInfo.Int;
	intel += pc->m_characterInfo.clevel;
	const int hp = intel * 65 + base;
	const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
	{
		CCharacter* target = *iter;
		int xPos = 0;
		int yPos = 0;
		target->GetParameterValue(VAR_CURXPOS, xPos);
		target->GetParameterValue(VAR_CURYPOS, yPos);
		CCharacterMgr::GetObj()->CreateSkill2(group, xPos, yPos, target->GetMapRes(), 0x7e, target->GetAccountID(),
			cpSK_SO_ELEMENTAL_SHIELD->GetLifeTM(in_SKLevel) + timeGetTime(), (short)in_SKLevel, SKID_SO_ELEMENTAL_SHIELD,
			cpSK_SO_ELEMENTAL_SHIELD->GetDefenceCount(in_SKLevel), hp, 0, -1);
		CCharacterMgr::GetObj()->CreateSkill3(0x85, target->GetMapRes(), xPos, yPos, group, -1, target->GetAccountID(),
			timeGetTime() + 10000, (short)in_SKLevel, 25, 10000, 0, 0);
	}
}

// OFFSET: 0x0045B72B
// FUNCTION: fn_02737
void SU_SHRIMPARTYoperation::final(int in_SKLevel) const
{
	// GLOBAL: gl_03936
	static SK_SU_FRESHSHRIMP* cpFreshShrimp = static_cast<SK_SU_FRESHSHRIMP*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SU_FRESHSHRIMP));
	const int healPercent = 0 < m_cpPC->GetSkillLevel(SKID_SU_SPIRITOFSEA, 0) ? 80 : 50;
	const int interval = cpFreshShrimp->GetVAL1(m_cpPC->m_pcSkill.GetSkillLevel(SKID_SU_FRESHSHRIMP, 0));
	for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
	{
		CActor* actor = *iter;
		m_cpPC->NotifyUseSkill(SKID_SU_SHRIMPARTY, actor->GetAccountID(), actor->GetAccountID(), in_SKLevel, true);
		actor->SetEffective(EFST_FRESHSHRIMP, 120000, in_SKLevel, (int)(m_cpPC->GetHealAmount(actor, 5, 0) * healPercent / 100), interval, 0);
	}
}

// OFFSET: 0x0045178D
// FUNCTION: fn_02577
void PO_SCRATCHoperation::operator()(CCharacter* in_cpCharacter) const
{
	if (m_cpPC != in_cpCharacter && in_cpCharacter->IsTarget(m_cpPC, 0) != 0)
		m_List.push_back(in_cpCharacter);
}

// OFFSET: 0x00451DCB
// FUNCTION: fn_02587
void GN_ILLUSIONDOPINGoperation::operator()(CActor* in_cpActor) const
{
	if (in_cpActor != m_cpPC && in_cpActor->IsTarget(m_cpPC, 0) != 0)
		m_List.push_back(in_cpActor);
}

// OFFSET: 0x004585F4
// FUNCTION: fn_02695
void SU_SVG_SPIRIToperation::operator()(CCharacter* in_cpCharacter) const
{
	if (!in_cpCharacter->IsTarget(m_cpPC, 0) || in_cpCharacter == m_cpPC)
		return;
	int xPos = 0;
	int yPos = 0;
	in_cpCharacter->GetParameterValue(VAR_CURXPOS, xPos);
	in_cpCharacter->GetParameterValue(VAR_CURYPOS, yPos);
	if (in_cpCharacter->GetType() == SKILL_TYPE)
	{
		if (SKID_WZ_ICEWALL != static_cast<CSkill*>(in_cpCharacter)->GetSKID())
			return;
	}
	else
	{
		if (!in_cpCharacter->IsActor())
			return;
		if (!m_cpMapRes->IsDirectPath2(m_xPos, m_yPos, xPos, yPos, true))
			return;
	}
	const float fromStart = (float)((m_xEnd - m_xPos) * (xPos - m_xPos) + (m_yEnd - m_yPos) * (yPos - m_yPos));
	if (0 > fromStart)
		return;
	const float fromEnd = (float)((m_xPos - m_xEnd) * (xPos - m_xEnd) + (m_yPos - m_yEnd) * (yPos - m_yEnd));
	if (0 > fromEnd)
		return;
	const float distance = (float)(std::pow(xPos - m_xPos, 2) + std::pow(yPos - m_yPos, 2));
	const float length = (float)(std::pow(m_xEnd - m_xPos, 2) + std::pow(m_yEnd - m_yPos, 2));
	if (distance - fromStart * fromStart / length > 1.0f)
		return;
	m_targets.push_back(static_cast<CActor*>(in_cpCharacter));
}

// OFFSET: 0x0046302D
// FUNCTION: fn_02837
void GM_FORCE_TRANSFERoperation::operator()(CActor* in_cpActor) const
{
	if (m_cpPC == in_cpActor || in_cpActor->GetType() != PC_TYPE)
		return;
	MAPMOVE_MSG move;
	move.type = 0;
	move.xPos = 0;
	move.yPos = 0;
	move.mapName[0] = 0;
	strcpy_s(move.mapName, sizeof(move.mapName), "sec_pri.gat");
	move.xPos = 24;
	move.yPos = 78;
	move.type = 0;
	CCharacterMgr::GetObj()->SendMsg(NULL, in_cpActor, CM_MAPMOVE, (int)&move, 3, 0, MSGpar::CVar());
}
}

// OFFSET: 0x00452FA1
// FUNCTION: fn_02608
CActor::SKILL_RETURN CPCFriendClass::RK_LUXANIMA(CPC* in_cpPC)
{
	in_cpPC->NotifyUseSkill(SKID_RK_LUXANIMA, in_cpPC->m_characterInfo.accountID, in_cpPC->m_characterInfo.accountID, 1, true);
	std::vector<int> runes;
	if (in_cpPC->m_pcSkill.IsMillenniumShield())
		runes.push_back(1);
	if (in_cpPC->GetEffective(EFST_REFRESH, 0) != 0)
		runes.push_back(318);
	if (in_cpPC->GetEffective(EFST_GIANTGROWTH, 0) != 0)
		runes.push_back(319);
	if (in_cpPC->GetEffective(EFST_STONEHARDSKIN, 0) != 0)
		runes.push_back(320);
	if (in_cpPC->GetEffective(EFST_VITALITYACTIVATION, 0) != 0)
		runes.push_back(321);
	if (in_cpPC->GetEffective(EFST_ABUNDANCE, 0) != 0)
		runes.push_back(323);
	if (runes.empty())
		return CActor::SKILL_RETURN_FAIL;
	if (runes.size() > 1)
		std::random_shuffle(runes.begin(), runes.end());
	if (runes[0] == 1)
		in_cpPC->m_pcSkill.ResetMillenniumShield();
	else
		in_cpPC->ResetEffective(runes[0], 0);
	RK_LUXANIMAoperation op(in_cpPC);
	SkillStuff::PartyOperation(in_cpPC, 3, op, false);
	op.final(runes[0], 60000);
	return CActor::SKILL_RETURN_SUCCESS;
}
