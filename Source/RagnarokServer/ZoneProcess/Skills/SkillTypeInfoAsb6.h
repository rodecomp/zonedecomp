// ASB6's own skill types: the ones its CSkillTypeBaseInfo registers and the base build does not have (the messages, the
// conditions and Init are read from ASB6's virtual tables; the names of the shared parents are ours). The functions are
// in SkillTypeInfoAsb6.inc.
#pragma once
#include <vector>
#include "CMyPoint.h"

#include "SkillTypeInfo.h"
#include "SkillTypeInfo2.h"
#include "AegisBuilds.h"
class CActor;
class CNPC;
struct SKILLATTACK_MSG;
#include "Skills/CSkillTypeInfo_ThirdJob_Operate.h"

// 0x5e94d2, SK_EL_STONE_SHIELD's: a third job operation on a character

// the Eclage coins' skills: always level 1, no cost, between two actors
class SK_ECLAGE : public CSkillTypeInfo
{
public:
	// OFFSET: 0x00617ABA
	// FUNCTION: fn_14069
	virtual void Init() { m_type = 16; }  // 0x599803
	// FOLDED: fn_07692
	virtual short GetMaxLevel() { return 1; }
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	// FOLDED: fn_00180
	virtual short GetSPCost(short level) { return 0; }
	// OFFSET: 0x00616EA5
	// FUNCTION: fn_13870
	virtual short GetAttackRange(int level) { return 7; }
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};

class SK_AB_OFFERTORIUM : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46c756
	int GetPlusHealPercent(int in_SKLevel) const;
	int GetPlusSPCostPercent(int in_SKLevel) const;
	int GetLifeTM(int in_SKLevel) const;
};

class SK_ALL_FULL_THROTTLE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46c756
	int GetRecoverySPPercent(int in_SKLevel) const;
	int GetLifeTM(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};

class SK_ALL_RAY_OF_PROTECTION : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
};


class SK_ECL_PEONYMAMY : public SK_ECLAGE
{
};

class SK_ECL_SADAGUI : public SK_ECLAGE
{
};

class SK_ECL_SEQUOIADUST : public SK_ECLAGE
{
};

class SK_ECL_SNOWFLIP : public SK_ECLAGE
{
};

class SK_GC_DARKCROW : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	int GetApplyPercent(int in_SKLevel) const;
};

class SK_GM_FORCE_TRANSFER : public CSkillTypeInfo2
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
};

class SK_GM_ITEM_ATKMAX : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46c756
};

class SK_GM_ITEM_ATKMIN : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46c756
};

class SK_GM_ITEM_MATKMAX : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46c756
};

class SK_GM_ITEM_MATKMIN : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46c756
};

class SK_GM_WIDE_RESURRECTION : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	virtual void Init();
};

class SK_GN_ILLUSIONDOPING : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	int GetSuccessPercent(int in_SKLevel) const;
	int GetSplashRange(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};

class SK_LG_KINGS_GRACE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46c756
	int GetRecoveryHPPercent(int in_SKLevel) const;
};

class SK_MER_INVINCIBLEOFF2 : public CSkillTypeInfo
{
public:
	virtual void Init();
	// FOLDED: fn_07692
	virtual short GetMaxLevel() { return 1; }  // 0x59976f
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	// FOLDED: fn_07693
	virtual short GetSPCost(short level) { return 1; }
};

class SK_NC_MAGMA_ERUPTION : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	int GetInstallATKPercent(int in_SKLevel) const;
	int GetDamageValue(int in_SKLevel) const;
	int GetSuccessPercent(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};

class SK_NPC_ARROWSTORM : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	int GetApplyRange(int in_SKLevel) const;
	int GetAttackCount(int in_SKLevel) const;
};

class SK_NPC_CHEAL : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	int GetApplyRange(int in_SKLevel) const;
};

class SK_NPC_COMET : public CSkillTypeInfo2
{
public:
	int GetATKPercent1(int in_SKLevel) const;
	int GetATKPercent2(int in_SKLevel) const;
	int GetATKPercent3(int in_SKLevel) const;
	int GetATKPercent4(int in_SKLevel) const;
	int GetATKPercentByStep(int in_SKLevel, int in_Step) const;
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
};

class SK_NPC_DANCINGBLADE : public CSkillTypeInfo2
{
};

class SK_NPC_DANCINGBLADE_ATK : public CSkillTypeInfo2
{
};

class SK_NPC_DARKPIERCING : public CSkillTypeInfo2
{
};

class SK_NPC_DRAGONBREATH : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	int GetApplyRange(int in_SKLevel) const;
	int GetStatePercent(int in_SKLevel) const;
	int GetATKProperty(int in_SKLevel) const;
};

