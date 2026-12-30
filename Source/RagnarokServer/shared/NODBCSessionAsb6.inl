// The pooled ODBC sessions (NODBCSession.h), included by ODBC.cpp behind AEGIS_ASB6. Target: 0x6989b8-0x69a1ff,
// 0x6ab27a-0x6ab5b6, 0x6ae643-0x6ae82c, 0x68ad00-0x68af70.
#include "NODBCSession.h"
#include "N3SyncObject.h"
#include "N3MessageMgr.h"
#include "NSystemAsb6.h"
#include "NCriticalErrorLog.h"
#include <algorithm>
#include <new>
#include <regex>
#include <string>
#include "ThreadText.h"

namespace DBNAME
{
	const char* global = "global";
	const char* character = "character";
	const char* script = "script";
	const char* ipinfo = "ipinfo";
	const char* cash = "cash";
	const char* log = "log";
}

// OFFSET: 0x0077B638
// FUNCTION: fn_22945
NODBCSessionObject::NODBCSessionObject(const std::string in_Name, const std::string in_ConnectionStr)
	: m_Name(in_Name), m_ConnectionStr(in_ConnectionStr)
{
	m_bOK = false;
	if (Create())
		m_bOK = true;
}

// OFFSET: 0x0077B6BA
// FUNCTION: fn_22946
NODBCSessionObject::~NODBCSessionObject()
{
	if (m_hDbc != SQL_NULL_HDBC)
	{
		SQLDisconnect(m_hDbc);
		SQLFreeHandle(SQL_HANDLE_DBC, m_hDbc);
		m_hDbc = SQL_NULL_HDBC;
	}
	if (m_hEnv != SQL_NULL_HENV)
	{
		SQLFreeHandle(SQL_HANDLE_ENV, m_hEnv);
		m_hEnv = SQL_NULL_HENV;
	}
}

bool NODBCSessionObject::isOK() const
{
	return m_bOK;
}

// OFFSET: 0x0077B94B
// FUNCTION: fn_22950
bool NODBCSessionObject::Create()
{
	m_hEnv = SQL_NULL_HENV;
	m_hDbc = SQL_NULL_HDBC;
	SQLRETURN ret = SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &m_hEnv);
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		return false;
	ret = SQLSetEnvAttr(m_hEnv, SQL_ATTR_ODBC_VERSION, (void*)SQL_OV_ODBC3, SQL_IS_INTEGER);
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		return false;
	return true;
}

// 0x75a3a2 (name ours): the password of a connection text stays out of the log
// OFFSET: 0x0075A3A2
// FUNCTION: fn_22075
static std::string HidePassword(std::string in_Text)
{
	const std::regex password("PWD=.*?;");
	return std::regex_replace(in_Text, password, std::string("PWD=XXX;"));
}

// OFFSET: 0x0077B768
// FUNCTION: fn_22948
bool NODBCSessionObject::Connect()
{
	SQLRETURN ret = SQLAllocHandle(SQL_HANDLE_DBC, m_hEnv, &m_hDbc);
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		return false;

	char szConnection[1024] = { 0 };
	_snprintf_s(szConnection, sizeof(szConnection), _TRUNCATE, "%s", m_ConnectionStr.c_str());
	char szOut[1024] = { 0 };
	ret = SQLDriverConnect(m_hDbc, NULL, (SQLCHAR*)szConnection, SQL_NTS, (SQLCHAR*)szOut, sizeof(szOut), NULL,
		SQL_DRIVER_NOPROMPT);
	if (ret != SQL_SUCCESS && ret != SQL_SUCCESS_WITH_INFO)
	{
		NCriticalErrorLog::GetObj()->WriteFmt(
			"d:\\taiwan\\20200323(episode171)\\ragnarokserver\\shared\\nsf(nexus server framework)\\odbc(open database connectivity)\\nodbcsessionobject.cpp", 85, "%s",
			HidePassword(szConnection).c_str());
		SQLCHAR state[64] = { 0 };
		SQLCHAR msg[1024] = { 0 };
		SQLINTEGER NativeError = 0;
		const SQLSMALLINT msgLen = sizeof(msg);
		for (int i = 1; i < 10; ++i)
		{
			ret = SQLGetDiagRec(SQL_HANDLE_DBC, m_hDbc, i, state, &NativeError, msg, msgLen, NULL);
			if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
				break;
			NCriticalErrorLog::GetObj()->WriteFmtAlways(
				"d:\\taiwan\\20200323(episode171)\\ragnarokserver\\shared\\nsf(nexus server framework)\\odbc(open database connectivity)\\nodbcsessionobject.cpp", 94, "%s, %d, %s, %d",
				state, NativeError, msg, msgLen);
		}
		SQLFreeHandle(SQL_HANDLE_DBC, m_hDbc);
		m_hDbc = SQL_NULL_HDBC;
		return false;
	}
	return true;
}

