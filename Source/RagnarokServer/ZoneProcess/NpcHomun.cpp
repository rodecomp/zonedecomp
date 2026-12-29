// CNpcHomun: a homunculus, the alchemist's summoned companion (its level, hunger, intimacy, skills and database
// record).
#include "AegisChanges.h"
#include "GameNames.h"
#include "NpcHomunIncludes.h"
#include "AsyncDBWork/FamilyHomunADBWorks.h"
// NpcHomunP1.inc: CNpcHomun, GetMyOwner to SendProperty (part of NpcHomun.cpp).
#include "NMemoryHelper.h"
#include "SkillTypeInfoMgr.h"
#include "MapRes.h"
#include "ActorScheduler.h"
#include "MercenaryDB.h"
#include "HomunLog.h"
#include "SkillTypeInfo.h"
#include "NpcElemental.h"
#include "ExpParameter.h"
#include "ZoneScript.h"
#include "ZGuildMgr.h"
#include <mmsystem.h>
#include <new>
#include <memory>
#include <string.h>
#define g_characterMgr (*CCharacterMgr::GetObj())
#define Trace(...) ((void)0)  // the later zones have no traces

extern CHomunLog g_homunLog;
int GetIndexFromBitFlag(int in_Flag);
int GetServerRandom(int in_Min, int in_Max);
void ModifyVar(int& var, int val, int max);

namespace
{
	// keeps the homunculus close to its owner: warps it when it is more than 15 cells away
	class CTask_HomunWarpOwner : public ActorScheduler::CTask
	{
public:
		// OFFSET: 0x0058BF76
		// FUNCTION: fn_08372
		virtual bool operator()(CActor* in_cpActor)
		{
			if (in_cpActor->GetType() != NPC_HO_TYPE)
				return true;

			CNpcHomun* homun = (CNpcHomun*)in_cpActor;
			int hx = 0, hy = 0;
			in_cpActor->GetParameterValue(VAR_CURXPOS, hx);
			in_cpActor->GetParameterValue(VAR_CURYPOS, hy);
			CPC* owner = homun->GetOwner();
			if (owner != NULL && homun->m_mapRes != NULL && homun->m_mapRes == owner->m_mapRes
				&& (int)in_cpActor->GetAccountID() == owner->m_pcBattle.GetMyHomunID())
			{
				int ox = 0, oy = 0;
				owner->GetParameterValue(VAR_CURXPOS, ox);
				owner->GetParameterValue(VAR_CURYPOS, oy);
				if (abs(ox - hx) > 15 || abs(oy - hy) > 15)
				{
					int tx = ox, ty = oy;
					owner->m_mapRes->GetRandomPosByRange(tx, ty, 1, 1, 0);
					COMMAND_QUEUE cmd;
					cmd.commandID = TELEPORT_IN;
					cmd.executionTime = timeGetTime() + 100;
					cmd.sender = in_cpActor->GetAccountID();
					cmd.par1 = (unsigned long)homun->m_mapRes->GetName();
					cmd.par2 = tx;
					cmd.par3 = ty;
					cmd.par4 = 0;
					in_cpActor->InsertCommand(&cmd);
				}
			}
			m_Time += 3000;
			return false;
		}
		CTask_HomunWarpOwner() : CTask(0x57, timeGetTime()) {}
		virtual ~CTask_HomunWarpOwner() {}
	};
}



// OFFSET: 0x0058BCCF
// FUNCTION: fn_08367
CNpcHomun::CNpcHomun()
{
	m_type = 8;
}

// OFFSET: 0x0058BEFE
// FUNCTION: fn_08371
CNpcHomun::~CNpcHomun()
{
}

// OFFSET: 0x0058D49A
// FUNCTION: fn_08422
void CNpcHomun::Init()
{
	CNPC::Init();
	InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_HomunWarpOwner));
}

// OFFSET: 0x0058D64F
// FUNCTION: fn_08424
void CNpcHomun::InitCore()
{
	CNPC::InitCore();
	m_modified = 0;
	m_relation = 0.0f;
	m_fullness = 0;
	m_fullGrade = 0;
	m_SKPoint = 0;
	m_skill.clear();
	memset(&m_EXTInfo, 0, 2);
	InitTimer(timeGetTime());
	m_spiritsTime.clear();
}

// OFFSET: 0x0058F372
// FUNCTION: fn_08471
void CNpcHomun::SetCharInfo(HOMUN_DBINFO* in_pInfo)
{
	memcpy_s(m_characterInfo.accountName, 0x18, in_pInfo->name, 0x18);
	m_characterInfo.clevel = in_pInfo->clevel;
	m_characterInfo.job = in_pInfo->job;
	m_characterInfo.exp = in_pInfo->exp;
	m_characterInfo.hp = in_pInfo->hp;
	m_characterInfo.maxhp = in_pInfo->maxhp;
	m_characterInfo.sp = in_pInfo->sp;
	m_characterInfo.maxsp = in_pInfo->maxsp;
	m_characterInfo.accessory = in_pInfo->accessory;
	m_characterInfo.Str = in_pInfo->Str;
	m_characterInfo.Agi = in_pInfo->Agi;
	m_characterInfo.Vit = in_pInfo->Vit;
	m_characterInfo.Int = in_pInfo->Int;
	m_characterInfo.Dex = in_pInfo->Dex;
	m_characterInfo.Luk = in_pInfo->Luk;
	m_characterPInfo.bodyState = in_pInfo->bodystate;
	m_characterPInfo.healthState = in_pInfo->healthstate;
	m_characterPInfo.effectState = 0;
	m_modified = in_pInfo->modified;
	m_SKPoint = (short)in_pInfo->SKPoint;
	m_fullness = in_pInfo->fullness;
	m_relation = in_pInfo->relation;
	ApplyLevelStatWeight();
	UpdateMagicItemDefPower();
	m_fullGrade = GetFullnessGrade(m_fullness);
	SendStateHomun(0, 0);
	UpdateParameterValue(VAR_STATUSATTACKPOWER, 0);
	UpdateParameterValue(VAR_ASPD, 0);
	UpdateParameterValue(VAR_HP, 0);
	UpdateParameterValue(VAR_SP, 0);
	InitConditionTime();
	if (GetMyOwner() != NULL && GetMyOwner()->m_mapRes != NULL)
	{
		CCharacter* owner = GetMyOwner();
		CMapRes* mapRes = GetMyOwner()->m_mapRes;
		mapRes->Insert_QuestArlimiCheck(owner->GetAccountID());
	}
}

// OFFSET: 0x0058C4AB
// FUNCTION: fn_08378
void CNpcHomun::ApplyLevelStatWeight()
{
	int base = m_InstantVar(static_cast<CInstantVar::enumVAR>(0x15));
	int lv = m_characterInfo.clevel / 10;
	m_characterInfo.StrAmount += lv - base;
	m_characterInfo.AgiAmount += lv - base;
	m_characterInfo.VitAmount += lv - base;
	m_characterInfo.IntAmount += lv - base;
	m_characterInfo.DexAmount += lv - base;
	m_characterInfo.LukAmount += lv - base;
	m_InstantVar(static_cast<CInstantVar::enumVAR>(0x15), lv);
}

// OFFSET: 0x0058D6B0
// FUNCTION: fn_08425
void CNpcHomun::InitProperty()
{
	CPC* owner = GetOwner();
	if (owner == NULL)
		return;

	m_fullness = 0x32;
	m_relation = 20.0f;
	m_fullGrade = GetFullnessGrade(m_fullness);
	UpdateParameterValue(VAR_HP, GetMaxHP());
	UpdateParameterValue(VAR_SP, GetMaxSP());
	g_skillTypeInfoMgr.AddSkill_Homun(this, GetJobType());
	NotifyAllSKInfo();
	SendStateHomun(0, 0);
	UpdateParameterValue(VAR_STATUSATTACKPOWER, 0);
	UpdateParameterValue(VAR_ASPD, 0);
}

// OFFSET: 0x0058D74E
// FUNCTION: fn_08426
void CNpcHomun::InitTimer(unsigned long in_Time)
{
	m_timerF.Init(in_Time, 60000);
	m_timerHunger.Init(in_Time, 20000);
	m_timerState.Init(in_Time, 0x15e);
	m_characterTimeInfo.HPLastHealTime = in_Time;
	m_characterTimeInfo.SPLastHealTime = in_Time;
}

// OFFSET: 0x0058E99E
// FUNCTION: fn_08452
void CNpcHomun::OnProcess()
{
	if (m_characterInfo.isValid)
	{
		CheckCommandQueue();
		if (m_currentState != DEAD_ST)
		{
			m_npcUpdater.CheckMove();
			OnTimerHomun();
		}
		CActor::Process();
		UpdateSpiritsInfo();
	}
}

// OFFSET: 0x0058E5E1
// FUNCTION: fn_08451
int CNpcHomun::OnMsg(CCharacter* sender, CCharacter* receiver, unsigned long msgID, int par1, int par2, int par3 , MSGpar::CVar par4)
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
		OnADD_JOBEXP(sender, par1);
		return 0;
	case CM_SHARE_JOBEXP:
		OnSHARE_JOBEXP(sender, par1);
		return 0;
	case 0x111:  // a tenth of its owner's experience
		OnAddOwnerExp(sender, par1);
		return 0;
	case CM_ADDSKILL:
		AddSkill(static_cast<unsigned short>(par1), reinterpret_cast<HO_SKINFO*>(par2), true, 0);
		return 0;
	case CM_TOUCHED_SKILLOBJECT:
		OnTouchedSkillObjectMER(par1, par2, par3);
		return 0;
	case CM_OPSKILL_TOSELF_MER:
		OPSkillToSelf(par1, par2, par3);
		return 0;
	case CM_ATKSKILL_TOCHAR_MER:
		ATKSkillToChar(par1, par2, par3);
		return 0;
	case CM_OPSKILL_TOCHAR_MER:
		OnOpSkillToCharacterMER(static_cast<unsigned short>(par1), par2, reinterpret_cast<MSG_TYPE4_FIVEDWORD*>(par3));
		return 0;
	case CM_OPSKILL_TOGROUND_MER:
		OnOpSkillToGroundMER(static_cast<unsigned short>(par1), par2, reinterpret_cast<MSG_TYPE5_SIXDWORD*>(par3));
		return 0;
	case CM_HEAL_HP:
		UpdateParameterValue(VAR_HP, par1);
		return 0;
	case CM_TIME_BODYSTATE:
		SetBodyStateTimeInfo(par1, par2, par3);
		return 0;
	case CM_TIME_HEALTHSTATE:
		SetHealthStateTimeInfo(par1, par2, par3);
		return 0;
	case CM_SETINVINCIBLE:
		SetInvincibleTimeInfo(par1, par2);
		return 0;
	case CM_MODIFY_SKILLCOUNT:
		switch (par1)
		{
		case 0x1f54:
		{
			const int count = (int)m_InstantVar(static_cast<CInstantVar::enumVAR>(0x3f));
			m_InstantVar(static_cast<CInstantVar::enumVAR>(0x3f), count - 1);
			break;
		}
		case 0x1f61:
		{
			const int count = (int)m_InstantVar(static_cast<CInstantVar::enumVAR>(0x42));
			m_InstantVar(static_cast<CInstantVar::enumVAR>(0x42), count - 1);
			break;
		}
		case 0x1f69:
		{
			const int count = (int)m_InstantVar(static_cast<CInstantVar::enumVAR>(0x44));
			m_InstantVar(static_cast<CInstantVar::enumVAR>(0x44), count - 1);
			break;
		}
		case 0x1f6b:
		{
			const int count = (int)m_InstantVar(static_cast<CInstantVar::enumVAR>(0x45));
			m_InstantVar(static_cast<CInstantVar::enumVAR>(0x45), count - 1);
			break;
		}
		}
		return 0;
	case CM_PROCESSEFFECT_ATTACK:
		OnProcessEffect_Attack(sender, par1, par2, par3, 0);
		return 0;
	case CM_GET_GRID_IFEXPSHARE:
	{
		CPC* owner = GetOwner();
		if (owner == NULL)
			return 0;
		return owner->GetGroupIDIFexpShare();
	}
	case CM_MERCE_PROPERTY:
		SendProperty();
		return 0;
	case CM_MERCE_FEED:
		OnFeed(static_cast<CPC*>(sender));
		return 0;
	case CM_SAVE_CHARINFO:
		SaveCharInfo(par1);
		return 0;
	case CM_DELETE_CHARINFO:
	{
		HOMUN_DBINFO info;
		UpdateHomunDBInfo(&info);
		CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CHomunLogDB"));
		CHomunLogDB* homunLogDB = static_cast<CHomunLogDB*>(logWork.get());
		if (homunLogDB != NULL)
		{
			homunLogDB->SetHomunLog(this, &info, 1);
			CAdvancedDBLogMgr::GetObj()->Request(logWork);
		}
		DeleteCharInfo(par1);
		return 0;
	}
	case CM_QUESTMISSION_HUNTINGLIST:
		CCharacterMgr::GetObj()->SendMsg(NULL, GetParentAID(), CM_QUESTMISSION_HUNTINGLIST, par1, 0, 0, MSGpar::CVar());
		return 0;
	case CM_ADD_HOMUN_RELATIONSHIP:
		ModifyRelationship(static_cast<float>(par1));
		return 0;
	case CM_MODIFY_FULLNESS:
		ModifyFullness(par1);
		return 0;
	default:
		return CNPC::OnMsg(sender, receiver, msgID, par1, par2, par3 , par4);
	}
}

