#include <map>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "NSystemAsb6.h"
#include "ThreadText.h"
#include "FuncResult.h"

namespace
{
class ThreadSafeBuffer
{
public:
	struct TEXT_BUFFER
	{
		char text[2048];
	};

private:
	CRITICAL_SECTION m_CS;
	std::map<int, TEXT_BUFFER> m_Buffers;

public:
	char* Get();

public:
	ThreadSafeBuffer();
	virtual ~ThreadSafeBuffer();
};
}

// OFFSET: 0x0075A2C2
// FUNCTION: fn_22073
const char* ThreadText(const char* in_Format, ...)
{
	// GLOBAL: gl_03828
	static ThreadSafeBuffer s_ThreadText;
	va_list args;
	va_start(args, in_Format);
	_vsnprintf(s_ThreadText.Get(), sizeof(ThreadSafeBuffer::TEXT_BUFFER), in_Format, args);
	return s_ThreadText.Get();
}

// OFFSET: 0x0075A353
// FUNCTION: fn_22074
std::string Int64Text(const __int64 in_Value)
{
	char text[100];
	_snprintf_s(text, sizeof(text), _TRUNCATE, "%I64d", in_Value);
	return text;
}

// OFFSET: 0x0075A4BE
// FUNCTION: fn_22077
const char* SourceLineText(std::string in_File, int in_Line)
{
	// GLOBAL: gl_03830
	static ThreadSafeBuffer s_ThreadText;
	const std::string::size_type pos = in_File.find_last_of("\\");
	if (pos != std::string::npos)
		in_File = std::string(in_File.begin() + pos, in_File.end());
	_snprintf_s(s_ThreadText.Get(), sizeof(ThreadSafeBuffer::TEXT_BUFFER), _TRUNCATE, "%s(%d)", in_File.c_str(), in_Line);
	return s_ThreadText.Get();
}

// OFFSET: 0x0075A5D6
// FUNCTION: fn_22078
const char* FuncResultText(const FUNC_RESULT& in_Result)
{
	// GLOBAL: gl_03832
	static ThreadSafeBuffer s_ThreadText;
	_snprintf_s(s_ThreadText.Get(), sizeof(ThreadSafeBuffer::TEXT_BUFFER), _TRUNCATE, "%s\n%s(%d)",
		std::get<1>(in_Result).c_str(), std::get<2>(in_Result).c_str(), std::get<3>(in_Result));
	return s_ThreadText.Get();
}

// OFFSET: 0x0075A423
// FUNCTION: fn_22076
const char* NIPAddapter(const NIPAddr& in_IPAddr)
{
	// GLOBAL: gl_03834
	static ThreadSafeBuffer s_ThreadText;
	in_addr addr;
	addr.s_addr = in_IPAddr.m_IPAddr;
	_snprintf_s(s_ThreadText.Get(), sizeof(ThreadSafeBuffer::TEXT_BUFFER), _TRUNCATE, "%s", inet_ntoa(addr));
	return s_ThreadText.Get();
}
