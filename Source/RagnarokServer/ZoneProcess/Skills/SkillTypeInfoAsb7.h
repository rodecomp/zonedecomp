// ASB7's skill types that ASB6 does not have (117 classes; messages, conditions and slots read from its virtual tables).
// The functions are in SkillTypeInfoAsb7.inc.
#pragma once

#include "AegisBuilds.h"

#include "Skills/SkillTypeInfoAsb6.h"
#include "Skills/SK_ALL_MAPMOVE.h"

class CPC;

// 0x466cb7: when a skill of the series is learned the sum of its levels may give Power of Land its bonus
class SKill_Ocean_Series : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	virtual int OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3) = 0;
};

// 0x466ad7: when a skill of the series is learned the sum of its levels may give Power of Life its bonus
class SKill_Animal_Series : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	virtual int OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3) = 0;
	static float GetATKRate(CPC* in_cpPC);  // name ours
};

// 0x466e66: when a skill of the series is learned the sum of its levels may give Power of the Sea its bonus
class SKill_Sea_Series : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	virtual int OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3) = 0;
};

class SK_NPC_CLOUD_KILL : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46e430
	virtual int GetGNDRange(short level);  // 0x46d573
	int GetVAL2(int in_SKLevel) const;
	int GetPoisonTime(int in_SKLevel) const;  // 0x46d185, name ours
};

class SK_NPC_IGNITIONBREAK : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46e32b
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
	int GetATKPercentAt(int in_xDistance, int in_yDistance, int in_SKLevel) const;  // 0x46da5e, name ours
};

class SK_NPC_PHANTOMTHRUST : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46e3ac
};

class SK_NPC_POISON_BUSTER : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46e3ac
	int GetVAL1(int in_SKLevel) const;
};

class SK_NPC_HALLUCINATIONWALK : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46e4c4
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
};

class SK_NPC_XXXWALK : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46e4c4
	virtual int GetUnitJob() = 0;  // the ground unit, name ours
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
};

class SK_NPC_ELECTRICWALK : public SK_NPC_XXXWALK
{
public:
	// OFFSET: 0x00616F16
	// FUNCTION: fn_13884
	virtual int GetUnitJob() { return 0xdd; }  // 0x616f16: the ground unit, name ours
	int GetVAL3(int in_SKLevel) const;
};

class SK_NPC_FIREWALK : public SK_NPC_XXXWALK
{
public:
	// OFFSET: 0x00616F1C
	// FUNCTION: fn_13885
	virtual int GetUnitJob() { return 0xdc; }  // 0x616f1c: the ground unit, name ours
};

class SK_NPC_WIDEDISPEL : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46e32b
};

class SK_NPC_LEASH : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46e32b
	virtual short GetAttackRange(int level);  // 0x46ce87
};

class SK_NPC_WIDELEASH : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46e32b
	virtual short GetAttackRange(int level);  // 0x46cf03
	int GetVAL1(int in_SKLevel) const;
};

class SK_NPC_WIDECRITICALWOUND : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);  // 0x46e5e4
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
};

class SK_NPC_EARTHQUAKE_K : public CSkillTypeInfo2
{
};

class SK_NPC_ALL_STAT_DOWN : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46e32b
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
};

class SK_NPC_GRADUAL_GRAVITY : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46e32b
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
};

class SK_NPC_DAMAGE_HEAL : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46e4c4
	int GetVAL1(int in_SKLevel) const;
};

class SK_NPC_IMMUNE_PROPERTY : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46e4c4
	int GetVAL1(int in_SKLevel) const;
};

class SK_NPC_MOVE_COORDINATE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46e32b
};

class SK_NPC_WIDEBLEEDING2 : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46e4c4
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
};

class SK_NPC_WIDESILENCE2 : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46e4c4
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
};

class SK_NPC_WIDESTUN2 : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46e4c4
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
};

class SK_NPC_WIDESTONE2 : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46e4c4
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
};

class SK_NPC_WIDESLEEP2 : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46e4c4
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
};

class SK_NPC_WIDECURSE2 : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46e4c4
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
};

class SK_NPC_WIDECONFUSE2 : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46e4c4
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
};

class SK_NPC_WIDEFREEZE2 : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46e4c4
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
};

class SK_NPC_BLEEDING2 : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46e2aa
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
};

class SK_NPC_ICEBREATH2 : public CSkillTypeInfo2
{
public:
	int GetSuccessPercent(int in_SKLevel) const;  // names of these three ours
	int GetHandicapTime(int in_SKLevel) const;
	void ApplyHandicap(CActor* in_cpActor, CCharacter* in_cpTarget, int in_SKLevel) const;  // 0x46c891
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46e2aa
};

