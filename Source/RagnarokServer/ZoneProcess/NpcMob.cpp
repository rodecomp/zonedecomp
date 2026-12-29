// CNpcMob: a monster. It reacts to the messages of other characters (the stat changes, blessings, curses), keeps the
// boss monsters' regeneration time and the players who watch them, and leaves the tomb of an MVP.
#include "AegisChanges.h"
#include "GameNames.h"
#include <winsock2.h>
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <algorithm>
#include <list>
#include <map>
#include <new>
#include <set>
#include <string>
#include "NpcMob.h"
#include "CharacterMgr.h"
#define g_characterMgr (*CCharacterMgr::GetObj())
#include "CStaticNPCAIDGenerator.h"
#include "FSMMgr.h"
#include "MapRes.h"
#include "MapResScheduler.h"
#include "MobTombInfo.h"
#include "NpcMgr.h"
#include "NpcObj.h"
#include "NpcSvr.h"
#include "PACKET_NZ_NEWNPC.h"
#include "stMobTombInfo.h"
#include "ZoneEnums.h"

int GetServerRandom(int in_Min, int in_Max);

// CMapRes::m_MobTombList (+0x75c)
#define MobTombList(in_cpMapRes) (static_cast<CMapRes*>(in_cpMapRes)->m_MobTombList)

// OFFSET: 0x0056885A
// FUNCTION: fn_07467
inline void NpcSvrNpcInfo::SetDefault()
{
	zone.clear();
	name.clear();
	type = 0;
	x = 0;
	y = 0;
	dx = 0;
	dy = 0;
	direction = 0;
	sprite = 0x20;
	w = 0;
	h = 0;
	regenMin = 1000;
	regenMax = 4000;
	regenType = 0;
	npcType = 0;
}

// OFFSET: 0x00567BEB
// FUNCTION: fn_07442
void CMapRes::AddMobTombInfo(unsigned long in_AID, short in_Hour, short in_Min, const std::string& in_PCName,
	const std::string& in_MobName)
{
	MobTombList(this).insert(std::make_pair(in_AID, stMobTombInfo(in_Hour, in_Min, in_PCName, in_MobName)));
}

// the account ID of a script NPC while its NPC is made: given back unless the NPC is kept
class CStaticNPCAID
{
public:
	// INLINED
	CStaticNPCAID(const int in_AID) : m_aid(in_AID) {}
	// OFFSET: 0x00567568
	// FUNCTION: fn_07427
	virtual ~CStaticNPCAID() { CStaticNPCAIDGenerator::GetObj()->Free(m_aid); }
	int m_aid;
};

// OFFSET: 0x00567F67
// FUNCTION: fn_07449
void GetSystemTimeAfterTime(SYSTEMTIME& out_Time, unsigned long in_Ms)
{
	GetLocalTime(&out_Time);
	FILETIME ft;
	SystemTimeToFileTime(&out_Time, &ft);
	__int64 time = (__int64)in_Ms * 10000;
	time += (__int64)ft.dwHighDateTime << 32;
	time += ft.dwLowDateTime;
	ft.dwHighDateTime = (DWORD)(time >> 32);
	ft.dwLowDateTime = (DWORD)time;
	FileTimeToSystemTime(&ft, &out_Time);
}

static char packet[0x46];

