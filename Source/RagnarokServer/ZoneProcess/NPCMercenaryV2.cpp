#define _USE_32BIT_TIME_T  // time_t as the zone has it
// CNpcMercenary: a hired mercenary (its contract time, faith, skills, devotion and enemies).
#include "AegisChanges.h"
#include "GameNames.h"
#include "NPCMercenaryV2Includes.h"
#include "PACKET_ZC_NOTIFY_SKILL2.h"

// CNpcMercenary, the constructor to OnBLESSING_FROM_ACOLYTE (part of NPCMercenaryV2.cpp).
#include "NMemoryHelper.h"
#include "SkillTypeInfoMgr.h"
#include "SkillTypeInfo.h"
#include "MapRes.h"
#include "ActorScheduler.h"
#include "MSG_TYPE.h"
#include "SKILLATTACK_MSG.h"
#include "SKILLINFO.h"
#include "EFFECTIVE_INFO.h"
#include "EStateTypeInfoMgr.h"
#include "EStateTypeInfo.h"
#include "CharBuff.h"
#include <mmsystem.h>
#include <time.h>
#include <string.h>

int GetIndexFromBitFlag(int in_Flag);

// OFFSET: 0x00571E3A
// FUNCTION: fn_07716
CNpcMercenary::CNpcMercenary()
	: m_SKPoint(0), m_approval_monster_kill_counter(0), m_total_call_number(0), m_faith2(0), m_bReady(false), m_lastTargetAID(0)
{
	m_type = 9;
}

// OFFSET: 0x00571EBA
// FUNCTION: fn_07717
CNpcMercenary::~CNpcMercenary()
{
}

// OFFSET: 0x00572A89
// FUNCTION: fn_07753
void CNpcMercenary::InitCore()
{
	CNPC::InitCore();
	m_ExpireTM = (long)time(0) + 0x708;
	m_SKPoint = 10;
	m_approval_monster_kill_counter = 0;
	m_Skill.clear();
	m_bReady = false;
	unsigned long t = timeGetTime();
	m_timerState.Init(t, 0x15e);
	m_Teleport.Init();
	m_gageRefreshTime = t;
	m_AttReqLastTime = t;
	m_lastTargetAID = 0;
	InitEnemyInfo();
	memset(&m_ActiveSkillCount, 0, 0x10);
}

// OFFSET: 0x00573673
// FUNCTION: fn_07771
void CNpcMercenary::OnDead(unsigned long killer , int in_unknown1, int in_unknown2)
{
	ChangeFAITH(-1);
	if (m_bDevotion == true)
		OnDEVOTIONLIST_REMOVE(GetParentAID());
	InstanceCCharacterMgr()->SendMsg(this, GetParentAID(), CM_MERCE_DELETE, GetAccountID(), 0, 0, MSGpar::CVar());
}

// OFFSET: 0x0057477B
// FUNCTION: fn_07792
void CNpcMercenary::Release()
{
	OnMsg(this, this, CM_DISAPPEAR, 0, 0, 0, MSGpar::CVar());
	m_myParentAID = 0;
}

// FOLDED: fn_07469
void CNpcMercenary::SetInvincibleTimeInfo(unsigned long in_Time, int in_SkillID)
{
	std::map<unsigned long, unsigned long>& info = m_invincibleInfo;
	info[in_SkillID] = timeGetTime() + in_Time;
}

// FOLDED: fn_07446
bool CNpcMercenary::GetInvincibleTimeInfo(int in_SkillID)
{
	std::map<unsigned long, unsigned long>::iterator it = m_invincibleInfo.find(in_SkillID);
	if (it == m_invincibleInfo.end())
		return 0;
	if (it->second < timeGetTime())
	{
		m_invincibleInfo.erase(it);
		return 0;
	}
	return 1;
}

// FOLDED: fn_06750
short CNpcMercenary::GetIntValue() const
{
	short v = m_characterInfo.IntAmount;
	v += m_characterInfo.Int;
	return v;
}

// OFFSET: 0x005724FB
// FUNCTION: fn_07734
int CNpcMercenary::GetMagicAttPower()
{
	short v = (unsigned short)GetIntValue();
	return v + (v / 5) * (v / 5);
}

// OFFSET: 0x005736C2
// FUNCTION: fn_07772
void CNpcMercenary::OnEmployTimeExpire()
{
	if (GetParentAID() != 0)
	{
		ChangeFAITH(1);
		InstanceCCharacterMgr()->SendMsg((CCharacter*)0, GetParentAID(), CM_MERCE_DELETE, GetAccountID(), 1, 0, MSGpar::CVar());
	}
}

// OFFSET: 0x00572A25
// FUNCTION: fn_07750
int CNpcMercenary::GetTypicalJob() const
{
	return GetTypicalJob(GetJob());
}

// OFFSET: 0x00572A33
// FUNCTION: fn_07751
int CNpcMercenary::GetTypicalJob(const int in_Job)
{
	switch (in_Job)
	{
	case JT_MER_ARCHER01:
	case JT_MER_ARCHER02:
	case JT_MER_ARCHER03:
	case JT_MER_ARCHER04:
	case JT_MER_ARCHER05:
	case JT_MER_ARCHER06:
	case JT_MER_ARCHER07:
	case JT_MER_ARCHER08:
	case JT_MER_ARCHER09:
	case JT_MER_ARCHER10:
		return 0x1781;
	case JT_MER_LANCER01:
	case JT_MER_LANCER02:
	case JT_MER_LANCER03:
	case JT_MER_LANCER04:
	case JT_MER_LANCER05:
	case JT_MER_LANCER06:
	case JT_MER_LANCER07:
	case JT_MER_LANCER08:
	case JT_MER_LANCER09:
	case JT_MER_LANCER10:
		return 0x178b;
	case JT_MER_SWORDMAN01:
	case JT_MER_SWORDMAN02:
	case JT_MER_SWORDMAN03:
	case JT_MER_SWORDMAN04:
	case JT_MER_SWORDMAN05:
	case JT_MER_SWORDMAN06:
	case JT_MER_SWORDMAN07:
	case JT_MER_SWORDMAN08:
	case JT_MER_SWORDMAN09:
	case JT_MER_SWORDMAN10:
		return 0x1795;
	}
	return 0x179f;
}

// OFFSET: 0x00572B7B
// FUNCTION: fn_07757
int CNpcMercenary::IsInitingState()
{
	CPC* owner = GetOwner();
	if (!owner)
		return 1;
	return owner->IsInitingState();
}

// ASB6 0x5215d6 (one body for the three followers): monsters pass over it under King's Grace only, hidden or not
// FOLDED: fn_07756
int CNpcMercenary::IsAvoidable(int race, int _class, int level)
{
	return m_asb6Fvar400() ? 1 : 0;
}

// OFFSET: 0x00572FBD
// FUNCTION: fn_07760
int CNpcMercenary::IsTarget(CCharacter* in_pCh, unsigned long in_Flag)
{
	if (!in_pCh)
		return 0;
	if (IsInitingState())
		return 0;
	CPC* owner = GetOwner();
	if (!owner)
		return 0;
	if (owner->GetEffective(EFST_NOACTION_WAIT, 0))
		return 0;
	int type = in_pCh->GetType();
	if (type == NPC_MOB_TYPE)
		return 1;
	if (!owner->IsItPossible(0) && !owner->IsSiegeMode() && !owner->IsBattleFieldMode())
		return 0;
	if (type != PC_TYPE)
	{
		if (type < 8 || type > 10)
			return 0;
		in_pCh = ((CNPC*)in_pCh)->GetMyOwner();
	}
	if (!in_pCh)
		return 0;
	if ((in_Flag & 4) == 0 && (owner->IsMyPartyMember(in_pCh->GetAccountID()) || owner->IsMyGuildMember(in_pCh, 1)))
		return 0;
	return 1;
}

// OFFSET: 0x00572106
// FUNCTION: fn_07724
void CNpcMercenary::BroadcastHP()
{
	CPC* owner = GetOwner();
	if (owner)
		owner->BroadcastHP(GetAccountID(), m_characterInfo.hp, GetMaxHP());
}

// OFFSET: 0x005722B3
// FUNCTION: fn_07726
void CNpcMercenary::ChangeHP(int in_Amount)
{
	m_characterInfo.hp += in_Amount;
	if (m_characterInfo.hp < 0)
		m_characterInfo.hp = 0;
	if (m_characterInfo.hp > GetMaxHP())
		m_characterInfo.hp = GetMaxHP();
	NotifyParameter(VAR_HP, m_characterInfo.hp);
	BroadcastHP();
}

// FOLDED: fn_07727
void CNpcMercenary::ChangeSP(int in_Amount)
{
	m_characterInfo.sp += in_Amount;
	if (m_characterInfo.sp < 0)
		m_characterInfo.sp = 0;
	if (m_characterInfo.sp > GetMaxSP())
		m_characterInfo.sp = GetMaxSP();
	NotifyParameter(VAR_SP, m_characterInfo.sp);
}

// OFFSET: 0x00574AD8
// FUNCTION: fn_07801
void CNpcMercenary::UpdateParameterValue(unsigned short in_VarID, PARAMVALUE in_Value)
{
	switch (in_VarID)
	{
	case VAR_SPEEDAMOUNT:
		if (m_npcSkill.m_spellCastingSKID != 0)
		{
			const int level = GetSKLevel(0x116);
			if (level != 0)
			{
				m_characterTimeInfo.SpeedMount = (0x23 - level) * 5;
				NotifyParameter(VAR_SPEED, GetSpeed());  // base: parameter 0 is the walk speed, not 0x73
				break;
			}
		}
		{
			const int haste = GetMoveSlowValue() + GetMoveHasteValue1() + GetMoveHasteValue2();
			m_characterTimeInfo.SpeedMount = 100 - haste < 0x28 ? 0x28 : 100 - haste;
			NotifyParameter(VAR_SPEED, GetSpeed());
			break;
		}
	case VAR_AGI:
		if (m_characterInfo.Agi + in_Value < 0)
			m_characterInfo.Agi = 0;
		else
			m_characterInfo.Agi += in_Value;
		NotifyParameter(VAR_ASPD, GetAttackMotionTime());
		NotifyParameter(VAR_BASICAVOIDANCE, GetAvoidPercent_Client());
		break;
	case VAR_HP:
		ChangeHP(in_Value);
		break;
	case VAR_SP:
		ChangeSP(in_Value);
		break;
	case VAR_BASICAVOIDANCE:
		NotifyParameter(in_VarID, GetAvoidPercent_Client());
		break;
	case VAR_ATTPOWER:
	{
		const int value = GetAttackPoint(0, 0, 0);
		NotifyParameter(in_VarID, value);
	}
		break;
	case VAR_HITSUCCESSVALUE:
		NotifyParameter(in_VarID, GetAttSucPercent());
		break;
	case VAR_MAXHP:
		CNPC::UpdateParameterValue(in_VarID, in_Value);
		NotifyParameter(in_VarID, GetMaxHP());
		break;
	case VAR_MAXSP:
		CNPC::UpdateParameterValue(in_VarID, in_Value);
		NotifyParameter(in_VarID, GetMaxSP());
		break;
	case VAR_ASPD:
		CNPC::UpdateParameterValue(in_VarID, in_Value);
		NotifyParameter(in_VarID, GetAttackMotionTime());
		break;
	default:
		CNPC::UpdateParameterValue(in_VarID, in_Value);
		break;
	}
}