// OFFSET: 0x0077B92A
// FUNCTION: fn_22949
void NODBCSessionObject::Disconnect()
{
	if (m_hDbc != SQL_NULL_HDBC)
	{
		SQLDisconnect(m_hDbc);
		SQLFreeHandle(SQL_HANDLE_DBC, m_hDbc);
		m_hDbc = SQL_NULL_HDBC;
	}
}

// OFFSET: 0x0077B999
// FUNCTION: fn_22951
bool NODBCSessionObject::isConnect() const
{
	return m_hDbc != SQL_NULL_HDBC;
}

// FOLDED: fn_00152
const std::string NODBCSessionObject::GetName() const
{
	return m_Name;
}

// OFFSET: 0x0077EB19
// FUNCTION: fn_23006
NODBCSessionThread::NODBCSessionThread() : N3Thread("ODBCSessionThread")
{
	m_bOK = false;
	N3MessageMgr::GetObj()->Insert(GetMyID(), this);
	m_bOK = true;
}

// OFFSET: 0x0077EBA8
// FUNCTION: fn_23007
NODBCSessionThread::~NODBCSessionThread()
{
	N3MessageMgr::GetObj()->Remove(GetMyID(), this);
}

// FOLDED: fn_20857
bool NODBCSessionThread::Start()
{
	return this->Begin();
}

// OFFSET: 0x0073AF5C
// FUNCTION: fn_20858
void NODBCSessionThread::Stop()
{
	this->End();
}

// OFFSET: 0x0077EC80
// FUNCTION: fn_23012
void NODBCSessionThread::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam)
{
	m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}

// OFFSET: 0x0077EC6E
// FUNCTION: fn_23011
void NODBCSessionThread::PostThreadQuitMessage()
{
	m_MessageQueue.Put(MSG_QUIT, 0, 0);
}

// OFFSET: 0x0077EC8C
// FUNCTION: fn_23013
unsigned int NODBCSessionThread::ThreadFunction()
{
	while (true)
	{
		if (WaitForSingleObject(m_MessageQueue.GetSemaphoreHandle(), INFINITE) == WAIT_OBJECT_0)
		{
			std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> msg = m_MessageQueue.Get();
			if (std::tr1::get<0>(msg) == true)
			{
				switch (std::tr1::get<1>(msg))
				{
				case MSG_QUIT:
					return 0;
				case MSG_REQUEST_CONNECT:
					{
						NODBCSessionObject* const session = (NODBCSessionObject*)std::tr1::get<2>(msg);
						if (session == NULL)
							break;
						session->Connect();
						N3MessageMgr::GetObj()->Post(NODBCSessionMgr::GetObj()->GetMyID(), NODBCSessionMgr::MSG_RESPONSE_CONNECT,
							(unsigned int)session, 0);
					}
					break;
				}
			}
		}
		Sleep(10);
	}
}

NODBCSessionMgr* NODBCSessionMgr::m_cpSelf = NULL;

// OFFSET: 0x00769E31
// FUNCTION: fn_22365
NODBCSessionMgr::lcSession::lcSession(const std::string in_Name, const std::string in_ConnectionStr, const unsigned int in_Count)
	: Name(in_Name), ConnectionStr(in_ConnectionStr), Count(in_Count)
{
}

// OFFSET: 0x00769D1E
// FUNCTION: fn_22363
NODBCSessionMgr::NODBCSessionMgr()
{
	m_cpThread = NULL;
	m_bOK = false;
	InitializeCriticalSection(&m_CS);
	N3MessageMgr::GetObj()->Insert(GetMyID(), this);
	if (Create(10))
		m_bOK = true;
}

