// The functions of the skill types ASB7 reads from the skill script and ASB6 does not (Skills/SkillTypeInfoScriptAsb7.h),
// included by SkillTypeInfo3rd1_Mechanic.cpp after SkillTypeInfoAsb7.inc. Read from ASB7 (addresses at the functions);
// local names and those of the functions that read the skill script are ours.
#include <vector>

namespace SkillStuff
{
struct Operation_BT
{
	virtual void operator()(CActor*) const = 0;
};
void PartyOperation(CPC* in_cpPC, int in_Range, Operation_BT& in_Op, bool in_IncludeSelf);
}

namespace
{
enum
{
	CAUSE_WRONG_WEAPON = 6,
	CAUSE_NO_PARTY = 92,
	CAUSE_NO_PARTNER = 94,
	WEAPON_MUSICAL = 13,
	WEAPON_WHIP = 14
};

// 0x661162: the party's members of the other of the two jobs who can play too; vt 0x85c208
struct EnsemblePartnerOperation : public SkillStuff::Operation_BT
{
	CPC* m_cpPC;
	mutable std::vector<CPC*> m_partners;
	int m_partnerJob;
	int m_SPCost;

	EnsemblePartnerOperation(CPC* in_cpPC, int in_SPCost) : m_cpPC(in_cpPC), m_partnerJob(0), m_SPCost(in_SPCost)
	{
		if (CPC::GetCategorySecondJob(in_cpPC->m_characterInfo.job) == JT_BARD)
			m_partnerJob = 0x14;
		else if (CPC::GetCategorySecondJob(in_cpPC->m_characterInfo.job) == JT_DANCER)
			m_partnerJob = 0x13;
	}
	virtual void operator()(CActor* in_cpActor) const;
};

// 0x6611da
void EnsemblePartnerOperation::operator()(CActor* in_cpActor) const
{
	CPC* pc = (CPC*)in_cpActor;
	if (pc == m_cpPC)
		return;
	if (pc->GetEffective(EFST_SIT, 0) != 0)
		return;
	if (m_SPCost > pc->GetSP())
		return;
	if (pc->GetEffective(EFST_ENSEMBLEFATIGUE, 0) != 0)
		return;
	if (m_partnerJob != CPC::GetCategorySecondJob(pc->m_characterInfo.job))
		return;
	m_partners.push_back(static_cast<CPC*>(in_cpActor));
}

// 0x662203: whether the ensemble can begin, with the partner's account or the cause
std::pair<bool, int> FindEnsemblePartner(CPC* in_cpPC, int in_SPCost)
{
	if (CPC::GetCategorySecondJob(in_cpPC->m_characterInfo.job) == JT_BARD)
	{
		CITP* weapon = in_cpPC->GetITPEquipedWeapon();
		if (weapon == NULL || weapon->GetClass() != WEAPON_MUSICAL)
			return std::pair<bool, int>(false, CAUSE_WRONG_WEAPON);
	}
	if (CPC::GetCategorySecondJob(in_cpPC->m_characterInfo.job) == JT_DANCER)
	{
		CITP* weapon = in_cpPC->GetITPEquipedWeapon();
		if (weapon == NULL || weapon->GetClass() != WEAPON_WHIP)
			return std::pair<bool, int>(false, CAUSE_WRONG_WEAPON);
	}
	if (in_cpPC->m_groupMember.empty())
		return std::pair<bool, int>(false, CAUSE_NO_PARTY);
	EnsemblePartnerOperation op(in_cpPC, in_SPCost);
	SkillStuff::PartyOperation(in_cpPC, 4, op, false);
	if (!op.m_partners.empty())
	{
		const int partnerAID = op.m_partners[0] != NULL ? op.m_partners[0]->GetAccountID() : 0;
		if (partnerAID != 0)
			return std::pair<bool, int>(true, partnerAID);
	}
	return std::pair<bool, int>(false, CAUSE_NO_PARTNER);
}

// 0x664498: cause 91, the number of arrows
void SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ARROWS(CPC* const in_cpPlayer, int in_SKID, int in_Count)
{
	PACKET_ZC_ACK_TOUSESKILL_ASB6 packet = { 0 };
	packet.PacketType = HEADER_ZC_ACK_TOUSESKILL;
	packet.SKID = (unsigned short)in_SKID;
	packet.NUM = in_Count;
	packet.result = 0;
	packet.cause = 91;
	in_cpPlayer->Send(sizeof(packet), (char*)&packet);
}
}  // namespace