class SK_NPC_ACIDBREATH2 : public CSkillTypeInfo2
{
public:
	int GetSuccessPercent(int in_SKLevel) const;  // names of these three ours
	int GetHandicapTime(int in_SKLevel) const;
	void ApplyHandicap(CActor* in_cpActor, CCharacter* in_cpTarget, int in_SKLevel) const;  // 0x46c8e2
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46e2aa
};

class SK_NPC_EVILLAND2 : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46e545
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46e27d
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
	int GetVAL4(int in_SKLevel) const;
	int GetVAL5(int in_SKLevel) const;
	int GetVAL6(int in_SKLevel) const;
};

class SK_NPC_HELLJUDGEMENT2 : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46e4c4
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
};

class SK_SJ_LIGHTOFMOON : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46c08b
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
};

class SK_SJ_LUNARSTANCE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	int GetVAL1(int in_SKLevel) const;
};

class SK_SJ_FULLMOONKICK : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46c025
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
};

class SK_SJ_LIGHTOFSTAR : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46bfec
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
};

class SK_SJ_STARSTANCE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	int GetVAL1(int in_SKLevel) const;
};

class SK_SJ_NEWMOONKICK : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46c08b
	int GetVAL1(int in_SKLevel) const;
};

class SK_SJ_FLASHKICK : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b1d
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46bfec
	int GetVAL1(int in_SKLevel) const;
};

class SK_SJ_STAREMPEROR : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46bfa1
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
	int GetVAL4(int in_SKLevel) const;
};

class SK_SJ_NOVAEXPLOSING : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b1d
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46bfa1
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
};

class SK_SJ_UNIVERSESTANCE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	int GetVAL1(int in_SKLevel) const;
};

class SK_SJ_FALLINGSTAR : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46bfec
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
};

class SK_SJ_GRAVITYCONTROL : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46bfa1
	int GetVAL1(int in_SKLevel) const;
};

class SK_SJ_BOOKOFDIMENSION : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46bfa1
	int GetVAL1(int in_SKLevel) const;
};

class SK_SJ_BOOKOFCREATINGSTAR : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469c54
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46bfa1
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
};

class SK_SJ_DOCUMENT : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
};

class SK_SJ_PURIFY : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);  // 0x46c174
};

class SK_SJ_LIGHTOFSUN : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46c0c4
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
};

class SK_SJ_SUNSTANCE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	int GetVAL1(int in_SKLevel) const;
};

class SK_SJ_SOLARBURST : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46c0fd
	int GetVAL1(int in_SKLevel) const;
};

class SK_SJ_PROMINENCEKICK : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b1d
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46c0c4
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
};

class SK_SJ_FALLINGSTAR_ATK : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
};

class SK_SJ_FALLINGSTAR_ATK2 : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b1d
};

class SK_SP_SOULGOLEM : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	int GetNeedSoulCount(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46ad75
	int GetVAL1(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
	int GetVAL4(int in_SKLevel) const;
};

class SK_SP_SOULSHADOW : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	int GetNeedSoulCount(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46af4a
	int GetVAL1(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
	int GetVAL4(int in_SKLevel) const;
};

class SK_SP_SOULFALCON : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	int GetNeedSoulCount(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46aca0
	int GetVAL1(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
	int GetVAL4(int in_SKLevel) const;
};

class SK_SP_SOULFAIRY : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	int GetNeedSoulCount(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46abcb
	int GetVAL1(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
	int GetVAL4(int in_SKLevel) const;
};

class SK_SP_CURSEEXPLOSION : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b1d
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
};

class SK_SP_SOULCURSE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	int GetNeedSoulCount(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46a9f2
	int GetVAL1(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
};

class SK_SP_SPA : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b1d
	int GetNeedSoulCount(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46b06b
};

class SK_SP_SHA : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b1d
	int GetNeedSoulCount(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46a9a6
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
};

class SK_SP_SWHOO : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b1d
	int GetNeedSoulCount(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46b0d1
	int GetVAL2(int in_SKLevel) const;
};

class SK_SP_SOULUNITY : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	int GetNeedSoulCount(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46b01f
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
};

class SK_SP_SOULDIVISION : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	int GetNeedSoulCount(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46aa4f
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
};

class SK_SP_SOULREAPER : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	int GetNeedSoulCount(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46ae4a
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
};

class SK_SP_SOULREVOLVE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46ae96
	int GetVAL1(int in_SKLevel) const;
};

class SK_SP_SOULCOLLECT : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	int GetVAL1(int in_SKLevel) const;
};

class SK_SP_SOULEXPLOSION : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b1d
	int GetNeedSoulCount(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46aad3
	int GetVAL2(int in_SKLevel) const;
};

class SK_SP_SOULENERGY : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);  // 0x46b154
};

