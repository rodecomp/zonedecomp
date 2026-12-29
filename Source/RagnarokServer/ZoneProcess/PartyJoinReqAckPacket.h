// ZC_PARTY_JOIN_REQ_ACK (0x2c5, 30 bytes): the answer to a party invitation (base build PDB layout, packed). Used by
// CPCPacketHandler (PCPacketHandler.cpp) and CISvrIOPacketHandler (ISvrIOPacketHandler.cpp).
#pragma once

class CPC;

#pragma pack(push, 1)
struct PACKET_ZC_PARTY_JOIN_REQ_ACK
{
	enum enumAnswer { ANSWER_ALREADY_JOINED = 0, ANSWER_REFUSE = 1, ANSWER_ACCEPT = 2, ANSWER_PARTY_FULL = 3, ANSWER_NOT_FOUND = 4,
		ANSWER_JOIN_REFUSED = 5, ANSWER_OFFLINE = 7, ANSWER_BUSY = 8, ANSWER_REQUESTING = 9 };
	short PacketType;
	char characterName[24];
	enumAnswer answer;
};
#pragma pack(pop)

// PCPacketHandler.cpp (the base build's name is misspelt)
void Sned_PACKET_ZC_PARTY_JOIN_REQ_ACK(CPC* const in_pPC, const char* in_pName, PACKET_ZC_PARTY_JOIN_REQ_ACK::enumAnswer in_Answer);
// ISvrIOPacketHandler.cpp
void Send_PACKET_ZI_PARTY_JOIN_REQ_ACK(unsigned long in_AID, unsigned long in_requesterAID, PACKET_ZC_PARTY_JOIN_REQ_ACK::enumAnswer in_Answer);