// OFFSET: 0x00573D76
// FUNCTION: fn_07781
void CNpcMercenary::OnTimer()
{
	if (time(0) >= m_ExpireTM)
		OnEmployTimeExpire();
}

// ASB6 0x51ea92: every way out but the first and Release's runs the scheduled tasks, as CNpcMob and CNpcHomun do
#define MERCENARY_PROCESS_END() { CActor::Process(); return; }
// OFFSET: 0x00573B1C
// FUNCTION: fn_07777
void CNpcMercenary::OnProcess()
{
	unsigned long CurTimeMS = timeGetTime();
	if (m_characterInfo.isValid == 0)
		return;
	CheckCommandQueue();
	if (m_currentState == DEAD_ST)
		MERCENARY_PROCESS_END();
	m_npcUpdater.CheckMove();
	OnTimer();
	m_npcUpdater.CheckState();
	if (!m_Teleport.isCheckTime(CurTimeMS))
		MERCENARY_PROCESS_END();
	CPC* owner = GetOwner();
	if (!owner)
		MERCENARY_PROCESS_END();
	if (owner->m_pcBattle.GetMercenaryID() != GetAccountID())
	{
		Release();
		return;
	}
	if (owner->m_mapRes == m_mapRes && owner->IsMyArea(this, 0xf) == 0)
	{
		if (m_Teleport.isActive() == true)
		{
		int xPos = 0, yPos = 0;
		owner->GetParameterValue(VAR_CURXPOS, xPos);
		owner->GetParameterValue(VAR_CURYPOS, yPos);
		COMMAND_QUEUE command;
		command.commandID = TELEPORT_IN;
		command.executionTime = timeGetTime() + GetAttackMotionTime() + 0x1f4;
		command.sender = GetAccountID();
		command.par1 = (unsigned long)m_mapRes->m_mapName;
		command.par2 = xPos;
		command.par3 = yPos;
		command.par4 = 0;
		InsertCommand(&command);
		m_Teleport.SetActive(false);
		}
	}
	else
	{
		m_Teleport.SetActive(true);
	}
	CActor::Process();
}
#undef MERCENARY_PROCESS_END

// OFFSET: 0x005724F3
// FUNCTION: fn_07733
short CNpcMercenary::GetJob() const
{
	return m_characterInfo.job;
}

// OFFSET: 0x005729F2
// FUNCTION: fn_07749
CNpcMercenary::MERSkill* CNpcMercenary::GetSkill(const int in_SKID) const
{
	SKILLCONTAINER::const_iterator it = m_Skill.find(in_SKID);
	if (it == m_Skill.end())
		return 0;
	return const_cast<MERSkill*>(&it->second);
}

// OFFSET: 0x005734A1
// FUNCTION: fn_07768
void CNpcMercenary::OnATKSKILL_TOCHAR_MER(const int in_SKID, const int in_Level, const MSG_TYPE4_FIVEDWORD* in_pData)
{
	const int skLevel = (int)in_pData->data5;
	// TODO(npc42): register-passed arguments of the base build read as target AID (eax) and data (ebx); confirm against the header names.
	unsigned long in_TargetAID = (unsigned long)in_Level;
	UpdateParameterValue(VAR_SP, -(int)in_pData->data4);
	SKILLATTACK_MSG msg;
	msg.SKID = (unsigned short)in_SKID;
	msg.targetAID = in_TargetAID;
	msg.m_HitCount = (short)in_pData->data3;
	msg.actionType = ACTION_SKILL;
	msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
	msg.skLevel = msg.m_SKLevel = (short)skLevel;
	msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
	switch (in_SKID)
	{
	case SKID_HFLI_MOON:
		msg.m_Flag = 1;
		SkillAttack(&msg, in_pData->data1, in_pData->data2, false);
		break;
	case SKID_HFLI_SBR44:
	{
		CCharacter* target = InstanceCCharacterMgr()->FastFindCharacter(in_TargetAID);
		if (target)
		{
			msg.par1 = in_pData->data1;
			msg.par1 -= GetModifiedTargetTotalDEF(target);
			if (msg.par1 < 1)
				msg.par1 = 1;
			msg.msgtype = 1;
			SkillAttack(&msg, 0x64, 0x64, false);
		}
		break;
	}
	case SKID_HVAN_CAPRICE:
		msg.SKID = *(unsigned short*)in_pData;
		SkillAttack(&msg, 0x64, 0x64, false);
		break;
	default:
		SkillAttack(&msg, in_pData->data1, in_pData->data2, false);
		break;
	}
	BeginSkillPostDelay((unsigned short)in_SKID, skLevel);
}

// FOLDED: fn_07766
void CNpcMercenary::OnADD_EXP(CCharacter* in_pSender, const int in_Exp)
{
	if (in_Exp > 0)
		InstanceCCharacterMgr()->SendMsg(in_pSender, m_myParentAID, CM_ADD_EXP, in_Exp, 0, 0, MSGpar::CVar());
}

// FOLDED: fn_07779
void CNpcMercenary::OnSHARE_JOBEXP(CCharacter* in_pSender, const int in_Exp)
{
	InstanceCCharacterMgr()->SendMsg(in_pSender, m_myParentAID, CM_SHARE_JOBEXP, in_Exp, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x005720B4
// FUNCTION: fn_07723
void CNpcMercenary::Approval_Monster_Kill()
{
	if (m_approval_monster_kill_counter >= 0x7fffffff)
		return;
	++m_approval_monster_kill_counter;
	NotifyParameter(0xbd, m_approval_monster_kill_counter);
	if (GetTypicalJob() != 0x179f && m_approval_monster_kill_counter % 0x32 == 0)
		ChangeFAITH(1);
}

// OFFSET: 0x00571F84
// FUNCTION: fn_07719
CNpcMercenary& CNpcMercenary::operator=(const CPCBattleMercenary::TypicalJobInfo& in_Info)
{
	m_total_call_number = in_Info.tatal_call_number;
	m_faith2 = in_Info.faith;
	return *this;
}

// OFFSET: 0x00571F2B
// FUNCTION: fn_07718
CNpcMercenary& CNpcMercenary::operator=(const CMercenaryDBV2::DBINFO& in_Info)
{
	m_approval_monster_kill_counter = in_Info.approval_monster_kill_counter;
	m_ExpireTM = _time32(NULL) + in_Info.RemainLifeSECOND;
	m_characterPInfo.bodyState = in_Info.BodyState;
	m_characterPInfo.healthState = in_Info.HealthState;
	m_characterPInfo.effectState = in_Info.EffectState;
	m_characterInfo.hp = in_Info.hp;
	m_characterInfo.sp = in_Info.sp;
	return *this;
}

// OFFSET: 0x0057271A
// FUNCTION: fn_07742
int CNpcMercenary::GetRemainLifeSECOND() const
{
	int r = m_ExpireTM - (long)time(0);
	if (r < 1)
		return 1;
	return r;
}

// OFFSET: 0x00571FA1
// FUNCTION: fn_07720
CNpcMercenary::operator CMercenaryDBV2::DBINFO()
{
	CMercenaryDBV2::DBINFO info = {0};
	info.TypicalJob = GetTypicalJob(m_characterInfo.job);
	info.Job = m_characterInfo.job;
	info.RemainLifeSECOND = GetRemainLifeSECOND();
	info.Property = m_characterPInfo.currentProperty;
	info.BodyState = m_characterPInfo.bodyState;
	info.HealthState = m_characterPInfo.healthState;
	info.EffectState = m_characterPInfo.effectState;
	info.hp = m_characterInfo.hp;
	info.sp = m_characterInfo.sp;
	info.approval_monster_kill_counter = m_approval_monster_kill_counter;
	if (info.HealthState & 0x20)
		info.HealthState &= ~0x20;
	if (info.EffectState & 0x1)
		info.EffectState &= ~0x1;
	if (info.EffectState & 0x2)
		info.EffectState &= ~0x2;
	if (info.EffectState & 0x4)
		info.EffectState &= ~0x4;
	if (info.EffectState & 0x2000)
		info.EffectState &= ~0x2000;
	if (info.BodyState == 6)
		info.BodyState = 1;
	return info;
}

// OFFSET: 0x00572074
// FUNCTION: fn_07721
CNpcMercenary::operator CPCBattleMercenary::TypicalJobInfo()
{
	CPCBattleMercenary::TypicalJobInfo info;
	info.tatal_call_number = m_total_call_number;
	info.faith = m_faith2;
	return info;
}

// OFFSET: 0x0057237E
// FUNCTION: fn_07729
short CNpcMercenary::GetCRI() const
{
	return m_characterInfo.Luk / 3 + 1;
}

// OFFSET: 0x0057238C
// FUNCTION: fn_07730
short CNpcMercenary::GetDEF() const
{
	int v = (short)(m_characterInfo.VitAmount + m_characterInfo.Vit);
	return (short)((v + m_characterInfo.clevel / 10 + v / 5) * m_characterInfo.DEFPercent / 100);
}

// OFFSET: 0x00572513
// FUNCTION: fn_07735
int CNpcMercenary::GetMaxSP()
{
	int base = m_characterInfo.maxsp;
	int p = m_charBuff2.GetParameterValue(VAR_MAXSPPERCENT);
	if (p)
		base += base * p / 100;
	return base;
}

// OFFSET: 0x0057253A
// FUNCTION: fn_07736
short CNpcMercenary::GetMdef() const
{
	return (short)((GetIntValue() / 5 + m_characterInfo.clevel / 10) * m_characterInfo.MDEFPercent / 100);
}

// OFFSET: 0x005733BF
// FUNCTION: fn_07765
void CNpcMercenary::OnADDSKILL(SKILLINFO* in_pSkill)
{
	unsigned short & skid = in_pSkill->SKID;
	if (!g_skillTypeInfoMgr.SearchSkillTypeInfo(skid))
		return;
	MERSkill* s = GetSkill((int)skid);
	if (s)
	{
		if (s->m_Type != 0)
		{
			s->m_SKID = skid;
			s->m_Level = in_pSkill->level;
			s->m_Type = in_pSkill->type;
		}
	}
	else
	{
		m_Skill.insert(std::pair<unsigned short, MERSkill>(skid, MERSkill(skid, in_pSkill->level, in_pSkill->type)));
	}
}

// OFFSET: 0x0057295C
// FUNCTION: fn_07745
int CNpcMercenary::GetSKType(const int in_SKID) const
{
	SKILLCONTAINER::const_iterator it = m_Skill.find(in_SKID);
	if (it == m_Skill.end())
		return -1;
	return it->second.m_Type;
}

// OFFSET: 0x00572927
// FUNCTION: fn_07744
int CNpcMercenary::GetSKLevel(const int in_SKID) const
{
	SKILLCONTAINER::const_iterator it = m_Skill.find(in_SKID);
	if (it == m_Skill.end())
		return 0;
	return it->second.m_Level;
}

// OFFSET: 0x0057426A
// FUNCTION: fn_07788
void CNpcMercenary::PacketSend_ZC_MER_SKILLINFO_LIST()
{
	CPC* owner = GetOwner();
	if (!owner)
		return;
	int len = 0;
	struct
	{
		short PacketType;
		unsigned short PacketLength;
	} header = { 0 };
	header.PacketType = HEADER_ZC_MER_SKILLINFO_LIST;
	header.PacketLength = 4;
	char entryBuf[0x800] = { 0 };
	for (SKILLCONTAINER::iterator it = m_Skill.begin(); it != m_Skill.end(); ++it)
	{
		CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)it->second.m_SKID);
		if (info == NULL)
			continue;
#pragma pack(push, 1)
		struct
		{
			unsigned short SKID;
			int type;
			short level;
			short spcost;
			short attackRange;
			char skillName[24];
			char upgradable;
		} entry = { 0 };
#pragma pack(pop)
		entry.SKID = (unsigned short)it->second.m_SKID;
		entry.type = info->GetType();
		entry.level = (short)it->second.m_Level;
		entry.spcost = info->GetSPCost((unsigned short)it->second.m_Level);
		entry.attackRange = info->GetAttackRange(it->second.m_Level);
		memcpy_s(entry.skillName, sizeof(entry.skillName), info->GetName(), 24);
		entry.upgradable = 0;
		memcpy_s(entryBuf + len, sizeof(entryBuf) - len, &entry, sizeof(entry));
		len += sizeof(entry);
		if (len + sizeof(entry) > sizeof(entryBuf))
		{
			len -= sizeof(entry);
			break;
		}
	}
	if (len <= 0 || len >= (int)sizeof(entryBuf))
		return;
	header.PacketLength += len;
	InstanceCCharacterMgr()->SendMsg((CCharacter*)0, owner, CM_SEND_PACKET, 4, (int)&header, 0, MSGpar::CVar());
	InstanceCCharacterMgr()->SendMsg((CCharacter*)0, owner, CM_SEND_PACKET, len, (int)entryBuf, 0, MSGpar::CVar());
}

