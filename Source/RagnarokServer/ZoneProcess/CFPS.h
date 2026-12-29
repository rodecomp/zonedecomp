// CFPS: how long the main loop's turns take, to the critical error log once in a while (ASB7 0x424929-0x424a2c). ASB7 only.
// The class name is Gravity's (RTTI), the members' are ours.
#pragma once
#include "AegisBuilds.h"

class CFPS  // 0x30 bytes
{
public:
	CFPS();
	virtual ~CFPS();

	// the start of a turn, and the end of the last one: after in_Period ms of turns their average and maximum are written
	void Check(const __int64 in_Period);  // 0x424956

private:
	__int64 m_Count;  // +0x8
	__int64 m_Sum;  // +0x10
	__int64 m_Max;  // +0x18
	__int64 m_StartTime;  // +0x20
	bool m_isStarted;  // +0x28
};
