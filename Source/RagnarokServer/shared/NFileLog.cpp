// LTCG passes the constructor's `this` in esi and in_bOutput in al, Create's `this` in ebx, and WriteFmt's `this`
// in ecx and in_pSourceFileName in edx; the folder ("logs") and DeleteLogFile's days (90) are its callers' constants.
#include <stdio.h>
#include <string.h>
#include <io.h>
#include <time.h>
#include "NFileLog.h"
#include "NSystemAsb6.h"

static const int MAX_LOG_FILE_SIZE = 3 * 1024 * 1024;

// ASB7 (0x7538b5) takes the folder before the name, as Create and the logs' constructors do (0x753962, 0x683338).
// OFFSET: 0x007538B5
// FUNCTION: fn_21789
NFileLog::NFileLog(const char* in_pFolder, const char* in_pName, bool in_bOutput)
	: m_bOutput(in_bOutput), m_FileIndex(0), m_FileSize(0)
{
	m_bOK = false;
	InitializeCriticalSection(&m_CS);
	if (this->Create(in_pFolder, in_pName))
		m_bOK = true;
}

// OFFSET: 0x007538FE
// FUNCTION: fn_21790
NFileLog::~NFileLog()
{
	DeleteCriticalSection(&m_CS);
}

// The index of the file to log into: the last of today's files while it has room, else the next. Inlined into
// Create (its locals are unnamed in the base build's PDB, and its two file name buffers keep slots apart from each
// other and from Create's own), which /Ob1's `inline` doesn't get from LTCG here; the base build dropped the copy.
__forceinline int NFileLog::GetFileIndex()
{
	int LastIndex = -1;
	int Index;
	for (Index = 0; ; ++Index)
	{
		char FileName[1024] = { 0 };
		char BaseName[1024] = { 0 };
		_snprintf_s(BaseName, sizeof(BaseName), _TRUNCATE, "%s\\%s(%04d%02d%02d)", m_Path, m_FileName, m_Year, m_Month, m_Day);
		if (Index == 0)
			_snprintf_s(FileName, sizeof(FileName), _TRUNCATE, "%s.txt", BaseName);
		else
			_snprintf_s(FileName, sizeof(FileName), _TRUNCATE, "%s-%04d.txt", BaseName, Index);
		if (_access(FileName, 0) != 0)
			break;
		LastIndex = Index;
	}

	if (LastIndex >= 0)
	{
		char FileName[1024] = { 0 };
		char BaseName[1024] = { 0 };
		_snprintf_s(BaseName, sizeof(BaseName), _TRUNCATE, "%s\\%s(%04d%02d%02d)", m_Path, m_FileName, m_Year, m_Month, m_Day);
		if (LastIndex == 0)
			_snprintf_s(FileName, sizeof(FileName), _TRUNCATE, "%s.txt", BaseName);
		else
			_snprintf_s(FileName, sizeof(FileName), _TRUNCATE, "%s-%04d.txt", BaseName, LastIndex);

		FILE* fp = NULL;
		if (fopen_s(&fp, FileName, "r") == 0 && fp != NULL)
		{
			fseek(fp, 0, SEEK_END);
			m_FileSize = ftell(fp);
			fclose(fp);
			if (m_FileSize < MAX_LOG_FILE_SIZE)
				return LastIndex;
		}
	}

	m_FileSize = 0;
	return Index;
}

// OFFSET: 0x00753962
// FUNCTION: fn_21792
bool NFileLog::Create(const char* in_pFolder, const char* in_pName)
{
	char CurrentDirectory[1024] = { 0 };
	GetCurrentDirectoryA(sizeof(CurrentDirectory), CurrentDirectory);
	_snprintf_s(m_Path, sizeof(m_Path), _TRUNCATE, "%s\\%s", CurrentDirectory, in_pFolder);
	CreateDirectoryA(m_Path, NULL);

	SYSTEMTIME st;
	GetLocalTime(&st);
	_snprintf_s(m_FileName, sizeof(m_FileName), _TRUNCATE, "%s", in_pName);
	m_Year = st.wYear;
	m_Month = st.wMonth;
	m_Day = st.wDay;
	this->DeleteLogFile(m_Path, m_FileName, 180);

	m_FileIndex = this->GetFileIndex();
	if ((unsigned int)m_FileIndex > 9999)
		return false;
	return true;
}

