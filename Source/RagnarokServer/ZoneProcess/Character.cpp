// CCharacter (Character.cpp): see Character.h.
#include "Character.h"
#include "GVar.h"
#include "AegisChanges.h"
#include "MapRes.h"
#include "MapTypeProperty.h"
#include "CDisconnectLog.h"
#include "ZoneEnums.h"
#include "Actor.h"
#include "NPC.h"

// OFFSET: 0x00683699
// FUNCTION: fn_16113
CCharacter::CCharacter()
{
	m_mapRes = NULL;

	m_fvars.push_back(&m_fvarb_BODYSTATE_FREEZING_Cancel);
	m_fvars.push_back(&m_fvarb_BODYSTATE_STUN_Cancel);
	m_fvars.push_back(&m_fvarb_BODYSTATE_SLEEP_Cancel);
	m_fvars.push_back(&m_fvarb_HEALTH_POISON_Cancel);
	m_fvars.push_back(&m_fvarb_HEALTH_CURSE_Cancel);
	m_fvars.push_back(&m_fvarb_HEALTH_SILENCE_Cancel);
	m_fvars.push_back(&m_fvarb_HEALTH_CONFUSION_Cancel);
	m_fvars.push_back(&m_fvarb_HEALTH_BLIND_Cancel);
	m_fvars.push_back(&mfvarb_RNG_Physics_ATKED_Cancel);
	m_fvars.push_back(&mfvarb_Skill_ATKED_Cancel);
	m_fvars.push_back(&mfvarm_Melee_Physics_ATKED_Cancel_Percent);
	m_fvars.push_back(&mfvarm_Magic_ATKED_Cancel_Percent);
	m_fvars.push_back(&m_fvarm_Item_DEF_INC_Percent);
	m_fvars.push_back(&m_fvarm_Item_DEF_DEC_Percent);
	m_fvars.push_back(&m_fvars_Item_DEF_INC_Amount);
	m_fvars.push_back(&m_fvarm_Status_DEF_INC_Percent);
	m_fvars.push_back(&m_fvars_Status_DEF_INC_Amount);
	m_fvars.push_back(&m_fvarb_HEALTH_BLOODING_Cancel);
	m_fvars.push_back(&m_fvarb_BODYSTATE_STONECURSE_Cancel);
	m_fvars.push_back(&m_fvarm_Move_Speed_DEC_Percent);
	m_fvars.push_back(&m_fvarind_Appoint_Skill_MATK_Percent);
	m_fvars.push_back(&m_fvarindhistory_Appoint_Skill_Change_Property);
	m_fvars.push_back(&m_fvarindminhistory_UseSkill_SPcost_Percent);
	m_fvars.push_back(&m_fvarindmaxhistory_UseSkill_ConsumItem_CancelPermil);
	m_fvars.push_back(&m_fvarh_ATK_Property);
	m_fvars.push_back(&m_fvarshistory_INC_ItemATK_Percent);
	m_fvars.push_back(&m_fvarshistory_ItemATK_Amount);
	m_fvars.push_back(&m_fvarindsumhistory_GlobalPostDelay_Percent);
	m_fvars.push_back(&m_fvars_Item_MDEF_INC_Amount);
	m_fvars.push_back(&m_fvarm_Item_MDEF_INC_Percent);
	m_fvars.push_back(&m_fvarm_Item_MDEF_DEC_Percent);
	m_fvars.push_back(&m_fvarshistory_ItemMATK_Amount);
	m_fvars.push_back(&m_fvars_FinalDamage_DEC_Amount);
	m_fvars.push_back(&m_fvarPassiveSKHPRecovery);
	m_fvars.push_back(&m_fvarPassiveSKSPRecovery);
	m_fvars.push_back(&m_fvarshistory_NearPhysicsAtkPercent);
	m_fvars.push_back(&m_fvarb_WearTakeOff_Forbid);
	m_fvars.push_back(&m_fvarb_MoveBlock);
	m_fvars.push_back(&m_fvarb_SkillUseBlock);
	m_fvars.push_back(&m_fvarb_ItemUseBlock);
	m_fvars.push_back(&m_fvarb_MeleeAtkBlock);
	m_fvars.push_back(&m_fvarb_ItemMoveBlock);
	m_fvars.push_back(&m_asb6Fvar320);
	m_fvars.push_back(&m_asb6Fvar400);
	m_fvars.push_back(&m_asb6Fvar418);
	m_fvars.push_back(&m_fvarmin_SetNumDEF);
	m_fvars.push_back(&m_fvarmin_SetNumMDEF);
	m_fvars.push_back(&m_fvarmin_SetNumItemDEF);
	m_fvars.push_back(&m_fvarmin_SetNumItemMDEF);
	m_fvars.push_back(&m_fvarmh_Physics_Damage_INC_Percent);
	m_fvars.push_back(&m_fvarmh_Physics_Damage_DEC_Percent);
	m_fvars.push_back(&m_fvarshistory_Magic_Damage_INC_Percent);
	m_fvars.push_back(&m_fvarshistory_Magic_Damage_DEC_Percent);
	m_fvars.push_back(&m_fvars_MaxItemWeight_INC_Amount);
	m_fvars.push_back(&m_asb6Fvar4c);
	m_events.push_back(&m_attackedEvent);
	m_events.push_back(&m_normalAttackedEvent);
	m_fvars.push_back(&m_fvarb_HideFromMonster);
	m_fvars.push_back(&m_fvarm_Move_Speed_INC_Percent);
	const int restriction = CGVar::GetObj()->GetOptionRestrictions();
	m_fvarind_AttackedDamagePercent_Property.SetLimit(-restriction);
	m_fvarind_AttackedMDamagePercent_Property.SetLimit(-restriction);
	m_fvars.push_back(&m_fvarind_AttackedDamagePercent_Property);
	m_fvars.push_back(&m_fvarind_AttackedMDamagePercent_Property);
	m_fvars.push_back(&m_fvarind_AttackDamagePercent_Property);
	m_fvars.push_back(&m_fvarind_AttackMDamagePercent_Property);
	m_fvars.push_back(&m_fvarind_MagicDamagePercent_Property);
	m_resistByProperty.SetLimit(restriction);
	m_fvarind_MeleeTolerance_Property.SetLimit(restriction);
	m_fvarind_MagicTolerance_Property.SetLimit(restriction);
	m_fvars.push_back(&m_resistByProperty);
	m_fvars.push_back(&m_fvarind_MeleeTolerance_Property);
	m_fvars.push_back(&m_fvarind_MagicTolerance_Property);
	m_fvarind_Tolerance_Race.SetLimit(restriction);
	m_fvarind_PlusDamageSelf_Race.SetLimit(-restriction);
	m_fvars.push_back(&m_fvarind_IgnoreDEFCount_Race);
	m_fvars.push_back(&m_fvarind_ComaPercent_Race);
	m_fvars.push_back(&m_fvarind_SPAmount_Kill_Race);
	m_fvars.push_back(&m_fvarind_PlusDamageSelf_Race);
	m_fvars.push_back(&m_fvarind_PlusEXPPercent_Race);
	m_fvars.push_back(&m_fvarind_PlusCRIPercent_Race);
	m_fvars.push_back(&m_fvarind_PlusMDamagePercent_Race);
	m_fvars.push_back(&m_fvarind_IgnoreMDEFPercent_Race);
	m_fvars.push_back(&m_fvarind_IgnoreDEFPercent_Race);
	m_fvars.push_back(&m_fvarind_SPAmount_Attack_Race[0]);
	m_fvars.push_back(&m_fvarind_SPAmount_Attack_Race[1]);
	m_fvars.push_back(&m_fvarind_PlusDamage_Race);
	m_fvars.push_back(&m_fvarind_Tolerance_Race);
	m_fvarind_AttackedDamagePercent_Scale.SetLimit(-restriction);
	m_fvarind_AttackedMDamagePercent_Scale.SetLimit(-restriction);
	m_fvars.push_back(&m_fvarind_AttackedDamagePercent_Scale);
	m_fvars.push_back(&m_fvarind_AttackDamagePercent_Scale);
	m_fvars.push_back(&m_fvarind_AttackedMDamagePercent_Scale);
	m_fvars.push_back(&m_fvarind_AttackMDamagePercent_Scale);
	m_fvarind_AttackedDamage_Class.SetLimit(-restriction);
	m_fvars.push_back(&m_fvarind_AttackedDamage_Class);
	m_fvars.push_back(&m_fvarind_AttackDamage_Class);
	m_fvars.push_back(&m_fvars_DestroySP_Probability);
	m_fvars.push_back(&m_fvars_DestroySP_Percent);
	m_fvars.push_back(&m_fvars_SPAmount_Action);
	m_fvars.push_back(&m_fvars_PerfectDodge);
	m_fvars_AttackedDamagePercent_RNG.SetLimit(-restriction);
	m_fvars.push_back(&m_fvars_AttackedDamagePercent_RNG);
	m_fvars.push_back(&m_fvars_AttackDamagePercent_RNG);
	m_fvars.push_back(&m_fvars_ResistHandicapState);
	m_fvars.push_back(&m_fvarb_ImmuneProperty_Nothing);
	m_fvars.push_back(&m_fvarb_ImmuneProperty_Water);
	m_fvars.push_back(&m_fvarb_ImmuneProperty_Ground);
	m_fvars.push_back(&m_fvarb_ImmuneProperty_Fire);
	m_fvars.push_back(&m_fvarb_ImmuneProperty_Wind);
	m_fvars.push_back(&m_fvarb_ImmuneProperty_Poison);
	m_fvars.push_back(&m_fvarb_ImmuneProperty_Saint);
	m_fvars.push_back(&m_fvarb_ImmuneProperty_Darkness);
	m_fvars.push_back(&m_fvarb_ImmuneProperty_Telekinesis);
	m_fvars.push_back(&m_fvarb_ImmuneProperty_Undead);
	m_fvars.push_back(&m_fvarb_DamageHeal1);
	m_fvars.push_back(&m_fvarb_DamageHeal2);
	m_fvars.push_back(&m_fvarb_DamageHeal3);
	m_fvars_AttackedWeaponPowerPercent_Race.SetLimit(-restriction);
	m_fvars_AttackedRangeWeaponPowerPercent.SetLimit(-restriction);
	m_fvars.push_back(&m_fvars_AttackedWeaponPowerPercent_Race);
	m_fvars.push_back(&m_fvars_AttackedRangeWeaponPowerPercent);
	m_fvars.push_back(&m_fvars_AttackRangeWeaponPowerPercent);
	m_fvars.push_back(&m_fvars_Clairvoyance);
}

