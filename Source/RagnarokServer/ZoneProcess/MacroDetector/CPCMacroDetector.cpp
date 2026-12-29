// CPCMacroDetector: a player's side of the macro detector (ASB7), see CMacroDetectorMgr.h.
#include "../PC.h"  // first: winsock2.h before windows.h
#include "../AegisBuilds.h"
#include "CPCMacroDetector.h"

// OFFSET: 0x006FD6BD
// FUNCTION: fn_19168
CPCMacroDetector::CPCMacroDetector()
	: m_ImageID(0), m_TryCount(0), m_LimitTime(0), m_isWaiting(false)
{
}

// OFFSET: 0x006FD6D4
// FUNCTION: fn_19169
CPCMacroDetector::~CPCMacroDetector()
{
}

// OFFSET: 0x006FD6FD
// FUNCTION: fn_19171
void CPCMacroDetector::Init()
{
	m_ImageID = 0;
	m_TryCount = 0;
	m_LimitTime = 0;
	m_isWaiting = false;
}

// OFFSET: 0x006FD70C
// FUNCTION: fn_19172
void CPCMacroDetector::ExtendTime()
{
	m_LimitTime = timeGetTime() + ANSWER_TIME;
}

// OFFSET: 0x006FD71F
// FUNCTION: fn_19173
void CPCMacroDetector::Start()
{
	m_TryCount = TRY_COUNT;
	m_LimitTime = timeGetTime() + ANSWER_TIME;
	m_isWaiting = true;
}

// OFFSET: 0x0047B290
// FUNCTION: fn_03623
void CPCMacroDetector::DecreaseTry()
{
	--m_TryCount;
}
