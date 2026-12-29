// CPartyBookingSystemMgr (decompiled from the base build).
#define _USE_32BIT_TIME_T  // time_t as the zone has it
#include "PartyBookingSystemMgr.h"
#include "PartyBookingSearchWork.h"
#include "PartyBookingPacket.h"
#include "ObjectRecycleMgr.h"
#include "CharacterMgr.h"
#include "C2InterServerClient.h"
#include "PC.h"
#include "CDateTime.h"
#include "AsyncDBWork/NAsyncDBMgr.h"
#include "AsyncDBWork/PartyBookingInsertADBWork.h"
#include "AsyncDBWork/PartyBookingDeleteADBWork.h"
#include "AsyncDBWork/PartyBookingUpdateADBWork.h"
#include "DSNFiles.h"
#include "ZoneEnums.h"
#include <time.h>
#include <string.h>

#define LEVEL_RANGE GetLevelRange()
#define MAX_LEVEL GetMaxCharacterLevel()

CPartyBookingSystemMgr* CPartyBookingSystemMgr::m_cpSelf;

int GetMaxCharacterLevel();  // ExpParameter.h

namespace
{
	// OFFSET: 0x006C0D7B
	// FUNCTION: fn_17642
	int GetLevelRange()
	{
		static int s_range = GetMaxCharacterLevel() / 10;
		return s_range;
	}

	// OFFSET: 0x006C0EF7
	// FUNCTION: fn_17644
	bool IsAllDefault(short in_MapID, short in_Level, short in_Job)
	{
		if (0 != in_MapID)
			return false;
		if (0 != in_Level)
			return false;
		if (-1 != in_Job)
			return false;
		return true;
	}

	// OFFSET: 0x006C0F19
	// FUNCTION: fn_17645
	bool IsValidDetail(const CPartyBookingSystemMgr::PARTY_BOOKING_SERVER_INFO& in_Info, short in_MapID,
		short in_Level, short in_Job, unsigned long in_LastIndex)
	{
		if (in_Info.Index < in_LastIndex)
			return false;

		if (0 != in_MapID && in_MapID != in_Info.Detail.MapID)
			return false;

		int MaxLevel = (MAX_LEVEL < in_Info.Detail.Level + LEVEL_RANGE) ? MAX_LEVEL : in_Info.Detail.Level + LEVEL_RANGE;
		if (0 != in_Level && (in_Info.Detail.Level > in_Level || MaxLevel < in_Level))
			return false;

		if (-1 != in_Job)
		{
			for (int i = 0; i < 6; ++i)
			{
				if (-1 != in_Info.Detail.Job[i] && in_Info.Detail.Job[i] == in_Job)
					return true;
			}
			return false;
		}

		return true;
	}
}

// OFFSET: 0x006C02CC
// FUNCTION: fn_17622
CPartyBookingSystemMgr::CPartyBookingSystemMgr()
{
}

// OFFSET: 0x006C03C8
// FUNCTION: fn_17625
CPartyBookingSystemMgr::~CPartyBookingSystemMgr()
{
	Destroy();
}

// OFFSET: 0x006C06F6
// FUNCTION: fn_17631
bool CPartyBookingSystemMgr::CreateInstance(const char* in_pFileDSN, const char* in_pPassword)
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new (std::nothrow) CPartyBookingSystemMgr();
	if (m_cpSelf == NULL)
		return false;

	if (!m_cpSelf->Load(in_pFileDSN, in_pPassword))
	{
		if (m_cpSelf != NULL)
			delete m_cpSelf;
		return false;
	}

	return true;
}

// OFFSET: 0x006C0FA8
// FUNCTION: fn_17646
bool CPartyBookingSystemMgr::Load(const char* in_pFileDSN, const char* in_pPassword)
{
	bool result = false;
	if (GetAllPartyBooking())
		result = true;
	return result;
}

// OFFSET: 0x006C07BC
// FUNCTION: fn_17633
void CPartyBookingSystemMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x006C0768
// FUNCTION: fn_17632
void CPartyBookingSystemMgr::Destroy()
{
	for (std::map<unsigned long, CPartyBookingSearchWork*>::iterator iter = m_SearchWorkList.begin();
		iter != m_SearchWorkList.end(); ++iter)
	{
		if (iter->second != NULL)
			CObjectRecycleMgr<CPartyBookingSearchWork>::Instance()->Put(iter->second);
	}

	m_PartyBookingList.clear();
	m_GIDList.clear();
	m_SearchWorkList.clear();
}

// OFFSET: 0x006C0FC1
// FUNCTION: fn_17647
void CPartyBookingSystemMgr::Process()
{
	ProcessExpire();
}

