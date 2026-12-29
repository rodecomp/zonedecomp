// CRACE_INFO (base build PDB; no source), partial: a player's resistance and damage tables by race and size
// (CPC::m_RaceInfo, +0x578).
#pragma once
#include <windows.h>

#include "AegisBuilds.h"

class CRACE_INFO
{
public:
	enum { RACE_COUNT = 12 };  // 0x4a0154
	enum FIELD_TYPE
	{
		FIELD_IGNOREDEFCOUNT,
		FIELD_COMAPERCENT,
		FIELD_SPAMOUNT_ATTACK,
		FIELD_SPAMOUNT_KILL,
		FIELD_PLUSDAMAGESELF,
		FIELD_PLUSEXPPERCENT,
		FIELD_PLUSCRIPERCENT,
		FIELD_PLUSMDAMAGEPERCENT,
		FIELD_IGNOREMDEFPERCENT,
		FIELD_IGNOREDEFPERCENT,
		FIELD_PLUSBYRACE,
		FIELD_RESISTBYRACE,
		FIELD_LAST
	};
};
