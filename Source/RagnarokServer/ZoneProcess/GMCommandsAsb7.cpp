// The test of packages that a GM command starts, and the evolution of pets, which a GM command can ask for as well (ASB7
// PCPacketHandler.cpp: 0x5145be, 0x52334b; PC.cpp: 0x4990f6, 0x4991dd, 0x49e920). The functions' names are ours, the tasks' are Gravity's (RTTI).
#include "AegisChanges.h"
#define _USE_32BIT_TIME_T  // time_t as the zone has it
#include "PC.h"  // first: winsock2.h before windows.h
#include "PCPacketHandler.h"
#include "ExpParameter.h"

#include "Achievement/CAchievementMgr.h"
#include "ActorScheduler.h"
#include "AdvancedDBLog/LogDBWorks.h"
#include "CVarLenPacketPtr.h"
#include "CharacterMgr.h"
#include "ITP.h"
#include "ITPMgr.h"
#include "IVItItem.h"
#include "ItemLog.h"
#include "MapRes.h"
#include "NeoPackageItem.h"
#include "NpcHomun.h"
#include "NpcPet.h"
#include "PetDB.h"
#include "PetDefaultValue.h"
#include "PetEvolution/CPetEvolutionMgr.h"
#include "PetLog.h"
#include "UIDGenerator.h"
#include "ZoneEnums.h"
#include "ZoneScript.h"
#include "NCriticalErrorLog.h"
#include "ThreadText.h"
#include <algorithm>
#include <map>
#include <memory>
#include <new>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <vector>

extern CItemLog g_itemLog;

#pragma pack(push, 1)
struct PACKET_ZC_WHISPER_SERVER  // 0x97, the text follows
{
	short PacketType;
	unsigned short PacketLength;
	char Sender[24];
	int isAdmin;
};

struct PACKET_ZC_SERVER_TEXT  // 0xb55, name ours; the text follows
{
	short PacketType;
	unsigned short PacketLength;
};
#pragma pack(pop)

namespace
{
enum { TASK_TEST_UNPACK = 0x79 };  // name ours


}

// --- packageitemtest ---

#pragma pack(push, 1)
struct PACKET_ZC_UNPACK_TEST  // 0xa31, names ours; the items follow
{
	short PacketType;
	short PacketLength;
	int ITID;  // the package
	struct ITEM
	{
		int ITID;
		short count;
		int times;
	};
};
#pragma pack(pop)

// 0x47d277: opens a package again and again, a thousand times every 50 ms
class CTask_TestUnpackPackage : public ActorScheduler::CTask  // 0x24 bytes; the members' names are ours
{
private:
	const int m_ITID;  // +0xc
	int m_Unused;  // +0x10: never written
	int m_Remain;  // +0x14
	const bool m_isToDB;  // +0x18
	std::map<int, int> m_Items;  // +0x1c: how often every item came out

public:
	CTask_TestUnpackPackage(const int in_ITID, const int in_Count, const bool in_isToDB);
	virtual ~CTask_TestUnpackPackage() {}
	virtual bool operator()(CActor* in_cpActor);  // 0x47e924
};

// OFFSET: 0x0047D277
// FUNCTION: fn_03702
CTask_TestUnpackPackage::CTask_TestUnpackPackage(const int in_ITID, const int in_Count, const bool in_isToDB)
	: CTask(TASK_TEST_UNPACK, timeGetTime()), m_ITID(in_ITID), m_Remain(in_Count), m_isToDB(in_isToDB)
{
}

// OFFSET: 0x0047CCA5
// FUNCTION: fn_03692
template<>
CVarLenPacketPtr<PACKET_ZC_UNPACK_TEST, 808>::CVarLenPacketPtr()
	: m_Vector(sizeof(PACKET_ZC_UNPACK_TEST))
{
	m_Vector.reserve(sizeof(PACKET_ZC_UNPACK_TEST) + 808);
}