// OFFSET: 0x0057443E
// FUNCTION: fn_07789
bool CNpcMercenary::ParseEffectData(const int in_Length, const unsigned char* in_pData)
{
	if (in_Length < 0)
		return false;
	if (in_Length == 0)
		return true;
	short third = 0, id = 0, value = 0;
	int offset = 0;
	while (offset < in_Length)
	{
		memcpy_s(&id, 2, in_pData + offset, 2);
		offset += 2;
		memcpy_s(&value, 2, in_pData + offset, 2);
		offset += 2;
		memcpy_s(&third, 2, in_pData + offset, 2);
		offset += 2;
		if ((unsigned short)value > 0x1c20)
			value = 0;
		SetEffective((unsigned short)id, (unsigned short)value * 1000, third, 0, 0, 1 , true, -1);
	}
	return true;
}

// OFFSET: 0x005723CD
// FUNCTION: fn_07731
int CNpcMercenary::GetEffectDBFmt(const unsigned char* in_pBuffer, const int in_MaxLength)
{
	// TODO(npc42): the buffer capacity (0x200 constant vs in_MaxLength) is unconfirmed.
	unsigned char* out = (unsigned char*)in_pBuffer;
	int len = 0;
	unsigned short value = 0;
	unsigned short remain = 0;
	unsigned long curTime = timeGetTime();
	unsigned short id = 0;
	std::map<int, EFFECTIVE_INFO>& effList = m_effectiveList;
	for (std::map<int, EFFECTIVE_INFO>::iterator it = effList.begin(); it != effList.end(); ++it)
	{
		id = (unsigned short)it->first;
		if (it->second.time == 0x270f && id != 0x1a)
			continue;
		ESTATE* estate = EStateTypeInfoMgr::GetObj()->GetPtr(id);
		if (!estate)
			continue;
		if (!estate->IsSave())
			continue;
		if (it->second.time > curTime)
			remain = (unsigned short)((it->second.time - curTime) / 1000);
		else
			remain = 0;
		value = (unsigned short)it->second.val[0];
		memcpy_s(out + len, in_MaxLength - len, &id, 2);
		len += 2;
		memcpy_s(out + len, in_MaxLength - len, &remain, 2);
		len += 2;
		memcpy_s(out + len, in_MaxLength - len, &value, 2);
		len += 2;
		if (len + 6 > in_MaxLength)
			break;
	}
	return len;
}

void CNpcMercenary::StartUseSkill()
{
	m_npcSkill.StartUseSkill();
	m_npcSkill.m_emoticon = -1;
	m_npcSkill.m_aiType = -1;
}

// OFFSET: 0x005737DA
// FUNCTION: fn_07775
void CNpcMercenary::OnKILLED(CCharacter* const in_pSender, CCharacter* const in_pTarget)
{
	if (!in_pTarget)
		return;
	CPC* owner = GetOwner();
	if (!owner)
		return;
	if (in_pTarget->GetType() != NPC_MOB_TYPE)
		return;
	int ownerLevel = 0, mobLevel = 0;
	in_pTarget->GetParameterValue(VAR_CLEVEL, mobLevel);
	owner->GetParameterValue(VAR_CLEVEL, ownerLevel);
	if (mobLevel < ownerLevel / 2)
		return;
	Approval_Monster_Kill();
}

// OFFSET: 0x005737C4
// FUNCTION: fn_07774
void CNpcMercenary::OnHEAL_SP(const int in_Amount)
{
	UpdateParameterValue(VAR_SP, in_Amount);
}

// OFFSET: 0x00573CDE
// FUNCTION: fn_07780
void CNpcMercenary::OnTIME_HEALTHSTATE(const int in_Par1, const int in_Par2, const int in_Par3)
{
	int idx = GetIndexFromBitFlag(in_Par3);
	if (m_HealthStateTime[idx][1] == 0x270f && in_Par2 != 0)
		return;
	if (in_Par2 == 0)
	{
		m_HealthStateTime[idx][0] = 0;
		m_HealthStateTime[idx][1] = 0;
		if (in_Par3 == 0)
			SetHealthState((short)in_Par3);
		else
			ResetHealthState((short)in_Par3);
		return;
	}
	if (in_Par2 > 0 && in_Par1 < in_Par2)
	{
		m_HealthStateTime[idx][0] = timeGetTime() + in_Par1;
		m_HealthStateTime[idx][1] = (in_Par2 == 0x270f) ? 0x270f : timeGetTime() + in_Par2;
		m_HealthStateValue[idx] = in_Par3;
	}
}

// OFFSET: 0x00573613
// FUNCTION: fn_07770
void CNpcMercenary::OnDEVOTIONLIST_REMOVE(const int in_AID)
{
	if (m_bDevotion != false)
	{
		m_bDevotion = false;
		CPC* owner = GetOwner();
		if (owner && owner->GetEffective(EFST_DEVOTION, 0))
			owner->ResetEffective(EFST_DEVOTION, 0);
		PacketSend_ZC_DEVOTIONLIST(0, (short)(GetSKLevel(0x201d) + 6));
	}
}

// OFFSET: 0x005749F7
// FUNCTION: fn_07798
void CNpcMercenary::SetBodyStateTimeInfo(unsigned long in_Delay, unsigned long in_Duration, int in_State)
{
	if (m_BodyStateTime[1] == 9999 && m_characterPInfo.bodyState == in_State && in_Duration != 0)
		return;
	if (in_Duration == 0)
	{
		m_BodyStateTime[0] = 0;
		m_BodyStateTime[1] = 0;
		m_BodyStateTime[2] = 0;
		CNPC::SetBodyState(in_State);
		return;
	}
	m_BodyStateTime[0] = timeGetTime() + in_Delay;
	m_BodyStateTime[1] = in_Duration == 9999 ? in_Duration : timeGetTime() + in_Duration;
	m_BodyStateValue = in_State;
}

// OFFSET: 0x005735B7
// FUNCTION: fn_07769
void CNpcMercenary::OnBLESSING_FROM_ACOLYTE(int in_Par1, int in_Par2)
{
	if (GetHealthState() & HEALTHSTATE_CURSE)
		ResetHealthState(2);
	else if (GetBodyState() == BODYSTATE_STONECURSE)
		SetBodyStateTimeInfo(0, 0, 0);
	else
		SetEffective(EFST_BLESSING, in_Par2, in_Par1, 0, 0, 0);  // 0x5735fd: par3 is the hit bonus, not used here
}

// ICF twins and accessors with no symbol of their own in this object

// FOLDED: fn_07741
CPC* CNpcMercenary::GetOwner()
{
	if (m_myParentAID == 0)
		return 0;
	return (CPC*)InstanceCCharacterMgr()->FindCharacter(m_myParentAID, 0);
}

// FOLDED: fn_07740
CCharacter* CNpcMercenary::GetMyOwner()
{
	return GetOwner();
}

