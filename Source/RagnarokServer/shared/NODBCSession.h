// The pooled ODBC sessions of ASB6 (and ASB7): NODBCSessionMgr keeps, by name ("character", "global", "script",
// "ipinfo", "cash"), a number of connections; a query borrows one and gives it back. A session whose query failed is
// disconnected, and NODBCSessionThread connects it again. Class names are the target's (RTTI and its assert texts);
// member names are ours. NODBCSessionAsb6.inc holds the functions.
//
// The zone's database classes ask through AEGIS_DB_SESSION(name), at the top of a query function: for ASB6 it takes a
// session for the function's length and hides CODBC's m_hdbc and DBTrace with its own, so the 2013 code below it runs
// on the session, and DBTrace also has it connected anew. Without AEGIS_ASB6 it is nothing.
#pragma once

#include "stdafx.h"
#include <deque>
#include <hash_map>
#include <string>
#include <utility>
#include <vector>
#include "N3Inter.h"
#include "N3MessageQueue.h"
#include "N3Object.h"
#include "N3Thread.h"
#include "../ZoneProcess/AegisBuilds.h"

// the sessions' names (0x94e428-0x94e444); the namespace's and the variables' names are ours
namespace DBNAME
{
	extern const char* global;
	extern const char* character;
	extern const char* script;
	extern const char* ipinfo;
	extern const char* cash;
	extern const char* log;
}

// one connection
class NODBCSessionObject
{
public:
	NODBCSessionObject(const std::string in_Name, const std::string in_ConnectionStr);
	virtual ~NODBCSessionObject();

	bool isOK() const;
	bool Connect();
	void Disconnect();
	bool isConnect() const;
	SQLHDBC GetDBCHandle() const { return m_hDbc; }
	const std::string GetName() const;

private:
	bool Create();

	const std::string m_Name;           // +4
	const std::string m_ConnectionStr;  // +0x20
	bool m_bOK;                         // +0x3c
	SQLHENV m_hEnv;                     // +0x40
	SQLHDBC m_hDbc;                     // +0x44
};

// connects the sessions it is sent
class NODBCSessionThread : public N3Object, public N3Thread, public N3Inter
{
public:
	enum
	{
		MSG_QUIT = 0x720000,
		MSG_REQUEST_CONNECT = 0x720001,  // wParam: the NODBCSessionObject
	};

	NODBCSessionThread();
	virtual ~NODBCSessionThread();

	bool isOK() const { return m_bOK; }
	bool Start();
	void Stop();
	virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
	virtual void PostThreadQuitMessage();

private:
	virtual unsigned int ThreadFunction();

	bool m_bOK;
	N3MessageQueue m_MessageQueue;
};

class NODBCSessionMgr : public N3Object, public N3Inter
{
public:
	enum
	{
		MSG_RESPONSE_CONNECT = 0x710000,  // wParam: the NODBCSessionObject; connected or not
	};

	static bool CreateInstance();
	static void DestroyInstance();
	static NODBCSessionMgr* GetObj() { return m_cpSelf; }

	bool Start();
	void Stop();
	// connects in_Count sessions; false and the reason if one fails
	std::pair<bool, std::string> AddSession(const std::string in_Name, const std::string in_ConnectionStr,
		const unsigned int in_Count);
	NODBCSessionObject* GetSession(const std::string in_Name);  // NULL: none is free
	void ReturnSession(NODBCSessionObject* in_cpSession);
	virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);

private:
	NODBCSessionMgr();
	virtual ~NODBCSessionMgr();

	bool Create(int);
	void Destroy();
	void ProcessMessage();
	class lcSession
	{
	public:
		lcSession(const std::string in_Name, const std::string in_ConnectionStr, const unsigned int in_Count);
		// OFFSET: 0x0076A11B
		// FUNCTION: fn_22373
		virtual ~lcSession() {}

	public:
		std::string Name;
		std::string ConnectionStr;
		unsigned int Count;
		std::vector<NODBCSessionObject*> AllList;
		std::vector<NODBCSessionObject*> ConnectingList;
		std::deque<NODBCSessionObject*> FreeList;
	};
	typedef stdext::hash_map<std::string, lcSession> SESSIONMAP;

	SESSIONMAP m_SessionMap;        // +0xc
	bool m_bOK;                     // +0x38
	CRITICAL_SECTION m_CS;          // +0x3c
	N3MessageQueue m_MessageQueue;  // +0x54
	NODBCSessionThread* m_cpThread; // +0x90

	static NODBCSessionMgr* m_cpSelf;  // target 0x860e40
};