namespace
{

// a mob's tomb: its NPC is taken away when the mob is back (or gone)
class CTask_CheckMobRespawn : public MapResScheduler::CTask
{
public:
	// OFFSET: 0x00567656
	// FUNCTION: fn_07431
	virtual bool operator()(CMapRes* in_cpMapRes)
	{
		if (m_IsRegen == 0)
			return RemoveTomb(in_cpMapRes);
		if (m_cpMob == NULL)
			return true;
		if (((CNPC*)m_cpMob)->m_currentState != DEAD_ST)
			return RemoveTomb(in_cpMapRes);
		m_Time = timeGetTime() + 10000;
		return false;
	}
	// OFFSET: 0x00567247
	// FUNCTION: fn_07419
	CTask_CheckMobRespawn(unsigned int in_MobAID, unsigned int in_NpcAID)
		: CTask(0, timeGetTime()), m_MobAID(in_MobAID), m_NpcAID(in_NpcAID)
	{
		m_StartTime = timeGetTime();
		m_IsRegen = 0;
		m_cpMob = CCharacterMgr::GetObj()->FindCharacter(m_MobAID, NPC_MOB_TYPE - 1);
		if (m_cpMob != NULL)
			m_IsRegen = ((CNPC*)m_cpMob)->m_characterInfo.IsRegen;
		if (m_IsRegen != 0)
			m_Time = m_StartTime + 10000;
		else
			m_Time = m_StartTime + 1200000;
	}
	virtual ~CTask_CheckMobRespawn() {}
private:
	// OFFSET: 0x005685DC
	// FUNCTION: fn_07462
	bool RemoveTomb(CMapRes* in_cpMapRes)
	{
		CNPC* npc = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(m_NpcAID, 5);
		if (npc != NULL)
		{
			npc->DisappearBossTomb();
			CCharacterMgr::GetObj()->RemoveCharacter(npc);
			unsigned long key = m_NpcAID;
			MobTombList(in_cpMapRes).erase(key);
			g_npcSvr.m_staticNpcMgr.Delete(m_NpcAID);
		}
		return true;
	}

	unsigned int m_MobAID;  // +0xc
	unsigned int m_NpcAID;  // +0x10
	unsigned long m_StartTime;  // +0x14
	CCharacter* m_cpMob;  // +0x18
	int m_IsRegen;  // +0x1c
};

// the tomb itself: a script NPC at the place the MVP died
class CTask_CreateMobTomb : public MapResScheduler::CTask
{
public:
	virtual ~CTask_CreateMobTomb() {}
	// OFFSET: 0x00567695
	// FUNCTION: fn_07432
	virtual bool operator()(CMapRes* in_cpMapRes)
	{
		CStaticNPCAID aid(CStaticNPCAIDGenerator::GetObj()->Alloc());
		if (aid.m_aid != 0)
		{
			CNpc* npc = g_npcSvr.m_staticNpcMgr.Add(aid.m_aid);
			if (npc != NULL)
			{
				const CScriptMobTombInfo::MobTombInfo& tomb = InstanceCScriptMobTombInfo()->GetMobTombInfo();
				NpcSvrNpcInfo info;
				info.SetDefault();
				info.type = 0x2e;
				info.zone = in_cpMapRes->m_mapName;
				info.name = tomb.NpcName;
				info.sprite = 0x235;
				info.x = m_X;
				info.y = m_Y;
				info.direction = 0;
				info.w = 0;
				info.h = 0;
				npc->SetInfo(aid.m_aid, &info);
				npc->m_OnInit = true;
				PACKET_NZ_NEWNPC pkt;
				memset(&pkt, 0, sizeof(pkt));
				pkt.NAID = aid.m_aid;
				pkt.npcType = (unsigned char)info.type;
				pkt.xPos = (short)(info.x + info.dx);
				pkt.yPos = (short)(info.y + info.dy);
				pkt.spriteType = (short)info.sprite;
				pkt.direction = 0;
				pkt.RegenMinTime = info.regenMin;
				pkt.RegenMaxTime = info.regenMax;
				pkt.RegenType = info.regenType;
				pkt.xSize = 0;
				pkt.ySize = 0;
				pkt.force = false;
				_snprintf_s(pkt.NPCName, sizeof(pkt.NPCName), _TRUNCATE, "%s", info.name.c_str());
				_snprintf_s(pkt.mapName, sizeof(pkt.mapName), _TRUNCATE, "%s", info.zone.c_str());
				if (CCharacterMgr::GetObj()->AddNPC(&pkt, 0, 0) != NULL)
				{
					g_npcSvr.AddNpcName(info.name);
					in_cpMapRes->AddMobTombInfo(aid.m_aid, m_Hour, m_Min, m_PCName, m_MobName);
					{
						std::tr1::shared_ptr<MapResScheduler::CTask> task(
							new (std::nothrow) CTask_CheckMobRespawn(m_MobAID, aid.m_aid));
						in_cpMapRes->InsertSchedule(task);
					}
					aid.m_aid = 0;
				}
				else
				{
					g_npcSvr.m_staticNpcMgr.Delete(aid.m_aid);
				}
			}
		}
		return true;
	}
	// OFFSET: 0x005672D4
	// FUNCTION: fn_07420
	CTask_CreateMobTomb(short in_X, short in_Y, short in_Hour, short in_Min, std::string in_PCName, unsigned int in_MobAID,
		std::string in_MobName)
		: CTask(1, timeGetTime()), m_X(in_X), m_Y(in_Y), m_Hour(in_Hour), m_Min(in_Min), m_MobAID(in_MobAID),
		m_PCName(in_PCName), m_MobName(in_MobName)
	{
		m_Time = timeGetTime() + 10000;
	}
private:
	short m_X;  // +0xc
	short m_Y;
	short m_Hour;
	short m_Min;
	unsigned int m_MobAID;  // +0x14
	std::string m_PCName;  // +0x18
	std::string m_MobName;  // +0x34
};
}