// ASB6 0x5215d6 (one body for the three followers): monsters pass over it under King's Grace only, hidden or not
// FOLDED: fn_07756
int CNpcHomun::IsAvoidable(int race, int _class, int level)
{
	return m_asb6Fvar400() ? 1 : 0;
}

// OFFSET: 0x0058DB71
// FUNCTION: fn_08438
int CNpcHomun::IsTarget(CCharacter* other, unsigned long flag)
{
	int type = other->GetType();
	if (type == NPC_MOB_TYPE)
	{
		if (static_cast<CNPC*>(other)->GetParentAID() != GetAccountID())
			return 1;
		return 0;
	}
	CPC* owner = GetOwner();
	if (!owner)
		return 0;
	if (!owner->IsItPossible(0) && !owner->IsSiegeMode() && !owner->IsBattleFieldMode())
		return 0;
	if (owner == other)
		return 0;
	CPC* target;
	if (type == PC_TYPE)
		target = static_cast<CPC*>(other);
	else if (type == NPC_HO_TYPE)
		target = static_cast<CNpcHomun*>(other)->GetOwner();
	else if (type == NPC_ELEMENTAL_TYPE)
		target = static_cast<CNpcElemental*>(other)->GetOwner();
	else
		return 0;
	if ((flag & 4) || (!owner->IsMyPartyMember(target->GetAccountID()) && !owner->IsMyGuildMember(target, 1)))
		return 1;
	return 0;
}

// OFFSET: 0x0058D252
// FUNCTION: fn_08411
int CNpcHomun::GetRecoverSPD_HP()
{
	int v = 2000 - (g_skillTypeInfoMgr.SendMsg(NULL, SKID_HAMI_SKIN, SM_GETINFO_SKILL1, GetSKLevel(SKID_HAMI_SKIN), 0, 0, MSGpar::CVar()) * 2000) / 100;
	if (v < 1000)
		v = 1000;
	return v;
}

// OFFSET: 0x0058D296
// FUNCTION: fn_08412
int CNpcHomun::GetRecoverSPD_SP()
{
	int v = 4000;
	short lv = GetSKLevel(SKID_HLIF_BRAIN);
	if (lv >= 1) {
		v = 4000 - (g_skillTypeInfoMgr.SendMsg(NULL, SKID_HLIF_BRAIN, SM_GETINFO_SKILL1, lv, 0, 0, MSGpar::CVar()) * 4000) / 100;
		if (v < 1000)
			v = 1000;
	}
	return v;
}

// when the body state and a health state end
#define BODY_END m_BodyStateTime[1]
#define HEALTH_END(bit) m_HealthStateTime[GetIndexFromBitFlag(bit)][1]

// OFFSET: 0x0058D521
// FUNCTION: fn_08423
void CNpcHomun::InitConditionTime()
{
	unsigned long now = timeGetTime();
	switch (m_characterPInfo.bodyState)
	{
	case 1:
		BODY_END = now + 6000;
		break;
	case 2:
		BODY_END = now + 12000;
		break;
	case 3:
		BODY_END = now + 5000;
		break;
	case 4:
		BODY_END = now + 30000;
		break;
	case 6:
		SetBodyState(BODYSTATE_STONECURSE);
		BODY_END = now + 6000;
		break;
	}
	if (m_characterPInfo.healthState & HEALTHSTATE_POISON)
		HEALTH_END(1) = now + 5000;
	if (m_characterPInfo.healthState & HEALTHSTATE_HEAVYPOISON)
		HEALTH_END(0x80) = now + 5000;
	if (m_characterPInfo.healthState & HEALTHSTATE_CURSE)
		HEALTH_END(2) = now + 30000;
	if (m_characterPInfo.healthState & HEALTHSTATE_SILENCE)
		HEALTH_END(4) = now + 30000;
	if (m_characterPInfo.healthState & HEALTHSTATE_BLIND)
		HEALTH_END(0x10) = now + 30000;
	if (m_characterPInfo.healthState & HEALTHSTATE_BLOODING)
		ResetHealthState(0x40);
	if (m_characterPInfo.healthState & HEALTHSTATE_CONFUSION)
		HEALTH_END(8) = now + 30000;
}

// OFFSET: 0x0058C60E
// FUNCTION: fn_08381
void CNpcHomun::CheckState(unsigned long now)
{
	unsigned long state = GetState();
	if (state == 5)
		return;
	int maxHP = GetMaxHP();
	int maxSP = GetMaxSP();
	if (state != 0) {
		if (now - m_characterTimeInfo.HPLastHealTime > (unsigned long)GetRecoverSPD_HP()) {
			m_characterTimeInfo.HPLastHealTime = now;
			if (m_characterInfo.hp < maxHP) {
				float heal = maxHP * 0.5f / 100.0f;
				if (heal < 1.0f)
					heal = 1.0f;
				int vit = GetVitValue() / 5;
				UpdateParameterValue(VAR_HP, (__int64)((float)vit + heal));
			}
		}
		if (now - m_characterTimeInfo.SPLastHealTime > (unsigned long)GetRecoverSPD_SP()) {
			m_characterTimeInfo.SPLastHealTime = now;
			if (m_characterInfo.sp < maxSP) {
				float heal = maxSP / 100.0f;
				if (heal < 1.0f)
					heal = 1.0f;
				int intel = GetIntValue() / 6;
				UpdateParameterValue(VAR_SP, (__int64)((float)intel + heal));
			}
		}
	} else {
		m_characterTimeInfo.HPLastHealTime = now;
		m_characterTimeInfo.SPLastHealTime = now;
	}
	CheckSpecialState(now);
	CheckCondition(now);
}

// OFFSET: 0x0058EA9F
// FUNCTION: fn_08455
void CNpcHomun::OnTimerHomun()
{
	unsigned long now = timeGetTime();
	if (m_timerF.CheckTimeout(now)) {
		ModifyFullness(-1);
	}
	if (m_fullGrade == 0 && m_timerHunger.CheckTimeout(now)) {
		ModifyRelationship(-0.1f);
		OnEmotion(ET_CRY);
	}
	if (m_timerState.CheckTimeout(now)) {
		CheckState(now);
	}
}

// OFFSET: 0x0058E9DB
// FUNCTION: fn_08453
void CNpcHomun::OnReqRename(char* name)
{
	CPC* owner = GetOwner();
	if (owner && name[0] && !(m_modified & 1)) {
		memcpy_s(m_characterInfo.accountName, 0x18, name, 0x18);
		SetModifiedState(1);
		char pkt[0x1e];
		*(short*)&pkt[0] = 0x95;
		*(int*)&pkt[2] = GetAccountID();
		memcpy_s(&pkt[6], 0x18, name, 0x18);
		pkt[0x1d] = 0;
		MultiCast(pkt, 0x1e);
		SendProperty();
	}
}

// OFFSET: 0x0058E091
// FUNCTION: fn_08442
void CNpcHomun::NotifyParameter(const int in_VarID, const __int64 in_Count) const
{
	struct
	{
		short PacketType;
		unsigned short var;
		int value;
	} packet = { 0 };
	packet.PacketType = HEADER_ZC_HO_PAR_CHANGE;
	packet.var = (unsigned short)in_VarID;
	packet.value = in_Count;
	InstanceCCharacterMgr()->SendMsg(NULL, GetParentAID(), CM_SEND_PACKET, sizeof(packet), (int)&packet, 0, MSGpar::CVar());
	switch (in_VarID)
	{
	case VAR_HP:
	case VAR_MAXHP:
		const_cast<CNpcHomun*>(this)->m_npcUpdater.NotifyHPBar();
		break;
}
}

// OFFSET: 0x0058E49C
// FUNCTION: fn_08447
void CNpcHomun::OnChangedHP()
{
	if (m_characterInfo.hp < 0)
		m_characterInfo.hp = 0;
	if (m_characterInfo.hp > GetMaxHP())
		m_characterInfo.hp = GetMaxHP();
	NotifyParameter(VAR_HP, m_characterInfo.hp);
}

// OFFSET: 0x0058E4E5
// FUNCTION: fn_08448
void CNpcHomun::OnChangedSP()
{
	if (m_characterInfo.sp < 0)
		m_characterInfo.sp = 0;
	if (m_characterInfo.sp > GetMaxSP())
		m_characterInfo.sp = GetMaxSP();
	NotifyParameter(VAR_SP, m_characterInfo.sp);
}

// OFFSET: 0x00572700
// FUNCTION: fn_07741
CPC* CNpcHomun::GetOwner()
{
	if (m_myParentAID == 0)
		return 0;
	return (CPC*)InstanceCCharacterMgr()->FindCharacter(m_myParentAID, 0);
}

// OFFSET: 0x0058EB22
// FUNCTION: fn_08456
void CNpcHomun::ProcessEffect_ATK(CCharacter* in_cpTarget, int& io_Damage, int in_IsRangeAttack, int in_Par)
{
	// the Emperium (mob 1288) only takes damage from an owner whose guild has skill 10000
	if (in_cpTarget->GetType() == NPC_MOB_TYPE)
	{
		int mobID;
		in_cpTarget->GetParameterValue(VAR_JOB, mobID);
		if (mobID == 0x508)
		{
			CPC* owner = GetOwner();
			if (owner == NULL || g_ZGuildMgr.GetGuildSkillLevel(owner->m_characterInfo.GuildID, 10000) < 1)
			{
				io_Damage = 0;
				return;
			}
		}
	}

	int chance = GetEffective(EFST_HAMI_BLOODLUST, 0);
	if (chance != 0 && GetServerRandom(0, 20000) % 100 < chance)
		UpdateParameterValue(VAR_HP, io_Damage * 20 / 100);
}

