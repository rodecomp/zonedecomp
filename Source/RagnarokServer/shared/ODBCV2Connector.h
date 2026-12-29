// CODBCV2Connector: the lobby server's copy as the base build has it (PDB): a file DSN connection type and its
// m_strFileDSN; the constructor takes the file DSN and the password only.
#pragma once


#ifndef	__CODBCV2CONNECTOR_H
#define __CODBCV2CONNECTOR_H

#include	<string>

using namespace std;

//2006.9.20 Kim Jin Gyu
class CODBCV2;
class CODBCV2Connector
{
	public:
		enum enumConncetType{
			UNKNOWN_CONNECT_TYPE,
			DSN_CONNECT_TYPE,
			DRIVER_CONNECT_TYPE,
			FILE_DSN_CONNECT_TYPE
		};

	protected:
		SQLHENV	m_copyhENV;
		SQLHDBC m_copyhDBC;
		string  m_strDSN;
		string  m_strID;
		string  m_strPassword;
		string  m_strDB;
		HANDLE	m_hThread;
		const enum enumConncetType m_ConnectType;

		class CState
		{
			public:
				enum enumState{
					STATE_DISCONNECT,
					STATE_CONNECT,
					STATE_CONNECT_TRY,
				};
			private:
				CRITICAL_SECTION m_CS;
				enum enumState	 m_State;
			public:
				void operator = (const enum enumState in_rhs);
				bool operator == (const enum enumState& in_Rhs);
				bool operator != (const enum enumState& in_Rhs);

			public:
				CState(const enum enumState in_State);
				~CState(void);
		};
		CState m_State;
		string  m_strFileDSN;


	private:
		static unsigned int WINAPI ThreadFunctionCaller(void* in_pParam);
		bool Connect(void);

	protected:
		bool isConnect(void);
		void AsyncConnect(void);
		void Disconnect(void);
		void SyncConnect(void);

	protected:
		CODBCV2Connector(
			const SQLHENV in_hENV,
			const SQLHDBC in_hDBC,
			string in_strFileDSN,
			string in_strPassword,
			enum enumConncetType in_ConnectType);

		virtual ~CODBCV2Connector(void);
		friend class CODBCV2;
};

#endif
