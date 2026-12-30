// CPCClientUpdater (base build: PCClientUpdater.obj): what a player's client is told. In two parts, in
// the cut's order: the helpers of one part are static or in a namespace of their own and prefixed
// with the part's number.
#include "AegisChanges.h"
#include "GameNames.h"
#include "PCClientUpdaterIncludes.h"
#include "PartyBookingPacket.h"

#include "CStoreAssistant.h"
#include "TimeEventNotify.h"
#include "MapTypeProperty.h"
// part 1 (inv40): EncodeSrcDst ... MapMove_OtherServer (everything before MapMove)

// OFFSET: 0x004EE11E
// FUNCTION: fn_05409
void TIME_EVENT_NOTIFY::CTimeEventNotifyMgr::AddLevelUpRecovery(unsigned int in_AID, bool in_Recover)
{
	GetObj()->AddEvent(100, 1, in_AID, 1, 0, 0, 0);
	GetObj()->AddEvent(100, 1, in_AID, 16, 0, 0, 0);
	GetObj()->AddEvent(100, 1, in_AID, 32, 0, 0, 0);
	GetObj()->AddEvent(100, 1, in_AID, 2, 0, 0, 0);
	GetObj()->AddEvent(100, 1, in_AID, 4, 0, 0, 0);
	GetObj()->AddEvent(100, 1, in_AID, 64, 0, 0, 0);
	GetObj()->AddEvent(100, 1, in_AID, 8, 0, 0, 0);
	GetObj()->AddEvent(100, 1, in_AID, 128, 0, 0, 0);
	GetObj()->AddEvent(100, 1, in_AID, 256, 0, 0, 0);
	GetObj()->AddEvent(100, 1, in_AID, 512, 0, 0, 0);
	GetObj()->AddEvent(100, 1, in_AID, 32768, 0, 0, 0);
	GetObj()->AddEvent(100, 1, in_AID, 65536, 0, 0, 0);
	GetObj()->AddEvent(100, 1, in_AID, 131072, 0, 0, 0);
	GetObj()->AddEvent(100, 1, in_AID, 262144, 0, 0, 0);
	GetObj()->AddEvent(100, 1, in_AID, 524288, 0, 0, 0);
	GetObj()->AddEvent(100, 1, in_AID, 1048576, 0, 0, 0);
	GetObj()->AddEvent(100, 1, in_AID, 2097152, 0, 0, 0);
	if (in_Recover == true)
		GetObj()->AddEvent(200, 2, in_AID, 0, 0, 0, 0);
}

CPCClientUpdater::CPCClientUpdater()
	: m_HPBar(-1)
{
}

CPCClientUpdater::~CPCClientUpdater()
{
}

// OFFSET: 0x004EAD3C
// FUNCTION: fn_05376
void CPCClientUpdater::Init()
{
	m_pc->m_dwErrorCount = 0;
	m_disconnectType = 0;
}

// OFFSET: 0x004EF10B
// FUNCTION: fn_05427
void CPCClientUpdater::SetAccountID(int id)
{
	m_pc->m_characterInfo.accountID = id;
}

// OFFSET: 0x004EF150
// FUNCTION: fn_05430
void CPCClientUpdater::SetCharacterID(int id)
{
	m_pc->m_characterInfo.characterID = id;
}

// OFFSET: 0x004EA83B
// FUNCTION: fn_05363
unsigned long CPCClientUpdater::GetAccountID()
{
	return m_pc->m_characterInfo.accountID;
}

// OFFSET: 0x004EA845
// FUNCTION: fn_05364
int CPCClientUpdater::GetAuthCode()
{
	return m_pc->m_characterInfo.AuthCode;
}

// OFFSET: 0x004EA84F
// FUNCTION: fn_05365
unsigned long CPCClientUpdater::GetCharacterID()
{
	return m_pc->m_characterInfo.characterID;
}

// OFFSET: 0x004EF11E
// FUNCTION: fn_05428
void CPCClientUpdater::SetAccountName(const char* name)
{
	memcpy_s(m_pc->m_characterInfo.accountName, 24, name, 24);
}

// OFFSET: 0x004EF163
// FUNCTION: fn_05431
void CPCClientUpdater::SetCharacterName(const char* name)
{
	memcpy_s(m_pc->m_characterInfo.characterName, 24, name, 24);
}

// OFFSET: 0x004EF28B
// FUNCTION: fn_05435
void CPCClientUpdater::UpdateCharacter(std::vector<CCharacter*>* list)
{
	std::vector<CCharacter*>::iterator iter = list->begin();
	while (iter != list->end())
	{
		CCharacter* character = *iter;
		if (character != NULL)
		{
			switch (character->GetType())
			{
			case PC_TYPE:
			{
				CPC* pc = static_cast<CPC*>(character);
				if (pc != m_pc && pc->m_pcClientUpdater.IsSendable() && IsMyArea(pc, 18))
				{
					NotifyUpdateInfo(pc);
					if (pc->m_characterInfo.isSendable != 0 && pc->m_pathInfo.m_moveInfo.state != 0
						&& pc->m_pathInfo.m_moveInfo.state != 3)
						pc->m_pcClientUpdater.NotifyUpdateInfo(m_pc);
				}
				break;
			}
			case NPC_TYPE:
			case NPC_MOB_TYPE:
			case NPC_EVT_TYPE:
			case NPC_PET_TYPE:
			case NPC_HO_TYPE:
			case NPC_MERSOL_TYPE:
			case NPC_ELEMENTAL_TYPE:
			case 13:  // 0x4ef3a5
			{
				CNPC* npc = static_cast<CNPC*>(character);
				if (npc->m_characterInfo.isValid != 0 && npc->m_pathInfo.m_moveInfo.state != 0
					&& npc->m_pathInfo.m_moveInfo.state != 3 && IsMyArea(npc, 18))
					npc->m_npcUpdater.NotifyUpdateInfo(m_pc);
				break;
			}
			case SKILL_TYPE:
				if (character->GetState() != CHARACTER_STATE_ENTER && IsMyArea(character, 18))
					static_cast<CSkill*>(character)->NotifyUpdateInfo(m_pc);
				break;
			case ITEM_TYPE:
				if (character->GetState() != CHARACTER_STATE_ENTER && IsMyArea(character, 18))
					static_cast<CItem*>(character)->NotifyUpdateInfo(m_pc);
				break;
		case 0xb:
			if (character->GetState() != CHARACTER_STATE_ENTER && IsMyArea(character, 18))
				static_cast<CStoreAssistant*>(character)->NotifyUpdateInfo(m_pc);
			break;
			}
			++iter;
		}
		else
			iter = list->erase(iter);
	}
}

// OFFSET: 0x004ED5A7
// FUNCTION: fn_05396
void CPCClientUpdater::NotifyRankingInfo(CPC* to)
{
#pragma pack(push, 1)
	struct PACKET_ZC_NOTIFY_RANKING
	{
		short PacketType;
		unsigned long AID;
		int ranking;
		int total;
	};
#pragma pack(pop)
	if (m_pc->m_pvpTotal != 0 && to != NULL)
	{
		PACKET_ZC_NOTIFY_RANKING packet;
		packet.PacketType = HEADER_ZC_NOTIFY_RANKING;
		packet.AID = m_pc->GetAccountID();
		packet.ranking = m_pc->m_pvpRanking;
		packet.total = m_pc->m_pvpTotal;
		to->Send(sizeof(packet), (const char*)&packet);
	}
}

// OFFSET: 0x004EF13D
// FUNCTION: fn_05429
void CPCClientUpdater::SetAuthCode(int code)
{
	m_pc->m_characterInfo.AuthCode = code;
}

// OFFSET: 0x004EAFB6
// FUNCTION: fn_05381
int CPCClientUpdater::IsSendable()
{
	return m_pc->m_characterInfo.isSendable;
}

// OFFSET: 0x004EF217
// FUNCTION: fn_05433
void CPCClientUpdater::SetSendable(int sendable)
{
	m_pc->m_characterInfo.isSendable = sendable;
}

// OFFSET: 0x004EAD5A
// FUNCTION: fn_05378
int CPCClientUpdater::IsMyArea(CCharacter* other, int range)
{
	int mapID;
	int x;
	int y;
	other->GetParameterValue(VAR_MAPID, mapID);
	if (other->GetParameterValue(VAR_CURXPOS, x) && other->GetParameterValue(VAR_CURYPOS, y))
	{
		if (abs(m_pc->m_pathInfo.m_moveInfo.xPos - x) <= range && abs(m_pc->m_pathInfo.m_moveInfo.yPos - y) <= range
			&& m_pc->m_characterInfo.mapID == mapID)
			return 1;
	}
	return 0;
}

// OFFSET: 0x004EADE0
// FUNCTION: fn_05379
int CPCClientUpdater::IsMyArea(CCharacter* other, int rangeX, int rangeY)
{
	int x;
	int y;
	int mapID;
	other->GetParameterValue(VAR_CURXPOS, x);
	other->GetParameterValue(VAR_CURYPOS, y);
	other->GetParameterValue(VAR_MAPID, mapID);
	if (abs(m_pc->m_pathInfo.m_moveInfo.xPos - x) <= rangeX && abs(m_pc->m_pathInfo.m_moveInfo.yPos - y) <= rangeY
		&& m_pc->m_characterInfo.mapID == mapID)
		return 1;
	return 0;
}

// OFFSET: 0x004EF22A
// FUNCTION: fn_05434
void CPCClientUpdater::StopMove()
{
	if (m_pc->GetEffective(EFST_RUN, 0) == 0 && m_pc->GetEffective(EFST_WUGDASH, 0) == 0
		&& m_pc->GetState() == 0)
	{
		NotifyStopMove(false);  // 0x4ef25b
		m_pc->m_pathInfo.m_moveInfo.state = 1;
		m_pc->m_pathInfo.Reset();
	}
}

// OFFSET: 0x004ED880
// FUNCTION: fn_05401
void CPCClientUpdater::NotifyStopMove(bool isStop)
{
#pragma pack(push, 1)
	struct PACKET_ZC_NOTIFY_PLAYERMOVE
	{
		short PacketType;
		unsigned long AID;
		short x;
		short y;
	};
#pragma pack(pop)
	if (isStop == true)
	{
		PACKET_ZC_NOTIFY_PLAYERMOVE packet;
		packet.PacketType = HEADER_ZC_STOPMOVE_FORCE;
		packet.AID = m_pc->GetAccountID();
		packet.x = (short)m_pc->m_pathInfo.m_moveInfo.xPos;
		packet.y = (short)m_pc->m_pathInfo.m_moveInfo.yPos;
		m_pc->Send(sizeof(packet), (const char*)&packet);
		m_pc->MultiCast((char*)&packet, sizeof(packet));
	}
	else
	{
		PACKET_ZC_NOTIFY_PLAYERMOVE outpacket;
		outpacket.PacketType = HEADER_ZC_STOPMOVE;
		outpacket.AID = m_pc->GetAccountID();
		outpacket.x = (short)m_pc->m_pathInfo.m_moveInfo.xPos;
		outpacket.y = (short)m_pc->m_pathInfo.m_moveInfo.yPos;
		m_pc->Send(sizeof(outpacket), (const char*)&outpacket);
		m_pc->MultiCast((char*)&outpacket, sizeof(outpacket));
	}
}

// OFFSET: 0x004EC1C8
// FUNCTION: fn_05389
void CPCClientUpdater::NotifyDisconnect()
{
#pragma pack(push, 1)
	struct PACKET_ZC_NOTIFY_VANISH
	{
		short PacketType;
		unsigned long GID;
		unsigned char type;
	};
#pragma pack(pop)
	PACKET_ZC_NOTIFY_VANISH packet;
	packet.PacketType = HEADER_ZC_NOTIFY_VANISH;
	packet.GID = GetAccountID();
	packet.type = 2;
	m_pc->MultiCast((char*)&packet, sizeof(packet) , 25);
}

int CPCClientUpdater::AddSectionMgr()
{
	if (m_pc->m_mapRes != NULL)
		return m_pc->m_mapRes->AddCharacter(m_pc->m_pathInfo.m_moveInfo.xPos, m_pc->m_pathInfo.m_moveInfo.yPos, m_pc);
	return 0;
}

// OFFSET: 0x004EE5BF
// FUNCTION: fn_05420
void CPCClientUpdater::RemoveSectionMgr()
{
	if (m_pc->m_mapRes != NULL)
		m_pc->m_mapRes->m_sectionMgr.RemoveCharacter(m_pc);
	else
		m_pc->m_characterInfo.mapName[15] = 0;
}

// OFFSET: 0x004EAE5E
// FUNCTION: fn_05380
int CPCClientUpdater::IsNeighborhood(int x, int y, int range, int mapID, int* outX, int* outY)
{
	if (m_pc->m_mapRes == NULL)
		return 0;
	int dx = x - m_pc->m_pathInfo.m_moveInfo.xPos;
	int dy = y - m_pc->m_pathInfo.m_moveInfo.yPos;
	if (abs(dx) <= range && abs(dy) <= range && IsSendable() && m_pc->m_characterInfo.mapID == mapID)
	{
		if (m_pc->GetState() != CHARACTER_STATE_DEAD || m_pc->GetEffective(EFST_TRICKDEAD, 0) != 0)
			return 1;
	}
	if (outX && outY)
	{
		if (dx > 0)
			dx = 1;
		else if (dx < 0)
			dx = -1;
		if (dy > 0)
			dy = 1;
		else if (dy < 0)
			dy = -1;
		if (m_pc->m_mapRes->IsMovableCell(m_pc->m_pathInfo.m_moveInfo.xPos + dx, m_pc->m_pathInfo.m_moveInfo.yPos + dy))
		{
			*outX = m_pc->m_pathInfo.m_moveInfo.xPos + dx;
			*outY = m_pc->m_pathInfo.m_moveInfo.yPos + dy;
			return 0;
		}
		for (int i = -1; i < 2; ++i)
		{
			for (int j = -1; j < 2; ++j)
			{
				if (i != 0 || j != 0)
				{
					if (m_pc->m_mapRes->IsMovableCell(m_pc->m_pathInfo.m_moveInfo.xPos + i, m_pc->m_pathInfo.m_moveInfo.yPos + j))
					{
						*outX = m_pc->m_pathInfo.m_moveInfo.xPos + i;
						*outY = m_pc->m_pathInfo.m_moveInfo.yPos + j;
						return 0;
					}
				}
			}
		}
		*outX = m_pc->m_pathInfo.m_moveInfo.xPos;
		*outY = m_pc->m_pathInfo.m_moveInfo.yPos;
	}
	return 0;
}

// OFFSET: 0x004ECED0
// FUNCTION: fn_05393
void CPCClientUpdater::NotifyMoveToNeighborCharacter()
{
	if (m_pc->m_mapRes == NULL)
		return;
	NEIGHBORHOOD_SECTION sections = { NULL, NULL, NULL, NULL };
	m_pc->m_mapRes->GetNeighborhoodSections(m_pc->m_pathInfo.m_moveInfo.xPos, m_pc->m_pathInfo.m_moveInfo.yPos, 18, &sections);
	for (int i = 0; i < 4; ++i)
	{
		if (sections.section[i] == NULL)
			continue;
		std::vector<CCharacter*>& list = *sections.section[i];
		for (std::vector<CCharacter*>::iterator iter = list.begin(); iter != list.end(); ++iter)
		{
			CCharacter* const character = *iter;
			if (character == NULL)
				continue;
			int x = 0;
			int y = 0;
			character->GetParameterValue(VAR_CURXPOS, x);
			character->GetParameterValue(VAR_CURYPOS, y);
			if (character->GetType() != PC_TYPE && abs(x - m_pc->m_pathInfo.m_moveInfo.xPos) < 18
				&& abs(y - m_pc->m_pathInfo.m_moveInfo.yPos) < 18)
				CCharacterMgr::GetObj()->SendMsg(m_pc, character, CM_INIT_CACHEINFO_THEPC, GetAccountID(), 0, 0, MSGpar::CVar());
		}
	}
}

// OFFSET: 0x004EF182
// FUNCTION: fn_05432
void CPCClientUpdater::SetParameterPointValue()
{
	m_pc->m_characterInfo.StrP = GetParPointValue(m_pc->m_characterInfo.Str);
	m_pc->m_characterInfo.AgiP = GetParPointValue(m_pc->m_characterInfo.Agi);
	m_pc->m_characterInfo.VitP = GetParPointValue(m_pc->m_characterInfo.Vit);
	m_pc->m_characterInfo.IntP = GetParPointValue(m_pc->m_characterInfo.Int);
	m_pc->m_characterInfo.DexP = GetParPointValue(m_pc->m_characterInfo.Dex);
	m_pc->m_characterInfo.LukP = GetParPointValue(m_pc->m_characterInfo.Luk);
}

