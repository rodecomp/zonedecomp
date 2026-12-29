// CPCSkill's spirits (spheres and the Kagerou/Oboro charms). LTCG passes `this` in ebx or esi, the player in esi to
// the packet senders, and the charm map's return slot in ebx.
#include "AegisChanges.h"
#include "PCSkill.h"
#include "PC.h"
#include "ZoneEnums.h"
#include "ExpParameter.h"
#include <windows.h>
#include <mmsystem.h>
#include <map>

#pragma pack(push, 1)
struct PACKET_ZC_SPIRITS
{
	short PacketType;
	unsigned long AID;
	short num;
};

struct PACKET_ZC_SPIRITS_ATTRIBUTE
{
	short PacketType;
	unsigned long AID;
	short SpritsType;
	short Num;
};
#pragma pack(pop)

namespace
{
	// OFFSET: 0x0070C479
	// FUNCTION: fn_19601
	void Send_PACKET_ZC_SPIRITS(CPC* const in_cpPlayer, const int in_Num)
	{
		PACKET_ZC_SPIRITS packet = { 0 };
		packet.PacketType = HEADER_ZC_SPIRITS;
		packet.AID = in_cpPlayer->GetAccountID();
		packet.num = static_cast<short>(in_Num);
		in_cpPlayer->Send(sizeof(packet), reinterpret_cast<char*>(&packet));
		in_cpPlayer->MultiCast(reinterpret_cast<char*>(&packet), sizeof(packet));
	}

	// OFFSET: 0x0070C33D
	// FUNCTION: fn_19599
	void SendPacketZC_SPIRITS_ATTRIBUTE(CPC* const in_cpPlayer, const int in_SpiritsType, const int in_Num)
	{
		PACKET_ZC_SPIRITS_ATTRIBUTE packet = { 0 };
		packet.PacketType = HEADER_ZC_SPIRITS_ATTRIBUTE;
		packet.AID = in_cpPlayer->GetAccountID();
		packet.SpritsType = static_cast<short>(in_SpiritsType);
		packet.Num = static_cast<short>(in_Num);
		in_cpPlayer->Send(sizeof(packet), reinterpret_cast<char*>(&packet));
		in_cpPlayer->MultiCast(reinterpret_cast<char*>(&packet), sizeof(packet));
	}

	// the charm's element (its spirits type) to the skill whose history keeps the attack property
	// OFFSET: 0x007095F6
	// FUNCTION: fn_19555
	std::map<int, int> InitCharmTypeInfo()
	{
		std::map<int, int> mapinfo;
		mapinfo[SPIRITS_TYPE_CHARM_FIRE] = SKID_KO_KAHU_ENTEN;
		mapinfo[SPIRITS_TYPE_CHARM_WIND] = SKID_KO_KAZEHU_SEIRAN;
		mapinfo[SPIRITS_TYPE_CHARM_WATER] = SKID_KO_HYOUHU_HUBUKI;
		mapinfo[SPIRITS_TYPE_CHARM_LAND] = SKID_KO_DOHU_KOUKAI;
		return mapinfo;
	}
}

// OFFSET: 0x0070C731
// FUNCTION: fn_19608
void CPCSkill::SetSpirits_Charm_SideEffect()
{
	static std::map<int, int> mapinfo = InitCharmTypeInfo();
	m_pc->m_fvarh_ATK_Property.Set(mapinfo[m_spiritsType], m_spiritsType);
}

// OFFSET: 0x0070BBB7
// FUNCTION: fn_19587
void CPCSkill::ReSetSpirits_Charm_SideEffect()
{
	static std::map<int, int> mapinfo = InitCharmTypeInfo();
	m_pc->m_fvarh_ATK_Property.Reset(mapinfo[m_spiritsType]);  // 0x70bbb7
}