namespace
{
	// maps a homunculus birth job to the food item it eats
	struct HOMUNFOOD
	{
		std::map<short, ITEMID> m_food;

		// OFFSET: 0x0058BD23
		// FUNCTION: fn_08368
		HOMUNFOOD()
		{
			m_food[6001] = 537;
			m_food[6002] = 912;
			m_food[6003] = 910;
			m_food[6004] = 911;
			m_food[6048] = 6098;
			m_food[6049] = 6112;
			m_food[6050] = 6108;
			m_food[6051] = 6104;
			m_food[6052] = 6115;
		}

		ITEMID GetFoodItemID(short in_Job)
		{
			ITEMID ITID = 0;
			std::map<short, ITEMID>::const_iterator it = m_food.find(in_Job);
			if (it != m_food.end())
				ITID = it->second;
			return ITID;
		}
	};
}

// OFFSET: 0x0058CE0C
// FUNCTION: fn_08396
ITEMID CNpcHomun::GetHomunFoodItemID()
{
	static HOMUNFOOD homunFood;
	return homunFood.GetFoodItemID(IsMutationType() ? m_characterInfo.job : GetCategoryBirthJobType());
}

// OFFSET: 0x0058E52E
// FUNCTION: fn_08449
void CNpcHomun::OnFeed(CPC* in_cpOwner)
{
	if (in_cpOwner == NULL)
		return;

	bool fed = false;
	ITEMID foodID = GetHomunFoodItemID();
	if (in_cpOwner->ConsumeItem(foodID, 1, 0, 0))
	{
		ModifyFullness(10);
		fed = true;
	}

#pragma pack(push, 1)
	struct
	{
		short PacketType;
		bool result;
		ITEMID ITID;
	} packet;  // PACKET_ZC_FEED_MER
#pragma pack(pop)
	packet.PacketType = HEADER_ZC_FEED_MER;
	packet.result = fed;
	packet.ITID = foodID;
	in_cpOwner->Send(sizeof(packet), (char*)&packet);
}

namespace
{
	// caps the experience a homunculus can gain at its level limit
	// OFFSET: 0x0058CDD0
	// FUNCTION: fn_08395
	bool GetEnableAddExp(int in_OwnerJob, int in_Level, int in_Exp, int& io_AddExp)
	{
		int maxLevel = g_expParameter.GetMaxHomunLevel(in_OwnerJob);
		if (in_Level < maxLevel)
			return true;
		int next = g_expParameter.GetNextExp_Homun((short)in_Level, in_OwnerJob);
		if (io_AddExp + in_Exp > next)
		{
			io_AddExp = next - in_Exp;
			if (io_AddExp == 0)
				return false;
		}
		return true;
	}
}

// __Z_REDMINE_6467_CHANGE_RULE_HOMUN_GET_EXP: what the homunculus wins goes to its owner (the job experience: 0x58e471, 0x58ea74), and it
// gets a tenth of all its owner gets (0x58e58a)
// FOLDED: fn_07766
void CNpcHomun::OnADD_EXP(CCharacter* in_cpSender, int in_Exp)
{
	if (in_Exp > 0)
		CCharacterMgr::GetObj()->SendMsg(in_cpSender, m_myParentAID, CM_ADD_EXP, in_Exp, 0, 0, MSGpar::CVar());
}

