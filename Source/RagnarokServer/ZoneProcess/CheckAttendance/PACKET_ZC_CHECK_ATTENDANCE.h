// The answer to CZ_CHECK_ATTENDANCE (0xaef); names ours.
#pragma once
#pragma pack(push, 1)
struct PACKET_ZC_CHECK_ATTENDANCE
{
	short PacketType;  // 0xaf0
	int result;  // 0: checked in, 1: not
	int count;  // days checked in
};
struct PACKET_ZC_OPEN_UI_V2  // name ours: opens a window of the client
{
	short PacketType;  // 0xae2
	unsigned char type;  // 7: the attendance check
	int data;  // the attendance check: days * 10, and 1 more if today is done
};
#pragma pack(pop)
