// The skills ASB6 has with numbers in the code and ASB7 reads from the skill script (41 classes: the version is 2, the old
// Init, costs and levels are gone). Each old header includes this one in an ASB7 build. Read from ASB7's virtual tables;
// the functions are in SkillTypeInfoScriptAsb7.inc.
#pragma once

#include "AegisBuilds.h"

#include "Skills/SkillTypeInfoAsb7.h"

// 0x4668a5
class SK_BA_APPLEIDUN : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x4668a5
	// OFFSET: 0x0061BCE2
	// FUNCTION: fn_14105
	virtual int IsAvailableJob(short job) { return job == JT_BARD; }
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
	int GetVAL4(int in_SKLevel) const;
};

// 0x4668a5
class SK_BA_ASSASSINCROSS : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x4668a5
	// FOLDED: fn_14105
	virtual int IsAvailableJob(short job) { return job == JT_BARD; }
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
};

// 0x4668a5, the condition 0x6622f7
class SK_BA_DISSONANCE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x4668a5
	// FOLDED: fn_14105
	virtual int IsAvailableJob(short job) { return job == JT_BARD; }
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetVAL1(int in_SKLevel) const;
};

// 0x4668a5
class SK_BA_POEMBRAGI : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x4668a5
	// FOLDED: fn_14105
	virtual int IsAvailableJob(short job) { return job == JT_BARD; }
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
	int GetVAL4(int in_SKLevel) const;
};

// 0x4668a5
class SK_BA_WHISTLE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x4668a5
	// FOLDED: fn_14105
	virtual int IsAvailableJob(short job) { return job == JT_BARD; }
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
	int GetVAL4(int in_SKLevel) const;
};

// 0x4668a5, the condition 0x662414
class SK_BD_ADAPTATION : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x4668a5
	// OFFSET: 0x0061BCF3
	// FUNCTION: fn_14106
	virtual int IsAvailableJob(short job) { return job == JT_BARD || job == JT_DANCER; }
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
};

// 0x4668a5, the condition 0x662428
class SK_BD_DRUMBATTLEFIELD : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x4668a5
	// FOLDED: fn_14106
	virtual int IsAvailableJob(short job) { return job == JT_BARD || job == JT_DANCER; }
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
	int GetVAL4(int in_SKLevel) const;
};

// 0x4668a5, the condition 0x662428
class SK_BD_ETERNALCHAOS : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x4668a5
	// FOLDED: fn_14106
	virtual int IsAvailableJob(short job) { return job == JT_BARD || job == JT_DANCER; }
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
};

// 0x4668a5, the condition 0x662428
class SK_BD_INTOABYSS : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x4668a5
	// FOLDED: fn_14106
	virtual int IsAvailableJob(short job) { return job == JT_BARD || job == JT_DANCER; }
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
};

// 0x4668a5, the condition 0x662428
class SK_BD_LULLABY : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x4668a5
	// FOLDED: fn_14106
	virtual int IsAvailableJob(short job) { return job == JT_BARD || job == JT_DANCER; }
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
};

// 0x4668a5, the condition 0x662428
class SK_BD_RICHMANKIM : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x4668a5
	// FOLDED: fn_14106
	virtual int IsAvailableJob(short job) { return job == JT_BARD || job == JT_DANCER; }
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
};

// 0x4668a5, the condition 0x662428
class SK_BD_RINGNIBELUNGEN : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x4668a5
	// FOLDED: fn_14106
	virtual int IsAvailableJob(short job) { return job == JT_BARD || job == JT_DANCER; }
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
};

// 0x4668a5, the condition 0x662428
class SK_BD_ROKISWEIL : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x4668a5
	// FOLDED: fn_14106
	virtual int IsAvailableJob(short job) { return job == JT_BARD || job == JT_DANCER; }
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
};

// 0x4668a5, the condition 0x662428
class SK_BD_SIEGFRIED : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x4668a5
	// FOLDED: fn_14106
	virtual int IsAvailableJob(short job) { return job == JT_BARD || job == JT_DANCER; }
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
	int GetVAL4(int in_SKLevel) const;
};

// 0x4668a5, the condition 0x662414
class SK_DC_DONTFORGETME : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x4668a5
	// FOLDED: fn_14113
	virtual int IsAvailableJob(short job) { return job == JT_DANCER; }
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
	int GetVAL4(int in_SKLevel) const;
};

// 0x4668a5, the condition 0x662414
class SK_DC_FORTUNEKISS : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x4668a5
	// FOLDED: fn_14113
	virtual int IsAvailableJob(short job) { return job == JT_DANCER; }
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
	int GetVAL4(int in_SKLevel) const;
};

// 0x4668a5, the condition 0x662414
class SK_DC_HUMMING : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x4668a5
	// FOLDED: fn_14113
	virtual int IsAvailableJob(short job) { return job == JT_DANCER; }
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
};

// 0x4668a5, the condition 0x662414
class SK_DC_SERVICEFORYOU : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x4668a5
	// FOLDED: fn_14113
	virtual int IsAvailableJob(short job) { return job == JT_DANCER; }
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
	int GetVAL4(int in_SKLevel) const;
};

