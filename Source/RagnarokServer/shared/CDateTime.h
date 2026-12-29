// CDateTime.h: interface for the CDateTime class.
// The zone's copy of the lobby server's: SetTime and GetTime without minutes and seconds, and without CheckTimeOut()
// and the GetYear...GetSec accessors (the base build has none of them).
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CDATETIME_H__CD9A118E_8A54_4037_A9C9_9ABEBA4C79B3__INCLUDED_)
#define AFX_CDATETIME_H__CD9A118E_8A54_4037_A9C9_9ABEBA4C79B3__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "StdAfx.h"
#include <time.h>


class CDateTime
{
	public:
		void	AddTime(int nDay, int nHour, int nMin = 0);
		BOOL	CheckTimeOut(time_t NowTime);
		void	GetNowTime(void);
		void	SetTime(short int nYear, short int  nMonth, short int  nDay, short int  nHour);
		void	GetTime(short int  &nYear, short int  &nMonth, short int  &nDay, short int  &nHour);
		time_t	GetTime_t(void)	{ return m_time; }; 
		operator TIMESTAMP_STRUCT();
		operator time_t(){ return m_time; };

	private:
		time_t	m_time;

	public:
		CDateTime(const time_t in_time);
		CDateTime();
		CDateTime(int nYear, int nMonth, int nDay, int nHour, int nMin, int nSec, int nDST);
		~CDateTime();
};


#endif // !defined(AFX_CDATETIME_H__CD9A118E_8A54_4037_A9C9_9ABEBA4C79B3__INCLUDED_)
