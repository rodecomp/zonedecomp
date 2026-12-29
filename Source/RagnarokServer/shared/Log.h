// CLog: a buffered log file (shared/Log.h, from the lobby server's copy). The zone build keeps only what
// g_errorLog uses: the constructor, the destructor and Reset.
#ifndef	__LOG_H
#define __LOG_H

#pragma pack(1)

const	int MAX_LOG_BUFFER_SIZE	=	2048;

class	CLog {
	public:
					CLog();
		virtual		~CLog();
		void		Init(const char *, const char *);
		void		Insert(int, const char *);
		void		Reset();
		BOOL		SaveLog();
		int			GetFreeSize();

	protected:
		char		m_logFName[32];
		char		m_logDir[32];
		char 		m_buffer[MAX_LOG_BUFFER_SIZE];
		int			m_bufferSize;
		int			m_bufferCounter;
};

#pragma pack()

#endif 
