// The database works of the macro detector (ASB7, see the header).
#define _USE_32BIT_TIME_T  // time_t as the zone has it
#include "PC.h"  // first: winsock2.h before windows.h
#include "MacroDetectorADBWorks.h"

#include "C2InterServerClient.h"
#include "MacroDetector/MacroDetectorPackets.h"
#include "NODBCSession.h"
#include <time.h>

// OFFSET: 0x006CD17E
// FUNCTION: fn_18004
CInsertMacroDetectorADBWork::~CInsertMacroDetectorADBWork()
{
}

// OFFSET: 0x006CD104
// FUNCTION: fn_18003
CInsertMacroDetectorADBWork::CInsertMacroDetectorADBWork()
	: NAsyncWork(WORKNAME::InsertMacroDetector), m_Result(1), m_GID(0), m_ImageID(0), m_Time(0)
{
	SecureZeroMemory(m_Answer, sizeof(m_Answer));
	m_Captcha.Clear();
}

// OFFSET: 0x006CD255
// FUNCTION: fn_18007
void CInsertMacroDetectorADBWork::Reset()
{
	m_Result = 1;
	m_GID = 0;
	m_ImageID = 0;
	m_Time = 0;
	SecureZeroMemory(m_Answer, sizeof(m_Answer));
	m_Captcha.Clear();
}

// OFFSET: 0x006CD1F4
// FUNCTION: fn_18006
void CInsertMacroDetectorADBWork::Init(int in_AID, int in_GID, const char* in_Answer, const CCaptcha& in_Captcha)
{
	m_Key = static_cast<unsigned int>(in_AID);
	m_GID = in_GID;
	m_Result = 1;
	_snprintf_s(m_Answer, sizeof(m_Answer), _TRUNCATE, "%s", in_Answer);
	m_Captcha.Set(in_Captcha.GetData(), in_Captcha.GetSize());
	m_ImageID = 0;
	m_Time = (int)time(NULL);
}

// OFFSET: 0x006CD2AC
// FUNCTION: fn_18009
bool CInsertMacroDetectorADBWork::Operate()
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER nts = SQL_NTS;
	SQLINTEGER cbTime = SQL_NTS;
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbImage = m_Captcha.GetSize();
	const std::string query = "{ call usp_insert_macrodetector( ?, ?, ?, ? ) }";
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(m_Answer) - 1, 0, m_Answer, 0, &nts);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_BINARY, SQL_LONGVARBINARY, m_Captcha.GetSize(), 0,
		(SQLPOINTER)m_Captcha.GetData(), 0, &cbImage);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_GID, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &m_Time, 0, &cbTime);
	SQLRETURN ret = Handler.ExecDirect(query);
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		m_Result = 1;
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cinsertmacrodetectoradbwork.cpp", 0x45, NULL);
		return false;
	}
	Handler.BindCol(1, SQL_C_SLONG, &m_ImageID, 0, &cbInt);
	ret = Handler.Fetch();
	if (SQL_NO_DATA == ret)
		return false;  // m_Result stays as it was
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		m_Result = 1;
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cinsertmacrodetectoradbwork.cpp", 0x50, NULL);
		return false;
	}
	m_Result = 0;
	return false;
}

// OFFSET: 0x006CD27F
// FUNCTION: fn_18008
void CInsertMacroDetectorADBWork::Answer()
{
	if (m_Result != 0)
		return;
	PACKET_ZI_MACRO_DETECTOR_IMAGE packet;
	packet.PacketType = 0x2ef4;
	packet.imageID = m_ImageID;
	C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
}

// OFFSET: 0x006C8D73
// FUNCTION: fn_17901
CGetMacroDetectorADBWork::~CGetMacroDetectorADBWork()
{
}

// OFFSET: 0x006C8D0D
// FUNCTION: fn_17900
CGetMacroDetectorADBWork::CGetMacroDetectorADBWork()
	: NAsyncWork(WORKNAME::GetMacroDetector), m_Result(1), m_ImageID(0)
{
	m_Captcha.Clear();
}

// OFFSET: 0x006C8E2F
// FUNCTION: fn_17904
void CGetMacroDetectorADBWork::Reset()
{
	m_Result = 1;
	m_ImageID = 0;
	m_AID = 0;
	m_Type = TYPE_USE;
	m_Captcha.Clear();
}