// OFFSET: 0x004EA9CB
// FUNCTION: fn_05369
inline int CPCClientUpdater::GetParPointValue(char level)
{
	int v = level;
	if (v >= 1 && v <= 8)
		return 1;
	if (v >= 9 && v <= 16)
		return 2;
	if (v >= 17 && v <= 23)
		return 3;
	if (v >= 24 && v <= 30)
		return 4;
	if (v >= 31 && v <= 36)
		return 5;
	if (v >= 37 && v <= 41)
		return 6;
	if (v >= 42 && v <= 45)
		return 7;
	if (v >= 46 && v <= 48)
		return 8;
	if (v == 49)
		return 9;
	if (v >= 50)
		return 10;
	return 0;
}
// OFFSET: 0x004EC1F8
// FUNCTION: fn_05390
void CPCClientUpdater::NotifyHPBar()
{
	if (!m_pc->IsItPossible(MAPPROPERTY_SHOW_HP_BAR_PLAYER))
		return;
	const int HP = m_pc->m_HPAmount;
	const int maxHP = m_pc->GetMaxHP();
	const int bar = HP * 20 / (maxHP < 1 ? 1 : maxHP);
	if (m_HPBar == bar)
		return;
#pragma pack(push, 1)
	struct PACKET_ZC_HP_INFO_TINY  // 0xa36, name ours
	{
		short PacketType;
		unsigned long AID;
		char bar;
	} packet;
#pragma pack(pop)
	packet.PacketType = 0xa36;
	packet.AID = m_pc->GetAccountID();
	packet.bar = (char)bar;
	std::vector<ClientCache*>& cacheList = m_pc->m_neighborCache.GetListPoint();
	for (std::vector<ClientCache*>::iterator it = cacheList.begin(); it != cacheList.end(); ++it)
	{
		CPC* const other = CCharacterMgr::GetObj()->FindCharacterByIndex((*it)->AID, 0);
		if (other == NULL || !other->IsSendable() || m_pc->IsMyArea(other, 18) != 1)
			continue;
		if (m_pc->IsTarget(other, 0) == 1 || other->IsTarget(m_pc, 0) == 1)
			other->Send(sizeof(packet), (const char*)&packet);
	}
	m_HPBar = (char)bar;
}

// OFFSET: 0x004ED267
// FUNCTION: fn_05395
void CPCClientUpdater::NotifyParameter(unsigned short in_VarID, __int64 in_Count)
{
#pragma pack(push, 1)
	struct PACKET_ZC_PAR_CHANGE
	{
		short PacketType;
		unsigned short varID;
		int count;
	};
#pragma pack(pop)
	switch (in_VarID)
	{
	case VAR_STR:
		m_pc->UpdateParameterValue(VAR_STATUSATTACKPOWER, 0);
		m_pc->UpdateParameterValue(VAR_STATUSDEFPOWER, 0);
		m_pc->UpdateParameterValue(VAR_UNKNOWN_01, 0);
		NotifyStatusParameter(VAR_STR, m_pc->GetDefaultStrValue(), m_pc->GetStrPlusValue());
		break;
	case VAR_AGI:
		m_pc->UpdateParameterValue(VAR_STATUSDEFPOWER, 0);
		m_pc->UpdateParameterValue(VAR_UNKNOWN_02, 0);
		m_pc->UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
		m_pc->UpdateParameterValue(VAR_ASPD, 0);
		NotifyStatusParameter(VAR_AGI, m_pc->GetDefaultAgiValue(), m_pc->GetAgiPlusValue());
		break;
	case VAR_INT:
		m_pc->UpdateParameterValue(VAR_UNKNOWN_03, 0);
		m_pc->UpdateParameterValue(VAR_MAGICSTATUSDEFPOWER, 0);
		m_pc->UpdateParameterValue(VAR_UNKNOWN_05, 0);
		NotifyStatusParameter(VAR_INT, m_pc->GetDefaultIntValue(), m_pc->GetIntPlusValue());
		NotifyParameter(VAR_MAXSP, m_pc->GetMaxSP());
		break;
	case VAR_VIT:
		m_pc->UpdateParameterValue(VAR_STATUSDEFPOWER, 0);
		m_pc->UpdateParameterValue(VAR_MAGICSTATUSDEFPOWER, 0);
		NotifyStatusParameter(VAR_VIT, m_pc->GetDefaultVitValue(), m_pc->GetVitPlusValue());
		NotifyParameter(VAR_MAXHP, m_pc->GetMaxHP());
		break;
	case VAR_DEX:
		m_pc->UpdateParameterValue(VAR_STATUSATTACKPOWER, 0);
		m_pc->UpdateParameterValue(VAR_UNKNOWN_03, 0);
		m_pc->UpdateParameterValue(VAR_MAGICSTATUSDEFPOWER, 0);
		m_pc->UpdateParameterValue(VAR_HITSUCCESSVALUE, 0);
		m_pc->UpdateParameterValue(VAR_ASPD, 0);
		m_pc->UpdateParameterValue(VAR_UNKNOWN_01, 0);
		NotifyStatusParameter(VAR_DEX, m_pc->GetDefaultDexValue(), m_pc->GetDexPlusValue());
		break;
	case VAR_LUK:
		m_pc->UpdateParameterValue(VAR_STATUSATTACKPOWER, 0);
		m_pc->UpdateParameterValue(VAR_UNKNOWN_03, 0);
		m_pc->UpdateParameterValue(VAR_UNKNOWN_02, 0);
		m_pc->UpdateParameterValue(VAR_CRITICALSUCCESSVALUE, 0);
		m_pc->UpdateParameterValue(VAR_CRITICAL_DEF, 0);
		m_pc->UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
		m_pc->UpdateParameterValue(VAR_HITSUCCESSVALUE, 0);
		NotifyStatusParameter(VAR_LUK, m_pc->GetDefaultLukValue(), m_pc->GetLukPlusValue());
		NotifyParameter(VAR_PLUSAVOIDSUCCESSVALUE, m_pc->GetPlusAvoidableSucPerOnClient());
		break;
	default:
	{
		PACKET_ZC_PAR_CHANGE outpacket;
		outpacket.PacketType = HEADER_ZC_PAR_CHANGE;
		outpacket.varID = in_VarID;
		outpacket.count = in_Count;
		m_pc->Send(sizeof(outpacket), (const char*)&outpacket);
		break;
	}
	}
	if (in_VarID == VAR_HP)
	{
		m_pc->BroadcastHP();
		m_pc->m_pcClientUpdater.NotifyHPBar();
	}
	else if (in_VarID == VAR_CLEVEL)
	{
		m_pc->UpdateParameterValue(VAR_STATUSATTACKPOWER, 0);
		m_pc->UpdateParameterValue(VAR_STATUSDEFPOWER, 0);
		m_pc->UpdateParameterValue(VAR_UNKNOWN_03, 0);
		m_pc->UpdateParameterValue(VAR_MAGICSTATUSDEFPOWER, 0);
		m_pc->UpdateParameterValue(VAR_CRITICALSUCCESSVALUE, 0);
		m_pc->UpdateParameterValue(VAR_CRITICAL_DEF, 0);
		m_pc->UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
		m_pc->UpdateParameterValue(VAR_HITSUCCESSVALUE, 0);
	}
	else if (in_VarID == VAR_MAXHP)
	{
		m_pc->UpdateParameterValue(VAR_HP, 0);
	}
	else if (in_VarID == VAR_MAXSP)
	{
		m_pc->UpdateParameterValue(VAR_SP, 0);
	}
}

// OFFSET: 0x004EC2EA
// FUNCTION: fn_05391
void CPCClientUpdater::NotifyLongParameter(unsigned short in_VarID, PARAMVALUE in_Count)
{
#pragma pack(push, 1)
	struct PACKET_ZC_LONGPAR_CHANGE
	{
		short PacketType;
		unsigned short varID;
		PARAMVALUE amount;  // ASB7: 0xacb, 12 bytes, for the experience only
	};
	struct PACKET_ZI_LEVELUP
	{
		short PacketType;
		short PacketLength;
		unsigned long GID;
		unsigned long AID;
	};
	struct PACKET_ZI_GROUPINFO_CHANGE
	{
		short PacketType;
		unsigned long GRID;
		unsigned long AID;
		int expOption;
	};
#pragma pack(pop)
	if (in_VarID == VAR_EXP)
	{
		PACKET_ZC_LONGPAR_CHANGE outpacket;
		outpacket.PacketType = 0xacb;
		outpacket.varID = VAR_EXP;
		outpacket.amount = in_Count;
		PARAMVALUE nextExp = g_expParameter.GetNextExp(m_pc->m_characterInfo.clevel, m_pc->m_characterInfo.job);
		if (nextExp != 0 && nextExp <= in_Count)
		{
			if (m_pc->m_characterInfo.clevel >= GetMaxCharacterLevel(m_pc->m_characterInfo.job))
			{
				m_pc->m_characterInfo.exp = nextExp;
				outpacket.amount = m_pc->m_characterInfo.exp;
			}
			else
			{
				++m_pc->m_characterInfo.clevel;
				{
					CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CLevelUPJobChangeLogDB"));
					CLevelUPJobChangeLogDB* levelLogDB = static_cast<CLevelUPJobChangeLogDB*>(logWork.get());
					if (levelLogDB != NULL)
					{
						const char* mapName = m_pc->GetMapRes() != NULL ? m_pc->GetMapRes()->GetName() : "unknown";
						levelLogDB->SetLevelUPJobChangeLog(m_pc->GetAccountID(), m_pc->GetCharacterID(), CLevelUPJobChangeLogDB::TYPE_LEVELUP,
							m_pc->m_characterInfo.clevel, m_pc->m_characterInfo.joblevel, m_pc->m_characterInfo.job, m_pc->m_characterInfo.exp, mapName,
							m_pc->m_pathInfo.m_moveInfo.xPos, m_pc->m_pathInfo.m_moveInfo.yPos);
						CAdvancedDBLogMgr::GetObj()->Request(logWork);
					}
				}
				if (!m_pc->IsStatusFixed())
					IncreaseJobPoint(m_pc->m_characterInfo.clevel);
				m_pc->m_pcClientUpdater.NotifyParameter(VAR_MAXHP, m_pc->GetMaxHP());
				m_pc->m_pcClientUpdater.NotifyParameter(VAR_MAXSP, m_pc->GetMaxSP());
				m_pc->UpdateParameterValue(VAR_HP, m_pc->GetMaxHP());
				m_pc->UpdateParameterValue(VAR_SP, m_pc->GetMaxSP());
				int point;
				m_pc->GetParameterValue(VAR_POINT, point);
				{
					const int strength = m_pc->m_characterInfo.Str;
					const int agility = m_pc->m_characterInfo.Agi;
					const int vitality = m_pc->m_characterInfo.Vit;
					const int intelligence = m_pc->m_characterInfo.Int;
					const int dexterity = m_pc->m_characterInfo.Dex;
					const int luck = m_pc->m_characterInfo.Luk;
					CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CStatusLogDB"));
					CStatusLogDB* statusLogDB = static_cast<CStatusLogDB*>(logWork.get());
					if (statusLogDB != NULL)
					{
						statusLogDB->SetStatusLog(m_pc, strength, agility, vitality, intelligence, dexterity, luck, point);
						CAdvancedDBLogMgr::GetObj()->Request(logWork);
					}
				}
				m_pc->m_characterInfo.exp = (in_Count - nextExp > nextExp) ? nextExp - 1 : in_Count - nextExp;
				NotifyParameter(VAR_CLEVEL, m_pc->m_characterInfo.clevel);
				outpacket.amount = m_pc->m_characterInfo.exp;
				NotifyLongParameter(VAR_MAXEXP, g_expParameter.GetNextExp(m_pc->m_characterInfo.clevel, m_pc->m_characterInfo.job));
				m_pc->CheckEquipItemUsableLevel();
				const short& job = m_pc->m_characterInfo.job;
				if (CPC::GetCategorySecondJob(job) == JT_SUPERNOVICE)
				{
					m_pc->MulticastEffect(7);
					CCharacterMgr::GetObj()->SendMsg(m_pc, m_pc, CM_SETEFFECTIVE, EFST_KYRIE, 120000, 11, MSGpar::CVar());
					CCharacterMgr::GetObj()->SendMsg(m_pc, m_pc, CM_SETEFFECTIVE, EFST_BARRIER, 120000, 30, MSGpar::CVar());
					CCharacterMgr::GetObj()->SendMsg(m_pc, m_pc, CM_SETEFFECTIVE, EFST_IMPOSITIO, 120000, 25, MSGpar::CVar());
					CCharacterMgr::GetObj()->SendMsg(m_pc, m_pc, CM_SETEFFECTIVE, EFST_MAGNIFICAT, 120000, 1, MSGpar::CVar());
					CCharacterMgr::GetObj()->SendMsg(m_pc, m_pc, CM_SETEFFECTIVE, EFST_GLORIA, 120000, 30, MSGpar::CVar());
					CCharacterMgr::GetObj()->SendMsg(m_pc, m_pc, CM_SETEFFECTIVE, EFST_SUFFRAGIUM, 120000, 45, MSGpar::CVar());
				}
				else if (job >= JT_TAEKWON && job <= JT_LINKER)
				{
					m_pc->MulticastEffect(9);
					CCharacterMgr::GetObj()->SendMsg(m_pc, m_pc, CM_BLESSING_FROM_ACOLYTE, EFST_BLESSING, 600000, 20, MSGpar::CVar());  // 0x4ec7ae
					if (m_pc->SetEffective(EFST_INC_AGI, 600000, 10, 0, 0, 0) != 0)
						CCharacterMgr::GetObj()->SendMsg(m_pc, m_pc, CM_AGI_CHANGE, EFST_INC_AGI, 600000, 29, MSGpar::CVar());
				}
				else
				{
					m_pc->MulticastEffect(0);
				}
				PACKET_ZI_LEVELUP levelup;
				levelup.PacketLength = sizeof(levelup);
				levelup.PacketType = HEADER_ZI_CHAR_LEVEL_UP;
				levelup.AID = m_pc->GetAccountID();
				levelup.GID = GetCharacterID();
				CCharacterMgr::GetObj()->SendToIServer(12, (const char*)&levelup);
				if (m_pc->m_characterInfo.GroupID != 0 && m_pc->m_characterInfo.GroupExpOption == 1 && m_pc->IsShareEnable() == 0)
				{
					PACKET_ZI_GROUPINFO_CHANGE change;
					change.PacketType = HEADER_ZI_CHANGE_EXPOPTION;
					change.GRID = m_pc->m_characterInfo.GroupID;
					change.AID = m_pc->GetAccountID();
					change.expOption = 0;
					CCharacterMgr::GetObj()->SendToIServer(14, (const char*)&change);
				}
				if (m_pc->GetEffective(EFST_DAURA, 0) != 0)
				{
					m_pc->ResetEffective(EFST_DAURA, 0);
					m_pc->SetEffective(EFST_ATTHASTE_POTION3, m_pc->m_pcSkill.GetSkillLevel(SKID_DE_AURA, 0) * 600000, 20, 0, 0, 0);
					m_pc->OnShowEffect(220);
				}
				UpdateAchievement(m_pc, ACHEVENT_LEVEL_UP, 1, m_pc->m_characterInfo.clevel);  // 0x4ec901
				UpdateAchievement(m_pc, ACHEVENT_JOB_AND_LEVEL_CHECK, 1, m_pc->m_characterInfo.job, m_pc->m_characterInfo.clevel);
				TIME_EVENT_NOTIFY::CTimeEventNotifyMgr::AddLevelUpRecovery(m_pc->GetAccountID(), true);
				m_pc->NotifyLevelToParty();
			}
		}
		m_pc->ForceSend(sizeof(outpacket), (char*)&outpacket);
	}
	else if (in_VarID == VAR_JOBEXP)
	{
		PACKET_ZC_LONGPAR_CHANGE outpacket;
		outpacket.PacketType = 0xacb;
		outpacket.varID = VAR_JOBEXP;
		outpacket.amount = in_Count;
		PARAMVALUE nextExp = g_expParameter.GetNextJobExp(m_pc->m_characterInfo.joblevel, m_pc->m_characterInfo.job);
		if (nextExp != 0 && nextExp <= in_Count)
		{
			if (m_pc->m_characterInfo.jobexp >= MAX_JOB_EXP)
			{
				m_pc->m_characterInfo.jobexp = nextExp;
				outpacket.amount = m_pc->m_characterInfo.jobexp;
			}
			else
			{
				++m_pc->m_characterInfo.joblevel;
				{
					CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CLevelUPJobChangeLogDB"));
					CLevelUPJobChangeLogDB* levelLogDB = static_cast<CLevelUPJobChangeLogDB*>(logWork.get());
					if (levelLogDB != NULL)
					{
						const char* mapName = m_pc->GetMapRes() != NULL ? m_pc->GetMapRes()->GetName() : "unknown";
						levelLogDB->SetLevelUPJobChangeLog(m_pc->GetAccountID(), m_pc->GetCharacterID(), CLevelUPJobChangeLogDB::TYPE_JOBLEVELUP,
							m_pc->m_characterInfo.clevel, m_pc->m_characterInfo.joblevel, m_pc->m_characterInfo.job, m_pc->m_characterInfo.exp, mapName,
							m_pc->m_pathInfo.m_moveInfo.xPos, m_pc->m_pathInfo.m_moveInfo.yPos);
						CAdvancedDBLogMgr::GetObj()->Request(logWork);
					}
				}
				IncreaseSkillPoint(m_pc->m_characterInfo.joblevel);
				if (m_pc->m_characterInfo.job == JT_KNIGHT_H && m_pc->m_characterInfo.joblevel == 50)
					m_pc->m_pcSkill.NotifyAllSkillInfo();
				int point;
				m_pc->GetParameterValue(VAR_SPPOINT, point);
				{
					CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CSkillLogDB"));
					CSkillLogDB* skillLogDB = static_cast<CSkillLogDB*>(logWork.get());
					if (skillLogDB != NULL)
					{
						skillLogDB->SetSkillLog(m_pc, 0, 0, point);
						CAdvancedDBLogMgr::GetObj()->Request(logWork);
					}
				}
				m_pc->m_characterInfo.jobexp = (in_Count - nextExp > nextExp) ? nextExp - 1 : in_Count - nextExp;
				NotifyParameter(VAR_JOBLEVEL, m_pc->m_characterInfo.joblevel);
				outpacket.amount = m_pc->m_characterInfo.jobexp;
				NotifyLongParameter(VAR_MAXJOBEXP, g_expParameter.GetNextJobExp(m_pc->m_characterInfo.joblevel, m_pc->m_characterInfo.job));
				if (!m_pc->IsStatusFixed())
				{
					STATUS* plus = g_StatusPlusnfoByJLV.GetResultPlusStatusInfo(m_pc->m_characterInfo.job, (unsigned char)m_pc->m_characterInfo.joblevel, m_pc->m_characterInfo.neverDie);
					m_pc->m_plusStatusByJob.Dex = plus->Dex;
					m_pc->m_plusStatusByJob.Str = plus->Str;
					m_pc->m_plusStatusByJob.Int = plus->Int;
					m_pc->m_plusStatusByJob.Luk = plus->Luk;
					m_pc->m_plusStatusByJob.Agi = plus->Agi;
					m_pc->m_plusStatusByJob.Vit = plus->Vit;
				}
				NotifyParameter(VAR_DEX, 0);
				NotifyParameter(VAR_STR, 0);
				NotifyParameter(VAR_INT, 0);
				NotifyParameter(VAR_LUK, 0);
				NotifyParameter(VAR_AGI, 0);
				NotifyParameter(VAR_VIT, 0);
				NotifyLongParameter(VAR_MAXEXP, g_expParameter.GetNextExp(m_pc->m_characterInfo.clevel, m_pc->m_characterInfo.job));
				if (m_pc->m_characterInfo.joblevel > 50)
					m_pc->MulticastEffect(8);
				else
					m_pc->MulticastEffect(1);
				if (CPC::GetCategorySecondJob(m_pc->m_characterInfo.job) == JT_STAR)
					m_pc->OnSgDevil(0, 0, m_pc->m_pcSkill.GetSkillLevel(SKID_SG_DEVIL, 0));
				UpdateAchievement(m_pc, ACHEVENT_JOB_LEVEL_UP, 1, m_pc->m_characterInfo.joblevel);  // 0x4ecda1
			}
		}
		m_pc->ForceSend(sizeof(outpacket), (char*)&outpacket);
	}
	else
	{
		switch (in_VarID)
		{
		case VAR_MAXEXP:
		case VAR_MAXJOBEXP:
		{
			PACKET_ZC_LONGPAR_CHANGE outpacket;
			outpacket.PacketType = 0xacb;
			outpacket.varID = in_VarID;
			outpacket.amount = in_Count;
			m_pc->ForceSend(sizeof(outpacket), (char*)&outpacket);
			break;
		}
		default:
		{
#pragma pack(push, 1)
			struct PACKET_ZC_LONGPAR_CHANGE_INT
			{
				short PacketType;
				unsigned short varID;
				int amount;
			};
#pragma pack(pop)
			PACKET_ZC_LONGPAR_CHANGE_INT outpacket;
			outpacket.PacketType = 0xb1;
			outpacket.varID = in_VarID;
			outpacket.amount = (int)in_Count;
			m_pc->Send(sizeof(outpacket), (const char*)&outpacket);
			break;
		}
		}
	}
}