// FOLDED: fn_07778
void CNpcHomun::OnSHARE_EXP(CCharacter* in_cpSender, int in_Exp)
{
	if (in_Exp > 0)
		CCharacterMgr::GetObj()->SendMsg(in_cpSender, m_myParentAID, CM_SHARE_EXP, in_Exp, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x0058E471
// FUNCTION: fn_08446
void CNpcHomun::OnADD_JOBEXP(CCharacter* in_cpSender, int in_Exp)
{
	if (in_Exp > 0)
		CCharacterMgr::GetObj()->SendMsg(in_cpSender, m_myParentAID, CM_ADD_JOBEXP, in_Exp, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x0058EA74
// FUNCTION: fn_08454
void CNpcHomun::OnSHARE_JOBEXP(CCharacter* in_cpSender, int in_Exp)
{
	if (in_Exp > 0)
		CCharacterMgr::GetObj()->SendMsg(in_cpSender, m_myParentAID, CM_SHARE_JOBEXP, in_Exp, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x0058E58A
// FUNCTION: fn_08450
void CNpcHomun::OnAddOwnerExp(CCharacter* in_cpSender, int in_Exp)
{
	if (in_Exp <= 0)
		return;
	if (GetEnableAddExp(GetOwnerCategoryThirdJob(), m_characterInfo.clevel, m_characterInfo.exp, in_Exp))
	{
		m_characterInfo.exp += in_Exp;
		IsLevelUp();
		NotifyParameter(VAR_EXP, m_characterInfo.exp);
	}
}

inline int GetHomunMaxLevel(int in_OwnerJob)
{
	if (IsThirdJob(in_OwnerJob))
		return 150;
	return 99;
}

// OFFSET: 0x0058D7E5
// FUNCTION: fn_08429
void CNpcHomun::IsLevelUp()
{
	int maxLevel = g_expParameter.GetMaxHomunLevel(GetOwnerCategoryThirdJob());
	if (m_characterInfo.clevel >= maxLevel)
		return;

	int need = g_expParameter.GetNextExp_Homun(m_characterInfo.clevel, GetOwnerCategoryThirdJob());
	if (need == 0 || m_characterInfo.exp < need)
		return;

	m_characterInfo.clevel++;
	ChkAllEnableSkill();

	short lv = m_characterInfo.clevel;
	if ((lv <= 99 && lv % 3 == 0) || (lv >= 100 && lv % 2 == 1))
		m_SKPoint++;

	int rest = m_characterInfo.exp - need;
	if (rest > need)
		rest = need - 1;
	m_characterInfo.exp = rest;

	UpgradeStatus_LevelUp();
	UpdateParameterValue(VAR_HP, GetMaxHP());
	UpdateParameterValue(VAR_SP, GetMaxSP());
	UpdateParameterValue(VAR_ASPD, 0);
	OnShowEffect(0x238);
	SendProperty();
	UpdateMagicItemDefPower();
}

// OFFSET: 0x0058F93B
// FUNCTION: fn_08478
void CNpcHomun::UpgradeStatus_LevelUp()
{
	const STAT_PLUSTABLE* table = g_zoneScript.GetHomunLevelUpStatTable(m_characterInfo.job);
	if (!table)
		return;
	m_characterInfo.maxhp += GetServerRandom(table->maxHP.min, table->maxHP.max);
	m_characterInfo.maxsp += GetServerRandom(table->maxSP.min, table->maxSP.max);
	int value;
	value = GetServerRandom(table->Str.min, table->Str.max) / 10;
	ModifyVar(m_characterInfo.Str, value, 200);
	value = GetServerRandom(table->Int.min, table->Int.max) / 10;
	ModifyVar(m_characterInfo.Int, value, 200);
	value = GetServerRandom(table->Vit.min, table->Vit.max) / 10;
	ModifyVar(m_characterInfo.Vit, value, 200);
	value = GetServerRandom(table->Dex.min, table->Dex.max) / 10;
	ModifyVar(m_characterInfo.Dex, value, 200);
	value = GetServerRandom(table->Agi.min, table->Agi.max) / 10;
	ModifyVar(m_characterInfo.Agi, value, 200);
	value = GetServerRandom(table->Luk.min, table->Luk.max) / 10;
	ModifyVar(m_characterInfo.Luk, value, 200);

	ApplyLevelStatWeight();
	UpdateStatusATKpower();
	SaveCharInfo(0);

	if (GetMyOwner() != NULL && GetMyOwner()->m_mapRes != NULL)
	{
		CCharacter* owner = GetMyOwner();
		CMapRes* mapRes = GetMyOwner()->m_mapRes;
		mapRes->Insert_QuestArlimiCheck(owner->GetAccountID());
	}
}

// OFFSET: 0x0058DC2D
// FUNCTION: fn_08439
void CNpcHomun::ModifyFullness(int in_Amount)
{
	float rel = 0;
	if (in_Amount > 0)
	{
		int emo = 2;
		switch (m_fullGrade)
		{
		case 0: rel = 0.5f; break;
		case 1: rel = 1.0f; break;
		case 2: rel = 0.75f; break;
		case 3: rel = -0.05f; emo = 0x13; break;
		case 4: rel = -0.5f; emo = 0x10; break;
		}
		OnEmotion(emo);
	}

	m_fullness += in_Amount;
	int v = m_fullness;
	if (in_Amount >= 0)
	{
		v = v > 100 ? 100 : v;
	}
	else
	{
		if (v < 1)
			v = 1;
	}
	m_fullness = v;
	SendStateHomun(2, v);

	int grade = GetFullnessGrade(m_fullness);
	if (m_fullGrade != 0 && grade == 0)
		m_timerHunger.m_tick = timeGetTime();
	m_fullGrade = grade;

	if (rel != 0)
		ModifyRelationship(rel);
	if (in_Amount < 0 && m_fullGrade <= 1)
	{
		CPC* owner = GetOwner();
		if (owner != NULL)
			owner->AutoFeedHomun();
	}
}

// OFFSET: 0x0058DD4A
// FUNCTION: fn_08440
void CNpcHomun::ModifyRelationship(float in_Amount)
{
	m_relation += in_Amount;
	if (in_Amount >= 0)
	{
		m_relation = min(1000.0f, m_relation);
		AddFinalSkill();
	}
	else
	{
		m_relation = max(1.0f, m_relation);
	}
	SendStateHomun(1, (int)m_relation);

	if (m_relation == 1.0f)
	{
		HOMUN_DBINFO info;
		UpdateHomunDBInfo(&info);
		CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CHomunLogDB"));
		CHomunLogDB* homunLogDB = static_cast<CHomunLogDB*>(logWork.get());
		if (homunLogDB != NULL)
		{
			homunLogDB->SetHomunLog(this, &info, 2);
			CAdvancedDBLogMgr::GetObj()->Request(logWork);
		}
		DeleteCharInfo(0);
	}
}

// OFFSET: 0x0058D2E3
// FUNCTION: fn_08413
short CNpcHomun::GetRelationGrade(short in_Relation)
{
	if (in_Relation <= 100)
		return 0;
	if (in_Relation <= 250)
		return 1;
	if (in_Relation <= 750)
		return 2;
	if (in_Relation < 911)  // 0x58d304
		return 3;
	return 4;
}

// OFFSET: 0x0058F310
// FUNCTION: fn_08470
void CNpcHomun::SendStateHomun(char in_State, int in_Data)
{
#pragma pack(push, 1)
	struct
	{
		short header;
		char pad;
		char state;
		unsigned long aid;
		int data;
	} pkt;
#pragma pack(pop)
	pkt.header = 0x230;
	pkt.pad = 0;
	pkt.state = in_State;
	pkt.aid = GetAccountID();
	pkt.data = in_Data;
	InstanceCCharacterMgr()->SendMsg(NULL, GetParentAID(), CM_SEND_PACKET, 0xc, (int)&pkt, 0, MSGpar::CVar());
}

// OFFSET: 0x0058F1AC
// FUNCTION: fn_08469
void CNpcHomun::SendProperty()
{
#pragma pack(push, 1)
	struct
	{
		short header;
		char name[24];
		char modified;
		short level;
		short fullness;
		short relation;
		int accessory;
		short atk;
		short matk;
		short hit;
		short cri;
		short def;
		short mdef;
		short flee;
		short aspd;
		int hp;
		int maxHp;
		short sp;
		short maxSp;
		int exp;
		int nextExp;
		short skPoint;
		short attackRange;
	} pkt;
#pragma pack(pop)
	pkt.header = 0x9f7;  // 0x4d bytes: the accessory and the HP have 4
	memcpy_s(pkt.name, 0x18, m_characterInfo.accountName, 0x18);
	pkt.modified = (char)m_modified;
	pkt.level = m_characterInfo.clevel;
	pkt.fullness = (short)m_fullness;
	pkt.relation = (short)(int)m_relation;
	pkt.accessory = m_characterInfo.accessory;
	pkt.atk = GetATKPoint_Client();
	pkt.hit = GetAttSucPercent();
	pkt.cri = GetCRI_Client();
	pkt.def = GetDEF_Client();
	pkt.matk = (short)(m_MATK.maximum * m_characterInfo.MATKPercent / 100);
	pkt.mdef = GetMDEF_Client();
	pkt.flee = GetAvoidPercent_Client();
	pkt.aspd = m_characterInfo.attackMT;
	pkt.hp = m_characterInfo.hp;
	pkt.maxHp = GetMaxHP();
	pkt.sp = (short)m_characterInfo.sp;
	pkt.maxSp = GetMaxSP();
	pkt.exp = m_characterInfo.exp;
	pkt.nextExp = g_expParameter.GetNextExp_Homun(m_characterInfo.clevel, GetOwnerCategoryThirdJob());
	pkt.skPoint = (short)m_SKPoint;
	pkt.attackRange = (short)m_characterInfo.attackRange;
	InstanceCCharacterMgr()->SendMsg(NULL, GetParentAID(), CM_SEND_PACKET, sizeof(pkt), (int)&pkt, 0, MSGpar::CVar());  // 0x58f1ac sends 0x4d bytes
}

// CNpcHomun, AddSkill to GetStatusAttPower (part of NpcHomun.cpp).
#include "NMemoryHelper.h"
#include "SkillTypeInfoMgr.h"
#include "SkillTypeInfo.h"
#include "MapRes.h"
#include "MercenaryDB.h"
#include "ZoneScript.h"
#include "ZoneProcessStuff.h"
#include "CharBuff.h"

void SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(CPC* const in_cpPlayer, int in_SKID, int in_ITID, int in_Count);


// OFFSET: 0x0058C406
// FUNCTION: fn_08377
int CNpcHomun::AddSkill(unsigned short SKID, HO_SKINFO* SKInfo, bool in_bDBUpdate, int in_Par)
{
	HO_SKINFO* it = GetSkill(SKID);
	if (it != NULL && SKInfo->type == 0)
		return 0;
	if (g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID) == NULL)
		return 0;
	if (it == NULL)
	{
		m_skill[SKID] = *SKInfo;
	}
	else
	{
		memcpy_s(it, sizeof(HO_SKINFO), SKInfo, sizeof(HO_SKINFO));
	}
	if (in_bDBUpdate == true)
	{
		UpdateSkillDB(SKID, m_skill[SKID]);
	}
	return 1;
}

// OFFSET: 0x0058D354
// FUNCTION: fn_08415
HO_SKINFO* CNpcHomun::GetSkill(unsigned short SKID)
{
	std::map<unsigned short, HO_SKINFO>::iterator it = m_skill.find(SKID);
	if (it != m_skill.end())
	{
		return &it->second;
	}
	return NULL;
}

namespace
{
// OFFSET: 0x0058D8F9
// FUNCTION: fn_08430
bool IsMutationSkill(unsigned short in_SKID)
{
	return (in_SKID >= 8017 && in_SKID <= 8044);
}

// OFFSET: 0x0058D7A6
// FUNCTION: fn_08427
int IsConditionalSkill(unsigned short in_SKID, short in_CategoryMutationJT, short in_CategoryEvolutionJT)
{
	if (IsMutationSkill(in_SKID))
		return g_skillTypeInfoMgr.IsConditionSkill_HO(in_CategoryMutationJT, in_SKID);
	return g_skillTypeInfoMgr.IsConditionSkill_HO(in_CategoryEvolutionJT, in_SKID);
}

// OFFSET: 0x0058D930
// FUNCTION: fn_08432
bool IsNextLevelUpgradableSkill(unsigned short in_SKID, short in_SKLevel, short in_CategoryMutationJT,
	short in_CategoryEvolutionJT)
{
	if (IsMutationSkill(in_SKID))
		return g_skillTypeInfoMgr.IsNextLevelUpgradable(in_SKID, in_SKLevel, in_CategoryMutationJT);
	return g_skillTypeInfoMgr.IsNextLevelUpgradable(in_SKID, in_SKLevel, in_CategoryEvolutionJT);
}
}


// OFFSET: 0x0058DE67
// FUNCTION: fn_08441
void CNpcHomun::NotifyAllSKInfo()
{
	CPC* owner = GetOwner();
	if (owner == NULL)
		return;

#pragma pack(push, 1)
	struct PACKET_ZC_HOSKILLINFO_LIST
	{
		short PacketType;
		unsigned short PacketLength;
	};
	struct HOSKILLINFO
	{
		unsigned short SKID;
		int type;
		short level;
		short spcost;
		short attackRange;
		char skillName[24];
		char upgradable;
	};
#pragma pack(pop)
	const int nPacketMaxSize = (int)m_skill.size() * sizeof(HOSKILLINFO) + sizeof(PACKET_ZC_HOSKILLINFO_LIST);
	unsigned char* pPacketBuffer = (unsigned char*)_malloca(nPacketMaxSize);
	NMemoryHelper mHelper(pPacketBuffer, nPacketMaxSize);
	PACKET_ZC_HOSKILLINFO_LIST* pPacket = (PACKET_ZC_HOSKILLINFO_LIST*)mHelper.Get(sizeof(PACKET_ZC_HOSKILLINFO_LIST));

	const short CategoryMutationJT = GetJobType();
	const short CategoryEvolutionJT = GetCategoryEvolutionJobType();
	for (std::map<unsigned short, HO_SKINFO>::const_iterator it = m_skill.begin(); it != m_skill.end(); ++it)
	{
		const short level = (short)it->second.level;
		const unsigned short SKID = it->first;
		if (0x1f51 == SKID)
			continue;
		const char* name = g_skillTypeInfoMgr.GetSkillName(SKID);
		if (name == NULL)
			continue;

		HOSKILLINFO* pInfo = (HOSKILLINFO*)mHelper.Get(sizeof(HOSKILLINFO));
		memcpy_s(pInfo->skillName, sizeof(pInfo->skillName), name, sizeof(pInfo->skillName));
		pInfo->SKID = it->first;
		pInfo->level = level;
		pInfo->spcost = g_skillTypeInfoMgr.GetSkillSPCost(it->first, level);
		pInfo->type = g_skillTypeInfoMgr.GetType(it->first);
		pInfo->attackRange = g_skillTypeInfoMgr.GetAttackRange(it->first, level);
		pInfo->upgradable = 0;
		if (it->second.type == 0)
		{
			if (IsConditionalSkill(it->first, CategoryMutationJT, CategoryEvolutionJT))
			{
				if (IsSatisfySkill(it->first, CategoryMutationJT, CategoryEvolutionJT))
					pInfo->upgradable = IsNextLevelUpgradableSkill(it->first, level, CategoryMutationJT, CategoryEvolutionJT);
			}
			else
				pInfo->upgradable = IsNextLevelUpgradableSkill(it->first, level, CategoryMutationJT, CategoryEvolutionJT);
		}
	}

	pPacket->PacketType = HEADER_ZC_HOSKILLINFO_LIST;
	pPacket->PacketLength = (unsigned short)mHelper.GetUsedBytes();
	InstanceCCharacterMgr()->SendMsg(NULL, owner, 0x17, pPacket->PacketLength, (int)pPacket, 0, MSGpar::CVar());
	if (pPacketBuffer != NULL)
	_freea(pPacketBuffer);
}

// OFFSET: 0x0058D9A0
// FUNCTION: fn_08435
int CNpcHomun::IsSatisfySkill(const unsigned short SKID, const short in_CategoryMutationJT,
	const short in_CategoryEvolutionJT)
{
	if (SKID == SKID_MUTATION_BASEJOB)
		return 0;
	short job = IsMutationSkill(SKID) ? in_CategoryMutationJT : in_CategoryEvolutionJT;
	if (m_characterInfo.clevel < g_skillTypeInfoMgr.GetCLevel_SKTreeHomun(job, SKID))
		return 0;
	std::map<unsigned short, int>* lower = g_skillTypeInfoMgr.GetLowerSkillTreeInfo(job, SKID);
	if (lower == NULL)
		return 0;
	for (std::map<unsigned short, int>::iterator it = lower->begin(); it != lower->end(); ++it)
	{
		if (GetSKLevel(it->first) < it->second)
			return 0;
	}
	return 1;
}

// OFFSET: 0x0058D326
// FUNCTION: fn_08414
short CNpcHomun::GetSKLevel(unsigned short SKID)
{
	std::map<unsigned short, HO_SKINFO>::iterator it = m_skill.find(SKID);
	if (it != m_skill.end())
	{
		return (short)it->second.level;
	}
	return 0;
}

// OFFSET: 0x0058DAEF
// FUNCTION: fn_08437
int CNpcHomun::IsSkillUsable(unsigned short SKID)
{
	if (m_mapRes->IsPropertyBlockSkill(SKID, GetType()) == true)
	{
		short packet[2] = { 0, };
		packet[0] = 0x189;
		packet[1] = 2;
		InstanceCCharacterMgr()->SendMsg(NULL, GetParentAID(), CM_SEND_PACKET, 4, (int)packet, 0, MSGpar::CVar());
		return 0;
	}
	if (GetEffective(EFST_POSTDELAY, 0))
	{
		SkillUseAck(SKID, 0, false, USESKILL_FAIL_SKILLINTERVAL);
		return 0;
	}
	return 1;
}

// OFFSET: 0x0058F864
// FUNCTION: fn_08477
void CNpcHomun::UpgradeSKLevel(unsigned short SKID)
{
	CPC* owner = GetOwner();
	if (owner == NULL)
		return;
	if (m_SKPoint < 1)
		return;
	HO_SKINFO* info = GetSkill(SKID);
	if (info == NULL)
		return;
	short CategoryMutationJT = GetJobType();
	short CategoryEvolutionJT = GetCategoryEvolutionJobType();
	if (IsConditionalSkill(SKID, CategoryMutationJT, CategoryEvolutionJT)
		&& !IsSatisfySkill(SKID, CategoryMutationJT, CategoryEvolutionJT))
		return;
	if (!IsNextLevelUpgradableSkill(SKID, (short)info->level, CategoryMutationJT, CategoryEvolutionJT))
		return;
	info->level++;
	m_SKPoint--;
	NotifySKInfo(SKID, 0);
	ChkAllEnableSkill();
	UpdateSkillDB(SKID, *info);
	UpdateStatusATKpower();
	SaveCharInfo(owner->GetCharacterID());
	SendProperty();
}

// OFFSET: 0x0058C756
// FUNCTION: fn_08382
void CNpcHomun::ChkAllEnableSkill()
{
	for (std::map<unsigned short, HO_SKINFO>::iterator iter = m_skill.begin(); iter != m_skill.end(); ++iter)
	{
		unsigned short SKID = iter->first;
		if (0 != GetSKLevel(SKID))
			continue;
		short CategoryMutationJT = GetJobType();
		if (IsSatisfySkill(SKID, CategoryMutationJT, GetCategoryEvolutionJobType()))
			NotifySKInfo(iter->first, 1);
	}
}

// OFFSET: 0x0058E0E7
// FUNCTION: fn_08443
void CNpcHomun::NotifySKInfo(unsigned short SKID, int isForce)
{
	CPC* owner = GetOwner();
	if (owner == NULL)
		return;
	HO_SKINFO* info = GetSkill(SKID);
	if (info != NULL)
	{
#pragma pack(push, 1)
		struct
		{
			short PacketType;
			unsigned short SKID;
			short level;
			short spcost;
			short attackRange;
			char upgradable;
		} packet;
#pragma pack(pop)
		const short level = (short)info->level;
		packet.PacketType = HEADER_ZC_HOSKILLINFO_UPDATE;
		packet.SKID = SKID;
		packet.level = level;
		packet.spcost = g_skillTypeInfoMgr.GetSkillSPCost(SKID, level);
		packet.attackRange = g_skillTypeInfoMgr.GetAttackRange(SKID, info->level);
		const short CategoryMutationJT = GetJobType();
		const short CategoryEvolutionJT = GetCategoryEvolutionJobType();
		int upgradable = IsNextLevelUpgradableSkill(SKID, (short)info->level, CategoryMutationJT, CategoryEvolutionJT);
		if (isForce)
			upgradable = 1;
		packet.upgradable = (char)upgradable;
		InstanceCCharacterMgr()->SendMsg(NULL, owner, 0x17, sizeof(packet), (int)&packet, 0, MSGpar::CVar());
		ApplyPassiveSkill(SKID, (short)info->level);
	}
}

// OFFSET: 0x0058C528
// FUNCTION: fn_08379
void CNpcHomun::ApplyPassiveSkill(unsigned short SKID, short level)
{
	if (g_skillTypeInfoMgr.GetType(SKID) == 0)
		g_skillTypeInfoMgr.SendMsg(this, SKID, SM_USE_SKILL, level, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x0058C3B7
// FUNCTION: fn_08376
void CNpcHomun::AddFinalSkill()
{
	if (m_modified & 8)
		return;
	if (!(911.0f <= m_relation))  // ASB7 0x82e5d0
		return;
	if (!IsEvolutionType())
		return;
	SetModifiedState(8);
	g_skillTypeInfoMgr.AddSkill_Homun(this, GetJobType());
	NotifyAllSKInfo();
}

// OFFSET: 0x0058DA2B
// FUNCTION: fn_08436
int CNpcHomun::IsSkillEnable(unsigned short SKID, int level, CCharacter* ch)
{
	int failReason;
	if (g_skillTypeInfoMgr.GetType(SKID) == 1)
	{
		if (ch != NULL && ch->GetEffective(EFST_STEALTHFIELD, 0))
			return 0;
	}
	if (!IsEndPostdelaySkill(SKID))
	{
		SkillUseAck(SKID, 0, false, USESKILL_FAIL_SKILLINTERVAL);
		return 0;
	}
	switch (SKID)
	{
	case SKID_HFLI_SBR44:
		if (m_relation <= 2.0f)
			return 0;
		break;
	case SKID_HVAN_EXPLOSION:
		if (m_relation < 450.0f)
			return 0;
		break;
	default:
	{
		CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID);
		failReason = USESKILL_FAIL;
		if (info != NULL && !info->IsSpellConditionGratify(this, ch, level, failReason))
		{
			SkillUseAck(SKID, 0, false, (unsigned char)failReason);
			return 0;
		}
	}
	}
	return 1;
}

// OFFSET: 0x0058F5C8
// FUNCTION: fn_08473
void CNpcHomun::UpdateHomunDBInfo(HOMUN_DBINFO* info)
{
	info->fullness = m_fullness;
	info->relation = m_relation;
	info->modified = m_modified;
	info->exp = m_characterInfo.exp;
	info->bodystate = m_characterPInfo.bodyState;
	info->healthstate = m_characterPInfo.healthState;
	info->effectstate = m_characterPInfo.effectState;
	info->clevel = m_characterInfo.clevel;
	info->job = m_characterInfo.job;
	info->SKPoint = (short)m_SKPoint;
	info->hp = m_characterInfo.hp;
	info->maxhp = m_characterInfo.maxhp;
	info->sp = (short)m_characterInfo.sp;
	info->maxsp = (short)m_characterInfo.maxsp;
	info->accessory = m_characterInfo.accessory;
	info->property = PROPERTY_NOTHING;
	strcpy(info->name, m_characterInfo.accountName);
	info->name[23] = 0;
	info->Agi = (unsigned char)m_characterInfo.Agi;
	info->Vit = (unsigned char)m_characterInfo.Vit;
	info->Dex = (unsigned char)m_characterInfo.Dex;
	info->Int = (unsigned char)m_characterInfo.Int;
	info->Str = (unsigned char)m_characterInfo.Str;
	info->Luk = (unsigned char)m_characterInfo.Luk;
}

// OFFSET: 0x0058F50F
// FUNCTION: fn_08472
void CNpcHomun::SetModifiedState(int state)
{
	if (state == 4) {
		if (m_characterInfo.hp < 0)
			m_characterInfo.hp = 0;
		CPC* pPC = GetOwner();
		if (pPC != NULL)
			pPC->m_pcBattle.m_myHomunID = 0;
		SetBodyStateTimeInfo(0, 0, 0);
		SetHealthStateTimeInfo(0, 0, 0);
		m_spiritsTime.clear();
		ResetAllEffective(0);
		SaveHomunData();
		if (pPC != NULL) {
			pPC->m_pcBattle.m_Homun.SetHomunData(this);
		}
	} else if (state == 2) {
		SaveHomunData();
	} else if (state == 0x10) {
		ResetAllEffective(0);
		SaveHomunData();
	}
	m_modified |= state;
	SendProperty();
	SaveCharInfo(0);
}

// OFFSET: 0x0058EBC5
// FUNCTION: fn_08457
void CNpcHomun::ResetModifiedState(int state)
{
	m_modified &= ~state;
	SendProperty();
	SaveCharInfo(0);
}

// OFFSET: 0x0058F09B
// FUNCTION: fn_08468
void CNpcHomun::SaveCharInfo(int GID)
{
	HOMUN_DBINFO DBInfo;
	UpdateHomunDBInfo(&DBInfo);
	if (GID == 0) {
		CPC* owner = GetOwner();
		if (owner == NULL)
			return;
		GID = owner->GetCharacterID();
		owner->OnMsg(NULL, NULL, CM_MERCE_SETDBINFO, (int)&DBInfo, 0, 0, MSGpar::CVar());
		if (GID == 0)
			return;
	}
	if (DBInfo.healthstate & 0x20)
		DBInfo.healthstate &= ~0x20;
	if (DBInfo.effectstate & 1)
		DBInfo.effectstate &= ~1;
	if (DBInfo.effectstate & 2)
		DBInfo.effectstate &= ~2;
	if (DBInfo.effectstate & 4)
		DBInfo.effectstate &= ~4;
	if (DBInfo.effectstate & 0x2000)
		DBInfo.effectstate &= ~0x2000;
	NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::UpdateHomun);
	if (work.Get() != NULL)
	{
		static_cast<CUpdateHomunADBWork*>(work.Get())->Init(m_myParentAID, GID, DBInfo);
		CAsyncWorkMgr::GetObj()->Request(work);
	}
}

// OFFSET: 0x0058C8F8
// FUNCTION: fn_08384
void CNpcHomun::DeleteCharInfo(int GID)
{
	if (GID == 0) {
		CPC* owner = GetOwner();
		if (owner == NULL)
			return;
		GID = owner->GetCharacterID();
	}
	if (GID > 0) {
		NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::DeleteHomun);
		if (work.Get() != NULL)
		{
			static_cast<CDeleteHomunADBWork*>(work.Get())->Init(m_myParentAID, GID);
			CAsyncWorkMgr::GetObj()->Request(work);
		}
		InstanceCCharacterMgr()->SendMsg(NULL, m_myParentAID, CM_HOMUN_DIE, 0, 0, 0, MSGpar::CVar());
		m_myParentAID = 0;
		OnMsg(this, this, CM_DISAPPEAR, 0, 0, 0, MSGpar::CVar());
	}
}

// OFFSET: 0x0058D7CD
// FUNCTION: fn_08428
int CNpcHomun::IsEvolutionType()
{
	unsigned short job = GetJobType();
	return job >= 0x1779 && job <= 0x1780;
}

// OFFSET: 0x0058C9C5
// FUNCTION: fn_08385
int CNpcHomun::EvolutionHomun()
{
	if (IsEvolutionType() || m_relation < 911.0f)  // ASB7 0x82e5d0
		return 0;
	const STAT_PLUSTABLE* t = g_zoneScript.GetHomunEvolutionStatTable(m_characterInfo.job);
	if (t == NULL)
		return 0;
	int hp = GetServerRandom(t->maxHP.min, t->maxHP.max);
	m_characterInfo.maxhp += hp;
	m_characterInfo.maxsp += GetServerRandom(t->maxSP.min, t->maxSP.max);
	m_characterInfo.Str += GetServerRandom(t->Str.min, t->Str.max);
	m_characterInfo.Int += GetServerRandom(t->Int.min, t->Int.max);
	m_characterInfo.Vit += GetServerRandom(t->Vit.min, t->Vit.max);
	m_characterInfo.Dex += GetServerRandom(t->Dex.min, t->Dex.max);
	m_characterInfo.Agi += GetServerRandom(t->Agi.min, t->Agi.max);
	m_characterInfo.Luk += GetServerRandom(t->Luk.min, t->Luk.max);
	m_relation = 10.0f;
	m_characterInfo.job += 8;
	ChangeSprite(m_characterInfo.job);
	UpdateStatusATKpower();
	SaveCharInfo(0);
	SendProperty();
	return 1;
}

// OFFSET: 0x0058D22E
// FUNCTION: fn_08410
int CNpcHomun::GetParameterValue(unsigned short id, int& value)
{
	if (id != 8)
		return CNPC::GetParameterValue(id, value);
	value = GetMaxSP();
	return 1;
}

#pragma warning(disable : 4716)  // no return
// OFFSET: 0x0058F710
// FUNCTION: fn_08475
int CNpcHomun::UpdateParameterValue(unsigned short id, PARAMVALUE value)
{
	switch (id)
	{
	case VAR_STATUSATTACKPOWER:
		UpdateStatusATKpower();
		SendProperty();
		break;
	case VAR_BASICAVOIDANCE:
		SendProperty();
		break;
	case VAR_HP:
		m_characterInfo.hp += value;
		OnChangedHP();
		break;
	case VAR_MAXHP:
		CNPC::UpdateParameterValue(VAR_MAXHP, value);
		NotifyParameter(VAR_MAXHP, GetMaxHP());
		break;
	case VAR_SP:
		m_characterInfo.sp += value;
		OnChangedSP();
		break;
	case VAR_ASPD:
		m_characterInfo.attackMT = GetATKTime_Client();
		SendProperty();
		break;
	case VAR_ATTPOWER:
		CNPC::UpdateParameterValue(id, value);
		SendProperty();
		break;
	default:
		return CNPC::UpdateParameterValue(id, value);
	}
}
#pragma warning(default : 4716)

// OFFSET: 0x0058F6BC
// FUNCTION: fn_08474
void CNpcHomun::UpdateMagicItemDefPower()
{
	const int level = m_characterInfo.clevel;
	const int vit = GetVitValue();
	m_characterInfo.mdef = (int)(GetIntValue() * 0.5 + (level + vit) * 0.25);
}


// OFFSET: 0x0058D02A
// FUNCTION: fn_08401
int CNpcHomun::GetItemPowerMin()
{
	return (GetLukValue() + GetDexValue() + GetStrValue()) / 5;
}

// OFFSET: 0x0058CFF8
// FUNCTION: fn_08400
int CNpcHomun::GetItemPowerMax()
{
	return (GetLukValue() + GetDexValue() + GetStrValue()) / 2;
}

// OFFSET: 0x0058D117
// FUNCTION: fn_08406
int CNpcHomun::GetMagicItemPowerMin()
{
	return (GetLukValue() + GetIntValue() + GetDexValue()) / 5;
}

// OFFSET: 0x0058D437
// FUNCTION: fn_08419
int CNpcHomun::GetStatusMagicPower()
{
	return (GetIntValue() + m_characterInfo.clevel) * 3;
}

// OFFSET: 0x0058F7D1
// FUNCTION: fn_08476
void CNpcHomun::UpdateStatusATKpower()
{
	m_characterInfo.atk1 = GetItemPowerMin();
	m_characterInfo.atk2 = GetItemPowerMax();
	m_MATK.minimum = GetMagicItemPowerMin() + GetStatusMagicPower();
	m_MATK.maximum = GetMagicItemPowerMax() + GetStatusMagicPower();
	CPC* owner = GetOwner();
	if (owner != NULL)
	{
		int level = owner->OnMsg(NULL, NULL, CM_GET_SKILLLEVEL, 0xf5, 0, 0, MSGpar::CVar());
		int bonus = g_skillTypeInfoMgr.SendMsg(NULL, SKID_AM_DRILLMASTER, SM_GETINFO_SKILL, level, 0, 0, MSGpar::CVar());
		m_characterInfo.atk1 += bonus;
		m_characterInfo.atk2 += bonus;
	}
}

// OFFSET: 0x0058CAF4
// FUNCTION: fn_08386
short CNpcHomun::GetATKPoint_Client()
{
	return (m_characterInfo.atk2 + m_charBuff2.GetParameterValue(VAR_ATTPOWER)) * m_characterInfo.ATKPercent / 100;
}

// OFFSET: 0x0058CC9F
// FUNCTION: fn_08393
short CNpcHomun::GetDEF_Client()
{
	return GetDefencePoint() + GetStatusDef();
}

// OFFSET: 0x0058D0B1
// FUNCTION: fn_08403
int CNpcHomun::GetMDEF_Client()
{
	return GetStatusMagicDef() + GetItemMagicDef();  // 0x58d0b1
}

// OFFSET: 0x0058CBEA
// FUNCTION: fn_08390
int CNpcHomun::GetBaseFlee()
{
	int effective = GetEffective(EFST_OVERED_BOOST, 0);
	if (effective != 0)
		return effective;
	int flee = GetAgiValue() + m_characterInfo.clevel;
	return flee + GetEffective(EFST_HFLI_SPEED, 0);
}

// OFFSET: 0x0058CBC6
// FUNCTION: fn_08389
short CNpcHomun::GetAvoidPercent_Client()
{
	unsigned short flee = GetBaseFlee();
	return flee + m_charBuff2.GetParameterValue(VAR_BASICAVOIDANCE);
}

// OFFSET: 0x0058CB1D
// FUNCTION: fn_08387
short CNpcHomun::GetATKTime_Client()
{
	int effective = GetEffective(EFST_OVERED_BOOST, 1);
	if (effective != 0)
	{
		int time = (200 - effective) * 10;
		return time < 100 ? 100 : time;
	}
	unsigned int agiPart = (unsigned int)(m_characterInfo.reChargeTime * GetAgiValue()) / 250;
	unsigned int dexPart = (unsigned int)(m_characterInfo.reChargeTime * GetDexValue()) / 1000;
	unsigned int base = m_characterInfo.reChargeTime;
	int time = base - dexPart - agiPart;
	if (time < 100)
		time = 100;
	int slow = GetATKHasteVal2() + GetAttackSlowValue();
	time += time * slow / -100;
	if (time < 100)
		time = 100;
	return time;
}

// OFFSET: 0x0058D983
// FUNCTION: fn_08434
int CNpcHomun::IsRechargeTime()
{
	if (timeGetTime() - m_npcStateUpdater.m_npcStateInfo.reChargeTime < (unsigned int)m_characterInfo.attackMT)
		return 0;
	Trace("rechargeTime: %d\n", time);
	return 1;
}

// OFFSET: 0x00572992
// FUNCTION: fn_07746
int CNpcHomun::GetSP()
{
	return m_characterInfo.sp;
}

// OFFSET: 0x0058D14D
// FUNCTION: fn_08407
int CNpcHomun::GetMaxHP()
{
	int percent = 0;
	CPC* owner = GetOwner();
	if (owner != NULL)
	{
		unsigned short level = owner->OnMsg(NULL, NULL, CM_GET_SKILLLEVEL, 0xef, 0, 0, MSGpar::CVar());
		percent = g_skillTypeInfoMgr.SendMsg(NULL, SKID_AM_BIOTECHNOLOGY, SM_GETINFO_SKILL, (short)level, 0, 0, MSGpar::CVar());
	}
	percent += g_skillTypeInfoMgr.SendMsg(NULL, SKID_HAMI_SKIN, SM_GETINFO_SKILL, GetSKLevel(0x1f47), 0, 0, MSGpar::CVar());
	percent += m_charBuff2.GetParameterValue(VAR_MAXHPPERCENT);
	int result = m_characterInfo.maxhp * percent / 100 + m_characterInfo.maxhp;
	return result;
}

// OFFSET: 0x0058D1D7
// FUNCTION: fn_08408
int CNpcHomun::GetMaxSP()
{
	int percent = g_skillTypeInfoMgr.SendMsg(NULL, SKID_HLIF_BRAIN, SM_GETINFO_SKILL, GetSKLevel(SKID_HLIF_BRAIN), 0, 0 , MSGpar::CVar());
	return m_characterInfo.maxsp + m_characterInfo.maxsp * percent / 100;
}

// OFFSET: 0x0058D451
// FUNCTION: fn_08420
short CNpcHomun::GetStrValue()
{
	unsigned short base = m_characterInfo.Str + m_characterInfo.StrAmount;
	return base + g_skillTypeInfoMgr.SendMsg(NULL, SKID_HVAN_INSTRUCT, SM_GETINFO_SKILL1, GetSKLevel(SKID_HVAN_INSTRUCT), 0, 0 , MSGpar::CVar());
}

// OFFSET: 0x0058D48B
// FUNCTION: fn_08421
short CNpcHomun::GetVitValue()
{
	return m_characterInfo.Vit + m_characterInfo.VitAmount;
}

// OFFSET: 0x0058CEBD
// FUNCTION: fn_08397
short CNpcHomun::GetIntValue()
{
	unsigned short base = m_characterInfo.Int + m_characterInfo.IntAmount;
	return base + g_skillTypeInfoMgr.SendMsg(NULL, SKID_HVAN_INSTRUCT, SM_GETINFO_SKILL, GetSKLevel(SKID_HVAN_INSTRUCT), 0, 0 , MSGpar::CVar());
}

// OFFSET: 0x0058CBB7
// FUNCTION: fn_08388
short CNpcHomun::GetAgiValue()
{
	return m_characterInfo.Agi + m_characterInfo.AgiAmount;
}

// OFFSET: 0x0058E1EF
// FUNCTION: fn_08445
void CNpcHomun::OPSkillToSelf(int in_SKID, int in_Level, int in_Par)
{
	MSG_TYPE4_FIVEDWORD* msg = (MSG_TYPE4_FIVEDWORD*)in_Par;
	int spCost = msg->data4;
	int level = msg->data5;
	if (IsMutationSkill((unsigned short)in_SKID))
	{
		CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)in_SKID);
		if (info == NULL)
		{
			SkillUseAck((unsigned short)in_SKID, 0, false, USESKILL_FAIL);
			return;
		}
		std::pair<bool, int> cond = info->IsSpellConditionGratify2nd(this, this, level, spCost);
		if (!cond.first)
		{
			SkillUseAck((unsigned short)in_SKID, 0, false, (unsigned char)cond.second);
			return;
		}
	}
	CPC* owner = GetOwner();
	if (owner == NULL)
		return;
	int ok = 0;
	switch (in_SKID)
	{
	case SKID_HLIF_HEAL:
		ok = SK_LIF_Heal(owner, *msg);
		break;
	case SKID_HLIF_AVOID:
		ok = SK_LIF_Avoid(owner, msg);
		break;
	case SKID_HLIF_CHANGE:
		ok = SK_LIF_Change(owner, msg);
		break;
	case SKID_HAMI_CASTLE:
		ok = SK_AMI_Castle(owner);
		break;
	case SKID_HAMI_DEFENCE:
		ok = SK_AMI_Defence(owner, msg);
		break;
	case SKID_HAMI_BLOODLUST:
		ok = SK_AMI_BloodLust(owner, msg);
		break;
	case SKID_HFLI_FLEET:
		ok = SK_FLI_Fleet(owner, msg);
		break;
	case SKID_HFLI_SPEED:
		ok = SK_FLI_Speed(msg);
		break;
	case SKID_HVAN_CHAOTIC:
		ok = SK_VAN_Chaotic(owner, msg);
		break;
	case SKID_HVAN_EXPLOSION:
		ok = SK_VAN_Explosion(owner, msg);
		break;
	case SKID_MH_OVERED_BOOST:
		if (MH_OVERED_BOOST(owner, level) == SKILL_RETURN_SUCCESS)
			ok = 1;
		break;
	case SKID_MH_LIGHT_OF_REGENE:
		if (MH_LIGHT_OF_REGENE(owner, level) == SKILL_RETURN_SUCCESS)
			ok = 1;
		break;
	case SKID_MH_STYLE_CHANGE:
		if (MH_STYLE_CHANGE() == SKILL_RETURN_SUCCESS)
			ok = 1;
		break;
	case SKID_MH_SILVERVEIN_RUSH:
		if (MH_SILVERVEIN_RUSH(level) == SKILL_RETURN_SUCCESS)
			ok = 1;
		break;
	case SKID_MH_MIDNIGHT_FRENZY:
		if (MH_MIDNIGHT_FRENZY(level) == SKILL_RETURN_SUCCESS)
			ok = 1;
		break;
	case SKID_MH_GOLDENE_FERSE:
		if (MH_GOLDENE_FERSE(level) == SKILL_RETURN_SUCCESS)
			ok = 1;
		break;
	case SKID_MH_STEINWAND:
		if (MH_STEINWAND(level) == SKILL_RETURN_SUCCESS)
			ok = 1;
		break;
	case SKID_MH_ANGRIFFS_MODUS:
		if (MH_ANGRIFFS_MODUS(level) == SKILL_RETURN_SUCCESS)
			ok = 1;
		break;
	case SKID_MH_MAGMA_FLOW:
		if (MH_MAGMA_FLOW(level) == SKILL_RETURN_SUCCESS)
			ok = 1;
		break;
	case SKID_MH_GRANITIC_ARMOR:
		if (MH_GRANITIC_ARMOR(level) == SKILL_RETURN_SUCCESS)
			ok = 1;
		break;
	case SKID_MH_PYROCLASTIC:
		if (MH_PYROCLASTIC(level) == SKILL_RETURN_SUCCESS)
			ok = 1;
		break;
	case SKID_MH_CBC:
		if (MH_CBC(level) == SKILL_RETURN_SUCCESS)
			ok = 1;
		break;
	case SKID_MH_EQC:
		if (MH_EQC(level) == SKILL_RETURN_SUCCESS)
			ok = 1;
		break;
	default:
		return;
	}
	if (!ok)
		return;
	UpdateParameterValue(VAR_SP, -spCost);
	if (in_SKID != SKID_HLIF_HEAL)
		NotifyUseSkill((unsigned short)in_SKID, in_Level, m_characterInfo.accountID, level, true);
	BeginSkillPostDelay((unsigned short)in_SKID, level);
}

// OFFSET: 0x0058C158
// FUNCTION: fn_08375
void CNpcHomun::ATKSkillToChar(int in_SKID, int in_Level, int in_TargetAID)
{
	const int msgSP = (int)((MSG_TYPE4_FIVEDWORD*)in_TargetAID)->data4;
	const int msgLevel = (int)((MSG_TYPE4_FIVEDWORD*)in_TargetAID)->data5;
	SKILLATTACK_MSG a;
	a.SKID = (unsigned short)in_SKID;
	a.targetAID = in_Level;
	a.actionType = ACTION_SKILL;
	a.m_HitCount = (short)((MSG_TYPE4_FIVEDWORD*)in_TargetAID)->data3;
	a.m_SKLevel = (short)msgLevel;
	a.skLevel = (short)msgLevel;
	a.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
	a.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
	CCharacter* target = InstanceCCharacterMgr()->FindCharacter(in_Level, 4);
	if (target == NULL)
		return;
	if (IsMutationSkill((unsigned short)in_SKID))
	{
		CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)in_SKID);
		std::pair<bool, int> cond(false, USESKILL_FAIL);
		if (info != NULL)
			cond = info->IsSpellConditionGratify2nd(this, target, msgLevel, msgSP);
		if (!cond.first)
		{
			SkillUseAck((unsigned short)in_SKID, 0, false, (unsigned char)cond.second);
			return;
		}
	}
	SKILL_RETURN ret = SKILL_RETURN_SUCCESS;
	switch (in_SKID)
	{
	case SKID_MH_NEEDLE_OF_PARALYZE:
		ret = MH_NEEDLE_OF_PARALYZE(target, a);
		break;
	case SKID_MH_ERASER_CUTTER:
		ret = MH_ERASER_CUTTER(target, a);
		break;
	case SKID_MH_SONIC_CLAW:
		ret = MH_SONIC_CLAW(target, a);
		break;
	case SKID_MH_STAHL_HORN:
		ret = MH_STAHL_HORN(target, a);
		break;
	case SKID_MH_HEILIGE_STANGE:
		ret = MH_HEILIGE_STANGE(target, a);
		break;
	case SKID_MH_TINDER_BREAKER:
		ret = MH_TINDER_BREAKER(target, a);
		break;
	case SKID_HFLI_SBR44:
	{
		CCharacter* c = InstanceCCharacterMgr()->FastFindCharacter(in_Level);
		if (c != NULL)
		{
			a.par1 = (__int64)((float)((MSG_TYPE4_FIVEDWORD*)in_TargetAID)->data1 * m_relation);
			a.par1 -= GetModifiedTargetTotalDEF(c);
			if (a.par1 < 1)
				a.par1 = 1;
			a.msgtype = 1;
			SkillAttack(&a, 100, 100, false);
			m_relation = 2.0f;
		}
		break;
	}
	case SKID_HVAN_CAPRICE:
		a.SKID = (unsigned short)((MSG_TYPE4_FIVEDWORD*)in_TargetAID)->data1;
		SkillAttack(&a, 100, 100, false);
		break;
	case SKID_HFLI_MOON:
		a.m_Flag = 1;
		SkillAttack(&a, ((MSG_TYPE4_FIVEDWORD*)in_TargetAID)->data1, ((MSG_TYPE4_FIVEDWORD*)in_TargetAID)->data2, false);
		break;
	default:
		SkillAttack(&a, ((MSG_TYPE4_FIVEDWORD*)in_TargetAID)->data1, ((MSG_TYPE4_FIVEDWORD*)in_TargetAID)->data2, false);
		break;
	}
	if (ret != SKILL_RETURN_SUCCESS)
		return;
	UpdateParameterValue(VAR_SP, -msgSP);
	BeginSkillPostDelay((unsigned short)in_SKID, msgLevel);
}