int CNpcMercenary::GetSP() const
{
	return m_characterInfo.sp;
}

short CNpcMercenary::GetVitValue() const
{
	return m_characterInfo.VitAmount + m_characterInfo.Vit;
}

// FOLDED: fn_06748
short CNpcMercenary::GetDexValue() const
{
	return m_characterInfo.DexAmount + m_characterInfo.Dex;
}

// OFFSET: 0x00496639
// FUNCTION: fn_04167
void CNpcMercenary::OnHEAL_HP(const int in_Amount)
{
	UpdateParameterValue(VAR_HP, in_Amount);
}

// FOLDED: fn_07778
void CNpcMercenary::OnSHARE_EXP(CCharacter* in_pSender, const int in_Exp)
{
	if (in_Exp > 0)
		InstanceCCharacterMgr()->SendMsg(in_pSender, m_myParentAID, CM_SHARE_EXP, in_Exp, 0, 0, MSGpar::CVar());
}

// FOLDED: fn_07767
void CNpcMercenary::OnADD_JOBEXP(CCharacter* in_pSender, const int in_Exp, const int in_Par2, const int in_Par3)
{
	InstanceCCharacterMgr()->SendMsg(in_pSender, m_myParentAID, CM_ADD_JOBEXP, in_Exp, 0, 0, MSGpar::CVar());
}

// FOLDED: fn_07465
void CNpcMercenary::OnTIME_BODYSTATE(const unsigned long in_Restore, const unsigned long in_Duration, const int in_State)
{
	if (m_BodyStateTime[1] == 9999 && m_characterPInfo.bodyState == in_State && in_Duration != 0)
		return;
	if (in_Duration == 0)
	{
		m_BodyStateTime[0] = 0;
		m_BodyStateTime[1] = 0;
		m_BodyStateTime[2] = 0;
		SetBodyState((short)in_State);
		if (in_State == 0)
			SetCurrentFSMState(0);
	}
	else
	{
		m_BodyStateTime[0] = timeGetTime() + in_Restore;
		m_BodyStateTime[1] = (in_Duration == 9999) ? in_Duration : timeGetTime() + in_Duration;
		m_BodyStateValue = in_State;
	}
}

// TODO(npc42): no code in the base build for these header accessors; best-effort bodies.
int CNpcMercenary::GetDesX() const { return m_pathInfo.m_moveInfo.dxPos; }
int CNpcMercenary::GetDesY() const { return m_pathInfo.m_moveInfo.dyPos; }
void CNpcMercenary::SetLastTargetAID(const unsigned long in_AID) { m_lastTargetAID = in_AID; }
unsigned long CNpcMercenary::GetLastTargetAID() { return m_lastTargetAID; }

// CNpcMercenary, OnMsg to GetSPcostForSkill and the Teleport members (part of NPCMercenaryV2.cpp).
#include "NMemoryHelper.h"
#include "SkillTypeInfoMgr.h"
#include "SkillTypeInfo.h"
#include "MapRes.h"
#include "MercenaryDB.h"
#include "ZoneProcessStuff.h"
#include "MSG_TYPE.h"
#include "SKILLATTACK_MSG.h"
#include "CharSkill.h"
#include "CollideInfo.h"
#include "Skills/SK_MER_CRASH.h"
#include <map>

namespace {
// The unit's .rdata (0x6f311c in the base): ChangeFAITH's effect amounts per faith step.
// GLOBAL: gl_00799
const int applyTBL_EFST_MER_FLEE[5] = { 15, 30, 45, 60, 75 };
// GLOBAL: gl_03469
const int applyTBL_EFST_MER_ATK[5] = { 15, 30, 45, 60, 75 };
// GLOBAL: gl_00800
const int applyTBL_EFST_MER_HP[5] = { 5, 10, 15, 20, 25 };
// GLOBAL: gl_03470
const int applyTBL_EFST_MER_SP[5] = { 5, 10, 15, 20, 25 };
// GLOBAL: gl_03471
const int applyTBL_EFST_MER_HIT[5] = { 15, 30, 45, 60, 75 };
}

// OFFSET: 0x0057383E
// FUNCTION: fn_07776
int CNpcMercenary::OnMsg(CCharacter* sender, CCharacter* receiver, unsigned long msgID, int par1, int par2, int par3, MSGpar::CVar par4)
{
	switch (msgID)
	{
	case CM_ADD_EXP:
		OnADD_EXP(sender, par1);
		return 0;
	case CM_SHARE_EXP:
		OnSHARE_EXP(sender, par1);
		return 0;
	case CM_ADD_JOBEXP:
		OnADD_JOBEXP(sender, par1, par2, par3);
		return 0;
	case CM_SHARE_JOBEXP:
		OnSHARE_JOBEXP(sender, par1);
		return 0;
	case CM_ADDSKILL:
		OnADDSKILL((SKILLINFO*)par1);
		return 0;
	case CM_ATKSKILL_TOCHAR_MER:
		OnATKSKILL_TOCHAR_MER(par1, par2, (const MSG_TYPE4_FIVEDWORD*)par3);
		return 0;
	case CM_HEAL_HP:
		OnHEAL_HP(par1);
		return 0;
	case CM_TIME_BODYSTATE:
		OnTIME_BODYSTATE(par1, par2, par3);
		return 0;
	case CM_TIME_HEALTHSTATE:
		OnTIME_HEALTHSTATE(par1, par2, par3);
		return 0;
	case CM_BLESSING_FROM_ACOLYTE:
		OnBLESSING_FROM_ACOLYTE(par1, par2);
		return 0;
	case CM_SETINVINCIBLE:
		SetInvincibleTimeInfo(par1, par2);
		return 0;
	case CM_MODIFY_SKILLCOUNT:
	{
		switch (par1)
		{
		case 0x2011:
			m_ActiveSkillCount.SKIDTRAP += par3;
			if (m_ActiveSkillCount.SKIDTRAP < 0)
				m_ActiveSkillCount.SKIDTRAP = 0;
			break;
		case 0x2012:
			m_ActiveSkillCount.LANDMINE += par3;
			if (m_ActiveSkillCount.LANDMINE < 0)
				m_ActiveSkillCount.LANDMINE = 0;
			break;
		case 0x2013:
			m_ActiveSkillCount.SANDMAN += par3;
			if (m_ActiveSkillCount.SANDMAN < 0)
				m_ActiveSkillCount.SANDMAN = 0;
			break;
		case 0x2014:
			m_ActiveSkillCount.FREEZINGTRAP += par3;
			if (m_ActiveSkillCount.FREEZINGTRAP < 0)
				m_ActiveSkillCount.FREEZINGTRAP = 0;
			break;
		}
		return 0;
	}
	case CM_GET_GRID_IFEXPSHARE:
	{
		CPC* owner = GetOwner();
		if (owner != NULL)
			return owner->GetGroupIDIFexpShare();
		return 0;
	}
	case CM_MERCE_PROPERTY:
	case CM_SAVE_CHARINFO:
		return 0;
	case CM_MERCE_DELETE:
		InstanceCCharacterMgr()->SendMsg(NULL, m_myParentAID, CM_MERCE_DELETE, par1, par2, 0, MSGpar::CVar());
		return 0;
	case CM_DEVOTIONLIST_REMOVE:
		OnDEVOTIONLIST_REMOVE(par1);
		return 0;
	case CM_KILLED:
		OnKILLED(sender, (CCharacter*)par1);
		return 0;
	case CM_QUESTMISSION_HUNTINGLIST:
		InstanceCCharacterMgr()->SendMsg(NULL, m_myParentAID, CM_QUESTMISSION_HUNTINGLIST, par1, 0, 0, MSGpar::CVar());
		return 0;
	case CM_SKILL_GROUNDTYPE_MER:
		OnGroundSkill_MER(par1, par2, (const MSG_TYPE5_SIXDWORD*)par3);
		return 0;
	case CM_ATTACKSKILL_TOCHARACTER_MER:
	case CM_ATTSKILL_TOCHAR22_1_MER:
		UseSkillToCharacter_MER(par1, par2, (const MSG_TYPE4_FIVEDWORD*)par3);
		return 0;
	case CM_SPATTSKILL_TOCHAR22_2_MER:
	case CM_SPATTACKSKILL_TOCHARACTER_MER:
		SPAttackSkillToCharacter_MER(par1, par2, (const MSG_TYPE4_FIVEDWORD*)par3);
		return 0;
	case CM_OPERSKILL_TOSELF22_2_MER:
		OperationSkillToSelf_MER(par1, par2, (const MSG_TYPE4_FIVEDWORD*)par3);
		return 0;
	}
	CNPC::OnMsg(sender, receiver, msgID, par1, par2, par3, par4);  // base drops the result
	return 0;
}

// FOLDED: fn_07796
void CNpcMercenary::Send(const int len, char* buf)
{
	CPC* owner = GetOwner();
	if (owner != NULL)
		InstanceCCharacterMgr()->SendMsg(NULL, owner, CM_SEND_PACKET, len, (int)buf, 0, MSGpar::CVar());
}

#pragma pack(push, 1)
struct PACKET_ZC_MER_INIT_P2
{
	short PacketType;
	int AID;
	short atk;
	short matk;
	short hit;
	short critical;
	short def;
	short mdef;
	short flee;
	short aspd;
	char name[24];
	short level;
	int hp;
	int maxhp;
	int sp;
	int maxsp;
	int expireTM;
	short faith;
	int callNum;
	int killCount;
	short attackRange;
};
#pragma pack(pop)

// OFFSET: 0x00574118
// FUNCTION: fn_07787
void CNpcMercenary::PacketSend_ZC_MER_INIT()
{
	CPC* owner = GetOwner();
	if (owner == NULL)
		return;
	PACKET_ZC_MER_INIT_P2 packet;
	memset(&packet, 0, sizeof(packet));  // base clears from AID (0x4e bytes); PacketType is set below
	packet.PacketType = HEADER_ZC_MER_INIT;
	packet.AID = GetAccountID();
	packet.atk = (short)GetAttackPoint(0, 0, 0);
	packet.matk = (short)GetMagicAttPower();
	packet.hit = GetAttSucPercent();
	packet.critical = GetCRI();
	packet.def = GetDEF();
	packet.mdef = GetMdef();
	packet.flee = GetAvoidPercent_Client();
	packet.aspd = (short)GetAttackMotionTime();
	memcpy_s(packet.name, sizeof(packet.name), m_characterInfo.accountName, 24);
	packet.level = m_characterInfo.clevel;
	packet.hp = m_characterInfo.hp;
	packet.maxhp = GetMaxHP();
	packet.sp = m_characterInfo.sp;
	packet.maxsp = GetMaxSP();
	packet.expireTM = m_ExpireTM;
	packet.faith = (short)m_faith2;
	packet.callNum = m_total_call_number;
	packet.killCount = m_approval_monster_kill_counter;
	packet.attackRange = m_characterInfo.attackRange;
	InstanceCCharacterMgr()->SendMsg(NULL, owner, CM_SEND_PACKET, sizeof(packet), (int)&packet, 0, MSGpar::CVar());  // base: whole packet, 0x50 bytes
}