// OFFSET: 0x004ED839
// FUNCTION: fn_05400
void CPCClientUpdater::NotifyStatusParameter(unsigned long in_Type, int in_DefaultValue, int in_PlusValue)
{
#pragma pack(push, 1)
	struct PACKET_ZC_STATUS_PARAMETER
	{
		short PacketType;
		unsigned long var;
		int value;
		int value2;
	};
#pragma pack(pop)
	PACKET_ZC_STATUS_PARAMETER outpacket;
	outpacket.PacketType = HEADER_ZC_COUPLESTATUS;
	outpacket.var = in_Type;
	outpacket.value = in_DefaultValue;
	outpacket.value2 = in_PlusValue;
	m_pc->Send(sizeof(outpacket), (const char*)&outpacket);
}

// OFFSET: 0x004EDD4C
// FUNCTION: fn_05406
void CPCClientUpdater::OnDead(unsigned long in_KillerAID)
{
#pragma pack(push, 1)
	struct PACKET_ZC_NOTIFY_VANISH
	{
		short PacketType;
		unsigned long GID;
		unsigned char type;
	};
#pragma pack(pop)
	bool hasMercenary = false;
	if (m_pc->m_pcBattle.m_mercenaryID > 0)
	{
		CCharacterMgr::GetObj()->SendMsg(NULL, m_pc, CM_MERCE_DELETE, m_pc->m_pcBattle.m_mercenaryID, 3, 0, MSGpar::CVar());
		hasMercenary = true;
	}
	PACKET_ZC_NOTIFY_VANISH broadcast;
	broadcast.PacketType = HEADER_ZC_NOTIFY_VANISH;
	broadcast.GID = m_pc->m_pcClientUpdater.GetAccountID();
	broadcast.type = 1;
	m_pc->MultiCast((char*)&broadcast, sizeof(broadcast) , 25);
	m_pc->Send(sizeof(broadcast), (const char*)&broadcast);
	if (CPC::GetCategorySecondJob(m_pc->m_characterInfo.job) == 0)
		m_pc->m_HPAmount.SetForceAmout(m_pc->GetMaxHP() / 2);
	else
		m_pc->m_HPAmount.SetForceAmout(1);
	if (m_pc->GetEffective(EFST_REINCARNATION, 0) != 0)
	{
		m_pc->ResetEffective(EFST_REINCARNATION, 0);
		if (GetServerRandom(0, 20000) % 3 == 0)
			MapMove("hugel.gat", 0, 0, 0, 0);
		else if (GetServerRandom(0, 20000) % 2 == 0)
			MapMove("alberta.gat", 0, 0, 0, 0);
		else
			MapMove("lighthalzen.gat", 0, 0, 0, 0);
		return;
	}
	if (m_pc->m_pcSkill.GetSkillLevel(SKID_DA_CLOUD, 0) != 0)
	{
		for (std::list<unsigned long>::iterator iter = m_pc->m_groupMember.begin(); iter != m_pc->m_groupMember.end(); ++iter)
		{
			CCharacter* member = CCharacterMgr::GetObj()->FindCharacter(*iter, 0);
			if (member != NULL && member != m_pc)
				m_pc->SetHandicapState(HEALTH_SILENCE, member, 33333, 0, static_cast<CPC*>(member)->GetVitValue() * 30000, 0, 0);
		}
	}
	int isRestart = 0;
	m_pc->OnDead(in_KillerAID, isRestart);
	m_pc->SetState(5);
	if (m_pc->GetEffective(EFST_KAIZEL, 0) != 0 && m_pc->IsSiegeMode() == 0 && !m_pc->IsBattleFieldMode())
	{
		m_pc->DisableAllCommand();
		CCharacterMgr::GetObj()->SendMsg(m_pc, m_pc, CM_RESURRECTION, m_pc->GetEffective(EFST_KAIZEL, 0) * 10, 0, 0, MSGpar::CVar());
		m_pc->ResetEffective(EFST_KAIZEL, 0);
		CCharacterMgr::GetObj()->SendMsg(m_pc, m_pc, CM_SETEFFECTIVE, EFST_KYRIE, 2000, 999, MSGpar::CVar());
		CCharacterMgr::GetObj()->SendMsg(m_pc, m_pc, CM_SETEFFECTIVE, EFST_BARRIER, 2000, 99999, MSGpar::CVar());
		m_pc->OnShowEffect(77);
	}
	m_pc->m_isRestartWished = isRestart != 0;
	if (!hasMercenary)
		RestartAfterDeath();
}

// OFFSET: 0x004EE8B1
// FUNCTION: fn_05423
void CPCClientUpdater::RestartAfterDeath()
{
	if (m_pc->IsBattleFieldMode())
		RestartAtCampBase(0);
	else if (m_pc->m_isRestartWished)
		ReStart(0);
	m_pc->m_isRestartWished = false;
}

// OFFSET: 0x004EE4D1
// FUNCTION: fn_05418
void CPCClientUpdater::ReStart(unsigned long in_Type)
{
	m_pc->m_characterInfo.deadCount = 0;
	m_pc->DisableAllCommand();
	if (0 != m_pc->m_characterInfo.reinCarnation)
	{
		m_pc->UpdateParameterValue(VAR_HP, m_pc->GetMaxHP());
		m_pc->UpdateParameterValue(VAR_SP, m_pc->GetMaxSP());
	}
	MapMove(m_pc->GetRestartMapName(), m_pc->m_characterInfo.sxPos, m_pc->m_characterInfo.syPos, in_Type, 0);  // ASB7 0x4ee52b
	m_pc->NotifyDeadToGroup(GetAccountID(), false);  // 0x4ee54d
}

// OFFSET: 0x004EBDD6
// FUNCTION: fn_05386
int CPCClientUpdater::MapMove_SameServer(const char* in_TargetMapName, short in_TargetXPos, short in_TargetYPos)
{
#pragma pack(push, 1)
	struct PACKET_ZC_NPCACK_MAPMOVE
	{
		short PacketType;
		char mapName[16];
		short xPos;
		short yPos;
	};
	struct PACKET_ZI_MAPMOVE
	{
		short PacketType;
		unsigned long AID;
		char mapName[16];
	};
#pragma pack(pop)
	NotifyMoveToNeighborCharacter();
	memcpy_s(m_pc->m_characterInfo.mapName, 16, in_TargetMapName, 16);
	CMapRes* mapRes = InstanceCMapResMgr()->GetMapRes(m_pc->m_characterInfo.mapName);
	if (mapRes == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcclientupdater.cpp", 1569, "MapName[%s] ERROR - AID:%d\n", m_pc->m_characterInfo.mapName, m_pc->GetAccountID());
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcclientupdater.cpp", 1570, 4, timeGetTime());
		return 0;
	}
	bool isSameMapRes = true;
	if (m_pc->m_mapRes != mapRes)
		isSameMapRes = false;
	m_pc->m_mapRes = mapRes;
	m_pc->m_characterInfo.mapID = mapRes->m_mapID;
	if (!isSameMapRes)
	{
		m_pc->ResetEffectOfTargets();  // 0x56d99a: the flash kick's
		m_pc->UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
		SetSendable(1);
		m_pc->CheckBlockEquipItem();
		m_pc->CheckBlockBuff();
		if (CPC::GetCategorySecondJob(m_pc->m_characterInfo.job) == JT_STAR)
		{
			int level = m_pc->m_pcSkill.GetSkillLevel(SKID_SG_KNOWLEDGE, 1);
			if (level > 0)
			{
				m_pc->m_pcSkill.SetPlusItemWeight(0);
				m_pc->OnIncCarry2(443, 0, level);
			}
		}
		SetSendable(0);
	}
	if (in_TargetXPos == 0 || in_TargetYPos == 0)
	{
		int x;
		int y;
		mapRes->GetRandomPos(x, y);
		in_TargetXPos = (short)x;
		in_TargetYPos = (short)y;
	}
	m_pc->ResetToldPlayers();
	m_pc->m_pcClientUpdater.InitPosition(in_TargetXPos, in_TargetYPos, 0);
	m_pc->m_neighborCache.Reset();
	if (m_pc->m_pcitemInventoryMgr.IsStoreOpen())
		m_pc->m_pcitemInventoryMgr.CloseStore();
	else if (m_pc->m_isGuildStoreOpen)
		m_pc->CloseGuildStore(false);
	m_pc->m_pcBattle.Mercenary_Release(false);
	if (!isSameMapRes)
		m_pc->m_pcBattle.RemoveHomun();
	PACKET_ZC_NPCACK_MAPMOVE outpacket;
	outpacket.PacketType = HEADER_ZC_NPCACK_MAPMOVE;
	memcpy_s(outpacket.mapName, 16, in_TargetMapName, 16);
	outpacket.xPos = in_TargetXPos;
	outpacket.yPos = in_TargetYPos;
	m_pc->ForceSend(22, (char*)&outpacket);
	PACKET_ZI_MAPMOVE zipacket;
	zipacket.PacketType = HEADER_ZI_MAPMOVE;
	zipacket.AID = m_pc->GetAccountID();
	memcpy_s(zipacket.mapName, 16, in_TargetMapName, 16);
	CCharacterMgr::GetObj()->SendToIServer(22, (const char*)&zipacket);
	return 1;
}

// OFFSET: 0x004EB85D
// FUNCTION: fn_05383
int CPCClientUpdater::MapMove_OtherServer(int in_TargetSvrID, const char* in_TargetMapName, short in_TargetXPos, short in_TargetYPos, unsigned long in_NAID)
{
	memcpy_s(m_pc->m_characterInfo.targetMapName, 16, in_TargetMapName, 16);
	memcpy_s(m_pc->m_characterInfo.mapName, 16, in_TargetMapName, 16);
	m_pc->m_mapRes = NULL;
	if (0 == in_TargetXPos || 0 == in_TargetYPos)
	{
		in_TargetXPos = 100;
		in_TargetYPos = 100;
	}
	m_pc->m_pcClientUpdater.InitPosition(in_TargetXPos, in_TargetYPos, 0);
	m_pc->m_characterInfo.targetxPos = in_TargetXPos;
	m_pc->m_characterInfo.targetyPos = in_TargetYPos;
	if (m_pc->GetBodyState() == BODYSTATE_STONECURSE_ING)
		m_pc->SetBodyStateTimeInfo(0, 9999, 1);
	if (!MapMove_OtherServer_Part1(in_NAID, in_TargetSvrID))
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcclientupdater.cpp", 0x80b, 4, timeGetTime());
		return 0;
	}
	return 1;
}