// OFFSET: 0x0047E924
// FUNCTION: fn_03748
bool CTask_TestUnpackPackage::operator()(CActor* in_cpActor)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return true;
	CPC* const pc = static_cast<CPC*>(in_cpActor);
	if (!pc->IsValid())
	{
		NEO_PACKAGEITEM::CTestNeoPackageItem::GetObj()->End();
		return false;
	}
	if (pc->m_mapRes == NULL)
	{
		NEO_PACKAGEITEM::CTestNeoPackageItem::GetObj()->End();
		return false;
	}
	const int count = m_Remain < 1000 ? m_Remain : 1000;
	const std::map<int, int> items = NEO_PACKAGEITEM::CTestNeoPackageItem::GetObj()->Unpack(pc, m_ITID, count);
	for (std::map<int, int>::const_iterator iter = items.begin(); iter != items.end(); ++iter)
		m_Items[iter->first] += iter->second;
	m_Remain -= count;
	if (m_Remain <= 0)
	{
		if (m_isToDB)
		{
			for (std::map<int, int>::const_iterator iter = m_Items.begin(); iter != m_Items.end(); ++iter)
			{
				CLogDBWorkPtr logPtr = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CPackageItemTestLogDB"));
				CPackageItemTestLogDB* const log = static_cast<CPackageItemTestLogDB*>(logPtr.get());
				if (log != NULL)
				{
					log->SetLog(pc->GetMapName(), pc->GetCharacterID(), pc->m_pathInfo.m_moveInfo.dxPos, pc->m_pathInfo.m_moveInfo.dyPos,
						pc->GetAccountName(), pc->m_characterInfo.characterName, pc->m_ip, m_ITID, iter->first, iter->second);
					CAdvancedDBLogMgr::GetObj()->Request(logPtr);
				}
			}
		}
		else
		{
			CVarLenPacketPtr<PACKET_ZC_UNPACK_TEST, 808> packet;
			packet->PacketType = 0xa31;
			packet->ITID = m_ITID;
			for (std::map<int, int>::const_iterator iter = m_Items.begin(); iter != m_Items.end(); ++iter)
			{
				PACKET_ZC_UNPACK_TEST::ITEM item;
				item.ITID = iter->first;
				item.count = NEO_PACKAGEITEM::CTestNeoPackageItem::GetObj()->GetItemCount(m_ITID, iter->first);
				item.times = iter->second;
				packet.add((unsigned char*)&item, sizeof(item));
			}
			packet->PacketLength = packet.size();
			pc->Send(packet->PacketLength, packet);
		}
		NEO_PACKAGEITEM::CTestNeoPackageItem::GetObj()->End();
		m_Items.clear();
		if (m_isToDB)
			pc->SendServerWhisper("unpacking has finished, please check / [PackageItemTestLog] DB / for the result ");
		else
			pc->SendServerWhisper("unpacking has finished, please check /PackageItemTest/ for the result ");
		return true;
	}
	m_Time = timeGetTime() + 50;
	return false;
}

// 0x47d2d0: the same for an item of SummonItem.txt, a hundred thousand times every 50 ms
class CTask_TestUnpackSummonItem : public ActorScheduler::CTask
{
private:
	const int m_ITID;
	int m_Unused;
	int m_Remain;
	const bool m_isToDB;
	std::map<int, int> m_Items;

public:
	CTask_TestUnpackSummonItem(const int in_ITID, const int in_Count, const bool in_isToDB);
	virtual ~CTask_TestUnpackSummonItem() {}
	virtual bool operator()(CActor* in_cpActor);  // 0x47ebbd
};

// OFFSET: 0x0047D2D0
// FUNCTION: fn_03703
CTask_TestUnpackSummonItem::CTask_TestUnpackSummonItem(const int in_ITID, const int in_Count, const bool in_isToDB)
	: CTask(TASK_TEST_UNPACK, timeGetTime()), m_ITID(in_ITID), m_Remain(in_Count), m_isToDB(in_isToDB)
{
}