// OFFSET: 0x006C0FC6
// FUNCTION: fn_17648
void CPartyBookingSystemMgr::ProcessExpire()
{
	if (m_PartyBookingList.size() == 0)
		return;

	const PARTY_BOOKING_SERVER_INFO& Info = m_PartyBookingList.begin()->second;
	if (Info.ExpireTime + 180000 < time(NULL))
		RequestDelete(Info.Index);
}

// OFFSET: 0x006C0D07
// FUNCTION: fn_17640
const unsigned long CPartyBookingSystemMgr::GetIndex(unsigned long in_GID)
{
	std::map<unsigned long, unsigned long>::iterator iter = m_GIDList.find(in_GID);
	if (iter == m_GIDList.end())
		return 0;

	return iter->second;
}

// OFFSET: 0x006C1301
// FUNCTION: fn_17656
void CPartyBookingSystemMgr::RequestRegister(CPC* const in_cpPlayer, const PARTY_BOOKING_DETAIL& in_Detail)
{
	unsigned long GID = in_cpPlayer->GetCharacterID();
	if (GetIndex(GID) != 0)
	{
		PACKET_ZC_PARTY_BOOKING_ACK_REGISTER packet;
		packet.PacketType = HEADER_ZC_PARTY_BOOKING_ACK_REGISTER;
		packet.Result = 2;
		in_cpPlayer->Send(sizeof(packet), (char*)&packet);
		return;
	}

	CPartyBookingInsertADBWork* work = CObjectRecycleMgr<CPartyBookingInsertADBWork>::Instance()->Get();
	if (work != NULL)
	{
		work->Init(in_cpPlayer->GetAccountID(), GID, in_cpPlayer->m_characterInfo.characterName, in_Detail);
		if (NAsyncDBMgr::GetObj()->RequestWork(work) == true)
			return;

		CObjectRecycleMgr<CPartyBookingInsertADBWork>::Instance()->Put(work);
	}

	{
		PACKET_ZC_PARTY_BOOKING_ACK_REGISTER packet;
		packet.PacketType = HEADER_ZC_PARTY_BOOKING_ACK_REGISTER;
		packet.Result = 1;
		in_cpPlayer->Send(sizeof(packet), (char*)&packet);
	}
}

// OFFSET: 0x006C126A
// FUNCTION: fn_17655
void CPartyBookingSystemMgr::RequestDelete(CPC* const in_cpPlayer, bool in_bNotify)
{
	unsigned long AID = in_cpPlayer->GetAccountID();
	unsigned long GID = in_cpPlayer->GetCharacterID();
	unsigned long Index = GetIndex(GID);
	if (Index == 0)
	{
		if (in_bNotify == true)
		{
			PACKET_ZC_PARTY_BOOKING_ACK_DELETE packet;
			packet.PacketType = HEADER_ZC_PARTY_BOOKING_ACK_DELETE;
			packet.Result = 3;
			in_cpPlayer->Send(sizeof(packet), (char*)&packet);
		}
		return;
	}

	CPartyBookingDeleteADBWork* work = CObjectRecycleMgr<CPartyBookingDeleteADBWork>::Instance()->Get();
	if (work != NULL)
	{
		work->Init(AID, GID, Index);
		if (NAsyncDBMgr::GetObj()->RequestWork(work) == true)
			return;

		CObjectRecycleMgr<CPartyBookingDeleteADBWork>::Instance()->Put(work);
	}

	{
		PACKET_ZC_PARTY_BOOKING_ACK_DELETE packet;
		packet.PacketType = HEADER_ZC_PARTY_BOOKING_ACK_DELETE;
		packet.Result = 2;
		in_cpPlayer->Send(sizeof(packet), (char*)&packet);
	}
}

// OFFSET: 0x006C1204
// FUNCTION: fn_17654
void CPartyBookingSystemMgr::RequestDelete(unsigned long in_Index)
{
	std::map<unsigned long, PARTY_BOOKING_SERVER_INFO>::iterator iter = m_PartyBookingList.find(in_Index);
	if (iter == m_PartyBookingList.end())
		return;

	CPC* player = CCharacterMgr::GetObj()->FindPCByGID(iter->second.GID);
	if (player != NULL)
	{
		PACKET_ZC_PARTY_BOOKING_ACK_DELETE packet;
		packet.PacketType = HEADER_ZC_PARTY_BOOKING_ACK_DELETE;
		packet.Result = 1;
		player->Send(sizeof(packet), (char*)&packet);
	}

	CompleteDelete(in_Index);
}