// OFFSET: 0x004EB93D
// FUNCTION: fn_05384
bool CPCClientUpdater::MapMove_OtherServer_Part1(unsigned long in_NAID, int in_TargetSvrID)
{
	if (m_pc->m_isValid != 1)
		return false;
	m_pc->AsyncSaveGuildStore(true);
	CSaveAllADBWork* cpDBWork = CObjectRecycleMgr<CSaveAllADBWork>::Instance()->Get();
	if (cpDBWork == NULL)
		return false;
	cpDBWork->Init(CSaveAllADBWork::AFTER_ACTION_MAPMOVE_OTHERSVR, m_pc->GetAccountID(), m_pc->GetCharacterID());
	m_pc->GetDBInfo(3, cpDBWork->m_CharacterData.m_data);
	memcpy_s(cpDBWork->m_CharacterData.m_characterName, sizeof(cpDBWork->m_CharacterData.m_characterName), m_pc->m_characterInfo.characterName, 24);
	m_pc->GetExtendInfo(cpDBWork->m_CharacterData.m_InfoEx2);
	cpDBWork->m_CharacterData.m_bActive = true;
	if (m_pc->m_pcSkill.m_warpInfo.size() != 0)
		cpDBWork->m_WaprpInfoData.SetWarpInfo(m_pc->m_pcSkill.m_warpInfo);
	m_pc->m_pcitemInventoryMgr.GetBodyItemDBFormat(cpDBWork->m_BodyItemData.m_ItemDBFmtBuffer);
	cpDBWork->m_MapMoveOtherSvr.m_NID = in_NAID;
	cpDBWork->m_MapMoveOtherSvr.m_TargetSvrID = in_TargetSvrID;
	cpDBWork->m_BodyItemData.m_bActive = true;
	m_pc->GetEfstListDBFmt_And_UpdateResetFlag(cpDBWork->m_Effect3rd.m_List, true);
	cpDBWork->m_StateData.m_Length = m_pc->GetStateDBFmt(cpDBWork->m_StateData.m_Data, sizeof(cpDBWork->m_StateData.m_Data));
	cpDBWork->m_StateData.m_bActive = true;
	cpDBWork->m_MercenaryData.m_Owner.m_data = m_pc->m_pcBattle.m_Mercenary;
	cpDBWork->m_MercenaryData.m_Owner.m_bActive = true;
	CNpcMercenary* cpMercenary = m_pc->m_pcBattle.GetMercenary();
	if (cpMercenary != NULL)
	{
		m_pc->m_pcBattle.Mercenary_SaveToProxyDB();
		cpDBWork->m_MercenaryData.m_Character.m_Info = m_pc->m_pcBattle.m_Mercenary.m_ProxyDB.m_Info;
		cpDBWork->m_MercenaryData.m_Character.m_EffectLength = m_pc->m_pcBattle.m_Mercenary.m_ProxyDB.m_EffectLength;
		if (m_pc->m_pcBattle.m_Mercenary.m_ProxyDB.m_EffectLength > 0)
			memcpy_s(cpDBWork->m_MercenaryData.m_Character.m_EffectData, 512, m_pc->m_pcBattle.m_Mercenary.m_ProxyDB.m_EffectData, m_pc->m_pcBattle.m_Mercenary.m_ProxyDB.m_EffectLength);
		cpDBWork->m_MercenaryData.m_Character.m_StateLength = m_pc->m_pcBattle.m_Mercenary.m_ProxyDB.m_StateLength;
		if (m_pc->m_pcBattle.m_Mercenary.m_ProxyDB.m_StateLength > 0)
			memcpy_s(cpDBWork->m_MercenaryData.m_Character.m_StateData, 512, m_pc->m_pcBattle.m_Mercenary.m_ProxyDB.m_StateData, m_pc->m_pcBattle.m_Mercenary.m_ProxyDB.m_StateLength);
		if (cpMercenary->GetEffective(EFST_BERSERK, 0) > 0)
			cpDBWork->m_MercenaryData.m_Character.m_Info.hp = 100;
		cpDBWork->m_MercenaryData.m_Character.m_bActive = true;
	}
	if (m_pc->IsStoreOpen())
	{
		m_pc->GetStoreItemDBFormat(cpDBWork->m_StoreItemData.m_ItemDBFmtBuffer);
		cpDBWork->m_StoreItemData.m_storeNumber = m_pc->m_pcitemInventoryMgr.m_storeItem.GetStoreNumber();
		cpDBWork->m_StoreItemData.m_bActive = true;
	}
	if (m_pc->m_pcitemInventoryMgr.m_cartItem.IsCartOn() != 0)
	{
		m_pc->m_pcitemInventoryMgr.GetCartItemDBFormat(cpDBWork->m_CartItemData.m_ItemDBFmtBuffer);
		cpDBWork->m_CartItemData.m_bActive = true;
	}
	m_pc->m_questEvent.Update_Quest_DB();
	m_pc->m_pcSkill.GetSkill3rdDBFormat(cpDBWork->m_Skill);
	m_pc->m_Elemental.GetSaveData(m_pc, cpDBWork->m_ElementalData);
	CPC* pc = m_pc;
	pc->m_pcBattle.m_Homun.GetHomunDBFmt(pc->m_pcBattle.GetMyHomun(), cpDBWork->m_HomunData);
	if (m_pc->m_isChangeShortCutKey != 0)
	{
		cpDBWork->m_ShortCutKeyData.m_bActive = true;
		m_pc->GetShortCutKey(cpDBWork->m_ShortCutKeyData.m_Rotate, cpDBWork->m_ShortCutKeyData.m_Data);
	}
	if (m_pc->m_pcitemInventoryMgr.m_isSwapEquipChanged)
	{
		m_pc->m_pcitemInventoryMgr.GetSwapEquipDBFormat(cpDBWork->m_SwapEquipItemData.m_List);
		cpDBWork->m_SwapEquipItemData.m_bActive = true;
	}
	if (!NAsyncDBMgr::GetObj()->RequestWork(cpDBWork))
	{
		CObjectRecycleMgr<CSaveAllADBWork>::Instance()->Put(cpDBWork);
		return false;
	}
	m_pc->SetEffective(EFST_NOACTION_WAIT, 40000, cpDBWork->GetIdentity(), cpDBWork->GetType(), timeGetTime(), 0);
	return true;
}

// OFFSET: 0x004EBCA4
// FUNCTION: fn_05385
void CPCClientUpdater::MapMove_OtherServer_Part2(unsigned long in_NAID, int in_TargetSvrID)
{
#pragma pack(push, 1)
	struct PACKET_ZH_MAPMOVE_OTHERSVR
	{
		short PacketType;
		unsigned long AID;
		unsigned long GID;
		int AuthCode;
	};
	struct PACKET_ZH_MAPMOVE_ACK
	{
		short PacketType;
		unsigned long AID;
		unsigned long NAID;
		int TargetSvrID;
		unsigned char unknown;
	};
#pragma pack(pop)
	PACKET_ZH_MAPMOVE_OTHERSVR outpacket;
	outpacket.PacketType = HEADER_ZH_SAVECHARINFO;
	outpacket.AID = m_pc->GetAccountID();
	outpacket.GID = m_pc->GetCharacterID();
	outpacket.AuthCode = m_pc->m_characterInfo.AuthCode;
	CCharacterMgr::GetObj()->SendToHServer(14, (const char*)&outpacket);
	m_pc->RemovePet();
	const unsigned long homunID = m_pc->m_pcBattle.m_myHomunID;
	if (homunID != 0)
		CCharacterMgr::GetObj()->SendMsg(m_pc, homunID, CM_SAVE_CHARINFO, m_pc->GetCharacterID(), 0, 0, MSGpar::CVar());
	m_pc->m_pcBattle.RemoveHomun();
	m_pc->m_pcBattle.Mercenary_Release(true);
	m_pc->m_Elemental.Release();
	if (m_pc->IsStoreOpen())
		m_pc->m_pcitemInventoryMgr.m_storeItem.Reset();
	Request request2;
	request2.SetID(17);
	m_pc->OnDispatchClientRequest(&request2);
	m_pc->m_pcClientUpdater.m_disconnectType = 1;
	PACKET_ZH_MAPMOVE_ACK hpacket;
	hpacket.PacketType = HEADER_ZH_MAPMOVE;
	hpacket.AID = m_pc->GetAccountID();
	hpacket.NAID = in_NAID;
	hpacket.TargetSvrID = in_TargetSvrID;
	CCharacterMgr::GetObj()->SendToHServer(15, (const char*)&hpacket);
}

// part 2 (inv40)

#pragma pack(push, 1)
struct PACKET_ZI_ACK_WHISPER
{
	short PacketType;
	unsigned long senderAID;
	char sender[24];
	unsigned char result;
};
struct PACKET_ZC_WHISPER
{
	short PacketType;
	unsigned short PacketLength;
	char sender[24];
	int isAdmin;
};

struct PACKET_ZC_ACK_WHISPER
{
	short PacketType;
	unsigned char result;
};
struct PACKET_SC_NOTIFY_BAN
{
	short PacketType;
	unsigned char ErrorCode;
};
struct PACKET_ZC_CLEAR_DIALOG
{
	short PacketType;
	unsigned long NAID;
};
struct PACKET_ZC_SAY_DIALOG
{
	short PacketType;
	unsigned short PacketLength;
	unsigned long NAID;
};
struct PACKET_ZC_WAIT_DIALOG
{
	short PacketType;
	unsigned long NAID;
};
struct PACKET_ZC_WAIT_DIALOG2
{
	short PacketType;
	unsigned long NAID;
	unsigned char type;
};
struct PACKET_ZC_CLOSE_DIALOG
{
	short PacketType;
	unsigned long NAID;
};
struct PACKET_ZC_NAVIGATION_ACTIVE
{
	short PacketType;
	unsigned char Type;
	unsigned char SetType;
	unsigned char Hide;
	char MapName[16];
	short xPos;
	short yPos;
	short sprIndex;
};
struct PACKET_ZC_MENU_LIST
{
	short PacketType;
	unsigned short PacketLength;
	unsigned long NAID;
};
struct PACKET_ZC_PROGRESS
{
	short PacketType;
	unsigned long color;
	unsigned long time;
};
struct PACKET_ZC_PROGRESS_CANCEL
{
	short PacketType;
};
struct PACKET_ZC_USER_COUNT
{
	short PacketType;
	int count;
};
struct PACKET_ZC_SPIRITS_ATTRIBUTE
{
	short PacketType;
	unsigned long AID;
	short SpritsType;
	short Num;
};
struct PACKET_ZC_MSG_STATE_CHANGE3
{
	short PacketType;
	short index;
	unsigned long AID;
	bool state;
	int remain;
	int val1;
	int val2;
	int val3;
};
struct PACKET_ZH_MOVE_PVPWORLD
{
	short PacketType;
	unsigned long GID;
};
struct PACKET_ZC_ACK_STATUS_GM
{
	short PacketType;
	unsigned char str;
	unsigned char standardStr;
	unsigned char agi;
	unsigned char standardAgi;
	unsigned char vit;
	unsigned char standardVit;
	unsigned char Int;
	unsigned char standardInt;
	unsigned char dex;
	unsigned char standardDex;
	unsigned char luk;
	unsigned char standardLuk;
	short attPower;
	short refiningPower;
	short max_mattPower;
	short min_mattPower;
	short itemdefPower;
	short plusdefPower;
	short mdefPower;
	short plusmdefPower;
	short hitSuccessValue;
	short avoidSuccessValue;
	short plusAvoidSuccessValue;
	short criticalSuccessValue;
	short ASPD;
	short plusASPD;
};
struct PACKET_ZC_BATTLEFIELD_NOTIFY_CAMPINFO
{
	short PacketType;
	unsigned long accountID;
	char name[24];
	short camp;
};
struct PACKET_ZC_MILLENNIUMSHIELD
{
	short PacketType;
	unsigned long AID;
	short num;
	short state;
};
struct PACKET_ZC_SPIRITS
{
	short PacketType;
	unsigned long AID;
	short num;
};
struct PACKET_ZC_SPRITE_CHANGE2
{
	short PacketType;
	unsigned long GID;
	unsigned char type;
	PARAMVALUE value;  // ASB7: 15 bytes, not 11
};
struct PACKET_ZC_STATUS
{
	short PacketType;
	short point;
	unsigned char str;
	unsigned char standardStr;
	unsigned char agi;
	unsigned char standardAgi;
	unsigned char vit;
	unsigned char standardVit;
	unsigned char Int;
	unsigned char standardInt;
	unsigned char dex;
	unsigned char standardDex;
	unsigned char luk;
	unsigned char standardLuk;
	short attPower;
	short refiningPower;
	short max_mattPower;
	short min_mattPower;
	short itemdefPower;
	short plusdefPower;
	short mdefPower;
	short plusmdefPower;
	short hitSuccessValue;
	short avoidSuccessValue;
	short plusAvoidSuccessValue;
	short criticalSuccessValue;
	short ASPD;
	short plusASPD;
};
struct PACKET_ZC_NOTIFY_STANDENTRY7
{
	short PacketType;
	short PacketLength;
	unsigned char objecttype;
	unsigned long GID;
	unsigned long charID;  // the name is ours
	short speed;
	short bodyState;
	short healthState;
	int effectState;
	short job;
	short head;
	PARAMVALUE weapon;  // ASB7: the weapon and the shield, 4 bytes each
	short accessory;
	short accessory2;
	short accessory3;
	short headpalette;
	short bodypalette;
	short headDir;
	short robe;
	unsigned long GUID;
	short GEmblemVer;
	short honor;
	int virtue;
	bool isPKModeON;
	unsigned char sex;
	unsigned char PosDir[3];
	unsigned char xSize;
	unsigned char ySize;
	unsigned char state;
	short clevel;
	short font;
	int maxHP;  // -1: not shown
	int HP;
	unsigned char isBoss;
	short body;
};
struct PACKET_ZC_NOTIFY_NEWENTRY6
{
	short PacketType;
	short PacketLength;
	unsigned char objecttype;
	unsigned long GID;
	unsigned long charID;  // the name is ours
	short speed;
	short bodyState;
	short healthState;
	int effectState;
	short job;
	short head;
	PARAMVALUE weapon;  // ASB7: the weapon and the shield, 4 bytes each
	short accessory;
	short accessory2;
	short accessory3;
	short headpalette;
	short bodypalette;
	short headDir;
	short robe;
	unsigned long GUID;
	short GEmblemVer;
	short honor;
	int virtue;
	bool isPKModeON;
	unsigned char sex;
	unsigned char PosDir[3];
	unsigned char xSize;
	unsigned char ySize;
	short clevel;
	short font;
	int maxHP;  // -1: not shown
	int HP;
	unsigned char isBoss;
	short body;
};
struct PACKET_ZC_NOTIFY_MOVEENTRY8
{
	short PacketType;
	short PacketLength;
	unsigned char objecttype;
	unsigned long GID;
	unsigned long charID;  // the name is ours
	short speed;
	short bodyState;
	short healthState;
	int effectState;
	short job;
	short head;
	PARAMVALUE weapon;  // ASB7: the weapon and the shield, 4 bytes each
	short accessory;
	unsigned long moveStartTime;
	short accessory2;
	short accessory3;
	short headpalette;
	short bodypalette;
	short headDir;
	short robe;
	unsigned long GUID;
	short GEmblemVer;
	short honor;
	int virtue;
	bool isPKModeON;
	unsigned char sex;
	unsigned char MoveData[6];
	unsigned char xSize;
	unsigned char ySize;
	short clevel;
	short font;
	int maxHP;  // -1: not shown
	int HP;
	unsigned char isBoss;
	short body;
};
struct PACKET_ZC_DESTROY_ROOM
{
	short PacketType;
	unsigned long roomID;
};
#pragma pack(pop)

