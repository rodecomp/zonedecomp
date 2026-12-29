// CODBCV2: the lobby server's copy as the base build has it (Init takes the file DSN and the password).
// ODBCV2.h: interface for the CODBCV2 class.
//
//////////////////////////////////////////////////////////////////////

#pragma once


//2006.9.20 Kim Jin Gyu


#include "ODBCV2Connector.h"
class CODBCV2Handler;
class CODBCV2Connector;
class CODBCV2
{
	private:
		SQLHENV			  m_henv;
		SQLHDBC			  m_hdbc;
		CODBCV2Connector* m_cpConnector;

	public:
		bool	Init(
					const string in_strFileDSN,
					const string in_strPassword,
					const enum CODBCV2Connector::enumConncetType in_eConnectType,
					const bool in_bConnect);

		const SQLHDBC GetDBCHandle(void);
		void Disconnect(void);
		void AsyncConnect(void);
		bool SyncConnect(void);

	public:
		CODBCV2(void);
		virtual ~CODBCV2(void);
		friend class CODBCV2Handler;

};
