// CHSvrIOPacketHandler (HSvrIOPacketHandler.cpp, base build PDB; no source): the packet handler of the zone's
// connection to the H server.
#pragma once
#include "ISvrIOPacketHandler.h"
#include "HSvrIOPacketHandlerPackets.h"

#pragma pack(push, 1)
struct PACKET_HZ_CHAR_DELETED
{
	short PacketType;
	unsigned long GID;
};
#pragma pack(pop)

class CPC;

class CHSvrIOPacketHandler : public CPacketHandler
{
public:
	CHSvrIOPacketHandler();
	virtual ~CHSvrIOPacketHandler();
	virtual int OnProcess();
private:
	virtual int DispatchPacket(short in_Header, int in_Length);
	friend class C2CharacterServerClientPacketHandler;  // calls its base's for the packets it doesn't know
	void OnXX_CONNECT();
	void OnHZ_HZ_ZSVR_INFO(const PACKET_HZ_ZSVR_INFO& in_Packet);
	void OnDisconnect(int in_Length, int in_Header);
	void OnLogonRefuse(int in_Length);
	void OnLogonPermit(int in_Length);
	void OnMapMove(unsigned long in_AID, unsigned long in_Receiver);
	void OnHServerRestart(int in_Length);
	void OnInfoRemainTime(int in_Length);
	void OnResRemainTime(int in_Length);
	void OnHZ_PERSONAL_INFORMATION_2ND(const PACKET_HZ_PERSONAL_INFORMATION_2ND* in_pPacket);
	void OnHZ_LOGON_TW(const PACKET_HZ_LOGON_TW& in_Packet);
	void OnNotifyPCBangPlayingTime(int in_Length);
	void OnHZ_CHAR_NAME_CHANGED(const PACKET_HZ_CHAR_NAME_CHANGED& in_Packet);
	void OnHZ_CHAR_DELETED(const PACKET_HZ_CHAR_DELETED& in_Packet);
	void OnHZ_USER_COUNT_REQ(const PACKET_HZ_USER_COUNT_REQ& in_Packet);
	void OnHZ_AUTH_ACK(const PACKET_HZ_AUTH_ACK& in_Packet);
	void OnXX_DISCONNECT(const PACKET_XX_DISCONNECT& in_Packet);

	unsigned long m_OverPopulationCheckTM;  // +0x8
	bool m_bOverPopulation;  // +0xc
};

void SendPacket_ZC_ACCEPT_ENTER2(CPC* const in_cpPlayer);