// OFFSET: 0x006C1454
// FUNCTION: fn_17658
void CPartyBookingSystemMgr::RequestUpdate(CPC* const in_cpPlayer, const short* in_pJob)
{
	unsigned long GID = in_cpPlayer->GetCharacterID();
	unsigned long Index = GetIndex(GID);
	if (Index == 0)
		return;

	CPartyBookingUpdateADBWork* work = CObjectRecycleMgr<CPartyBookingUpdateADBWork>::Instance()->Get();
	if (work == NULL)
		return;

	work->Init(in_cpPlayer->GetAccountID(), GID, Index, in_pJob);
	if (NAsyncDBMgr::GetObj()->RequestWork(work) != true)
		CObjectRecycleMgr<CPartyBookingUpdateADBWork>::Instance()->Put(work);
}

// OFFSET: 0x006C139A
// FUNCTION: fn_17657
void CPartyBookingSystemMgr::RequestSearch(CPC* const in_cpPlayer, short in_MapID, short in_Level, short in_Job,
	unsigned long in_LastIndex, short in_ResultCount)
{
	unsigned long AID = in_cpPlayer->GetAccountID();
	CPartyBookingSearchWork* work;
	std::map<unsigned long, CPartyBookingSearchWork*>::iterator iter = m_SearchWorkList.find(AID);
	if (iter != m_SearchWorkList.end())
	{
		work = iter->second;
	}
	else
	{
		work = CObjectRecycleMgr<CPartyBookingSearchWork>::Instance()->Get();
		if (work == NULL)
			return;

		if (m_SearchWorkList.insert(std::make_pair(AID, work)).second == false)
		{
			CObjectRecycleMgr<CPartyBookingSearchWork>::Instance()->Put(work);
			return;
		}

		work->Init(-1, -1, -1);
	}

	ExecuteSearch(in_cpPlayer, work, in_MapID, in_Level, in_Job, in_LastIndex, in_ResultCount);
}

// OFFSET: 0x006C07D4
// FUNCTION: fn_17634
void CPartyBookingSystemMgr::ExecuteSearch(CPC* const in_cpPlayer, CPartyBookingSearchWork* const in_cpSearchWork,
	short in_MapID, short in_Level, short in_Job, unsigned long in_LastIndex, short in_ResultCount)
{
	if (!in_cpSearchWork->IsExistSearchResult(in_MapID, in_Level, in_Job))
	{
		in_cpSearchWork->Init(in_MapID, in_Level, in_Job);
		if (IsAllDefault(in_MapID, in_Level, in_Job) == true)
		{
			for (std::map<unsigned long, PARTY_BOOKING_SERVER_INFO>::iterator iter = m_PartyBookingList.begin();
				iter != m_PartyBookingList.end(); ++iter)
			{
				if (iter->first > in_LastIndex)
					in_cpSearchWork->AddIndex(iter->first);
			}
		}
		else if (0 != in_MapID)
		{
			CompareDetail(m_MapIDListImpl.GetIndexes(in_MapID), in_cpSearchWork, in_MapID, in_Level, in_Job,
				in_LastIndex);
		}
		else if (-1 != in_Job)
		{
			CompareDetail(m_JobListImpl.GetIndexes(in_Job), in_cpSearchWork, in_MapID, in_Level, in_Job,
				in_LastIndex);
		}
		else if (0 != in_Level)
		{
			short LevelKey = in_Level / LEVEL_RANGE;
			CompareDetail(m_LevelListImpl.GetIndexes(LevelKey + 1), in_cpSearchWork, in_MapID, in_Level, in_Job,
				in_LastIndex);
			CompareDetail(m_LevelListImpl.GetIndexes(LevelKey - 1), in_cpSearchWork, in_MapID, in_Level, in_Job,
				in_LastIndex);
			CompareDetail(m_LevelListImpl.GetIndexes(LevelKey), in_cpSearchWork, in_MapID, in_Level, in_Job,
				in_LastIndex);
		}
	}

	in_cpSearchWork->SendZC_PARTY_BOOKING_ACK_SEARCH(in_cpPlayer, in_LastIndex, in_ResultCount);
}

// OFFSET: 0x006C0491
// FUNCTION: fn_17627
void CPartyBookingSystemMgr::CompareDetail(const std::vector<unsigned long>* const in_pIndexes,
	CPartyBookingSearchWork* const in_cpSearchWork, short in_MapID, short in_Level, short in_Job,
	unsigned long in_LastIndex)
{
	if (in_pIndexes == NULL)
		return;

	for (std::vector<unsigned long>::const_iterator iter = in_pIndexes->begin(); iter != in_pIndexes->end(); ++iter)
	{
		unsigned long Index = *iter;
		std::map<unsigned long, PARTY_BOOKING_SERVER_INFO>::iterator found = m_PartyBookingList.find(Index);
		if (found != m_PartyBookingList.end()
			&& IsValidDetail(found->second, in_MapID, in_Level, in_Job, in_LastIndex) == true)
			in_cpSearchWork->AddIndex(Index);
	}
}