// 0x4668a5 (operate), 0x466840 (attack): the third class' messages; 0x469ab8, 0x464aa7, 0x469a4d: those of ASB6's fourth set
// 0x464aa7
// OFFSET: 0x00464AA7
// FUNCTION: fn_02901
ASB7_TARGET_ONMSG(SK_GS_DUST, CM_ASB6_JOB4_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_GS_FULLBUSTER, CM_ASB6_JOB4_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_GS_PIERCINGSHOT, CM_ASB6_JOB4_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_GS_RAPIDSHOWER, CM_ASB6_JOB4_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_GS_SPREADATTACK, CM_ASB6_JOB4_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_GS_TRACKING, CM_ASB6_JOB4_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_KN_BOWLINGBASH, CM_ASB6_JOB4_SKILL_ATTACK_TOCHARACTER)

// 0x466840
// OFFSET: 0x00466840
// FUNCTION: fn_02967
ASB7_TARGET_ONMSG(SK_BA_MUSICALSTRIKE, CM_ASB6_JOB3_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_BA_PANGVOICE, CM_ASB6_JOB3_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_DC_THROWARROW, CM_ASB6_JOB3_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_DC_WINKCHARM, CM_ASB6_JOB3_SKILL_ATTACK_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_RG_BACKSTAP, CM_ASB6_JOB3_SKILL_ATTACK_TOCHARACTER)

// 0x4668a5
// OFFSET: 0x004668A5
// FUNCTION: fn_02968
ASB7_TARGET_ONMSG(SK_BA_APPLEIDUN, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_BA_ASSASSINCROSS, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_BA_DISSONANCE, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_BA_POEMBRAGI, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_BA_WHISTLE, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_BD_ADAPTATION, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_BD_DRUMBATTLEFIELD, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_BD_ETERNALCHAOS, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_BD_INTOABYSS, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_BD_LULLABY, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_BD_RICHMANKIM, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_BD_RINGNIBELUNGEN, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_BD_ROKISWEIL, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_BD_SIEGFRIED, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_DC_DONTFORGETME, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_DC_FORTUNEKISS, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_DC_HUMMING, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_DC_SERVICEFORYOU, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_DC_UGLYDANCE, CM_ASB6_JOB3_SKILL_OPERATE_TOCHARACTER)

// 0x469a4d
// OFFSET: 0x00469A4D
// FUNCTION: fn_03062
ASB7_GROUND_ONMSG(SK_GS_GROUNDDRIFT, CM_ASB6_JOB4_SKILL_TOGROUND)

// 0x469ab8
// OFFSET: 0x00469AB8
// FUNCTION: fn_03063
ASB7_TARGET_ONMSG(SK_GS_MADNESSCANCEL, CM_ASB6_JOB4_SKILL_OPERATE_TOCHARACTER)
ASB7_TARGET_ONMSG(SK_GS_MAGICALBULLET, CM_ASB6_JOB4_SKILL_OPERATE_TOCHARACTER)

// 0x46489c, 0x464922, 0x571c7b, 0x65b9cd: the 2-2 jobs' messages; HITS: ASB7 sets the number of blows of two of them
#define ASB7_SKILL22_ONMSG(CLASS, MESSAGE) \
int CLASS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4) \
{ \
	switch (MsgID) \
	{ \
	case SM_USE_SKILL: \
	{ \
		MSG_TYPE4_FIVEDWORD data = { 0 }; \
		data.data4 = par3; \
		data.data5 = skLevel; \
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, MESSAGE, receiver, targetID, (int)&data, MSGpar::CVar()); \
		break; \
	} \
	default: \
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar()); \
		break; \
	} \
	return 0; \
}
#define ASB7_SKILL22_HITS_ONMSG(CLASS, MESSAGE, HITS) \
int CLASS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4) \
{ \
	switch (MsgID) \
	{ \
	case SM_USE_SKILL: \
	{ \
		MSG_TYPE4_FIVEDWORD data; \
		data.data1 = 0; \
		data.data2 = 0; \
		data.data3 = HITS; \
		data.data4 = par3; \
		data.data5 = skLevel; \
		CCharacterMgr::GetObj()->SendMsg(NULL, sender, MESSAGE, receiver, targetID, (int)&data, MSGpar::CVar()); \
		break; \
	} \
	default: \
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar()); \
		break; \
	} \
	return 0; \
}