// ASB6 0x45aa1b (name ours): the states a map of type 25 takes away
// 0x49db0e: a member there
// OFFSET: 0x0049DB0E
// FUNCTION: fn_04267
void CPC::ResetEffectiveOfMapType25()
{
	this->ResetEffective(EFST_GENTLETOUCH_CHANGE, 0);
	this->ResetEffective(EFST_GENTLETOUCH_REVITALIZE, 0);
	this->ResetEffective(EFST_STRIKING, 0);
	this->ResetEffective(EFST_ENCHANTBLADE, 0);
	this->ResetEffective(EFST_EPICLESIS, 0);
	this->ResetEffective(EFST_AB_SECRAMENT, 0);
	this->ResetEffective(EFST_RENOVATIO, 0);
	this->ResetEffective(EFST_RUSH_WINDMILL, 0);
	this->ResetEffective(EFST_ECHOSONG, 0);
	this->ResetEffective(EFST_HARMONIZE, 0);
	this->ResetEffective(EFST_SIRCLEOFNATURE, 0);
	this->ResetEffective(EFST_GLOOMYDAY, 0);
	this->ResetEffective(EFST_MOONLIT_SERENADE, 0);
	this->ResetEffective(EFST_SYMPHONY_LOVE, 0);
	this->ResetEffective(EFST_SWING, 0);
	this->ResetEffective(EFST_LERADS_DEW, 0);
	this->ResetEffective(EFST_BEYOND_OF_WARCRY, 0);
	this->ResetEffective(EFST_SONG_OF_MANA, 0);
	this->ResetEffective(EFST_MELODYOFSINK, 0);
	this->ResetEffective(EFST_UNLIMITED_HUMMING_VOICE, 0);
	this->ResetEffective(EFST_SAVAGE_STEAK, 0);
	this->ResetEffective(EFST_COCKTAIL_WARG_BLOOD, 0);
	this->ResetEffective(EFST_MINOR_BBQ, 0);
	this->ResetEffective(EFST_SIROMA_ICE_TEA, 0);
	this->ResetEffective(EFST_DROCERA_HERB_STEAMED, 0);
	this->ResetEffective(EFST_PUTTI_TAILS_NOODLES, 0);
	this->ResetEffective(EFST_REFRESH, 0);
	this->ResetEffective(EFST_GIANTGROWTH, 0);
	this->ResetEffective(EFST_STONEHARDSKIN, 0);
	this->ResetEffective(EFST_VITALITYACTIVATION, 0);
	this->ResetEffective(EFST_ABUNDANCE, 0);
	this->ResetEffective(EFST_EXPIATIO, 0);
	this->ResetEffective(EFST_LAUDAAGNUS, 0);
	this->ResetEffective(EFST_LAUDARAMUS, 0);
	this->ResetEffective(EFST_DANCE_WITH_WUG, 0);
	this->ResetEffective(EFST_FIGHTINGSPIRIT, 0);
	this->ResetEffective(EFST_PARALYSE, 0);
	this->ResetEffective(EFST_LEECHESEND, 0);
	this->ResetEffective(EFST_OBLIVIONCURSE, 0);
	this->ResetEffective(EFST_DEATHHURT, 0);
	this->ResetEffective(EFST_TOXIN, 0);
	this->ResetEffective(EFST_PYREXIA, 0);
	this->ResetEffective(EFST_MAGICMUSHROOM, 0);
	this->ResetEffective(EFST_VENOMBLEED, 0);
	this->ResetEffective(EFST_KYOMU, 0);
	this->ResetEffective(EFST_KAGEMUSYA, 0);
	this->ResetEffective(EFST_ZANGETSU, 0);
	this->ResetEffective(EFST_GENSOU, 0);
	this->ResetEffective(EFST_FLASHKICK, 0);
	this->ResetEffective(EFST_SOULFAIRY, 0);
	this->ResetEffective(EFST_SOULGOLEM, 0);
	this->ResetEffective(EFST_SOULSHADOW, 0);
	this->ResetEffective(EFST_SOULFALCON, 0);
	this->ResetEffective(EFST_CHATTERING, 0);
	this->ResetEffective(EFST_FRESHSHRIMP, 0);
	this->ResetEffective(EFST_PROTECTIONOFSHRIMP, 0);
	this->ResetEffective(EFST_SHRIMP, 0);
	this->ResetEffective(EFST_FRESHSHRIMP, 0);
	this->ResetEffective(EFST_TUNAPARTY, 0);
	this->ResetEffective(EFST_GROOMING, 0);
	this->ResetEffective(EFST_HISS, 0);
	this->ResetEffective(EFST_ARCLOUSEDASH, 0);
}

// ASB6 0x4d5cd5 (name ours): the skills an item gave for one use
// OFFSET: 0x00708081
// FUNCTION: fn_19522
void CPCSkill::DeleteDisposableSkills()
{
	std::vector<unsigned short> skills;
	for (std::map<unsigned short, PC_SKILL_INFO>::const_iterator iter = m_disposableSkill.begin(); iter != m_disposableSkill.end(); ++iter)
		skills.push_back(iter->first);
	for (const unsigned short SKID : skills)
		DeleteSkill(SKID, 1);
}

// OFFSET: 0x004EAFC0
// FUNCTION: fn_05382
int CPCClientUpdater::MapMove(const char* mapName, short xPos, short yPos, unsigned long NAID, int type)
{
	if (m_pc->m_pcClientUpdater.m_disconnectType == 1 || m_pc->m_pcClientUpdater.m_disconnectType == 2)
		return 0;

	if (NAID == 0 && m_pc->m_eventNo != 0)
		g_npcSvr.CancelEvent(m_pc->m_eventNo);
	if (m_pc->m_lastNPCAID != 0)
		m_pc->m_lastNPCAID = 0;
	if (m_pc->m_exchangeItemInfo.AID != 0)
		m_pc->CancelExchangeItem();
	m_pc->CancelMCStore();
	m_pc->CancelBuyingStore();
	m_pc->ClearMail();
	m_pc->m_Open_SeSimpleCashShop = false;
	m_pc->m_pcitemInventoryMgr.CloseRefiningUI();
	if (NAID == m_pc->GetAccountID())
		NAID = 0;
	else
		m_pc->ResetItemScriptEvent();
	m_pc->m_pcSkill.DeleteDisposableSkills();

	std::pair<int, bool> mimRet = CMapInfoMgr::GetObj()->GetZSVRandPlayerEnter(mapName);
	if (!mimRet.second)
		return 0;
	int serverID = mimRet.first;
	if (serverID != g_serverInfo.GetLocalServerID() && !g_serverInfo.IsActive(serverID))
	{
		m_pc->SendZCMsg(MSI_ZONE_MOVE_FAIL);
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcclientupdater.cpp", 2149, "ZSVR(%d) Not Read...", serverID);
		return 0;
	}

	// ASB6 0x4a42d6: a move away from an unanswered battlefield invitation refuses it
	{
		EFFECTIVE_INFO* info = m_pc->GetEffectiveInfo(0x29f);
		if (info != NULL && info->val[1] != 1)
		{
			struct { short PacketType; } init;  // ZC_ENTRY_QUEUE_INIT
			init.PacketType = HEADER_ZC_ENTRY_QUEUE_INIT;
			m_pc->Send(sizeof(init), (const char*)&init);
			switch (info->val[2])
			{
			case 0:
				{
					PACKET_LOBBY_NAME packet = {0};
					packet.PacketType = HEADER_ZI_LOBBY_ADMISSION_REFUSE;
					packet.AID = m_pc->GetAccountID();
					packet.GID = m_pc->GetCharacterID();
					strncpy_s(packet.EntryQueueName, 24, m_pc->m_entryQueueName.c_str(), _TRUNCATE);
					strncpy_s(packet.LobbyName, 24, m_pc->m_lobbyName.c_str(), _TRUNCATE);
					C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
				}
				break;
			case 1:
				{
					PACKET_ENTRY_QUEUE_NAME packet = {0};
					packet.PacketType = HEADER_ZI_ENTRY_QUEUE_ADMISSION_REFUSE;
					packet.AID = m_pc->GetAccountID();
					packet.GID = m_pc->GetCharacterID();
					strncpy_s(packet.EntryQueueName, 24, m_pc->m_entryQueueName.c_str(), _TRUNCATE);
					C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
				}
				break;
			}
		}
	}
	m_pc->SetMapLoadingFlag(1);
	if (serverID == -1)
	{
		CSaveAllADBWork* cpDBWork = CObjectRecycleMgr<CSaveAllADBWork>::Instance()->Get();
		if (cpDBWork == NULL)
			return 0;
		cpDBWork->Init(CSaveAllADBWork::AFTER_ACTION_NONE, m_pc->GetAccountID(), m_pc->GetCharacterID());
		m_pc->GetDBInfo(8, cpDBWork->m_CharacterData.m_data);
		memcpy_s(cpDBWork->m_CharacterData.m_characterName, sizeof(cpDBWork->m_CharacterData.m_characterName),
			m_pc->m_characterInfo.characterName, 24);
		m_pc->GetExtendInfo(cpDBWork->m_CharacterData.m_InfoEx2);
		cpDBWork->m_CharacterData.m_bActive = true;
		if (m_pc->m_pcSkill.m_warpInfo.size() != 0)
			cpDBWork->m_WaprpInfoData.SetWarpInfo(m_pc->m_pcSkill.m_warpInfo);
		m_pc->m_pcitemInventoryMgr.GetBodyItemDBFormat(cpDBWork->m_BodyItemData.m_ItemDBFmtBuffer);
		cpDBWork->m_BodyItemData.m_bActive = true;
		if (m_pc->m_pcitemInventoryMgr.m_cartItem.IsCartOn() != 0)
		{
			m_pc->m_pcitemInventoryMgr.GetCartItemDBFormat(cpDBWork->m_CartItemData.m_ItemDBFmtBuffer);
			cpDBWork->m_CartItemData.m_bActive = true;
		}
		m_pc->m_questEvent.Update_Quest_DB();
		if (!NAsyncDBMgr::GetObj()->RequestWork(cpDBWork))
			CObjectRecycleMgr<CSaveAllADBWork>::Instance()->Put(cpDBWork);
		return 0;
	}

	if (!IsSendable())
		return 1;

	if (strncmp(m_pc->m_characterInfo.mapName, mapName, 16) != 0)
	{
		if (m_pc->GetPVPWinPoint() > 0)
		{
			m_pc->m_pvpWinPoint = 5;
			InstanceCMapResMgr()->DeleteWinPoint(m_pc->m_mapRes, m_pc->GetAccountID());
		}
		m_pc->ClearSearchStoreInfo();
		m_pc->ResetShownNpcs();
		m_pc->ResetEffective(EFST_H_MINE, 0);
		m_pc->ResetEffective(EFST_C_MARKER, 0);
		m_pc->ResetGivenEfst();
		m_pc->SetPVPRanking(0);
		m_pc->m_pvpTotal = 0;
		m_pc->ResetEffective(EFST_CASH_BOSS_ALARM, 0);
		m_pc->m_characterInfo.deadCount = 0;
		m_pc->ResetEffective(EFST_PROPERTYWALK, 0);
		if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), 9) == 0)
			m_pc->ResetEffectState(EFFECTSTATE_SPECIALHIDING);
		if (CMapInfoMgr::GetObj()->GetMapType(mapName) == 25)
			m_pc->ResetEffectiveOfMapType25();
		// ASB6 0x4a4617: the time spent on a listed map
		const int newMapID = CMapInfoMgr::GetObj()->GetMapID(mapName);
		if (CPlayTimeMapLogMgr::GetObj()->IsLogMap(m_pc->m_characterInfo.mapID) == true)
		{
			if (m_pc->GetMapEnterTime() != 0)
			{
				CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CPlayTimeLogDB"));
				CPlayTimeLogDB* playTimeLogDB = static_cast<CPlayTimeLogDB*>(logWork.get());
				if (playTimeLogDB != NULL)
				{
					playTimeLogDB->SetPlayTimeLog(m_pc->m_characterInfo.mapName, m_pc->m_characterInfo.mapID, m_pc->GetCharacterID(),
						m_pc->m_characterInfo.job, (timeGetTime() - m_pc->GetMapEnterTime()) / 1000);
					CAdvancedDBLogMgr::GetObj()->Request(logWork);
					if (CPlayTimeMapLogMgr::GetObj()->IsLogMap(newMapID) == true)
						m_pc->SetMapEnterTime(timeGetTime());
					else
						m_pc->SetMapEnterTime(0);
				}
			}
			else
			{
				m_pc->SetMapEnterTime(timeGetTime());
			}
		}
		else if (CPlayTimeMapLogMgr::GetObj()->IsLogMap(newMapID) == true)
		{
			m_pc->SetMapEnterTime(timeGetTime());
		}
	}

	PACKET_ZC_NOTIFY_VANISH broadcast;
	broadcast.PacketType = HEADER_ZC_NOTIFY_VANISH;
	broadcast.GID = GetAccountID();
	broadcast.type = (type == 3) ? 3 : 0;
	m_pc->MultiCast((char*)&broadcast, 7 , 25);

	if (m_pc->GetEffective(EFST_BDPLAYING, 0))
		m_pc->m_pcSkill.DisappearPlayingSkill();
	if (m_pc->GetEffective(EFST_SG_WARM, 0) || m_pc->GetEffective(EFST_DAURA, 0))
		m_pc->m_pcSkill.DisappearPlayingSkill();
	m_pc->ClearDevotionList();
	m_pc->ResetEffective(EFST_DEVOTION, 0);
	m_pc->ResetEffective(EFST_CLOAKING, 0);
	m_pc->ResetEffective(EFST_CLOAKINGEXCEED, 0);
	m_pc->ResetAllEffective(CActor::RESET_EFST_MAPMOVE);
	m_pc->ResetEffectOfTargetsByMapMove();  // 0x56da63
	SetSendable(0);
	ReleaseEffectState();
	RemoveSectionMgr();
	m_pc->m_scrollItemIndex = 0;
	m_pc->UpdateBattleFieldRespawnPoint2(0, 0);

	CMapRes* oldMapRes = m_pc->m_mapRes;
	if (serverID == g_serverInfo.GetLocalServerID())
	{
		if (!MapMove_SameServer(mapName, xPos, yPos))
			return 0;
		CMapRes* newMapRes = m_pc->m_mapRes;
		m_pc->OnMapMoved();
		if (oldMapRes == newMapRes)
			oldMapRes = NULL;
	}
	else if (!MapMove_OtherServer(serverID, mapName, xPos, yPos, NAID))
		return 0;

	if (oldMapRes != NULL && oldMapRes->IsBattleField())
		static_cast<CBattleFieldMapRes*>(oldMapRes)->DeleteAliveMember(m_pc->GetCampID(), m_pc->GetAccountID());
	SetSendable(1);
	const int GDID = m_pc->m_characterInfo.GuildID;
	if (GDID != 0)
	{
		CZGuildInfo* guild = (CZGuildInfo*)g_ZGuildMgr.SearchGuild(GDID);
		if (guild != NULL)
		{
			if (guild->GetLevel() >= 50 || guild->GetExp() >= INT_MAX)
				m_pc->SendZCMsg(0xd93);
			if (guild->GetMemberExp(m_pc->GetCharacterID()) >= INT_MAX)
				m_pc->SendZCMsg(0xd94);
		}
	}
	SetSendable(0);
	m_pc->SetEffective(EFST_BLOCKING_PLAY, 9999, 1, 0, 0, 0);
	if (m_pc->GetInstantVar(CInstantVar::FRIEND_REQUEST) > 0)
		m_pc->SetInstantVar(CInstantVar::FRIEND_REQUEST, 0);
	return 1;
}

int IsSetting(unsigned int in_Kind);
  // ZoneProcess.cpp, no source

// OFFSET: 0x004EA8D2
// FUNCTION: fn_05368
int CPCClientUpdater::GetHPHealVelocity()
{
	int velocity;
	if (IsSetting(0))
	{
		velocity = 6000;
		if (m_pc->GetState() == CHARACTER_STATE_SIT)
			velocity = 3000;
		if (m_pc->IsMyAgitCase())
			velocity /= 2;
		if (m_pc->GetEffective(EFST_TENSIONRELAX, 0) || m_pc->GetEffective(EFST_BANDING, 0))
			velocity /= 2;
		int rate = m_pc->GetEffective(EFST_GDSKILL_REGENERATION, 0);
		if (rate > 0)
			velocity /= rate;
		if (velocity < 1000)
			velocity = 1000;
	}
	else
	{
		int base = (200 - m_pc->GetVitValue()) * 15 - m_pc->m_characterInfo.clevel * 14;
		if (base < 0)
			base = 100;
		velocity = base - m_pc->m_characterTimeInfo.HPAcceleration * base / 100;
		if (velocity < 100)
			velocity = 100;
		if (m_pc->GetState() == CHARACTER_STATE_SIT)
			velocity /= 2;
		if (m_pc->GetEffective(EFST_MAGNIFICAT, 0))
			velocity /= 2;
	}
	return velocity;
}

// OFFSET: 0x004EAA43
// FUNCTION: fn_05370
int CPCClientUpdater::GetSPHealVelocity()
{
	int velocity;
	if (IsSetting(0))
	{
		velocity = 8000;
		if (m_pc->GetState() == CHARACTER_STATE_SIT)
			velocity = 4000;
		if (m_pc->GetEffective(EFST_MAGNIFICAT, 0))
			velocity /= 2;
		if (m_pc->IsMyAgitCase())
			velocity /= 2;
		int rate = m_pc->GetEffective(EFST_GDSKILL_REGENERATION, 1);
		if (0 < rate)
			velocity /= rate;
		if (m_pc->GetEffective(EFST_EXPLOSIONSPIRITS, 0))
			velocity *= 2;
		if (velocity < 1000)
			velocity = 1000;
	}
	else
	{
		int base = (125 - m_pc->GetIntValue()) * 60;
		if (base < 0)
			base = 100;
		velocity = base - m_pc->m_characterTimeInfo.SPAcceleration * base / 100;
		if (velocity < 100)
			velocity = 100;
		if (m_pc->GetState() == CHARACTER_STATE_SIT)
			velocity /= 2;
		if (m_pc->GetEffective(EFST_MAGNIFICAT, 0))
			velocity /= 2;
	}
	return velocity;
}

// OFFSET: 0x004EACAB
// FUNCTION: fn_05374
void CPCClientUpdater::IncreaseJobPoint(short level)
{
	// the points of the level just reached, not of the next one (2013 0x48a1a6: the table starts at 0x7f0f74; ASB6 0x4a4b2b)
	m_pc->m_characterInfo.jobpoint += g_statpointPerLevel.GetStatpointPerLevel(level) - g_statpointPerLevel.GetStatpointPerLevel(level - 1);
	NotifyParameter(VAR_POINT, m_pc->m_characterInfo.jobpoint);
}

