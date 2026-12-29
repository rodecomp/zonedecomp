// PACKET_ZC_PERSONAL_INFOMATION (base build PDB): a player's exp/death/drop bonuses, followed by a DETAIL_EXP_INFO per
// source (the PC bang, the premium service, the server, T-plus).
#pragma once
#include "AegisBuilds.h"

#pragma pack(push, 1)
struct PACKET_ZC_PERSONAL_INFOMATION
{
	struct DETAIL_EXP_INFO
	{
		enum
		{
			DETAIL_PC_EXP_INFO = 0,
			DETAIL_PRM_EXP_INFO = 1,
			DETAIL_WORLD_EXP_INFO = 2,
			DETAIL_TPLUS = 3,
		};

		unsigned char InfoType;
		short Exp;
		short Death;
		short Drop;
	};

	short PacketType;
	short PacketLength;
	short Exp;
	short Death;
	short Drop;
};

// The same with 32-bit values, thousandths of a percent (ASB6, 0x97b). The H server and the character server still send the
// records above, in percent.
struct PACKET_ZC_PERSONAL_INFOMATION2
{
	struct DETAIL_EXP_INFO
	{
		unsigned char InfoType;
		int Exp;
		int Death;
		int Drop;
	};

	short PacketType;
	short PacketLength;
	int Exp;
	int Death;
	int Drop;
};
#pragma pack(pop)