// OFFSET: 0x005671DF
// FUNCTION: fn_07418
CNpcMob::CNpcMob()
{
	m_SvrScriptAppID = 0;
	m_type = NPC_MOB_TYPE;
	m_bossInfo.Reset(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos);
}

// OFFSET: 0x00567506
// FUNCTION: fn_07426
CNpcMob::~CNpcMob()
{
}

// OFFSET: 0x00568084
// FUNCTION: fn_07452
void CNpcMob::InitCore()
{
	CNPC::InitCore();
	m_stateTimer.m_tick = timeGetTime() + 350;
	m_stateTimer.m_period = 350;
}

namespace
{
const unsigned long TASK_CALLED_MONSTER = 0x6b;  // name ours

// each second (0x56793c): a monster that a player's skill called leaves when that player is away, dead or on another
// map, or when its time is over
class CTask_DisapearCheck : public ActorScheduler::CTask
{
public:
	// INLINED
	CTask_DisapearCheck() : CTask(TASK_CALLED_MONSTER, timeGetTime() + 1000) { Sleep(0); }
	// INLINED
	__forceinline virtual ~CTask_DisapearCheck() { Sleep(0); }

	// OFFSET: 0x0056793C
	// FUNCTION: fn_07433
	virtual bool operator()(CActor* in_cpActor)
	{
		if (in_cpActor->GetType() == NPC_MOB_TYPE)
		{
			CNpcMob* npc = static_cast<CNpcMob*>(in_cpActor);
			if (npc->GetMyCreatorPCAID() != 0)
			{
				CCharacter* creator = CCharacterMgr::GetObj()->FindCharacter(npc->GetMyCreatorPCAID(), PC_TYPE);
				if (creator == NULL || creator->GetState() == CHARACTER_STATE_DEAD || creator->GetMapRes() != npc->GetMapRes())
				{
					CCharacterMgr::GetObj()->SendMsg(NULL, npc, CM_DISAPPEAR, 2, 0, 0, MSGpar::CVar());
					return true;
				}
			}
			const unsigned long lifeTime = npc->m_lifeTime;
			if (lifeTime != 0 && lifeTime < timeGetTime())
			{
				CCharacterMgr::GetObj()->SendMsg(NULL, npc, CM_DISAPPEAR, 2, 0, 0, MSGpar::CVar());
				return true;
			}
		}
		m_Time += 1000;
		return false;
	}
};
}

// OFFSET: 0x005688B0
// FUNCTION: fn_07468
void CNpcMob::SetMyCreatorPCAID(unsigned long in_AID, unsigned long in_LifeTime)
{
	m_creatorPCAID = in_AID;
	m_lifeTime = timeGetTime() + in_LifeTime;
}

// OFFSET: 0x00567FE5
// FUNCTION: fn_07451
void CNpcMob::Init()
{
	CNPC::Init();
	m_lifeTime = m_creatorPCAID = 0;
	InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_DisapearCheck()));
}