class SK_SP_KAUTE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469b82
	int GetNeedSoulCount(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46a82c
	int GetVAL2(int in_SKLevel) const;
};

class SK_ALL_PRONTERA_RECALL : public SK_ALL_MAPMOVE
{
public:
	// OFFSET: 0x00616EF5
	// FUNCTION: fn_13879
	virtual const int GetEfstID() { return 866; }
};

class SK_ALL_GLASTHEIM_RECALL : public SK_ALL_MAPMOVE
{
public:
	// OFFSET: 0x00616EDD
	// FUNCTION: fn_13875
	virtual const int GetEfstID() { return 943; }
};

class SK_ALL_THANATOS_RECALL : public SK_ALL_MAPMOVE
{
public:
	// OFFSET: 0x00616EFB
	// FUNCTION: fn_13880
	virtual const int GetEfstID() { return 945; }
};

class SK_ALL_LIGHTHALZEN_RECALL : public SK_ALL_MAPMOVE
{
public:
	// OFFSET: 0x00616EE9
	// FUNCTION: fn_13877
	virtual const int GetEfstID() { return 998; }
};

class SK_SU_BASIC_SKILL : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);  // 0x4667de
};

class SK_SU_BITE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x466840
};

class SK_SU_HIDE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x4668a5
};

class SK_SU_SCRATCH : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x466840
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
};

class SK_SU_STOOP : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x4668a5
	int GetLifeTime(int in_SKLevel) const;
	int GetPercent(int in_SKLevel) const;
};

class SK_SU_LOPE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46690a
	int GetDistance(int in_SKLevel) const;  // 0x4659cd: how far the leap goes; name ours
};

class SK_SU_SPRITEMABLE : public CSkillTypeInfo2
{
public:
	int GetPlusMaxHP(int in_SKLevel) const;
	int GetPlusMaxSP(int in_SKLevel) const;
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);  // 0x4669d7
};

class SK_SU_POWEROFLAND : public SKill_Ocean_Series
{
public:
	int GetPlusPercent(int in_SKLevel) const;
	int GetSeriesPlusPercent(int in_SKLevel) const;
	virtual int OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3);
};

class SK_SU_SV_STEMSPEAR : public SKill_Ocean_Series
{
public:
	virtual int OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3);
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	bool IsRepeatSkill(int in_SKLevel) const;
};

class SK_SU_CN_POWDERING : public SKill_Ocean_Series
{
public:
	virtual int OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x4665bc
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	int GetSpeedPercent(int in_SKLevel) const;
	int GetPercent(int in_SKLevel) const;
};

class SK_SU_CN_METEOR : public SKill_Ocean_Series
{
public:
	virtual int OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3);
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
	int GetVAL4(int in_SKLevel) const;
	struct SCell
	{
		short x;
		short y;
	};
	SCell GetRandomCell(int in_SKLevel) const;
	int GetCurseTime(int in_SKLevel) const;
};

class SK_SU_SV_ROOTTWIST : public SKill_Ocean_Series
{
public:
	virtual int OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3);
	int GetVAL1(int in_SKLevel) const;
	int GetMaxTargetCount(int in_SKLevel) const;
};

class SK_SU_POWEROFLIFE : public SKill_Animal_Series
{
public:
	int GetPlusAmount(int in_SKLevel) const;
	int GetSeriesPlusPercent(int in_SKLevel) const;
	virtual int OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3);
};

class SK_SU_SCAROFTAROU : public SKill_Animal_Series
{
public:
	virtual int OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3);
	int GetVAL1(int in_SKLevel) const;
	bool IsRepeatSkill(int in_SKLevel) const;
};

class SK_SU_PICKYPECK : public SKill_Animal_Series
{
public:
	virtual int OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3);
	int GetHPPercent(int in_SKLevel) const;
	bool IsRepeatSkill(int in_SKLevel) const;
};

class SK_SU_ARCLOUSEDASH : public SKill_Animal_Series
{
public:
	virtual int OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x466537
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
};

