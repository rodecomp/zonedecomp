// CITZMsg: a command for the item server's player (CCharacterMgr::SendCommand), as the Genetic's effect states build
// it: an amount to add (+0x10) or take (+0x11) from a status. Only the fields the units in source fill are named; the
// rest of the class (base build PDB, no source) is not declared yet.
#pragma once
#include "AegisBuilds.h"

// ASB7's scripts count in 64 bits (__ZONESCRIPT_INT64, 2017/06/22): the five parameters are __int64 and the command is
// at +0x28 (0x43dd4b clears the parameters; 0x6ec5a8 and its 67 twins fill them). +0x2c is inferred for m_pad6.
typedef __int64 AEGIS_ITZPAR;

class CITZMsg
{
public:
	// OFFSET: 0x0043DD4B
	// FUNCTION: fn_01932
	CITZMsg() : m_pad0(0), m_statusID(0), m_amount(0), m_pad3(0), m_pad4(0) {}
	CITZMsg(int in_StatusID, int in_Command) : CITZMsg()  // the callers clear m_pad0 once more (0x5b1824)
	{
		m_pad0 = 0;
		m_statusID = in_StatusID;
		m_command = in_Command;
	}

	AEGIS_ITZPAR m_pad0;
	AEGIS_ITZPAR m_statusID;
	AEGIS_ITZPAR m_amount;
	AEGIS_ITZPAR m_pad3;
	AEGIS_ITZPAR m_pad4;
	int m_command;
	int m_pad6;  // not set by the constructor
	AEGIS_ITZPAR m_unknown30;  // the record has 0x38 bytes (two of them in 0x465e8d, 0x59e126's frame); no reader found
};