// OFFSET: 0x00568442
// FUNCTION: fn_07457
void CNpcMob::OnProcess()
{
	if (m_characterInfo.isValid != 0)
	{
		CheckCommandQueue();
		if (m_currentState != DEAD_ST)
		{
			m_npcUpdater.CheckMove();
			unsigned long now = timeGetTime();
			if (now > m_stateTimer.m_tick)
			{
				m_stateTimer.m_tick = m_stateTimer.m_period + now;
				m_npcUpdater.CheckState();
			}
			if (m_SvrScriptAppID != 0 || m_npcSkill.OnProcess() != 0)
			{
				if (m_neighborCache.GetListCount() > 0)
					m_npcStateUpdater.CheckInput();
			}
		}
		Process();
	}
	else if (m_currentState == DEAD_ST)
	{
		if (m_npcSkill.OnProcess() == 0)
			m_npcStateUpdater.CheckInput();
	}
	UpdateBossInfo();
}

// OFFSET: 0x0056822B
// FUNCTION: fn_07456
int CNpcMob::OnMsg(CCharacter* sender, CCharacter* receiver, unsigned long msgID, int par1, int par2, int par3 , MSGpar::CVar par4)
{
	switch (msgID)
	{
	case CM_HEAL_HP:
		OnHealHP(par1);
		break;
	case CM_DECDEF_NPC:
		OnDecreaseDef(sender, par1);
		break;
	case CM_AGI_CHANGE:
		OnChangeAGI(par1, par2, par3);
		break;
	case CM_DEX_CHANGE:
		OnChangeDEX(par1, par2, par3);
		break;
	case CM_INT_CHANGE:
		OnChangeINT(par1, par2, par3);
		break;
	case CM_LUK_CHANGE:
		OnChangeLUK(par1, par2, par3);
		break;
	case CM_STR_CHANGE:
		OnChangeSTR(par1, par2, par3);
		break;
	case CM_VIT_CHANGE:
		OnChangeVIT(par1, par2, par3);
		break;
	case CM_BLESSING_FROM_ACOLYTE:
		OnBlessingFromAcolyte(par1, par2);
		break;
	case CM_CURE_FROM_ACOLYTE:
		OnCureFromAcolyte();
		break;
	case CM_RESURRECTION:
		OnResurrection(par1);
		break;
	case CM_MAGICLOCKONED:
		m_npcStateUpdater.ProcessInput(sender, 0x1d, 0);
		m_isMagicLocked = 1;
		break;
	case CM_SETINVINCIBLE:
		SetInvincibleTimeInfo(par1, par2);
		break;
	case CM_TIME_BODYSTATE:
		SetBodyStateTimeInfo(par1, par2, par3);
		break;
	case CM_TIME_HEALTHSTATE:
		SetHealthStateTimeInfo(par1, par2, par3);
		break;
	case CM_SET_BOSS_IN_MAP:
		OnSetBossInMap();
		break;
	case CM_REQUEST_BOSSINFO:
		OnRequestBossInfo(sender);
		break;
	case CM_REQ_ADD_BOSS_PCLIST:
		OnReqAddBossPCList(sender);
		break;
	case CM_REQ_DEL_BOSS_PCLIST:
		OnReqDelBossPCList(sender);
		break;
	case CM_CREATE_MOB_TOMB:
		CreateMobTomb(par1);
		break;
	default:
		return CNPC::OnMsg(sender, receiver, msgID, par1, par2, par3 , par4);
	}
	return 0;
}

// FOLDED: fn_04167
void CNpcMob::OnHealHP(int amount)
{
	UpdateParameterValue(VAR_HP, amount);
}

// OFFSET: 0x005681A7
// FUNCTION: fn_07455
void CNpcMob::OnDecreaseDef(CCharacter* from, int amount)
{
	if (m_isSkilledFromCrucis == 0)
	{
		m_isSkilledFromCrucis = 1;
		double def = m_characterInfo.def;
		m_characterInfo.def = (short)((float)m_characterInfo.def - (float)((float)amount / 100.0 * m_characterInfo.def));
#pragma pack(push, 1)
		struct
		{
			short header;
			unsigned long aid;
			unsigned char type;
		} emotion;
#pragma pack(pop)
		emotion.header = 0xc0;
		emotion.aid = GetAccountID();
		emotion.type = 4;
		MultiCast((char*)&emotion, 7);
	}
}

