// ExtendedODBC: CODBC with parameterised queries (from the lobby server's shared/ExtendedODBC.h; the zone build
// takes the statement handle by value and connects through CODBC::Init's file DSN).
#ifndef _EXTENDEDODBC__
#define	_EXTENDEDODBC__

#include	"ODBC.h"

#define		MAX_ODBC_PARAM		30
#define		MAX_BUFFER_LENGTH	256

typedef struct {
	SQLINTEGER	m_cdValue;
	int			m_nParam;
	char		m_szParam[MAX_BUFFER_LENGTH];
} SODBCPARAM;

class	CExtendedODBC : public CODBC {
	public:
		CExtendedODBC();
		// Not declared `virtual` (it is, through the base class): LTCG then passes `this` on the stack, as in the base build.
		~CExtendedODBC();
		BOOL	Connect(LPCSTR lpszDSN, LPCSTR lpszPassword);
		BOOL	Query(HSTMT hStmt, LPCSTR lpszQuery, ...);
		BOOL	AllocStmt(HSTMT *phStmt);
		void	FreeStmt(HSTMT *phStmt, int nOption = SQL_DROP);
		void	GetErrorString(HSTMT hStmt, LPSTR lpszError);
		BOOL	IsError(SQLRETURN sqlResult);
};

#endif
