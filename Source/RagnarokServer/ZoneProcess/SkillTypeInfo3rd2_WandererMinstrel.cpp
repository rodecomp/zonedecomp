// SkillTypeInfo3rd2_WandererMinstrel.obj: the Wanderer's and Minstrel's skills' value tables (read once from the skill
// script), cast conditions, OnMsg, Init and the Chorus/Reverberation helpers (base build PDB). The cpSK_X globals, the
// other skills' Init and OnMsg (SkillTypeBaseInfo, other units).

#include "AegisChanges.h"
#include "GameNames.h"
#include <vector>
#include <utility>
#include "PC.h"
#include "Actor.h"
#include "SkillTypeInfo2.h"
#include "SkillTypeInfoMgr.h"
#include "Character.h"
#include "CharacterMgr.h"
#include "Skill.h"
#include "CInstantVar.h"
#include "FactorVAR.h"
#include "PCSkill.h"
#include "PartyBookingPacket.h"
#include "PC_SKILL_INFO.h"
#include "MSG_TYPE.h"
#include "ZoneEnums.h"
#include "CITP.h"
#include "IVItItem.h"
#include "ZoneProcessStuff.h"
#include "MapRes.h"
#include "SectionMgr.h"
#include "Skills/SK_WM_VOICEOFSIREN.h"
#include "Skills/SK_WM_METALICSOUND.h"
#include "Skills/SK_WM_DOMINION_IMPULSE.h"
#include "Skills/SK_MI_ECHOSONG.h"
#include "Skills/SK_MI_HARMONIZE.h"
#include "Skills/SK_MI_RUSH_WINDMILL.h"
#include "Skills/SK_WA_MOONLIT_SERENADE.h"
#include "Skills/SK_WA_SWING_DANCE.h"
#include "Skills/SK_WA_SYMPHONY_OF_LOVER.h"
#include "Skills/SK_WM_BEYOND_OF_WARCRY.h"
#include "Skills/SK_WM_CHORUS.h"
#include "Skills/SK_WM_DANCE_WITH_WUG.h"
#include "Skills/SK_WM_DEADHILLHERE.h"
#include "Skills/SK_WM_GLOOMYDAY.h"
#include "Skills/SK_WM_GREAT_ECHO.h"
#include "Skills/SK_WM_LERADS_DEW.h"
#include "Skills/SK_WM_LESSON.h"
#include "Skills/SK_WM_LULLABY_DEEPSLEEP.h"
#include "Skills/SK_WM_MELODYOFSINK.h"
#include "Skills/SK_WM_POEMOFNETHERWORLD.h"
#include "Skills/SK_WM_RANDOMIZESPELL.h"
#include "Skills/SK_WM_REVERBERATION.h"
#include "Skills/SK_WM_SATURDAY_NIGHT_FEVER.h"
#include "Skills/SK_WM_SEVERE_RAINSTORM.h"
#include "Skills/SK_WM_SIRCLEOFNATURE.h"
#include "Skills/SK_WM_SONG_OF_MANA.h"
#include "Skills/SK_WM_SOUND_OF_DESTRUCTION.h"
#include "Skills/SK_WM_UNLIMITED_HUMMING_VOICE.h"
#include "Skills/SK_SC_BLOODYLUST.h"
#include "Skills/SK_SC_CHAOSPANIC.h"
#include "Skills/SK_SC_MAELSTROM.h"
#include "Skills/SK_SC_MANHOLE.h"
#include "Skills/SK_SC_DIMENSIONDOOR.h"
#include "Skills/SK_AB_EPICLESIS.h"



void SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS(CPC* const, int SKID, int Class);
void SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(CPC* const, int SKID, int ITID, int Count);

