// NTPMessageQueue (decompiled). Its callers: NTimerThread (no source: a stand-in), NAsyncDBThread (in source).
#include "NTPMessageQueue.h"
#include "../NSyncObject.h"

// OFFSET: 0x006D488F
// FUNCTION: fn_18198
NTPMessageQueue::NTPMessageQueue()
{
}

// OFFSET: 0x006D48BB
// FUNCTION: fn_18199
NTPMessageQueue::~NTPMessageQueue()
{
}

// OFFSET: 0x006D49D2
// FUNCTION: fn_18203
bool NTPMessageQueue::isEmpty()
{
	NSyncObject sync(m_CS);
	return m_queue.empty();
}

// OFFSET: 0x006D491F
// FUNCTION: fn_18201
unsigned long NTPMessageQueue::GetFirstExecTimeMS()
{
	NSyncObject sync(m_CS);
	if (true == m_queue.empty())
		return GetTickCount();
	return m_queue.top().m_ExecTimeMS;
}

// OFFSET: 0x006D4966
// FUNCTION: fn_18202
bool NTPMessageQueue::Peek(unsigned int& out_FromInter, int& out_Message, int& out_wParam, int& out_lParam,
	const bool in_bRemove)
{
	NSyncObject sync(m_CS);
	if (true == m_queue.empty())
		return false;

	const Message& msg = m_queue.top();
	out_FromInter = msg.m_FromInter;
	out_Message = msg.m_Message;
	out_wParam = msg.m_wParam;
	out_lParam = msg.m_lParam;
	if (true == in_bRemove)
		m_queue.pop();
	return true;
}