// OFFSET: 0x005680A7
// FUNCTION: fn_07453
void CNpcMob::OnBlessingFromAcolyte(int a, int b)
{
	if (IsRightProperty(PROPERTY_UNDEAD) != 0 || m_characterInfo.race == RACETYPE_DEVIL)
	{
		if (m_characterInfo._class != 1)
		{
			CCharacterMgr::GetObj()->SendMsg(this, this, CM_DEX_CHANGE, -(m_characterInfo.Dex / 2), b, 0x22, MSGpar::CVar());
			CCharacterMgr::GetObj()->SendMsg(this, this, CM_INT_CHANGE, -(m_characterInfo.Int / 2), b, 0x22, MSGpar::CVar());
			CCharacterMgr::GetObj()->SendMsg(this, this, CM_STR_CHANGE, -(m_characterInfo.Str / 2), b, 0x22, MSGpar::CVar());
		}
	}
	else
	{
		CCharacterMgr::GetObj()->SendMsg(this, this, CM_DEX_CHANGE, a, b, 0x22, MSGpar::CVar());
		CCharacterMgr::GetObj()->SendMsg(this, this, CM_INT_CHANGE, a, b, 0x22, MSGpar::CVar());
		CCharacterMgr::GetObj()->SendMsg(this, this, CM_STR_CHANGE, a, b, 0x22, MSGpar::CVar());
	}
}

// OFFSET: 0x00568179
// FUNCTION: fn_07454
void CNpcMob::OnCureFromAcolyte()
{
	int state = GetHealthState();
	if ((state & 4) || (state & 8) || (state & 0x10))
		SetHealthState(HEALTHSTATE_NORMAL);
	ResetEffective(EFST_BITESCAR, 0);
}

// FOLDED: fn_07469
void CNpcMob::SetInvincibleTimeInfo(unsigned long time, int skill)
{
	std::map<unsigned long, unsigned long>& info = m_invincibleInfo;
	info[skill] = timeGetTime() + time;
}

// OFFSET: 0x00567EF7
// FUNCTION: fn_07446
bool CNpcMob::GetInvincibleTimeInfo(int skill)
{
	std::map<unsigned long, unsigned long>::iterator it = m_invincibleInfo.find(skill);
	if (it == m_invincibleInfo.end())
		return 0;
	if (it->second < timeGetTime())
	{
		m_invincibleInfo.erase(it);
		return 0;
	}
	return 1;
}

// FOLDED: fn_07465
void CNpcMob::SetBodyStateTimeInfo(unsigned long restore, unsigned long duration, int state)
{
	if (m_BodyStateTime[1] == 9999 && m_characterPInfo.bodyState == state && duration != 0)
		return;
	if (duration == 0)
	{
		m_BodyStateTime[0] = 0;
		m_BodyStateTime[1] = 0;
		m_BodyStateTime[2] = 0;
		SetBodyState((short)state);
		if (state == 0)
			SetCurrentFSMState(0);
	}
	else
	{
		m_BodyStateTime[0] = timeGetTime() + restore;
		m_BodyStateTime[1] = duration == 9999 ? duration : timeGetTime() + duration;
		m_BodyStateValue = state;
	}
}

// OFFSET: 0x00567C5F
// FUNCTION: fn_07443
int CNpcMob::ChkGndSkillDurability()
{
	return 0 < m_npcSkill.m_sanctuaryCnt;
}

// OFFSET: 0x005685B5
// FUNCTION: fn_07461
void CNpcMob::OnSetBossInMap()
{
	m_bossInfo.lastNotifyTime = 0;
	m_bossInfo.lastNotifyPositionX = m_pathInfo.m_moveInfo.xPos;
	m_bossInfo.isBossInMap = true;
	m_bossInfo.lastNotifyPositionY = m_pathInfo.m_moveInfo.yPos;
}