// OFFSET: 0x004EAD1B
// FUNCTION: fn_05375
void CPCClientUpdater::IncreaseSkillPoint(short)
{
	m_pc->m_characterInfo.sppoint++;
	NotifyParameter(VAR_SPPOINT, m_pc->m_characterInfo.sppoint);
}

void CPCClientUpdater::OnWhisper_2(int par1, short len, char* buf)
{
	PACKET_ZI_ACK_WHISPER zhpacket;
	PACKET_ZC_WHISPER outpacket;
	zhpacket.PacketType = HEADER_ZI_ACK_WHISPER;
	zhpacket.senderAID = *(unsigned long*)(par1 + 0x8);
	memcpy_s(zhpacket.sender, sizeof(zhpacket.sender), (char*)(par1 + 0xc), 24);
	if (m_pc->m_characterInfo.isWhisperAcceptable == 0)
		zhpacket.result = 3;
	else if (m_pc->SearchWhisperList(zhpacket.sender))
		zhpacket.result = 2;
	else
	{
		outpacket.PacketType = HEADER_ZC_WHISPER;
		outpacket.PacketLength = len + 0x20;
		memcpy_s(outpacket.sender, sizeof(outpacket.sender), zhpacket.sender, 24);
		outpacket.isAdmin = 0;
		m_pc->Send(0x20, (char*)&outpacket);
		m_pc->Send(len, buf);
		zhpacket.result = 0;
	}
	CCharacterMgr::GetObj()->SendToIServer(0x1f, (char*)&zhpacket);
}

void CPCClientUpdater::OnWhisper(int par1, short len, char* buf)
{
	PACKET_ZI_ACK_WHISPER zhpacket = { 0 };
	PACKET_ZC_WHISPER outpacket;
	zhpacket.PacketType = HEADER_ZI_ACK_WHISPER;
	zhpacket.senderAID = *(unsigned long*)(par1 + 0x8);
	memcpy_s(zhpacket.sender, sizeof(zhpacket.sender), (char*)(par1 + 0xc), 24);
	int isAdmin = g_zoneScript.SearchID((char*)(par1 + 0x24), (MYCHECK_TYPE)0x12);
	if (m_pc->m_characterInfo.isWhisperAcceptable == 0 && isAdmin != 1)
		zhpacket.result = 3;
	else if (m_pc->SearchWhisperList(zhpacket.sender) && isAdmin != 1)
		zhpacket.result = 2;
	else
	{
		outpacket.PacketType = HEADER_ZC_WHISPER;
		outpacket.PacketLength = len + sizeof(outpacket);
		memcpy_s(outpacket.sender, sizeof(outpacket.sender), zhpacket.sender, 24);
		outpacket.isAdmin = isAdmin;
		m_pc->Send(sizeof(outpacket), (char*)&outpacket);
		m_pc->Send(len, buf);
		zhpacket.result = 0;
	}
	CCharacterMgr::GetObj()->SendToIServer(0x1f, (char*)&zhpacket);
}

void CPCClientUpdater::OnWhisperAck(unsigned char result)
{
	PACKET_ZC_ACK_WHISPER outpacket;
	outpacket.PacketType = HEADER_ZC_ACK_WHISPER;
	outpacket.result = result;
	m_pc->Send(3, (char*)&outpacket);
}

// OFFSET: 0x004EAD48
// FUNCTION: fn_05377
void CPCClientUpdater::InitPosition(int xPos, int yPos, unsigned char dir)
{
	m_pc->m_pathInfo.InitPosition(xPos, yPos, dir);
}

int GetMaxStatusValue(short in_Job);
  // PC.cpp

// OFFSET: 0x004EAC82
// FUNCTION: fn_05373
int GetStatusUpgradeCostImpl(int value)
{
	if (value < 100)
		return (value - 1) / 10 + 2;
	return (value - 100) / 5 * 4 + 16;
}

// The points that raising a status by in_Count takes; it stops at the job's highest value or when the points run out.
// OFFSET: 0x004EAB30
// FUNCTION: fn_05371
std::pair<int, int> CPCClientUpdater::GetStatusRaiseCost(int in_StatusID, int in_Count) const
{
	int cost = 0;
	int value = 0;
	switch (in_StatusID)
	{
	case VAR_STR: value = m_pc->m_characterInfo.Str; break;
	case VAR_AGI: value = m_pc->m_characterInfo.Agi; break;
	case VAR_VIT: value = m_pc->m_characterInfo.Vit; break;
	case VAR_INT: value = m_pc->m_characterInfo.Int; break;
	case VAR_DEX: value = m_pc->m_characterInfo.Dex; break;
	case VAR_LUK: value = m_pc->m_characterInfo.Luk; break;
	}
	const CPC* const pc = m_pc;
	const int maxValue = GetMaxStatusValue(pc->m_characterInfo.job);
	for (int i = 1; i <= in_Count; ++i)
	{
		if (maxValue <= value)
			break;
		const int next = GetStatusUpgradeCostImpl(value);
		if (pc->m_characterInfo.jobpoint < next + cost)
			break;
		cost += next;
		++value;
	}
	return std::pair<int, int>(cost, value);
}

// OFFSET: 0x004EABF8
// FUNCTION: fn_05372
int CPCClientUpdater::GetStatusUpgradeCost(int in_type) const
{
	int value;
	switch (in_type)
	{
	case 13:
		value = m_pc->m_characterInfo.Str;
		break;
	case 14:
		value = m_pc->m_characterInfo.Agi;
		break;
	case 15:
		value = m_pc->m_characterInfo.Vit;
		break;
	case 16:
		value = m_pc->m_characterInfo.Int;
		break;
	case 17:
		value = m_pc->m_characterInfo.Dex;
		break;
	case 18:
		value = m_pc->m_characterInfo.Luk;
		break;
	default:
		return 0;
	}
	if (value >= GetMaxStatusValue(m_pc->m_characterInfo.job))
		return 0;
	return GetStatusUpgradeCostImpl(value);
}

// OFFSET: 0x004EE5E1
// FUNCTION: fn_05421
void CPCClientUpdater::ReqStatus()
{
	PACKET_ZC_STATUS outpacket;
	outpacket.PacketType = HEADER_ZC_STATUS;
	outpacket.agi = (unsigned char)m_pc->GetDefaultAgiValue();
	outpacket.dex = (unsigned char)m_pc->GetDefaultDexValue();
	outpacket.Int = (unsigned char)m_pc->GetDefaultIntValue();
	outpacket.luk = (unsigned char)m_pc->GetDefaultLukValue();
	outpacket.str = (unsigned char)m_pc->GetDefaultStrValue();
	outpacket.vit = (unsigned char)m_pc->GetDefaultVitValue();
	outpacket.standardAgi = GetStatusUpgradeCost(VAR_AGI);
	outpacket.standardDex = GetStatusUpgradeCost(VAR_DEX);
	outpacket.standardInt = GetStatusUpgradeCost(VAR_INT);
	outpacket.standardLuk = GetStatusUpgradeCost(VAR_LUK);
	outpacket.standardStr = GetStatusUpgradeCost(VAR_STR);
	outpacket.standardVit = GetStatusUpgradeCost(VAR_VIT);
	outpacket.attPower = m_pc->GetAttPowerOnClient();
	outpacket.refiningPower = m_pc->GetRefiningAttPowerOnClient();
	outpacket.itemdefPower = (short)m_pc->m_pcproperty->m_propertys.statusDef;
	outpacket.plusdefPower = (short)m_pc->m_pcproperty->m_propertys.notifyItemDef;
	outpacket.hitSuccessValue = m_pc->GetAttSucPercentOnClient();
	outpacket.avoidSuccessValue = (short)m_pc->GetAvoidableSucPerOnClient();
	outpacket.plusAvoidSuccessValue = 0;
	outpacket.max_mattPower = m_pc->GetMagicAttMaxPowOnClient();
	outpacket.min_mattPower = m_pc->GetMagicAttMinPowOnClient();
	outpacket.plusmdefPower = (short)m_pc->m_pcproperty->m_propertys.notifyItemMDef;
	outpacket.mdefPower = (short)m_pc->m_pcproperty->m_propertys.statusMDef;
	outpacket.ASPD = (short)m_pc->m_pcproperty->m_propertys.attackMotionTime;
	outpacket.plusASPD = 0;
	outpacket.criticalSuccessValue = (short)m_pc->m_pcproperty->m_propertys.criticalSuccess;
	outpacket.point = m_pc->m_characterInfo.jobpoint;
	m_pc->Send(44, (char *)&outpacket);
	NotifyParameter(VAR_DEX, 0);
	NotifyParameter(VAR_STR, 0);
	NotifyParameter(VAR_INT, 0);
	NotifyParameter(VAR_LUK, 0);
	NotifyParameter(VAR_AGI, 0);
	NotifyParameter(VAR_VIT, 0);
}

// OFFSET: 0x004EC05F
// FUNCTION: fn_05387
void CPCClientUpdater::NotifyBan(unsigned long in_errorCode, int in_type)
{
	PACKET_SC_NOTIFY_BAN outpacket = { 0 };
	outpacket.PacketType = HEADER_SC_NOTIFY_BAN;
	outpacket.ErrorCode = (unsigned char)in_errorCode;
	m_pc->Send(3, (char*)&outpacket);
	if (in_type == 0x2974)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcclientupdater.cpp", 2967, "Notify Ban1 AID : %d, ErrorCount : %d",
			m_pc->GetAccountID(), m_pc->GetErrorCount());
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcclientupdater.cpp", 2968, 4, timeGetTime() - 4000);
	}
	else
	{
		if (in_errorCode < 2 || in_errorCode > 3)
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcclientupdater.cpp", 2979,
				"Notify Ban AID : %d, ErrorCode : %d, ErrorCount : %d", m_pc->GetAccountID(), in_errorCode,
				m_pc->GetErrorCount());
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcclientupdater.cpp", 2983, 4, timeGetTime());
	}
}

// OFFSET: 0x004EDD00
// FUNCTION: fn_05404
void CPCClientUpdater::OnClearDialog(int par1)
{
	PACKET_ZC_CLEAR_DIALOG outpacket = { 0 };
	outpacket.PacketType = HEADER_ZC_CLEAR_DIALOG;
	outpacket.NAID = par1;
	m_pc->Send(6, (char*)&outpacket);
}

// OFFSET: 0x004EE0DC
// FUNCTION: fn_05408
void CPCClientUpdater::OnDialog(int par1, int par2, __int64 par3)
{
	PACKET_ZC_SAY_DIALOG outpacket;
	outpacket.PacketType = HEADER_ZC_SAY_DIALOG;
	outpacket.NAID = par1;
	outpacket.PacketLength = par2 + 8;
	m_pc->Send(8, (char*)&outpacket);
	m_pc->Send(par2, (char*)par3);
}

// OFFSET: 0x004EDFF1
// FUNCTION: fn_05407
void CPCClientUpdater::OnDialog2(unsigned long in_npcAID, __int64 in_msg, int in_Len, int in_Type)
{
	int nSize = in_Len + 10;
	unsigned char* buffer = (unsigned char*)_malloca(nSize);
	NMemoryHelper mHelper(buffer, nSize);
	unsigned char* head = mHelper.Get(9);
	unsigned char* body = mHelper.Get(in_Len);
	memcpy_s(body, in_Len, (void*)in_msg, in_Len);
	*(short*)head = 0x972;
	*(unsigned long*)(head + 4) = in_npcAID;
	*(unsigned char*)(head + 8) = (unsigned char)in_Type;
	*(short*)(head + 2) = (short)mHelper.GetUsedBytes();
	m_pc->Send(mHelper.GetUsedBytes(), (char*)buffer);
	if (buffer != NULL)
		_freea(buffer);
}

// OFFSET: 0x004EE482
// FUNCTION: fn_05416
void CPCClientUpdater::OnWaitDialog(int par1)
{
	PACKET_ZC_WAIT_DIALOG outpacket;
	outpacket.PacketType = HEADER_ZC_WAIT_DIALOG;
	outpacket.NAID = par1;
	m_pc->Send(6, (char*)&outpacket);
}

// OFFSET: 0x004EE456
// FUNCTION: fn_05415
void CPCClientUpdater::OnWaitDialog2(int in_type, int in_npcAID)
{
	PACKET_ZC_WAIT_DIALOG2 outpacket;
	outpacket.PacketType = HEADER_ZC_WAIT_DIALOG2;
	outpacket.NAID = in_npcAID;
	outpacket.type = (unsigned char)in_type;
	m_pc->Send(7, (char*)&outpacket);
}

// OFFSET: 0x004EDD26
// FUNCTION: fn_05405
void CPCClientUpdater::OnCloseDialog(int par1)
{
	PACKET_ZC_CLOSE_DIALOG outpacket;
	outpacket.PacketType = HEADER_ZC_CLOSE_DIALOG;
	outpacket.NAID = par1;
	m_pc->Send(6, (char*)&outpacket);
}

// OFFSET: 0x004EE314
// FUNCTION: fn_05411
void CPCClientUpdater::OnNavigationActive(__int64 par1, int par2, int par3)
{
	PACKET_ZC_NAVIGATION_ACTIVE outpacket = { 0 };
	const unsigned char* in = (const unsigned char*)par1;  // the inter-server request: the map name first
	outpacket.PacketType = HEADER_ZC_NAVIGATION_ACTIVE;
	outpacket.Type = in[0x10];
	outpacket.SetType = in[0x11];
	outpacket.Hide = in[0x12];
	memcpy_s(outpacket.MapName, sizeof(outpacket.MapName), in, 16);
	outpacket.xPos = *(const short*)(in + 0x14);
	outpacket.yPos = *(const short*)(in + 0x16);
	if (outpacket.Type == 3)
		outpacket.sprIndex = (short)g_monParameter.GetJobID(std::string((const char*)(in + 0x18)));
	else
		outpacket.sprIndex = 1002;
	m_pc->Send(0x1b, (char*)&outpacket);
}

// OFFSET: 0x004EE2D2
// FUNCTION: fn_05410
void CPCClientUpdater::OnMenuList(int par1, int par2, __int64 par3)
{
	PACKET_ZC_MENU_LIST outpacket;
	outpacket.PacketType = HEADER_ZC_MENU_LIST;
	outpacket.PacketLength = par2 + 8;
	outpacket.NAID = par1;
	m_pc->Send(8, (char*)&outpacket);
	m_pc->Send(par2, (char*)par3);
}

// OFFSET: 0x004EE3E5
// FUNCTION: fn_05413
void CPCClientUpdater::OnProgress(unsigned long color, unsigned long time)
{
	PACKET_ZC_PROGRESS packet;
	packet.PacketType = HEADER_ZC_PROGRESS;
	packet.color = color;
	packet.time = time;
	m_pc->m_isProgress = true;
	m_pc->Send(10, (char*)&packet);
}

// OFFSET: 0x004EE3C8
// FUNCTION: fn_05412
void CPCClientUpdater::OnPorgressCancel()
{
	PACKET_ZC_PROGRESS_CANCEL packet;
	packet.PacketType = HEADER_ZC_PROGRESS_CANCEL;
	m_pc->Send(2, (char*)&packet);
}

// OFFSET: 0x004EE430
// FUNCTION: fn_05414
void CPCClientUpdater::OnUserCount(int par1)
{
	PACKET_ZC_USER_COUNT outpacket;
	outpacket.PacketType = HEADER_ZC_USER_COUNT;
	outpacket.count = par1;
	m_pc->Send(6, (char*)&outpacket);
}

// OFFSET: 0x004EDCC4
// FUNCTION: fn_05403
void CPCClientUpdater::OnChat(CCharacter* character, int par1, char* buf)
{
	if (character->GetType() == PC_TYPE && !m_pc->SearchWhisperList(((CPC*)character)->m_characterInfo.characterName))
		m_pc->Send(par1, buf);
}

// OFFSET: 0x004EE55D
// FUNCTION: fn_05419
void CPCClientUpdater::ReleaseEffectState()
{
	int state = m_pc->GetEffectState();
	if (state & 1)
		m_pc->ResetEffectState(EFFECTSTATE_SIGHT);
	if (state & 2)
		m_pc->ResetEffectState(EFFECTSTATE_BURROW);
	if (state & 4)
		m_pc->ResetEffectState((EFFECTSTATE_HIDING | EFFECTSTATE_FOOTPRINT));
	if (state & 0x2000)
		m_pc->ResetEffectState(EFFECTSTATE_RUWACH);
}

