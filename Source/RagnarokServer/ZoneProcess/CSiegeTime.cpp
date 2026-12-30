#define _USE_32BIT_TIME_T
#include "stdafx.h"
#include <time.h>
#include <string.h>
#include "ZoneProcessStuff.h"
#include "SiegeTimeAsb6.h"

// OFFSET: 0x0074A939
// FUNCTION: fn_21434
CSiegeTime::CSiegeTime(int in_period, int in_seconds, const int* in_wait, const int* in_isDay, const int* in_next, const int* in_hour)
{
	m_period = in_period;
	m_seconds = in_seconds;
	memset(m_wait, 0, sizeof(m_wait));
	memcpy_s(m_wait, sizeof(m_wait), in_wait, sizeof(m_wait));
	memset(m_isDay, 0, sizeof(m_isDay));
	memcpy_s(m_isDay, sizeof(m_isDay), in_isDay, sizeof(m_isDay));
	memset(m_next, 0, sizeof(m_next));
	memcpy_s(m_next, sizeof(m_next), in_next, sizeof(m_next));
	memset(m_hour, 0, sizeof(m_hour));
	memcpy_s(m_hour, sizeof(m_hour), in_hour, sizeof(m_hour));
}

// OFFSET: 0x0074AA29
// FUNCTION: fn_21436
bool CSiegeTime::IsSiege() const
{
	time_t now = GetServerTime();
	struct tm* t = localtime(&now);
	if (m_isDay[t->tm_wday] == 0)
		return false;
	return t->tm_hour >= m_hour[t->tm_wday] && t->tm_hour < m_period + m_hour[t->tm_wday];
}

// OFFSET: 0x0074A9C1
// FUNCTION: fn_21435
long CSiegeTime::GetNext() const
{
	time_t now = time(NULL);
	struct tm* t = localtime(&now);
	int h;
	if (m_isDay[t->tm_wday] != 0 && t->tm_hour < m_period + m_hour[t->tm_wday])
		h = m_hour[t->tm_wday] - t->tm_hour;
	else
		h = m_hour[m_next[t->tm_wday]] + (m_wait[t->tm_wday] + 1) * 24 - t->tm_hour;
	h *= 60;
	now += 60 - t->tm_sec;
	h -= t->tm_min;
	h *= 60;
	now += h - 60;
	return now;
}