// OFFSET: 0x0046489C
// FUNCTION: fn_02897
// OFFSET: 0x00464922
// FUNCTION: fn_02898
// OFFSET: 0x00571C7B
// FUNCTION: fn_07713
// FOLDED: fn_14855
ASB7_SKILL22_ONMSG(SK_MO_BLADESTOP, CM_OPERSKILL_TOSELF22_1)
ASB7_SKILL22_ONMSG(SK_BD_ENCORE, CM_OPERSKILL_TOSELF22_2)
ASB7_SKILL22_HITS_ONMSG(SK_MO_FINGEROFFENSIVE, CM_ATTSKILL_TOCHAR22_1, 5)
ASB7_SKILL22_HITS_ONMSG(SK_MS_BOWLINGBASH, CM_ATTACKSKILL_TOCHARACTER_MER, 1)

// FOLDED: fn_02893
// OFFSET: 0x0066190F
// FUNCTION: fn_15016
ASB7_SKILL_VALUE(SK_BA_MUSICALLESSON, GetPlusHP, 0x272c)  // 0x66190f
int SK_DC_DANCINGLESSON::GetPlusATK(const int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02894
int SK_DC_DANCINGLESSON::GetPlusCRI(const int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }  // 0x464839
// FOLDED: fn_02895
// OFFSET: 0x0066171F
// FUNCTION: fn_15012
// OFFSET: 0x0066179B
// FUNCTION: fn_15013
ASB7_SKILL_VALUE(SK_BA_MUSICALLESSON, GetPlusATK, 0x2719)  // 0x66179b
ASB7_SKILL_VALUE(SK_BA_MUSICALLESSON, GetPlusASPD, 0x271a)  // 0x66171f
int SK_DC_DANCINGLESSON::GetPlusSP(int in_SKLevel) const { return this->GetData(0x272c, in_SKLevel); }  // 0x46484d
// OFFSET: 0x00464825
// FUNCTION: fn_02893
// OFFSET: 0x00661627
// FUNCTION: fn_15010
ASB7_SKILL_VALUE(SK_BA_MUSICALSTRIKE, GetNeedArrowCount, 0x2719)  // 0x661627
int SK_DC_THROWARROW::GetNeedArrowCount(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }  // 0x464825, as the next ones
// OFFSET: 0x00467481
// FUNCTION: fn_02984
int SK_GS_CHAINACTION::GetSuccessPercent(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02893
int SK_MO_BLADESTOP::GetNeedSpiritCount(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// OFFSET: 0x0046484D
// FUNCTION: fn_02895
int SK_MO_BLADESTOP::GetHoldTime(int in_SKLevel) const { return this->GetData(0x272c, in_SKLevel); }
// FOLDED: fn_02894
int SK_MO_BLADESTOP::GetReadyTime(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// OFFSET: 0x00467F29
// FUNCTION: fn_03006
// OFFSET: 0x00467FA5
// FUNCTION: fn_03007
ASB7_SKILL_VALUE(SK_GS_MADNESSCANCEL, GetNeedCoinCount, 0x271a)  // 0x467f29
ASB7_SKILL_VALUE(SK_GS_MAGICALBULLET, GetNeedCoinCount, 0x271a)  // 0x467fa5

// 0x662fbf, 0x6635bf
#define ASB7_LESSON_ONMSG(CLASS, METHOD, STATE, EQUIPPED) \
int CLASS::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4) \
{ \
	switch (MsgID) \
	{ \
	case SM_USE_SKILL: \
		sender->SetEffective(STATE, 9999, this->METHOD(skLevel), 0, 0, 0); \
		sender->SetEffective(EQUIPPED, 9999, skLevel, 0, 0, 0); \
		break; \
	case SM_RESET_SKILL: \
		sender->ResetEffective(STATE, 0); \
		sender->ResetEffective(EQUIPPED, 0); \
		break; \
	default: \
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar()); \
		break; \
	} \
	return 0; \
}

// OFFSET: 0x00662FBF
// FUNCTION: fn_15114
// OFFSET: 0x006635BF
// FUNCTION: fn_15124
ASB7_LESSON_ONMSG(SK_BA_MUSICALLESSON, GetPlusHP, EFST_MUSICALLESSON, EFST_MUSICALLESSON_EQUIPPED)
ASB7_LESSON_ONMSG(SK_DC_DANCINGLESSON, GetPlusSP, EFST_DANCINGLESSON, EFST_DANCINGLESSON_EQUIPPED)

// 0x469a1b
// OFFSET: 0x00469A1B
// FUNCTION: fn_03061
int SK_GS_CHAINACTION::OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4)
{
	switch (MsgID)
	{
	case SM_GETINFO_SKILL:
		return this->GetSuccessPercent(skLevel);
	default:
		CSkillTypeInfo::OnMsg(sender, receiver, MsgID, skLevel, targetID, par3, MSGpar::CVar());
		break;
	}
	return 0;
}

// 0x464861, no message
// OFFSET: 0x00464861
// FUNCTION: fn_02896
int SK_MO_BLADESTOP::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch != NULL && ch->GetType() != PC_TYPE)
		return 0;
	const int need = this->GetNeedSpiritCount(level);
	if (need > ((CPC*)ch)->m_pcSkill.GetNumOfSpirits())
		return 0;
	return 1;
}

