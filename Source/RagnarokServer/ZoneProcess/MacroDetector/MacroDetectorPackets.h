// The packets of the macro detector (ASB7); names ours but for the headers' numbers.
#pragma once
#pragma pack(push, 1)
struct PACKET_CZ_CAPTCHA_REGISTER
{
	short PacketType;  // 0xa52
	char answer[16];
	short imageSize;
};
struct PACKET_ZC_CAPTCHA_UPLOAD_REQUEST
{
	short PacketType;  // 0xa53
	char key[4];
	int result;  // 0: send it, 1: the answer is too short
};
struct PACKET_CZ_CAPTCHA_UPLOAD
{
	short PacketType;  // 0xa54, up to 1024 bytes of the picture behind it
	short PacketLength;
	char key[4];
};
struct PACKET_ZC_CAPTCHA_UPLOAD_COMPLETE
{
	short PacketType;  // 0xa55
};
struct PACKET_CZ_MACRO_REPORTER_REPORT
{
	short PacketType;  // 0xa56
	int AID;
};
struct PACKET_ZC_MACRO_REPORTER_RESULT
{
	short PacketType;  // 0xa57
	int result;  // 0: reported, 1: there is no picture, 2: the player has one already
};
struct PACKET_ZC_MACRO_DETECTOR_IMAGE
{
	short PacketType;  // 0xa58
	short imageSize;
	char key[4];
};
struct PACKET_ZC_CAPTCHA_DATA
{
	short PacketType;  // 0xa59 for the player, 0xa6b for a preview; up to 1024 bytes of the picture behind it
	short PacketLength;
	char key[4];
};
struct PACKET_CZ_MACRO_DETECTOR_IMAGE_RECEIVED
{
	short PacketType;  // 0xa5a
};
struct PACKET_ZC_MACRO_DETECTOR_SHOW
{
	short PacketType;  // 0xa5b
	char tryCount;
	int time;  // ms
};
struct PACKET_CZ_MACRO_DETECTOR_ANSWER
{
	short PacketType;  // 0xa5c
	char answer[16];
};
struct PACKET_ZC_MACRO_DETECTOR_STATUS
{
	short PacketType;  // 0xa5d
	int status;  // 0: out of time, 1: wrong, 2: right
};
struct PACKET_CZ_OPEN_UI
{
	short PacketType;  // 0xa68
	unsigned char type;
};
struct PACKET_ZC_OPEN_UI
{
	short PacketType;  // 0xa38
	unsigned char type;
};
struct PACKET_CZ_CAPTCHA_PREVIEW
{
	short PacketType;  // 0xa69
	int imageID;
};
struct PACKET_ZC_CAPTCHA_PREVIEW
{
	short PacketType;  // 0xa6a
	int result;  // 0: the picture follows, 1: there is none of this number
	short imageSize;
	char key[4];
};
struct PACKET_CZ_PLAYER_AID_IN_RANGE
{
	short PacketType;  // 0xa6c
	short x;
	short y;
	char range;
};
struct PACKET_ZC_PLAYER_AID_IN_RANGE
{
	short PacketType;  // 0xa6d, the account IDs behind it
	short PacketLength;
};
struct PACKET_ZI_MACRO_DETECTOR_IMAGE  // and IZ, 0x2ef5
{
	short PacketType;  // 0x2ef4
	int imageID;
};
#pragma pack(pop)
