// LTCG passes the player in esi to Dismount and SendPacket_PACKET_ZC_PERSONAL_INFOMATION, the personal info in edx
// and the factors in eax.
#include "AegisChanges.h"
#include "GameNames.h"
#include "PCStuff.h"
#include "PC.h"
#include "CharacterMgr.h"
#include "GVar.h"
#include "ZoneProcessStuff.h"
#include "ZoneEnums.h"
#include "PartyBookingPacket.h"
#include <windows.h>
#include "CVarLenPacketPtr.h"

// OFFSET: 0x00528522
// FUNCTION: fn_06276
void DragonStuff::Dismount(CPC* in_cpPlayer)
{
	int effectState = in_cpPlayer->GetEffectState();
	if (effectState & EFFECTSTATE_DRAGON)
		in_cpPlayer->ResetEffectState(EFFECTSTATE_DRAGON);
	if (effectState & EFFECTSTATE_DRAGON2)
		in_cpPlayer->ResetEffectState(EFFECTSTATE_DRAGON2);
	if (effectState & EFFECTSTATE_DRAGON3)
		in_cpPlayer->ResetEffectState(EFFECTSTATE_DRAGON3);
	if (effectState & EFFECTSTATE_DRAGON4)
		in_cpPlayer->ResetEffectState(EFFECTSTATE_DRAGON4);
	if (effectState & EFFECTSTATE_DRAGON5)
		in_cpPlayer->ResetEffectState(EFFECTSTATE_DRAGON5);
}

// 0x52859e, name ours; PCPacketHandler.cpp declares it for itself: neither may own more than an int holds once the zeny has changed hands
// OFFSET: 0x0052859E
// FUNCTION: fn_06277
bool IsExchangeMoneyInRange(CPC* in_cpPlayer, CPC* in_cpOther)
{
	if ((__int64)in_cpPlayer->m_pcitemInventoryMgr.m_exchangeItem.m_money + in_cpOther->m_characterInfo.money > 0x7fffffff
		|| (__int64)in_cpOther->m_pcitemInventoryMgr.m_exchangeItem.m_money + in_cpPlayer->m_characterInfo.money > 0x7fffffff)
		return false;
	return true;
}

// OFFSET: 0x005287FF
// FUNCTION: fn_06283
bool DragonStuff::IsMount(int in_EffectState, enumKindMask in_Mask)
{
	if (in_Mask == -1)
		return (in_EffectState & 0x7880000) ? true : false;

	if ((in_Mask & KINDMASK_ONE) && !(in_EffectState & 0x80000))
		return false;
	if ((in_Mask & KINDMASK_TWO) && !(in_EffectState & 0x800000))
		return false;
	if ((in_Mask & KINDMASK_THREE) && !(in_EffectState & 0x1000000))
		return false;
	if ((in_Mask & KINDMASK_FOUR) && !(in_EffectState & 0x2000000))
		return false;
	if ((in_Mask & KINDMASK_FIVE) && !(in_EffectState & 0x4000000))
		return false;
	return true;
}

// OFFSET: 0x005285FD
// FUNCTION: fn_06278
int RoyalGuardBanding::GetPlayerCount(CPC* in_cpPlayer)
{
	int count = 0;
	for (std::list<unsigned long>::iterator iter = in_cpPlayer->m_groupMember.begin();
		iter != in_cpPlayer->m_groupMember.end(); ++iter)
	{
		CPC* member = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(*iter, PC_TYPE));
		if (member == NULL)
			continue;
		if (GetPureJob(member->m_characterInfo.job) != JT_ROYAL_GUARD)
			continue;
		if (!member->GetEffective(EFST_BANDING, 0))
			continue;
		if (!in_cpPlayer->IsMyArea(member, 3))
			continue;
		++count;
	}
	return count;
}

// OFFSET: 0x00528678
// FUNCTION: fn_06279
void RoyalGuardBanding::GetPlayerCountAndAverageHP(CPC* in_cpPlayer, int& out_Count, int& out_AverageHP)
{
	out_Count = 0;
	int totalHP = 0;
	for (std::list<unsigned long>::iterator iter = in_cpPlayer->m_groupMember.begin();
		iter != in_cpPlayer->m_groupMember.end(); ++iter)
	{
		CPC* member = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(*iter, PC_TYPE));
		if (member == NULL)
			continue;
		if (GetPureJob(member->m_characterInfo.job) != JT_ROYAL_GUARD)
			continue;
		if (!member->GetEffective(EFST_BANDING, 0))
			continue;
		if (!in_cpPlayer->IsMyArea(member, 3))
			continue;
		++out_Count;
		totalHP += member->m_HPAmount;
	}

	if (out_Count != 0)
	{
		out_AverageHP = totalHP / out_Count;
	}
	else
	{
		out_Count = 1;
		out_AverageHP = in_cpPlayer->m_HPAmount;
	}
}