// 0x6622f7: a dancer under the soul link of the two jobs may too
// OFFSET: 0x006622F7
// FUNCTION: fn_15088
int SK_BA_DISSONANCE::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		CITP* weapon = ((CPC*)ch)->GetITPEquipedWeapon();
		const unsigned short weaponClass = weapon != NULL ? weapon->GetClass() : 0;
		if (WEAPON_MUSICAL == weaponClass || (WEAPON_WHIP == weaponClass && ch->GetEffective(EFST_SOULLINK, 0) == 19))
			return 1;
		((CPC*)ch)->SkillUseAck(SKID_BA_DISSONANCE, 0, false, CAUSE_WRONG_WEAPON);
		result = FAIL_SENT;
	}
	return 0;
}

// 0x662428. ASB7 has the function once per class (the linker folds them), as the next ones.
#define ASB7_ENSEMBLE_CONDITION(CLASS) \
int CLASS::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const \
{ \
	if (ch->GetType() != PC_TYPE) \
		return 0; \
	const std::pair<bool, int> partner = FindEnsemblePartner((CPC*)ch, const_cast<CLASS*>(this)->GetSPCost(level)); \
	if (!partner.first) \
	{ \
		result = partner.second; \
		return 0; \
	} \
	((CPC*)ch)->m_pcSkill.m_partnerAID = partner.second; \
	return 1; \
}

// OFFSET: 0x00662428
// FUNCTION: fn_15092
ASB7_ENSEMBLE_CONDITION(SK_BD_DRUMBATTLEFIELD)
ASB7_ENSEMBLE_CONDITION(SK_BD_ETERNALCHAOS)
ASB7_ENSEMBLE_CONDITION(SK_BD_INTOABYSS)
ASB7_ENSEMBLE_CONDITION(SK_BD_LULLABY)
ASB7_ENSEMBLE_CONDITION(SK_BD_RICHMANKIM)
ASB7_ENSEMBLE_CONDITION(SK_BD_RINGNIBELUNGEN)
ASB7_ENSEMBLE_CONDITION(SK_BD_ROKISWEIL)
ASB7_ENSEMBLE_CONDITION(SK_BD_SIEGFRIED)

// 0x662414
#define ASB7_PLAYER_CONDITION(CLASS) \
int CLASS::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const \
{ \
	return ch->GetType() == PC_TYPE; \
}

// OFFSET: 0x00662414
// FUNCTION: fn_15091
ASB7_PLAYER_CONDITION(SK_BD_ADAPTATION)
ASB7_PLAYER_CONDITION(SK_DC_DONTFORGETME)
ASB7_PLAYER_CONDITION(SK_DC_FORTUNEKISS)
ASB7_PLAYER_CONDITION(SK_DC_HUMMING)
ASB7_PLAYER_CONDITION(SK_DC_SERVICEFORYOU)
ASB7_PLAYER_CONDITION(SK_DC_UGLYDANCE)

// 0x662372, 0x66247b: the message names Throw Arrow for both skills
#define ASB7_ARROW_CONDITION(CLASS) \
int CLASS::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const \
{ \
	if (ch->GetType() != PC_TYPE) \
		return 0; \
	IVItItem* arrow = ((CPC*)ch)->m_pcitemInventoryMgr.GetEquipedArrow(); \
	if (arrow == NULL || this->GetNeedArrowCount(level) > arrow->GetCount()) \
	{ \
		SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ARROWS((CPC*)ch, SKID_DC_THROWARROW, this->GetNeedArrowCount(level)); \
		result = FAIL_SENT; \
		return 0; \
	} \
	return 1; \
}