// OFFSET: 0x005724ED
// FUNCTION: fn_07732
int CNpcMercenary::GetHPHealVelocity()
{
	return 8000;
}

// OFFSET: 0x00572999
// FUNCTION: fn_07747
int CNpcMercenary::GetSPHealVelocity()
{
	int velocity = 6000;
	if (GetEffective(EFST_MAGNIFICAT, 0) != 0)
		velocity = 3000;
	return velocity;
}

// OFFSET: 0x005744F5
// FUNCTION: fn_07790
void CNpcMercenary::ProcAutoHPSPCharge(const unsigned long in_Time)
{
	if (GetState() == CHARACTER_STATE_DEAD || (m_characterPInfo.effectState & (EFFECTSTATE_BURROW | EFFECTSTATE_HIDING)) != 0 || GetEffective(EFST_BERSERK, 0) < 0 || GetEffective(EFST_SATURDAY_NIGHT_FEVER, 0) != 0)
	{
		m_characterTimeInfo.HPLastHealTime = in_Time;
		m_characterTimeInfo.SPLastHealTime = in_Time;
		return;
	}
	if (in_Time - m_characterTimeInfo.HPLastHealTime > (unsigned long)GetHPHealVelocity())
	{
		m_characterTimeInfo.HPLastHealTime = in_Time;
		int maxHP = GetMaxHP();
		if (m_characterInfo.hp < maxHP)
		{
			m_characterInfo.hp -= (int)((((float)(short)(m_characterInfo.VitAmount + m_characterInfo.Vit)) * maxHP / AEGIS_F7(10000.0) + AEGIS_F7(1.0)) * -AEGIS_F7(6.0));
			if (m_characterInfo.hp > maxHP)
				m_characterInfo.hp = maxHP;
		}
	}
	if (in_Time - m_characterTimeInfo.SPLastHealTime > (unsigned long)GetSPHealVelocity())
	{
		int maxSP = GetMaxSP();
		if (m_characterInfo.sp < maxSP)
		{
			m_characterTimeInfo.SPLastHealTime = in_Time;
			m_characterInfo.sp += (int)((GetIntValue() + AEGIS_F7(10.0)) * maxSP / AEGIS_F7(750.0) + AEGIS_F7(1.0));
			if (m_characterInfo.sp > maxSP)
				m_characterInfo.sp = maxSP;
		}
	}
	if (in_Time - m_gageRefreshTime > 900)
	{
		if (m_characterTimeInfo.HPLastHealTime > m_gageRefreshTime)
		{
			NotifyParameter(VAR_HP, m_characterInfo.hp);
			BroadcastHP();
		}
		if (m_characterTimeInfo.SPLastHealTime > m_gageRefreshTime)
			NotifyParameter(VAR_SP, m_characterInfo.sp);
		m_gageRefreshTime = in_Time;
	}
	if (GetEffective(EFST_AUTOBERSERK, 0) != 0)
	{
		if (GetEffective(EFST_PROVOKE, 0) != 0xb)
		{
			if (m_characterInfo.hp <= GetMaxHP() * 25 / 100 && GetSKLevel(0x2029) >= 1)
			{
				SetATKPercentInfo(0x2028, 9999, 0x20);
				SetDEFPercentInfo(0x2028, 9999, -0x37);
				SetEffective(EFST_PROVOKE, 9999, 0xb, 0, 0, 0);
			}
		}
		else if (m_characterInfo.hp > GetMaxHP() * 25 / 100)
		{
			ResetEffective(EFST_PROVOKE, 0);
		}
	}
}

// OFFSET: 0x00572138
// FUNCTION: fn_07725
void CNpcMercenary::ChangeFAITH(const int in_ChangeValue)
{
	if (in_ChangeValue > 0)
	{
		if (0x7fffffff - m_faith2 < in_ChangeValue)
			m_faith2 = 0x7fffffff;
		else
			m_faith2 += in_ChangeValue;
		int sel = GetServerRandom(0, 20000) % 5 + 1;
		int idx = m_faith2 % 5;
		if (idx <= 0)
			idx = 5;
		switch (sel)
		{
		case 1:
			InstanceCCharacterMgr()->SendMsg(NULL, this, CM_SETEFFECTIVE, 0x115, 300000, applyTBL_EFST_MER_FLEE[idx - 1], MSGpar::CVar());
			break;
		case 2:
			InstanceCCharacterMgr()->SendMsg(NULL, this, CM_SETEFFECTIVE, 0x116, 300000, applyTBL_EFST_MER_ATK[idx - 1], MSGpar::CVar());
			break;
		case 3:
			InstanceCCharacterMgr()->SendMsg(NULL, this, CM_SETEFFECTIVE, 0x117, 300000, applyTBL_EFST_MER_HP[idx - 1], MSGpar::CVar());
			UpdateParameterValue(VAR_HP, GetMaxHP());
			break;
		case 4:
			InstanceCCharacterMgr()->SendMsg(NULL, this, CM_SETEFFECTIVE, 0x118, 300000, applyTBL_EFST_MER_SP[idx - 1], MSGpar::CVar());
			UpdateParameterValue(VAR_SP, GetMaxSP());
			break;
		case 5:
			InstanceCCharacterMgr()->SendMsg(NULL, this, CM_SETEFFECTIVE, 0x119, 300000, applyTBL_EFST_MER_HIT[idx - 1], MSGpar::CVar());
			break;
		}
	}
	else
	{
		m_faith2 += in_ChangeValue;
		if (m_faith2 < 0)
			m_faith2 = 0;
	}
	InstanceCCharacterMgr()->SendMsg(this, GetParentAID(), CM_MERCE_TYPICALJOBINFO_CHANGED, 0, 0, 0, MSGpar::CVar());  // base sender: the mercenary (ebx)
	NotifyParameter(0xbe, m_faith2);
}

// OFFSET: 0x00572CE0
// FUNCTION: fn_07759
bool CNpcMercenary::IsSkillUsable(const unsigned short in_SKID)
{
	if (m_mapRes == NULL)
		return false;
	if (m_mapRes->IsPropertyBlockSkill(in_SKID, GetType()) == true)
	{
		short packet[2];
		packet[0] = 0x189;
		packet[1] = 2;
		InstanceCCharacterMgr()->SendMsg(NULL, m_myParentAID, CM_SEND_PACKET, 4, (int)packet, 0, MSGpar::CVar());
		return false;
	}
	if (m_mapRes->IsItPossible(0xc))
		return false;
	if (GetEffective(EFST_POSTDELAY, 0) != 0 || GetEffective(EFST_STEELBODY, 0) != 0)
		return false;
	if (GetEffective(EFST_BLADESTOP, 0))
	{
		short lvl = (short)GetSKLevel(0x10d);
		switch (in_SKID)
		{
		case SKID_MO_EXTREMITYFIST:
			if (lvl != 5)
				return false;
			break;
		case SKID_MO_CHAINCOMBO:
			if (lvl < 4)
				return false;
			break;
		case SKID_MO_INVESTIGATE:
			if (lvl < 3)
				return false;
			break;
		case SKID_MO_FINGEROFFENSIVE:
			if (lvl < 2)
				return false;
			break;
		default:
			return false;
		}
	}
	if (GetEffective(EFST_GOSPEL, 0) != 0 && GetEffective(EFST_GOSPEL, 0) <= 10 && in_SKID != SKID_PA_GOSPEL)
		return false;
	if (GetEffective(EFST_BERSERK, 0) > 0)
		return false;
	int state = GetState();
	if ((state == 5 && GetEffective(EFST_TRICKDEAD, 0) == 0) || state == 6)
		return false;
	if (m_characterPInfo.bodyState == BODYSTATE_FREEZING || m_characterPInfo.bodyState == BODYSTATE_STONECURSE_ING || m_characterPInfo.bodyState == BODYSTATE_STONECURSE
		|| m_characterPInfo.bodyState == BODYSTATE_SLEEP || m_characterPInfo.bodyState == BODYSTATE_STUN)
		return false;
	if (GetRoomID() != 0)
		return false;
	if (GetHealthState() & HEALTHSTATE_SILENCE)
		return false;
	if (m_npcSkill.m_spellCastingSKID != 0 && in_SKID != SKID_SA_CASTCANCEL)
		return false;
	if (GetEffective(EFST_MARIONETTE_MASTER, 0) && in_SKID != SKID_CG_MARIONETTE)
		return false;
	if (GetEffective(EFST_CHASEWALK, 0) && in_SKID != SKID_ST_CHASEWALK)
		return false;
	if (m_characterPInfo.effectState & EFFECTSTATE_BURROW)
	{
		switch (in_SKID)
		{
		case SKID_TF_HIDING: case SKID_AS_GRIMTOOTH: case SKID_RG_RAID: case SKID_NJ_SHADOWJUMP: case SKID_NJ_KIRIKAGE: case SKID_DE_SLASH:
			break;
		default:
			return false;
		}
	}
	if (in_SKID != SKID_NV_TRICKDEAD && GetEffective(EFST_TRICKDEAD, 0))
		return false;
	if (GetEffectState() & EFFECTSTATE_TRANSFORM)
		return false;
	if (GetEffective(EFST_HERMODE, 0))
		return false;
	m_npcSkill.m_emoticon = -1;
	m_npcSkill.m_aiType = -1;
	return true;
}

