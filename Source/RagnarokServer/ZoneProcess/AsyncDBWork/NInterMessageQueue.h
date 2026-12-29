// NInterMessageQueue: an NInter's queue of inter-thread messages, each due at a time (AsyncDBWork/
// NInterMessageQueue.cpp, base build PDB): the earliest due first.
#pragma once

#include <windows.h>
#include <vector>
#include <queue>

class NInterMessageQueue
{
public:
	class Message
	{
	public:
		unsigned int m_FromInter;
		int m_Message;
		int m_wParam;
		int m_lParam;
		unsigned long m_ExecTimeMS;

	public:
		class Less
		{
		public:
			bool operator()(const Message& in_Left, const Message& in_Right) const
			{
				return in_Left.m_ExecTimeMS > in_Right.m_ExecTimeMS;
			}
		};

	public:
		Message() : m_FromInter(0), m_Message(0), m_wParam(0), m_lParam(0), m_ExecTimeMS(0) {}
		Message(const unsigned int in_FromInter, const unsigned long in_ExecTimeMS, const int in_Message,
			const int in_wParam, const int in_lParam)
		{
			m_FromInter = in_FromInter;
			m_ExecTimeMS = in_ExecTimeMS;
			m_Message = in_Message;
			m_wParam = in_wParam;
			m_lParam = in_lParam;
		}
	};

protected:
	std::priority_queue<Message, std::vector<Message>, Message::Less> m_queue;
	RTL_CRITICAL_SECTION m_CS;

public:
	virtual void Post(const unsigned int in_FromInter, const unsigned long in_ExecTimeMS, const int in_Message,
		const int in_wParam, const int in_lParam);
	virtual bool Peek(const unsigned long in_ExecTimeMS, unsigned int& out_FromInter, int& out_Message,
		int& out_wParam, int& out_lParam, const bool in_bRemove);

public:
	NInterMessageQueue();
	virtual ~NInterMessageQueue();
};
