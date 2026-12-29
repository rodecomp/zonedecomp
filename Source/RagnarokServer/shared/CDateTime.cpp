// CDateTime.cpp: implementation of the CDateTime class.
//
//////////////////////////////////////////////////////////////////////

#include "CDateTime.h"
#include "AegisChanges.h"
#include "../NetLib/SimpleAssert.h"
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
// CDateTime - absolute time


// OFFSET: 0x007566C2
// FUNCTION: fn_21899
CDateTime::CDateTime(const time_t in_time)
{
	m_time = in_time;
}

CDateTime::CDateTime()
{

}

// FOLDED: fn_00591
CDateTime::~CDateTime()
{

}

// OFFSET: 0x00756661
// FUNCTION: fn_21898
CDateTime::CDateTime(int nYear, int nMonth, int nDay, int nHour, int nMin, int nSec, int nDST)
{
	struct tm atm;
	atm.tm_sec = nSec;
	atm.tm_min = nMin;
	atm.tm_hour = nHour;
	atm.tm_mday = nDay;
	atm.tm_mon = nMonth - 1;        // tm_mon is 0 based
	atm.tm_year = nYear - 1900;     // tm_year is 1900 based
	atm.tm_isdst = nDST;
	m_time = mktime(&atm);
}

void CDateTime::GetNowTime(void)
{
	time_t  the_time;

	m_time = time(&the_time);
}

// OFFSET: 0x0075675A
// FUNCTION: fn_21902
void CDateTime::SetTime(short int  nYear, short int  nMonth, short int  nDay, short int  nHour)
{
	struct tm atm;
	atm.tm_sec = 0;
	atm.tm_min = 0;
	atm.tm_hour = nHour;
	atm.tm_mday = nDay;
	atm.tm_mon = nMonth - 1;        // tm_mon is 0 based
	atm.tm_year = nYear - 1900;     // tm_year is 1900 based
	m_time = mktime(&atm);
}

void CDateTime::GetTime(short int  &Year, short int  &Month, short int  &Day, short int  &Hour)
{
	struct tm* atm;
	atm = localtime(&m_time);

	Year = atm->tm_year + 1900;
	Month = atm->tm_mon + 1;
	Day = atm->tm_mday;
	Hour = atm->tm_hour;
}

void CDateTime::AddTime(int Day, int Hour, int Min)
{
	struct tm* atm;
	atm = localtime(&m_time);

	atm->tm_mday = atm->tm_mday + Day;
	atm->tm_hour = atm->tm_hour + Hour;
	atm->tm_min = atm->tm_min + Min;
	m_time = mktime(atm);
}

BOOL CDateTime::CheckTimeOut(time_t NowTime)
{
	double elapsed_time = difftime(m_time, NowTime);

	if(elapsed_time < 0) return TRUE;

	return FALSE;
}


// OFFSET: 0x007566D0
// FUNCTION: fn_21900
CDateTime::operator TIMESTAMP_STRUCT()
{
	TIMESTAMP_STRUCT Ret={0,};

	if(m_time < 0){
		sAssertM(false,"from function ::localtime(&m_time) parameter time_t is must be >= 0");
		m_time = 0;
	}

	struct tm time = *(::localtime(&m_time));
	Ret.year   = time.tm_year + 1900;//Year (current year minus 1900). 
	Ret.month  = time.tm_mon + 1;//Month (0 ? 11; January = 0). 
	Ret.day    = time.tm_mday;
	Ret.hour   = time.tm_hour;
	Ret.minute = time.tm_min;
	Ret.second = time.tm_sec;
	Ret.fraction = 0;
	return Ret;
}