// OFFSET: 0x00568904
// FUNCTION: fn_07470
void CNpcMob::UpdateBossInfo()
{
	if (m_bossInfo.isBossInMap == false)
		return;
	if (m_bossInfo.pcList.size() == 0)
		return;
	if (m_currentState != DEAD_ST && m_characterInfo.isValid != 0 && m_pathInfo.m_moveInfo.state != 5)
	{
		if (m_bossInfo.isDead == true)
		{
			m_bossInfo.isDead = false;
		}
		else if (abs(m_pathInfo.m_moveInfo.xPos - m_bossInfo.lastNotifyPositionX) <= 10
			&& abs(m_pathInfo.m_moveInfo.yPos - m_bossInfo.lastNotifyPositionY) <= 10
			&& timeGetTime() - m_bossInfo.lastNotifyTime < 30000)
		{
			return;
		}
		m_bossInfo.lastNotifyPositionX = m_pathInfo.m_moveInfo.xPos;
		m_bossInfo.lastNotifyPositionY = m_pathInfo.m_moveInfo.yPos;
		m_bossInfo.lastNotifyTime = timeGetTime();
	}
	else
	{
		if (m_bossInfo.isDead == true)
			return;
		m_bossInfo.isDead = true;
	}
	char* info = GetBossInfo(false);
	if (info == NULL)
		return;
	std::list<int>::iterator iter = m_bossInfo.pcList.begin();
	while (iter != m_bossInfo.pcList.end())
	{
		CCharacter* pc = CCharacterMgr::GetObj()->FindCharacter(*iter, 0);
		if (pc == NULL)
		{
			m_bossInfo.pcList.erase(iter);
		}
		else
		{
			CCharacterMgr::GetObj()->SendMsg(this, pc, CM_NOTIFY_BOSSINFO, (int)info, 0, 0, MSGpar::CVar());
			++iter;
		}
	}
}