// OFFSET: 0x0058EE4B
// FUNCTION: fn_08465
int CNpcHomun::SK_LIF_Heal(CPC* in_cpOwner, const MSG_TYPE4_FIVEDWORD& in_Msg)
{
	if (in_cpOwner->ConsumeItem(0x221, 1, NULL, 0)) {
		int heal = (GetIntValue() + m_characterInfo.clevel) / 3 * in_Msg.data1;
		heal += g_skillTypeInfoMgr.SendMsg(NULL, SKID_HLIF_BRAIN, SM_GETINFO_SKILL2, GetSKLevel(0x1f43), 0, 0, MSGpar::CVar()) * heal / 100;
		in_cpOwner->UpdateParameterValue(VAR_HP, heal);
		NotifyUseSkill(SKID_HLIF_HEAL, in_cpOwner->GetAccountID(), GetAccountID(), heal, true);
		return 1;
	}
	SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(in_cpOwner, SKID_HLIF_HEAL, 0x221, 1);
	return 0;
}

// OFFSET: 0x0058EDA6
// FUNCTION: fn_08463
int CNpcHomun::SK_LIF_Avoid(CPC* in_cpOwner, MSG_TYPE4_FIVEDWORD* in_pMsg)
{
	in_cpOwner->SetEffective(EFST_HLIF_AVOID, in_pMsg->data2, in_pMsg->data1, 0, 0, 1);
	SetEffective(EFST_HLIF_AVOID, in_pMsg->data2, in_pMsg->data1, 0, 0, 0);
	return 1;
}

