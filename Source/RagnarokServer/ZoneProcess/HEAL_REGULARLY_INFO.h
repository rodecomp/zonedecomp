// HEAL_REGULARLY_INFO (base build PDB, 12 bytes): a regular HP/SP heal from equipment.
#pragma once

struct HEAL_REGULARLY_INFO
{
	unsigned long nextUpdateTime;
	unsigned long term;
	short amount;

	void Set(unsigned long in_Term, short in_Amount)
	{
		nextUpdateTime = timeGetTime() + in_Term;
		term = in_Term;
		amount = in_Amount;
	}
};
