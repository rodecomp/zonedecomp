// CScriptCompiler::InitEnum (base build: ScriptCompilerEnum.obj): writes the script enum file, one list per kind of
// enum (events, handicap states, properties, ... languages), each a comment line, its first value and its names.
#include <stdio.h>
#include <stdarg.h>
#include <string>
#include <utility>
#include "ScriptCompiler.h"

namespace
{

// OFFSET: 0x006B1EF1
// FUNCTION: fn_17229
void OutputEnum(FILE* fp, const char* str)
{
	fprintf_s(fp, "%s\n", str);
}

// OFFSET: 0x006B1F09
// FUNCTION: fn_17230
void OutputEnumFormat(FILE* fp, const char* format, ...)
{
	char buf[100] = {0};
	va_list args;
	va_start(args, format);
	_vsnprintf(buf, sizeof buf, format, args);
	va_end(args);
	fprintf_s(fp, "%s\n", buf);
}

// OFFSET: 0x006B2D3F
// FUNCTION: fn_17237
std::pair<bool, std::string> OutputEnum_Event(FILE* fp)
{
	OutputEnum(fp, ";");
	OutputEnum(fp, "; script event list");
	OutputEnum(fp, "# 1");
	OutputEnum(fp, "\tOnStartHolding:");
	OutputEnum(fp, "\tOnStartEquip:");
	OutputEnum(fp, "\tOnFinishHolding:");
	OutputEnum(fp, "\tOnFinishEquip:");
	OutputEnum(fp, "\tOnUseItem:");
	OutputEnum(fp, "\tOnAttacked:");
	OutputEnum(fp, "\tOnConsume:");
	OutputEnum(fp, "\tOnAttack:");
	OutputEnum(fp, "\tOnActiveWeapon:");
	OutputEnum(fp, "\tOnDeactiveWeapon:");
	OutputEnum(fp, "\tOnActiveMWeapon:");
	OutputEnum(fp, "\tOnDeactiveMWeapon:");
	OutputEnum(fp, "\tOnActiveArmor:");
	OutputEnum(fp, "\tOnDeactiveArmor:");
	OutputEnum(fp, "\tOnActiveMArmor:");
	OutputEnum(fp, "\tOnDeactiveMArmor:");
	OutputEnum(fp, "\tOnActiveSkill:");
	OutputEnum(fp, "\tOnDeactiveSkill:");
	OutputEnum(fp, "# 19");
	OutputEnum(fp, "\tOnStartPretendEquip:");
	OutputEnum(fp, "\tOnFinishPretendEquip:");
	return std::make_pair(true, "good");
}

// OFFSET: 0x006B318E
// FUNCTION: fn_17239
std::pair<bool, std::string> OutputEnum_HadicapState(FILE* fp)
{
	OutputEnum(fp, ";");
	OutputEnum(fp, "; handicapstate list");
	OutputEnum(fp, "# 1");
	OutputEnum(fp, "\tBODYStoneCurse");
	OutputEnum(fp, "\tBODYFreezing");
	OutputEnum(fp, "\tBODYStun");
	OutputEnum(fp, "\tBODYSleep");
	OutputEnum(fp, "\tBODYUndead");
	OutputEnum(fp, "\tHEALTHPoison");
	OutputEnum(fp, "\tHEALTHCurse");
	OutputEnum(fp, "\tHEALTHSilence");
	OutputEnum(fp, "\tHEALTHConfusion");
	OutputEnum(fp, "\tHEALTHBlind");
	OutputEnum(fp, "\tHEALTHHeavyPoison");
	OutputEnum(fp, "\tHEALTHBlooding");
	OutputEnum(fp, "\tEFFECTEndure");
	OutputEnum(fp, "\tEFFECTHaste");
	OutputEnum(fp, "\tEFFECTHasteAttack");
	OutputEnum(fp, "\tEFFECTSlowPotion");
	OutputEnum(fp, "\tEFFECTHastePotion");
	OutputEnum(fp, "\tEFFECTSanta");
	OutputEnum(fp, "\tEFFECTAngelus");
	OutputEnum(fp, "\tEFFECTPushcart");
	OutputEnum(fp, "\tEFFECTConcentrate");
	OutputEnum(fp, "\tEFFECTHide");
	OutputEnum(fp, "\tEFFECTWedding");
	OutputEnum(fp, "\tEFFECTPlusAttackPower");
	OutputEnum(fp, "\tEFFECTPlusMagicPower");
	OutputEnum(fp, "\tEFFECTClairvoyance");
	OutputEnum(fp, "\tEFFECTHasteHorse");
	OutputEnum(fp, "\tEFFECTSummer");
	OutputEnum(fp, "\tHEALTHFear");
	OutputEnum(fp, "\tBODYBurnning");
	OutputEnum(fp, "\tBODYImprison");
	OutputEnum(fp, "\tHANDICAPSTATE_DEEPSLEEP");
	OutputEnum(fp, "\tHANDICAPSTATE_FROSTMISTY");
	OutputEnum(fp, "\tHANDICAPSTATE_COLD");
	OutputEnum(fp, "\tHANDICAPSTATE_NORECOVER");
	OutputEnum(fp, "\tEFFECTHasteAttack_Cash");
	OutputEnum(fp, "# 37");
	OutputEnum(fp, "\tHANDICAPSTATE_ICEEXPLO");
	OutputEnum(fp, "# 38");
	OutputEnum(fp, "\tEFFECTHanbok");
	OutputEnum(fp, "# 39");
	OutputEnum(fp, "\tHANDICAPSTATE_NEW_POISON");
	OutputEnum(fp, ";");
	OutputEnum(fp, "#0");
	OutputEnum(fp, "\tBADSTATE_EFST_MLEATK");
	OutputEnum(fp, "\tBADSTATE_EFST_MLEATKED");
	OutputEnum(fp, "\tBADSTATE_EFST_MATK");
	OutputEnum(fp, "\tBADSTATE_EFST_MATKED");
	OutputEnum(fp, "\tBADSTATE_EFST_ARROWATK");
	OutputEnum(fp, ";");
	OutputEnum(fp, ";DRESS_UP");
	OutputEnum(fp, "# 1");
	OutputEnum(fp, "\tSUMMER_EVENT2");
	return std::make_pair(true, "good");
}

// OFFSET: 0x006B388D
// FUNCTION: fn_17245
std::pair<bool, std::string> OutputEnum_Property(FILE* fp)
{
	OutputEnum(fp, ";");
	OutputEnum(fp, "; property list");
	OutputEnum(fp, "# 0");
	OutputEnum(fp, "\tPROPERTY_Nothing");
	OutputEnum(fp, "\tPROPERTY_Water");
	OutputEnum(fp, "\tPROPERTY_Ground");
	OutputEnum(fp, "\tPROPERTY_Fire");
	OutputEnum(fp, "\tPROPERTY_Wind");
	OutputEnum(fp, "\tPROPERTY_Poison");
	OutputEnum(fp, "\tPROPERTY_Saint");
	OutputEnum(fp, "\tPROPERTY_Darkness");
	OutputEnum(fp, "\tPROPERTY_Telekinesis");
	OutputEnum(fp, "\tPROPERTY_Undead");
	OutputEnum(fp, "\tPROPERTY_All");
	return std::make_pair(true, "good");
}

// OFFSET: 0x006B3A6C
// FUNCTION: fn_17247
std::pair<bool, std::string> OutputEnum_Scale(FILE* fp)
{
	OutputEnum(fp, ";");
	OutputEnum(fp, "; scale list");
	OutputEnum(fp, "# 0");
	OutputEnum(fp, "\tSmall");
	OutputEnum(fp, "\tMedium");
	OutputEnum(fp, "\tLarge");
	return std::make_pair(true, "good");
}

// OFFSET: 0x006B396B
// FUNCTION: fn_17246
std::pair<bool, std::string> OutputEnum_Race(FILE* fp)
{
	OutputEnum(fp, ";");
	OutputEnum(fp, "; race list");
	OutputEnum(fp, "# 0");
	OutputEnum(fp, "\tRACE_Nothing");
	OutputEnum(fp, "\tRACE_Undead");
	OutputEnum(fp, "\tRACE_Animal");
	OutputEnum(fp, "\tRACE_Plant");
	OutputEnum(fp, "\tRACE_Insect");
	OutputEnum(fp, "\tRACE_Fish");
	OutputEnum(fp, "\tRACE_Demon");
	OutputEnum(fp, "\tRACE_Human");
	OutputEnum(fp, "\tRACE_Angel");
	OutputEnum(fp, "\tRACE_Dragon");
	OutputEnum(fp, "\tRACE_HumanPlayer");
	OutputEnum(fp, "\tRACE_DoramPlayer");
	OutputEnum(fp, "# 9999");
	OutputEnum(fp, "\tRACE_All");
	return std::make_pair(true, "good");
}

// OFFSET: 0x006B380A
// FUNCTION: fn_17244
std::pair<bool, std::string> OutputEnum_Object(FILE* fp)
{
	OutputEnum(fp, ";");
	OutputEnum(fp, "; object list");
	OutputEnum(fp, "# 0");
	OutputEnum(fp, "\tUser");
	OutputEnum(fp, "\tTarget");
	OutputEnum(fp, "\tGround");
	return std::make_pair(true, "good");
}

// OFFSET: 0x006B2120
// FUNCTION: fn_17232
std::pair<bool, std::string> OutputEnum_Class(FILE* fp)
{
	OutputEnum(fp, ";");
	OutputEnum(fp, "; class list");
	OutputEnum(fp, "# 0");
	OutputEnum(fp, "\tCLASS_Normal");
	OutputEnum(fp, "\tCLASS_Boss");
	OutputEnum(fp, "\tCLASS_Guardian");
	return std::make_pair(true, "good");
}

// OFFSET: 0x006B35DA
// FUNCTION: fn_17242
std::pair<bool, std::string> OutputEnum_Location(FILE* fp)
{
	OutputEnum(fp, ";");
	OutputEnum(fp, "; location list");
	OutputEnum(fp, "# 1");
	OutputEnum(fp, "\tLOCATION_HEAD");
	OutputEnum(fp, "\tLOCATION_BODY");
	OutputEnum(fp, "\tLOCATION_LARM");
	OutputEnum(fp, "\tLOCATION_RARM");
	OutputEnum(fp, "\tLOCATION_ROBE");
	OutputEnum(fp, "\tLOCATION_SHOES");
	OutputEnum(fp, "\tLOCATION_ACCESSORY1");
	OutputEnum(fp, "\tLOCATION_ACCESSORY2");
	OutputEnum(fp, "# 10");
	OutputEnum(fp, "\tLOCATION_HEAD2");
	OutputEnum(fp, "\tLOCATION_HEAD3");
	OutputEnum(fp, "# 20");
	OutputEnum(fp, "\tLOCATION_COSTUME_HEAD2");
	OutputEnum(fp, "\tLOCATION_COSTUME_HEAD3");
	OutputEnum(fp, "\tLOCATION_COSTUME_HEAD");
	OutputEnum(fp, "\tLOCATION_COSTUME_ROBE");
	OutputEnum(fp, "#30");
	OutputEnum(fp, "\t LOCATION_ARMOR_SHADOW");
	OutputEnum(fp, "\t LOCATION_WEAPON_SHADOW");
	OutputEnum(fp, "\t LOCATION_SHIELD_SHADOW");
	OutputEnum(fp, "\t LOCATION_SHOES_SHADOW");
	OutputEnum(fp, "\t LOCATION_R_ACCESSORY_SHADOW");
	OutputEnum(fp, "\t LOCATION_L_ACCESSORY_SHADOW");
	OutputEnum(fp, "#9999");
	OutputEnum(fp, "\tLOCATION_CARD");
	return std::make_pair(true, "good");
}

// OFFSET: 0x006B221B
// FUNCTION: fn_17234
std::pair<bool, std::string> OutputEnum_Effect(FILE* fp)
{
	OutputEnum(fp, ";");
	OutputEnum(fp, "; effect list");
	OutputEnum(fp, "# 53");
	OutputEnum(fp, "\tREFINING_SUCCESS_EFFECT");
	OutputEnum(fp, "\tREFINING_FAIL_EFFECT");
	OutputEnum(fp, "# 58");
	OutputEnum(fp, "\tJOBLEVELUP_EFFECT");
	OutputEnum(fp, "# 305");
	OutputEnum(fp, "\tMAKEITEM_AM_SUCCESS_EFFECT");
	OutputEnum(fp, "\tMAKEITEM_AM_FAIL_EFFECT");
	OutputEnum(fp, "# 371");
	OutputEnum(fp, "\tLEVELUP_EFFECT");
	OutputEnum(fp, "\tGAME_OVER_EFFECT");
	OutputEnum(fp, "# 0");
	OutputEnum(fp, "\tEF_HIT1, EF_HIT2, EF_HIT3, EF_HIT4, EF_HIT5, EF_HIT6, EF_ENTRY, EF_EXIT, EF_WARP, EF_ENHANCE, EF_COIN,");
	OutputEnum(fp, "\tEF_ENDURE,");
	OutputEnum(fp, "\tEF_BEGINSPELL,");
	OutputEnum(fp, "\tEF_GLASSWALL,");
	OutputEnum(fp, "\tEF_HEALSP,");
	OutputEnum(fp, "\tEF_SOULSTRIKE,");
	OutputEnum(fp, "\tEF_BASH,");
	OutputEnum(fp, "\tEF_MAGNUMBREAK,");
	OutputEnum(fp, "\tEF_STEAL,");
	OutputEnum(fp, "\tEF_HIDING,");
	OutputEnum(fp, "\tEF_PATTACK,");
	OutputEnum(fp, "\tEF_DETOXICATION,");
	OutputEnum(fp, "\tEF_SIGHT,");
	OutputEnum(fp, "\tEF_STONECURSE,");
	OutputEnum(fp, "\tEF_FIREBALL,");
	OutputEnum(fp, "\tEF_FIREWALL,");
	OutputEnum(fp, "\tEF_ICEARROW,");
	OutputEnum(fp, "\tEF_FROSTDIVER,");
	OutputEnum(fp, "\tEF_FROSTDIVER2,");
	OutputEnum(fp, "\tEF_LIGHTBOLT,");
	OutputEnum(fp, "\tEF_THUNDERSTORM,");
	OutputEnum(fp, "\tEF_FIREARROW,");
	OutputEnum(fp, "\tEF_NAPALMBEAT,");
	OutputEnum(fp, "\tEF_RUWACH,");
	OutputEnum(fp, "\tEF_TELEPORTATION,");
	OutputEnum(fp, "\tEF_READYPORTAL,");
	OutputEnum(fp, "\tEF_PORTAL,");
	OutputEnum(fp, "\tEF_INCAGILITY,");
	OutputEnum(fp, "\tEF_DECAGILITY,");
	OutputEnum(fp, "\tEF_AQUA,");
	OutputEnum(fp, "\tEF_SIGNUM,");
	OutputEnum(fp, "\tEF_ANGELUS,");
	OutputEnum(fp, "\tEF_BLESSING,");
	OutputEnum(fp, "\tEF_INCAGIDEX,");
	OutputEnum(fp, "\tEF_SMOKE, EF_FIREFLY, EF_SANDWIND,");
	OutputEnum(fp, "\tEF_TORCH, EF_SPRAYPOND,");
	OutputEnum(fp, "\tEF_FIREHIT, EF_FIRESPLASHHIT, ");
	OutputEnum(fp, "\tEF_COLDHIT,\tEF_WINDHIT, EF_POISONHIT,");
	OutputEnum(fp, "\tEF_BEGINSPELL2, EF_BEGINSPELL3, EF_BEGINSPELL4,");
	OutputEnum(fp, "\tEF_BEGINSPELL5, EF_BEGINSPELL6, EF_BEGINSPELL7,");
	OutputEnum(fp, "\tEF_LOCKON,");
	OutputEnum(fp, "\tEF_WARPZONE,");
	OutputEnum(fp, "\tEF_SIGHTRASHER, EF_BARRIER, EF_ARROWSHOT,");
	OutputEnum(fp, "\tEF_INVENOM, EF_CURE, EF_PROVOKE, EF_MVP,");
	OutputEnum(fp, "\tEF_SKIDTRAP, EF_BRANDISHSPEAR, EF_CONE,");
	OutputEnum(fp, "\tEF_SPHERE, EF_BOWLINGBASH, EF_ICEWALL, EF_GLORIA,");
	OutputEnum(fp, "\tEF_MAGNIFICAT, EF_RESURRECTION, EF_RECOVERY,");
	OutputEnum(fp, "\tEF_EARTHSPIKE, EF_SPEARBMR, EF_PIERCE, EF_TURNUNDEAD,");
	OutputEnum(fp, "\tEF_SANCTUARY, EF_IMPOSITIO, EF_LEXAETERNA, EF_ASPERSIO,");
	OutputEnum(fp, "\tEF_LEXDIVINA, EF_SUFFRAGIUM, EF_STORMGUST,");
	OutputEnum(fp, "\tEF_LORD, EF_BENEDICTIO, EF_METEORSTORM, EF_YUFITEL,");
	OutputEnum(fp, "\tEF_YUFITELHIT, EF_QUAGMIRE, EF_FIREPILLAR,");
	OutputEnum(fp, "\tEF_FIREPILLARBOMB, EF_HASTEUP, EF_FLASHER,");
	OutputEnum(fp, "\tEF_REMOVETRAP, EF_REPAIRWEAPON, EF_CRASHEARTH,");
	OutputEnum(fp, "\tEF_PERFECTION, EF_MAXPOWER, EF_BLASTMINE, EF_BLASTMINEBOMB,");
	OutputEnum(fp, "\tEF_CLAYMORE, EF_FREEZING, EF_BUBBLE, EF_GASPUSH,");
	OutputEnum(fp, "\tEF_SPRINGTRAP, EF_KYRIE, EF_MAGNUS, EF_BOTTOM,");
	OutputEnum(fp, "\tEF_BLITZBEAT, EF_WATERBALL, EF_WATERBALL2, EF_FIREIVY,");
	OutputEnum(fp, "\tEF_DETECTING, EF_CLOAKING, EF_SONICBLOW, EF_SONICBLOWHIT,");
	OutputEnum(fp, "\tEF_GRIMTOOTH, EF_VENOMDUST,\tEF_ENCHANTPOISON,");
	OutputEnum(fp, "\tEF_POISONREACT, EF_POISONREACT2, EF_OVERTHRUST,");
	OutputEnum(fp, "\tEF_SPLASHER, EF_TWOHANDQUICKEN, EF_AUTOCOUNTER,");
	OutputEnum(fp, "\tEF_GRIMTOOTHATK, EF_FREEZE, EF_FREEZED, EF_ICECRASH,");
	OutputEnum(fp, "\tEF_SLOWPOISON,\tEF_BOTTOM2, EF_FIREPILLARON, EF_SANDMAN,");
	OutputEnum(fp, "\tEF_REVIVE, EF_PNEUMA, EF_HEAVENSDRIVE, EF_SONICBLOW2,");
	OutputEnum(fp, "\tEF_BRANDISH2, EF_SHOCKWAVE, EF_SHOCKWAVEHIT,");
	OutputEnum(fp, "\tEF_EARTHHIT, EF_PIERCESELF, EF_BOWLINGSELF,");
	OutputEnum(fp, "\tEF_SPEARSTABSELF, EF_SPEARBMRSELF, EF_HOLYHIT,");
	OutputEnum(fp, "\tEF_CONCENTRATION, EF_REFINEOK, EF_REFINEFAIL,");
	OutputEnum(fp, "\tEF_JOBCHANGE, EF_LVUP, EF_JOBLVUP, EF_TOPRANK,");
	OutputEnum(fp, "\tEF_PARTY,");
	OutputEnum(fp, "\tEF_RAIN, EF_SNOW, EF_SAKURA,");
	OutputEnum(fp, "\tEF_STATUS_STATE, EF_BANJJAKII,");
	OutputEnum(fp, "\tEF_MAKEBLUR,");
	OutputEnum(fp, "\tEF_TAMINGSUCCESS, EF_TAMINGFAILED,");
	OutputEnum(fp, "\tEF_ENERGYCOAT, EF_CARTREVOLUTION,");
	OutputEnum(fp, "\tEF_VENOMDUST2,");
	OutputEnum(fp, "\tEF_CHANGEDARK, EF_CHANGEFIRE, EF_CHANGECOLD,");
	OutputEnum(fp, "\tEF_CHANGEWIND, EF_CHANGEFLAME, EF_CHANGEEARTH, EF_CHAINGEHOLY,");
	OutputEnum(fp, "\tEF_CHANGEPOISON, EF_HITDARK, EF_MENTALBREAK, EF_MAGICALATTHIT,");
	OutputEnum(fp, "\tEF_SUI_EXPLOSION , EF_DARKATTACK,");
	OutputEnum(fp, "\tEF_SUICIDE, EF_COMBOATTACK1, EF_COMBOATTACK2, EF_COMBOATTACK3,");
	OutputEnum(fp, "\tEF_COMBOATTACK4, EF_COMBOATTACK5, EF_GUIDEDATTACK,");
	OutputEnum(fp, "\tEF_POISONATTACK,EF_SILENCEATTACK, EF_STUNATTACK,");
	OutputEnum(fp, "\tEF_PETRIFYATTACK, EF_CURSEATTACK, EF_SLEEPATTACK, EF_TELEKHIT,");
	OutputEnum(fp, "\tEF_PONG,");
	OutputEnum(fp, "\tEF_LEVEL99, EF_LEVEL99_2, EF_LEVEL99_3, EF_GUMGANG,");
	OutputEnum(fp, "\tEF_POTION1, EF_POTION2, EF_POTION3, EF_POTION4, EF_POTION5,");
	OutputEnum(fp, "\tEF_POTION6, EF_POTION7, EF_POTION8,");
	OutputEnum(fp, "\tEF_DARKBREATH, EF_DEFFENDER, EF_KEEPING, EF_SUMMONSLAVE,");
	OutputEnum(fp, "\tEF_BLOODDRAIN, EF_ENERGYDRAIN,");
	OutputEnum(fp, "\tEF_POTION_CON, EF_POTION_,");
	OutputEnum(fp, "\tEF_POTION_BERSERK, EF_POTIONPILLAR,");
	OutputEnum(fp, "\tEF_DEFENDER, EF_SAINTCASTING, EF_WIND, EF_VOLCANO, EF_GRANDCROSS, EF_INTIMIDATE,");
	OutputEnum(fp, "\tEF_CHOOKGI,");
	OutputEnum(fp, "\tEF_CLOUD, EF_CLOUD2, EF_MAPPILLAR,");
	OutputEnum(fp, "\tEF_LINELINK, EF_CLOUD3,");
	OutputEnum(fp, "\tEF_SPELLBREAKER, EF_DISPELL,");
	OutputEnum(fp, "\tEF_DELUGE, EF_VIOLENTGALE, EF_LANDPROTECTOR,");
	OutputEnum(fp, "\tEF_BOTTOM_VO, EF_BOTTOM_DE, EF_BOTTOM_VI, EF_BOTTOM_LA,");
	OutputEnum(fp, "\tEF_FASTMOVE,");
	OutputEnum(fp, "\tEF_MAGICROD, EF_HOLYCROSS, EF_SHIELDCHARGE,");
	OutputEnum(fp, "\tEF_MAPPILLAR2,");
	OutputEnum(fp, "\tEF_PROVIDENCE, EF_SHIELDBOOMERANG, EF_SPEARQUICKEN, EF_DEVOTION, EF_REFLECTSHIELD ,");
	OutputEnum(fp, "\tEF_ABSORBSPIRITS, EF_STEELBODY,");
	OutputEnum(fp, "\tEF_FLAMELAUNCHER, EF_FROSTWEAPON, EF_LIGHTNINGLOADER, EF_SEISMICWEAPON,");
	OutputEnum(fp, "\tEF_MAPPILLAR3,EF_MAPPILLAR4,");
	OutputEnum(fp, "\tEF_GUMGANG2, EF_TEIHIT1,EF_GUMGANG3, EF_TEIHIT2, EF_TANJI, EF_TEIHIT1X,");
	OutputEnum(fp, "\tEF_CHIMTO, EF_STEALCOIN,");
	OutputEnum(fp, "\tEF_STRIPWEAPON,EF_STRIPSHIELD,EF_STRIPARMOR,EF_STRIPHELM,EF_CHAINCOMBO, EF_RG_COIN,");
	OutputEnum(fp, "\tEF_BACKSTAP, EF_TEIHIT3,");
	OutputEnum(fp, "\tEF_BOTTOM_DISSONANCE,EF_BOTTOM_LULLABY,EF_BOTTOM_RICHMANKIM,EF_BOTTOM_ETERNALCHAOS,");
	OutputEnum(fp, "\tEF_BOTTOM_DRUMBATTLEFIELD,EF_BOTTOM_RINGNIBELUNGEN,EF_BOTTOM_ROKISWEIL,EF_BOTTOM_INTOABYSS,");
	OutputEnum(fp, "\tEF_BOTTOM_SIEGFRIED,EF_BOTTOM_WHISTLE,EF_BOTTOM_ASSASSINCROSS,EF_BOTTOM_POEMBRAGI,");
	OutputEnum(fp, "\tEF_BOTTOM_APPLEIDUN,EF_BOTTOM_UGLYDANCE,EF_BOTTOM_HUMMING,EF_BOTTOM_DONTFORGETME,");
	OutputEnum(fp, "\tEF_BOTTOM_FORTUNEKISS,EF_BOTTOM_SERVICEFORYOU,");
	OutputEnum(fp, "\tEF_TALK_FROSTJOKE, EF_TALK_SCREAM ,");
	OutputEnum(fp, "\tEF_POKJUK, EF_THROWITEM, EF_THROWITEM2, EF_CHEMICALPROTECTION,");
	OutputEnum(fp, "\tEF_POKJUK_SOUND, EF_DEMONSTRATION,");
	OutputEnum(fp, "\tEF_CHEMICAL2, EF_TELEPORTATION2,");
	OutputEnum(fp, "\tEF_PHARMACY_OK, EF_PHARMACY_FAIL,");
	OutputEnum(fp, "\tEF_FORESTLIGHT, EF_THROWITEM3,");
	OutputEnum(fp, "\tEF_FIRSTAID,");
	OutputEnum(fp, "\tEF_SPRINKLESAND, EF_LOUD,");
	OutputEnum(fp, "\tEF_HEAL, EF_HEAL2, EF_EXIT2, EF_GLASSWALL2,");
	OutputEnum(fp, "\tEF_READYPORTAL2,");
	OutputEnum(fp, "\tEF_PORTAL2,");
	OutputEnum(fp, "\tEF_BOTTOM_MAG, EF_BOTTOM_SANC,");
	OutputEnum(fp, "\tEF_HEAL3, EF_WARPZONE2,");
	OutputEnum(fp, "\tEF_FORESTLIGHT2,EF_FORESTLIGHT3,EF_FORESTLIGHT4,");
	OutputEnum(fp, "\tEF_HEAL4, EF_FOOT, EF_FOOT2, EF_BEGINASURA, EF_TRIPLEATTACK,");
	OutputEnum(fp, "\tEF_HITLINE, EF_HPTIME, EF_SPTIME, EF_MAPLE,");
	OutputEnum(fp, "\tEF_BLIND,EF_POISON, EF_GUARD, EF_JOBLVUP50, EF_ANGEL2,");
	OutputEnum(fp, "\tEF_MAGNUM2, EF_CALLZONE, EF_PORTAL3, EF_COUPLECASTING, EF_HEARTCASTING,");
	OutputEnum(fp, "\tEF_ENTRY2, EF_SAINTWING, EF_SPHEREWIND, EF_COLORPAPER, EF_LIGHTSPHERE,");
	OutputEnum(fp, "\tEF_WATERFALL, EF_WATERFALL_90, EF_WATERFALL_SMALL, EF_WATERFALL_SMALL_90,");
	OutputEnum(fp, "\tEF_WATERFALL_T2, EF_WATERFALL_T2_90, EF_WATERFALL_SMALL_T2, EF_WATERFALL_SMALL_T2_90,");
	OutputEnum(fp, "\tEF_MINI_TETRIS, EF_GHOST, EF_BAT, EF_BAT2,");
	OutputEnum(fp, "\tEF_SOULBREAKER, EF_LEVEL99_4, EF_VALLENTINE, EF_VALLENTINE2, EF_PRESSURE,");
	OutputEnum(fp, "\tEF_BASH3D, EF_AURABLADE, EF_REDBODY, EF_LKCONCENTRATION, EF_BOTTOM_GOSPEL,");
	OutputEnum(fp, "\tEF_ANGEL, EF_DEVIL, EF_DRAGONSMOKE,");
	OutputEnum(fp, "\tEF_BOTTOM_BASILICA, EF_ASSUMPTIO, EF_HITLINE2, EF_BASH3D2,");
	OutputEnum(fp, "# 1021");
	OutputEnum(fp, "\tEF_DUSTSTORM,");
	OutputEnum(fp, "# 1038");
	OutputEnum(fp, "\tEF_COLORPAPER2,");
	OutputEnum(fp, "# 1039");
	OutputEnum(fp, "EF_EVILS_PAW");
	OutputEnum(fp, "EF_GC_DARKCROW");
	OutputEnum(fp, "EF_RK_DRAGONBREATH_WATER");
	OutputEnum(fp, "EF_ALL_FULL_THROTTLE");
	OutputEnum(fp, "EF_SR_FLASHCOMBO");
	OutputEnum(fp, "EF_RK_LUXANIMA");
	OutputEnum(fp, "EF_CLOUD10");
	OutputEnum(fp, "EF_SO_ELEMENTAL_SHIELD");
	OutputEnum(fp, "EF_AB_OFFERTORIUM");
	OutputEnum(fp, "EF_WL_TELEKINESIS_INTENSE");
	OutputEnum(fp, "EF_GN_ILLUSIONDOPING");
	OutputEnum(fp, "EF_NC_MAGMA_ERUPTION");
	OutputEnum(fp, "EF_LG_KINGS_GRACE");
	OutputEnum(fp, "EF_BLOODDRAIN2");
	OutputEnum(fp, "EF_NPC_WIDEWEB");
	OutputEnum(fp, "EF_NPC_BURNT");
	OutputEnum(fp, "EF_NPC_CHILL");
	OutputEnum(fp, "EF_RA_UNLIMIT");
	OutputEnum(fp, "EF_AB_OFFERTORIUM_RING");
	OutputEnum(fp, "EF_SC_ESCAPE");
	OutputEnum(fp, "EF_WM_FRIGG_SONG");
	OutputEnum(fp, "EF_FLICKER");
	OutputEnum(fp, "EF_C_MAKER");
	OutputEnum(fp, "EF_HAMMER_OF_GOD");
	OutputEnum(fp, "EF_MASS_SPIRAL");
	OutputEnum(fp, "EF_FIRE_RAIN");
	OutputEnum(fp, "EF_WHITEBODY");
	OutputEnum(fp, "EF_BANISHING_BUSTER");
	OutputEnum(fp, "EF_SLUGSHOT");
	OutputEnum(fp, "EF_D_TAIL");
	OutputEnum(fp, "EF_BIND_TRAP1");
	OutputEnum(fp, "EF_BIND_TRAP2");
	OutputEnum(fp, "EF_BIND_TRAP3");
	OutputEnum(fp, "EF_JUMPBODY1");
	OutputEnum(fp, "EF_ANIMATED_EMITTER");
	OutputEnum(fp, "EF_RL_EXPLOSION");
	OutputEnum(fp, "EF_C_MAKER_1");
	OutputEnum(fp, "EF_QD_SHOT");
	OutputEnum(fp, "EF_P_ALTER");
	OutputEnum(fp, "EF_S_STORM");
	OutputEnum(fp, "EF_MUSIC_HAT");
	return std::make_pair(true, "good");
}

// OFFSET: 0x006B343F
// FUNCTION: fn_17240
std::pair<bool, std::string> OutputEnum_ItemGroup(FILE* fp)
{
	OutputEnum(fp, ";");
	OutputEnum(fp, "; item group list");
	OutputEnum(fp, "# 1");
	OutputEnum(fp, "\tITMGROUP_ORE");
	OutputEnum(fp, "\tITMGROUP_GEM");
	OutputEnum(fp, "\tITMGROUP_HEAL");
	OutputEnum(fp, "\tITMGROUP_FOOD");
	return std::make_pair(true, "good");
}

// OFFSET: 0x006B34CD
// FUNCTION: fn_17241
std::pair<bool, std::string> OutputEnum_Job(FILE* fp)
{
	OutputEnum(fp, ";");
	OutputEnum(fp, "; job list");
	OutputEnum(fp, "# 6000");
	OutputEnum(fp, "\tMER_BEGIN,");
	OutputEnum(fp, "\tMER_LIF,\t\t\tMER_AMISTR,\t\t\tMER_FILIR,\t\t\tMER_VANILMIRTH,");
	OutputEnum(fp, "\tMER_LIF2,\t\t\tMER_AMISTR2,\t\tMER_FILIR2,\t\t\tMER_VANILMIRTH2,");
	OutputEnum(fp, "\tMER_LIF_H,\t\t\tMER_AMISTR_H,\t\tMER_FILIR_H,\t\tMER_VANILMIRTH_H,");
	OutputEnum(fp, "\tMER_LIF_H2,\t\t\tMER_AMISTR_H2,\t\tMER_FILIR_H2,\t\tMER_VANILMIRTH_H2,");
	OutputEnum(fp, "\tMER_ARCHER01,\t\tMER_ARCHER02,\t\tMER_ARCHER03,\t\tMER_ARCHER04,");
	OutputEnum(fp, "\tMER_ARCHER05,\t\tMER_ARCHER06,\t\tMER_ARCHER07,\t\tMER_ARCHER08,");
	OutputEnum(fp, "\tMER_ARCHER09,\t\tMER_ARCHER10,");
	OutputEnum(fp, "\tMER_LANCER01,\t\tMER_LANCER02,\t\tMER_LANCER03,\t\tMER_LANCER04,");
	OutputEnum(fp, "\tMER_LANCER05,\t\tMER_LANCER06,\t\tMER_LANCER07,\t\tMER_LANCER08,");
	OutputEnum(fp, "\tMER_LANCER09,\t\tMER_LANCER10,");
	OutputEnum(fp, "\tMER_SWORDMAN01,\t\tMER_SWORDMAN02,\t\tMER_SWORDMAN03,\t\tMER_SWORDMAN04,");
	OutputEnum(fp, "\tMER_SWORDMAN05,\t\tMER_SWORDMAN06,\t\tMER_SWORDMAN07,\t\tMER_SWORDMAN08,");
	OutputEnum(fp, "\tMER_SWORDMAN09,\t\tMER_SWORDMAN10,");
	OutputEnum(fp, "\tMER_LAST,");
	return std::make_pair(true, "good");
}

// OFFSET: 0x006B3BA1
// FUNCTION: fn_17249
std::pair<bool, std::string> OutputEnum_VAR(FILE* fp)
{
	OutputEnum(fp, ";");
	OutputEnum(fp, "; var list");
	OutputEnum(fp, "# 0");
	OutputEnum(fp, "\tVAR_SPEED,");
	OutputEnum(fp, "\tVAR_EXP,");
	OutputEnum(fp, "\tVAR_JOBEXP,");
	OutputEnum(fp, "\tVAR_VIRTUE,");
	OutputEnum(fp, "\tVAR_HONOR,");
	OutputEnum(fp, "\tVAR_HP,");
	OutputEnum(fp, "\tVAR_MAXHP,");
	OutputEnum(fp, "\tVAR_SP,");
	OutputEnum(fp, "\tVAR_MAXSP,");
	OutputEnum(fp, "\tVAR_POINT,");
	OutputEnum(fp, "\tVAR_HAIRCOLOR,");
	OutputEnum(fp, "\tVAR_CLEVEL,");
	OutputEnum(fp, "\tVAR_SPPOINT,");
	OutputEnum(fp, "\tVAR_STR,");
	OutputEnum(fp, "\tVAR_AGI,");
	OutputEnum(fp, "\tVAR_VIT,");
	OutputEnum(fp, "\tVAR_INT,");
	OutputEnum(fp, "\tVAR_DEX,");
	OutputEnum(fp, "\tVAR_LUK,");
	OutputEnum(fp, "\tVAR_JOB,");
	OutputEnum(fp, "\tVAR_MONEY,");
	OutputEnum(fp, "\tVAR_SEX,");
	OutputEnum(fp, "\tVAR_MAXEXP,");
	OutputEnum(fp, "\tVAR_MAXJOBEXP,");
	OutputEnum(fp, "\tVAR_WEIGHT,");
	OutputEnum(fp, "\tVAR_MAXWEIGHT,");
	OutputEnum(fp, "\tVAR_POISON,");
	OutputEnum(fp, "\tVAR_STONE,");
	OutputEnum(fp, "\tVAR_CURSE,");
	OutputEnum(fp, "\tVAR_FREEZING,");
	OutputEnum(fp, "\tVAR_SILENCE,");
	OutputEnum(fp, "\tVAR_CONFUSION,");
	OutputEnum(fp, "\tVAR_STANDARD_STR,");
	OutputEnum(fp, "\tVAR_STANDARD_AGI,");
	OutputEnum(fp, "\tVAR_STANDARD_VIT,");
	OutputEnum(fp, "\tVAR_STANDARD_INT,");
	OutputEnum(fp, "\tVAR_STANDARD_DEX,");
	OutputEnum(fp, "\tVAR_STANDARD_LUK,");
	OutputEnum(fp, "\tVAR_ATTACKMT,");
	OutputEnum(fp, "\tVAR_ATTACKEDMT,");
	OutputEnum(fp, "\tVAR_NV_BASIC,");
	OutputEnum(fp, "\tVAR_ATTPOWER,");
	OutputEnum(fp, "\tVAR_REFININGPOWER,");
	OutputEnum(fp, "\tVAR_MAX_MATTPOWER,");
	OutputEnum(fp, "\tVAR_MIN_MATTPOWER,");
	OutputEnum(fp, "\tVAR_ITEMDEFPOWER,");
	OutputEnum(fp, "\tVAR_PLUSDEFPOWER,");
	OutputEnum(fp, "\tVAR_MDEFPOWER,");
	OutputEnum(fp, "\tVAR_PLUSMDEFPOWER,");
	OutputEnum(fp, "\tVAR_HITSUCCESSVALUE,");
	OutputEnum(fp, "\tVAR_AVOIDSUCCESSVALUE,");
	OutputEnum(fp, "\tVAR_PLUSAVOIDSUCCESSVALUE,");
	OutputEnum(fp, "\tVAR_CRITICALSUCCESSVALUE,");
	OutputEnum(fp, "\tVAR_ASPD,");
	OutputEnum(fp, "\tVAR_PLUSASPD,");
	OutputEnum(fp, "\tVAR_JOBLEVEL,");
	OutputEnum(fp, "\tVAR_ACCESSORY2,");
	OutputEnum(fp, "\tVAR_ACCESSORY3,");
	OutputEnum(fp, "\tVAR_HEADPALETTE,");
	OutputEnum(fp, "\tVAR_BODYPALETTE,");
	OutputEnum(fp, "\tVAR_SHIELD,");
	OutputEnum(fp, "\tVAR_CURXPOS, VAR_CURYPOS, VAR_CURDIR,");
	OutputEnum(fp, "\tVAR_CHARACTERID, VAR_ACCOUNTID, VAR_MAPID, VAR_MAPNAME, VAR_ACCOUNTNAME, VAR_CHARACTERNAME, VAR_ITEM_COUNT,");
	OutputEnum(fp, "\tVAR_ITEM_ITID,");
	OutputEnum(fp, "\tVAR_ITEM_SLOT1, VAR_ITEM_SLOT2, VAR_ITEM_SLOT3, VAR_ITEM_SLOT4,");
	OutputEnum(fp, "\tVAR_HEAD, VAR_WEAPON, VAR_ACCESSORY,");
	OutputEnum(fp, "\tVAR_STATE, VAR_MOVEREQTIME, VAR_GROUPID,");
	OutputEnum(fp, "\tVAR_ATTPOWERPLUSTIME, VAR_ATTPOWERPLUSPERCENT, VAR_DEFPOWERPLUSTIME, VAR_DEFPOWERPLUSPERCENT,");
	OutputEnum(fp, "\tVAR_DAMAGENOMOTIONTIME,");
	OutputEnum(fp, "\tVAR_BODYSTATE,");
	OutputEnum(fp, "\tVAR_HEALTHSTATE,");
	OutputEnum(fp, "\tVAR_RESETHEALTHSTATE,");
	OutputEnum(fp, "\tVAR_CURRENTSTATE,");
	OutputEnum(fp, "\tVAR_RESETEFFECTIVE,");
	OutputEnum(fp, "\tNOT_USED_VAR_GETEFFECTIVE,");
	OutputEnum(fp, "\tVAR_EFFECTSTATE,");
	OutputEnum(fp, "\tVAR_SIGHTABILITYEXPIREDTIME,");
	OutputEnum(fp, "\tVAR_SIGHTRANGE,");
	OutputEnum(fp, "\tVAR_SIGHTPLUSATTPOWER,");
	OutputEnum(fp, "\tVAR_STREFFECTIVETIME, VAR_AGIEFFECTIVETIME, VAR_VITEFFECTIVETIME, VAR_INTEFFECTIVETIME, VAR_DEXEFFECTIVETIME, VAR_LUKEFFECTIVETIME,");
	OutputEnum(fp, "\tVAR_STRAMOUNT, VAR_AGIAMOUNT, VAR_VITAMOUNT, VAR_INTAMOUNT, VAR_DEXAMOUNT, VAR_LUKAMOUNT, VAR_MAXHPAMOUNT, VAR_MAXSPAMOUNT,");
	OutputEnum(fp, "\tVAR_MAXHPPERCENT, VAR_MAXSPPERCENT, VAR_HPACCELERATION, VAR_SPACCELERATION,");
	OutputEnum(fp, "\tVAR_SPEEDAMOUNT,");
	OutputEnum(fp, "\tVAR_SPEEDDELTA,");
	OutputEnum(fp, "\tVAR_SPEEDDELTA2,");
	OutputEnum(fp, "\tVAR_PLUSATTRANGE, VAR_DISCOUNTPERCENT, VAR_AVOIDABLESUCCESSPERCENT, VAR_STATUSDEFPOWER, VAR_PLUSDEFPOWERINACOLYTE,");
	OutputEnum(fp, "\tVAR_MAGICITEMDEFPOWER, VAR_MAGICSTATUSDEFPOWER, VAR_CLASS, VAR_PLUSATTACKPOWEROFITEM, VAR_PLUSDEFPOWEROFITEM, VAR_PLUSMDEFPOWEROFITEM,");
	OutputEnum(fp, "\tVAR_PLUSARROWPOWEROFITEM, VAR_PLUSATTREFININGPOWEROFITEM, VAR_PLUSDEFREFININGPOWEROFITEM, VAR_IDENTIFYNUMBER, VAR_ISDAMAGED, VAR_ISIDENTIFIED, VAR_REFININGLEVEL, VAR_WEARSTATE,");
	OutputEnum(fp, "\tVAR_ISLUCKY,");
	OutputEnum(fp, "\tVAR_ATTACKPROPERTY,");
	OutputEnum(fp, "\tVAR_STORMGUSTCNT,");
	OutputEnum(fp, "\tVAR_MAGICATKPERCENT,");
	OutputEnum(fp, "\tVAR_MYMOBCOUNT,");
	OutputEnum(fp, "\tVAR_ISCARTON,");
	OutputEnum(fp, "\tVAR_GDID, VAR_NPCXSIZE, VAR_NPCYSIZE, VAR_RACE, VAR_SCALE, VAR_PROPERTY, VAR_PLUSATTACKPOWEROFITEM_RHAND, VAR_PLUSATTACKPOWEROFITEM_LHAND,");
	OutputEnum(fp, "\tVAR_PLUSATTREFININGPOWEROFITEM_RHAND, VAR_PLUSATTREFININGPOWEROFITEM_LHAND,");
	OutputEnum(fp, "\tNOT_USED_VAR_TOLERACE,");
	OutputEnum(fp, "\tVAR_ARMORPROPERTY,");
	OutputEnum(fp, "\tVAR_ISMAGICIMMUNE,");
	OutputEnum(fp, "\tVAR_ISFALCON,");
	OutputEnum(fp, "\tVAR_ISRIDING,");
	OutputEnum(fp, "\tVAR_MODIFIED,");
	OutputEnum(fp, "\tVAR_FULLNESS,");
	OutputEnum(fp, "\tVAR_RELATIONSHIP,");
	OutputEnum(fp, "\tVAR_ACCESSARY,");
	OutputEnum(fp, "\tVAR_SIZETYPE,");
	OutputEnum(fp, "\tVAR_SHOES,");
	OutputEnum(fp, "\tVAR_STATUSATTACKPOWER,");
	OutputEnum(fp, "\tVAR_BASICAVOIDANCE,");
	OutputEnum(fp, "\tVAR_BASICHIT,");
	OutputEnum(fp, "\tVAR_PLUSASPDPERCENT,");
	OutputEnum(fp, "\tVAR_CPARTY,");
	OutputEnum(fp, "\tVAR_ISMARRIED,");
	OutputEnum(fp, "\tVAR_ISGUILD,");
	OutputEnum(fp, "\tVAR_ISFALCONON,");
	OutputEnum(fp, "\tVAR_ISPECOON,");
	OutputEnum(fp, "\tVAR_ISPARTYMASTER,");
	OutputEnum(fp, "\tVAR_ISGUILDMASTER,");
	OutputEnum(fp, "\tVAR_BODYSTATENORMAL,");
	OutputEnum(fp, "\tVAR_HEALTHSTATENORMAL,");
	OutputEnum(fp, "\tVAR_STUN,");
	OutputEnum(fp, "\tVAR_SLEEP,");
	OutputEnum(fp, "\tVAR_UNDEAD,");
	OutputEnum(fp, "\tVAR_BLIND,");
	OutputEnum(fp, "\tVAR_BLOODING,");
	OutputEnum(fp, "\tVAR_BSPOINT,");
	OutputEnum(fp, "\tVAR_ACPOINT,");
	OutputEnum(fp, "\tVAR_BSRANK,");
	OutputEnum(fp, "\tVAR_ACRANK,");
	OutputEnum(fp, "\tVAR_CHANGESPEED,");
	OutputEnum(fp, "\tVAR_CHANGESPEEDTIME,");
	OutputEnum(fp, "\tVAR_MAGICATKPOWER,");
	OutputEnum(fp, "\tVAR_MER_KILLCOUNT,");
	OutputEnum(fp, "\tVAR_MER_FAITH,");
	OutputEnum(fp, "\tVAR_MDEFPERCENT,");
	OutputEnum(fp, "\tVAR_CRITICAL_DEF,");
	OutputEnum(fp, "\tVAR_UNKNOWN_01,");
	OutputEnum(fp, "\tVAR_UNKNOWN_02,");
	OutputEnum(fp, "\tVAR_UNKNOWN_03,");
	OutputEnum(fp, "\tVAR_UNKNOWN_04,");
	OutputEnum(fp, "\tVAR_UNKNOWN_05,");
	OutputEnum(fp, "\tVAR_UNKNOWN_06,");
	OutputEnum(fp, "\tVAR_UNKNOWN_07,");
	OutputEnum(fp, "\tVAR_ATTMPOWER,");
	OutputEnum(fp, "\tVAR_CARTWEIGHT,");
	OutputEnum(fp, "\tVAR_HP_SELF,");
	OutputEnum(fp, "\tVAR_SP_SELF,");
	OutputEnum(fp, "\tVAR_COSTUME_BODY,");
	OutputEnum(fp, "\tVAR_RESET_COSTUMES,");
	OutputEnum(fp, "\tVAR_ROBE,");
	OutputEnumFormat(fp, "# %d", 207);
	OutputEnumFormat(fp, "\tVAR_ATKPERCENT,");
	OutputEnumFormat(fp, "# %d", 208);
	OutputEnumFormat(fp, "\tVAR_GUILDSTORAGE_LV,");
	OutputEnumFormat(fp, "# %d", 209);
	OutputEnumFormat(fp, "\tVAR_BODY,");
	OutputEnumFormat(fp, "# %d", 210);
	OutputEnumFormat(fp, "\tVAR_ATK1,");
	OutputEnumFormat(fp, "# %d", 211);
	OutputEnumFormat(fp, "\tVAR_ATK2,");
	OutputEnumFormat(fp, "# %d", 212);
	OutputEnumFormat(fp, "\tVAR_HEALPERCENT_BY_SKILL,");
	return std::make_pair(true, "good");
}

// OFFSET: 0x006B2B55
// FUNCTION: fn_17235
std::pair<bool, std::string> OutputEnum_EffectState(FILE* fp)
{
	OutputEnum(fp, ";");
	OutputEnum(fp, "; effectstate list");
	OutputEnum(fp, "# 0");
	OutputEnum(fp, "\tEFFECT_STATE_NOTHING,");
	OutputEnum(fp, "\tEFFECT_STATE_SIGHT_1,");
	OutputEnum(fp, "\tEFFECT_STATE_SIGHT_2,");
	OutputEnum(fp, "\tEFFECT_STATE_SIGHT_3,");
	OutputEnum(fp, "\tEFFECT_STATE_SIGHT_4,");
	OutputEnum(fp, "\tEFFECT_STATE_SIGHT_5,");
	OutputEnum(fp, "\tEFFECT_STATE_SIGHT_6,");
	OutputEnum(fp, "\tEFFECT_STATE_SIGHT_7,");
	OutputEnum(fp, "\tEFFECT_STATE_SIGHT_8,");
	OutputEnum(fp, "\tEFFECT_STATE_SIGHT_9,");
	OutputEnum(fp, "\tEFFECT_STATE_SIGHT_10,");
	OutputEnum(fp, "\tEFFECT_STATE_BURROW,");
	OutputEnum(fp, "\tEFFECT_STATE_HIDING,");
	OutputEnum(fp, "\tEFFECT_STATE_PUSHCART,");
	OutputEnum(fp, "\tEFFECT_STATE_BIRD,");
	OutputEnum(fp, "\tEFFECT_STATE_CHICKEN,");
	OutputEnum(fp, "\tEFFECT_STATE_SPECIALHIDING,");
	OutputEnum(fp, "\tEFFECT_STATE_DRAGON,");
	OutputEnum(fp, "\tEFFECT_STATE_WUG,");
	OutputEnum(fp, "\tEFFECT_STATE_WUGRIDER,");
	OutputEnum(fp, "\tEFFECT_STATE_MADOGEAR,");
	OutputEnum(fp, "\tEFFECT_STATE_LAST,");
	return std::make_pair(true, "good");
}

// OFFSET: 0x006B2E8E
// FUNCTION: fn_17238
std::pair<bool, std::string> OutputEnum_FSM(FILE* fp)
{
	OutputEnum(fp, ";");
	OutputEnum(fp, "; FSM(Finite State Machine) list");
	OutputEnum(fp, "# 0");
	OutputEnum(fp, "\tWARP_NPC");
	OutputEnum(fp, "\tGUIDE_NPC");
	OutputEnum(fp, "\tTALK_NPC");
	OutputEnum(fp, "\tTRADER_NPC");
	OutputEnum(fp, "\tEFFECT_NPC");
	OutputEnum(fp, "\tARENA_GUIDE_NPC");
	OutputEnum(fp, "\tMONSTER_TYPE_01");
	OutputEnum(fp, "\tMONSTER_TYPE_02");
	OutputEnum(fp, "\tMONSTER_TYPE_03");
	OutputEnum(fp, "\tMONSTER_TYPE_04");
	OutputEnum(fp, "\tMONSTER_TYPE_05");
	OutputEnum(fp, "\tMONSTER_TYPE_06");
	OutputEnum(fp, "\tMONSTER_TYPE_07");
	OutputEnum(fp, "\tMONSTER_TYPE_08");
	OutputEnum(fp, "\tMONSTER_TYPE_09");
	OutputEnum(fp, "\tMONSTER_TYPE_10");
	OutputEnum(fp, "\tMONSTER_TYPE_11");
	OutputEnum(fp, "\tMONSTER_TYPE_12");
	OutputEnum(fp, "\tMONSTER_TYPE_13");
	OutputEnum(fp, "\tMONSTER_TYPE_14");
	OutputEnum(fp, "\tMONSTER_TYPE_15");
	OutputEnum(fp, "\tMONSTER_TYPE_16");
	OutputEnum(fp, "\tMONSTER_TYPE_17");
	OutputEnum(fp, "\tMONSTER_TYPE_18");
	OutputEnum(fp, "\tMONSTER_TYPE_19");
	OutputEnum(fp, "\tMONSTER_TYPE_20");
	OutputEnum(fp, "\tMONSTER_TYPE_21");
	OutputEnum(fp, "\tMONSTER_TYPE_22");
	OutputEnum(fp, "\tMONSTER_TYPE_23");
	OutputEnum(fp, "\tMONSTER_TYPE_24");
	OutputEnum(fp, "\tMONSTER_TYPE_25");
	OutputEnum(fp, "\tMONSTER_TYPE_26");
	OutputEnum(fp, "\tMONSTER_TYPE_27");
	OutputEnum(fp, "\tHIDDEN_WARP_NPC");
	OutputEnum(fp, "\tMERCENARY_TYPE_01");
	OutputEnum(fp, "\tMERCENARY_TYPE_02");
	OutputEnum(fp, "\tCASHTRADER_NPC");
	OutputEnum(fp, "\tMOVE_NPC_TYPE01");
	OutputEnum(fp, "\tUNUSED_MOVE_NPC_TRADER");
	OutputEnum(fp, "\tLUA_AI_TYPE");
	OutputEnum(fp, "\tMONSTER_TYPE_28");
	OutputEnum(fp, "# 47");
	OutputEnum(fp, "\tMONSTER_TYPE_29");
	OutputEnum(fp, "\tMONSTER_TYPE_30");
	OutputEnum(fp, "; FSM(Finite State Machine) state list");
	OutputEnum(fp, "# 1");
	OutputEnum(fp, "\tIDLE_ST");
	OutputEnum(fp, "\tRMOVE_ST");
	OutputEnum(fp, "\tRUSH_ST");
	OutputEnum(fp, "\tSEARCH_ST");
	OutputEnum(fp, "\tBERSERK_ST");
	OutputEnum(fp, "\tFIGHT_ST");
	OutputEnum(fp, "\tMOVEENEMY_ST");
	OutputEnum(fp, "\tMOVEHELP_ST");
	OutputEnum(fp, "\tDEAD_ST");
	OutputEnum(fp, "\tMOVEITEM_ST");
	OutputEnum(fp, "\tABNORMAL_ST");
	OutputEnum(fp, "\tMOVE_DEST_ST");
	OutputEnum(fp, "\tMOVE_STUCK_ST");
	return std::make_pair(true, "good");
}

// OFFSET: 0x006B2CB1
// FUNCTION: fn_17236
std::pair<bool, std::string> OutputEnum_Emotion(FILE* fp)
{
	OutputEnum(fp, ";");
	OutputEnum(fp, "; emotion list");
	OutputEnum(fp, "# 0");
	OutputEnum(fp, " \tET_SURPRISE, ET_QUESTION, ET_DELIGHT, ET_THROB, ET_SWEAT, ET_AHA, ET_FRET, ET_ANGER, ET_MONEY, ET_THINK, ET_SCISSOR,");
	OutputEnum(fp, "\tET_ROCK, ET_WRAP, ET_FLAG, ET_BIGTHROB, ET_THANKS, ET_KEK, ET_SORRY, ET_SMILE, ET_PROFUSELY_SWAT, ET_SCRATCH,");
	OutputEnum(fp, "\tET_BEST, ET_STARE_ABOUT, ET_HUK, ET_O, ET_X, ET_HELP, ET_GO, ET_CRY, ET_KIK, ET_CHUP, ET_CHUPCHUP,");
	OutputEnum(fp, "\tET_HNG, ET_OK");
	return std::make_pair(true, "good");
}

// OFFSET: 0x006B1F5D
// FUNCTION: fn_17231
std::pair<bool, std::string> OutputEnum_Agit(FILE* fp)
{
	OutputEnum(fp, ";");
	OutputEnum(fp, "; agit relation list");
	OutputEnum(fp, "# 0");
	OutputEnum(fp, "\tAGIT_E_DEGREE");
	OutputEnum(fp, "\tAGIT_E_FUNDING_OK");
	OutputEnum(fp, "\tAGIT_E_FUND");
	OutputEnum(fp, "\tAGIT_E_TRIGGER");
	OutputEnum(fp, "\tAGIT_D_DEGREE");
	OutputEnum(fp, "\tAGIT_D_FUNDING_OK");
	OutputEnum(fp, "\tAGIT_D_FUND");
	OutputEnum(fp, "\tAGIT_D_TRIGGER");
	OutputEnum(fp, "\tAGIT_GUILD");
	OutputEnum(fp, "\tAGIT_NAME");
	OutputEnum(fp, "\tAGIT_GUILDNAME");
	OutputEnum(fp, "\tAGIT_GUILDMASTER");
	OutputEnum(fp, "\tAGIT_KAFRA_SKILL");
	OutputEnum(fp, "\tAGIT_GUARDIAN_SKILL");
	OutputEnum(fp, "\tAGIT_EMBLEM_VER");
	OutputEnum(fp, "\tAGIT_ISDISABLE_SKILL");
	OutputEnum(fp, "\tAGIT_EMPELIUM_CONQUEROR");
	OutputEnum(fp, "# 0");
	OutputEnum(fp, "\tAF_INVEST_E");
	OutputEnum(fp, "\tAF_INVEST_D");
	OutputEnum(fp, "\tAF_SET_PAY_TIME");
	OutputEnum(fp, "# 0");
	OutputEnum(fp, "\tAN_VISIBLE");
	OutputEnum(fp, "\tAN_MAXHP");
	OutputEnum(fp, "\tAN_HP");
	OutputEnum(fp, "\tAN_MAXSP");
	OutputEnum(fp, "\tAN_SP");
	OutputEnum(fp, "\tAN_NAME");
	OutputEnum(fp, "# 0");
	OutputEnum(fp, "\tAGIT_NPC_MASTER");
	OutputEnum(fp, "\tAGIT_NPC_EMPELIUM");
	OutputEnum(fp, "\tAGIT_NPC_CONTAINER");
	return std::make_pair(true, "good");
}

// OFFSET: 0x006B4340
// FUNCTION: fn_17250
std::pair<bool, std::string> OutputEnum_Weapon(FILE* fp)
{
	OutputEnum(fp, ";");
	OutputEnum(fp, "; weapon relation list");
	OutputEnum(fp, "# 0");
	OutputEnum(fp, "\tWEAPONTYPE_NONE");
	OutputEnum(fp, "\tWEAPONTYPE_SHORTSWORD");
	OutputEnum(fp, "\tWEAPONTYPE_SWORD");
	OutputEnum(fp, "\tWEAPONTYPE_TWOHANDSWORD");
	OutputEnum(fp, "\tWEAPONTYPE_SPEAR");
	OutputEnum(fp, "\tWEAPONTYPE_TWOHANDSPEAR");
	OutputEnum(fp, "\tWEAPONTYPE_AXE");
	OutputEnum(fp, "\tWEAPONTYPE_TWOHANDAXE");
	OutputEnum(fp, "\tWEAPONTYPE_MACE");
	OutputEnum(fp, "\tWEAPONTYPE_TWOHANDMACE");
	OutputEnum(fp, "\tWEAPONTYPE_ROD");
	OutputEnum(fp, "\tWEAPONTYPE_BOW");
	OutputEnum(fp, "\tWEAPONTYPE_KNUKLE");
	OutputEnum(fp, "\tWEAPONTYPE_INSTRUMENT");
	OutputEnum(fp, "\tWEAPONTYPE_WHIP");
	OutputEnum(fp, "\tWEAPONTYPE_BOOK");
	OutputEnum(fp, "\tWEAPONTYPE_CATARRH");
	OutputEnum(fp, "\tWPCLASS_GUN_HANDGUN");
	OutputEnum(fp, "\tWPCLASS_GUN_RIFLE");
	OutputEnum(fp, "\tWPCLASS_GUN_GATLING");
	OutputEnum(fp, "\tWPCLASS_GUN_SHOTGUN");
	OutputEnum(fp, "\tWPCLASS_GUN_GRANADE");
	OutputEnum(fp, "\tWPCLASS_SYURIKEN");
	OutputEnum(fp, "\tWPCLASS_TWOHANDROD");
	OutputEnum(fp, "#104");
	OutputEnum(fp, "\tWPCLASS_CARD_BOSS");
	return std::make_pair(true, "good");
}

// OFFSET: 0x006B21A3
// FUNCTION: fn_17233
std::pair<bool, std::string> OutputEnum_ETC(FILE* fp)
{
	OutputEnum(fp, ";");
	OutputEnum(fp, "; attack type");
	OutputEnum(fp, "#1");
	OutputEnum(fp, "\tMELEE");
	OutputEnum(fp, "\tMAGIC");
	return std::make_pair(true, "good");
}

// OFFSET: 0x006B3758
// FUNCTION: fn_17243
std::pair<bool, std::string> OutputEnum_MultiLanguage(FILE* fp)
{
	OutputEnum(fp, ";");
	OutputEnum(fp, "; Multi Language");
	OutputEnum(fp, "#0");
	OutputEnum(fp, "\tDEFAULT");
	OutputEnum(fp, "\tENGLISH");
	OutputEnum(fp, "\tGERMAN");
	OutputEnum(fp, "\tITALIAN");
	OutputEnum(fp, "\tTURKISH");
	OutputEnum(fp, "\tFRENCH");
	OutputEnum(fp, "\tSPANISH");
	return std::make_pair(true, "good");
}

// 0x62c382 (name ours)
// OFFSET: 0x006B3AEF
// FUNCTION: fn_17248
std::pair<bool, std::string> OutputEnum_UI(FILE* fp)
{
	OutputEnum(fp, ";");
	OutputEnum(fp, "; UI");
	OutputEnum(fp, "#0");
	OutputEnum(fp, "\tUI_BANK");
	OutputEnum(fp, "\tUI_STYLINGSHOP");
	OutputEnum(fp, "\tUI_MACRO_DETECTOR_REGISTER");
	OutputEnum(fp, "\tUI_MACRO_DETECTOR_REPOTER");
	OutputEnum(fp, "\tUI_ZENY_LOTTO");
	OutputEnum(fp, "\tUI_TIPBOX");
	OutputEnum(fp, "\tUI_QUEST");
	return std::make_pair(true, "good");
}

}  // namespace

