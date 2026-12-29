#ifndef __ERRORLOG_H__
#define __ERRORLOG_H__

//	ErrorLog
//	========
//	The lobby server's copy as the base build has it: CmtLog and MoveLogFmt added; CriticalErrorLog,
//	CriticalErrorLogFmt and KillAllLog gone.

#include "stdafx.h"
#include <string>
#include "AegisChanges.h"

class CErrorLog  {

	public:
					CErrorLog();
		virtual		~CErrorLog();

		void		CmtLog(unsigned long in_AID, std::string in_CharName, std::string in_MapName, int in_x, int in_y, int in_type);
		void		MoveLog(char *buf);
		void		MoveLogFmt(const char* in_pFmt,...);
		void		CreateLog(char *buf);
		void		PacketErrorLog(char *buf, DWORD IP);

	private:
		CRITICAL_SECTION	m_csCriticalError;
};

extern	class CErrorLog		g_errorLogs;

#endif