// OFFSET: 0x006C10EE
// FUNCTION: fn_17652
void CPartyBookingSystemMgr::ReportInsertADBWork(bool in_bResult, unsigned long in_AID, unsigned long in_GID,
	const PARTY_BOOKING_AD_INFO& in_Info)
{
	CCharacter* character = CCharacterMgr::GetObj()->FindCharacter(in_AID, PC_TYPE);
	if (character != NULL)
	{
		PACKET_ZC_PARTY_BOOKING_ACK_REGISTER packet;
		packet.PacketType = HEADER_ZC_PARTY_BOOKING_ACK_REGISTER;
		packet.Result = (in_bResult == true) ? 0 : 1;
		character->Send(sizeof(packet), (char*)&packet);
	}

	if (in_bResult == true)
	{
		PACKET_ZI_PARTY_BOOKING_NOTIFY_INSERT packet;
		packet.PacketType = HEADER_ZI_PARTY_BOOKING_NOTIFY_INSERT;
		packet.GID = in_GID;
		memcpy_s(&packet.Info, sizeof(packet.Info), &in_Info, sizeof(in_Info));
		C2InterServerClient::GetObj()->Send(sizeof(packet), (char*)&packet);
	}
}

// OFFSET: 0x006C1080
// FUNCTION: fn_17651
void CPartyBookingSystemMgr::ReportDeleteADBWork(bool in_bResult, unsigned long in_AID, unsigned long in_Index)
{
	CCharacter* character = CCharacterMgr::GetObj()->FindCharacter(in_AID, PC_TYPE);
	if (character != NULL)
	{
		PACKET_ZC_PARTY_BOOKING_ACK_DELETE packet;
		packet.PacketType = HEADER_ZC_PARTY_BOOKING_ACK_DELETE;
		packet.Result = (in_bResult == true) ? 0 : 2;
		character->Send(sizeof(packet), (char*)&packet);
	}

	if (in_bResult == true)
	{
		PACKET_ZI_PARTY_BOOKING_NOTIFY_DELETE packet;
		packet.PacketType = HEADER_ZI_PARTY_BOOKING_NOTIFY_DELETE;
		packet.Index = in_Index;
		C2InterServerClient::GetObj()->Send(sizeof(packet), (char*)&packet);
	}
}

// OFFSET: 0x006C1185
// FUNCTION: fn_17653
void CPartyBookingSystemMgr::ReportUpdateADBWork(bool in_bResult, unsigned long in_AID, unsigned long in_Index,
	const short* in_pJob)
{
	CCharacter* character = CCharacterMgr::GetObj()->FindCharacter(in_AID, PC_TYPE);
	if (character == NULL)
	{
		if (in_bResult == true)
			RequestDelete(in_Index);
	}
	else if (in_bResult == true)
	{
		PACKET_ZI_PARTY_BOOKING_NOTIFY_UPDATE packet;
		packet.PacketType = HEADER_ZI_PARTY_BOOKING_NOTIFY_UPDATE;
		packet.Index = in_Index;
		memcpy_s(packet.Job, sizeof(packet.Job), in_pJob, sizeof(packet.Job));
		C2InterServerClient::GetObj()->Send(sizeof(packet), (char*)&packet);
	}
}

// OFFSET: 0x006C0DE4
// FUNCTION: fn_17643
bool CPartyBookingSystemMgr::InsertPartyInfoToContainer(unsigned long in_GID, const PARTY_BOOKING_AD_INFO& in_Info)
{
	PARTY_BOOKING_SERVER_INFO Info;
	Info.GID = in_GID;
	memcpy_s(&Info, sizeof(Info), &in_Info, sizeof(in_Info));
	if (m_PartyBookingList.insert(std::make_pair(in_Info.Index, Info)).second == false)
		return false;

	std::map<unsigned long, unsigned long>::value_type GIDValue(in_GID, in_Info.Index);
	m_GIDList.insert(GIDValue);
	if (0 != in_Info.Detail.MapID)
		m_MapIDListImpl.Insert(in_Info.Detail.MapID, in_Info.Index);
	if (0 != in_Info.Detail.Level)
	{
		const short LevelKey = in_Info.Detail.Level / LEVEL_RANGE;
		m_LevelListImpl.Insert(LevelKey, in_Info.Index);
	}
	for (int i = 0; i < 6; ++i)
	{
		if (-1 != in_Info.Detail.Job[i])
			m_JobListImpl.Insert(in_Info.Detail.Job[i], in_Info.Index);
	}

	return true;
}