// OFFSET: 0x004ED611
// FUNCTION: fn_05397
void CPCClientUpdater::NotifySpiritsInfo(CPC* other)
{
	if (other == NULL)
		return;
	if (0 < m_pc->m_pcSkill.GetNumOfSpirits())
	{
		PACKET_ZC_SPIRITS outpacket;
		outpacket.PacketType = HEADER_ZC_SPIRITS;
		outpacket.AID = m_pc->GetAccountID();
		outpacket.num = m_pc->m_pcSkill.GetNumOfSpirits();
		other->Send(8, (char*)&outpacket);
	}
	if (0 < m_pc->m_pcSkill.GetNumOfCharms())
	{
		PACKET_ZC_SPIRITS_ATTRIBUTE outpacket = { 0 };
		outpacket.PacketType = HEADER_ZC_SPIRITS_ATTRIBUTE;
		outpacket.AID = m_pc->GetAccountID();
		outpacket.SpritsType = (short)m_pc->m_pcSkill.GetSpiritsType();
		outpacket.Num = m_pc->m_pcSkill.GetNumOfCharms();
		other->Send(10, (char*)&outpacket);
	}
	if (m_pc->m_pcSkill.GetNumOfSouls() > 0)
	{
		PACKET_ZC_SPIRITS outpacket = { 0 };
		outpacket.PacketType = HEADER_ZC_SPIRITS;
		outpacket.AID = m_pc->GetAccountID();
		outpacket.num = (short)m_pc->m_pcSkill.GetNumOfSouls();
		other->Send(8, (char*)&outpacket);
	}
}

// OFFSET: 0x004ED716
// FUNCTION: fn_05398
void CPCClientUpdater::NotifySpriteChange(CPC* other, int type, PARAMVALUE value)
{
	if (other != NULL)
	{
		PACKET_ZC_SPRITE_CHANGE2 outpacket;
		outpacket.PacketType = HEADER_ZC_SPRITE_CHANGE2;
		outpacket.GID = GetAccountID();
		outpacket.type = (unsigned char)type;
		outpacket.value = value;
		other->Send(sizeof(outpacket), (char*)&outpacket);
		if (type == 0)
			other->MultiCast((char*)&outpacket, sizeof(outpacket));
	}
}

// OFFSET: 0x004ED782
// FUNCTION: fn_05399
void CPCClientUpdater::NotifyStatuePlusInfo()
{
	STATUS* plus = g_StatusPlusnfoByJLV.GetResultPlusStatusInfo(m_pc->m_characterInfo.job,
		(unsigned char)m_pc->m_characterInfo.joblevel, m_pc->m_characterInfo.neverDie);
	m_pc->m_plusStatusByJob.Dex = plus->Dex;
	m_pc->m_plusStatusByJob.Str = plus->Str;
	m_pc->m_plusStatusByJob.Int = plus->Int;
	m_pc->m_plusStatusByJob.Luk = plus->Luk;
	m_pc->m_plusStatusByJob.Agi = plus->Agi;
	m_pc->m_plusStatusByJob.Vit = plus->Vit;
	NotifyParameter(VAR_DEX, 0);
	NotifyParameter(VAR_STR, 0);
	NotifyParameter(VAR_INT, 0);
	NotifyParameter(VAR_LUK, 0);
	NotifyParameter(VAR_AGI, 0);
	NotifyParameter(VAR_VIT, 0);
}

// OFFSET: 0x004EE4A8
// FUNCTION: fn_05417
void CPCClientUpdater::PCDataMoveToPVP()
{
	PACKET_ZH_MOVE_PVPWORLD outpacket;
	outpacket.PacketType = HEADER_ZH_MOVE_PVPWORLD;
	outpacket.GID = GetCharacterID();
	CCharacterMgr::GetObj()->SendToHServer(6, (char*)&outpacket);
}

// OFFSET: 0x004EA60F
// FUNCTION: fn_05359
void CPCClientUpdater::AckStatusToGM(CPC* other)
{
	PACKET_ZC_ACK_STATUS_GM outpacket;
	outpacket.PacketType = HEADER_ZC_ACK_STATUS_GM;
	outpacket.agi = (unsigned char)m_pc->GetDefaultAgiValue();
	outpacket.dex = (unsigned char)m_pc->GetDefaultDexValue();
	outpacket.Int = (unsigned char)m_pc->GetDefaultIntValue();
	outpacket.luk = (unsigned char)m_pc->GetDefaultLukValue();
	outpacket.str = (unsigned char)m_pc->GetDefaultStrValue();
	outpacket.vit = (unsigned char)m_pc->GetDefaultVitValue();
	outpacket.standardAgi = GetStatusUpgradeCost(VAR_AGI);
	outpacket.standardDex = GetStatusUpgradeCost(VAR_DEX);
	outpacket.standardInt = GetStatusUpgradeCost(VAR_INT);
	outpacket.standardLuk = GetStatusUpgradeCost(VAR_LUK);
	outpacket.standardStr = GetStatusUpgradeCost(VAR_STR);
	outpacket.standardVit = GetStatusUpgradeCost(VAR_VIT);
	outpacket.attPower = m_pc->GetAttPowerOnClient();
	outpacket.refiningPower = m_pc->GetRefiningAttPowerOnClient();
	outpacket.itemdefPower = (short)m_pc->m_pcproperty->m_propertys.statusDef;
	outpacket.plusdefPower = (short)m_pc->m_pcproperty->m_propertys.notifyItemDef;
	outpacket.hitSuccessValue = m_pc->GetAttSucPercentOnClient();
	outpacket.avoidSuccessValue = (short)m_pc->GetAvoidableSucPerOnClient();
	outpacket.plusAvoidSuccessValue = 0;
	outpacket.max_mattPower = m_pc->GetMagicAttMaxPowOnClient();
	outpacket.min_mattPower = m_pc->GetMagicAttMinPowOnClient();
	outpacket.plusmdefPower = (short)m_pc->m_pcproperty->m_propertys.notifyItemMDef;
	outpacket.mdefPower = (short)m_pc->m_pcproperty->m_propertys.statusMDef;
	outpacket.ASPD = (short)m_pc->m_pcproperty->m_propertys.attackMotionTime;
	outpacket.plusASPD = 0;
	outpacket.criticalSuccessValue = (short)m_pc->m_pcproperty->m_propertys.criticalSuccess;
	other->Send(0x2a, (char*)&outpacket);
}

// OFFSET: 0x004EE7A1
// FUNCTION: fn_05422
void CPCClientUpdater::RestartAtCampBase(unsigned long npcAID)
{
	short camp = 1;
	if (0 != m_pc->m_battleFieldInfo.xPos2 && 0 != m_pc->m_battleFieldInfo.yPos2)
	{
		int dx1 = m_pc->m_battleFieldInfo.xPos1 - m_pc->m_pathInfo.m_moveInfo.xPos;
		int dy1 = m_pc->m_battleFieldInfo.yPos1 - m_pc->m_pathInfo.m_moveInfo.yPos;
		int distance1 = (int)sqrt((float)(dx1 * dx1 + dy1 * dy1));
		int dx2 = m_pc->m_battleFieldInfo.xPos2 - m_pc->m_pathInfo.m_moveInfo.xPos;
		int dy2 = m_pc->m_battleFieldInfo.yPos2 - m_pc->m_pathInfo.m_moveInfo.yPos;
		int distance2 = (int)sqrt((float)(dx2 * dx2 + dy2 * dy2));
		if (distance2 <= distance1)
			camp = 2;
	}
	m_pc->DisableAllCommand();
	if (2 == camp)
		MapMove(m_pc->m_characterInfo.mapName, m_pc->m_battleFieldInfo.xPos2, m_pc->m_battleFieldInfo.yPos2, npcAID, 0);
	else
		MapMove(m_pc->m_characterInfo.mapName, m_pc->m_battleFieldInfo.xPos1, m_pc->m_battleFieldInfo.yPos1, npcAID, 0);
}

// OFFSET: 0x004EC12E
// FUNCTION: fn_05388
void CPCClientUpdater::NotifyBattleFieldCampInfo(CPC* other)
{
	if (m_pc->IsBattleFieldMode())
	{
		PACKET_ZC_BATTLEFIELD_NOTIFY_CAMPINFO packet;
		memset(&packet, 0, sizeof(packet));
		packet.PacketType = HEADER_ZC_BATTLEFIELD_NOTIFY_CAMPINFO;
		packet.accountID = m_pc->GetAccountID();
		strncpy(packet.name, m_pc->m_characterInfo.characterName, 24);
		char campID = m_pc->GetCampID();
		if (campID == 'A')
			packet.camp = 1;
		else if (campID == 'B')
			packet.camp = 2;
		other->Send(0x20, (char*)&packet);
	}
}

void TransformFloatPosCellPos(float in_Pos, int& out_Cell, int& out_Sub);  // PC.cpp

namespace {
// written out in the entry packets, where EncodePosDir isn't called
__forceinline void EncodePosDirInline(int in_X, int in_Y, int in_Dir, unsigned char* out_Buf)
{
	out_Buf[0] = (unsigned char)(in_X >> 2);
	out_Buf[1] = (unsigned char)((in_X << 6) | ((in_Y >> 4) & 0x3f));
	out_Buf[2] = (unsigned char)((in_Y << 4) | (in_Dir & 0xf));
}

// 0x4ee8ec
// OFFSET: 0x004EE8EC
// FUNCTION: fn_05424
void SendPacket_ZC_NOTIFY_MOVEENTRY8(CPC* in_pToPlayer, CPC* in_pNewPlayer)
{
	std::string CharName(in_pNewPlayer->m_characterInfo.characterName);
	const unsigned int size = sizeof(PACKET_ZC_NOTIFY_MOVEENTRY8) + CharName.size();
	PACKET_ZC_NOTIFY_MOVEENTRY8* packet = (PACKET_ZC_NOTIFY_MOVEENTRY8*)_malloca(size);
	if (packet != NULL)
	{
		packet->PacketType = 0x9fd;
		packet->objecttype = (unsigned char)in_pNewPlayer->GetClientType();
		packet->GID = in_pNewPlayer->GetAccountID();
		packet->charID = in_pNewPlayer->GetCharacterID();
		packet->job = in_pNewPlayer->m_characterInfo.job;
		packet->sex = in_pNewPlayer->m_characterInfo.sex;
		packet->speed = (short)in_pNewPlayer->GetSpeed();
		packet->moveStartTime = in_pNewPlayer->m_pathInfo.m_moveInfo.LastTime;
		packet->xSize = in_pNewPlayer->m_characterInfo.xSize;
		packet->ySize = in_pNewPlayer->m_characterInfo.ySize;
		packet->head = in_pNewPlayer->m_characterInfo.head;
		packet->body = in_pNewPlayer->m_characterInfo.bodyStyle;
		packet->weapon = in_pNewPlayer->m_characterInfo.weapon;
		packet->accessory = in_pNewPlayer->m_characterInfo.accessory;
		packet->bodyState = in_pNewPlayer->GetBodyState();
		packet->healthState = in_pNewPlayer->GetHealthState();
		packet->effectState = in_pNewPlayer->GetEffectState();
		packet->isPKModeON = in_pNewPlayer->IsPKModeON() != 0;
		packet->headpalette = in_pNewPlayer->m_characterInfo.headpalette;
		packet->bodypalette = in_pNewPlayer->m_characterInfo.bodypalette;
		packet->accessory2 = in_pNewPlayer->m_characterInfo.accessory2;
		packet->accessory3 = in_pNewPlayer->m_characterInfo.accessory3;
		packet->headDir = in_pNewPlayer->m_characterInfo.headDir;
		packet->robe = in_pNewPlayer->m_characterInfo.robe;
		packet->GUID = in_pNewPlayer->m_characterInfo.GuildID;
		packet->honor = (short)in_pNewPlayer->m_characterInfo.honor;
		packet->virtue = in_pNewPlayer->m_characterInfo.virtue;
		packet->clevel = in_pNewPlayer->m_characterInfo.clevel;
		packet->font = in_pNewPlayer->m_characterInfo.font;
		if (in_pToPlayer->IsItPossible(0x31) == 1
			&& (in_pToPlayer->IsTarget(in_pNewPlayer, 0) == 1 || in_pNewPlayer->IsTarget(in_pToPlayer, 0) == 1))
		{
			packet->maxHP = in_pNewPlayer->GetMaxHP();
			packet->HP = in_pNewPlayer->m_HPAmount;
		}
		else
		{
			packet->maxHP = -1;  // the player doesn't see the life bar
			packet->HP = -1;
		}
		packet->isBoss = 0;
		CGuild* guild = g_ZGuildMgr.SearchGuild(packet->GUID);
		if (guild != NULL)
			packet->GEmblemVer = (short)guild->GetEmblemVersion();
		else
		{
			in_pNewPlayer->m_characterInfo.GuildID = 0;
			packet->GEmblemVer = 0;
		}

		int dir = 0;
		float x = 0.0f;
		float y = 0.0f;
		in_pNewPlayer->m_pathInfo.GetPos(in_pNewPlayer->GetSpeed(), timeGetTime(), x, y, dir);
		int xPos = 0;
		int yPos = 0;
		int xsubcell = 0;
		int ysubcell = 0;
		TransformFloatPosCellPos(x, xPos, xsubcell);
		TransformFloatPosCellPos(y, yPos, ysubcell);
		EncodeSrcDst(xPos, yPos, in_pNewPlayer->m_pathInfo.m_moveInfo.dxPos, in_pNewPlayer->m_pathInfo.m_moveInfo.dyPos,
			xsubcell, ysubcell, packet->MoveData);
		memcpy_s(packet + 1, size - sizeof(PACKET_ZC_NOTIFY_MOVEENTRY8), CharName.c_str(), CharName.size());
		packet->PacketLength = (short)size;
		in_pToPlayer->Send(packet->PacketLength, (char*)packet);
		_freea(packet);
	}
}

// 0x4eebff
// OFFSET: 0x004EEBFF
// FUNCTION: fn_05425
void SendPacket_ZC_NOTIFY_NEWENTRY6(CPC* in_pToPlayer, CPC* in_pNewPlayer, unsigned long in_AID, int in_effectState,
	bool in_isPKModeON, unsigned long in_GUID, short in_GEmblemVer)
{
	std::string CharName(in_pNewPlayer->m_characterInfo.characterName);
	const unsigned int size = sizeof(PACKET_ZC_NOTIFY_NEWENTRY6) + CharName.size();
	PACKET_ZC_NOTIFY_NEWENTRY6* packet = (PACKET_ZC_NOTIFY_NEWENTRY6*)_malloca(size);
	if (packet == NULL)
		return;
	packet->PacketType = 0x9fe;
	packet->objecttype = (unsigned char)in_pNewPlayer->GetClientType();
	packet->GID = in_AID;
	packet->charID = in_pNewPlayer->GetCharacterID();
	packet->job = in_pNewPlayer->m_characterInfo.job;
	packet->sex = in_pNewPlayer->m_characterInfo.sex;
	packet->speed = (short)in_pNewPlayer->GetSpeed();
	packet->xSize = in_pNewPlayer->m_characterInfo.xSize;
	packet->ySize = in_pNewPlayer->m_characterInfo.ySize;
	packet->head = in_pNewPlayer->m_characterInfo.head;
	packet->body = in_pNewPlayer->m_characterInfo.bodyStyle;
	packet->weapon = in_pNewPlayer->m_characterInfo.weapon;
	packet->accessory = in_pNewPlayer->m_characterInfo.accessory;
	packet->bodyState = in_pNewPlayer->GetBodyState();
	packet->healthState = in_pNewPlayer->GetHealthState();
	packet->robe = in_pNewPlayer->m_characterInfo.robe;
	packet->effectState = in_effectState;
	packet->isPKModeON = in_isPKModeON;
	packet->headpalette = in_pNewPlayer->m_characterInfo.headpalette;
	packet->bodypalette = in_pNewPlayer->m_characterInfo.bodypalette;
	packet->accessory2 = in_pNewPlayer->m_characterInfo.accessory2;
	packet->accessory3 = in_pNewPlayer->m_characterInfo.accessory3;
	packet->headDir = in_pNewPlayer->m_characterInfo.headDir;
	packet->GUID = in_GUID;
	packet->GEmblemVer = in_GEmblemVer;
	packet->honor = (short)in_pNewPlayer->m_characterInfo.honor;
	packet->virtue = in_pNewPlayer->m_characterInfo.virtue;
	packet->clevel = in_pNewPlayer->m_characterInfo.clevel;
	packet->font = in_pNewPlayer->m_characterInfo.font;
	if (in_pToPlayer->IsItPossible(0x31) == 1
		&& (in_pToPlayer->IsTarget(in_pNewPlayer, 0) == 1 || in_pNewPlayer->IsTarget(in_pToPlayer, 0) == 1))
	{
		packet->maxHP = in_pNewPlayer->GetMaxHP();
		packet->HP = in_pNewPlayer->m_HPAmount;
	}
	else
	{
		packet->maxHP = -1;  // the player doesn't see the life bar
		packet->HP = -1;
	}
	packet->isBoss = 0;
	EncodePosDirInline(in_pNewPlayer->m_pathInfo.m_moveInfo.xPos, in_pNewPlayer->m_pathInfo.m_moveInfo.yPos,
		in_pNewPlayer->m_pathInfo.m_moveInfo.dir, packet->PosDir);
	memcpy_s(packet + 1, size - sizeof(PACKET_ZC_NOTIFY_NEWENTRY6), CharName.c_str(), CharName.size());
	packet->PacketLength = (short)size;
	in_pToPlayer->Send(packet->PacketLength, (char*)packet);
	_freea(packet);
}

// 0x4eee78
// OFFSET: 0x004EEE78
// FUNCTION: fn_05426
void SendPacket_ZC_NOTIFY_STANDENTRY7(CPC* in_pToPlayer, CPC* in_pNewPlayer, unsigned char in_state,
	unsigned long in_GUID, short in_GEmblemVer)
{
	std::string CharName(in_pNewPlayer->m_characterInfo.characterName);
	const unsigned int size = sizeof(PACKET_ZC_NOTIFY_STANDENTRY7) + CharName.size();
	PACKET_ZC_NOTIFY_STANDENTRY7* packet = (PACKET_ZC_NOTIFY_STANDENTRY7*)_malloca(size);
	if (packet == NULL)
		return;
	packet->PacketType = 0x9ff;
	packet->objecttype = (unsigned char)in_pNewPlayer->GetClientType();
	packet->GID = in_pNewPlayer->GetAccountID();
	packet->charID = in_pNewPlayer->GetCharacterID();
	packet->job = in_pNewPlayer->m_characterInfo.job;
	packet->sex = in_pNewPlayer->m_characterInfo.sex;
	packet->speed = (short)in_pNewPlayer->GetSpeed();
	packet->xSize = in_pNewPlayer->m_characterInfo.xSize;
	packet->ySize = in_pNewPlayer->m_characterInfo.ySize;
	packet->head = in_pNewPlayer->m_characterInfo.head;
	packet->body = in_pNewPlayer->m_characterInfo.bodyStyle;
	packet->weapon = in_pNewPlayer->m_characterInfo.weapon;
	packet->accessory = in_pNewPlayer->m_characterInfo.accessory;
	packet->bodyState = in_pNewPlayer->GetBodyState();
	packet->healthState = in_pNewPlayer->GetHealthState();
	packet->robe = in_pNewPlayer->m_characterInfo.robe;
	packet->effectState = in_pNewPlayer->GetEffectState();
	packet->state = in_state;
	packet->isPKModeON = in_pNewPlayer->IsPKModeON() != 0;
	packet->headpalette = in_pNewPlayer->m_characterInfo.headpalette;
	packet->bodypalette = in_pNewPlayer->m_characterInfo.bodypalette;
	packet->accessory2 = in_pNewPlayer->m_characterInfo.accessory2;
	packet->accessory3 = in_pNewPlayer->m_characterInfo.accessory3;
	packet->headDir = in_pNewPlayer->m_characterInfo.headDir;
	packet->GUID = in_GUID;
	packet->GEmblemVer = in_GEmblemVer;
	packet->honor = (short)in_pNewPlayer->m_characterInfo.honor;
	packet->virtue = in_pNewPlayer->m_characterInfo.virtue;
	packet->clevel = in_pNewPlayer->m_characterInfo.clevel;
	packet->font = in_pNewPlayer->m_characterInfo.font;
	if (in_pToPlayer->IsItPossible(0x31) == 1
		&& (in_pToPlayer->IsTarget(in_pNewPlayer, 0) == 1 || in_pNewPlayer->IsTarget(in_pToPlayer, 0) == 1))
	{
		packet->maxHP = in_pNewPlayer->GetMaxHP();
		packet->HP = in_pNewPlayer->m_HPAmount;
	}
	else
	{
		packet->maxHP = -1;  // the player doesn't see the life bar
		packet->HP = -1;
	}
	packet->isBoss = 0;
	EncodePosDirInline(in_pNewPlayer->m_pathInfo.m_moveInfo.xPos, in_pNewPlayer->m_pathInfo.m_moveInfo.yPos,
		in_pNewPlayer->m_pathInfo.m_moveInfo.dir, packet->PosDir);
	memcpy_s(packet + 1, size - sizeof(PACKET_ZC_NOTIFY_STANDENTRY7), CharName.c_str(), CharName.size());
	packet->PacketLength = (short)size;
	in_pToPlayer->Send(packet->PacketLength, (char*)packet);
	_freea(packet);
}

}