// OFFSET: 0x00662372
// FUNCTION: fn_15089
// OFFSET: 0x0066247B
// FUNCTION: fn_15093
ASB7_ARROW_CONDITION(SK_BA_MUSICALSTRIKE)
ASB7_ARROW_CONDITION(SK_DC_THROWARROW)

// 0x6623dc
#define ASB7_SONG_TARGET_CONDITION(CLASS) \
int CLASS::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const \
{ \
	if (ch->GetType() != PC_TYPE) \
		return 0; \
	if (!target->IsTarget(ch, 1)) \
	{ \
		result = FAIL_WRONG_TARGET; \
		return 0; \
	} \
	return 1; \
}

// OFFSET: 0x006623DC
// FUNCTION: fn_15090
ASB7_SONG_TARGET_CONDITION(SK_BA_PANGVOICE)
ASB7_SONG_TARGET_CONDITION(SK_DC_WINKCHARM)

// bullets and a weapon class: 0x468c08, 0x468c7e, 0x468cf3, 0x468f1b
#define ASB7_GUN_CONDITION(CLASS, SKILL, BULLETS, WEAPON) \
int CLASS::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const \
{ \
	if (ch->GetType() == PC_TYPE) \
	{ \
		IVItItem* bullet = ((CPC*)ch)->m_pcitemInventoryMgr.GetEquipedArrow(); \
		if (bullet == NULL || BULLETS > bullet->GetCount()) \
		{ \
			result = FAIL_NO_BULLET; \
			return 0; \
		} \
		CITP* weapon = ((CPC*)ch)->GetITPEquipedWeapon(); \
		if (weapon == NULL || weapon->GetClass() != WEAPON) \
		{ \
			SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS((CPC*)ch, SKILL, WEAPON); \
			result = FAIL_SENT; \
			return 0; \
		} \
	} \
	return 1; \
}

// one of two weapon classes, a message for each: 0x468e82, 0x468f91, 0x469025
#define ASB7_GUN2_CONDITION(CLASS, SKILL, BULLETS, WEAPON1, WEAPON2) \
int CLASS::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const \
{ \
	if (ch->GetType() == PC_TYPE) \
	{ \
		IVItItem* bullet = ((CPC*)ch)->m_pcitemInventoryMgr.GetEquipedArrow(); \
		if (bullet == NULL || BULLETS > bullet->GetCount()) \
		{ \
			result = FAIL_NO_BULLET; \
			return 0; \
		} \
		CITP* weapon = ((CPC*)ch)->GetITPEquipedWeapon(); \
		if (weapon == NULL || (weapon->GetClass() != WEAPON1 && weapon->GetClass() != WEAPON2)) \
		{ \
			SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS((CPC*)ch, SKILL, WEAPON1); \
			SendPacket_ZC_ACK_TOUSESKILL_NEED_EQUIPPED_WEAPON_CLASS((CPC*)ch, SKILL, WEAPON2); \
			result = FAIL_SENT; \
			return 0; \
		} \
	} \
	return 1; \
}

// OFFSET: 0x00468C08
// FUNCTION: fn_03033
// OFFSET: 0x00468C7E
// FUNCTION: fn_03034
// OFFSET: 0x00468CF3
// FUNCTION: fn_03035
// OFFSET: 0x00468E82
// FUNCTION: fn_03038
// OFFSET: 0x00468F1B
// FUNCTION: fn_03039
// OFFSET: 0x00468F91
// FUNCTION: fn_03040
// OFFSET: 0x00469025
// FUNCTION: fn_03041
ASB7_GUN_CONDITION(SK_GS_DUST, SKID_GS_DUST, 1, WEAPON_SHOTGUN)
ASB7_GUN_CONDITION(SK_GS_FULLBUSTER, SKID_GS_FULLBUSTER, 2, WEAPON_SHOTGUN)
ASB7_GUN_CONDITION(SK_GS_GROUNDDRIFT, SKID_GS_GROUNDDRIFT, 1, WEAPON_GRENADE)
ASB7_GUN_CONDITION(SK_GS_RAPIDSHOWER, SKID_GS_RAPIDSHOWER, 1, WEAPON_REVOLVER)
ASB7_GUN2_CONDITION(SK_GS_PIERCINGSHOT, SKID_GS_PIERCINGSHOT, 1, WEAPON_REVOLVER, WEAPON_RIFLE)
ASB7_GUN2_CONDITION(SK_GS_SPREADATTACK, SKID_GS_SPREADATTACK, 5, WEAPON_SHOTGUN, WEAPON_GRENADE)
ASB7_GUN2_CONDITION(SK_GS_TRACKING, SKID_GS_TRACKING, 1, WEAPON_REVOLVER, WEAPON_RIFLE)