// A statement on a borrowed session, which goes back to the pool with the handler: what ASB6's database classes query
// through. The twin of the asynchronous works' NODBCHandler. Declared as in the 2014-09-17 PDB, which also names
// UnBind, GetData, CloseCursor, PutData and ParamData.
class NODBCSessionHandler
{
public:
	bool isOK() const { return m_bOK; }
	SQLRETURN ExecDirect(std::string in_Query);
	SQLRETURN BindCol(SQLUSMALLINT in_ColumnNumber, SQLSMALLINT in_TargetType, SQLPOINTER in_TargetValue,
		SQLINTEGER in_BufferLength, SQLINTEGER* out_StrLen_or_Ind);
	SQLRETURN BindParameter(SQLUSMALLINT in_ParameterNumber, SQLSMALLINT in_InputOutputType,
		SQLSMALLINT in_ValueType, SQLSMALLINT in_ParameterType, SQLUINTEGER in_ColumnSize,
		SQLSMALLINT in_DecimalDigits, SQLPOINTER in_ParameterValue, SQLINTEGER in_BufferLength,
		SQLINTEGER* in_StrLen_or_Ind);
	SQLRETURN Fetch();
	SQLRETURN MoreResults();
	// frees the statement and closes the connection: the pool connects the session anew
	void Disconnect();
	operator SQLHSTMT() { return m_hStmt; }
	std::string GetErrorString();  // 0x6d4e1c, name ours: the texts of the statement's errors, one after the other
	void OutputErrorString(const char* in_pSourceFileName, const int in_SourceLineNum, const char* in_pMessage);

public:
	NODBCSessionHandler(const std::string in_Name);
	virtual ~NODBCSessionHandler();

private:
	bool m_bOK;
	NODBCSessionObject* m_cpODBCSessionObject;
	SQLHSTMT m_hStmt;
};

// A borrowed session, given back at the scope's end: for the database classes still written the 2013 way, which
// allocate the statement themselves. The target has only NODBCSessionHandler.
class NODBCSessionScope
{
public:
	explicit NODBCSessionScope(const char* in_pName);
	~NODBCSessionScope();

	SQLHDBC GetDBCHandle() const { return m_cpSession != NULL ? m_cpSession->GetDBCHandle() : SQL_NULL_HDBC; }
	// logs the statement's error; the session is connected anew afterwards
	void operator()(const char* in_pSourceFileName, int in_SourceLineNum, SQLSMALLINT in_Type, SQLHANDLE in_Handle);
	void SetError() { m_bError = true; }
	// a statement's or a fetch's result: true with SQL_SUCCESS (or its _WITH_INFO), false at the data's end and on an
	// error; the first error is traced
	bool Check(SQLRETURN in_Ret, SQLHANDLE in_hStmt, const char* in_pSourceFileName, int in_SourceLineNum);

private:
	NODBCSessionScope(const NODBCSessionScope&);
	NODBCSessionScope& operator=(const NODBCSessionScope&);

	NODBCSessionObject* m_cpSession;
	bool m_bError;
	bool m_bEnd;  // SQL_NO_DATA was seen
};

#define AEGIS_DB_SESSION(name) NODBCSessionScope DBTrace(name); SQLHDBC m_hdbc = DBTrace.GetDBCHandle();
// after a statement or a fetch the 2013 code does not check
// a fetch loop's condition: 2013 goes on after an error, ASB6 stops
// the source files' names in the log: ASB6 names them after their class
