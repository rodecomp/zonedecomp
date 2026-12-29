// CMsg (base build PDB): a message between the zone's servers (item server, NPC server): five parameters and an ID
#pragma once
#include "AegisChanges.h"
#include "ITZMsg.h"  // AEGIS_ITZPAR: ASB7 has 64-bit parameters and the ID at +0x28 (0x549d06)

class CMsg
{
public:
	unsigned long GetMsgID() { return m_MID; }
	void SetMsgID(unsigned long in_MID) { m_MID = in_MID; }

public:
	AEGIS_ITZPAR par1;
	AEGIS_ITZPAR par2;
	AEGIS_ITZPAR par3;
	AEGIS_ITZPAR par4;
	AEGIS_ITZPAR par5;

private:
	unsigned long m_MID;  // +0x14
};