// 0x468d69: not with the Rebellion's Platinum Alter or Heat Barrel
// OFFSET: 0x00468D69
// FUNCTION: fn_03036
int SK_GS_MADNESSCANCEL::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (this->GetNeedCoinCount(level) > ((CPC*)ch)->m_pcSkill.GetNumOfSpirits())
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_COIN((CPC*)ch, SKID_GS_MADNESSCANCEL, this->GetNeedCoinCount(level));
			result = FAIL_SENT;
			return 0;
		}
		if (ch->GetEffective(EFST_HEAT_BARREL, 0) || ch->GetEffective(EFST_P_ALTER, 0))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_OTHER_SKILL((CPC*)ch, SKID_GS_MADNESSCANCEL, 2562);
			result = FAIL_SENT;
			return 0;
		}
		if (ch->GetEffective(EFST_GS_ADJUSTMENT, 0))
		{
			result = 10;
			return 0;
		}
	}
	return 1;
}

// 0x468e25
// OFFSET: 0x00468E25
// FUNCTION: fn_03037
int SK_GS_MAGICALBULLET::IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
{
	if (ch->GetType() == PC_TYPE)
	{
		if (this->GetNeedCoinCount(level) > ((CPC*)ch)->m_pcSkill.GetNumOfSpirits())
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_COIN((CPC*)ch, SKID_GS_MAGICALBULLET, this->GetNeedCoinCount(level));
			result = FAIL_SENT;
			return 0;
		}
	}
	return 1;
}

