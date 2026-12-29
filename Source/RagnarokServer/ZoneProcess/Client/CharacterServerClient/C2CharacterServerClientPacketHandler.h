// C2CharacterServerClientPacketHandler: the packet handler of the zone's connection to the character server
// (Client\CharacterServerClient\C2CharacterServerClientPacketHandler.cpp, base build PDB): it cuts the received bytes
// into packets and dispatches them; the H server's own packets are its base's (no source).
#pragma once
#include "../../CHSvrIOPacketHandler.h"

struct PACKET_HZ_PERSONAL_INFORMATION_TW;

class C2CharacterServerClientPacketHandler : public CHSvrIOPacketHandler
{
public:
	unsigned long m_dwLastRecvPacketTM;  // +0x10 (the live ping reads it)
	virtual int OnProcess();
private:
	virtual int DispatchPacket(short in_Header, int in_Length);
	void OnHZ_PERSONAL_INFORMATION_TW(const PACKET_HZ_PERSONAL_INFORMATION_TW* in_pPacket);
public:
	C2CharacterServerClientPacketHandler();
	virtual ~C2CharacterServerClientPacketHandler();
};
