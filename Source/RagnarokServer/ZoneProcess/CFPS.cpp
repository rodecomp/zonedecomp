// CFPS (ASB7, see the header).
#include <winsock2.h>
#include <windows.h>
#include <mmsystem.h>
#include "CFPS.h"

#include "NCriticalErrorLog.h"

CFPS::~CFPS()
{
}

CFPS::CFPS()
	: m_Count(0), m_Sum(0), m_Max(0), m_StartTime(0), m_isStarted(false)
{
}

// Every second call only ends a turn: the turn it starts is not measured (the target's way, 0x42497a clears the flag).
void CFPS::Check(const __int64 in_Period)
{
	if (!m_isStarted)
	{
		m_StartTime = timeGetTime();
		m_isStarted = true;
		return;
	}
	m_isStarted = false;

	const __int64 elapsed = timeGetTime() - m_StartTime;
	++m_Count;
	m_Sum += elapsed;
	if (elapsed > m_Max)
		m_Max = elapsed;
	if (m_Sum < in_Period)
		return;
	NCriticalErrorLog::GetObj()->WriteFmt("CFPS.cpp", 0x25, "[FPS] Ave: %I64d Max: %I64d", m_Sum / m_Count, m_Max);
	m_Sum = 0;
	m_Count = 0;
	m_Max = 0;
}
