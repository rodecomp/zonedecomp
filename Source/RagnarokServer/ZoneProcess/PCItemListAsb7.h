// The item list packets of ASB7: 0xb08 starts a list, 0xb09 carries the stackable items, 0xb0a the equipment and 0xb0b
// ends it. The cart's and the storages' lists go out by a task of the player (PCItemInventoryMgr.cpp), the body's by the
// log-on (AmpLogonPermit.cpp). All names ours.
#pragma once

enum { ITEMLIST_BODY = 0, ITEMLIST_CART = 1, ITEMLIST_STORE = 2, ITEMLIST_GUILDSTORE = 3 };

#pragma pack(push, 1)
struct P7_PACKET_ITEMLIST  // 0xb08 with a storage's name behind it, 0xb09 and 0xb0a with items
{
	short PacketType;
	short PacketLength;
	unsigned char type;
};
struct P7_PACKET_ITEMLIST_END
{
	short PacketType;
	unsigned char type;
	unsigned char flag;  // 0: all items were sent, 1: broken off
};
#pragma pack(pop)

enum { ITEMLIST_NORMAL_SIZE = 34, ITEMLIST_EQUIP_SIZE = 67 };  // bytes of an item in 0xb09 and in 0xb0a