// the emblem version of the player's guild; the ID of a guild that is gone becomes 0
// OFFSET: 0x004ED8F5
// FUNCTION: fn_05402
void CPCClientUpdater::NotifyUpdateInfo(CPC* other)
{
	if (m_pc->GetEffectState() & EFFECTSTATE_SPECIALHIDING)
		return;

	switch (m_pc->m_neighborCache.GetUpdateInfo(m_pc, other))
	{
	case 0:
		SendPacket_ZC_NOTIFY_MOVEENTRY8(other, m_pc);
		NotifyOptionalInfo(other, 0);
		break;
	case 3:
	{
		const unsigned long GUID = m_pc->m_characterInfo.GuildID;
		short GEmblemVer;
		CGuild* guild = g_ZGuildMgr.SearchGuild(GUID);
		if (guild != NULL)
			GEmblemVer = (short)guild->GetEmblemVersion();
		else
		{
			m_pc->m_characterInfo.GuildID = 0;
			GEmblemVer = 0;
		}
		other->RemoveToldPlayer(GetAccountID());  // 0x4edb7c: the other one's list forgets this player, not the reverse
		SendPacket_ZC_NOTIFY_NEWENTRY6(other, m_pc, m_pc->GetAccountID(), m_pc->GetEffectState(),
			m_pc->IsPKModeON() != 0, GUID, GEmblemVer);
		NotifyOptionalInfo(other, 3);
		break;
	}
	case 1:
	{
		const unsigned long GUID = m_pc->m_characterInfo.GuildID;
		short GEmblemVer;
		CGuild* guild = g_ZGuildMgr.SearchGuild(GUID);
		if (guild != NULL)
			GEmblemVer = (short)guild->GetEmblemVersion();
		else
		{
			m_pc->m_characterInfo.GuildID = 0;
			GEmblemVer = 0;
		}
		SendPacket_ZC_NOTIFY_STANDENTRY7(other, m_pc, 0, GUID, GEmblemVer);
		unsigned long roomID = m_pc->GetRoomID();
		if (roomID != 0 && g_roomMgr.GetOwner(roomID) == GetAccountID())
			CCharacterMgr::GetObj()->SendMsg(m_pc, other->GetAccountID(), CM_ROOM_NEWENTRY, roomID, 0, 0, MSGpar::CVar());
		if (m_pc->IsMCStoreOpen())
			m_pc->NotifyMCStore(other->GetAccountID());
		if (m_pc->m_pcitemInventoryMgr.m_BuyingStore.IsStoreOpen())
			m_pc->m_pcitemInventoryMgr.NotifyByingStoreEntry(other->GetAccountID());
		m_pc->RemoveToldPlayer(other->GetAccountID());
		NotifyOptionalInfo(other, 1);
		break;
	}
	case 5:
	{
		const unsigned long GUID = m_pc->m_characterInfo.GuildID;
		short GEmblemVer;
		CGuild* guild = g_ZGuildMgr.SearchGuild(GUID);
		if (guild != NULL)
			GEmblemVer = (short)guild->GetEmblemVersion();
		else
		{
			m_pc->m_characterInfo.GuildID = 0;
			GEmblemVer = 0;
		}
		SendPacket_ZC_NOTIFY_STANDENTRY7(other, m_pc, 1, GUID, GEmblemVer);
		unsigned long roomID = m_pc->GetRoomID();
		if (roomID != 0 && g_roomMgr.GetOwner(roomID) == GetAccountID())
			CCharacterMgr::GetObj()->SendMsg(m_pc, other->GetAccountID(), CM_ROOM_NEWENTRY, roomID, 0, 0, MSGpar::CVar());
		NotifyOptionalInfo(other, 5);
		break;
	}
	case 6:
	{
		const unsigned long GUID = m_pc->m_characterInfo.GuildID;
		short GEmblemVer;
		CGuild* guild = g_ZGuildMgr.SearchGuild(GUID);
		if (guild != NULL)
			GEmblemVer = (short)guild->GetEmblemVersion();
		else
		{
			m_pc->m_characterInfo.GuildID = 0;
			GEmblemVer = 0;
		}
		SendPacket_ZC_NOTIFY_STANDENTRY7(other, m_pc, 2, GUID, GEmblemVer);
		unsigned long roomID = m_pc->GetRoomID();
		if (roomID != 0 && g_roomMgr.GetOwner(roomID) == GetAccountID())
			CCharacterMgr::GetObj()->SendMsg(m_pc, other->GetAccountID(), CM_ROOM_NEWENTRY, roomID, 0, 0, MSGpar::CVar());
		if (m_pc->IsMCStoreOpen())
			m_pc->NotifyMCStore(other->GetAccountID());
		if (m_pc->m_pcitemInventoryMgr.m_BuyingStore.IsStoreOpen())
			m_pc->m_pcitemInventoryMgr.NotifyByingStoreEntry(other->GetAccountID());
		NotifyOptionalInfo(other, 6);
		break;
	}
	case 4:
	{
		unsigned long roomID = m_pc->GetRoomID();
		if (roomID != 0 && g_roomMgr.GetOwner(roomID) == GetAccountID())
		{
			PACKET_ZC_DESTROY_ROOM packet;
			packet.PacketType = HEADER_ZC_DESTROY_ROOM;
			packet.roomID = roomID;
			CCharacterMgr::GetObj()->SendMsg(m_pc, other->GetAccountID(), CM_DESTROY_ROOM, roomID, 6, (int)&packet,
				MSGpar::CVar());
		}
		PACKET_ZC_NOTIFY_VANISH outpacket;
		outpacket.PacketType = HEADER_ZC_NOTIFY_VANISH;
		outpacket.GID = GetAccountID();
		outpacket.type = 0;
		other->Send(7, (char*)&outpacket);
		m_pc->RemoveToldPlayer(other->GetAccountID());
		break;
	}
	}
}

void CPCClientUpdater::NotifyMillenniumShieldInfo(CPC* other, short state)
{
	if (other != NULL)
	{
		int num = (int)m_pc->m_pcSkill.m_millenniumShieldList.size();
		if (num > 0)
		{
			PACKET_ZC_MILLENNIUMSHIELD outpacket;
			outpacket.PacketType = HEADER_ZC_MILLENNIUMSHIELD;
			outpacket.AID = m_pc->GetAccountID();
			outpacket.state = state;
			outpacket.num = (short)num;
			other->Send(10, (char*)&outpacket);
		}
	}
}

void CPCClientUpdater::NotifyForceOfVanguardInfo(CPC* other, short state)
{
	if (other != NULL)
	{
		int num = (int)m_pc->m_pcSkill.m_forceOfVanguard.size();
		if (num > 0)
		{
			PACKET_ZC_MILLENNIUMSHIELD outpacket;
			outpacket.PacketType = HEADER_ZC_MILLENNIUMSHIELD;
			outpacket.AID = m_pc->GetAccountID();
			outpacket.state = state;
			outpacket.num = (short)num;
			other->Send(10, (char*)&outpacket);
		}
	}
}

// OFFSET: 0x004ECE0D
// FUNCTION: fn_05392
void CPCClientUpdater::NotifyShieldInfo(CPC* other)
{
	int millennium = (int)m_pc->m_pcSkill.m_millenniumShieldList.size();
	int vanguard = (int)m_pc->m_pcSkill.m_forceOfVanguard.size();
	if (millennium <= 0 && vanguard <= 0)
	{
		if (m_pc->GetEffective(EFST_DIMENSION2, 0) <= 0)
			return;
		PACKET_ZC_MILLENNIUMSHIELD outpacket = { 0 };
		outpacket.PacketType = HEADER_ZC_MILLENNIUMSHIELD;
		outpacket.AID = m_pc->GetAccountID();
		outpacket.num = (short)(m_pc->GetEffective(EFST_DIMENSION2, 1) > 0 ? 2 : 1);
		outpacket.state = 0;
		other->Send(sizeof(outpacket), (char*)&outpacket);
	}
	else
	{
		PACKET_ZC_MILLENNIUMSHIELD outpacket;
		outpacket.PacketType = HEADER_ZC_MILLENNIUMSHIELD;
		outpacket.AID = m_pc->GetAccountID();
		outpacket.num = millennium > 0 ? (short)millennium : (short)vanguard;
		outpacket.state = 0;
		other->Send(sizeof(outpacket), (char*)&outpacket);
	}
}

// OFFSET: 0x004ECFD9
// FUNCTION: fn_05394
void CPCClientUpdater::NotifyOptionalInfo(CPC* other, int in_type)
{
	if (m_pc->m_pvpRanking <= 10)
		NotifyRankingInfo(other);
	if (m_pc->m_devotionList.size() != 0)
		m_pc->NotifyDevotionList();
	NotifyBattleFieldCampInfo(other);
	if (m_pc->IsToldPlayer(other->GetAccountID()) == true)
		return;
	m_pc->AddToldPlayer(other->GetAccountID());
	NotifyShieldInfo(other);
	if (0 < m_pc->m_pcSkill.GetNumOfSpirits())
	{
		PACKET_ZC_SPIRITS outpacket;
		outpacket.PacketType = HEADER_ZC_SPIRITS;
		outpacket.AID = m_pc->GetAccountID();
		outpacket.num = (short)m_pc->m_pcSkill.m_spiritsTime.size();
		other->Send(sizeof(outpacket), (char*)&outpacket);
	}
	if (0 < m_pc->m_pcSkill.GetNumOfCharms())
	{
		PACKET_ZC_SPIRITS_ATTRIBUTE outpacket = { 0 };
		outpacket.PacketType = HEADER_ZC_SPIRITS_ATTRIBUTE;
		outpacket.AID = m_pc->GetAccountID();
		outpacket.SpritsType = (short)m_pc->m_pcSkill.GetSpiritsType();
		outpacket.Num = (short)m_pc->m_pcSkill.m_charmsTime.size();
		other->Send(sizeof(outpacket), (char*)&outpacket);
	}
	if (m_pc->m_pcSkill.GetNumOfSouls() > 0)
	{
		PACKET_ZC_SPIRITS outpacket = { 0 };
		outpacket.PacketType = HEADER_ZC_SPIRITS;
		outpacket.AID = m_pc->GetAccountID();
		outpacket.num = (short)m_pc->m_pcSkill.GetNumOfSouls();
		other->Send(sizeof(outpacket), (char*)&outpacket);
	}
	std::map<int, EFFECTIVE_INFO>& effectiveList = m_pc->m_effectiveList;
	std::map<int, EFFECTIVE_INFO>::iterator it;
	for (it = effectiveList.begin(); it != effectiveList.end(); ++it)
	{
		int efstID = it->first;
		ESTATE* estate = EStateTypeInfoMgr::GetObj()->GetPtr(efstID);
		if (estate == NULL)
			continue;
		const bool isActorAppearance = estate->m_isActorAppearance;
		if (isActorAppearance && it->second.time > 0 && it->second.val[0] > 0)
		{
			PACKET_ZC_MSG_STATE_CHANGE3 outpacket;
			outpacket.PacketType = HEADER_ZC_MSG_STATE_CHANGE2;
			outpacket.index = (short)efstID;
			outpacket.remain = 9999;
			outpacket.AID = m_pc->GetAccountID();
			outpacket.state = true;
			outpacket.val1 = it->second.val[0];
			outpacket.val2 = it->second.val[1];
			outpacket.val3 = it->second.val[2];
			other->Send(sizeof(outpacket), (char*)&outpacket);
		}
	}
	// all of this player's effects for one who sees it
	if (m_pc->GetEquipmentEffectCount() > 0)
	{
		std::vector<unsigned short> effects = m_pc->GetEquipmentEffects();
		CVarLenPacketPtr<PACKET_ZC_EQUIPMENT_EFFECT, 100> packet;
		packet->PacketType = 0xa3b;
		packet->AID = m_pc->GetAccountID();
		packet->isOn = true;
		packet.add((unsigned char*)&effects[0], (int)(effects.size() * sizeof(short)));
		packet->PacketLength = (short)packet.size();
		other->Send(packet->PacketLength, packet);
	}
}

