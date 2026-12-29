// EFFECTIVE_INFO (base build PDB, 24 bytes): one effective state of an actor (CActor's effective list).
#pragma once

struct EFFECTIVE_INFO
{
	int TotalMS;  // the members below are 4 further on; name ours: the effect's whole time, only set for players
	unsigned long time;  // +0
	int val[3];  // +4
	unsigned int Attr;  // +0x10
	int bDeleteDBWhenReset;  // +0x14
};

// what ASB6's CActor::GetEffectiveAll (0x517fb0) returns: the first 16 bytes of an EFFECTIVE_INFO (Gravity's: a tr1::tuple)
struct EFFECTIVE_INFO_COPY
{
	EFFECTIVE_INFO_COPY(unsigned long in_Time, int in_Val1, int in_Val2, int in_Val3)
		: val3(in_Val3), val2(in_Val2), val1(in_Val1), time(in_Time) {}

	// 0x56b887: the program's tuple keeps its last element first
	int val3;  // +0
	int val2;  // +4
	int val1;  // +8
	unsigned long time;  // +0xc
};