// the values a skill has per level in the skill script; the names of the functions are ours
// FOLDED: fn_02893
int SK_RG_BACKSTAP::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02893
// OFFSET: 0x004679D5
// FUNCTION: fn_02995
// OFFSET: 0x0066133F
// FUNCTION: fn_15004
// OFFSET: 0x006614B3
// FUNCTION: fn_15007
// OFFSET: 0x00661817
// FUNCTION: fn_15014
// OFFSET: 0x00661893
// FUNCTION: fn_15015
ASB7_SKILL_VALUE(SK_GS_GROUNDDRIFT, GetVAL2, 0x271a)  // 0x4679d5
ASB7_SKILL_VALUE(SK_BA_APPLEIDUN, GetVAL1, 0x2719)  // 0x66133f
ASB7_SKILL_VALUE(SK_BA_APPLEIDUN, GetVAL2, 0x271a)  // 0x6614b3
ASB7_SKILL_VALUE(SK_BA_APPLEIDUN, GetVAL3, 0x272c)  // 0x661893
ASB7_SKILL_VALUE(SK_BA_APPLEIDUN, GetVAL4, 0x272d)  // 0x661817
int SK_BA_POEMBRAGI::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02894
int SK_BA_POEMBRAGI::GetVAL2(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02895
int SK_BA_POEMBRAGI::GetVAL3(int in_SKLevel) const { return this->GetData(0x272c, in_SKLevel); }
// OFFSET: 0x00469DEB
// FUNCTION: fn_03072
int SK_BA_POEMBRAGI::GetVAL4(int in_SKLevel) const { return this->GetData(0x272d, in_SKLevel); }
// FOLDED: fn_02893
int SK_BA_WHISTLE::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02894
int SK_BA_WHISTLE::GetVAL2(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02895
int SK_BA_WHISTLE::GetVAL3(int in_SKLevel) const { return this->GetData(0x272c, in_SKLevel); }
// FOLDED: fn_03072
int SK_BA_WHISTLE::GetVAL4(int in_SKLevel) const { return this->GetData(0x272d, in_SKLevel); }
// FOLDED: fn_02893
int SK_BD_DRUMBATTLEFIELD::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02894
int SK_BD_DRUMBATTLEFIELD::GetVAL2(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02895
int SK_BD_DRUMBATTLEFIELD::GetVAL3(int in_SKLevel) const { return this->GetData(0x272c, in_SKLevel); }
// FOLDED: fn_03072
int SK_BD_DRUMBATTLEFIELD::GetVAL4(int in_SKLevel) const { return this->GetData(0x272d, in_SKLevel); }
// FOLDED: fn_02893
// OFFSET: 0x00661437
// FUNCTION: fn_15006
// OFFSET: 0x006615AB
// FUNCTION: fn_15009
// OFFSET: 0x006616A3
// FUNCTION: fn_15011
// OFFSET: 0x0066198B
// FUNCTION: fn_15017
ASB7_SKILL_VALUE(SK_BD_SIEGFRIED, GetVAL1, 0x2719)  // 0x661437
ASB7_SKILL_VALUE(SK_BD_SIEGFRIED, GetVAL2, 0x271a)  // 0x6615ab
ASB7_SKILL_VALUE(SK_BD_SIEGFRIED, GetVAL3, 0x272c)  // 0x66198b
ASB7_SKILL_VALUE(SK_BD_SIEGFRIED, GetVAL4, 0x272d)  // 0x6616a3
int SK_DC_DONTFORGETME::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02894
int SK_DC_DONTFORGETME::GetVAL2(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02895
int SK_DC_DONTFORGETME::GetVAL3(int in_SKLevel) const { return this->GetData(0x272c, in_SKLevel); }
// FOLDED: fn_03072
int SK_DC_DONTFORGETME::GetVAL4(int in_SKLevel) const { return this->GetData(0x272d, in_SKLevel); }
// FOLDED: fn_02893
int SK_DC_FORTUNEKISS::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02894
int SK_DC_FORTUNEKISS::GetVAL2(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02895
int SK_DC_FORTUNEKISS::GetVAL3(int in_SKLevel) const { return this->GetData(0x272c, in_SKLevel); }
// FOLDED: fn_03072
int SK_DC_FORTUNEKISS::GetVAL4(int in_SKLevel) const { return this->GetData(0x272d, in_SKLevel); }
// FOLDED: fn_02893
int SK_DC_SERVICEFORYOU::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02894
int SK_DC_SERVICEFORYOU::GetVAL2(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02895
int SK_DC_SERVICEFORYOU::GetVAL3(int in_SKLevel) const { return this->GetData(0x272c, in_SKLevel); }
// FOLDED: fn_03072
int SK_DC_SERVICEFORYOU::GetVAL4(int in_SKLevel) const { return this->GetData(0x272d, in_SKLevel); }
// FOLDED: fn_02893
int SK_BA_ASSASSINCROSS::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02894
int SK_BA_ASSASSINCROSS::GetVAL2(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02895
int SK_BA_ASSASSINCROSS::GetVAL3(int in_SKLevel) const { return this->GetData(0x272c, in_SKLevel); }
// FOLDED: fn_02893
int SK_BD_LULLABY::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02894
int SK_BD_LULLABY::GetVAL2(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02895
int SK_BD_LULLABY::GetVAL3(int in_SKLevel) const { return this->GetData(0x272c, in_SKLevel); }
// FOLDED: fn_02893
int SK_BD_RICHMANKIM::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02894
int SK_BD_RICHMANKIM::GetVAL2(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02895
int SK_BD_RICHMANKIM::GetVAL3(int in_SKLevel) const { return this->GetData(0x272c, in_SKLevel); }
// FOLDED: fn_02893
int SK_DC_HUMMING::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02894
int SK_DC_HUMMING::GetVAL2(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02895
int SK_DC_HUMMING::GetVAL3(int in_SKLevel) const { return this->GetData(0x272c, in_SKLevel); }
// FOLDED: fn_02893
int SK_DC_UGLYDANCE::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02894
int SK_DC_UGLYDANCE::GetVAL2(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02895
int SK_DC_UGLYDANCE::GetVAL3(int in_SKLevel) const { return this->GetData(0x272c, in_SKLevel); }
// FOLDED: fn_02893
int SK_BD_ADAPTATION::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02894
int SK_BD_ADAPTATION::GetVAL2(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02893
int SK_BD_ETERNALCHAOS::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02894
int SK_BD_ETERNALCHAOS::GetVAL2(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02893
// OFFSET: 0x006613BB
// FUNCTION: fn_15005
// OFFSET: 0x0066152F
// FUNCTION: fn_15008
ASB7_SKILL_VALUE(SK_BD_INTOABYSS, GetVAL1, 0x2719)  // 0x6613bb
ASB7_SKILL_VALUE(SK_BD_INTOABYSS, GetVAL2, 0x271a)  // 0x66152f
int SK_BD_RINGNIBELUNGEN::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02894
int SK_BD_RINGNIBELUNGEN::GetVAL2(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02893
int SK_BD_ROKISWEIL::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02894
int SK_BD_ROKISWEIL::GetVAL2(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02893
// OFFSET: 0x00661247
// FUNCTION: fn_15002
// OFFSET: 0x006612C3
// FUNCTION: fn_15003
ASB7_SKILL_VALUE(SK_BA_PANGVOICE, GetVAL1, 0x2719)  // 0x6612c3
ASB7_SKILL_VALUE(SK_BA_PANGVOICE, GetVAL2, 0x271a)  // 0x661247
int SK_DC_WINKCHARM::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02894
int SK_DC_WINKCHARM::GetVAL2(int in_SKLevel) const { return this->GetData(0x271a, in_SKLevel); }
// FOLDED: fn_02893
// OFFSET: 0x004675F5
// FUNCTION: fn_02987
// OFFSET: 0x00468907
// FUNCTION: fn_03026
// OFFSET: 0x00468983
// FUNCTION: fn_03027
ASB7_SKILL_VALUE(SK_GS_MAGICALBULLET, GetVAL1, 0x2719)  // 0x4675f5
ASB7_SKILL_VALUE(SK_GS_PIERCINGSHOT, GetVAL1, 0x2719)  // 0x468907
ASB7_SKILL_VALUE(SK_GS_PIERCINGSHOT, GetVAL2, 0x271a)  // 0x468983
int SK_BA_DISSONANCE::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// FOLDED: fn_02893
// OFFSET: 0x0046730D
// FUNCTION: fn_02981
// OFFSET: 0x00467389
// FUNCTION: fn_02982
// OFFSET: 0x00467579
// FUNCTION: fn_02986
// OFFSET: 0x004676ED
// FUNCTION: fn_02989
// OFFSET: 0x00467769
// FUNCTION: fn_02990
// OFFSET: 0x004677E5
// FUNCTION: fn_02991
// OFFSET: 0x00467A51
// FUNCTION: fn_02996
// OFFSET: 0x004685A3
// FUNCTION: fn_03019
ASB7_SKILL_VALUE(SK_GS_DUST, GetVAL1, 0x2719)  // 0x4685a3
ASB7_SKILL_VALUE(SK_GS_FULLBUSTER, GetVAL1, 0x2719)  // 0x4676ed
ASB7_SKILL_VALUE(SK_GS_SPREADATTACK, GetVAL1, 0x2719)  // 0x467a51
ASB7_SKILL_VALUE(SK_GS_GROUNDDRIFT, GetVAL1, 0x2719)  // 0x4677e5
ASB7_SKILL_VALUE(SK_GS_PIERCINGSHOT, GetVAL3, 0x272c)  // 0x467769
ASB7_SKILL_VALUE(SK_GS_MADNESSCANCEL, GetVAL1, 0x2719)  // 0x467579
ASB7_SKILL_VALUE(SK_GS_MADNESSCANCEL, GetVAL3, 0x272c)  // 0x467389
ASB7_SKILL_VALUE(SK_GS_MADNESSCANCEL, GetVAL4, 0x272d)  // 0x46730d
int SK_MO_FINGEROFFENSIVE::GetVAL1(int in_SKLevel) const { return this->GetData(0x2719, in_SKLevel); }
// OFFSET: 0x004649AF
// FUNCTION: fn_02899
// OFFSET: 0x00464A2B
// FUNCTION: fn_02900
// OFFSET: 0x00571385
// FUNCTION: fn_07690
// OFFSET: 0x00571401
// FUNCTION: fn_07691
ASB7_SKILL_VALUE(SK_KN_BOWLINGBASH, GetVAL1, 0x2719)  // 0x4649af
ASB7_SKILL_VALUE(SK_KN_BOWLINGBASH, GetVAL2, 0x271a)  // 0x464a2b
ASB7_SKILL_VALUE(SK_MS_BOWLINGBASH, GetVAL1, 0x2719)  // 0x571385
ASB7_SKILL_VALUE(SK_MS_BOWLINGBASH, GetVAL2, 0x271a)  // 0x571401
