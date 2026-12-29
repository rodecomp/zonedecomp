// CCSAuth (GameGuard's server library, base build PDB, 0x78 bytes): a player's GameGuard authentication state
// (CPCPacketHandler::m_GameGuardAuth). Partial: its unit has no source.
#pragma once

class CCSAuth
{
public:
	CCSAuth();
	~CCSAuth();
	void Init();

	unsigned long m_state[0x78 / 4];
};
