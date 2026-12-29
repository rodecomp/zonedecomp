// PCStuff.cpp (base build PDB): helpers around CPC: dragon mounts, the royal guard's banding, the personal info (PC
// bang, premium and T-plus factors) and its packet.
#pragma once
#include "AegisBuilds.h"
#include <vector>
#include "PACKET_ZC_PERSONAL_INFOMATION.h"

class CPC;
class CMapRes;

namespace DragonStuff
{
	enum enumKindMask
	{
		KINDMASK_ONE = 1,
		KINDMASK_TWO = 2,
		KINDMASK_THREE = 4,
		KINDMASK_FOUR = 8,
		KINDMASK_FIVE = 16,
		KINDMASK_ALL = 0xffffffff,
	};

	void Dismount(CPC* in_cpPlayer);
	bool IsMount(int in_EffectState, enumKindMask in_Mask);
}

namespace RoyalGuardBanding
{
	int GetPlayerCount(CPC* in_cpPlayer);
	void GetPlayerCountAndAverageHP(CPC* in_cpPlayer, int& out_Count, int& out_AverageHP);
	void GetPlayerList(CPC* in_cpPlayer, std::vector<CPC*>* out_pList);
}

namespace PERSONAL_INFO
{
	class CPersonalFactor
	{
	public:
		int m_nExp;
		int m_nDeath;
		int m_nDrop;

	public:
		void Init();
		const PACKET_ZC_PERSONAL_INFOMATION::DETAIL_EXP_INFO GetDETAIL_EXP_INFO(const int in_InfoType)
		{
			PACKET_ZC_PERSONAL_INFOMATION::DETAIL_EXP_INFO info = { static_cast<unsigned char>(in_InfoType) };
			info.Exp = static_cast<short>(m_nExp);
			info.Death = static_cast<short>(m_nDeath);
			info.Drop = static_cast<short>(m_nDrop);
			return info;
		}
		const PACKET_ZC_PERSONAL_INFOMATION2::DETAIL_EXP_INFO GetDETAIL_EXP_INFO2(const int in_InfoType)
		{
			PACKET_ZC_PERSONAL_INFOMATION2::DETAIL_EXP_INFO info = { static_cast<unsigned char>(in_InfoType) };
			info.Exp = m_nExp;
			info.Death = m_nDeath;
			info.Drop = m_nDrop;
			return info;
		}

	public:
		CPersonalFactor();
		~CPersonalFactor() {}
	};

	class CPersonalInfo
	{
	public:
		int isPCBang;
		int PayType;
		int ConnectionArea;
		int ConnectionState;
		int EventNum;
		unsigned long ConnectionTime;
		int ExpFactor;
		int DeathFactor;
		int DropFactor;
		int PremiumType;
		int PremiumType2;
		int MaxStoreCnt;
		CPersonalFactor m_PCBangFactor;
		CPersonalFactor m_PremiumFactor;
		CPersonalFactor m_Tplus;

	public:
		void Init();

	public:
		int GetExpFactor() const { return ExpFactor; }  // name ours
		CPersonalInfo();
		~CPersonalInfo() {}
	};

	void SendPacket_PACKET_ZC_PERSONAL_INFOMATION(CPC* in_cpPlayer);
}

// 0x49ee79, name ours: a client message with a text in it (0xa6f)
void SendZCMsgText(CPC* in_pPC, unsigned short in_msg, int in_color, const char* in_text);
// PCCommonSkillsAsb7.inc
class CMyPoint;
void SendZCSkillMsg(CPC* in_pPC, unsigned short in_SKID, int in_Msg);
std::pair<bool, CMyPoint> FindFreeCallPos(int in_xPos, int in_yPos, int in_Range, CMapRes* in_cpMapRes, bool in_WithCentre);