// OFFSET: 0x006C061D
// FUNCTION: fn_17629
void CPartyBookingSystemMgr::CompleteInsert(unsigned long in_GID, const PARTY_BOOKING_AD_INFO& in_Info)
{
	InsertPartyInfoToContainer(in_GID, in_Info);

	PACKET_ZC_PARTY_BOOKING_NOTIFY_INSERT packet;
	packet.PacketType = HEADER_ZC_PARTY_BOOKING_NOTIFY_INSERT;
	memcpy_s(&packet.Info, sizeof(packet.Info), &in_Info, sizeof(in_Info));
	CCharacterMgr::GetObj()->BroadCast(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x006C0503
// FUNCTION: fn_17628
void CPartyBookingSystemMgr::CompleteDelete(unsigned long in_Index)
{
	std::map<unsigned long, PARTY_BOOKING_SERVER_INFO>::iterator iter = m_PartyBookingList.find(in_Index);
	if (iter == m_PartyBookingList.end())
		return;

	const PARTY_BOOKING_SERVER_INFO& Info = iter->second;
	unsigned long GID = Info.GID;
	short MapID = Info.Detail.MapID;
	short Level = Info.Detail.Level;

	std::map<unsigned long, unsigned long>::iterator GIDIter = m_GIDList.find(GID);
	if (GIDIter != m_GIDList.end())
		m_GIDList.erase(GIDIter);

	if (0 != MapID)
		m_MapIDListImpl.Delete(MapID, in_Index);
	if (0 != Level)
	{
		const short LevelKey = Level / LEVEL_RANGE;
		m_LevelListImpl.Delete(LevelKey, in_Index);
	}
	for (int i = 0; i < 6; ++i)
	{
		if (-1 != Info.Detail.Job[i])
			m_JobListImpl.Delete(Info.Detail.Job[i], in_Index);
	}

	PACKET_ZC_PARTY_BOOKING_NOTIFY_DELETE packet;
	packet.PacketType = HEADER_ZC_PARTY_BOOKING_NOTIFY_DELETE;
	packet.Index = in_Index;
	CCharacterMgr::GetObj()->BroadCast(sizeof(packet), (char*)&packet);

	m_PartyBookingList.erase(iter);
}

// OFFSET: 0x006C0674
// FUNCTION: fn_17630
void CPartyBookingSystemMgr::CompleteUpdate(unsigned long in_Index, const short* in_pJob)
{
	std::map<unsigned long, PARTY_BOOKING_SERVER_INFO>::iterator iter = m_PartyBookingList.find(in_Index);
	if (iter == m_PartyBookingList.end())
		return;

	memcpy_s(iter->second.Detail.Job, sizeof(iter->second.Detail.Job), in_pJob, sizeof(iter->second.Detail.Job));

	PACKET_ZC_PARTY_BOOKING_NOTIFY_UPDATE packet;
	packet.PacketType = HEADER_ZC_PARTY_BOOKING_NOTIFY_UPDATE;
	packet.Index = in_Index;
	memcpy_s(packet.Job, sizeof(packet.Job), in_pJob, sizeof(packet.Job));
	CCharacterMgr::GetObj()->BroadCast(sizeof(packet), (char*)&packet);
}

#include "PartyBookingSystemMgrAsb6.inl"

// OFFSET: 0x006C1033
// FUNCTION: fn_17650
void CPartyBookingSystemMgr::RemoveSearchWork(unsigned long in_AID)
{
	std::map<unsigned long, CPartyBookingSearchWork*>::iterator iter = m_SearchWorkList.find(in_AID);
	if (iter == m_SearchWorkList.end())
		return;

	if (iter->second != NULL)
		CObjectRecycleMgr<CPartyBookingSearchWork>::Instance()->Put(iter->second);
	m_SearchWorkList.erase(iter);
}

// OFFSET: 0x006C0D39
// FUNCTION: fn_17641
bool CPartyBookingSystemMgr::GetPartyBookingADInfo(unsigned long in_Index, PARTY_BOOKING_AD_INFO& out_Info)
{
	std::map<unsigned long, PARTY_BOOKING_SERVER_INFO>::iterator iter = m_PartyBookingList.find(in_Index);
	if (iter == m_PartyBookingList.end())
		return false;

	memcpy_s(&out_Info, sizeof(out_Info), &iter->second, sizeof(PARTY_BOOKING_AD_INFO));
	return true;
}
