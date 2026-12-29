// CSSIMgr: the store search's singleton. Proc runs the next queued search and sends the first page of its results.
// Parameter names are ours.
#include "AegisChanges.h"
#include "ExpParameter.h"
#include "stdafx.h"
#include "CharacterMgr.h"
#include "Character.h"
#include "PC.h"
#include "ZoneEnums.h"
#include "SSIMgr.h"
#include <new>
#include <string.h>


namespace
{
// test data of the store search (base build: data in CIL.obj, read by nothing in this unit; "test1".."test9",
// "merchant1".."merchant9"). The unit keeps their literals.
char* storename[] = {
	"\xc5\xd7\xbd\xba\xc6\xae" "1", "\xc5\xd7\xbd\xba\xc6\xae" "2", "\xc5\xd7\xbd\xba\xc6\xae" "3",
	"\xc5\xd7\xbd\xba\xc6\xae" "4", "\xc5\xd7\xbd\xba\xc6\xae" "5", "\xc5\xd7\xbd\xba\xc6\xae" "6",
	"\xc5\xd7\xbd\xba\xc6\xae" "7", "\xc5\xd7\xbd\xba\xc6\xae" "8", "\xc5\xd7\xbd\xba\xc6\xae" "9"
};
char* charname[] = {
	"\xbb\xf3\xc0\xce" "1", "\xbb\xf3\xc0\xce" "2", "\xbb\xf3\xc0\xce" "3", "\xbb\xf3\xc0\xce" "4",
	"\xbb\xf3\xc0\xce" "5", "\xbb\xf3\xc0\xce" "6", "\xbb\xf3\xc0\xce" "7", "\xbb\xf3\xc0\xce" "8",
	"\xbb\xf3\xc0\xce" "9"
};
int money[] = { 1000, 2000, 50000, 20000, 2222222, 4255555, 99999999, 12345678 };
int AIDList[] = { 10, 200, 300, 400, 500, 600, 1000, 2000, 34400, 2323, 5555, 6778, 35325 };
unsigned short ITEMLIST[] = { 1105, 1208, 13035 };
unsigned short CARDLIST[] = { 4092, 4281, 4035 };

struct PACKET_SSI_FAILED
{
	short PacketType;
	unsigned char Reason;
};

#pragma pack(push, 1)
struct PACKET_SSI_RESULT
{
	short PacketType;
	short PacketLength;
	unsigned char First;
	unsigned char HasNext;
	unsigned char Remaining;
};
#pragma pack(pop)

// OFFSET: 0x007423F5
// FUNCTION: fn_21133
void SendFailedPakcet(unsigned int AID, int reason)
{
	PACKET_SSI_FAILED packet;
	packet.PacketType = HEADER_ZC_SEARCH_STORE_INFO_FAILED;
	packet.Reason = (unsigned char)reason;
	InstanceCCharacterMgr()->SendMsg(NULL, AID, CM_SEND_PACKET, 3, (int)&packet, 0, MSGpar::CVar());
}
}

namespace STORE_SEARCH2
{
namespace
{
// OFFSET: 0x0074036C
// FUNCTION: fn_21039
bool _Pred_Sort(const CData& in_Left, const CData& in_Right)
{
	return in_Left.price < in_Right.price;
}
}
}

#include "StoreSearch2Asb6.inl"  // the module that replaces this one; after this unit's SendFailedPakcet