// OFFSET: 0x0058EDF2
// FUNCTION: fn_08464
int CNpcHomun::SK_LIF_Change(CPC* in_cpOwner, MSG_TYPE4_FIVEDWORD* in_pMsg)
{
	OnChangeStatusAmount(SKID_HLIF_CHANGE, VAR_VIT, in_pMsg->data3, in_pMsg->data1);
	OnChangeStatusAmount(SKID_HLIF_CHANGE, VAR_INT, in_pMsg->data3, in_pMsg->data2);
	SetEffective(EFST_HLIF_CHANGE, in_pMsg->data3, 1, 0, 0, 0);
	return 1;
}

// OFFSET: 0x0058EC28
// FUNCTION: fn_08459
int CNpcHomun::SK_AMI_Castle(CPC* in_cpOwner)
{
	int xPos;
	int yPos;
	const unsigned long targetAID = in_cpOwner->OnMsg(NULL, NULL, CM_GET_ENEMYAID, 0, 0, 0 , MSGpar::CVar());
	CCharacter* CH = InstanceCCharacterMgr()->FastFindCharacter(targetAID);
	if (CH != NULL && CH->GetType() == NPC_MOB_TYPE) {
		((CNPC*)CH)->SetEnemyAID(m_characterInfo.accountID);
	}
	in_cpOwner->GetParameterValue(VAR_CURXPOS, xPos);
	in_cpOwner->GetParameterValue(VAR_CURYPOS, yPos);
	in_cpOwner->OnMsg(this, in_cpOwner, CM_MOVE_STOP, m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, 1 , MSGpar::CVar());
	OnMoveStop(xPos, yPos, 1, false);
	return 1;
}