class SK_SU_LUNATICCARROTBEAT : public SKill_Animal_Series
{
public:
	virtual int OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x4666d3
	int GetVAL1(int in_SKLevel) const;
	int GetStunTime(int in_SKLevel) const;
};

class SK_SU_POWEROFSEA : public SKill_Sea_Series
{
public:
	int GetPlusPercent(int in_SKLevel) const;
	int GetSeriesPlusPercent(int in_SKLevel) const;
	virtual int OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3);
};

class SK_SU_TUNABELLY : public SKill_Sea_Series
{
public:
	virtual int OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x4666fa
	int GetVAL1(int in_SKLevel) const;
};

class SK_SU_TUNAPARTY : public SKill_Sea_Series
{
public:
	virtual int OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x466754
};

class SK_SU_BUNCHOFSHRIMP : public SKill_Sea_Series
{
public:
	virtual int OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46655f
	int GetVAL1(int in_SKLevel) const;
	int GetHealLevel(int in_SKLevel) const;
	int GetHealPercent(int in_SKLevel) const;
};

class SK_SU_FRESHSHRIMP : public SKill_Sea_Series
{
public:
	virtual int OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x466619
	int GetVAL1(int in_SKLevel) const;
};

class SK_SU_CN_METEOR2 : public CSkillTypeInfo2
{
};

class SK_SU_SOULATTACK : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);  // 0x466975
	// OFFSET: 0x00616ECB
	// FUNCTION: fn_13873
	virtual short GetAttackRange(int level) { return 14; }
};

class SK_SU_POWEROFFLOCK : public SKill_Animal_Series
{
public:
	virtual int OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3);
	int GetVAL1(int in_SKLevel) const;
};

class SK_SU_SVG_SPIRIT : public SKill_Animal_Series
{
public:
	virtual int OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3);
};

class SK_SU_HISS : public SKill_Animal_Series
{
public:
	virtual int OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3);
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	int GetNoticeTime(int in_SKLevel) const;
	int GetPercent(int in_SKLevel) const;
};

class SK_SU_NYANGGRASS : public SKill_Ocean_Series
{
public:
	virtual int OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3);
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
};

class SK_SU_GROOMING : public SKill_Sea_Series
{
public:
	virtual int OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3);
	int GetVAL1(int in_SKLevel) const;
	int GetPercent(int in_SKLevel) const;
};

class SK_SU_PURRING : public SKill_Sea_Series
{
public:
	virtual int OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3);
	int GetVAL1(int in_SKLevel) const;
};

class SK_SU_SHRIMPARTY : public SKill_Sea_Series
{
public:
	virtual int OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3);
	int GetVAL1(int in_SKLevel) const;
	int GetPercent(int in_SKLevel) const;
};

class SK_SU_SPIRITOFLIFE : public SKill_Animal_Series
{
public:
	virtual int OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3);
	static float GetATKRate(CPC* in_cpPC);  // name ours
};

class SK_SU_MEOWMEOW : public SKill_Ocean_Series
{
public:
	virtual int OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3);
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
};

class SK_SU_SPIRITOFLAND : public SKill_Ocean_Series
{
public:
	virtual int OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3);
};

class SK_SU_CHATTERING : public SKill_Ocean_Series
{
public:
	virtual int OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3);
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
};

class SK_SU_SPIRITOFSEA : public SKill_Sea_Series
{
public:
	int GetReducePostDelay(int in_SKLevel) const;
	virtual int OnSeriesMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3);
};

class SK_ALL_ASSISTANT_VENDING : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46c756
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46c6b4
	int GetVAL1(int in_SKLevel) const;
};

class SK_ALL_ASSISTANT_BUYING : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46c756
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x46c612
	int GetVAL1(int in_SKLevel) const;
};

class SK_WE_CALLALLFAMILY : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46c756
};

class SK_WE_ONEFOREVER : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46c756
};

class SK_WE_CHEERUP : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46c756
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
};

class SK_CG_SPECIALSINGER : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x4668a5
	// FOLDED: fn_14106
	virtual int IsAvailableJob(short job) { return job == JT_BARD || job == JT_DANCER; }
};

class SK_AB_VITUPERATUM : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46c756
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x665f09
	virtual std::pair<bool, int> IsSpellConditionGratify2nd(CCharacter* ch, CCharacter* target, const int level,
		const int par) const;  // 0x665b15
	int GetVAL1(int in_SKLevel) const;
};

class SK_AB_CONVENIO : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46c756
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // 0x665dde
};

class SK_SYS_THIRDJOBLV : public CSkillTypeInfo2
{
};