// OFFSET: 0x0047EBBD
// FUNCTION: fn_03749
bool CTask_TestUnpackSummonItem::operator()(CActor* in_cpActor)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return true;
	CPC* const pc = static_cast<CPC*>(in_cpActor);
	if (!pc->IsValid())
	{
		pc->SetInstantVar(CInstantVar::TEST_UNPACK_SUMMONITEM, 0);
		return false;
	}
	if (pc->m_mapRes == NULL)
	{
		pc->SetInstantVar(CInstantVar::TEST_UNPACK_SUMMONITEM, 0);
		return false;
	}
	const int count = m_Remain < 100000 ? m_Remain : 100000;
	for (int i = 0; i < count; ++i)
	{
		const int ITID = g_summonItemTable.GetRandomMatch(m_ITID);
		++m_Items[ITID];
	}
	m_Remain -= count;
	if (m_Remain <= 0)
	{
		if (m_isToDB)
		{
			for (std::map<int, int>::const_iterator iter = m_Items.begin(); iter != m_Items.end(); ++iter)
			{
				CLogDBWorkPtr logPtr = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CPackageItemTestLogDB"));
				CPackageItemTestLogDB* const log = static_cast<CPackageItemTestLogDB*>(logPtr.get());
				if (log != NULL)
				{
					log->SetLog(pc->GetMapName(), pc->GetCharacterID(), pc->m_pathInfo.m_moveInfo.dxPos, pc->m_pathInfo.m_moveInfo.dyPos,
						pc->GetAccountName(), pc->m_characterInfo.characterName, pc->m_ip, m_ITID, iter->first, iter->second);
					CAdvancedDBLogMgr::GetObj()->Request(logPtr);
				}
			}
		}
		else
		{
			CVarLenPacketPtr<PACKET_ZC_UNPACK_TEST, 808> packet;
			packet->PacketType = 0xa31;
			packet->ITID = m_ITID;
			for (std::map<int, int>::const_iterator iter = m_Items.begin(); iter != m_Items.end(); ++iter)
			{
				PACKET_ZC_UNPACK_TEST::ITEM item;
				item.ITID = iter->first;
				item.count = 1;
				item.times = iter->second;
				packet.add((unsigned char*)&item, sizeof(item));
			}
			packet->PacketLength = packet.size();
			pc->Send(packet->PacketLength, packet);
		}
		m_Items.clear();
		if (m_isToDB)
			pc->SendServerWhisper("unpacking has finished, please check / [PackageItemTestLog] DB / for the result ");
		else
			pc->SendServerWhisper("unpacking has finished, please check /PackageItemTest/ for the result ");
		pc->SetInstantVar(CInstantVar::TEST_UNPACK_SUMMONITEM, 0);
		return true;
	}
	m_Time = timeGetTime() + 50;
	return false;
}

// OFFSET: 0x0049E920
// FUNCTION: fn_04293
void CPC::SendServerText(const char* in_Text)
{
	CVarLenPacketPtr<PACKET_ZC_SERVER_TEXT, 100> packet;
	packet->PacketType = 0xb55;
	packet.add((unsigned char*)in_Text, strlen(in_Text) + 1);
	packet->PacketLength = packet.size();
	Send((unsigned short)packet->PacketLength, packet);
}

// both tests fill the head of a whisper that nobody sends
// OFFSET: 0x004990F6
// FUNCTION: fn_04220
void CPC::TestUnpackSummonItem(const int in_ITID, const int in_Count, const bool in_isToDB)
{
	CVarLenPacketPtr<PACKET_ZC_WHISPER_SERVER, 100> packet;
	packet->PacketType = HEADER_ZC_WHISPER;
	strcpy(packet->Sender, "SERVER");
	if (in_Count <= 0)
	{
		SendServerWhisper("invalid values ");
		return;
	}
	if (GetInstantVar(CInstantVar::TEST_UNPACK_SUMMONITEM) > 0)
	{
		SendServerWhisper("unknown error ! please retry in a few minutes");
		return;
	}
	SendServerWhisper("verifying packages... please wait...  :)");
	SetInstantVar(CInstantVar::TEST_UNPACK_SUMMONITEM, 1);
	InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_TestUnpackSummonItem(in_ITID, in_Count, in_isToDB)));
}

