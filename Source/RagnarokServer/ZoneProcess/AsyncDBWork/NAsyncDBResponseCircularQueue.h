// NAsyncDBResponseCircularQueue: the finished DB works, handed back to the main thread (AsyncDBWork/
// NAsyncDBResponseCircularQueue.cpp, base build PDB): a templateNCircularQueue under a lock.
#pragma once

#include "templateNCircularQueue.h"

class NAsyncDBWork;

class NAsyncDBResponseCircularQueue : public templateNCircularQueue<NAsyncDBWork*>
{
private:
	bool m_bOK;
	RTL_CRITICAL_SECTION m_CS;

public:
	const bool isOK() const;
	virtual bool isFull();
	virtual bool isEmpty();
	virtual bool Write(NAsyncDBWork* const in_Data);
	virtual bool Read(NAsyncDBWork*& out_Data);
	virtual bool View(NAsyncDBWork*& out_Data);
	virtual void Clear();
	virtual unsigned int GetLastWriteTime();
	virtual int GetNum();
	virtual int GetMaxNum();

public:
	NAsyncDBResponseCircularQueue(const std::string in_strName, const int in_MaxEleNum);
	virtual ~NAsyncDBResponseCircularQueue();
};