// OFFSET: 0x00707CE8
// FUNCTION: fn_19515
void CPCSkill::AddSpirits_charm(const int in_Num, const int in_SpiritsType)
{
	const unsigned long expireTime = timeGetTime() + SPIRITS_CHARM_KEEPTIME;
	if (m_spiritsType != in_SpiritsType)
	{
		m_charmsTime.clear();
		this->ReSetSpirits_Charm_SideEffect();
	}

	m_spiritsType = in_SpiritsType;
	for (int i = 0; i < in_Num; ++i)
		m_charmsTime.push_back(expireTime);

	if (10 == this->GetNumOfCharms())
		this->SetSpirits_Charm_SideEffect();

	SendPacketZC_SPIRITS_ATTRIBUTE(m_pc, in_SpiritsType, this->GetNumOfCharms());
}

// OFFSET: 0x00707C96
// FUNCTION: fn_19514
void CPCSkill::AddSpirits_Sphere(const int in_Num)
{
	const unsigned long expireTime = timeGetTime() + SPIRITS_SPHERE_KEEPTIME;
	for (int i = 0; i < in_Num; ++i)
		m_spiritsTime.push_back(expireTime);

	Send_PACKET_ZC_SPIRITS(m_pc, this->GetNumOfSpirits());
}

// OFFSET: 0x00707C6B
// FUNCTION: fn_19513
void CPCSkill::AddSpirits(const int in_Num, const int in_SpiritsType)
{
	switch (in_SpiritsType)
	{
	case 1:
	case 2:
	case 3:
	case SPIRITS_TYPE_CHARM_WIND:
		this->AddSpirits_charm(in_Num, in_SpiritsType);
		break;
	case SPIRTIS_TYPE_SPHERE:
		this->AddSpirits_Sphere(in_Num);
		break;
	}
}

// OFFSET: 0x0070C184
// FUNCTION: fn_19596
void CPCSkill::ResetSpirits()
{
	m_spiritsTime.clear();
	Send_PACKET_ZC_SPIRITS(m_pc, 0);
}

// OFFSET: 0x0070BE5E
// FUNCTION: fn_19589
void CPCSkill::ResetCharms()
{
	m_charmsTime.clear();
	if (IsSpiritsCharm(m_spiritsType))
	{
		this->ReSetSpirits_Charm_SideEffect();
		SendPacketZC_SPIRITS_ATTRIBUTE(m_pc, m_spiritsType, 0);
	}
	m_spiritsType = SPIRITS_TYPE_NONE;
}

// takes the ones whose time is over out of the list; true when there was one
static bool RemoveExpiredSpirits(std::list<unsigned long>& io_List)
{
	const unsigned long now = timeGetTime();
	bool isChanged = false;
	std::list<unsigned long>::iterator iter = io_List.begin();
	while (iter != io_List.end())
	{
		if (*iter < now)
		{
			iter = io_List.erase(iter);
			isChanged = true;
		}
		else
			++iter;
	}
	return isChanged;
}

// OFFSET: 0x0070CBDE
// FUNCTION: fn_19623
void CPCSkill::UpdateSpiritsInfo()
{
	if (this->GetNumOfSpirits() <= 0)
		return;
	std::list<unsigned long>::iterator iter = m_spiritsTime.begin();
	const unsigned long now = timeGetTime();
	bool isChanged = false;
	while (iter != m_spiritsTime.end())
	{
		if (*iter < now)
		{
			iter = m_spiritsTime.erase(iter);
			isChanged = true;
		}
		else
			++iter;
	}
	const int num = this->GetNumOfSpirits();
	if (isChanged)
		Send_PACKET_ZC_SPIRITS(m_pc, num);
	if (num <= 0)
		this->ResetSpirits();
}

// OFFSET: 0x0070CFA9
// FUNCTION: fn_19626
void CPCSkill::UpdateCharmsInfo()
{
	if (this->GetNumOfCharms() <= 0)
		return;
	std::list<unsigned long>::iterator iter = m_charmsTime.begin();
	const unsigned long now = timeGetTime();
	bool isChanged = false;
	while (iter != m_charmsTime.end())
	{
		if (*iter < now)
		{
			iter = m_charmsTime.erase(iter);
			isChanged = true;
		}
		else
			++iter;
	}
	const int num = this->GetNumOfCharms();
	if (isChanged && IsSpiritsCharm(m_spiritsType))
	{
		this->ReSetSpirits_Charm_SideEffect();
		SendPacketZC_SPIRITS_ATTRIBUTE(m_pc, m_spiritsType, num);
	}
	else if (num <= 0)
		m_spiritsType = SPIRITS_TYPE_NONE;
}