// OFFSET: 0x004991DD
// FUNCTION: fn_04221
void CPC::TestUnpackPackage(const int in_ITID, const int in_Count, const bool in_isToDB)
{
	CVarLenPacketPtr<PACKET_ZC_WHISPER_SERVER, 100> packet;
	packet->PacketType = HEADER_ZC_WHISPER;
	strcpy(packet->Sender, "SERVER");
	if (in_ITID <= 0 || in_Count <= 0)
	{
		SendServerWhisper("invalid values ");
		return;
	}
	if (NEO_PACKAGEITEM::CTestNeoPackageItem::GetObj()->IsBusy())
	{
		SendServerWhisper("unpacking packages.... please wait... ");
		return;
	}
	if (!NEO_PACKAGEITEM::CTestNeoPackageItem::GetObj()->IsPackageItem(in_ITID))
	{
		SendServerWhisper("check the itemid is package item or not ??");
		return;
	}
	if (!NEO_PACKAGEITEM::CTestNeoPackageItem::GetObj()->Begin(in_ITID))
	{
		SendServerWhisper("unknown error ! please retry in a few minutes");
		return;
	}
	SendServerWhisper("verifying packages... please wait...  :)");
	InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_TestUnpackPackage(in_ITID, in_Count, in_isToDB)));
}

// --- the evolution of pets ---

namespace
{
enum  // the result in packet 0x9fc; names ours
{
	PETEVOLUTION_FAIL = 0,
	PETEVOLUTION_NO_PET = 1,
	PETEVOLUTION_NO_EGG = 2,
	PETEVOLUTION_NO_RECIPE = 3,
	PETEVOLUTION_WRONG_MATERIAL = 4,
	PETEVOLUTION_LOW_RELATIONSHIP = 5,
	PETEVOLUTION_SUCCESS = 6
};

#pragma pack(push, 1)
struct PACKET_ZC_PET_EVOLUTION_RESULT  // 0x9fc
{
	short PacketType;
	int result;
};
#pragma pack(pop)

struct CSendResult  // 0x50bb79
{
	CPC* const m_pPC;

	CSendResult(CPC* in_pPC) : m_pPC(in_pPC) {}
	void operator()(const int in_Result) const
	{
		PACKET_ZC_PET_EVOLUTION_RESULT packet;
		packet.PacketType = 0x9fc;
		packet.result = in_Result;
		m_pPC->Send(sizeof(packet), (const char*)&packet);
	}
};

typedef CPetEvolutionMgr::MATERIAL MATERIAL;

// 0x50baa7: the client's list must hold every material of the recipe, each with its exact number. The second value: the
// client couldn't have sent this (an item that isn't identified is no error)
struct CCheckMaterial
{
	CPC* const m_pPC;