class SK_NPC_FATALMENACE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	int GetApplyRange(int in_SKLevel) const;
	int GetWarpPercent(int in_SKLevel) const;
};

class SK_NPC_FIRESTORM : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	int GetApplyRange(int in_SKLevel) const;
	int GetAttackCount(int in_SKLevel) const;
};

struct SKILL_CELL_POS
{
	short xPos;
	short yPos;

	// INLINED
	SKILL_CELL_POS() {}
};

class SK_NPC_FLAMECROSS : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	int GetATKRate(int in_SKLevel) const;
	int GetLifeTM(int in_SKLevel) const;
	std::vector<SKILL_CELL_POS> GetSkillCells(int in_xPos, int in_yPos , int in_Range) const;
};

class SK_NPC_HELLBURNING : public CSkillTypeInfo2
{
public:
	int GetLifeTM() const;
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
};

class SK_NPC_ICEEXPLO : public CSkillTypeInfo2
{
public:
	virtual void Init();
};

class SK_NPC_ICEMINE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	int GetATKRate(int in_SKLevel) const;
	int GetLifeTM(int in_SKLevel) const;
};

class SK_NPC_JACKFROST : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	// 0x602813 and 0x6028ab; named after SK_WL_JACKFROST's
	static bool OperationSplashAttackCheckup(CNPC* in_cpNPC, CCharacter* in_cpTarget, SKILLATTACK_MSG* io_cpMsg, int* out_cpPercent);
	static void OperationSplashAttackComplete(int in_SKLevel, CNPC* in_cpNPC, CCharacter* in_cpTarget);
};

class SK_NPC_LEX_AETERNA : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	int GetApplyRange(int in_SKLevel) const;
};

class SK_NPC_MAGMA_ERUPTION : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	int GetStunPercent(int in_SKLevel) const;
	int GetApplyRange(int in_SKLevel) const;
	int GetAttackCount(int in_SKLevel) const;
	int GetDotDamage(int in_SKLevel) const;
};

class SK_NPC_MAGMA_ERUPTION_DOTDAMAGE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
};

class SK_NPC_MANDRAGORA : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	int GetLifeTM(int in_SKLevel) const;
	int GetSuccessPercent(int in_SKLevel) const;
	int GetApplyRange(int in_SKLevel) const;
	int GetEFSTVal3(int in_SKLevel) const;
	int GetEFSTVal2(int in_SKLevel) const;
};

class SK_NPC_MAXPAIN : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	int GetApplyPercent(int in_SKLevel) const;
};

class SK_NPC_MAXPAIN_ATK : public CSkillTypeInfo2
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
};

class SK_NPC_MILLENNIUMSHIELD : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
};

class SK_NPC_PSYCHIC_WAVE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	int GetAttackCount(int in_SKLevel) const;
	virtual int GetGNDRange(short level);
};

class SK_NPC_PULSESTRIKE2 : public CSkillTypeInfo2
{
public:
	int GetIntervalTM() const;
	int GetAttackCount() const;
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
};

class SK_NPC_RAYOFGENESIS : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	int GetApplyRange(int in_SKLevel) const;
	int GetStatePercent(int in_SKLevel) const;
	int GetAttackCount(int in_SKLevel) const;
};

class SK_NPC_REVERBERATION : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
};

class SK_NPC_SR_CURSEDCIRCLE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	int GetApplyRange(int in_SKLevel) const;
	int GetLifeTM(int in_SKLevel) const;
	int GetStonePercent(int in_SKLevel) const;
};

class SK_NPC_STORMGUST2 : public CSkillTypeInfo2
{
public:
	int GetApplyRange(int in_SKLevel) const;
	int GetFreezingPercent(int in_SKLevel) const;
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
};

class SK_NPC_VENOMFOG : public CSkillTypeInfo2
{
public:
	int GetLifeTM(int in_SKLevel) const;
	int GetPoisonPercent(int in_SKLevel) const;
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
};

class SK_NPC_VENOMIMPRESS : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	int GetReducePercent(int in_SKLevel) const;
	int GetLifeTM(int in_SKLevel) const;
	int GetApplyRange(int in_SKLevel) const;
};

class SK_NPC_WIDESUCK : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	int GetApplyRange() const;
	int GetSuckPercent() const;
	int GetSuckCount() const;
};

class SK_NPC_WIDEWEB : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	int GetApplyRange() const;
};

class SK_RA_UNLIMIT : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	int GetApplyPercent(int in_SKLevel) const;
};

class SK_RK_DRAGONBREATH_WATER : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	int GetSplashRange(int in_SKLevel) const;
	virtual void Init();
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};

class SK_RK_LUXANIMA : public CSkillTypeInfo_ThirdJob_Operate
{
};