// OFFSET: 0x00572B90
// FUNCTION: fn_07758
bool CNpcMercenary::IsSkillEnable(const int in_SKID, const int in_Level, CCharacter* const in_cpTarget)
{
	bool ret = true;
	CPC* owner = GetOwner();
	if (owner == NULL)
		return false;
	if (owner->IsSkillEnableMapProperty(in_SKID) != 1)
		return false;
	if (g_skillTypeInfoMgr.GetType((unsigned short)in_SKID) == 1 && in_cpTarget != NULL && in_cpTarget->GetEffective(EFST_STEALTHFIELD, 0))
	{
		owner->SkillUseAck((unsigned short)in_SKID, 0, false, USESKILL_FAIL);
		return false;
	}
	int errorCode;
	switch (in_SKID)
	{
	case SKID_MA_SKIDTRAP:
		errorCode = USESKILL_FAIL;
		if (m_ActiveSkillCount.SKIDTRAP >= tagActiveSkillCount::MAXCOUNT_SKIDTRAP)
			ret = false;
		break;
	case SKID_MA_LANDMINE:
		errorCode = USESKILL_FAIL;
		if (m_ActiveSkillCount.LANDMINE >= tagActiveSkillCount::MAXCOUNT_LANDMINE)
			ret = false;
		break;
	case SKID_MA_SANDMAN:
		errorCode = USESKILL_FAIL;
		if (m_ActiveSkillCount.SANDMAN >= tagActiveSkillCount::MAXCOUNT_SANDMAN)
			ret = false;
		break;
	case SKID_MA_FREEZINGTRAP:
		errorCode = USESKILL_FAIL;
		if (m_ActiveSkillCount.FREEZINGTRAP >= tagActiveSkillCount::MAXCOUNT_FREEZINGTRAP)
			ret = false;
		break;
	case SKID_ML_DEVOTION:
		if (in_cpTarget != owner)
		{
			errorCode = USESKILL_FAIL_TOTARGET;
			ret = false;
			break;
		}
		if (CPC::GetCategorySecondJob(owner->m_characterInfo.job) == JT_CRUSADER)
		{
			errorCode = USESKILL_FAIL_TOTARGET;
			ret = false;
			break;
		}
		if (m_bDevotion == 1)
		{
			if (IsMyArea(in_cpTarget, in_Level + 6))
			{
				errorCode = USESKILL_FAIL;
				ret = false;
				break;
			}
			in_cpTarget->ResetEffective(EFST_DEVOTION, 0);
		}
		break;
	}
	if (ret == false)
		owner->SkillUseAck((unsigned short)in_SKID, 0, false, errorCode);
	return ret;
}

unsigned long CNpcMercenary::GetAttackLastTime()
{
	long value = 0;
	InterlockedExchange(&value, (long)m_AttReqLastTime);
	return value;
}

void CNpcMercenary::SetAttackLastTime(const unsigned long in_Time)
{
	InterlockedExchange((volatile long*)&m_AttReqLastTime, (long)in_Time);
}

// OFFSET: 0x00574769
// FUNCTION: fn_07791
void CNpcMercenary::ReductionPredelay(int& io_Delay)
{
	if (io_Delay < 0)
		io_Delay = 0;
}

// OFFSET: 0x00572739
// FUNCTION: fn_07743
int CNpcMercenary::GetSKCastingTM(CSkillTypeInfo* in_cpSKTypeInfo, short in_Level, CCharacter* in_cpTarget, int in_X, int in_Y)
{
	int level = in_Level;
	if (in_cpSKTypeInfo->GetFlag() & 8)
	{
		if (in_cpSKTypeInfo->GetType() != SKILLTYPE_TOGROUND)
		{
			if (in_cpTarget != NULL)
			{
				in_cpTarget->GetParameterValue(VAR_CURXPOS, in_X);
				in_cpTarget->GetParameterValue(VAR_CURYPOS, in_Y);
			}
			else
			{
				GetParameterValue(VAR_CURXPOS, in_X);
				GetParameterValue(VAR_CURYPOS, in_Y);
			}
		}
		int dy = m_pathInfo.GetYPos() - in_Y;
		int dx = m_pathInfo.GetXPos() - in_X;
		float square = (float)(dx * dx + dy * dy);
		int distance = (int)sqrt(square);
		if (distance <= 3)
			level = 1;
		else if (distance <= 6)
			level = 2;
		else
			level = 3;
	}
	int castingTM = in_cpSKTypeInfo->GetCastStatDelay((short)level);
	const unsigned short SKID = in_cpSKTypeInfo->GetSKID();
	if (!(in_cpSKTypeInfo->GetFlag() & 4))
	{
		int skType = GetSKType(SKID);
		if (skType != 2 && skType != 3 && GetEffective(EFST_MEMORIZE, 0))
		{
			castingTM /= 2;
			UpdateEffective(EFST_MEMORIZE, -1, 0);
			if (GetEffective(EFST_MEMORIZE, 0) == 0)
				ResetEffective(EFST_MEMORIZE, 0);
		}
		ReductionPredelay(castingTM);
		castingTM += castingTM * (GetIntValue() + 2 * GetDexValue()) / -1000;  // base: INT + 2*DEX
		if (castingTM < 0)
			castingTM = 0;
		if (SKID == SKID_HW_MAGICPOWER)
			castingTM += 700;
	}
	if (castingTM != 0)
	{
		int bonus = GetEffective(EFST_SLOWCAST, 0);
		if (bonus != 0)
			castingTM += castingTM * bonus / 100;
	}
	if (castingTM < 400 && GetEffective(EFST_DA_SPACE, 0)
		&& in_cpSKTypeInfo->GetCastFixedDelay((short)level) + in_cpSKTypeInfo->GetCastStatDelay((short)level) != 0)
		castingTM = 400;
	return castingTM + in_cpSKTypeInfo->GetCastFixedDelay((short)level);
}

// OFFSET: 0x005725A6
// FUNCTION: fn_07738
int CNpcMercenary::GetMoveHasteValue1()
{
	int max = 0;
	int v[10] = { 0 };
	int speed = GetEffective(EFST_MOVHASTE_INFINITY, 0);
	v[0] = speed > 0x19 ? 0x19 : GetEffective(EFST_MOVHASTE_INFINITY, 0);
	v[1] = GetEffective(EFST_MOVHASTE_POTION, 0);
	v[2] = GetEffective(EFST_INC_AGI, 0) ? 0x19 : 0;
	v[3] = GetEffective(EFST_WINDWALK, 0);
	v[4] = GetEffective(EFST_CARTBOOST, 0);
	v[6] = GetEffective(EFST_CLOAKING, 2) == 0 ? GetEffective(EFST_CLOAKING, 0) - 100 : 0;
	v[7] = GetEffective(EFST_BERSERK, 0) ? 0x19 : 0;
	v[8] = GetEffective(EFST_RUN, 0);
	v[9] = GetEffective(EFST_HLIF_AVOID, 0);
	for (int i = 0; i < 10; ++i)
		if (max < v[i])
			max = v[i];
	return max;
}

// OFFSET: 0x005726B4
// FUNCTION: fn_07739
int CNpcMercenary::GetMoveHasteValue2()
{
	if (GetEffective(EFST_STAR2, 0))
		return GetEffective(EFST_STAR2, 0);
	if (GetEffective(EFST_DACCEL, 0))
		return GetEffective(EFST_DACCEL, 0);
	return GetEffective(EFST_RIDING, 0);
}

// OFFSET: 0x0057408F
// FUNCTION: fn_07786
void CNpcMercenary::PacketSend_ZC_DEVOTIONLIST(unsigned long in_AID, short in_Range)
{
	CPC* owner = GetOwner();
	if (owner == NULL)
		return;
	char packet[0x1c];
	memset(packet, 0, sizeof(packet));
	*(short*)(packet + 0) = 0x1cf;
	*(unsigned long*)(packet + 2) = GetAccountID();
	*(unsigned long*)(packet + 6) = in_AID;
	*(short*)(packet + 0x1a) = in_Range;
	InstanceCCharacterMgr()->SendMsg(NULL, owner, CM_SEND_PACKET, 0x1c, (int)packet, 0, MSGpar::CVar());
	MultiCast(packet, 0x1c);
}

// OFFSET: 0x00573D93
// FUNCTION: fn_07782
bool CNpcMercenary::OpSKToChar_SKID_ML_DEVOTION(CCharacter* target, MSG_TYPE4_FIVEDWORD* data)
{
	CPC* owner = GetOwner();
	if (owner == NULL || target != owner || m_bDevotion == true)
		return false;
	int targetX;
	int myX;
	target->GetParameterValue(VAR_CLEVEL, targetX);
	GetParameterValue(VAR_CLEVEL, myX);
	if (abs(targetX - myX) > 10)
		return false;
	if (target->GetState() == CHARACTER_STATE_DEAD)
		return false;
	if (CPC::GetCategorySecondJob(owner->m_characterInfo.job) == JT_CRUSADER)
		return false;
	if (!IsMyArea(target, data->data1))
		return false;
	m_bDevotion = true;
	unsigned long myAID = GetAccountID();
	InstanceCCharacterMgr()->SendMsg(this, target, CM_SETEFFECTIVE, 0x3c, data->data2, myAID, MSGpar::CVar());
	PacketSend_ZC_DEVOTIONLIST(target->GetAccountID(), GetSKLevel(0x201d) + 6);
	return true;
}

// OFFSET: 0x00573F08
// FUNCTION: fn_07784
void CNpcMercenary::OpSKToSelf_SKID_ML_DEFENDER(const int level)
{
	if (GetEffective(EFST_DEFENDER, 0))
	{
		ResetEffective(EFST_DEFENDER, 0);
		return;
	}
	SetEffective(EFST_DEFENDER, 180000, level, 0, 0, 0);
	BeginSkillPostDelay(SKID_ML_DEFENDER, level);
	if (m_bDevotion != true)
		return;
	CPC* owner = GetOwner();
	if (owner == NULL)
		return;
	InstanceCCharacterMgr()->SendMsg(this, owner, CM_SETEFFECTIVE, 0x3e, 180000, level, MSGpar::CVar());
}

// OFFSET: 0x0057335C
// FUNCTION: fn_07764
void CNpcMercenary::NotifyParameter(unsigned short in_VarID, PARAMVALUE in_Count)
{
	CPC* owner = GetOwner();
	if (owner == NULL)
		return;
#pragma pack(push, 1)
	struct
	{
		short PacketType;
		unsigned short varID;
		int count;
	} packet = { 0 };  // PACKET_ZC_MER_PAR_CHANGE
#pragma pack(pop)
	packet.PacketType = HEADER_ZC_MER_PAR_CHANGE;
	packet.varID = in_VarID;
	packet.count = in_Count;
	InstanceCCharacterMgr()->SendMsg(NULL, owner, CM_SEND_PACKET, 8, (int)&packet, 0, MSGpar::CVar());
	switch (in_VarID)
	{
	case VAR_HP:
	case VAR_MAXHP:
		m_npcUpdater.NotifyHPBar();
		break;
	}
}

