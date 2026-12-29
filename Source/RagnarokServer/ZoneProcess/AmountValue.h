// AmountValue (base build PDB, 8 bytes): a status amount a skill gives, until when (CActor's m_statusEffInfo).
#pragma once

struct AmountValue
{
	AmountValue(unsigned long in_Time, int in_ResetAmount) : time(in_Time), resetAmount(in_ResetAmount) {}

	unsigned long time;
	int resetAmount;
};