// 0x4668a5, the condition 0x662414
class SK_DC_UGLYDANCE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x4668a5
	// FOLDED: fn_14113
	virtual int IsAvailableJob(short job) { return job == JT_DANCER; }
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
};

// 0x466840, the condition 0x662372
class SK_BA_MUSICALSTRIKE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x466840
	int GetNeedArrowCount(int in_SKLevel) const;
	// FOLDED: fn_14105
	virtual int IsAvailableJob(short job) { return job == JT_BARD; }
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};

// 0x466840, the condition 0x6623dc
class SK_BA_PANGVOICE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x466840
	// FOLDED: fn_14105
	virtual int IsAvailableJob(short job) { return job == JT_BARD; }
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
};

// 0x466840, the condition 0x66247b
class SK_DC_THROWARROW : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x466840
	int GetNeedArrowCount(int in_SKLevel) const;
	// FOLDED: fn_14113
	virtual int IsAvailableJob(short job) { return job == JT_DANCER; }
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};

// 0x466840, the condition 0x6623dc
class SK_DC_WINKCHARM : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x466840
	// FOLDED: fn_14113
	virtual int IsAvailableJob(short job) { return job == JT_DANCER; }
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
};

// 0x466840
class SK_RG_BACKSTAP : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x466840
	// FOLDED: fn_14133
	virtual int IsAvailableJob(short job) { return job == JT_ROGUE; }
	int GetVAL1(int in_SKLevel) const;
};

// 0x464aa7, the condition 0x468c08
class SK_GS_DUST : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x464aa7
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetVAL1(int in_SKLevel) const;
};

// 0x464aa7, the condition 0x468c7e
class SK_GS_FULLBUSTER : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x464aa7
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetVAL1(int in_SKLevel) const;
};

// 0x464aa7, the condition 0x468e82
class SK_GS_PIERCINGSHOT : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x464aa7
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
};

// 0x464aa7, the condition 0x468f1b
class SK_GS_RAPIDSHOWER : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x464aa7
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};

// 0x464aa7, the condition 0x468f91
class SK_GS_SPREADATTACK : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x464aa7
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetVAL1(int in_SKLevel) const;
};

// 0x464aa7, the condition 0x469025
class SK_GS_TRACKING : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x464aa7
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};

// 0x464aa7
class SK_KN_BOWLINGBASH : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x464aa7
	// OFFSET: 0x0061BE33
	// FUNCTION: fn_14121
	virtual int IsAvailableJob(short job) { return job == JT_KNIGHT; }
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
};

// 0x469ab8, the condition 0x468d69
class SK_GS_MADNESSCANCEL : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469ab8
	int GetNeedCoinCount(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetVAL1(int in_SKLevel) const;
	int GetVAL3(int in_SKLevel) const;
	int GetVAL4(int in_SKLevel) const;
};

// 0x469ab8, the condition 0x468e25
class SK_GS_MAGICALBULLET : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469ab8
	int GetNeedCoinCount(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetVAL1(int in_SKLevel) const;
};

// 0x469a4d, the condition 0x468cf3
class SK_GS_GROUNDDRIFT : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x469a4d
	// FOLDED: fn_03031
	virtual void Init() { m_GNDRange = 1; }
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetVAL2(int in_SKLevel) const;
	int GetVAL1(int in_SKLevel) const;
};

// 0x469a1b
class SK_GS_CHAINACTION : public CSkillTypeInfo2
{
public:
	int GetSuccessPercent(int in_SKLevel) const;
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
};

// 0x662fbf
class SK_BA_MUSICALLESSON : public CSkillTypeInfo2
{
public:
	int GetPlusHP(int in_SKLevel) const;
	int GetPlusATK(const int in_SKLevel) const;  // 0x66179b; both names ours, from the use
	int GetPlusASPD(const int in_SKLevel) const;  // 0x66171f
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	// FOLDED: fn_14105
	virtual int IsAvailableJob(short job) { return job == JT_BARD; }
};

// 0x6635bf
class SK_DC_DANCINGLESSON : public CSkillTypeInfo2
{
public:
	int GetPlusSP(int in_SKLevel) const;
	int GetPlusATK(const int in_SKLevel) const;  // names ours, from the use
	int GetPlusCRI(const int in_SKLevel) const;  // 0x464839
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	// OFFSET: 0x0061BD90
	// FUNCTION: fn_14113
	virtual int IsAvailableJob(short job) { return job == JT_DANCER; }
};

// 0x65b9cd
class SK_BD_ENCORE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	// FOLDED: fn_14106
	virtual int IsAvailableJob(short job) { return job == JT_BARD || job == JT_DANCER; }
};

// 0x46489c, the condition 0x464861
class SK_MO_BLADESTOP : public CSkillTypeInfo2
{
public:
	int GetNeedSpiritCount(int in_SKLevel) const;
	int GetHoldTime(int in_SKLevel) const;  // name ours
	int GetReadyTime(int in_SKLevel) const;  // 0x464839, name ours
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};

// 0x464922
class SK_MO_FINGEROFFENSIVE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	int GetVAL1(int in_SKLevel) const;
};

// 0x571c7b
class SK_MS_BOWLINGBASH : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
};

