// PCThirdJob.obj: the third job skill dispatch of CPC (to a character, to a character with an effect, to the ground),
// the elemental's target test and the weapon and equipment tests (base build PDB).
#include "../shared/AegisChanges.h"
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
#include <mmsystem.h>
#include "ZoneEnums.h"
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

// ASB6 0x4dd748, 0x4ddd6a: the newer skills whose operations show the skill themselves
bool NotifiesItselfAsb6(unsigned short in_SKID)
{
	switch (in_SKID)
	{
	case SKID_RL_RICHS_COIN: case SKID_RL_B_TRAP: case SKID_RL_FLICKER: case SKID_RL_E_CHAIN: case SKID_RL_QD_SHOT: case SKID_RL_FIREDANCE: case SKID_RL_H_MINE: case SKID_RL_P_ALTER: case SKID_RL_R_TRIP: case SKID_RL_D_TAIL:
	case SKID_RL_HEAT_BARREL: case SKID_SU_HIDE: case SKID_SU_STOOP: case SKID_SU_ARCLOUSEDASH: case SKID_SU_TUNABELLY: case SKID_SU_TUNAPARTY: case SKID_SU_BUNCHOFSHRIMP: case SKID_SU_FRESHSHRIMP: case SKID_SU_POWEROFFLOCK:
	case SKID_SU_HISS: case SKID_SU_GROOMING: case SKID_SU_PURRING: case SKID_SU_SHRIMPARTY: case SKID_SU_MEOWMEOW: case SKID_SU_CHATTERING:
		return true;
	}
	return false;
}
}  // namespace