// OFFSET: 0x00684EC7
// FUNCTION: fn_16140
CCharacter::~CCharacter()
{
}

CTriggerSetAttackedIn::CTriggerSetAttackedIn()
{
}

// OFFSET: 0x00722969
// FUNCTION: fn_20168
CTriggerSetAttackedIn::~CTriggerSetAttackedIn()
{
	m_List.clear();
}

void CTriggerSetAttackedIn::Add(const int in_ID, FUNC in_Func)
{
	m_List.push_back(lcData(in_ID, in_Func));
}

void CTriggerSetAttackedIn::Remove(const int in_ID)
{
	std::vector<lcData>::iterator iter = std::find(m_List.begin(), m_List.end(), lcData(in_ID, NULL));
	if (iter != m_List.end())
		m_List.erase(iter);
}

void CTriggerSetAttackedIn::Call(CCharacter* in_cpChar)
{
	for (std::vector<lcData>::iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		iter->func(in_cpChar);
}

// OFFSET: 0x0047960D
// FUNCTION: fn_03509
template std::vector<CTriggerSetNormalAttackedIn::lcData>::~vector();

CTriggerSetNormalAttackedIn::CTriggerSetNormalAttackedIn()
{
}

CTriggerSetNormalAttackedIn::~CTriggerSetNormalAttackedIn()
{
}

// OFFSET: 0x00722D2A
// FUNCTION: fn_20184
void CTriggerSetNormalAttackedIn::Add(const int in_ID, FUNC in_Func)
{
	m_List.push_back(lcData(in_ID, in_Func));
}

// OFFSET: 0x00722CCD
// FUNCTION: fn_20183
void CTriggerSetNormalAttackedIn::Remove(const int in_ID)
{
	std::vector<lcData>::iterator iter = std::find(m_List.begin(), m_List.end(), lcData(in_ID, NULL));
	if (iter != m_List.end())
		m_List.erase(iter);
}

void CTriggerSetNormalAttackedIn::Call(CCharacter* in_cpChar)
{
	for (std::vector<lcData>::iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		iter->func(in_cpChar);
}
// OFFSET: 0x006860FC
// FUNCTION: fn_16193
int CCharacter::IsItPossible(int property)
{
	if (m_mapRes == NULL)
		return 0;

	return m_mapRes->IsItPossible(property);
}

// OFFSET: 0x00685FCF
// FUNCTION: fn_16184
void CCharacter::Init()
{
	m_mapRes = NULL;
	SetSectionList(NULL);
	CHARACTER_PROPERTY_INFO& info = m_characterPInfo;
	info.bodyState = BODYSTATE_NORMAL;
	info.healthState = 0;
	info.effectState = 0;
	info.armor = 0;
	info.currentProperty = 0;
	info.attack = 0;
	for (std::list<COMMAND_QUEUE>::iterator iter = m_commandQueue.begin(); iter != m_commandQueue.end(); ++iter)
		iter->executionTime = 0;
	m_InstantVar.Init();
	RecycleInit();
}

// OFFSET: 0x0068620B
// FUNCTION: fn_16197
void CCharacter::RecycleInit()
{
	for (std::vector<FactorVAR::Fvar*>::iterator iter = m_fvars.begin(); iter != m_fvars.end(); ++iter)
		(*iter)->Init();
	for (std::vector<NTriggerSet*>::iterator iter = m_events.begin(); iter != m_events.end(); ++iter)
		(*iter)->Init();
}

// OFFSET: 0x00685EB0
// FUNCTION: fn_16177
void CCharacter::AddErrorCnt(const char* filename, const int line, const unsigned long count, const unsigned long time)
{
	if (this == NULL)
		return;
	if (GetType() == PC_TYPE && CDisconnectLog::GetObj()->GetOutput() == true && count != 0xffff
		&& GetErrorCount() < MAX_ERROR_TOLERANCE)
	{
		CDisconnectLog::GetObj()->WriteFmt(filename, line, "AID(%d) Cnt(%d/%d)", GetAccountID(), count, GetErrorCount());
	}

	CClient::AddErrorCnt(filename, line, count, time);
}

// OFFSET: 0x00686182
// FUNCTION: fn_16196
int CCharacter::OnMsg(CCharacter* sender, CCharacter* receiver, unsigned long msgID, int par1, int par2, int par3,
	MSGpar::CVar par4)
{
	switch (msgID)
	{
	case CM_SHOWEFFECT:
		OnShowEffect(par1);
		break;
	case CM_INSTANTVAR_GET:
		return m_InstantVar(static_cast<CInstantVar::enumVAR>(par1));
	case CM_INSTANTVAR_SET:
		m_InstantVar(static_cast<CInstantVar::enumVAR>(par1), par2);
		break;
	case CM_INSTANTVAR_ADD:
		m_InstantVar(static_cast<CInstantVar::enumVAR>(par1), (int)m_InstantVar(static_cast<CInstantVar::enumVAR>(par1)) + par2);  // 0x6861c1: added in 32 bits
		break;
	case CM_SHOWSCRIPT:
		OnShowScript(reinterpret_cast<const char*>(par1));
		break;
	}

	return 0;
}

// FOLDED: fn_01385
int CCharacter::IsAvoidable(int race, int _class, int level)
{
	return 0;
}

// OFFSET: 0x00685F83
// FUNCTION: fn_16179
int CCharacter::GetParameterValue(unsigned short id, int& value)
{
	value = 0;
	return 0;
}

// OFFSET: 0x00685F92
// FUNCTION: fn_16180
PARAMVALUE CCharacter::GetParameterValue64(unsigned short id)
{
	int value = 0;
	GetParameterValue(id, value);
	return value;
}

// FOLDED: fn_00632
void CCharacter::UpdateParameterValue(unsigned short id, PARAMVALUE value)
{
}

// OFFSET: 0x00686166
// FUNCTION: fn_16195
void CCharacter::MultiCast(char* buf, int len, int in_range)
{
	m_neighborCache.OnMultiCast(this, len, buf, in_range);
}

// OFFSET: 0x0068607F
// FUNCTION: fn_16192
int CCharacter::IsDirectPath(CCharacter* ch, int isClientPath)
{
	if (m_mapRes == NULL || ch->m_mapRes == NULL || m_mapRes != ch->m_mapRes)
		return 0;

	int sx;
	int sy;
	int dx;
	int dy;
	GetParameterValue(VAR_CURXPOS, sx);
	GetParameterValue(VAR_CURYPOS, sy);
	ch->GetParameterValue(VAR_CURXPOS, dx);
	ch->GetParameterValue(VAR_CURYPOS, dy);
	return m_mapRes->IsDirectPath(sx, sy, dx, dy, isClientPath);
}

// OFFSET: 0x0068623E
// FUNCTION: fn_16198
void CCharacter::SetSectionList(std::vector<CCharacter*>* sectionList)
{
	m_sectionList = sectionList;
}

// OFFSET: 0x00685FAE
// FUNCTION: fn_16181
std::vector<CCharacter*>* CCharacter::GetSectionList()
{
	return m_sectionList;
}

// OFFSET: 0x00685FB5
// FUNCTION: fn_16182
int CCharacter::GetWeaponProperty(int position, int isArrowProperty)
{
	return m_characterPInfo.attack;
}

// OFFSET: 0x00686066
// FUNCTION: fn_16191
bool CCharacter::IsBattleFieldMode()
{
	if (m_mapRes == NULL)
		return false;

	if (m_mapRes->IsBattleField())
		return true;

	return false;
}

// OFFSET: 0x00686115
// FUNCTION: fn_16194
bool CCharacter::IsTargetInBattleField(CCharacter* target, unsigned long flag, int& isEnemy)
{
	isEnemy = TRUE;
	if (target == NULL || !IsBattleFieldMode())
		return false;

	if ((flag & 4) == 0)
	{
		const char campID = GetCampID();
		if (campID == target->GetCampID())
			isEnemy = FALSE;
	}

	return true;
}

// FOLDED: fn_04054
int CCharacter::IsSiegeMode()
{
	return IsItPossible(MAPPROPERTY_SIEGE);
}

// FOLDED: fn_01372
void CCharacter::DisableCommand(unsigned long commandID)
{
}

// FOLDED: fn_00180
COMMAND_QUEUE* CCharacter::SearchCommand(unsigned long commandID)
{
	return NULL;
}

// FOLDED: fn_01346
unsigned long CCharacter::GetState()
{
	return 0;
}

// FOLDED: fn_07692
int CCharacter::GetScale()
{
	return 1;
}

// FOLDED: fn_07692
int CCharacter::IsDamageMotionPossible()
{
	return 1;
}

// FOLDED: fn_01346
int CCharacter::IsInitingState()
{
	return 0;
}

// FOLDED: fn_01346
int CCharacter::IsLucky()
{
	return 0;
}

// the reflected damage a character takes, at most the larger of its maximum HP and that HP scaled by its level percent
// OFFSET: 0x00685F23
// FUNCTION: fn_16178
void ConstraintReflectDamage(CCharacter* const in_cpCharacter, int& io_Damage)
{
	if (in_cpCharacter == NULL)
		return;

	int maxHP = 0;
	int level = 0;
	in_cpCharacter->GetParameterValue(VAR_MAXHP, maxHP);
	in_cpCharacter->GetParameterValue(VAR_CLEVEL, level);
	const int limit = static_cast<int>(max(maxHP, level / 100.0 * maxHP));  // windows.h's max
	if (io_Damage > limit)
		io_Damage = limit;
}

// folded in the base build, bytes read from its twin
// FOLDED: fn_01347
__declspec(noinline) int CActor::ModifyVariableSKcastingTM(const int, const int)
{
	return 0;
}

// OFFSET: 0x00429E90
// FUNCTION: fn_01347
__declspec(noinline) int CActor::ModifyFixedSKcastingTM(const int, const int)
{
	return 0;
}

// OFFSET: 0x0042C38B
// FUNCTION: fn_01385
__declspec(noinline) short CActor::GetAttackSuccessPercent(CCharacter*, const int, int)
{
	return 0;
}