// OFFSET: 0x0067778C
// FUNCTION: fn_15780
int SK_WA_SWING_DANCE::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006769B4
// FUNCTION: fn_15751
int SK_WA_SWING_DANCE::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ApplyRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00677808
// FUNCTION: fn_15781
int SK_WA_SYMPHONY_OF_LOVER::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00676A30
// FUNCTION: fn_15752
int SK_WA_SYMPHONY_OF_LOVER::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ApplyRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00677710
// FUNCTION: fn_15779
int SK_WM_LESSON::GetIncMSPamount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* IncMSPamountTbl = (STRUCT_SK_INTVALUE*)GetInfo(10009);
	return (IncMSPamountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00676558
// FUNCTION: fn_15742
int SK_WM_METALICSOUND::GetATKCnt(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ATKCntTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (ATKCntTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00677AF0
// FUNCTION: fn_15787
int SK_WM_REVERBERATION::GetLifeTime(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00677000
// FUNCTION: fn_15764
int SK_WM_DOMINION_IMPULSE::GetApplyRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006780EE
// FUNCTION: fn_15799
int SK_WM_SEVERE_RAINSTORM::GetTotalAtkCnt(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* TotalAtkCntTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (TotalAtkCntTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00677A74
// FUNCTION: fn_15786
int SK_WM_POEMOFNETHERWORLD::GetLifeTime(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00677694
// FUNCTION: fn_15778
int SK_WM_POEMOFNETHERWORLD::GetEFSTLifeTime(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTimeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (EFSTLifeTimeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006766CC
// FUNCTION: fn_15745
int SK_WM_VOICEOFSIREN::GetApplyEFSTRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyEFSTRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ApplyEFSTRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00677618
// FUNCTION: fn_15777
int SK_WM_VOICEOFSIREN::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00677F7A
// FUNCTION: fn_15796
int SK_WM_DEADHILLHERE::GetSuccessPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* SuccessPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (SuccessPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00678072
// FUNCTION: fn_15798
int SK_WM_DEADHILLHERE::GetTargetReduceSPpercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* TargetReduceSPpercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (TargetReduceSPpercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00676650
// FUNCTION: fn_15744
int SK_WM_LULLABY_DEEPSLEEP::GetApplyEFSTRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyEFSTRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyEFSTRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00677428
// FUNCTION: fn_15773
int SK_WM_LULLABY_DEEPSLEEP::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00677520
// FUNCTION: fn_15775
int SK_WM_SIRCLEOFNATURE::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00677E82
// FUNCTION: fn_15794
int SK_WM_SIRCLEOFNATURE::GetReduceSPamountPerSecond(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceSPamountPerSecondTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ReduceSPamountPerSecondTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00677D0E
// FUNCTION: fn_15791
int SK_WM_SIRCLEOFNATURE::GetRecoveryHPamountPerSecond(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* RecoveryHPamountPerSecondTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (RecoveryHPamountPerSecondTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00676E10
// FUNCTION: fn_15760
int SK_WM_SIRCLEOFNATURE::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10029);
	return (ApplyRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00677C92
// FUNCTION: fn_15790
int SK_WM_RANDOMIZESPELL::GetRandomSKspellLevel(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* RandomSKspellLevelTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (RandomSKspellLevelTbl)->value.GetValue(in_SKLevel - 1);
}

int SK_WM_RANDOMIZESPELL::GetRandomSKID(void) const
{
	static const int ActorTargetSkillTbl[9] = { 0x0b, 0x0d, 0x13, 0x11, 0x14, 0x0e, 0x0f, 0x56, 0x54 };
	static const int GroundTargetSkillTbl[7] = { 0x0c, 0x12, 0x15, 0x50, 0x53, 0x55, 0x59 };
	if (GetServerRandom(0, 20000) % 100 < 60)
		return ActorTargetSkillTbl[(unsigned)GetServerRandom(0, 20000) % 9];
	return GroundTargetSkillTbl[(unsigned)GetServerRandom(0, 20000) % 7];
}

// OFFSET: 0x00677BE8
// FUNCTION: fn_15789
int SK_WM_RANDOMIZESPELL::GetRandomSKID(CMapRes* in_cpMapRes, int in_ObjectType) const
{
	static const int ActorTargetSkillTbl[9] = { 0x0b, 0x0d, 0x13, 0x11, 0x14, 0x0e, 0x0f, 0x56, 0x54 };
	static const int GroundTargetSkillTbl[7] = { 0x0c, 0x12, 0x15, 0x50, 0x53, 0x55, 0x59 };
	if (in_cpMapRes == NULL)
		return 0;
	if (GetServerRandom(0, 20000) % 100 < 60)
	{
		unsigned int index = (unsigned)GetServerRandom(0, 20000) % 9;
		for (unsigned int i = 1; i <= 9; ++i, ++index)
		{
			if (index >= 9)
				index = 0;
			const int SKID = ActorTargetSkillTbl[index];
			if (in_cpMapRes->IsPropertyBlockSkill(SKID, in_ObjectType) == false)
				return SKID;
		}
	}
	else
	{
		unsigned int index = (unsigned)GetServerRandom(0, 20000) % 7;
		for (unsigned int i = 1; i <= 7; ++i, ++index)
		{
			if (index >= 7)
				index = 0;
			const int SKID = GroundTargetSkillTbl[index];
			if (in_cpMapRes->IsPropertyBlockSkill(SKID, in_ObjectType) == false)
				return SKID;
		}
	}
	return 0;
}

// OFFSET: 0x00677E06
// FUNCTION: fn_15793
int SK_WM_GLOOMYDAY::GetReduceAvoidanceAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceAvoidanceAmountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ReduceAvoidanceAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00677D8A
// FUNCTION: fn_15792
int SK_WM_GLOOMYDAY::GetReduceASPDpercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ReduceASPDpercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ReduceASPDpercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006773AC
// FUNCTION: fn_15772
int SK_WM_GLOOMYDAY::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067759C
// FUNCTION: fn_15776
int SK_WM_SONG_OF_MANA::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00676E8C
// FUNCTION: fn_15761
int SK_WM_SONG_OF_MANA::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ApplyRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00677330
// FUNCTION: fn_15771
int SK_WM_DANCE_WITH_WUG::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00676B28
// FUNCTION: fn_15754
int SK_WM_DANCE_WITH_WUG::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ApplyRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00677238
// FUNCTION: fn_15769
int SK_MI_RUSH_WINDMILL::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006768BC
// FUNCTION: fn_15749
int SK_MI_RUSH_WINDMILL::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (ApplyRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00677140
// FUNCTION: fn_15767
int SK_MI_ECHOSONG::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00676840
// FUNCTION: fn_15748
int SK_MI_ECHOSONG::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (ApplyRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006771BC
// FUNCTION: fn_15768
int SK_MI_HARMONIZE::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006765D4
// FUNCTION: fn_15743
int SK_MI_HARMONIZE::GetAllStatReduceAmount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* StaticStatusAmountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (StaticStatusAmountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006772B4
// FUNCTION: fn_15770
int SK_WA_MOONLIT_SERENADE::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00676938
// FUNCTION: fn_15750
int SK_WA_MOONLIT_SERENADE::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (ApplyRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00676F08
// FUNCTION: fn_15762
int SK_WM_SOUND_OF_DESTRUCTION::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006774A4
// FUNCTION: fn_15774
int SK_WM_SATURDAY_NIGHT_FEVER::GetEFSTLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* EFSTLifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (EFSTLifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00676D94
// FUNCTION: fn_15759
int SK_WM_SATURDAY_NIGHT_FEVER::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ApplyRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00677900
// FUNCTION: fn_15783
int SK_WM_LERADS_DEW::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00676C9C
// FUNCTION: fn_15757
int SK_WM_LERADS_DEW::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ApplyRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00677B6C
// FUNCTION: fn_15788
int SK_WM_LERADS_DEW::GetPlusMHPamount(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* PlusMHPamountTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10029);
	return (PlusMHPamountTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x0067797C
// FUNCTION: fn_15784
int SK_WM_MELODYOFSINK::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00676D18
// FUNCTION: fn_15758
int SK_WM_MELODYOFSINK::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ApplyRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00677FF6
// FUNCTION: fn_15797
int SK_WM_MELODYOFSINK::GetSuccessPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* SuccessPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (SuccessPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00677884
// FUNCTION: fn_15782
int SK_WM_BEYOND_OF_WARCRY::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00676AAC
// FUNCTION: fn_15753
int SK_WM_BEYOND_OF_WARCRY::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ApplyRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00677EFE
// FUNCTION: fn_15795
int SK_WM_BEYOND_OF_WARCRY::GetSuccessPercent(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* SuccessPercentTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10028);
	return (SuccessPercentTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x006779F8
// FUNCTION: fn_15785
int SK_WM_UNLIMITED_HUMMING_VOICE::GetLifeTM(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* LifeTMTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (LifeTMTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00676F84
// FUNCTION: fn_15763
int SK_WM_UNLIMITED_HUMMING_VOICE::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10010);
	return (ApplyRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00676C20
// FUNCTION: fn_15756
int SK_WM_GREAT_ECHO::GetApplyRadiusRange(int in_SKLevel) const
{
	static STRUCT_SK_INTVALUE* ApplyRadiusRangeTbl = (STRUCT_SK_INTVALUE*)this->GetInfo(10009);
	return (ApplyRadiusRangeTbl)->value.GetValue(in_SKLevel - 1);
}

// OFFSET: 0x00678884
// FUNCTION: fn_15815
int SK_WA_SWING_DANCE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, int skLevel, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CITP* itp = ((CPC*)ch)->GetITPEquipedWeapon();
		if (itp != NULL && 14 == itp->GetClass())
			return 1;
		SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS((CPC*)ch, SKID_WA_SWING_DANCE, WEAPONTYPE_WHIP);
		result = 70;
		return 0;
	}
	return 1;
}

// OFFSET: 0x006788D6
// FUNCTION: fn_15816
int SK_WA_SYMPHONY_OF_LOVER::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, int skLevel, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CITP* itp = ((CPC*)ch)->GetITPEquipedWeapon();
		if (itp != NULL && 14 == itp->GetClass())
			return 1;
		SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS((CPC*)ch, SKID_WA_SYMPHONY_OF_LOVER, WEAPONTYPE_WHIP);
		result = 70;
		return 0;
	}
	return 1;
}

// OFFSET: 0x00678832
// FUNCTION: fn_15814
int SK_WA_MOONLIT_SERENADE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, int skLevel, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CITP* itp = ((CPC*)ch)->GetITPEquipedWeapon();
		if (itp != NULL && 14 == itp->GetClass())
			return 1;
		SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS((CPC*)ch, SKID_WA_MOONLIT_SERENADE, WEAPONTYPE_WHIP);
		result = 70;
		return 0;
	}
	return 1;
}

// OFFSET: 0x006787E0
// FUNCTION: fn_15813
int SK_MI_RUSH_WINDMILL::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, int skLevel, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CITP* itp = ((CPC*)ch)->GetITPEquipedWeapon();
		if (itp != NULL && 13 == itp->GetClass())
			return 1;
		SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS((CPC*)ch, SKID_MI_RUSH_WINDMILL, WEAPONTYPE_INSTRUMENT);
		result = 70;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0067873C
// FUNCTION: fn_15811
int SK_MI_ECHOSONG::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, int skLevel, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CITP* itp = ((CPC*)ch)->GetITPEquipedWeapon();
		if (itp != NULL && 13 == itp->GetClass())
			return 1;
		SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS((CPC*)ch, SKID_MI_ECHOSONG, WEAPONTYPE_INSTRUMENT);
		result = 70;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0067878E
// FUNCTION: fn_15812
int SK_MI_HARMONIZE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, int skLevel, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CITP* itp = ((CPC*)ch)->GetITPEquipedWeapon();
		if (itp != NULL && 13 == itp->GetClass())
			return 1;
		SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS((CPC*)ch, SKID_MI_HARMONIZE, WEAPONTYPE_INSTRUMENT);
		result = 70;
		return 0;
	}
	return 1;
}

// OFFSET: 0x00678D09
// FUNCTION: fn_15823
int SK_WM_SIRCLEOFNATURE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, int skLevel, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CITP* itp = ((CPC*)ch)->GetITPEquipedWeapon();
		if (itp != NULL && (13 == itp->GetClass() || 14 == itp->GetClass()))
			return 1;
		SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS((CPC*)ch, SKID_WM_SIRCLEOFNATURE, WEAPONTYPE_INSTRUMENT);
		result = 70;
		return 0;
	}
	return 1;
}

// OFFSET: 0x00678D6E
// FUNCTION: fn_15824
int SK_WM_VOICEOFSIREN::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, int skLevel, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CITP* itp = ((CPC*)ch)->GetITPEquipedWeapon();
		if (itp != NULL && (13 == itp->GetClass() || 14 == itp->GetClass()))
			return 1;
		SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS((CPC*)ch, SKID_WM_VOICEOFSIREN, WEAPONTYPE_INSTRUMENT);
		result = 70;
		return 0;
	}
	return 1;
}

// OFFSET: 0x00678B40
// FUNCTION: fn_15820
int SK_WM_LULLABY_DEEPSLEEP::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, int skLevel, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CITP* itp = ((CPC*)ch)->GetITPEquipedWeapon();
		if (itp != NULL && (13 == itp->GetClass() || 14 == itp->GetClass()))
			return 1;
		SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS((CPC*)ch, SKID_WM_LULLABY_DEEPSLEEP, WEAPONTYPE_INSTRUMENT);
		result = 70;
		return 0;
	}
	return 1;
}

// OFFSET: 0x00678A8C
// FUNCTION: fn_15819
int SK_WM_GLOOMYDAY::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, int skLevel, int& result) const
{
	if (target == NULL)
		return 0;
	if (ch->GetType() != PC_TYPE)
		return 0;
	if (ch->GetType() != PC_TYPE)
		return 0;
	CITP* itp = ((CPC*)ch)->GetITPEquipedWeapon();
	if (itp != NULL && (13 == itp->GetClass() || 14 == itp->GetClass()))
	{
		if (ch->IsItPossible(0) || ch == target || ((CPC*)ch)->IsMyPartyMember(target->GetAccountID()))
			return 1;
		result = 11;
		return 0;
	}
	SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS((CPC*)ch, SKID_WM_GLOOMYDAY, WEAPONTYPE_INSTRUMENT);
	result = 70;
	return 0;
}

// 0x664498, as SkillTypeInfoScriptAsb7.inc has it: cause 91, the number of arrows
// OFFSET: 0x00664498
// FUNCTION: fn_15151
static void SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ARROWS(CPC* const in_cpPlayer, int in_SKID, int in_Count)
{
#pragma pack(push, 1)
	struct
	{
		short PacketType;
		unsigned short SKID;
		int NUM;
		int itemID;
		unsigned char result;
		unsigned char cause;
	} packet = { 0 };
#pragma pack(pop)
	packet.PacketType = HEADER_ZC_ACK_TOUSESKILL;
	packet.SKID = (unsigned short)in_SKID;
	packet.NUM = in_Count;
	packet.result = 0;
	packet.cause = 91;
	in_cpPlayer->Send(sizeof(packet), (char*)&packet);
}
// OFFSET: 0x00678C5A
// FUNCTION: fn_15822
int SK_WM_SEVERE_RAINSTORM::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, int skLevel, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CITP* itp = ((CPC*)ch)->GetITPEquipedWeapon();
		if (itp != NULL && (itp->GetClass() == WEAPONTYPE_BOW || itp->GetClass() == WEAPONTYPE_WHIP || itp->GetClass() == WEAPONTYPE_INSTRUMENT))
		{
			IVItItem* arrow = ((CPC*)ch)->m_pcitemInventoryMgr.GetEquipedArrow();
			if (arrow == NULL || arrow->m_count < 20)
			{
				result = 3;
				return 0;
			}
			if (arrow->m_count == 20)  // 0x678cc8: one arrow has to stay
			{
				SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ARROWS((CPC*)ch, SKID_WM_SEVERE_RAINSTORM, 21);
				result = 70;
				return 0;
			}
			return 1;
		}
		result = 6;
		return 0;
	}
	result = 10;
	return 0;
}

// OFFSET: 0x00678BA5
// FUNCTION: fn_15821
int SK_WM_POEMOFNETHERWORLD::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, int skLevel, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CITP* itp = ((CPC*)ch)->GetITPEquipedWeapon();
		if (itp == NULL || (13 != itp->GetClass() && 14 != itp->GetClass()))
		{
			SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS((CPC*)ch, SKID_WM_POEMOFNETHERWORLD, WEAPONTYPE_INSTRUMENT);
			result = 70;
		}
		else
		{
			if (ch->GetInstantVar(CInstantVar::WM_POEMOFNETHERWORLD_INSTALL_CNT) >= 5)
			{
				result = 19;
			}
			else
			{
				if (((CActor*)ch)->IsExistItem(0x2cf9, 1, true))
					return 1;
				SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_WM_POEMOFNETHERWORLD, 0x2cf9, 1);
				result = 70;
			}
		}
		return 0;
	}
	return 1;
}

// OFFSET: 0x00678928
// FUNCTION: fn_15817
int SK_WM_DEADHILLHERE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, int skLevel, int& result) const
{
	if (target == NULL || target->GetType() != PC_TYPE)
	{
		result = 11;
		return 0;
	}
	CITP* itp = ((CPC*)ch)->GetITPEquipedWeapon();
	if (itp != NULL && (13 == itp->GetClass() || 14 == itp->GetClass()))
	{
		int state = 0;
		target->GetParameterValue(VAR_STATE, state);
		if (state != 5)
		{
			result = 11;
			return 0;
		}
		if (ch->GetType() == PC_TYPE && !((CActor*)ch)->IsExistItem(0x1800, 1, true))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_WM_POEMOFNETHERWORLD, 0x1800, 1);
			result = 70;
			return 0;
		}
		return 1;
	}
	SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS((CPC*)ch, SKID_WM_DEADHILLHERE, WEAPONTYPE_INSTRUMENT);
	result = 70;
	return 0;
}


// --- Gratify2nd: the song group (checks the weapon, then defers to the chorus rule) ---

short GetThirdJobGroup(short job);

// CPC's job (+0x870), not declared in PC.h yet
#define AEGIS_WM_JOB(actor) ((unsigned short)static_cast<CPC*>(actor)->m_characterInfo.job)

namespace
{
// OFFSET: 0x0067707C
// FUNCTION: fn_15765
int GetCHORUSReduceSPAmount(int sp, int memberCount)
{
	const int percent = memberCount >= 5 ? 50 : memberCount * 10;
	return (int)((double)sp - (double)percent / 100.0 * (double)sp);
}
}

// OFFSET: 0x006770B4
// FUNCTION: fn_15766
int SK_WM_CHORUS::GetChorusMember(CPC* pc, std::vector<CPC*>& out) const
{
	for (std::list<unsigned long>::iterator it = pc->m_groupMember.begin(); it != pc->m_groupMember.end(); ++it)
	{
		CPC* member = (CPC*)CCharacterMgr::GetObj()->FindCharacter(*it, 0);
		if (member == NULL)
			continue;
		const int group = GetThirdJobGroup(AEGIS_WM_JOB(member));
		if (group != JT_MINSTREL && group != JT_WANDERER)
			continue;
		if (!pc->IsMyArea(member, 15))
			continue;
		if (member->IsDeadState())
			continue;
		out.push_back(member);
	}
	return (int)out.size();
}

// OFFSET: 0x00679282
// FUNCTION: fn_15827
void SK_WM_CHORUS::ReduceSPamount(int sp, const std::vector<CPC*>& members) const
{
	const int amount = GetCHORUSReduceSPAmount(sp, (int)members.size());
	for (std::vector<CPC*>::const_iterator it = members.begin(); it != members.end(); ++it)
		static_cast<CActor*>(*it)->ReduceSPByUseSkill(amount);
}

// OFFSET: 0x00678207
// FUNCTION: fn_15802
std::pair<bool, int> SK_WM_CHORUS::IsSpellConditionGratify2nd(CCharacter* ch, CCharacter* target, const int level, const int par) const
{
	if (ch->GetType() != PC_TYPE)
		return std::make_pair(false, 10);
	std::vector<CPC*> members;
	if (GetChorusMember((CPC*)ch, members) < 2)
		return std::make_pair(false, 17);
	const int need = GetCHORUSReduceSPAmount(par, (int)members.size());
	for (std::vector<CPC*>::iterator it = members.begin(); it != members.end(); ++it)
	{
		int sp = 0;
		(*it)->GetParameterValue(VAR_SP, sp);
		if (sp < need)
			return std::make_pair(false, 30);
	}
	return std::make_pair(true, 0);
}

#define AEGIS_WM_SONG_GRATIFY2ND(CLS, SKID) \
std::pair<bool, int> CLS::IsSpellConditionGratify2nd(CCharacter* ch, CCharacter* target, const int level, const int par) const \
{ \
	if (ch->GetType() != PC_TYPE) \
		return std::make_pair(false, 10); \
	CITP* itp = ((CPC*)ch)->GetITPEquipedWeapon(); \
	if (itp != NULL && (13 == itp->GetClass() || 14 == itp->GetClass())) \
		return SK_WM_CHORUS::IsSpellConditionGratify2nd(ch, target, level, par); \
	SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS((CPC*)ch, SKID, WEAPONTYPE_INSTRUMENT); \
	return std::make_pair(false, 70); \
}

// OFFSET: 0x00678175
// FUNCTION: fn_15801
// OFFSET: 0x006782C3
// FUNCTION: fn_15803
// OFFSET: 0x006783D0
// FUNCTION: fn_15805
// OFFSET: 0x00678462
// FUNCTION: fn_15806
// OFFSET: 0x006784F4
// FUNCTION: fn_15807
// OFFSET: 0x00678586
// FUNCTION: fn_15808
// OFFSET: 0x00678618
// FUNCTION: fn_15809
// OFFSET: 0x006786AA
// FUNCTION: fn_15810
AEGIS_WM_SONG_GRATIFY2ND(SK_WM_SONG_OF_MANA, 0x97b)
AEGIS_WM_SONG_GRATIFY2ND(SK_WM_DANCE_WITH_WUG, 0x97c)
AEGIS_WM_SONG_GRATIFY2ND(SK_WM_SOUND_OF_DESTRUCTION, 0x97d)
AEGIS_WM_SONG_GRATIFY2ND(SK_WM_SATURDAY_NIGHT_FEVER, 0x97e)
AEGIS_WM_SONG_GRATIFY2ND(SK_WM_LERADS_DEW, 0x97f)
AEGIS_WM_SONG_GRATIFY2ND(SK_WM_MELODYOFSINK, 0x980)
AEGIS_WM_SONG_GRATIFY2ND(SK_WM_BEYOND_OF_WARCRY, 0x981)
AEGIS_WM_SONG_GRATIFY2ND(SK_WM_UNLIMITED_HUMMING_VOICE, 0x982)

// FOLDED: fn_15421
void SK_WM_GREAT_ECHO::Init()
{
	m_GNDRange = 0;
}

// OFFSET: 0x0067816A
// FUNCTION: fn_15800
void SK_WM_SEVERE_RAINSTORM::Init()
{
	m_GNDRange = 5;
}

// OFFSET: 0x00678355
// FUNCTION: fn_15804
std::pair<bool, int> SK_WM_GREAT_ECHO::IsSpellConditionGratify2nd(CCharacter* ch, CCharacter* target, const int level, const int par) const
{
	if (ch->GetType() != PC_TYPE)
		return std::make_pair(false, 10);
	if (!((CActor*)ch)->IsExistItem(0x2cf9, 1, true))
	{
		SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM((CPC*)ch, SKID_WM_POEMOFNETHERWORLD, 0x2cf9, 1);
		return std::make_pair(false, 70);
	}
	return SK_WM_CHORUS::IsSpellConditionGratify2nd(ch, target, level, par);
}

// FOLDED: fn_15212
int SK_WM_GREAT_ECHO::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4)
{
	switch (MsgID) {
	case SM_USE_SKILL: {
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = receiver;
		skilldata.skLevel = skLevel;
		skilldata.spCost = targetID;
		skilldata.xPos = ((__int64*)par3)[0];
		skilldata.yPos = ((__int64*)par3)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, receiver, 0, (int)&skilldata, MSGpar::CVar());
		break; }
	case 14:
		return GetGNDRange(1);
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00678DD3
// FUNCTION: fn_15825
int SK_WM_LESSON::OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int targetID, int spCost, MSGpar::CVar par4)
{
	switch (MsgID) {
	case SM_USE_SKILL:
		if (sender->GetType() == PC_TYPE)
		{
			int old = sender->GetInstantVar(CInstantVar::PassivePreLV_WM_LESSON);
			if (old > 0)
				((CCharacter*)sender)->UpdateParameterValue(VAR_MAXSPAMOUNT, -GetIncMSPamount(old));
			((CCharacter*)sender)->UpdateParameterValue(VAR_MAXSPAMOUNT, GetIncMSPamount(skLevel));
			CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SP_PLUS, 0, 0x2710, (skLevel + 1) * 3, MSGpar::CVar());
			sender->SetInstantVar(CInstantVar::PassivePreLV_WM_LESSON, skLevel);
		}
		break;
	case 13:
		if (sender->GetType() == PC_TYPE)
		{
			int old = sender->GetInstantVar(CInstantVar::PassivePreLV_WM_LESSON);
			if (old > 0)
			{
				sender->UpdateParameterValue(VAR_MAXSPAMOUNT, -GetIncMSPamount(old));
				CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_SP_PLUS, 0, 0, 0, MSGpar::CVar());
				sender->SetInstantVar(CInstantVar::PassivePreLV_WM_LESSON, 0);
			}
		}
		break;
	default:
		CSkillTypeInfo::OnMsg(sender, SKID, MsgID, skLevel, targetID, spCost, MSGpar::CVar());
		break;
	}
	return 0;
}


