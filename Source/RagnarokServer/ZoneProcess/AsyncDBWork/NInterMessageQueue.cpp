// Its callers: NAsyncDBMgr, NAsyncDBThread, NTPMessageQueue.
#include "NInterMessageQueue.h"
#include "../NSyncObject.h"

// OFFSET: 0x006D577E
// FUNCTION: fn_18247
NInterMessageQueue::NInterMessageQueue()
{
	InitializeCriticalSection(&m_CS);
}

// OFFSET: 0x006D57FE
// FUNCTION: fn_18249
NInterMessageQueue::~NInterMessageQueue()
{
	DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x006D58F3
// FUNCTION: fn_18252
void NInterMessageQueue::Post(const unsigned int in_FromInter, const unsigned long in_ExecTimeMS, const int in_Message,
	const int in_wParam, const int in_lParam)
{
	NSyncObject sync(m_CS);
	m_queue.push(Message(in_FromInter, in_ExecTimeMS, in_Message, in_wParam, in_lParam));
}

// OFFSET: 0x006D587E
// FUNCTION: fn_18251
bool NInterMessageQueue::Peek(const unsigned long in_ExecTimeMS, unsigned int& out_FromInter, int& out_Message,
	int& out_wParam, int& out_lParam, const bool in_bRemove)
{
	NSyncObject sync(m_CS);
	if (true == m_queue.empty())
		return false;

	const Message& msg = m_queue.top();
	if (msg.m_ExecTimeMS > in_ExecTimeMS)
		return false;

	out_FromInter = msg.m_FromInter;
	out_Message = msg.m_Message;
	out_wParam = msg.m_wParam;
	out_lParam = msg.m_lParam;
	if (true == in_bRemove)
		m_queue.pop();
	return true;
}
