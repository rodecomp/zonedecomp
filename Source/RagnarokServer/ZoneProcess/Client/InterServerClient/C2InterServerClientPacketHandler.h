// C2InterServerClientPacketHandler: the packet handler of the zone's connection to the inter server
// (Client\InterServerClient\C2InterServerClientPacketHandler.cpp, base build PDB): it cuts the received bytes into
// packets and dispatches them; the inter server's own packets are its base's (CISvrIOPacketHandler, no source).
#pragma once
#include "AegisChanges.h"
#include "../../ISvrIOPacketHandler.h"

struct PACKET_IZ_INSTANTMAP_ADD3;
struct PACKET_IZ_INSTANTMAP_REMOVE3;
struct PACKET_IZ_INSTANTMAP_PLAYER_ENTER3;

class C2InterServerClientPacketHandler : public CISvrIOPacketHandler
{
public:
	unsigned long m_dwLastRecvPacketTM;  // +0x3c14: when the last packet came (the live ping reads it)
	virtual int OnProcess();
private:
	virtual int DispatchPacket(short in_Header, int in_Length);
	void OnIZ_INSTANTMAP_ADD3(const PACKET_IZ_INSTANTMAP_ADD3& in_Packet);
	void OnIZ_INSTANTMAP_REMOVE3(const PACKET_IZ_INSTANTMAP_REMOVE3& in_Packet);
	void OnIZ_INSTANTMAP_PLAYER_ENTER3(const PACKET_IZ_INSTANTMAP_PLAYER_ENTER3& in_Packet);
	void OnIZ_ACK_GUILDSTORAGE_PERM(const struct PACKET_IZ_ACK_GUILDSTORAGE_PERM& in_Packet);
	void OnIZ_CSAUTH_STATE(const struct PACKET_IZ_CSAUTH_STATE& in_Packet);
	void OnIZ_OPEN_GUILDSTORAGE(const struct PACKET_IZ_ACK_OPEN_GUILD_STORAGE& in_Packet);
	void OnIZ_CLOSE_GUILDSTORAGE(const struct PACKET_IZ_ACK_CLOSE_GUILD_STORAGE& in_Packet);
	void OnIZ_OTHER_ZONE_PC_SEND_MSG(const struct PACKET_IZ_OTHER_ZONE_PC_SEND_MSG& in_Packet);
	void OnIZ_ACK_WHISPER02(const struct PACKET_IZ_ACK_WHISPER02& in_Packet);
	void OnIZ_WHISPER02(const struct PACKET_IZ_WHISPER02& in_Packet);
	void OnIZ_CALL_REFUSED(const struct PACKET_IZ_CALL_REFUSED& in_Packet);
	void OnIZ_REFINING_BROADCAST(struct PACKET_IZ_REFINING_BROADCAST& in_Packet);  // 0x749927, name ours
	void OnIZ_FAMILY_END(const struct PACKET_IZ_FAMILY_END& in_Packet);  // 0x749252, name ours
	void OnIZ_MACRO_DETECTOR_IMAGE(const struct PACKET_ZI_MACRO_DETECTOR_IMAGE& in_Packet);  // 0x74942b, name ours
	void OnIZ_RELAY(const int in_Length, const char* in_pPacket);  // the length isn't read
	void OnBargainSaleSold(const struct RELAY_BARGAIN_SALE_SOLD& in_Sold);
	void OnBargainSaleApplied(const ITEMID in_ITID);
	void OnBargainSaleRemoved(const ITEMID in_ITID);
public:
	C2InterServerClientPacketHandler();
	virtual ~C2InterServerClientPacketHandler();
};