void CPC::OnThirdJobSkillAttackToCharacter(unsigned short in_SKID, int in_TargetAID, MSG_TYPE_SKILLDATA* in_pMsg,
	MSGpar::CVar in_Var)
{
	unsigned short skid = in_SKID;
	MSG_TYPE_SKILLDATA* msg = in_pMsg;
	MSGpar::CVar cvar = in_Var;
	if (!m_mapRes)
		return;
	CCharacter* target = g_characterMgr.FastFindCharacter(in_TargetAID);
	if (!IsEnableThirdJobSkillAttack(skid, target))
	{
		if (MSGpar::IsNotifySkillAck(skid, cvar))
			SkillUseAck(skid, 0, false, USESKILL_FAIL);
		return;
	}
	CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo(skid);
	if (!info)
	{
		SkillUseAck(skid, 0, false, USESKILL_FAIL);
		return;
	}
	std::pair<bool, int> r = info->IsSpellConditionGratify2nd(this, target, msg->skLevel, msg->spCost);
	if (!r.first)
	{
		SkillUseAck((unsigned short)msg->SKID, 0, false, (unsigned char)r.second);
		return;
	}
	SKILLATTACK_MSG am;
	am.SKID = skid;
	am.targetAID = in_TargetAID;
	am.m_SKLevel = (short)msg->skLevel;
	am.skLevel = (short)msg->skLevel;
	am.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
	am.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
	am.actionType = ACTION_SKILL;
	SKILL_RETURN result = SKILL_RETURN_UNKNOWN;
	switch (skid)
	{
	case SKID_GC_VENOMPRESSURE:
		result = GC_VENOMPRESSURE(target, *msg, am);
		break;
	case SKID_GC_DARKILLUSION:
		result = GC_DARKILLUSION(target, *msg, am);
		break;
	case SKID_GC_CROSSIMPACT:
		result = GC_CROSSIMPACT(target, *msg, am);
		break;
	case SKID_GC_CROSSRIPPERSLASHER:
		result = GC_CROSSRIPPERSLASHER(target, *msg, am);
		break;
	case SKID_AB_DUPLELIGHT_MELEE:
		result = AB_DUPLELIGHT_MELEE(target, *msg, am);
		break;
	case SKID_AB_ADORAMUS:
		result = AB_ADORAMUS(target, *msg, am);
		break;
	case SKID_AB_DUPLELIGHT_MAGIC:
		result = AB_DUPLELIGHT_MAGIC(target, *msg, am);
		break;
	case SKID_WL_SOULEXPANSION:
		result = WL_SOULEXPANSION(target, *msg, am);
		break;
	case SKID_WL_SIENNAEXECRATE:
		result = WL_SIENNAEXECRATE(target, *msg, am);
		break;
	case SKID_WL_DRAINLIFE:
		result = WL_DRAINLIFE(target, *msg, am);
		break;
	case SKID_WL_CRIMSONROCK:
		result = WL_CRIMSONROCK(target, *msg, am);
		break;
	case SKID_WL_HELLINFERNO:
		result = WL_HELLINFERNO(target, *msg, am);
		break;
	case SKID_WL_CHAINLIGHTNING:
		result = WL_CHAINLIGHTNING(target, *msg, am);
		break;
	case SKID_WL_CHAINLIGHTNING_ATK:
		result = WL_CHAINLIGHTNING_ATK(target, *msg, am, cvar);
		break;
	case SKID_WL_RELEASE:
		result = WL_RELEASE(target, *msg, am);
		break;
	case SKID_WL_SUMMON_ATK_FIRE:
		result = WL_SUMMON_ATK_FIRE(target, *msg, am);
		break;
	case SKID_WL_SUMMON_ATK_WIND:
		result = WL_SUMMON_ATK_WIND(target, *msg, am);
		break;
	case SKID_WL_SUMMON_ATK_WATER:
		result = WL_SUMMON_ATK_WATER(target, *msg, am);
		break;
	case SKID_WL_SUMMON_ATK_GROUND:
		result = WL_SUMMON_ATK_GROUND(target, *msg, am);
		break;
	case SKID_RA_AIMEDBOLT:
		result = RA_AIMEDBOLT(target, *msg, am);
		break;
	case SKID_RA_WUGSTRIKE:
		result = RA_WUGSTRIKE(target, *msg, am);
		break;
	case SKID_NC_BOOSTKNUCKLE:
		result = NC_BOOSTKNUCKLE(target, *msg, am);
		break;
	case SKID_NC_PILEBUNKER:
		result = NC_PILEBUNKER(target, *msg, am);
		break;
	case SKID_NC_VULCANARM:
		result = NC_VULCANARM(target, *msg, am);
		break;
	case SKID_NC_FLAMELAUNCHER:
		result = NC_FLAMELAUNCHER(target, *msg, am);
		break;
	case SKID_NC_AXEBOOMERANG:
		result = NC_AXEBOOMERANG(target, *msg, am);
		break;
	case SKID_NC_POWERSWING:
		result = NC_POWERSWING(target, *msg, am);
		break;
	case SKID_SC_TRIANGLESHOT:
		result = SC_TRIANGLESHOT(target, *msg, am);
		break;
	case SKID_SC_FATALMENACE:
		result = SC_FATALMENACE(target, *msg, am);
		break;
	case SKID_WM_METALICSOUND:
		result = WM_METALICSOUND(target, *msg, am);
		break;
	case SKID_SO_POISON_BUSTER:
		result = SO_POISON_BUSTER(target, *msg, am);
		break;
	case SKID_SO_VARETYR_SPEAR:
		result = SO_VARETYR_SPEAR(target, *msg, am);
		break;
	case SKID_GN_SPORE_EXPLOSION:
		result = GN_SPORE_EXPLOSION(target, *msg, am);
		break;
	case SKID_GN_BLOOD_SUCKER:
		result = GN_BLOOD_SUCKER(target, *msg, am);
		break;
	case SKID_GN_CARTCANNON:
		result = GN_CARTCANNON(target, *msg, am);
		break;
	case SKID_GN_FIRE_EXPANSION_ACID:
		result = GN_FIRE_EXPANSION_ACID(target, *msg, am);
		break;
	case SKID_AB_JUDEX:
		result = AB_JUDEX(target, *msg, am);
		break;
	case SKID_WL_MARSHOFABYSS:
		result = WL_MARSHOFABYSS(target, *msg, am);
		break;
	case SKID_RK_HUNDREDSPEAR:
		result = RK_HUNDREDSPEAR(target, msg, &am);
		break;
	case SKID_RA_WUGBITE:
		result = RA_WUGBITE(target, msg, &am);
		break;
	case SKID_LG_BANISHINGPOINT:
		result = LG_BANISHINGPOINT(target, msg, &am);
		break;
	case SKID_LG_CANNONSPEAR:
		result = LG_CANNONSPEAR(target, msg, &am);
		break;
	case SKID_LG_SHIELDPRESS:
		result = LG_SHIELDPRESS(target, msg, &am);
		break;
	case SKID_LG_HESPERUSLIT:
		result = LG_HESPERUSLIT(target, msg, &am);
		break;
	case SKID_LG_RAGEBURST:
		result = LG_RAGEBURST(target, msg, &am);
		break;
	case SKID_LG_PINPOINTATTACK:
		result = LG_PINPOINTATTACK(target, msg, &am);
		break;
	case SKID_SR_GATEOFHELL:
		result = SR_GATEOFHELL(target, msg, &am);
		break;
	case SKID_SR_KNUCKLEARROW:
		result = SR_KNUCKLEARROW(target, msg, &am);
		break;
	case SKID_SR_GENTLETOUCH_QUIET:
		result = SR_GENTLETOUCH_QUIET(target, msg, &am);
		break;
	case SKID_SR_DRAGONCOMBO:
		result = SR_DRAGONCOMBO(target, msg, &am, false);
		break;
	case SKID_SR_TIGERCANNON:
		result = SR_TIGERCANNON(target, msg, &am, false);
		break;
	case SKID_SR_FALLENEMPIRE:
		result = SR_FALLENEMPIRE(target, msg, &am, false);
		break;
	case SKID_WL_TETRAVORTEX:
		result = WL_TETRAVORTEX(target, *msg, am, cvar);
		break;
	case SKID_NC_ANALYZE:
		result = NC_ANALYZE(target, *msg);
		break;
	case SKID_NC_ARMSCANNON:
		result = NC_ARMSCANNON(target, *msg);
		break;
	case SKID_RA_ARROWSTORM:
		result = RA_ARROWSTORM(target, msg);
		break;
	case SKID_KO_JYUMONJIKIRI:
		result = CPCFriendClass::KO_JYUMONJIKIRI(this, target, *msg, am);
		break;
	case SKID_KO_KAIHOU:
		result = CPCFriendClass::KO_KAIHOU(this, target, *msg, am);
		break;
	case SKID_KO_SETSUDAN:
		result = CPCFriendClass::KO_SETSUDAN(this, target, *msg, am);
		break;
	case SKID_OB_AKAITSUKI:
		result = CPCFriendClass::OB_AKAITSUKI(this, target, *msg);
		break;
	case SKID_KG_KYOMU:
		result = CPCFriendClass::KG_KYOMU(this, target, *msg);
		break;
	case SKID_KO_GENWAKU:
		result = CPCFriendClass::KO_GENWAKU(this, target, *msg);
		break;
	case SKID_KO_JYUSATSU:
		result = CPCFriendClass::KO_JYUSATSU(this, target, *msg);
		break;
	case SKID_KO_KYOUGAKU:
		result = CPCFriendClass::KO_KYOUGAKU(this, target, *msg);
		break;
	case SKID_LG_OVERBRAND_PLUSATK:
		result = LG_OVERBRAND_PLUSATK(target, msg, &am);
		break;
	case SKID_WM_REVERBERATION_MELEE:
		result = WM_REVERBERATION_MAGIC(target, *msg, am, MSGpar::GetInt(cvar));
		break;
	case SKID_WM_REVERBERATION_MAGIC:
		result = WM_REVERBERATION_MAGIC(target, *msg, am, MSGpar::GetInt(cvar));
		break;
	case SKID_WM_SEVERE_RAINSTORM_MELEE:
		result = WM_SEVERE_RAINSTORM_MELEE(target, *msg, am, MSGpar::GetInt(cvar));
		break;
	case SKID_GN_SLINGITEM_RANGEMELEEATK:
		result = GN_SLINGITEM_RANGEMELEEATK(target, *msg, am, cvar);
		break;
	case SKID_RL_MASS_SPIRAL: result = CPCFriendClass::RL_MASS_SPIRAL(this, target, *msg); break;
	case SKID_RL_BANISHING_BUSTER: result = CPCFriendClass::RL_BANISHING_BUSTER(this, target, *msg); break;
	case SKID_RL_S_STORM: result = CPCFriendClass::RL_S_STORM(this, target, *msg); break;
	case SKID_RL_C_MARKER: result = CPCFriendClass::RL_C_MARKER(this, target, *msg); break;
	case SKID_RL_AM_BLAST: result = CPCFriendClass::RL_AM_BLAST(this, target, *msg); break;
	case SKID_RL_SLUGSHOT: result = CPCFriendClass::RL_SLUGSHOT(this, target, *msg); break;
	case SKID_RL_HAMMER_OF_GOD: result = CPCFriendClass::RL_HAMMER_OF_GOD(this, target, *msg); break;
	case SKID_RL_R_TRIP_PLUSATK: result = CPCFriendClass::RL_R_TRIP_PLUSATK(this , *msg, am); break;
	case SKID_GC_DARKCROW: result = CPCFriendClass::GC_DARKCROW(this, target, *msg); break;
	case SKID_GN_ILLUSIONDOPING: result = CPCFriendClass::GN_ILLUSIONDOPING(this, target, *msg); break;
	case SKID_SR_FLASHCOMBO: result = CPCFriendClass::SR_FLASHCOMBO(this, target, *msg); break;
	case SKID_BA_MUSICALSTRIKE: result = CPCFriendClass::BA_MUSICALSTRIKE(this, target, *msg); break;
	case SKID_DC_THROWARROW: result = CPCFriendClass::DC_THROWARROW(this, target, *msg); break;
	case SKID_BA_PANGVOICE: result = CPCFriendClass::BA_PANGVOICE(this, target, *msg); break;
	case SKID_DC_WINKCHARM: result = CPCFriendClass::DC_WINKCHARM(this, target, *msg); break;
	case SKID_RG_BACKSTAP: result = CPCFriendClass::RG_BACKSTAP(this, target, *msg); break;
	case SKID_KN_BOWLINGBASH: result = CPCFriendClass::KN_BOWLINGBASH(this, target, *msg); break;
	case SKID_GS_TRACKING: result = CPCFriendClass::GS_TRACKING(this, target, *msg); break;
	case SKID_GS_PIERCINGSHOT: result = CPCFriendClass::GS_PIERCINGSHOT(this, target, *msg); break;
	case SKID_GS_RAPIDSHOWER: result = CPCFriendClass::GS_RAPIDSHOWER(this, target, *msg); break;
	case SKID_GS_DUST: result = CPCFriendClass::GS_DUST(this, target, *msg); break;
	case SKID_GS_FULLBUSTER: result = CPCFriendClass::GS_FULLBUSTER(this, target, *msg); break;
	case SKID_GS_SPREADATTACK: result = CPCFriendClass::GS_SPREADATTACK(this, target, *msg); break;
	case SKID_SP_SOULEXPLOSION: result = CPCFriendClass::SP_SOULEXPLOSION(this, target, *msg); break;
	case SKID_SP_SWHOO: result = CPCFriendClass::SP_SWHOO(this, target, *msg); break;
	case SKID_SP_SHA: result = CPCFriendClass::SP_SHA(this, target, *msg); break;
	case SKID_SP_SPA: result = CPCFriendClass::SP_SPA(this, target, *msg); break;
	case SKID_SP_CURSEEXPLOSION: result = CPCFriendClass::SP_CURSEEXPLOSION(this, target, *msg); break;
	case SKID_SJ_FLASHKICK: result = CPCFriendClass::SJ_FLASHKICK(this, target, *msg); break;
	case SKID_SJ_NOVAEXPLOSING: result = CPCFriendClass::SJ_NOVAEXPLOSING(this, target, *msg); break;
	case SKID_SJ_PROMINENCEKICK: result = CPCFriendClass::SJ_PROMINENCEKICK(this, target, *msg); break;
	case SKID_SJ_FALLINGSTAR_ATK2: result = CPCFriendClass::SJ_FALLINGSTAR_ATK2(this, target, *msg); break;
	case SKID_SU_BITE: result = CPCFriendClass::SU_BITE(this, target, *msg); break;
	case SKID_SU_SCRATCH: result = CPCFriendClass::SU_SCRATCH(this, target, *msg); break;
	case SKID_SU_CN_POWDERING: result = CPCFriendClass::SU_CN_POWDERING(this, target, *msg); break;
	case SKID_SU_SV_STEMSPEAR: result = CPCFriendClass::SU_SV_STEMSPEAR(this, target, *msg); break;
	case SKID_SU_SV_ROOTTWIST: result = CPCFriendClass::SU_SV_ROOTTWIST(this, target, *msg); break;
	case SKID_SU_SCAROFTAROU: result = CPCFriendClass::SU_SCAROFTAROU(this, target, *msg); break;
	case SKID_SU_PICKYPECK: result = CPCFriendClass::SU_PICKYPECK(this, target, *msg); break;
	case SKID_SU_LUNATICCARROTBEAT: result = CPCFriendClass::SU_LUNATICCARROTBEAT(this, target, *msg); break;
	case SKID_SU_SVG_SPIRIT: result = CPCFriendClass::SU_SVG_SPIRIT(this, target, *msg); break;
	default:
		result = Actor_ThirdJobSkillAttackToCharacter(skid, target, msg, &am);
		break;
	}
	if (result == SKILL_RETURN_SUCCESS)
	{
		m_pcBattle.CheckPushingSkill(skid, target);
		m_pcBattle.CheckSkillSpecialOption(skid, target, 0, 0);
	}
	if (result == SKILL_RETURN_FAIL || result == SKILL_RETURN_SUCCESS)
		BeginSkillPostDelay(skid, msg->skLevel);
}