// OFFSET: 0x0058ECC3
// FUNCTION: fn_08460
int CNpcHomun::SK_AMI_Defence(CPC* in_cpOwner, MSG_TYPE4_FIVEDWORD* in_pMsg)
{
	__int64 tmpMsg[3];
	tmpMsg[0] = 0x2e;
	tmpMsg[1] = in_pMsg->data1;
	tmpMsg[2] = in_pMsg->data2;
	in_cpOwner->OnMsg(NULL, NULL, CM_CHANGE_STATUSPARM, 0x1f46, (int)tmpMsg, 0, MSGpar::CVar());  // the owner gets the message, the homunculus its own amount
	OnChangeStatusAmount(SKID_HAMI_DEFENCE, VAR_PLUSDEFPOWER, in_pMsg->data2, in_pMsg->data1);
	return 1;
}

// OFFSET: 0x0058EBE9
// FUNCTION: fn_08458
int CNpcHomun::SK_AMI_BloodLust(CPC* in_cpOwner, MSG_TYPE4_FIVEDWORD* in_pMsg)
{
	SetATKPercentInfo(0x1f48, in_pMsg->data3, in_pMsg->data1);
	SetEffective(EFST_HAMI_BLOODLUST, in_pMsg->data3, in_pMsg->data2, 0, 0, 0);
	return 1;
}

// OFFSET: 0x0058ED3E
// FUNCTION: fn_08461
int CNpcHomun::SK_FLI_Fleet(CPC* in_cpOwner, MSG_TYPE4_FIVEDWORD* in_pMsg)
{
	SetEffective(EFST_HFLI_FLEET, in_pMsg->data3, in_pMsg->data1, 0, 0, 0);
	SetATKPercentInfo(0x1f4a, in_pMsg->data3, in_pMsg->data2);
	return 1;
}

// OFFSET: 0x0058ED7F
// FUNCTION: fn_08462
int CNpcHomun::SK_FLI_Speed(MSG_TYPE4_FIVEDWORD* in_pMsg)
{
	SetEffective(EFST_HFLI_SPEED, in_pMsg->data2, in_pMsg->data1, 0, 0, 0);
	return 1;
}

// OFFSET: 0x0058EF17
// FUNCTION: fn_08466
int CNpcHomun::SK_VAN_Chaotic(CPC* in_cpOwner, MSG_TYPE4_FIVEDWORD* in_pMsg)
{
	const int selfRate = (int)in_pMsg->data2;
	const int ownerRate = (int)in_pMsg->data3 + selfRate;
	const short rate = (short)(GetServerRandom(0, 20000) % 100);
	int AID;
	if (rate < selfRate) {
		AID = m_characterInfo.accountID;
	} else if (rate < ownerRate) {
		AID = in_cpOwner->GetAccountID();
	} else {
		AID = m_characterInfo.accountID;
		CCharacter* ch = InstanceCCharacterMgr()->FastFindCharacter(in_cpOwner->OnMsg(NULL, NULL, CM_GET_ENEMYAID, 0, 0, 0, MSGpar::CVar()));
		if (ch != NULL && m_npcUpdater.IsMyArea(ch, 0x12))
			AID = ch->GetAccountID();
	}
	m_npcSkill.OnUseSkill(0x1c, in_pMsg->data1, AID, 0, 0);
	return 1;
}

// OFFSET: 0x0058EFBC
// FUNCTION: fn_08467
int CNpcHomun::SK_VAN_Explosion(CPC* in_cpOwner, MSG_TYPE4_FIVEDWORD* in_pMsg)
{
	const int targetAID = in_pMsg->data1;
	const int level = in_pMsg->data5;
	int damage = GetMaxHP() * in_pMsg->data2 / 100;
	MSG_TYPE2_THREEDWORD info(0x1f50, level, 0);
	SplashAttack(damage, (short)m_pathInfo.m_moveInfo.xPos, (short)m_pathInfo.m_moveInfo.yPos, 0, targetAID, targetAID, 0, &info, 0, 1);
	m_relation = 2.0f;
	COMMAND_QUEUE cmd;
	cmd.commandID = ATTACKED_IN;
	cmd.executionTime = timeGetTime() + 0x5dc;
	cmd.sender = GetAccountID();
	cmd.par1 = damage;
	InsertCommand(&cmd);
	return 1;
}