// OFFSET: 0x00528732
// FUNCTION: fn_06280
void RoyalGuardBanding::GetPlayerList(CPC* in_cpPlayer, std::vector<CPC*>* out_pList)
{
	for (std::list<unsigned long>::iterator iter = in_cpPlayer->m_groupMember.begin();
		iter != in_cpPlayer->m_groupMember.end(); ++iter)
	{
		CPC* member = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(*iter, PC_TYPE));
		if (member == NULL)
			continue;
		if (GetPureJob(member->m_characterInfo.job) != JT_ROYAL_GUARD)
			continue;
		if (!member->GetEffective(EFST_BANDING, 0))
			continue;
		if (!in_cpPlayer->IsMyArea(member, 3))
			continue;
		out_pList->push_back(member);
	}
}

// OFFSET: 0x005284F0
// FUNCTION: fn_06274
PERSONAL_INFO::CPersonalFactor::CPersonalFactor()
{
	this->Init();
}

// FOLDED: fn_00591
PERSONAL_INFO::CPersonalFactor::~CPersonalFactor()
{
}

// OFFSET: 0x005287B3
// FUNCTION: fn_06281
void PERSONAL_INFO::CPersonalFactor::Init()
{
	m_nExp = 0;
	m_nDeath = 0;
	m_nDrop = 0;
}

// OFFSET: 0x005284FC
// FUNCTION: fn_06275
PERSONAL_INFO::CPersonalInfo::CPersonalInfo()
{
	this->Init();
}

// FOLDED: fn_00591
PERSONAL_INFO::CPersonalInfo::~CPersonalInfo()
{
}

// OFFSET: 0x005287BE
// FUNCTION: fn_06282
void PERSONAL_INFO::CPersonalInfo::Init()
{
	isPCBang = 0;
	PayType = 0;
	ConnectionArea = 0;
	ConnectionState = 0;
	EventNum = 0;
	ConnectionTime = 0;
	ExpFactor = 0;
	DeathFactor = 0;
	DropFactor = 0;
	PremiumType = 0;
	PremiumType2 = 0;
	MaxStoreCnt = 0;
	m_PCBangFactor.Init();
	m_PremiumFactor.Init();
	m_Tplus.Init();
}

// OFFSET: 0x0052885D
// FUNCTION: fn_06284
void PERSONAL_INFO::SendPacket_PACKET_ZC_PERSONAL_INFOMATION(CPC* in_cpPlayer)
{
	typedef PACKET_ZC_PERSONAL_INFOMATION::DETAIL_EXP_INFO TYPE;
	typedef PACKET_ZC_PERSONAL_INFOMATION2::DETAIL_EXP_INFO DETAIL_EXP_INFO;

	CVarLenPacketPtr<PACKET_ZC_PERSONAL_INFOMATION2, 3 * sizeof(DETAIL_EXP_INFO)> packetPtr;
	packetPtr->PacketType = HEADER_ZC_PERSONAL_INFOMATION2;
	packetPtr->Exp = in_cpPlayer->m_PersonalInfo.ExpFactor + CGVar::GetObj()->GetWorldExp();
	packetPtr->Death = in_cpPlayer->m_PersonalInfo.DeathFactor + CGVar::GetObj()->GetWorldDeath();
	packetPtr->Drop = in_cpPlayer->m_PersonalInfo.DropFactor + CGVar::GetObj()->GetWorldDrop();

	DETAIL_EXP_INFO info = { TYPE::DETAIL_PC_EXP_INFO };
	info.Exp = in_cpPlayer->m_PersonalInfo.m_PCBangFactor.m_nExp;
	info.Drop = in_cpPlayer->m_PersonalInfo.m_PCBangFactor.m_nDrop;
	info.Death = in_cpPlayer->m_PersonalInfo.m_PCBangFactor.m_nDeath;
	info.InfoType = TYPE::DETAIL_PC_EXP_INFO;
	packetPtr.add((unsigned char*)&info, sizeof(info));

	info.Exp = in_cpPlayer->m_PersonalInfo.m_Tplus.m_nExp;
	info.Drop = in_cpPlayer->m_PersonalInfo.m_Tplus.m_nDrop;
	info.Death = in_cpPlayer->m_PersonalInfo.m_Tplus.m_nDeath;
	info.InfoType = TYPE::DETAIL_TPLUS;
	packetPtr.add((unsigned char*)&info, sizeof(info));

	info.Exp = in_cpPlayer->m_PersonalInfo.m_PremiumFactor.m_nExp;
	info.Drop = in_cpPlayer->m_PersonalInfo.m_PremiumFactor.m_nDrop;
	info.Death = in_cpPlayer->m_PersonalInfo.m_PremiumFactor.m_nDeath;
	info.InfoType = TYPE::DETAIL_PRM_EXP_INFO;
	packetPtr.add((unsigned char*)&info, sizeof(info));

	DETAIL_EXP_INFO world = { 0 };
	world.InfoType = TYPE::DETAIL_WORLD_EXP_INFO;
	world.Exp = CGVar::GetObj()->GetWorldExp();
	world.Death = CGVar::GetObj()->GetWorldDeath();
	world.Drop = CGVar::GetObj()->GetWorldDrop();
	packetPtr.add((unsigned char*)&world, sizeof(world));
	packetPtr->PacketLength = static_cast<short>(packetPtr.size());
	in_cpPlayer->Send(packetPtr->PacketLength, packetPtr);
}