// OFFSET: 0x006B0E08
// FUNCTION: fn_17228
std::pair<bool, std::string> CScriptCompiler::InitEnum(const char* fileName)
{
	FILE* fp = NULL;
	errno_t err = fopen_s(&fp, fileName, "wt");
	if (err != 0 || fp == NULL)
		return std::make_pair(false, "fail");

	// a failed list returns its own pair (the implicit copy: the cheapest inline tree, so LTCG's budget inlines every
	// earlier pair's destructor on the last fail path as the base build does; pair(false, ret.second) left one call)
	std::pair<bool, std::string> retEvent = OutputEnum_Event(fp);
	if (!retEvent.first)
		return retEvent;
	std::pair<bool, std::string> retHadicapState = OutputEnum_HadicapState(fp);
	if (!retHadicapState.first)
		return retHadicapState;
	std::pair<bool, std::string> retProperty = OutputEnum_Property(fp);
	if (!retProperty.first)
		return retProperty;
	std::pair<bool, std::string> retScale = OutputEnum_Scale(fp);
	if (!retScale.first)
		return retScale;
	std::pair<bool, std::string> retRace = OutputEnum_Race(fp);
	if (!retRace.first)
		return retRace;
	std::pair<bool, std::string> retObject = OutputEnum_Object(fp);
	if (!retObject.first)
		return retObject;
	std::pair<bool, std::string> retClass = OutputEnum_Class(fp);
	if (!retClass.first)
		return retClass;
	std::pair<bool, std::string> retLocation = OutputEnum_Location(fp);
	if (!retLocation.first)
		return retLocation;
	std::pair<bool, std::string> retEffect = OutputEnum_Effect(fp);
	if (!retEffect.first)
		return retEffect;
	std::pair<bool, std::string> retItemGroup = OutputEnum_ItemGroup(fp);
	if (!retItemGroup.first)
		return retItemGroup;
	std::pair<bool, std::string> retJob = OutputEnum_Job(fp);
	if (!retJob.first)
		return retJob;
	std::pair<bool, std::string> retVAR = OutputEnum_VAR(fp);
	if (!retVAR.first)
		return retVAR;
	std::pair<bool, std::string> retEffectState = OutputEnum_EffectState(fp);
	if (!retEffectState.first)
		return retEffectState;
	std::pair<bool, std::string> retFSM = OutputEnum_FSM(fp);
	if (!retFSM.first)
		return retFSM;
	std::pair<bool, std::string> retEmotion = OutputEnum_Emotion(fp);
	if (!retEmotion.first)
		return retEmotion;
	std::pair<bool, std::string> retAgit = OutputEnum_Agit(fp);
	if (!retAgit.first)
		return retAgit;
	std::pair<bool, std::string> retWeapon = OutputEnum_Weapon(fp);
	if (!retWeapon.first)
		return retWeapon;
	std::pair<bool, std::string> retETC = OutputEnum_ETC(fp);
	if (!retETC.first)
		return retETC;
	std::pair<bool, std::string> retMultiLanguage = OutputEnum_MultiLanguage(fp);
	if (!retMultiLanguage.first)
		return retMultiLanguage;
	std::pair<bool, std::string> retUI = OutputEnum_UI(fp);
	if (!retUI.first)
		return retUI;

	if (fp != NULL)
	{
		fclose(fp);
		fp = NULL;
	}
	// returned as an lvalue: LTCG inlines this conversion to pair<bool, string> as the base build does (an rvalue
	// make_pair's stays out of line, with an 8-byte temporary in the frame)
	std::pair<bool, const char*> good = std::make_pair(true, "good");
	return good;
}