void CPC::OnThirdJobSkillOperateToCharacter(unsigned short in_SKID, int in_TargetAID, MSG_TYPE_SKILLDATA* in_pMsg,
	MSGpar::CVar in_Var)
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
	CCharacter* target = g_characterMgr.FastFindCharacter(in_TargetAID);
	if (!IsEnableThirdJobSkillOperate(skid, target, info))
	{
		SkillUseAck(skid, 0, false, USESKILL_FAIL);
		return;
	}
	std::pair<bool, int> r = info->IsSpellConditionGratify2nd(this, target, msg->skLevel, msg->spCost);
	if (!r.first)
	{
		SkillUseAck((unsigned short)msg->SKID, 0, false, (unsigned char)r.second);
		return;
	}
	SKILL_RETURN result = SKILL_RETURN_UNKNOWN;
	switch (skid)
	{
	case SKID_RK_ENCHANTBLADE:
		result = RK_ENCHANTBLADE(target, *msg);
		break;
	case SKID_RK_MILLENNIUMSHIELD:
		result = RK_MILLENNIUMSHIELD(180000);
		break;
	case SKID_RK_CRUSHSTRIKE:
		result = RK_CRUSHSTRIKE(*msg);
		break;
	case SKID_RK_REFRESH:
		result = RK_REFRESH(*msg);
		break;
	case SKID_RK_STONEHARDSKIN:
		result = RK_STONEHARDSKIN(msg);
		break;
	case SKID_RK_VITALITYACTIVATION:
		result = RK_VITALITYACTIVATION(msg);
		break;
	case SKID_RK_STORMBLAST:
		result = RK_STORMBLAST(msg);
		break;
	case SKID_RK_FIGHTINGSPIRIT:
		result = RK_FIGHTINGSPIRIT(msg);
		break;
	case SKID_RK_ABUNDANCE:
		result = RK_ABUNDANCE(msg);
		break;
	case SKID_RK_PHANTOMTHRUST:
		result = RK_PHANTOMTHRUST(target, msg);
		break;
	case SKID_GC_VENOMIMPRESS:
		result = GC_VENOMIMPRESS(target, *msg);
		break;
	case SKID_GC_CREATENEWPOISON:
		result = GC_CREATENEWPOISON(*msg);
		break;
	case SKID_GC_ANTIDOTE:
		result = GC_ANTIDOTE(target, *msg);
		break;
	case SKID_GC_POISONINGWEAPON:
		result = GC_POISONINGWEAPON(*msg);
		break;
	case SKID_GC_WEAPONBLOCKING:
		result = GC_WEAPONBLOCKING(*msg);
		break;
	case SKID_GC_COUNTERSLASH:
		result = GC_COUNTERSLASH(*msg);
		break;
	case SKID_GC_WEAPONCRUSH:
		result = GC_WEAPONCRUSH(*msg);
		break;
	case SKID_GC_ROLLINGCUTTER:
		result = GC_ROLLINGCUTTER(*msg);
		break;
	case SKID_AB_ANCILLA:
		result = AB_ANCILLA(*msg);
		break;
	case SKID_AB_CLEMENTIA:
		result = AB_CLEMENTIA(*msg);
		break;
	case SKID_AB_CANTO:
		result = AB_CANTO(*msg);
		break;
	case SKID_AB_CHEAL:
		result = AB_CHEAL(*msg);
		break;
	case SKID_AB_PRAEFATIO:
		result = AB_PRAEFATIO(target, *msg);
		break;
	case SKID_AB_ORATIO:
		result = AB_ORATIO(target, *msg);
		break;
	case SKID_AB_LAUDAAGNUS:
		result = AB_LAUDAAGNUS(target, *msg);
		break;
	case SKID_AB_LAUDARAMUS:
		result = AB_LAUDARAMUS(target, *msg);
		break;
	case SKID_AB_RENOVATIO:
		result = AB_RENOVATIO(target, *msg);
		break;
	case SKID_AB_CLEARANCE:
		result = AB_CLEARANCE(target, *msg);
		break;
	case SKID_AB_EXPIATIO:
		result = AB_EXPIATIO(target, *msg);
		break;
	case SKID_AB_DUPLELIGHT:
		result = AB_DUPLELIGHT(target, *msg);
		break;
	case SKID_AB_SILENTIUM:
		result = AB_SILENTIUM(target, *msg);
		break;
	case SKID_WL_WHITEIMPRISON:
		result = WL_WHITEIMPRISON(target, *msg);
		break;
	case SKID_WL_FROSTMISTY:
		result = WL_FROSTMISTY(target, *msg);
		break;
	case SKID_WL_JACKFROST:
		result = WL_JACKFROST(target, *msg);
		break;
	case SKID_WL_RECOGNIZEDSPELL:
		result = WL_RECOGNIZEDSPELL(target, *msg);
		break;
	case SKID_WL_STASIS:
		result = WL_STASIS(target, *msg);
		break;
	case SKID_WL_SUMMONFB:
		result = WL_SUMMONFB(target, *msg);
		break;
	case SKID_WL_SUMMONBL:
		result = WL_SUMMONBL(target, *msg);
		break;
	case SKID_WL_SUMMONWB:
		result = WL_SUMMONWB(target, *msg);
		break;
	case SKID_WL_SUMMONSTONE:
		result = WL_SUMMONSTONE(target, *msg);
		break;
	case SKID_WL_READING_SB:
		result = WL_READING_SB(target, *msg);
		break;
	case SKID_RA_FEARBREEZE:
		result = RA_FEARBREEZE(*msg);
		break;
	case SKID_RA_WUGMASTERY:
		result = RA_WUGMASTERY(*msg);
		break;
	case SKID_RA_WUGRIDER:
		result = RA_WUGRIDER(msg);
		break;
	case SKID_RA_WUGDASH:
		result = RA_WUGDASH(msg);
		break;
	case SKID_RA_SENSITIVEKEEN:
		result = RA_SENSITIVEKEEN(*msg);
		break;
	case SKID_RA_CAMOUFLAGE:
		result = RA_CAMOUFLAGE(msg);
		break;
	case SKID_NC_ACCELERATION:
		result = NC_ACCELERATION(*msg);
		break;
	case SKID_NC_HOVERING:
		result = NC_HOVERING(*msg);
		break;
	case SKID_NC_F_SIDESLIDE:
		result = NC_F_SIDESLIDE(*msg);
		break;
	case SKID_NC_B_SIDESLIDE:
		result = NC_B_SIDESLIDE(*msg);
		break;
	case SKID_NC_SELFDESTRUCTION:
		result = NC_SELFDESTRUCTION(*msg);
		break;
	case SKID_NC_SHAPESHIFT:
		result = NC_SHAPESHIFT(*msg);
		break;
	case SKID_NC_EMERGENCYCOOL:
		result = NC_EMERGENCYCOOL(*msg);
		break;
	case SKID_NC_INFRAREDSCAN:
		result = NC_INFRAREDSCAN(*msg);
		break;
	case SKID_NC_MAGNETICFIELD:
		result = NC_MAGNETICFIELD(*msg);
		break;
	case SKID_NC_NEUTRALBARRIER:
		result = NC_NEUTRALBARRIER(*msg);
		break;
	case SKID_NC_STEALTHFIELD:
		result = NC_STEALTHFIELD(*msg);
		break;
	case SKID_NC_REPAIR:
		result = NC_REPAIR(target, *msg);
		break;
	case SKID_NC_AXETORNADO:
		result = NC_AXETORNADO(*msg);
		break;
	case SKID_NC_DISJOINT:
		result = NC_DISJOINT(target, *msg);
		break;
	case SKID_SC_REPRODUCE:
		result = SC_REPRODUCE(*msg);
		break;
	case SKID_SC_AUTOSHADOWSPELL:
		result = SC_AUTOSHADOWSPELL(*msg);
		break;
	case SKID_SC_SHADOWFORM:
		result = SC_SHADOWFORM(target, *msg);
		break;
	case SKID_SC_BODYPAINT:
		result = SC_BODYPAINT(*msg);
		break;
	case SKID_SC_INVISIBILITY:
		result = SC_INVISIBILITY(*msg);
		break;
	case SKID_SC_DEADLYINFECT:
		result = SC_DEADLYINFECT(*msg);
		break;
	case SKID_SC_ENERVATION:
		result = SC_ENERVATION(target, *msg);
		break;
	case SKID_SC_GROOMY:
		result = SC_GROOMY(target, *msg);
		break;
	case SKID_SC_IGNORANCE:
		result = SC_IGNORANCE(target, *msg);
		break;
	case SKID_SC_LAZINESS:
		result = SC_LAZINESS(target, *msg);
		break;
	case SKID_SC_UNLUCKY:
		result = SC_UNLUCKY(target, *msg);
		break;
	case SKID_SC_WEAKNESS:
		result = SC_WEAKNESS(target, *msg);
		break;
	case SKID_SC_STRIPACCESSARY:
		result = SC_STRIPACCESSARY(target, *msg);
		break;
	case SKID_SC_FEINTBOMB:
		result = SC_FEINTBOMB(*msg);
		break;
	case SKID_LG_TRAMPLE:
		result = LG_TRAMPLE(msg);
		break;
	case SKID_LG_REFLECTDAMAGE:
		result = LG_REFLECTDAMAGE(msg);
		break;
	case SKID_LG_FORCEOFVANGUARD:
		result = LG_FORCEOFVANGUARD(msg);
		break;
	case SKID_LG_EXEEDBREAK:
		result = LG_EXEEDBREAK(msg);
		break;
	case SKID_LG_PRESTIGE:
		result = LG_PRESTIGE(msg);
		break;
	case SKID_LG_BANDING:
		result = LG_BANDING(msg);
		break;
	case SKID_LG_MOONSLASHER:
		result = LG_MOONSLASHER(msg);
		break;
	case SKID_LG_PIETY:
		result = LG_PIETY(target, msg);
		break;
	case SKID_LG_EARTHDRIVE:
		result = LG_EARTHDRIVE(msg);
		break;
	case SKID_LG_INSPIRATION:
		result = LG_INSPIRATION(msg);
		break;
	case SKID_SR_SKYNETBLOW:
		result = SR_SKYNETBLOW(msg);
		break;
	case SKID_SR_EARTHSHAKER:
		result = SR_EARTHSHAKER(msg);
		break;
	case SKID_SR_RAMPAGEBLASTER:
		result = SR_RAMPAGEBLASTER(msg);
		break;
	case SKID_SR_CRESCENTELBOW:
		result = SR_CRESCENTELBOW(msg);
		break;
	case SKID_SR_CURSEDCIRCLE:
		result = SR_CURSEDCIRCLE(msg);
		break;
	case SKID_SR_LIGHTNINGWALK:
		result = SR_LIGHTNINGWALK(msg);
		break;
	case SKID_SR_WINDMILL:
		result = SR_WINDMILL(msg);
		break;
	case SKID_SR_RAISINGDRAGON:
		result = SR_RAISINGDRAGON(msg);
		break;
	case SKID_SR_ASSIMILATEPOWER:
		result = SR_ASSIMILATEPOWER(msg);
		break;
	case SKID_SR_POWERVELOCITY:
		result = SR_POWERVELOCITY(target, msg);
		break;
	case SKID_SR_CRESCENTELBOW_AUTOSPELL:
		result = SR_CRESCENTELBOW_AUTOSPELL(target, msg, MSGpar::GetInt(in_Var));
		break;
	case SKID_SR_GENTLETOUCH_CURE:
		result = SR_GENTLETOUCH_CURE(target, *msg);
		break;
	case SKID_SR_GENTLETOUCH_ENERGYGAIN:
		result = SR_GENTLETOUCH_ENERGYGAIN(msg);
		break;
	case SKID_SR_GENTLETOUCH_CHANGE:
		result = SR_GENTLETOUCH_CHANGE(target, msg);
		break;
	case SKID_SR_GENTLETOUCH_REVITALIZE:
		result = SR_GENTLETOUCH_REVITALIZE(target, msg);
		break;
	case SKID_WA_SWING_DANCE:
		result = WA_SWING_DANCE(*msg);
		break;
	case SKID_WA_SYMPHONY_OF_LOVER:
		result = WA_SYMPHONY_OF_LOVER(*msg);
		break;
	case SKID_WA_MOONLIT_SERENADE:
		result = WA_MOONLIT_SERENADE(*msg);
		break;
	case SKID_MI_RUSH_WINDMILL:
		result = MI_RUSH_WINDMILL(*msg);
		break;
	case SKID_MI_ECHOSONG:
		result = MI_ECHOSONG(*msg);
		break;
	case SKID_MI_HARMONIZE:
		result = MI_HARMONIZE(target, *msg);
		break;
	case SKID_WM_LULLABY_DEEPSLEEP:
		result = WM_LULLABY_DEEPSLEEP(*msg);
		break;
	case SKID_WM_SIRCLEOFNATURE:
		result = WM_SIRCLEOFNATURE(*msg);
		break;
	case SKID_WM_RANDOMIZESPELL:
		result = WM_RANDOMIZESPELL(*msg, target);
		break;
	case SKID_WM_GLOOMYDAY:
		result = WM_GLOOMYDAY(target, *msg);
		break;
	case SKID_WM_SONG_OF_MANA:
		result = WM_SONG_OF_MANA(*msg);
		break;
	case SKID_WM_DANCE_WITH_WUG:
		result = WM_DANCE_WITH_WUG(*msg);
		break;
	case SKID_WM_SATURDAY_NIGHT_FEVER:
		result = WM_SATURDAY_NIGHT_FEVER(*msg);
		break;
	case SKID_WM_LERADS_DEW:
		result = WM_LERADS_DEW(*msg);
		break;
	case SKID_WM_MELODYOFSINK:
		result = WM_MELODYOFSINK(*msg);
		break;
	case SKID_WM_BEYOND_OF_WARCRY:
		result = WM_BEYOND_OF_WARCRY(*msg);
		break;
	case SKID_WM_UNLIMITED_HUMMING_VOICE:
		result = WM_UNLIMITED_HUMMING_VOICE(*msg);
		break;
	case SKID_SO_SPELLFIST:
		result = SO_SPELLFIST(*msg);
		break;
	case SKID_SO_STRIKING:
		result = SO_STRIKING(target, *msg);
		break;
	case SKID_SO_EL_CONTROL:
		result = SO_EL_CONTROL(*msg);
		break;
	case SKID_SO_SUMMON_AGNI:
		result = SO_SUMMON_AGNI(*msg);
		break;
	case SKID_SO_SUMMON_AQUA:
		result = SO_SUMMON_AQUA(*msg);
		break;
	case SKID_SO_SUMMON_VENTUS:
		result = SO_SUMMON_VENTUS(*msg);
		break;
	case SKID_SO_SUMMON_TERA:
		result = SO_SUMMON_TERA(*msg);
		break;
	case SKID_SO_EL_ACTION:
		result = SO_EL_ACTION(target, *msg);
		break;
	case SKID_SO_EL_ANALYSIS:
		result = SO_EL_ANALYSIS(*msg);
		break;
	case SKID_SO_EL_CURE:
		result = SO_EL_CURE(*msg);
		break;
	case SKID_GN_CART_TORNADO:
		result = GN_CART_TORNADO(*msg);
		break;
	case SKID_GN_CARTBOOST:
		result = GN_CARTBOOST(*msg);
		break;
	case SKID_KO_MEIKYOUSISUI:
		result = CPCFriendClass::KO_MEIKYOUSISUI(this, *msg);
		break;
	case SKID_KO_ZANZOU:
		result = CPCFriendClass::KO_ZANZOU(this, *msg);
		break;
	case SKID_KO_KAHU_ENTEN:
		result = CPCFriendClass::KO_KAHU_ENTEN(this, *msg);
		break;
	case SKID_KO_HYOUHU_HUBUKI:
		result = CPCFriendClass::KO_HYOUHU_HUBUKI(this, *msg);
		break;
	case SKID_KO_KAZEHU_SEIRAN:
		result = CPCFriendClass::KO_KAZEHU_SEIRAN(this, *msg);
		break;
	case SKID_KO_DOHU_KOUKAI:
		result = CPCFriendClass::KO_DOHU_KOUKAI(this, *msg);
		break;
	case SKID_KO_IZAYOI:
		result = CPCFriendClass::KO_IZAYOI(this, *msg);
		break;
	case SKID_KO_YAMIKUMO:
		result = CPCFriendClass::KO_YAMIKUMO(this, *msg);
		break;
	case SKID_KO_HAPPOKUNAI:
		result = CPCFriendClass::KO_HAPPOKUNAI(this, *msg);
		break;
	case SKID_KO_MAKIBISHI:
		// the base build centres the caltrops on the caster: the target cell is the caster's own (offsets 0xd64/0xd68)
		msg->xPos = m_pathInfo.m_moveInfo.xPos;
		msg->yPos = m_pathInfo.m_moveInfo.yPos;
		result = CPCFriendClass::KO_MAKIBISHI(this, *msg);
		break;
	case SKID_WM_DEADHILLHERE:
		result = WM_DEADHILLHERE(target, *msg);
		break;
	case SKID_KG_KAGEHUMI:
		result = CPCFriendClass::KG_KAGEHUMI(this, *msg);
		break;
	case SKID_KG_KAGEMUSYA:
		result = CPCFriendClass::KG_KAGEMUSYA(this, target, *msg);
		break;
	case SKID_OB_ZANGETSU:
		result = CPCFriendClass::OB_ZANGETSU(this, target, *msg);
		break;
	case SKID_OB_OBOROGENSOU:
		result = CPCFriendClass::OB_OBOROGENSOU(this, target, *msg);
		break;
	case SKID_LG_SHIELDSPELL:
		result = LG_SHIELDSPELL(msg);
		break;
	case SKID_WM_VOICEOFSIREN:
		result = WM_VOICEOFSIREN(*msg);
		break;
	case SKID_GN_WALLOFTHORN:
		result = GN_WALLOFTHORN(target, *msg);
		break;
	case SKID_GN_MANDRAGORA:
		result = GN_MANDRAGORA(*msg);
		break;
	case SKID_GN_SLINGITEM:
		result = GN_SLINGITEM(target, *msg);
		break;
	case SKID_GN_CHANGEMATERIAL:
		result = GN_CHANGEMATERIAL(*msg);
		break;
	case SKID_GN_MIX_COOKING:
		result = GN_MIX_COOKING(*msg);
		break;
	case SKID_GN_MAKEBOMB:
		result = GN_MAKEBOMB(*msg);
		break;
	case SKID_GN_S_PHARMACY:
		result = GN_S_PHARMACY(*msg);
		break;
	case SKID_AB_SECRAMENT:
		result = AB_SECRAMENT(target, *msg);
		break;
	case SKID_SR_HOWLINGOFLION:
		result = SR_HOWLINGOFLION(*msg);
		break;
	case SKID_ALL_RAY_OF_PROTECTION:
		result = ALL_RAY_OF_PROTECTION(*msg);
		break;
	case SKID_MC_CARTDECORATE:
		result = MC_CARTDECORATE(*msg);
		break;
	case SKID_SO_FIREWALK:
		result = SO_PROPERTYWALK(*msg, 0xdc);
		break;
	case SKID_SO_ELECTRICWALK:
		result = SO_PROPERTYWALK(*msg, 0xdd);
		break;
	case SKID_ALL_ASSISTANT_VENDING: result = StoreAssistant::UseVendingSkill(this, *msg); break;
	case SKID_ALL_ASSISTANT_BUYING: result = StoreAssistant::UseBuyingSkill(this, *msg); break;
	case SKID_BA_WHISTLE: result = CPCFriendClass::BA_WHISTLE(this, *msg); break;
	case SKID_BA_ASSASSINCROSS: result = CPCFriendClass::BA_ASSASSINCROSS(this, *msg); break;
	case SKID_BA_POEMBRAGI: result = CPCFriendClass::BA_POEMBRAGI(this, *msg); break;
	case SKID_BA_APPLEIDUN: result = CPCFriendClass::BA_APPLEIDUN(this, *msg); break;
	case SKID_DC_HUMMING: result = CPCFriendClass::DC_HUMMING(this, *msg); break;
	case SKID_DC_FORTUNEKISS: result = CPCFriendClass::DC_FORTUNEKISS(this, *msg); break;
	case SKID_DC_SERVICEFORYOU: result = CPCFriendClass::DC_SERVICEFORYOU(this, *msg); break;
	case SKID_BD_RICHMANKIM: result = CPCFriendClass::BD_RICHMANKIM(this, *msg); break;
	case SKID_BD_DRUMBATTLEFIELD: result = CPCFriendClass::BD_DRUMBATTLEFIELD(this, *msg); break;
	case SKID_BD_RINGNIBELUNGEN: result = CPCFriendClass::BD_RINGNIBELUNGEN(this, *msg); break;
	case SKID_BD_INTOABYSS: result = CPCFriendClass::BD_INTOABYSS(this, *msg); break;
	case SKID_BD_SIEGFRIED: result = CPCFriendClass::BD_SIEGFRIED(this, *msg); break;
	case SKID_BD_ETERNALCHAOS: result = CPCFriendClass::BD_ETERNALCHAOS(this, *msg); break;
	case SKID_BD_ROKISWEIL: result = CPCFriendClass::BD_ROKISWEIL(this, *msg); break;
	case SKID_BA_DISSONANCE: result = CPCFriendClass::BA_DISSONANCE(this, *msg); break;
	case SKID_DC_UGLYDANCE: result = CPCFriendClass::DC_UGLYDANCE(this, *msg); break;
	case SKID_DC_DONTFORGETME: result = CPCFriendClass::DC_DONTFORGETME(this, *msg); break;
	case SKID_BD_ADAPTATION: result = CPCFriendClass::BD_ADAPTATION(this, *msg); break;
	case SKID_BD_LULLABY: result = CPCFriendClass::BD_LULLABY(this, *msg); break;
	case SKID_MC_LOUD: result = MC_LOUD(*msg); break;
	case SKID_GS_MADNESSCANCEL: result = CPCFriendClass::GS_MADNESSCANCEL(this, *msg); break;
	case SKID_GS_MAGICALBULLET: result = CPCFriendClass::GS_MAGICALBULLET(this, *msg); break;
	case SKID_WE_CALLALLFAMILY: result = CPCFriendClass::WE_CALLALLFAMILY(this, *msg); break;
	case SKID_WE_ONEFOREVER: result = CPCFriendClass::WE_ONEFOREVER(this, target, *msg); break;
	case SKID_WE_CHEERUP: result = CPCFriendClass::WE_CHEERUP(this, *msg); break;
	case SKID_CG_SPECIALSINGER: result = CPCFriendClass::CG_SPECIALSINGER(this, *msg); break;
	case SKID_AB_VITUPERATUM: result = CPCFriendClass::AB_VITUPERATUM(this, target, *msg); break;
	case SKID_AB_CONVENIO: result = CPCFriendClass::AB_CONVENIO(this, *msg); break;
	case SKID_SP_SOULCOLLECT: result = CPCFriendClass::SP_SOULCOLLECT(this, *msg); break;
	case SKID_SP_SOULUNITY: result = CPCFriendClass::SP_SOULUNITY(this, *msg); break;
	case SKID_SP_SOULCURSE: result = CPCFriendClass::SP_SOULCURSE(this, target, *msg); break;
	case SKID_SP_SOULDIVISION: result = CPCFriendClass::SP_SOULDIVISION(this, target, *msg); break;
	case SKID_SP_SOULREAPER: result = CPCFriendClass::SP_SOULREAPER(this, *msg); break;
	case SKID_SP_SOULREVOLVE: result = CPCFriendClass::SP_SOULREVOLVE(this, target, *msg); break;
	case SKID_SP_KAUTE: result = CPCFriendClass::SP_KAUTE(this, target, *msg); break;
	case SKID_SP_SOULGOLEM: result = CPCFriendClass::SP_SOULGOLEM(this, target, *msg); break;
	case SKID_SP_SOULSHADOW: result = CPCFriendClass::SP_SOULSHADOW(this, target, *msg); break;
	case SKID_SP_SOULFALCON: result = CPCFriendClass::SP_SOULFALCON(this, target, *msg); break;
	case SKID_SP_SOULFAIRY: result = CPCFriendClass::SP_SOULFAIRY(this, target, *msg); break;
	case SKID_SJ_FULLMOONKICK: result = CPCFriendClass::SJ_FULLMOONKICK(this, *msg); break;
	case SKID_SJ_NEWMOONKICK: result = CPCFriendClass::SJ_NEWMOONKICK(this, *msg); break;
	case SKID_SJ_STAREMPEROR: result = CPCFriendClass::SJ_STAREMPEROR(this, *msg); break;
	case SKID_SJ_FALLINGSTAR: result = CPCFriendClass::SJ_FALLINGSTAR(this, *msg); break;
	case SKID_SJ_GRAVITYCONTROL: result = CPCFriendClass::SJ_GRAVITYCONTROL(this, target, *msg); break;
	case SKID_SJ_BOOKOFDIMENSION: result = CPCFriendClass::SJ_BOOKOFDIMENSION(this, *msg); break;
	case SKID_SJ_DOCUMENT: result = CPCFriendClass::SJ_DOCUMENT(this, *msg); break;
	case SKID_SJ_SOLARBURST: result = CPCFriendClass::SJ_SOLARBURST(this, *msg); break;
	case SKID_SJ_FALLINGSTAR_ATK: result = CPCFriendClass::SJ_FALLINGSTAR_ATK(this, *msg); break;
	case SKID_SJ_LIGHTOFMOON: result = CPCFriendClass::SJ_LIGHTOFMOON(this, *msg); break;
	case SKID_SJ_LIGHTOFSUN: result = CPCFriendClass::SJ_LIGHTOFSUN(this, *msg); break;
	case SKID_SJ_LIGHTOFSTAR: result = CPCFriendClass::SJ_LIGHTOFSTAR(this, *msg); break;
	case SKID_SJ_LUNARSTANCE: result = CPCFriendClass::SJ_LUNARSTANCE(this, *msg); break;
	case SKID_SJ_UNIVERSESTANCE: result = CPCFriendClass::SJ_UNIVERSESTANCE(this, *msg); break;
	case SKID_SJ_SUNSTANCE: result = CPCFriendClass::SJ_SUNSTANCE(this, *msg); break;
	case SKID_SJ_STARSTANCE: result = CPCFriendClass::SJ_STARSTANCE(this, *msg); break;
	case SKID_SU_HIDE: result = CPCFriendClass::SU_HIDE(this, *msg); break;
	case SKID_SU_STOOP: result = CPCFriendClass::SU_STOOP(this, *msg); break;
	case SKID_SU_ARCLOUSEDASH: result = CPCFriendClass::SU_ARCLOUSEDASH(this, target, *msg); break;
	case SKID_SU_TUNABELLY: result = CPCFriendClass::SU_TUNABELLY(this, target, *msg); break;
	case SKID_SU_TUNAPARTY: result = CPCFriendClass::SU_TUNAPARTY(this, target, *msg); break;
	case SKID_SU_BUNCHOFSHRIMP: result = CPCFriendClass::SU_BUNCHOFSHRIMP(this, *msg); break;
	case SKID_SU_FRESHSHRIMP: result = CPCFriendClass::SU_FRESHSHRIMP(this, target, *msg); break;
	case SKID_SU_POWEROFFLOCK: result = CPCFriendClass::SU_POWEROFFLOCK(this, *msg); break;
	case SKID_SU_HISS: result = CPCFriendClass::SU_HISS(this, *msg); break;
	case SKID_SU_GROOMING: result = CPCFriendClass::SU_GROOMING(this, *msg); break;
	case SKID_SU_PURRING: result = CPCFriendClass::SU_PURRING(this, *msg); break;
	case SKID_SU_SHRIMPARTY: result = CPCFriendClass::SU_SHRIMPARTY(this, *msg); break;
	case SKID_SU_MEOWMEOW: result = CPCFriendClass::SU_MEOWMEOW(this, *msg); break;
	case SKID_SU_CHATTERING: result = CPCFriendClass::SU_CHATTERING(this, *msg); break;
	case SKID_RL_RICHS_COIN: result = CPCFriendClass::RL_RICHS_COIN(this, *msg); break;
	case SKID_RL_B_TRAP: result = CPCFriendClass::RL_B_TRAP(this, *msg); break;
	case SKID_RL_FLICKER: result = CPCFriendClass::RL_FLICKER(this, *msg); break;
	case SKID_RL_E_CHAIN: result = CPCFriendClass::RL_E_CHAIN(this, *msg); break;
	case SKID_RL_QD_SHOT: result = CPCFriendClass::RL_QD_SHOT(this, *msg); break;
	case SKID_RL_FIREDANCE: result = CPCFriendClass::RL_FIREDANCE(this , target, *msg); break;
	case SKID_RL_P_ALTER: result = CPCFriendClass::RL_P_ALTER(this, *msg); break;
	case SKID_RL_R_TRIP: result = CPCFriendClass::RL_R_TRIP(this, *msg); break;
	case SKID_RL_D_TAIL: result = CPCFriendClass::RL_D_TAIL(this, *msg); break;
	case SKID_RL_HEAT_BARREL: result = CPCFriendClass::RL_HEAT_BARREL(this, *msg); break;
	case SKID_RL_H_MINE: result = CPCFriendClass::RL_H_MINE(this, target, *msg); break;
	case SKID_GM_ITEM_ATKMAX: result = GM_ITEM_ATKMAX(*msg); break;
	case SKID_GM_ITEM_ATKMIN: result = GM_ITEM_ATKMIN(*msg); break;
	case SKID_GM_ITEM_MATKMAX: result = GM_ITEM_MATKMAX(*msg); break;
	case SKID_GM_ITEM_MATKMIN: result = GM_ITEM_MATKMIN(*msg); break;
	case SKID_ECL_SNOWFLIP: result = CPCFriendClass::ECL_SNOWFLIP(this, target, *msg); break;
	case SKID_ECL_PEONYMAMY: result = CPCFriendClass::ECL_PEONYMAMY(this, target, *msg); break;
	case SKID_ECL_SADAGUI: result = CPCFriendClass::ECL_SADAGUI(this, target, *msg); break;
	case SKID_ECL_SEQUOIADUST: result = CPCFriendClass::ECL_SEQUOIADUST(this, target, *msg); break;
	case SKID_RA_UNLIMIT: result = CPCFriendClass::RA_UNLIMIT(this, *msg); break;
	case SKID_RK_LUXANIMA: result = CPCFriendClass::RK_LUXANIMA(this, *msg); break;
	case SKID_WM_FRIGG_SONG: result = CPCFriendClass::WM_FRIGG_SONG(this, *msg); break;
	case SKID_SO_ELEMENTAL_SHIELD: result = CPCFriendClass::SO_ELEMENTAL_SHIELD(this, *msg); break;
	case SKID_SC_ESCAPE: result = CPCFriendClass::SC_ESCAPE(this, *msg); break;
	case SKID_AB_OFFERTORIUM: result = CPCFriendClass::AB_OFFERTORIUM(this, *msg); break;
	case SKID_WL_TELEKINESIS_INTENSE: result = CPCFriendClass::WL_TELEKINESIS_INTENSE(this, *msg); break;
	case SKID_LG_KINGS_GRACE: result = CPCFriendClass::LG_KINGS_GRACE(this, *msg); break;
	case SKID_ALL_FULL_THROTTLE: result = CPCFriendClass::ALL_FULL_THROTTLE(this, *msg); break;
	case 5069:  // 0x52a8a0, 0x52a8ac, 0x52a7a1: functions that do nothing and say it went well
	case 5070:
	case 5071:
		result = SKILL_RETURN_SUCCESS;
		break;
	case SKID_AB_EUCHARISTICA:
	case SKID_WL_RADIUS:
	case SKID_WL_FREEZE_SP:
		break;
	default:
		result = Actor_ThirdJobSkillOperateToCharacter(skid, target, msg);
		break;
	}
	if (result == SKILL_RETURN_FAILED_POSTDEALY)
	{
		BeginSkillPostDelay(skid, msg->skLevel);
		return;
	}
	if (result != SKILL_RETURN_SUCCESS)
		return;
	if (skid == SKID_GC_CLOAKINGEXCEED)
		NotifyUseSkill(SKID_GC_CLOAKINGEXCEED, in_TargetAID, GetAccountID(), -1, true);
	else if (!((skid >= 0x7f9 && skid <= 0x7fb) || skid == SKID_AB_PRAEFATIO || (unsigned short)(skid - 0x7ff) <= 1) && !NotifiesItselfAsb6(skid))
	{
		if (MSGpar::IsNotifySkillAck(skid, in_Var))
			NotifyUseSkill(skid, in_TargetAID, GetAccountID(), msg->skLevel, true);
	}
	BeginSkillPostDelay(skid, msg->skLevel);
	m_pcBattle.CheckPushingSkill(skid, target);
	m_pcBattle.CheckSkillSpecialOption(skid, target, 0, 0);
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

bool CPC::IsEnableThirdJobSkillAttack(unsigned short in_SKID, CCharacter* in_Target)
{
	if (in_Target && in_Target->IsTarget(this, 0))
		return true;
	return false;
}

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
#include "PCThirdJobAsb6.inl"
#include "PCSkillHelpersAsb7.inl"
#include "PCRebellionAsb6.inl"
#include "PCDoramAsb7.inl"
#include "PCStarEmperorAsb7.inl"
#include "PCSoulReaperAsb7.inl"
#include "Skills/SK_MC_LOUD.h"
#include "Skills/SkillTypeInfoScriptAsb7.h"
#include "PCCommonSkillsAsb7.inl"

namespace
{
// OFFSET: 0x004B8EF6
// FUNCTION: fn_04558
void AB_CONVENIO_Operation::operator()(CActor* in_cpActor) const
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