// --- Reverberation: the ground skill's touch (the PC's own damage, in two timed hits, to each PC in 2 cells) ---


// OFFSET: 0x00678EEE
// FUNCTION: fn_15826
void SK_WM_REVERBERATION::OperationWM_REVERBERATION(CPC* pc, unsigned int skillAID)
{
	static CSkillTypeInfo* cpSK_WM_REVERBERATION = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WM_REVERBERATION);

	CCharacter* found = CCharacterMgr::GetObj()->FindCharacter(skillAID, 3);
	if (found == NULL)
		return;
	CMapRes* mapRes = found->m_mapRes;
	if (mapRes == NULL)
		return;
	CSkill* skill = (CSkill*)found;
	const int x = skill->GetxPos();
	const int y = skill->GetyPos();
	const int level = (static_cast<CSkill*>(skill)->m_level);

	std::vector<CCharacter*> targets;
	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	mapRes->m_sectionMgr.GetNeighborhoodSections(x, y, 2, &sections);
	for (int i = 0; i < 4; i++)
	{
		std::vector<CCharacter*>* list = sections.section[i];
		if (list == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator it = list->begin(); it != list->end(); ++it)
		{
			CCharacter* target = *it;
			if (target == NULL || target == (CCharacter*)pc)
				continue;
			if (!target->IsTarget((CCharacter*)pc, 0))
				continue;
			if (!target->IsActor())
				continue;
			int tx = 0;
			int ty = 0;
			target->GetParameterValue(VAR_CURXPOS, tx);
			target->GetParameterValue(VAR_CURYPOS, ty);
			if (abs(x - tx) > 2 || abs(y - ty) > 2)
				continue;
			targets.push_back(target);
		}
	}

	if (!targets.empty())
	{
		const double ratio = (double)(static_cast<CPC*>(pc)->m_characterInfo.clevel) / 100.0;
		const float count = (float)targets.size();
		const int dmg1 = (int)((double)((level + 3) * 100) * ratio / count);
		const int dmg2 = (int)((double)((level + 1) * 100) * ratio / count);
		for (std::vector<CCharacter*>::iterator it = targets.begin(); it != targets.end(); ++it)
		{
			CCharacter* target = *it;
			{
				COMMAND_QUEUE cq;
				cq.commandID = USE_AUTOSPELL_IN;
				cq.executionTime = pc->GetAttackMotionTime() + timeGetTime();
				cq.sender = pc->GetAccountID();
				cq.par1 = 0x96f;
				cq.par2 = target->GetAccountID();
				cq.par3 = level;
				cq.par4 = 0;
				cq.par7 = MSGpar::PutInt(dmg1);
				pc->InsertCommand(&cq);
	
			}
			{
				COMMAND_QUEUE cq;
				cq.commandID = USE_AUTOSPELL_IN;
				cq.executionTime = pc->GetAttackMotionTime() * 2 + timeGetTime();
				cq.sender = pc->GetAccountID();
				cq.par1 = 0x970;
				cq.par2 = target->GetAccountID();
				cq.par3 = level;
				cq.par4 = 0;
				cq.par7 = MSGpar::PutInt(dmg2);
				pc->InsertCommand(&cq);
			}
		}
	}

	CCharacterMgr::GetObj()->SendMsg((CCharacter*)pc, skillAID, CM_SKILL_UPDATEPARAMETER, 0x13, 0x8c, 0, MSGpar::CVar());
	CCharacterMgr::GetObj()->SendMsg((CCharacter*)pc, skillAID, CM_SKILL_EXPIRETIME, 0x5dc, 0, 0, MSGpar::CVar());
}