class SK_SC_ESCAPE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	int GetMoveDistance(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};

class SK_SO_ELEMENTAL_SHIELD : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46c756
	int GetDefenceCount(int in_SKLevel) const;
	int GetLifeTM(int in_SKLevel) const;
	int GetShieldHP(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};

class SK_SR_FLASHCOMBO : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	int GetLifeTM(int in_SKLevel) const;
	int GetNeedSpiritCount(int in_SKLevel) const;
	int GetPlusATK(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};

class SK_WL_TELEKINESIS_INTENSE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46c756
	int GetLifeTM(int in_SKLevel) const;
	int GetPlusMATKPercent(int in_SKLevel) const;
	int GetReduceCastingPercent(int in_SKLevel) const;
	int GetReduceSPCostPercent(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};

class SK_WM_FRIGG_SONG : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46c756
	int GetApplyRange(int in_SKLevel) const;
	int GetPlusMaxHPPercent(int in_SKLevel) const;
	int GetRecoveryHPValue(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};

// the Rebellion's skills: 0x5f3a06 (attack), 0x5f2d9e (operation), 0x5f2c50 (ground)


class SK_RL_RICHS_COIN : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	int GetNeedZeny(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};

class SK_RL_MASS_SPIRAL : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b1d
	int GetNeedCoinCount(int in_SKLevel) const;
	int GetBleedingPercent(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};

class SK_RL_BANISHING_BUSTER : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b1d
	int GetNeedCoinCount(int in_SKLevel) const;
	int GetSplashRange(int in_SKLevel) const;
	int GetResetEFSTCount(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};

class SK_RL_B_TRAP : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	int GetNeedCoinCount(int in_SKLevel) const;
	int GetLifeTM(int in_SKLevel) const;
	int GetSplashRange(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};

class SK_RL_FLICKER : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	int GetApplyRange(int in_SKLevel) const;
	int GetNeedCoinCount(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};

class SK_RL_S_STORM : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b1d
	int GetNeedCoinCount(int in_SKLevel) const;
	int GetSplashRange(int in_SKLevel) const;
	int GetBreakEquipCount(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};

class SK_RL_E_CHAIN : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	int GetLifeTM(int in_SKLevel) const;
	int GetNeedCoinCount(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};

class SK_RL_QD_SHOT : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	int GetSplashRange(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};

class SK_RL_C_MARKER : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b1d
	int GetNeedCoinCount(int in_SKLevel) const;
	int GetLifeTM(int in_SKLevel) const;
	int GetReduceAvoidance(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};

class SK_RL_FIREDANCE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	int GetSplashRange(int in_SKLevel) const;
	int GetNeedBulletCount(int in_SKLevel) const;
	int GetNeedCoinCount(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};

class SK_RL_H_MINE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	int GetDamagePercent(int in_SKLevel) const;  // 0x468527, name ours
	int GetNeedCoinCount(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};

class SK_RL_P_ALTER : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	int GetLifeTM(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
};

class SK_RL_R_TRIP : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	int GetSplashRange(int in_SKLevel) const;
	int GetPushDistance(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};

class SK_RL_R_TRIP_PLUSATK : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b1d
};

class SK_RL_FALLEN_ANGEL : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int spCost, int position,
		MSGpar::CVar par4);
	int GetNeedCoinCount(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetVAL2(int in_SKLevel) const;
};

class SK_RL_D_TAIL : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	int GetApplyRange(int in_SKLevel) const;
	virtual std::pair<bool, int> IsSpellConditionGratify2nd(CCharacter* ch, CCharacter* target, const int level, const int par) const;  // 0x468b7e
};

class SK_RL_FIRE_RAIN : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int spCost, int position,
		MSGpar::CVar par4);
	int GetMaxMoveCellCnt() const { return 10; }
	int GetDirection(const CMyPoint& in_Pos, const CMyPoint& in_Target) const;
	int GetNeedCoinCount(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};

class SK_RL_HEAT_BARREL : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	int GetPlusASPDPercent(int in_SKLevel) const;
	int GetPlusATKPerCoin(int in_SKLevel) const;
	int GetLifeTM(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};

class SK_RL_AM_BLAST : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b1d
	int GetNeedCoinCount(int in_SKLevel) const;
	int GetLifeTM(int in_SKLevel) const;
	int GetReduceDEFPercent(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};

class SK_RL_SLUGSHOT : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b1d
	int GetNeedCoinCount(int in_SKLevel) const;
	int GetReduceHitPercent(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};

class SK_RL_HAMMER_OF_GOD : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b1d
	int GetSplashRange(int in_SKLevel) const;
	int GetStunTM(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetVAL1(int in_SKLevel) const;
	int GetVAL4(int in_SKLevel) const;
};