// ASB7 0x70b9c1: the player's own client gets the state with the number, everyone near the balls
// OFFSET: 0x0070B9C1
// FUNCTION: fn_19584
static void SendSoulEnergy(CPC* in_cpPC, int in_Num)
{
#pragma pack(push, 1)
	struct PACKET_ZC_MSG_STATE_CHANGE3
	{
		short PacketType;
		short index;
		unsigned long AID;
		unsigned char state;
		unsigned long RemainMS;
		int val[3];
	} state;
	struct PACKET_ZC_SPIRITS
	{
		short PacketType;
		unsigned long AID;
		short num;
	};
#pragma pack(pop)

	state.PacketType = HEADER_ZC_MSG_STATE_CHANGE2;
	state.index = EFST_SOULENERGY;
	state.RemainMS = 9999;
	state.AID = in_cpPC->GetAccountID();
	state.state = 1;
	state.val[0] = 1;
	state.val[1] = in_Num;  // val[2] is never set there either: the client gets what lay on the stack (original-bugs.md, 296)
	in_cpPC->Send(sizeof(state), (char*)&state);
	PACKET_ZC_SPIRITS spirits = { 0 };
	spirits.PacketType = HEADER_ZC_SPIRITS;
	spirits.AID = in_cpPC->GetAccountID();
	spirits.num = (short)in_Num;
	in_cpPC->Send(sizeof(spirits), (char*)&spirits);
	in_cpPC->MultiCast((char*)&spirits, sizeof(spirits));
}

// OFFSET: 0x00707C05
// FUNCTION: fn_19512
void CPCSkill::AddSoul()
{
	std::vector<unsigned long>& souls = m_soulsTime;
	const int maxSouls = GetSkillLevel(SKID_SP_SOULENERGY, 0) * 3 + 5;
	if (maxSouls <= (int)souls.size())
		return;
	souls.push_back(timeGetTime() + 600000);
	const int num = (int)souls.size();
	m_notifiedSouls = num;
	SendSoulEnergy(m_pc, num);
}

// OFFSET: 0x0070C924
// FUNCTION: fn_19615
void CPCSkill::MinusSouls(unsigned int in_Num)
{
	const unsigned int count = in_Num < m_soulsTime.size() ? in_Num : m_soulsTime.size();
	if (count == 0)
		return;
	m_soulsTime.erase(m_soulsTime.begin(), m_soulsTime.begin() + count);
	m_notifiedSouls = GetNumOfSouls();
	SendSoulEnergy(m_pc, m_notifiedSouls);
}

// OFFSET: 0x0070CB60
// FUNCTION: fn_19622
void CPCSkill::UpdateSoulsInfo()
{
	if (m_soulsTime.empty())
		return;
	const unsigned long now = timeGetTime();
	if (now < m_soulsCheckTime)
		return;
	m_soulsCheckTime = now + 500;
	std::vector<unsigned long>::iterator iter = m_soulsTime.begin();
	while (iter != m_soulsTime.end())
	{
		if (now >= *iter)
			iter = m_soulsTime.erase(iter);
		else
			++iter;
	}
	const int num = GetNumOfSouls();
	if (m_notifiedSouls != num)
	{
		SendSoulEnergy(m_pc, num);
		m_notifiedSouls = num;
	}
}

// OFFSET: 0x0070B2B0
// FUNCTION: fn_19576
void CPCSkill::MinusSpirits(short in_Num)
{
	for (int i = 1; i <= in_Num; ++i)
	{
		if (m_spiritsTime.size() != 0)
			m_spiritsTime.erase(m_spiritsTime.begin());
	}

	const int num = m_spiritsTime.size();
	Send_PACKET_ZC_SPIRITS(m_pc, num);
}