// OFFSET: 0x00574797
// FUNCTION: fn_07793
void CNpcMercenary::ResetEffective_after_EFST_DEFENDER()
{
	if (m_bDevotion == true)
	{
		CPC* owner = GetOwner();
		if (owner != NULL)
			owner->ResetEffective(EFST_DEFENDER, 0);  // 0x5747b7
	}
	NotifyParameter(VAR_SPEED, GetSpeed());
	UpdateParameterValue(VAR_ASPD, 0);
}

// OFFSET: 0x00573E74
// FUNCTION: fn_07783
void CNpcMercenary::OpSKToSelf_SKID_MER_MAGNIFICAT(const int in_SKID, const int in_Level, const int in_Par1, const int in_Par2)
{
	SetEffective(in_Level, in_Par1, in_Par2, 0, 0, 0);
	BeginSkillPostDelay(SKID_MER_MAGNIFICAT, in_SKID);
	CPC* owner = GetOwner();
	if (owner == NULL)
		return;
	InstanceCCharacterMgr()->SendMsg(NULL, owner, CM_SETEFFECTIVE, in_Level, in_Par1, in_Par2, MSGpar::CVar());
	NotifyUseSkill(SKID_MER_MAGNIFICAT, owner->GetAccountID(), owner->GetAccountID(), in_SKID, true);
	// base: source = the mercenary, then level (in_SKID slot), par1..par3 = the 0x75 message values
	owner->TransferSKILLtoPARTYmember(this, 0x201e, in_SKID, in_Level, in_Par1, in_Par2);
}

// OFFSET: 0x00572B20
// FUNCTION: fn_07754
void CNpcMercenary::InitEnemyInfo()
{
	m_enemyInfo.clear();
}

// OFFSET: 0x00574995
// FUNCTION: fn_07795
ENEMY_INFO* CNpcMercenary::SearchEnemyInfo(unsigned long in_AID)
{
	for (std::vector<ENEMY_INFO>::iterator it = m_enemyInfo.begin(); it != m_enemyInfo.end(); ++it)
	{
		if (it->AID == in_AID)
			return &*it;
	}
	return NULL;
}

// OFFSET: 0x00574A90
// FUNCTION: fn_07800
void CNpcMercenary::UpdateEnemyInfo()
{
	unsigned long now = timeGetTime();
	std::vector<ENEMY_INFO>::iterator it = m_enemyInfo.begin();
	while (it != m_enemyInfo.end())
	{
		if (it->attackinglastTime + 1800 < now)
			it = m_enemyInfo.erase(it);
		else
			++it;
	}
}

// OFFSET: 0x00572B2D
// FUNCTION: fn_07755
void CNpcMercenary::InsertEnemyInfo(ENEMY_INFO* in_pInfo)
{
	ENEMY_INFO* found = SearchEnemyInfo(in_pInfo->AID);
	unsigned long now = timeGetTime();
	if (found != NULL)
	{
		found->attackinglastTime = now;
	}
	else
	{
		in_pInfo->attackinglastTime = now;
		m_enemyInfo.push_back(*in_pInfo);
	}
	UpdateEnemyInfo();
}

// OFFSET: 0x0057256B
// FUNCTION: fn_07737
int CNpcMercenary::GetModifiedValueByEnemySize(int value)
{
	int modified = value;
	const std::vector<ENEMY_INFO>& enemies = m_enemyInfo;
	int count = (int)enemies.size();
	if (count >= 3)
	{
		if (count > 22)
			count = 22;
		modified = value - (count - 2) * value * 5 / 100;
	}
	return modified;
}

// OFFSET: 0x00573704
// FUNCTION: fn_07773
void CNpcMercenary::OnGroundSkill_MER(const int in_SKID, const int in_Level, const MSG_TYPE5_SIXDWORD* in_pMsg)
{
	const unsigned short xPos = (unsigned short)in_pMsg->data1;
	const int yPos = in_pMsg->data2;
	const int skLevel = in_pMsg->data6;
	const int skillSP = in_pMsg->data5;
	ReduceSPByUseSkill(skillSP);
	if (in_SKID == SKID_MA_SHOWER)
	{
		MSG_TYPE2_THREEDWORD msgData(in_SKID, skLevel, 0);
		SplashAttack(in_pMsg->data3, xPos, yPos, 1, 2, 2, m_characterInfo.accountID, &msgData, in_pMsg->data3, 1);
	}
	int motionTime = GetAttackMotionTime();
	m_npcSkill.m_fsmReleaseTime = timeGetTime() + motionTime;
	// base: level comes from the message (data6, esi); in_Level is not passed at all (retl 4)
	NotifyGroundSkillUsing((unsigned short)in_SKID, (short)skLevel, xPos, yPos, timeGetTime());
	BeginSkillPostDelay((unsigned short)in_SKID, skLevel);
}

// ASB6 0x52151a (name ours): ends the target's EFST 311
static void lcReset_EFST_311(CNpcMercenary* const in_cpMercenary, CCharacter* const in_cpTarget)
{
	if (in_cpTarget->IsActor())
		in_cpTarget->ResetEffective(EFST_INVINCIBLE, 0);
	PACKET_ZC_NOTIFY_SKILL2 packet = {0};
	packet.PacketType = HEADER_ZC_NOTIFY_SKILL2;
	packet.SKID = SKID_MER_INVINCIBLEOFF2;
	packet.AID = in_cpMercenary->GetAccountID();
	packet.targetID = in_cpTarget->GetAccountID();
	packet.startTime = timeGetTime();
	packet.attackMT = in_cpMercenary->GetAttackMotionTime();
	packet.attackedMT = 100;
	packet.damage = 0;
	packet.level = 1;
	packet.count = 1;
	packet.action = ACTION_SKILL;
	InstanceCCharacterMgr()->SendMsg(NULL, in_cpMercenary, CM_SEND_DAMAGEPACKET, 0x21, (int)&packet, 0, MSGpar::CVar());
}

#include "SkillOperationAsb7.h"
#include "Skills/SK_MS_BOWLINGBASH.h"

// The skill's data of ASB7's skill tables, or NULL while its class is not a CSkillTypeInfo2
static CSkillTypeInfo2* GetSkillInfo2(const int in_SKID)
{
	return dynamic_cast<CSkillTypeInfo2*>(g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)in_SKID));
}

namespace
{
// 0x45178d: everybody that the mercenary may hit; names ours
struct MS_BOWLINGBASHoperation : public SkillStuff::OperationCharacter_BT
{
	CNpcMercenary* m_cpMercenary;
	mutable std::vector<CCharacter*> m_List;

	explicit MS_BOWLINGBASHoperation(CNpcMercenary* in_cpMercenary) : m_cpMercenary(in_cpMercenary) {}
	virtual void operator()(CCharacter* in_cpCharacter) const
	{
		if (m_cpMercenary == in_cpCharacter)
			return;
		if (in_cpCharacter->IsTarget(m_cpMercenary, 0) != 0)
			m_List.push_back(in_cpCharacter);
	}

	// 0x574f63: hits them and pushes them away from the mercenary
	// OFFSET: 0x00574F63
	// FUNCTION: fn_07803
	void final(const int in_SKLevel, const int in_ATKPercent, const int in_Distance) const
	{
		if (m_List.empty())
			return;
		PosInfo mine;
		mine.x = (int)m_cpMercenary->GetParameterValue64(VAR_CURXPOS);
		mine.y = (int)m_cpMercenary->GetParameterValue64(VAR_CURYPOS);
		for (std::vector<CCharacter*>::const_iterator it = m_List.begin(); it != m_List.end(); ++it)
		{
			CCharacter* const target = *it;
			SKILLATTACK_MSG msg;
			msg.SKID = SKID_MS_BOWLINGBASH;
			msg.srcAID = m_cpMercenary->GetAccountID();
			msg.targetAID = target->GetAccountID();
			msg.m_SKLevel = (short)in_SKLevel;
			msg.skLevel = (short)in_SKLevel;
			msg.actionType = ACTION_SPLASH;
			msg.m_HitCount = 2;
			PosInfo pos;
			pos.x = (int)target->GetParameterValue64(VAR_CURXPOS);
			pos.y = (int)target->GetParameterValue64(VAR_CURYPOS);
			PosInfo pushed;
			m_cpMercenary->GetPushedPosition(mine, pos, in_Distance, pushed);
			msg.m_Cell1 = (short)pushed.x;
			msg.m_Cell2 = (short)pushed.y;
			if (static_cast<CActor*>(m_cpMercenary)->SkillAttack(&msg, in_ATKPercent, 100, false))
				CCharacterMgr::GetObj()->SendMsg(m_cpMercenary, target, CM_KNOCKBACK, pushed.x, pushed.y, 1, MSGpar::CVar());
		}
	}
};
}  // namespace

// 0x573220
// OFFSET: 0x00573220
// FUNCTION: fn_07763
void CNpcMercenary::MS_BOWLINGBASH(CCharacter* in_cpTarget, const MSG_TYPE4_FIVEDWORD* in_pData)
{
	static SK_MS_BOWLINGBASH* cpSK_MS_BOWLINGBASH = static_cast<SK_MS_BOWLINGBASH*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MS_BOWLINGBASH));
	if (m_mapRes == NULL)
		return;
	const int skLevel = (int)in_pData->data5;
	const __int64 xPos = in_cpTarget->GetParameterValue64(VAR_CURXPOS);
	const __int64 yPos = in_cpTarget->GetParameterValue64(VAR_CURYPOS);
	const int range = cpSK_MS_BOWLINGBASH->GetVAL1(skLevel);
	MS_BOWLINGBASHoperation operation(this);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(m_mapRes, (int)xPos, (int)yPos, range), operation);
	const int distance = cpSK_MS_BOWLINGBASH->GetVAL2(skLevel);
	operation.final(skLevel, cpSK_MS_BOWLINGBASH->GetATKPercent(skLevel), distance);
}