// FOLDED: fn_07446
bool CNpcHomun::GetInvincibleTimeInfo(int in_SKID)
{
	std::map<unsigned long, unsigned long>& info = m_invincibleInfo;
	std::map<unsigned long, unsigned long>::iterator it = info.find(in_SKID);
	if (it == info.end())
		return 0;
	if (it->second < timeGetTime())
	{
		info.erase(it);
		return 0;
	}
	return 1;
}

// OFFSET: 0x0058D05D
// FUNCTION: fn_08402
short CNpcHomun::GetJobType()
{
	short job = m_characterInfo.job;
	if (IsMutationType())
		return job;
	if (job < 0x1779)
		return (job - 0x1771) % 4 + 0x1771;
	return (job - 0x1779) % 4 + 0x1779;
	if (job < 0x1779)
		return (job - 0x1771) % 4 + 0x1771;
	return (job - 0x1779) % 4 + 0x1779;
}

// OFFSET: 0x0058E1C8
// FUNCTION: fn_08444
void CNpcHomun::NotifyStatusAmount(unsigned short in_Type, int in_Amount)
{
	if (ApplyStatusAmount(in_Type, in_Amount) == true)
		SendProperty();
}

// OFFSET: 0x0058C561
// FUNCTION: fn_08380
bool CNpcHomun::ApplyStatusAmount(unsigned short in_Type, int& in_Amount)
{
	switch (in_Type)
	{
	case 0xd:
		m_characterInfo.StrAmount += (short)in_Amount;
		break;
	case 0xe:
		m_characterInfo.AgiAmount += (short)in_Amount;
		break;
	case 0xf:
		m_characterInfo.VitAmount += (short)in_Amount;
		break;
	case 0x10:
		m_characterInfo.IntAmount += (short)in_Amount;
		break;
	case 0x11:
		m_characterInfo.DexAmount += (short)in_Amount;
		break;
	case 0x12:
		m_characterInfo.LukAmount += (short)in_Amount;
		break;
	case 0x2e:
		m_EXTInfo.DEF += (short)in_Amount;
		break;
	default:
		return CNPC::ApplyStatusAmount(in_Type, in_Amount);
	}
	UpdateStatusATKpower();
	return true;
}

// OFFSET: 0x0058D0CE
// FUNCTION: fn_08404
int CNpcHomun::GetMagicAttPower()
{
	return GetServerRandom(m_MATK.minimum, m_MATK.maximum);
}

// OFFSET: 0x0058CCBC
// FUNCTION: fn_08394
int CNpcHomun::GetDefencePoint()
{
	if (GetEffective(EFST_NOACTION, 0) == 4)
		return 0x5a;
	const int level = m_characterInfo.clevel;
	const int vit = GetVitValue();
	int myDEF = (int)(level * 0.5 + vit) + m_EXTInfo.DEF;
	myDEF += g_skillTypeInfoMgr.SendMsg(NULL, SKID_HAMI_SKIN, SM_GETINFO_SKILL2, GetSKLevel(0x1f47), 0, 0, MSGpar::CVar());
	myDEF = myDEF * (m_characterInfo.DEFPercent / 100);
	if (m_characterPInfo.bodyState == BODYSTATE_STONECURSE || m_characterPInfo.bodyState == BODYSTATE_FREEZING)
		myDEF = myDEF * 50 / 100;
	if (GetEffective(EFST_NOEQUIPSHIELD, 0) != 0)
		myDEF += myDEF * -15 / 100;
	double def = myDEF * (m_fvarm_Item_DEF_INC_Percent() / 100.0) + (m_fvars_Item_DEF_INC_Amount() + myDEF);
	return (int)(int)(def - myDEF * (m_fvarm_Item_DEF_DEC_Percent() / 100.0));
}

// OFFSET: 0x0058D398
// FUNCTION: fn_08417
int CNpcHomun::GetStatusDef()
{
	const int agi = GetAgiValue();
	const int def = (int)(GetVitValue() + agi * 0.5);
	return (int)(m_fvarm_Status_DEF_INC_Percent() / 100.0 * def + (m_fvars_Status_DEF_INC_Amount() + def));
}

// OFFSET: 0x0058D407
// FUNCTION: fn_08418
int CNpcHomun::GetStatusMagicDef()
{
	int vit = GetVitValue();
	return (int)((GetIntValue() + vit) * 0.5);
}

// OFFSET: 0x0058CF62
// FUNCTION: fn_08399
int CNpcHomun::GetItemMagicDef()
{
	const int level = m_characterInfo.clevel;
	const int vit = GetVitValue();
	m_characterInfo.mdef = (int)(GetIntValue() * 0.5 + (level + vit) * 0.25);
	if (m_characterPInfo.bodyState == BODYSTATE_STONECURSE || m_characterPInfo.bodyState == BODYSTATE_FREEZING)
		return m_characterInfo.mdef * 0x7d / 100;
	if (GetEffective(EFST_NOACTION, 0) == 4)
		return m_characterInfo.mdef * 2;
	return m_characterInfo.mdef * m_characterInfo.MDEFPercent / 100;
}

// OFFSET: 0x0058D215
// FUNCTION: fn_08409
int CNpcHomun::GetOwnerCategoryThirdJob()
{
	CPC* owner = GetOwner();
	if (owner == NULL)
		return 0;
	return owner->GetCategoryThirdJob();
}
// OFFSET: 0x0058D911
// FUNCTION: fn_08431
bool CNpcHomun::IsMutationType()  // 0x58d911
{
	if (0x17a0 > m_characterInfo.job)
		return false;
	if (m_characterInfo.job > 0x17a4)
		return false;
	return true;
}

// OFFSET: 0x0058D95A
// FUNCTION: fn_08433
bool CNpcHomun::IsReadyMutationHomun()
{
	if (IsMutationType())
		return false;
	if (!IsEvolutionType())
		return false;
	if (m_characterInfo.clevel < 99)
		return false;
	return true;
}

// OFFSET: 0x0058C7CD
// FUNCTION: fn_08383
void CNpcHomun::CompleteMutationHomun(const int in_OldJob, const HOMUN_DBINFO* in_pInfo,
	const std::map<unsigned short, HO_SKINFO>& in_Skill)
{
	SetCharInfo(const_cast<HOMUN_DBINFO*>(in_pInfo));
	LoadSkill(in_Skill);
	if (GetOwner() != NULL)
		SetSpeed(GetOwner()->GetSpeed());
	ResetModifiedState(17);
	g_skillTypeInfoMgr.AddSkill_Homun(this, in_pInfo->job);
	HO_SKINFO SKInfo;
	SKInfo.level = in_OldJob;
	SKInfo.type = 0;
	AddSkill(SKID_MUTATION_BASEJOB, &SKInfo, true, 0);
	HOMUN_DBINFO info;
	UpdateHomunDBInfo(&info);
	CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CHomunLogDB"));
	CHomunLogDB* homunLogDB = static_cast<CHomunLogDB*>(logWork.get());
	if (homunLogDB != NULL)
	{
		homunLogDB->SetHomunLog(this, &info, 3);
		CAdvancedDBLogMgr::GetObj()->Request(logWork);
	}
	NotifyAllSKInfo();
}

// OFFSET: 0x0058CC46
// FUNCTION: fn_08392
short CNpcHomun::GetCategoryEvolutionJobType()
{
	if (IsMutationType())
	{
		std::map<unsigned short, HO_SKINFO>::const_iterator it = m_skill.find(0x1f51);
		if (it != m_skill.end())
			return 0x1779 + (it->second.level - 0x1779) % 4;
	}
	return GetJobType();
}

// OFFSET: 0x0058CC2A
// FUNCTION: fn_08391
short CNpcHomun::GetCategoryBirthJobType()
{
	return 0x1771 + (GetCategoryEvolutionJobType() - 0x1771) % 4;
}

// OFFSET: 0x0058CEF7
// FUNCTION: fn_08398
int CNpcHomun::GetItemAttPower()
{
	if (GetEffective(EFST_HLIF_CHANGE, 0) != 0)
	{
		return GetServerRandom(GetMagicItemPowerMin(), GetMagicItemPowerMax());
	}
	int atkMax = m_characterInfo.atk2;
	int atkMin = m_characterInfo.atk1;
	if (GetEffective(EFST_MAXIMIZE, 0) == 0)
		atkMax = GetServerRandom(atkMin, atkMax);
	return atkMax + m_charBuff2.GetParameterValue(VAR_ATTPOWER);
}

// OFFSET: 0x0058D381
// FUNCTION: fn_08416
int CNpcHomun::GetStatusAttPower()
{
	return (GetStrValue() + m_characterInfo.clevel) * 3;
}

// ICF twins: the base linker folded these into CNpcMercenary's identical bodies (kept in NPCMercenaryV2.obj).
// OFFSET: 0x005688D3
// FUNCTION: fn_07469
void CNpcHomun::SetInvincibleTimeInfo(unsigned long in_Time, int in_SKID)
{
	std::map<unsigned long, unsigned long>& info = m_invincibleInfo;
	info[in_SKID] = timeGetTime() + in_Time;
}

// OFFSET: 0x00574A72
// FUNCTION: fn_07799
void CNpcHomun::StartUseSkill()
{
	m_npcSkill.StartUseSkill();
	m_npcSkill.m_emoticon = -1;
	m_npcSkill.m_aiType = -1;
}

// ICF twins kept in other units (NPCMercenaryV2.obj: GetCRI_Client, Send; NPC.obj: GetDexValue; NpcMob.obj:
// SetBodyStateTimeInfo; NpcPet.obj: GetFullnessGrade): same bodies as the kept copies.
// OFFSET: 0x005749BC
// FUNCTION: fn_07796
void CNpcHomun::Send(const int len, char* buf)
{
	CPC* owner = GetOwner();
	if (owner != NULL)
		InstanceCCharacterMgr()->SendMsg(NULL, owner, CM_SEND_PACKET, len, (int)buf, 0, MSGpar::CVar());
}

// FOLDED: fn_06748
short CNpcHomun::GetDexValue()
{
	return m_characterInfo.DexAmount + m_characterInfo.Dex;
}

// OFFSET: 0x005687A2
// FUNCTION: fn_07465
void CNpcHomun::SetBodyStateTimeInfo(unsigned long in_Par1, unsigned long in_Par2, int in_Par3)
{
	if (m_BodyStateTime[1] == 9999 && m_characterPInfo.bodyState == in_Par3 && in_Par2 != 0)
		return;
	if (in_Par2 == 0)
	{
		m_BodyStateTime[0] = 0;
		m_BodyStateTime[1] = 0;
		m_BodyStateTime[2] = 0;
		SetBodyState((short)in_Par3);
		if (in_Par3 == 0)
			SetCurrentFSMState(0);
	}
	else
	{
		m_BodyStateTime[0] = timeGetTime() + in_Par1;
		m_BodyStateTime[1] = in_Par2 == 9999 ? in_Par2 : timeGetTime() + in_Par2;
		m_BodyStateValue = in_Par3;
	}
}

// FOLDED: fn_07729
short CNpcHomun::GetCRI_Client()
{
	return m_characterInfo.Luk / 3 + 1;
}

// OFFSET: 0x0054B874
// FUNCTION: fn_07049
int CNpcHomun::GetFullnessGrade(int in_Fullness)
{
	if (in_Fullness <= 10)
		return 0;
	if (in_Fullness <= 25)
		return 1;
	if (in_Fullness <= 75)
		return 2;
	return in_Fullness > 90 ? 4 : 3;
}