// OFFSET: 0x0076A079
// FUNCTION: fn_22372
NODBCSessionMgr::~NODBCSessionMgr()
{
	Destroy();
	N3MessageMgr::GetObj()->Remove(GetMyID(), this);
	DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x0076A1E6
// FUNCTION: fn_22377
bool NODBCSessionMgr::Create(int)
{
	m_cpThread = new (std::nothrow) NODBCSessionThread;
	if (m_cpThread == NULL)
		return false;
	if (!m_cpThread->isOK())
	{
		delete m_cpThread;
		m_cpThread = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x0076A2B8
// FUNCTION: fn_22379
void NODBCSessionMgr::Destroy()
{
	if (m_cpThread != NULL)
		m_cpThread->Stop();
	for (SESSIONMAP::iterator iter = m_SessionMap.begin(); iter != m_SessionMap.end(); ++iter)
	{
		for (std::vector<NODBCSessionObject*>::iterator session = iter->second.AllList.begin(); session != iter->second.AllList.end();
			++session)
			(*session)->Disconnect();
	}
	for (SESSIONMAP::iterator iter = m_SessionMap.begin(); iter != m_SessionMap.end(); ++iter)
	{
		for (std::vector<NODBCSessionObject*>::iterator session = iter->second.AllList.begin(); session != iter->second.AllList.end();
			++session)
			delete *session;
	}
	if (m_cpThread != NULL)
	{
		delete m_cpThread;
		m_cpThread = NULL;
	}
}

// OFFSET: 0x0076A24B
// FUNCTION: fn_22378
bool NODBCSessionMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) NODBCSessionMgr;
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x0076A333
// FUNCTION: fn_22380
void NODBCSessionMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0076A9D2
// FUNCTION: fn_22386
bool NODBCSessionMgr::Start()
{
	N3SyncObject sync(m_CS);
	if (m_cpThread->Start() == false)
		return false;
	return true;
}

// OFFSET: 0x0076AA14
// FUNCTION: fn_22387
void NODBCSessionMgr::Stop()
{
	N3SyncObject sync(m_CS);
	m_cpThread->Stop();
}

// OFFSET: 0x0076A63D
// FUNCTION: fn_22384
void NODBCSessionMgr::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam)
{
	m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}

// OFFSET: 0x0076A649
// FUNCTION: fn_22385
std::pair<bool, std::string> NODBCSessionMgr::AddSession(const std::string in_Name, const std::string in_ConnectionStr,
	const unsigned int in_Count)
{
	N3SyncObject sync(m_CS);
	const std::pair<SESSIONMAP::iterator, bool> inserted
		= m_SessionMap.insert(std::make_pair(in_Name, lcSession(in_Name, in_ConnectionStr, in_Count)));
	if (inserted.second == false)
		return std::make_pair(false, "m_SessionMap.insert()");

	lcSession& session = inserted.first->second;
	for (unsigned int i = 1; i <= session.Count; ++i)
	{
		char szSuffix[1024];  // each session's own end of the connection text: "-01;"
		memset(szSuffix, 0, sizeof(szSuffix));
		_snprintf_s(szSuffix, sizeof(szSuffix), _TRUNCATE, "-%02d;", i);
		NODBCSessionObject* cpSessionObject
			= new (std::nothrow) NODBCSessionObject(session.Name, session.ConnectionStr + std::string(szSuffix));
		if (cpSessionObject == NULL)
			return std::make_pair(false, "new( nothrow ) NODBCSessionObject()");
		if (cpSessionObject->isOK() == false)
		{
			delete cpSessionObject;
			return std::make_pair(false, "cpSessionObject->isOK()");
		}
		session.AllList.push_back(cpSessionObject);
	}
	for (std::vector<NODBCSessionObject*>::iterator object = session.AllList.begin(); object != session.AllList.end();
		++object)
	{
		NODBCSessionObject* const cpSessionObject = *object;
		if (cpSessionObject->Connect() == false)
			return std::make_pair(false, ThreadText("cpSessionObject->Connect()\n%s", HidePassword(in_ConnectionStr).c_str()));
		session.FreeList.push_back(cpSessionObject);
	}
	return std::make_pair(true, "good");
}

// the thread's answer about one session: connected, it is free; else the thread tries again
// OFFSET: 0x0076A34B
// FUNCTION: fn_22381
void NODBCSessionMgr::ProcessMessage()
{
	std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> msg = m_MessageQueue.Get();
	if (std::tr1::get<0>(msg) != true)
		return;
	if (std::tr1::get<1>(msg) != MSG_RESPONSE_CONNECT)
		return;
	NODBCSessionObject* const cpSession = (NODBCSessionObject*)std::tr1::get<2>(msg);
	if (cpSession == NULL)
		return;
	SESSIONMAP::iterator found = m_SessionMap.find(cpSession->GetName());
	if (found == m_SessionMap.end())
		return;
	const std::vector<NODBCSessionObject*>::iterator iter
		= std::find(found->second.ConnectingList.begin(), found->second.ConnectingList.end(), cpSession);
	if (iter == found->second.ConnectingList.end())
		return;
	if (cpSession->isConnect())
	{
		found->second.FreeList.push_back(cpSession);
		found->second.ConnectingList.erase(iter);
	}
	else
	{
		N3MessageMgr::GetObj()->Post(m_cpThread->GetMyID(), NODBCSessionThread::MSG_REQUEST_CONNECT, (unsigned int)cpSession, 0);
	}
}

// Without a free session the caller gets none this time: one answer of the thread is looked at, and when no session is
// being connected the pool gets one more. The next calls find them.
// OFFSET: 0x0076A41E
// FUNCTION: fn_22382
NODBCSessionObject* NODBCSessionMgr::GetSession(const std::string in_Name)
{
	N3SyncObject sync(m_CS);
	SESSIONMAP::iterator found = m_SessionMap.find(in_Name);
	if (found == m_SessionMap.end())
		return NULL;
	lcSession& session = found->second;
	if (!session.FreeList.empty())
	{
		NODBCSessionObject* const cpSession = session.FreeList.front();
		session.FreeList.pop_front();
		return cpSession;
	}

	ProcessMessage();
	if (!session.ConnectingList.empty())
		return NULL;
	NODBCSessionObject* cpSession = new (std::nothrow) NODBCSessionObject(session.Name, session.ConnectionStr);
	if (cpSession == NULL)
		return NULL;
	if (cpSession->isOK() == false)
	{
		delete cpSession;
	}
	else
	{
		session.AllList.push_back(cpSession);
		session.ConnectingList.push_back(cpSession);
		N3MessageMgr::GetObj()->Post(m_cpThread->GetMyID(), NODBCSessionThread::MSG_REQUEST_CONNECT, (unsigned int)cpSession, 0);
	}
	return NULL;
}

// OFFSET: 0x0076A57A
// FUNCTION: fn_22383
void NODBCSessionMgr::ReturnSession(NODBCSessionObject* in_cpSession)
{
	N3SyncObject sync(m_CS);
	if (in_cpSession == NULL)
		return;
	SESSIONMAP::iterator found = m_SessionMap.find(in_cpSession->GetName());
	if (found == m_SessionMap.end())
		return;
	std::vector<NODBCSessionObject*>::iterator iter = std::find(found->second.AllList.begin(), found->second.AllList.end(), in_cpSession);
	if (iter == found->second.AllList.end())
		return;
	if (in_cpSession->isConnect())
	{
		found->second.FreeList.push_back(in_cpSession);
	}
	else
	{
		found->second.ConnectingList.push_back(in_cpSession);
		N3MessageMgr::GetObj()->Post(m_cpThread->GetMyID(), NODBCSessionThread::MSG_REQUEST_CONNECT, (unsigned int)in_cpSession, 0);
	}
}

// Without a session the handler is OK all the same, as in the target: its query then fails.
// OFFSET: 0x007598EB
// FUNCTION: fn_22054
NODBCSessionHandler::NODBCSessionHandler(const std::string in_Name)
{
	m_cpODBCSessionObject = NULL;
	m_hStmt = SQL_NULL_HSTMT;
	m_bOK = false;
	m_cpODBCSessionObject = NODBCSessionMgr::GetObj()->GetSession(in_Name);
	if (m_cpODBCSessionObject != NULL)
	{
		SQLRETURN ret = SQLAllocHandle(SQL_HANDLE_STMT, m_cpODBCSessionObject->GetDBCHandle(), &m_hStmt);
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
			return;
	}
	m_bOK = true;
}

// OFFSET: 0x0075997A
// FUNCTION: fn_22055
NODBCSessionHandler::~NODBCSessionHandler()
{
	if (m_hStmt != SQL_NULL_HSTMT)
	{
		SQLCloseCursor(m_hStmt);
		SQLFreeHandle(SQL_HANDLE_STMT, m_hStmt);
		m_hStmt = SQL_NULL_HSTMT;
	}
	if (m_cpODBCSessionObject != NULL)
	{
		NODBCSessionMgr::GetObj()->ReturnSession(m_cpODBCSessionObject);
		m_cpODBCSessionObject = NULL;
	}
}

// OFFSET: 0x006D4DD3
// FUNCTION: fn_18217
SQLRETURN NODBCSessionHandler::ExecDirect(std::string in_Query)
{
	return SQLExecDirect(m_hStmt, (SQLCHAR*)in_Query.c_str(), SQL_NTS);
}

// OFFSET: 0x006D4D8B
// FUNCTION: fn_18215
SQLRETURN NODBCSessionHandler::BindCol(SQLUSMALLINT in_ColumnNumber, SQLSMALLINT in_TargetType,
	SQLPOINTER in_TargetValue, SQLINTEGER in_BufferLength, SQLINTEGER* out_StrLen_or_Ind)
{
	return SQLBindCol(m_hStmt, in_ColumnNumber, in_TargetType, in_TargetValue, in_BufferLength, out_StrLen_or_Ind);
}

// FOLDED: fn_18216
SQLRETURN NODBCSessionHandler::BindParameter(SQLUSMALLINT in_ParameterNumber, SQLSMALLINT in_InputOutputType,
	SQLSMALLINT in_ValueType, SQLSMALLINT in_ParameterType, SQLUINTEGER in_ColumnSize, SQLSMALLINT in_DecimalDigits,
	SQLPOINTER in_ParameterValue, SQLINTEGER in_BufferLength, SQLINTEGER* in_StrLen_or_Ind)
{
	return SQLBindParameter(m_hStmt, in_ParameterNumber, in_InputOutputType, in_ValueType, in_ParameterType,
		in_ColumnSize, in_DecimalDigits, in_ParameterValue, in_BufferLength, in_StrLen_or_Ind);
}

// OFFSET: 0x006D4E13
// FUNCTION: fn_18218
SQLRETURN NODBCSessionHandler::Fetch()
{
	return SQLFetch(m_hStmt);
}

// OFFSET: 0x006D502C
// FUNCTION: fn_18221
SQLRETURN NODBCSessionHandler::MoreResults()
{
	return SQLMoreResults(m_hStmt);
}

// OFFSET: 0x00759A09
// FUNCTION: fn_22057
void NODBCSessionHandler::Disconnect()
{
	if (m_hStmt != SQL_NULL_HSTMT)
	{
		SQLCloseCursor(m_hStmt);
		SQLFreeHandle(SQL_HANDLE_STMT, m_hStmt);
		m_hStmt = SQL_NULL_HSTMT;
	}
	if (m_cpODBCSessionObject != NULL)
		m_cpODBCSessionObject->Disconnect();
}

// OFFSET: 0x006D4E1C
// FUNCTION: fn_18219
std::string NODBCSessionHandler::GetErrorString()
{
	if (m_hStmt == SQL_NULL_HSTMT)
		return "odbc statement handler null";

	SQLCHAR SqlState[64] = { 0 };
	SQLCHAR Msg[1024] = { 0 };
	SQLINTEGER NativeError = 0;
	const SQLSMALLINT MsgLen = sizeof(Msg);
	std::string result;
	for (int i = 1; i < 10; ++i)
	{
		SQLRETURN ret = SQLGetDiagRec(SQL_HANDLE_STMT, m_hStmt, i, SqlState, &NativeError, Msg, MsgLen, NULL);
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
			break;
		result += std::string((const char*)Msg);
	}
	return result.empty() ? std::string("unknown") : result;
}

// The message is not written before ASB7.
// OFFSET: 0x00759A35
// FUNCTION: fn_22058
void NODBCSessionHandler::OutputErrorString(const char* in_pSourceFileName, const int in_SourceLineNum,
	const char* in_pMessage)
{
	if (strrchr(in_pSourceFileName, '\\') != NULL)
		in_pSourceFileName = strrchr(in_pSourceFileName, '\\');

	if (in_pMessage != NULL)
		NCriticalErrorLog::GetObj()->WriteFmt(in_pSourceFileName, in_SourceLineNum, "%s", in_pMessage);
	if (m_hStmt == SQL_NULL_HSTMT)
	{
		NCriticalErrorLog::GetObj()->WriteFmt(in_pSourceFileName, in_SourceLineNum, "Statement Handle Not Ready");
		return;
	}

	SQLCHAR SqlState[64] = { 0 };
	SQLCHAR Msg[1024] = { 0 };
	SQLINTEGER NativeError = 0;
	const SQLSMALLINT MsgLen = sizeof(Msg);
	for (int i = 1; i < 10; ++i)
	{
		SQLRETURN ret = SQLGetDiagRec(SQL_HANDLE_STMT, m_hStmt, i, SqlState, &NativeError, Msg, MsgLen, NULL);
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
			break;
		NCriticalErrorLog::GetObj()->WriteFmt(in_pSourceFileName, in_SourceLineNum, "%s, %d, %s, %d", SqlState, NativeError,
			Msg, MsgLen);
	}
}

NODBCSessionScope::NODBCSessionScope(const char* in_pName)
	: m_cpSession(NODBCSessionMgr::GetObj()->GetSession(in_pName)), m_bError(false), m_bEnd(false)
{
}

NODBCSessionScope::~NODBCSessionScope()
{
	if (m_cpSession == NULL)
		return;
	if (m_bError)
		m_cpSession->Disconnect();
	NODBCSessionMgr::GetObj()->ReturnSession(m_cpSession);
}

bool NODBCSessionScope::Check(SQLRETURN in_Ret, SQLHANDLE in_hStmt, const char* in_pSourceFileName, int in_SourceLineNum)
{
	if (in_Ret == SQL_SUCCESS || in_Ret == SQL_SUCCESS_WITH_INFO)
		return true;
	if (in_Ret == SQL_NO_DATA)
		m_bEnd = true;
	else if (!m_bEnd && !m_bError)
		(*this)(in_pSourceFileName, in_SourceLineNum, SQL_HANDLE_STMT, in_hStmt);
	return false;
}

void NODBCSessionScope::operator()(const char* in_pSourceFileName, int in_SourceLineNum, SQLSMALLINT in_Type,
	SQLHANDLE in_Handle)
{
	// the target's query functions trace no SQL_NO_DATA (compared with 100 before 0x68ae4b); the 2013 code calls this
	// for it too, and the session would be connected anew
	SQLRETURN last = SQL_SUCCESS;
	if (in_Handle != SQL_NULL_HANDLE && SQL_SUCCESS == SQLGetDiagField(in_Type, in_Handle, 0, SQL_DIAG_RETURNCODE, &last, 0, NULL)
		&& last == SQL_NO_DATA)
		return;

	const char* pFile = strrchr(in_pSourceFileName, '\\');
	if (pFile == NULL)
		pFile = in_pSourceFileName;
	if (in_Handle == SQL_NULL_HANDLE)
		NCriticalErrorLog::GetObj()->WriteFmt(pFile, in_SourceLineNum, "Statement Handle Not Ready");
	else
	{
		SQLCHAR state[64] = { 0 };
		SQLCHAR msg[1024] = { 0 };
		SQLINTEGER NativeError = 0;
		for (SQLSMALLINT i = 1; i < 10; i++)
		{
			SQLRETURN ret = SQLGetDiagRec(in_Type, in_Handle, i, state, &NativeError, msg, sizeof(msg), NULL);
			if (ret != SQL_SUCCESS && ret != SQL_SUCCESS_WITH_INFO)
				break;
			NCriticalErrorLog::GetObj()->WriteFmt(pFile, in_SourceLineNum, "%s, %d, %s, %d", state, NativeError, msg,
				(int)sizeof(msg));
		}
	}
	m_bError = true;
}
