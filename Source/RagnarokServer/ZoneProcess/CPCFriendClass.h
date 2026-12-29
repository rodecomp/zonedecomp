// CPCFriendClass (CPCFriendClass.cpp, base build PDB): static helpers that reach into CPC. Partial: the skill handlers
// (KO_*, KG_*, OB_*) are PCUpperExtended_Kagerou_Oboro.cpp's and come with that unit.
#pragma once
#ifndef _WINSOCKAPI_
#include <winsock2.h>  // before windows.h, as PC.h does
#endif
#include "PACKET_ZC_PERSONAL_INFOMATION.h"
#include "AegisBuilds.h"
#include "Actor.h"
#include "MSG_TYPE.h"
#include "SKILLATTACK_MSG.h"

class CPC;
class CCharacter;
struct MSG_TYPE_SKILLDATA;
struct SKILLATTACK_MSG;

class CPCFriendClass
{
public:
	static bool IsWarpNPCAround(int in_xPos, int in_yPos, int in_Range, CMapRes* in_cpMapRes);  // name ours
public:
	static void HPRecoveryProhibitionSet(CPC* in_cpPlayer);
	static void HPRecoveryProhibitionReset(CPC* in_cpPlayer);
	static void SPRecoveryProhibitionSet(CPC* in_cpPlayer);
	static void SPRecoveryProhibitionReset(CPC* in_cpPlayer);
	static void SetPERSONAL_INFOMATION(CPC* in_cpPlayer, bool in_isPCBang, int in_PayType, int in_ConnectionArea,
		int in_ConnectionState, int in_EventNum, unsigned long in_ConnectionTime, short in_PremiumType,
		short in_PremiumType2, int in_MaxStoreCnt, int in_ExpFactor, int in_DeathFactor, int in_DropFactor,
		const PACKET_ZC_PERSONAL_INFOMATION::DETAIL_EXP_INFO& in_PCBang,
		const PACKET_ZC_PERSONAL_INFOMATION::DETAIL_EXP_INFO& in_Premium,
		const PACKET_ZC_PERSONAL_INFOMATION::DETAIL_EXP_INFO& in_Tplus);
	static CActor::SKILL_RETURN KO_YAMIKUMO(CPC* in_cpPlayer, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN KO_JYUMONJIKIRI(CPC* in_cpPlayer, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg);
	static CActor::SKILL_RETURN KO_SETSUDAN(CPC* in_cpPlayer, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg);
	static CActor::SKILL_RETURN KO_BAKURETSU(CPC* in_cpPlayer, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN KO_HAPPOKUNAI(CPC* in_cpPlayer, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN KO_MUCHANAGE(CPC* in_cpPlayer, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN KO_MAKIBISHI(CPC* in_cpPlayer, const MSG_TYPE_SKILLDATA& in_Data);
	static void KO_MAKIBISHI_OnTouched(CPC* in_cpPlayer, CCharacter* in_cpTarget, int in_SKLevel, unsigned long in_SkillAID,
		int in_xPos, int in_yPos);  // PCUpperExtended_Kagerou_Oboro.cpp
	static CActor::SKILL_RETURN KO_MEIKYOUSISUI(CPC* in_cpPlayer, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN KO_ZANZOU(CPC* in_cpPlayer, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN KO_HUUMARANKA(CPC* in_cpPlayer, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN KO_JYUSATSU(CPC* in_cpPlayer, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN KO_KAHU_ENTEN(CPC* in_cpPlayer, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN KO_HYOUHU_HUBUKI(CPC* in_cpPlayer, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN KO_KAZEHU_SEIRAN(CPC* in_cpPlayer, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN KO_DOHU_KOUKAI(CPC* in_cpPlayer, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN KO_KAIHOU(CPC* in_cpPlayer, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg);
	static CActor::SKILL_RETURN KO_ZENKAI(CPC* in_cpPlayer, const MSG_TYPE_SKILLDATA& in_Data);
	static void KO_ZENKAI_OnTouched(CPC* in_cpPlayer, CCharacter* in_cpTarget, unsigned long in_SkillAID);
	static CActor::SKILL_RETURN KO_KYOUGAKU(CPC* in_cpPlayer, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN KO_GENWAKU(CPC* in_cpPlayer, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN KO_IZAYOI(CPC* in_cpPlayer, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN KG_KAGEHUMI(CPC* in_cpPlayer, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN KG_KYOMU(CPC* in_cpPlayer, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN KG_KAGEMUSYA(CPC* in_cpPlayer, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN OB_ZANGETSU(CPC* in_cpPlayer, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN OB_OBOROGENSOU(CPC* in_cpPlayer, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN OB_AKAITSUKI(CPC* in_cpPlayer, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	// the Rebellion (PCRebellionAsb6.inc)
	static CActor::SKILL_RETURN RL_RICHS_COIN(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN RL_B_TRAP(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN RL_FLICKER(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN RL_E_CHAIN(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN RL_QD_SHOT(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN RL_FIREDANCE(CPC* in_cpPC , CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN RL_P_ALTER(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN RL_FALLEN_ANGEL(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data, int in_Dir);
	static CActor::SKILL_RETURN RL_R_TRIP(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN RL_D_TAIL(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN RL_FIRE_RAIN(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN RL_HEAT_BARREL(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN RL_MASS_SPIRAL(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN RL_BANISHING_BUSTER(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN RL_S_STORM(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN RL_C_MARKER(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static void Send_ZC_C_MARKERINFO(CPC* in_cpPC, CCharacter* in_cpTarget);
	static CActor::SKILL_RETURN RL_H_MINE(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN RL_AM_BLAST(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN RL_SLUGSHOT(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN RL_HAMMER_OF_GOD(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN RL_R_TRIP_PLUSATK(CPC* in_cpPC , const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg);
	static void RL_B_TRAP_OnTouched(CPC* in_cpPC, CCharacter* in_cpTarget, int in_Level);
	static void RL_FIRE_RAIN_OnTouched(CPC* in_cpPC, CCharacter* in_cpTarget, int in_Level);
	// the third jobs' second skill round and Eclage's cures (PCThirdJobAsb6.inc)
	static CActor::SKILL_RETURN GC_DARKCROW(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN GN_ILLUSIONDOPING(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SR_FLASHCOMBO(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN RA_UNLIMIT(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN RK_DRAGONBREATH_WATER(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN RK_LUXANIMA(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN NC_MAGMA_ERUPTION(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN WM_FRIGG_SONG(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SO_ELEMENTAL_SHIELD(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SC_ESCAPE(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN AB_OFFERTORIUM(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN WL_TELEKINESIS_INTENSE(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN LG_KINGS_GRACE(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN ALL_FULL_THROTTLE(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN GM_FORCE_TRANSFER(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN GM_WIDE_RESURRECTION(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN ECL_SNOWFLIP(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN ECL_PEONYMAMY(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN ECL_SADAGUI(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN ECL_SEQUOIADUST(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static void NC_MAGMA_ERUPTION_OnTouched(CPC* in_cpPC, unsigned long in_SkillAID, int in_xPos, int in_yPos,
		CCharacter* in_cpTarget, int in_Level);
	static void LuxAnimaApply(CPC* in_cpPC, CActor* in_cpActor, int in_Rune, int in_Time);
	static int IsPartyMember(CPC* in_cpPC, unsigned long in_AID);
	static int FlashComboStep(CPC* in_cpPC, unsigned long& in_TargetAID, int in_Step);  // may choose another target
	// the family's skills and others (PCCommonSkillsAsb7.inc)
	static CActor::SKILL_RETURN WE_CALLALLFAMILY(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN WE_ONEFOREVER(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN WE_CHEERUP(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN AB_VITUPERATUM(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN AB_CONVENIO(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	// the songs, dances and ensembles (PCSongsAsb7.inc)
	static CActor::SKILL_RETURN BA_APPLEIDUN(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN BA_ASSASSINCROSS(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN BA_DISSONANCE(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN BA_MUSICALSTRIKE(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN BA_PANGVOICE(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN BA_POEMBRAGI(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static int MO_FINGEROFFENSIVE(CPC* in_cpPC, unsigned long in_TargetAID, int in_Level, int in_HitCount);  // 0x4b8788
	static CActor::SKILL_RETURN BA_WHISTLE(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN BD_ADAPTATION(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN BD_DRUMBATTLEFIELD(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN BD_ETERNALCHAOS(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN BD_INTOABYSS(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN BD_LULLABY(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN BD_RICHMANKIM(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN BD_RINGNIBELUNGEN(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN BD_ROKISWEIL(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN BD_SIEGFRIED(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN CG_SPECIALSINGER(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN DC_DONTFORGETME(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN DC_FORTUNEKISS(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN DC_HUMMING(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN DC_SERVICEFORYOU(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN DC_THROWARROW(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN DC_UGLYDANCE(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN DC_WINKCHARM(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	// the older skills that ASB7 does another way (PCCommonSkillsAsb7.inc)
	static CActor::SKILL_RETURN RG_BACKSTAP(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN KN_BOWLINGBASH(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN GS_TRACKING(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN GS_RAPIDSHOWER(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN GS_DUST(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN GS_FULLBUSTER(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN GS_PIERCINGSHOT(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN GS_SPREADATTACK(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN GS_MADNESSCANCEL(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN GS_MAGICALBULLET(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN GS_GROUNDDRIFT(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static void GS_GROUNDDRIFT_OnTouched(int in_xPos, int in_yPos, CPC* in_cpPC, unsigned long in_SkillAID, int in_Level, int in_Unit);
	static void HW_GRAVITATION(CPC* in_cpPC, int in_xPos, int in_yPos, int in_Level, int in_Hits);
	static CActor::SKILL_RETURN MO_BLADESTOP(CPC* in_cpPC, const MSG_TYPE4_FIVEDWORD& in_Data);
	// the Soul Reaper (PCSoulReaperAsb7.inc)
	static CActor::SKILL_RETURN SP_SOULFAIRY(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SP_SOULFALCON(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SP_SOULGOLEM(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SP_SOULSHADOW(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SP_CURSEEXPLOSION(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SP_KAUTE(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SP_SHA(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SP_SPA(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SP_SWHOO(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SP_SOULCOLLECT(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SP_SOULCURSE(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SP_SOULDIVISION(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SP_SOULEXPLOSION(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SP_SOULREAPER(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SP_SOULREVOLVE(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SP_SOULUNITY(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	// the Star Emperor (PCStarEmperorAsb7.inc)
	static CActor::SKILL_RETURN SJ_LIGHTOFMOON(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SJ_LIGHTOFSTAR(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SJ_LIGHTOFSUN(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SJ_LUNARSTANCE(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SJ_UNIVERSESTANCE(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SJ_SUNSTANCE(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SJ_STARSTANCE(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SJ_FULLMOONKICK(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SJ_NEWMOONKICK(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SJ_FLASHKICK(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SJ_FALLINGSTAR(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SJ_FALLINGSTAR_ATK(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SJ_FALLINGSTAR_ATK2(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SJ_PROMINENCEKICK(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SJ_SOLARBURST(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SJ_STAREMPEROR(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SJ_NOVAEXPLOSING(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SJ_GRAVITYCONTROL(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SJ_BOOKOFDIMENSION(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SJ_BOOKOFCREATINGSTAR(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static void SJ_BOOKOFCREATINGSTAR_OnTouched(CPC* in_cpPC, CCharacter* in_cpTarget, int in_Level, unsigned long in_SkillAID,
		int in_xPos, int in_yPos);
	static CActor::SKILL_RETURN SJ_DOCUMENT(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	// the Doram (PCDoramAsb7.inc)
	static CActor::SKILL_RETURN SU_BITE(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SU_SCRATCH(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SU_SV_STEMSPEAR(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SU_PICKYPECK(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SU_SCAROFTAROU(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SU_LUNATICCARROTBEAT(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SU_SVG_SPIRIT(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SU_CN_POWDERING(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static void SU_CN_POWDERING_OnTouched(CPC* in_cpPC, CCharacter* in_cpTarget, unsigned long in_SkillAID, int in_Level);
	static CActor::SKILL_RETURN SU_CN_METEOR(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static void SU_CN_METEOR_OnTouched(CPC* in_cpPC, CCharacter* in_cpTarget, unsigned long in_SkillAID, int in_Level, int in_xPos,
		int in_yPos, bool in_bCurse);
	static CActor::SKILL_RETURN SU_NYANGGRASS(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static void SU_NYANGGRASS_OnTouched(CPC* in_cpPC, CCharacter* in_cpTarget);
	static CActor::SKILL_RETURN SU_SV_ROOTTWIST(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SU_HIDE(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SU_STOOP(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SU_LOPE(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SU_ARCLOUSEDASH(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SU_GROOMING(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SU_PURRING(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SU_HISS(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SU_MEOWMEOW(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SU_CHATTERING(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SU_POWEROFFLOCK(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SU_BUNCHOFSHRIMP(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SU_FRESHSHRIMP(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SU_SHRIMPARTY(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SU_TUNABELLY(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static CActor::SKILL_RETURN SU_TUNAPARTY(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data);
	static bool CheckNPCAround(CPC* in_cpPlayer);
	static bool CheckNPCAround(int in_xPos, int in_yPos, CMapRes* in_cpMapRes, int in_Range);
	CPCFriendClass(const CPCFriendClass&);
private:
	CPCFriendClass();
	virtual ~CPCFriendClass();
};
