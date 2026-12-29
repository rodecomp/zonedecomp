#include "AegisChanges.h"
// LTCG builds the constructor for its one object, g_errorLog (ZoneProcess2nd.cpp), and passes Reset's `this` in eax.
// Init, Insert, GetFreeSize and SaveLog aren't in the base build: nothing calls them and its linker dropped them, so
// their bodies in this build are unknown (the lobby server's shared/Log.cpp has them).
#include	"stdafx.h"
#include	"Log.h"
#include	"stdio.h"


// OFFSET: 0x007676AD
// FUNCTION: fn_22285
CLog :: CLog() 
{
	m_bufferSize = MAX_LOG_BUFFER_SIZE;
	m_bufferCounter = 0;
	strcpy(m_logFName, "");
	strcpy(m_logDir, "");
}

// OFFSET: 0x007676E9
// FUNCTION: fn_22286
CLog :: ~CLog()
{
	m_bufferCounter = 0;
	m_logFName[0] = '\0';
	m_logDir[0] = '\0';
}

// OFFSET: 0x00767719
// FUNCTION: fn_24754
void	CLog :: Reset() 
{
	m_bufferCounter	= 0;
	m_logFName[0]	= '\0';
	m_logDir[0]		= '\0';
}

