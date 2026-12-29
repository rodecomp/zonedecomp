// ODBC: a database connection through an ODBC file DSN, and a statement handle (from the lobby server's
// shared/ODBC.h; the zone build connects with a file DSN and a password and logs to NCriticalErrorLog).
#ifndef __ODBC_H
#define	__ODBC_H

#include	"stdafx.h"

#pragma pack(1)

enum {
	DSN_CONNECT_TYPE, DRIVER_CONNECT_TYPE,
};

enum {
	DBERR_NORECORD	= 0,
	DBERR_NULLDATA	= -1,
	DBERR_FAIL		= -2,
};

const	int MAXBUFLEN	 = 255;

class	CODBC {
public:
						CODBC();
		virtual			~CODBC();
		void			Reset();
		void			GetErrorString(HSTMT hStmt, LPSTR lpszError);
		BOOL			Init(const char *FileDSN, const char *PWD);
protected:
		SQLHENV			m_henv;
		SQLHDBC			m_hdbc;
		SQLHSTMT		m_hstmt;
		RETCODE			m_retcode;
};

class   CDBStatement {
    public:
                    CDBStatement()   { m_hStmt = SQL_NULL_HSTMT; }
                    ~CDBStatement();
        operator    SQLHANDLE() const { return m_hStmt; }
        bool        Init(SQLHANDLE hDBC);

    private:
        SQLHANDLE   m_hStmt;
};

void	DBTrace(const char* in_pSourceFileName, int in_SourceLineNum, SQLSMALLINT type, SQLHANDLE handle);

#pragma pack()

#include "NODBCSession.h"  // ASB6's pooled connections: AEGIS_DB_SESSION

#endif