// The stun is the target's (SetHandicapState is the attacker's function)
// OFFSET: 0x00573088
// FUNCTION: fn_07761
void CNpcMercenary::MER_CRASH(CCharacter* in_cpTarget, const MSG_TYPE4_FIVEDWORD* in_pData, SKILLATTACK_MSG* in_pMsg)
{
	static SK_MER_CRASH* cpInfo = (SK_MER_CRASH*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MER_CRASH);
	if (cpInfo == NULL)
		return;
	const int skLevel = in_pMsg->skLevel;
	if (SkillAttack(in_pMsg, cpInfo->GetATKPercent(skLevel), cpInfo->GetHitPercent(skLevel), false) != 0)
		SetHandicapState(BODY_STUN, in_cpTarget, cpInfo->GetVAL1(skLevel), (int)GetParameterValue64(VAR_ATTACKMT), cpInfo->GetVAL2(skLevel), 0, 0);
}

// OFFSET: 0x0057316D
// FUNCTION: fn_07762
void CNpcMercenary::EndEffect311(CCharacter* in_cpTarget)
{
	if (in_cpTarget->IsActor())
		in_cpTarget->ResetEffective(EFST_INVINCIBLE, 0);
	PACKET_ZC_NOTIFY_SKILL2 packet = {0};
	packet.PacketType = HEADER_ZC_NOTIFY_SKILL2;
	packet.SKID = SKID_MER_INVINCIBLEOFF2;
	packet.AID = GetAccountID();
	packet.targetID = in_cpTarget->GetAccountID();
	packet.startTime = timeGetTime();
	packet.attackMT = GetAttackMotionTime();
	packet.attackedMT = 100;
	packet.damage = 0;
	packet.level = 1;
	packet.count = 1;
	packet.action = ACTION_SKILL;
	InstanceCCharacterMgr()->SendMsg(NULL, this, CM_SEND_DAMAGEPACKET, 0x21, (int)&packet, 0, MSGpar::CVar());
}

// OFFSET: 0x00574CAB
// FUNCTION: fn_07802
void CNpcMercenary::UseSkillToCharacter_MER(const int in_SKID, const int in_TargetAID, const MSG_TYPE4_FIVEDWORD* in_pData)
{
	PosInfo srcPos;
	CCharacter* cpTargetCH = InstanceCCharacterMgr()->FastFindCharacter(in_TargetAID);
	if (cpTargetCH == NULL)
		return;  // base: no release time and no post delay either
	const int skLevel = in_pData->data5;
	SKILLATTACK_MSG msg;
	msg.SKID = (unsigned short)in_SKID;
	msg.targetAID = in_TargetAID;
	msg.m_HitCount = (short)in_pData->data3;
	msg.m_SKLevel = (short)skLevel;
	msg.skLevel = (short)skLevel;
	msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
	msg.actionType = ACTION_SKILL;
	cpTargetCH->GetParameterValue(VAR_CURXPOS, srcPos.x);
	cpTargetCH->GetParameterValue(VAR_CURYPOS, srcPos.y);
	ReduceSPByUseSkill(in_pData->data4);
	switch (in_SKID) {
	case SKID_ML_PIERCE:
		msg.m_HitCount = (short)(cpTargetCH->GetScale() + 1);
		SkillAttack(&msg, in_pData->data1, in_pData->data2, false);
		break;
	case SKID_MS_BASH:
		SkillAttack(&msg, in_pData->data1, in_pData->data2, false);
		break;
	case SKID_MS_BOWLINGBASH:  // SK_MS_BOWLINGBASH sends CM_ATTACKSKILL_TOCHARACTER_MER in ASB7 (0x571c7b)
		MS_BOWLINGBASH(cpTargetCH, in_pData);
		break;
	case SKID_MER_CRASH:
		MER_CRASH(cpTargetCH, in_pData, &msg);
		break;
	case SKID_MER_INVINCIBLEOFF2:  // ASB6 0x52151a
		EndEffect311(cpTargetCH);
		break;
	case SKID_ML_SPIRALPIERCE: {
		int atkPercent = 100;  // base: a miss of the roll leaves the plain attack
		int plusATKPercent = 0;
		int chance = GetAttackSuccessPercent(cpTargetCH, g_skillTypeInfoMgr.GetSkillPattern((unsigned short)in_SKID), 1, 0);
		if (GetServerRandom(0, 20000) % 100 < chance) {
			plusATKPercent = GetAttackPoint(cpTargetCH, 0, 0);
			atkPercent = in_pData->data5 * 0x8c;
			int size = cpTargetCH->GetScale();
			if (size == 2)
				plusATKPercent = plusATKPercent * 75 / 100;
			else if (size == 0)
				plusATKPercent = plusATKPercent * 125 / 100;
		}
		msg.par1 = plusATKPercent;
		msg.msgtype = 1;
		if (SkillAttack(&msg, atkPercent, 100, false)) {
			InstanceCCharacterMgr()->SendMsg(NULL, cpTargetCH, CM_SETEFFECTIVE, 0x2d, 0x3e8, 1, MSGpar::CVar());
		}
		break;
	}
	case SKID_MA_CHARGEARROW:
		if (SkillAttack(&msg, in_pData->data1, 100, false)) {
			PosInfo chPos;
			PosInfo pushed;
			chPos.x = m_pathInfo.m_moveInfo.xPos;
			chPos.y = m_pathInfo.m_moveInfo.yPos;
			GetPushedPosition(chPos, srcPos, in_pData->data2, pushed);
			InstanceCCharacterMgr()->SendMsg(this, cpTargetCH, CM_KNOCKBACK, pushed.x, pushed.y, 1, MSGpar::CVar());
		}
		break;
	}
	const int motionTime = GetAttackMotionTime();
	m_npcSkill.m_fsmReleaseTime = timeGetTime() + motionTime;
	BeginSkillPostDelay((unsigned short)in_SKID, skLevel);
}

// OFFSET: 0x005729B9
// FUNCTION: fn_07748
int CNpcMercenary::GetSPcostForSkill(const int in_SKID, const int in_Level, const int in_Par, CSkillTypeInfo* in_cpSKTypeInfo)
{
	if (in_cpSKTypeInfo == NULL)
		in_cpSKTypeInfo = g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)in_SKID);
	if (in_cpSKTypeInfo == NULL)
		return 0x7fffffff;
	int sp = (short)in_cpSKTypeInfo->GetSPCost((short)in_Level);
	return sp < 1 ? 1 : sp;
}

// OFFSET: 0x00573F88
// FUNCTION: fn_07785
void CNpcMercenary::OperationSkillToSelf_MER(const int in_SKID, const int in_Level, const MSG_TYPE4_FIVEDWORD* in_pMsg)
{
	const int skLevel = in_pMsg->data5;
	ReduceSPByUseSkill(in_pMsg->data4);
	if (in_SKID == SKID_MS_MAGNUM)
	{
		if (in_pMsg->data5 == 10 && GetType() == 5)
		{
			MSG_TYPE2_THREEDWORD msgData(in_SKID, (int)in_pMsg->data5, 0);
			SplashAttack(0x258, (unsigned short)m_pathInfo.m_moveInfo.xPos, (unsigned short)m_pathInfo.m_moveInfo.yPos, 1, 4, 1, m_characterInfo.accountID, &msgData, 0x258, (int)in_pMsg->data5);
		}
		else
		{
			MSG_TYPE2_THREEDWORD msgData(in_SKID, (int)in_pMsg->data5, 0);
			SplashAttack(in_pMsg->data1, (unsigned short)m_pathInfo.m_moveInfo.xPos, (unsigned short)m_pathInfo.m_moveInfo.yPos, 1, 2, 1, m_characterInfo.accountID, &msgData, in_pMsg->data2, 1);
		}
	}
	int motionTime = GetAttackMotionTime();
	m_npcSkill.m_fsmReleaseTime = timeGetTime() + motionTime;
	// TODO(npc42): NotifyUseSkill argument order and the bool are read from the push order and unverified.
	NotifyUseSkill((unsigned short)in_SKID, in_Level, m_characterInfo.accountID, in_pMsg->data5, true);
	BeginSkillPostDelay((unsigned short)in_SKID, skLevel);
}

// OFFSET: 0x005747E2
// FUNCTION: fn_07794
void CNpcMercenary::SPAttackSkillToCharacter_MER(const int in_SKID, const int in_Level, const MSG_TYPE4_FIVEDWORD* in_pMsg)
{
	CCharacter* cpTarget = InstanceCCharacterMgr()->FastFindCharacter(in_Level);
	if (cpTarget == NULL)
		return;
	const int skLevel = (int)in_pMsg->data5;
	PosInfo pos;  // 0x5747e2: whether to check the place is not set
	cpTarget->GetParameterValue(VAR_CURXPOS, pos.x);
	cpTarget->GetParameterValue(VAR_CURYPOS, pos.y);
	const int &px = pos.x, &py = pos.y;
	NotifyMissSkill((unsigned short)in_SKID, in_Level, GetAccountID(), -30000);
	MSG_TYPE1_TWODWORD msgData;
	msgData.data1 = in_SKID;
	msgData.data2 = in_pMsg->data5;
	ReduceSPByUseSkill(in_pMsg->data4);
	switch (in_SKID)
	{
	case SKID_MA_SHARPSHOOTING:
	{
		int val = in_pMsg->data1;
		if (GetType() == 5)
			val = in_pMsg->data5 * 0x8c;
		if (!SplashAttack2(val, pos, 0, 1, in_pMsg->data2, &msgData, 1, 100, NULL))
		{
			SKILLATTACK_MSG atk;
			atk.SKID = (unsigned short)in_SKID;
			atk.targetAID = in_Level;
			atk.m_SKLevel = (short)skLevel;
			atk.skLevel = (short)skLevel;
			atk.m_Cell1 = (short)px;
			atk.m_Cell2 = (short)py;
			atk.actionType = ACTION_SPLASH;
			atk.msgtype = 0;
			atk.par1 = 0;
			SkillAttack(&atk, in_pMsg->data1, 100, false);
		}
		break;
	}
	case SKID_ML_BRANDISH:
	{
		SplashAttack2(in_pMsg->data1, pos, 1, 2, in_pMsg->data2, &msgData, 1, 100, NULL);
		break;
	}
	default:
		break;
	}
	const int motionTime = GetAttackMotionTime();
	m_npcSkill.m_fsmReleaseTime = timeGetTime() + motionTime;
	BeginSkillPostDelay((unsigned short)in_SKID, skLevel);
}

// FOLDED: fn_04246
void CNpcMercenary::ReduceSPByUseSkill(int in_SPCost)
{
	UpdateParameterValue(VAR_SP, -in_SPCost);
}

