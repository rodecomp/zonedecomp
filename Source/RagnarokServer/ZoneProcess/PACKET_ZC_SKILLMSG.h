#pragma once

#pragma pack(push, 1)
// ZC_SKILLMSG (0x215): a skill message number for the client to show
struct PACKET_ZC_SKILLMSG
{
	short PacketType;
	int MsgNo;
};
#pragma pack(pop)