// OFFSET: 0x00568589
// FUNCTION: fn_07460
void CNpcMob::OnRequestBossInfo(CCharacter* requester)
{
	char* info = GetBossInfo(true);
	CCharacterMgr::GetObj()->SendMsg(this, requester, CM_NOTIFY_BOSSINFO, (int)info, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x005684F4
// FUNCTION: fn_07458
void CNpcMob::OnReqAddBossPCList(CCharacter* pc)
{
	if (pc == NULL || pc->GetType() != PC_TYPE)
		return;
	int aid = pc->GetAccountID();
	for (std::list<int>::iterator iter = m_bossInfo.pcList.begin(); iter != m_bossInfo.pcList.end(); ++iter)
	{
		if (aid == *iter)
			return;
	}
	m_bossInfo.pcList.push_back(aid);
}

// OFFSET: 0x0056853E
// FUNCTION: fn_07459
void CNpcMob::OnReqDelBossPCList(CCharacter* pc)
{
	if (pc == NULL || pc->GetType() != PC_TYPE)
		return;
	int aid = pc->GetAccountID();
	for (std::list<int>::iterator iter = m_bossInfo.pcList.begin(); iter != m_bossInfo.pcList.end(); ++iter)
	{
		if (aid == *iter)
		{
			m_bossInfo.pcList.erase(iter);
			return;
		}
	}
}

// OFFSET: 0x00567D74
// FUNCTION: fn_07445
char* CNpcMob::GetBossInfo(bool isAlive)
{
	memset(packet, 0, sizeof(packet));
	if (m_currentState != DEAD_ST && m_characterInfo.isValid != 0 && m_pathInfo.m_moveInfo.state != 5)
	{
		*(short*)packet = 0x293;
		packet[2] = isAlive == true ? 2 : 1;
		strcpy(packet + 0x13, m_characterInfo.accountName);
		*(int*)(packet + 3) = m_pathInfo.m_moveInfo.xPos;
		*(int*)(packet + 7) = m_pathInfo.m_moveInfo.yPos;
		return packet;
	}
	*(short*)packet = 0x293;
	packet[2] = 3;
	strcpy(packet + 0x13, m_characterInfo.accountName);
	FILETIME regen;
	SystemTimeToFileTime(&m_bossInfo.regenSystemTime, &regen);
	SYSTEMTIME now;
	GetLocalTime(&now);
	FILETIME nowFile;
	SystemTimeToFileTime(&now, &nowFile);
	__int64 ms = ((((__int64)regen.dwHighDateTime << 32) + regen.dwLowDateTime)
		- (((__int64)nowFile.dwHighDateTime << 32) + nowFile.dwLowDateTime)) / 10000;
	if (ms <= 90000)
	{
		*(short*)(packet + 0xb) = 0;
		*(short*)(packet + 0xd) = 1;
	}
	else
	{
		__int64 sec = ms / 1000;
		*(short*)(packet + 0xb) = (short)(sec / 3600);
		*(short*)(packet + 0xd) = (short)((sec % 3600) / 60);
		if (0 == *(short*)(packet + 0xd) && 0 == *(short*)(packet + 0xb))
			*(short*)(packet + 0xd) = 1;
	}
	*(short*)(packet + 0xf) = m_bossInfo.regenSystemTime.wHour;
	*(short*)(packet + 0x11) = m_bossInfo.regenSystemTime.wMinute;
	return packet;
}

// OFFSET: 0x00568827
// FUNCTION: fn_07466
void CNpcMob::SetBossRegenTime(unsigned long term)
{
	GetSystemTimeAfterTime(m_bossInfo.regenSystemTime, term);
	m_bossInfo.regenTime = timeGetTime() + term;
	m_bossInfo.regenTerm = term;
}

// OFFSET: 0x0056863A
// FUNCTION: fn_07463
void CNpcMob::Reset()
{
	if (m_bossInfo.isBossInMap == true)
		SetBossRegenTime(GetServerRandom(m_characterInfo.RegenMinTime, m_characterInfo.RegenMinTime + m_characterInfo.RegenMaxTime));
	CNPC::Reset();
	if (m_SvrScriptAppID != 0)
	{
		m_npcType = GetType() == 10 ? 0x29 : 0x27;
		m_npcStateUpdater.SetFSM(g_fsmMgr.GetFSM(m_npcType));
	}
}

// OFFSET: 0x005686AB
// FUNCTION: fn_07464
void CNpcMob::ResetEffectiveByDispel()
{
	// GLOBAL: gl_03503
	static const int exceptionList[] = { EFST_BLADESTOP };
	// GLOBAL: gl_03504
	static const int targetList[] = { EFST_SKE };
	// GLOBAL: gl_03505
	static const std::set<int> exceptions(exceptionList, exceptionList + 1);
	// GLOBAL: gl_03506
	static const std::set<int> targets(targetList, targetList + 1);
	std::for_each(m_effectiveList.begin(), m_effectiveList.end(), [this](const std::pair<const int, EFFECTIVE_INFO>& in_Effect)
	{
		const int id = in_Effect.first;
		if (id < 100)
		{
			if (exceptions.find(id) == exceptions.end())
				ResetEffective(id, 0);
		}
		else if (targets.find(id) != targets.end())
		{
			ResetEffective(id, 0);
		}
	});
	ResetAllEffective(1);
}

// OFFSET: 0x00567F52
// FUNCTION: fn_07448
int CNpcMob::GetRevivalTerm()
{
	if (m_bossInfo.isBossInMap == true)
		return m_bossInfo.regenTerm;
	return CNPC::GetRevivalTerm();
}

// OFFSET: 0x00567C6B
// FUNCTION: fn_07444
void CNpcMob::CreateMobTomb(unsigned int id)
{
	if (id == 0)
		return;
	char* name = CCharacterMgr::GetObj()->GetCharName(id);
	if (name == NULL)
		return;
	if (m_mapRes->isInstantMap())
		return;
	SYSTEMTIME now;
	GetLocalTime(&now);
	std::tr1::shared_ptr<MapResScheduler::CTask> task(new (std::nothrow) CTask_CreateMobTomb(
		m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, now.wHour, now.wMinute, std::string(name),
		GetAccountID(), std::string(GetNamePtr())));
	m_mapRes->InsertSchedule(task);
}