	CCheckMaterial(CPC* in_pPC) : m_pPC(in_pPC) {}
	std::pair<bool, bool> operator()(std::vector<MATERIAL> in_Recipe, const std::vector<PETEVOLUTION_ITEM> in_List) const
	{
		for (std::vector<PETEVOLUTION_ITEM>::const_iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
		{
			const int index = iter->index;
			const int count = iter->count;
			IVItItem* const item = m_pPC->m_pcitemInventoryMgr.SearchItem(0, index);
			if (item == NULL)
				return std::pair<bool, bool>(false, true);
			if (!item->m_isIdentified)
				return std::pair<bool, bool>(false, false);
			if (item->GetCount() < count)
				return std::pair<bool, bool>(false, true);
			const MATERIAL material(item->GetID(), count);
			const std::vector<MATERIAL>::iterator found = std::find(in_Recipe.begin(), in_Recipe.end(), material);
			if (found == in_Recipe.end())
				return std::pair<bool, bool>(false, true);
			in_Recipe.erase(found);
		}
		return std::pair<bool, bool>(in_Recipe.empty(), true);
	}
};
}

// 0x52334b: the pet that is out becomes the one of another egg. It goes back into its egg, the egg and the materials are
// used up, and the player gets the new egg.
// OFFSET: 0x0052334B
// FUNCTION: fn_06174
void CPCPacketHandler::EvolvePet(CPC* in_pPC, const int in_EvolutionPetEgg, const std::vector<PETEVOLUTION_ITEM> in_List)
{
	const CSendResult SendResult(in_pPC);
	if (!g_petDefaultValue.IsPetEgg(in_EvolutionPetEgg))
	{
		SendResult(PETEVOLUTION_NO_EGG);
		in_pPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x3d9b, 4, timeGetTime());
		return;
	}
	CNpcPet* const pet = in_pPC->GetMyPetObject();
	if (pet == NULL)
	{
		SendResult(PETEVOLUTION_NO_PET);
		return;
	}
	if (pet->GetPetRG(pet->m_relationship) != 4)
	{
		SendResult(PETEVOLUTION_LOW_RELATIONSHIP);
		return;
	}
	const int dbkey = pet->m_dbkey;
	const int kind = pet->m_characterInfo.job;
	const int petEgg = g_petDefaultValue.GetPetEgg(kind);
	PET_PROPERTY property = { 0 };
	pet->ConvertInto_PET_PROPERTY(property);
	const std::pair<bool, std::vector<MATERIAL> > recipe = CPetEvolutionMgr::GetObj()->GetRecipe(petEgg, in_EvolutionPetEgg);
	if (!recipe.first)
	{
		SendResult(PETEVOLUTION_NO_RECIPE);
		in_pPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x3dc2, 4, timeGetTime());
		return;
	}
	const CCheckMaterial CheckMaterial(in_pPC);
	const std::pair<bool, bool> check = CheckMaterial(recipe.second, in_List);
	if (!check.first)
	{
		SendResult(PETEVOLUTION_WRONG_MATERIAL);
		if (check.second == true)
			in_pPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x3de9, 4, timeGetTime());
		return;
	}
	CNpcPet* const nowPet = in_pPC->GetMyPetObject();
	if (nowPet == NULL)
		return;
	IVItItem* const egg = in_pPC->m_pcitemInventoryMgr.SearchPet(nowPet->m_dbkey);
	if (egg == NULL)
		return;
	if (in_pPC->ConvertPetToPetEgg() == 0)
	{
		SendResult(PETEVOLUTION_FAIL);
		return;
	}
	if (in_pPC->ConsumeItem(0, 1, egg, 0) == 0)
	{
		SendResult(PETEVOLUTION_FAIL);
		return;
	}
	CPetDB::GetObj()->Delete(dbkey);
	CAdvancedDBLogMgr::GetObj()->SetPetLog(2, in_pPC->GetCharacterID(), in_pPC->GetMapName(), property);
	for (std::vector<PETEVOLUTION_ITEM>::const_iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
	{
		const int index = iter->index;
		const int count = iter->count;
		in_pPC->m_pcitemInventoryMgr.DeleteItem(0, (unsigned short)index, (unsigned short)count);
		in_pPC->NotifyDeleteItemFromBody((unsigned short)index, (unsigned short)count, 0);
	}
	const int newKind = g_petDefaultValue.GetKindOfPetEgg(in_EvolutionPetEgg);
	if (newKind <= 0)
	{
		SendResult(PETEVOLUTION_FAIL);
		return;
	}
	const int result = in_pPC->GetPetEgg(newKind, 3);
	if (result != 0)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x3e2b, "fail : GetPetEgg %d", result);
		SendResult(PETEVOLUTION_FAIL);
	}
	else
	{
		SendResult(PETEVOLUTION_SUCCESS);
		CAchievementMgr::GetObj()->Update(in_pPC->m_achievementMgr, 0x43, 1, kind);
	}
}

// 0x5145be
// OFFSET: 0x005145BE
// FUNCTION: fn_05954
void CPCPacketHandler::OnCZ_PET_EVOLUTION(const char* in_pPacket, const int in_Length)
{
	if ((in_Length - 8) % 4 != 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0xcb6, 4, timeGetTime());
		return;
	}
#pragma pack(push, 1)
	struct PACKET
	{
		struct ITEM
		{
			/* 0000 */ unsigned short index;
			/* 0002 */ unsigned short count;
		};
		/* 0000 */ short PacketType;
		/* 0002 */ unsigned short PacketLength;
		/* 0004 */ int evolvedPetEggITID;
		/* 0008 */ ITEM items[1];
	};
#pragma pack(pop)
	const int count = (in_Length - 8) / 4;
	const PACKET* packet = (const PACKET*)in_pPacket;
	std::vector<PETEVOLUTION_ITEM> list;
	for (int i = 1; i <= count; ++i)
	{
		const unsigned short index = packet->items[i - 1].index;
		const unsigned short number = packet->items[i - 1].count;
		list.push_back(PETEVOLUTION_ITEM(index, number));
	}
	EvolvePet(m_pc, packet->evolvedPetEggITID, list);
}