// ICF twins of SK_WM_GREAT_ECHO::OnMsg (one body at 0x5ba977 in the base build; npcevent69)
// FOLDED: fn_15212
int SK_WM_SOUND_OF_DESTRUCTION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4)
{
	switch (MsgID) {
	case SM_USE_SKILL: {
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = receiver;
		skilldata.skLevel = skLevel;
		skilldata.spCost = targetID;
		skilldata.xPos = ((__int64*)par3)[0];
		skilldata.yPos = ((__int64*)par3)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, receiver, 0, (int)&skilldata, MSGpar::CVar());
		break; }
	case 14:
		return GetGNDRange(1);
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15212
int SK_WM_POEMOFNETHERWORLD::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4)
{
	switch (MsgID) {
	case SM_USE_SKILL: {
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = receiver;
		skilldata.skLevel = skLevel;
		skilldata.spCost = targetID;
		skilldata.xPos = ((__int64*)par3)[0];
		skilldata.yPos = ((__int64*)par3)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, receiver, 0, (int)&skilldata, MSGpar::CVar());
		break; }
	case 14:
		return GetGNDRange(1);
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15212
int SK_WM_SEVERE_RAINSTORM::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4)
{
	switch (MsgID) {
	case SM_USE_SKILL: {
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = receiver;
		skilldata.skLevel = skLevel;
		skilldata.spCost = targetID;
		skilldata.xPos = ((__int64*)par3)[0];
		skilldata.yPos = ((__int64*)par3)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, receiver, 0, (int)&skilldata, MSGpar::CVar());
		break; }
	case 14:
		return GetGNDRange(1);
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15212
int SK_WM_DOMINION_IMPULSE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4)
{
	switch (MsgID) {
	case SM_USE_SKILL: {
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = receiver;
		skilldata.skLevel = skLevel;
		skilldata.spCost = targetID;
		skilldata.xPos = ((__int64*)par3)[0];
		skilldata.yPos = ((__int64*)par3)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, receiver, 0, (int)&skilldata, MSGpar::CVar());
		break; }
	case 14:
		return GetGNDRange(1);
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15212
int SK_WM_REVERBERATION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4)
{
	switch (MsgID) {
	case SM_USE_SKILL: {
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = receiver;
		skilldata.skLevel = skLevel;
		skilldata.spCost = targetID;
		skilldata.xPos = ((__int64*)par3)[0];
		skilldata.yPos = ((__int64*)par3)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, receiver, 0, (int)&skilldata, MSGpar::CVar());
		break; }
	case 14:
		return GetGNDRange(1);
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15212
int SK_SC_BLOODYLUST::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4)
{
	switch (MsgID) {
	case SM_USE_SKILL: {
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = receiver;
		skilldata.skLevel = skLevel;
		skilldata.spCost = targetID;
		skilldata.xPos = ((__int64*)par3)[0];
		skilldata.yPos = ((__int64*)par3)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, receiver, 0, (int)&skilldata, MSGpar::CVar());
		break; }
	case 14:
		return GetGNDRange(1);
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15212
int SK_SC_CHAOSPANIC::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4)
{
	switch (MsgID) {
	case SM_USE_SKILL: {
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = receiver;
		skilldata.skLevel = skLevel;
		skilldata.spCost = targetID;
		skilldata.xPos = ((__int64*)par3)[0];
		skilldata.yPos = ((__int64*)par3)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, receiver, 0, (int)&skilldata, MSGpar::CVar());
		break; }
	case 14:
		return GetGNDRange(1);
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15212
int SK_SC_MAELSTROM::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4)
{
	switch (MsgID) {
	case SM_USE_SKILL: {
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = receiver;
		skilldata.skLevel = skLevel;
		skilldata.spCost = targetID;
		skilldata.xPos = ((__int64*)par3)[0];
		skilldata.yPos = ((__int64*)par3)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, receiver, 0, (int)&skilldata, MSGpar::CVar());
		break; }
	case 14:
		return GetGNDRange(1);
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15212
int SK_SC_MANHOLE::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4)
{
	switch (MsgID) {
	case SM_USE_SKILL: {
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = receiver;
		skilldata.skLevel = skLevel;
		skilldata.spCost = targetID;
		skilldata.xPos = ((__int64*)par3)[0];
		skilldata.yPos = ((__int64*)par3)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, receiver, 0, (int)&skilldata, MSGpar::CVar());
		break; }
	case 14:
		return GetGNDRange(1);
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// FOLDED: fn_15212
int SK_SC_DIMENSIONDOOR::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4)
{
	switch (MsgID) {
	case SM_USE_SKILL: {
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = receiver;
		skilldata.skLevel = skLevel;
		skilldata.spCost = targetID;
		skilldata.xPos = ((__int64*)par3)[0];
		skilldata.yPos = ((__int64*)par3)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, receiver, 0, (int)&skilldata, MSGpar::CVar());
		break; }
	case 14:
		return GetGNDRange(1);
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// OFFSET: 0x00666025
// FUNCTION: fn_15212
int SK_AB_EPICLESIS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4)
{
	switch (MsgID) {
	case SM_USE_SKILL: {
		MSG_TYPE_SKILLDATA skilldata;
		skilldata.SKID = receiver;
		skilldata.skLevel = skLevel;
		skilldata.spCost = targetID;
		skilldata.xPos = ((__int64*)par3)[0];
		skilldata.yPos = ((__int64*)par3)[1];
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, CM_THIRDJOB_SKILL_TOGROUND, receiver, 0, (int)&skilldata, MSGpar::CVar());
		break; }
	case 14:
		return GetGNDRange(1);
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// ICF twins of SK_WM_GREAT_ECHO::Init (one body at 0x5bc6c9 in the base build; npcevent69)
// FOLDED: fn_15421
void SK_WM_SOUND_OF_DESTRUCTION::Init()
{
	m_GNDRange = 0;
}

// FOLDED: fn_15421
void SK_WM_REVERBERATION::Init()
{
	m_GNDRange = 0;
}

// OFFSET: 0x0066C790
// FUNCTION: fn_15421
void SK_SC_DIMENSIONDOOR::Init()
{
	m_GNDRange = 0;
}
