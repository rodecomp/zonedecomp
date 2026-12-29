// NTPMessageQueue: the timer thread's message queue (AsyncDBWork/NTPMessageQueue.cpp, base build PDB): an
// NInterMessageQueue it peeks at without a due time.
#pragma once

#include "NInterMessageQueue.h"

class NTPMessageQueue : public NInterMessageQueue
{
public:
	bool isEmpty();
	unsigned long GetFirstExecTimeMS();
	bool Peek(unsigned int& out_FromInter, int& out_Message, int& out_wParam, int& out_lParam, const bool in_bRemove);

public:
	NTPMessageQueue();
	virtual ~NTPMessageQueue();
};