// OFFSET: 0x00753C3D
// FUNCTION: fn_21793
void NFileLog::DeleteLogFile(const char* in_pPath, const char* in_pName, int in_Days)
{
	if ((unsigned int)in_Days > 365)  // 0x753c61
		return;
	__time32_t Time = _time32(NULL) - in_Days * 24 * 60 * 60;
	tm Date = *_localtime32(&Time);

	char Prefix[260] = { 0 };
	_snprintf_s(Prefix, sizeof(Prefix), _TRUNCATE, "%s(%04d%02d%2d)", in_pName, Date.tm_year + 1900, Date.tm_mon,
		Date.tm_mday);

	char FindPath[1024] = { 0 };
	_snprintf_s(FindPath, sizeof(FindPath), _TRUNCATE, "%s\\%s*.*", in_pPath, in_pName);

	WIN32_FIND_DATAA FindData = { 0 };
	HANDLE hFind = FindFirstFileA(FindPath, &FindData);
	if (hFind == INVALID_HANDLE_VALUE)
		return;

	do
	{
		if (strncmp(FindData.cFileName, Prefix, strlen(Prefix)) < 0)
		{
			char DeletePath[260] = { 0 };
			_snprintf_s(DeletePath, sizeof(DeletePath), _TRUNCATE, "%s\\%s", in_pPath, FindData.cFileName);
			_unlink(DeletePath);
		}
	}
	while (FindNextFileA(hFind, &FindData));
	FindClose(hFind);
}

// OFFSET: 0x007540BE
// FUNCTION: fn_21796
void NFileLog::SetOutput(bool in_bOutput)
{
	if (this != NULL)
		m_bOutput = in_bOutput;
}

// OFFSET: 0x007540B3
// FUNCTION: fn_21795
bool NFileLog::GetOutput() const
{
	if (this == NULL)
		return false;
	return m_bOutput;
}

// name ours: the file to write into today; a new day begins with its first file
__forceinline void NFileLog::GetFileName(char (&out_FileName)[1024], int in_Year, int in_Month, int in_Day, int in_FileIndex)
{
	if (m_Year != in_Year || m_Month != in_Month || m_Day != in_Day)
	{
		m_Year = in_Year;
		m_Month = in_Month;
		m_Day = in_Day;
		m_FileIndex = 0;
		m_FileSize = 0;
		in_FileIndex = m_FileIndex;
	}

	char BaseName[1024] = { 0 };
	_snprintf_s(BaseName, sizeof(BaseName), _TRUNCATE, "%s\\%s(%04d%02d%02d)", m_Path, m_FileName, in_Year, in_Month, in_Day);
	if (in_FileIndex == 0)
		_snprintf_s(out_FileName, sizeof(out_FileName), _TRUNCATE, "%s.txt", BaseName);
	else
		_snprintf_s(out_FileName, sizeof(out_FileName), _TRUNCATE, "%s-%04d.txt", BaseName, in_FileIndex);
}

__forceinline void NFileLog::Write(const char* in_pSourceFileName, int in_SourceLineNum, const char* in_pText)
{
	const char* pSourceFileName = in_pSourceFileName;
	if (strrchr(in_pSourceFileName, '\\') != NULL)
		pSourceFileName = strrchr(in_pSourceFileName, '\\') + 1;

	NSYSTEM::NSyncObject sync(m_CS);
	SYSTEMTIME st = { 0 };
	GetLocalTime(&st);
	char FileName[1024] = { 0 };
	this->GetFileName(FileName, st.wYear, st.wMonth, st.wDay, m_FileIndex);

	FILE* fp = NULL;
	if (fopen_s(&fp, FileName, "a") == 0 && fp != NULL)
	{
		char Source[260] = { 0 };
		_snprintf_s(Source, sizeof(Source), _TRUNCATE, "%s(%d)", pSourceFileName, in_SourceLineNum);
		m_FileSize += fprintf(fp, "%-30s [%02d-%02d-%02d %02d:%02d:%02d.%03d] %s\n", Source, st.wYear, st.wMonth,
			st.wDay, st.wHour, st.wMinute, st.wSecond, st.wMilliseconds, in_pText);
		if (m_FileSize > MAX_LOG_FILE_SIZE)
		{
			++m_FileIndex;
			m_FileSize = 0;
		}
		fclose(fp);
		fp = NULL;
	}
	else
	{
		CreateDirectoryA(m_Path, NULL);
	}
}

// OFFSET: 0x00753DD1
// FUNCTION: fn_21794
void NFileLog::WriteFmtAlways(const char* in_pSourceFileName, int in_SourceLineNum, const char* in_pFmt, ...)
{
	if (this == NULL)
		return;

	char Buffer[2048] = { 0 };
	va_list ap;
	va_start(ap, in_pFmt);
	_vsnprintf_s(Buffer, sizeof(Buffer), _TRUNCATE, in_pFmt, ap);
	Write(in_pSourceFileName, in_SourceLineNum, Buffer);
}

// OFFSET: 0x007540CF
// FUNCTION: fn_21797
void NFileLog::WriteFmt(const char* in_pSourceFileName, int in_SourceLineNum, const char* in_pFmt, ...)
{
	if (this == NULL || !m_bOutput)
		return;

	char Buffer[2048] = { 0 };
	va_list ap;
	va_start(ap, in_pFmt);
	_vsnprintf_s(Buffer, sizeof(Buffer), _TRUNCATE, in_pFmt, ap);
	Write(in_pSourceFileName, in_SourceLineNum, Buffer);
}