// OFFSET: 0x006C8DE9
// FUNCTION: fn_17903
void CGetMacroDetectorADBWork::Init(int in_Type, int in_ImageID, int in_AID)
{
	if (in_Type == TYPE_PREVIEW)
		m_Key = static_cast<unsigned int>(in_AID);
	else
		m_Key = timeGetTime();
	m_Type = in_Type;
	m_ImageID = in_ImageID;
	m_AID = in_AID;
	m_Result = 1;
	m_Captcha.Clear();
}

// OFFSET: 0x006C8E81
// FUNCTION: fn_17906
bool CGetMacroDetectorADBWork::Operate()
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbBuffer = SQL_NTS;
	const std::string query = "{ call usp_get_macrodetector( ?) }";
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_ImageID, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect(query);
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		m_Result = 1;
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cgetmacrodetectoradbwork.cpp", 0x3f, NULL);
		return false;
	}
	char buffer[CMacroDetectorMgr::MAX_IMAGE_SIZE] = { 0 };
	Handler.BindCol(1, SQL_C_BINARY, buffer, sizeof(buffer), &cbBuffer);
	ret = Handler.Fetch();
	if (SQL_NO_DATA == ret)
		return false;  // m_Result stays as it was
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		m_Result = 1;
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cgetmacrodetectoradbwork.cpp", 0x4b, NULL);
		return false;
	}
	const int size = cbBuffer != SQL_NULL_DATA ? cbBuffer : 0;
	m_Captcha.Set(buffer, size < (int)sizeof(buffer) ? size : 0);
	m_Result = 0;
	return false;
}

// OFFSET: 0x006C8E49
// FUNCTION: fn_17905
void CGetMacroDetectorADBWork::Answer()
{
	if (m_Result != 0)
		return;
	if (m_Type == TYPE_USE)
		CMacroDetectorMgr::GetObj()->SetImage(m_ImageID, m_Captcha);
	else if (m_Type == TYPE_PREVIEW)
		CMacroDetectorMgr::GetObj()->SendPreview(m_AID, m_Captcha);
}

// OFFSET: 0x006C8976
// FUNCTION: fn_17888
CCheckMacroDetectorAnswerADBWork::~CCheckMacroDetectorAnswerADBWork()
{
}

// OFFSET: 0x006C8910
// FUNCTION: fn_17887
CCheckMacroDetectorAnswerADBWork::CCheckMacroDetectorAnswerADBWork() : NAsyncWork(WORKNAME::CheckMacroDetectorAnswer)
{
	m_Result = 1;
	m_AID = 0;
	m_ImageID = 0;
	m_isCorrect = false;
	SecureZeroMemory(m_Answer, sizeof(m_Answer));
}

// OFFSET: 0x006C8A1B
// FUNCTION: fn_17891
void CCheckMacroDetectorAnswerADBWork::Reset()
{
	m_Result = 1;
	m_AID = 0;
	m_ImageID = 0;
	SecureZeroMemory(m_Answer, sizeof(m_Answer));
	m_isCorrect = false;
}

// OFFSET: 0x006C89DA
// FUNCTION: fn_17890
void CCheckMacroDetectorAnswerADBWork::Init(int in_AID, int in_ImageID, const char* in_Answer)
{
	m_Key = static_cast<unsigned int>(in_AID);
	m_AID = in_AID;
	m_ImageID = in_ImageID;
	_snprintf_s(m_Answer, sizeof(m_Answer), _TRUNCATE, "%s", in_Answer);
	m_isCorrect = false;
	m_Result = 1;
}

// OFFSET: 0x006C8A5C
// FUNCTION: fn_17893
bool CCheckMacroDetectorAnswerADBWork::Operate()
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	SQLINTEGER nts = SQL_NTS;
	const std::string query = "{ ? = call usp_check_macrodetector_answer( ?, ? ) }";
	int result = 0;
	Handler.BindParameter(1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &result, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_ImageID, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(m_Answer) - 1, 0, m_Answer, 0, &nts);
	const SQLRETURN ret = Handler.ExecDirect(query);
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		m_Result = 1;
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\ccheckmacrodetectoransweradbwork.cpp", 0x42, NULL);
		return false;
	}
	if (result == 1)
		m_isCorrect = true;
	m_Result = 0;
	return false;
}

// OFFSET: 0x006C8A3E
// FUNCTION: fn_17892
void CCheckMacroDetectorAnswerADBWork::Answer()
{
	if (m_Result == 0)
		CMacroDetectorMgr::GetObj()->OnAnswerChecked(m_AID, m_isCorrect, m_Answer);
}
