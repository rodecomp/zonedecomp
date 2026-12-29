#include "NAsyncDBResponseCircularQueue.h"
#include "../NSyncObject.h"

// OFFSET: 0x006D1F51
// FUNCTION: fn_18132
NAsyncDBResponseCircularQueue::NAsyncDBResponseCircularQueue(const std::string in_strName, const int in_MaxEleNum)
	: templateNCircularQueue<NAsyncDBWork*>(in_strName, in_MaxEleNum)
{
	m_bOK = false;
	InitializeCriticalSection(&m_CS);
	if (false == templateNCircularQueue<NAsyncDBWork*>::isOK())
		return;
	m_bOK = true;
}

// OFFSET: 0x006D1FED
// FUNCTION: fn_18134
NAsyncDBResponseCircularQueue::~NAsyncDBResponseCircularQueue()
{
	DeleteCriticalSection(&m_CS);
}

// FOLDED: fn_18130
const bool NAsyncDBResponseCircularQueue::isOK() const
{
	return m_bOK;
}

// OFFSET: 0x006D237A
// FUNCTION: fn_18152
bool NAsyncDBResponseCircularQueue::isFull()
{
	NSyncObject sync(m_CS);
	return templateNCircularQueue<NAsyncDBWork*>::isFull();
}

// OFFSET: 0x006D232B
// FUNCTION: fn_18150
bool NAsyncDBResponseCircularQueue::isEmpty()
{
	NSyncObject sync(m_CS);
	return templateNCircularQueue<NAsyncDBWork*>::isEmpty();
}

// OFFSET: 0x006D22E1
// FUNCTION: fn_18148
bool NAsyncDBResponseCircularQueue::Write(NAsyncDBWork* const in_Data)
{
	NSyncObject sync(m_CS);
	return templateNCircularQueue<NAsyncDBWork*>::Write(in_Data);
}

// OFFSET: 0x006D21E9
// FUNCTION: fn_18144
bool NAsyncDBResponseCircularQueue::Read(NAsyncDBWork*& out_Data)
{
	NSyncObject sync(m_CS);
	return templateNCircularQueue<NAsyncDBWork*>::Read(out_Data);
}

// OFFSET: 0x006D225C
// FUNCTION: fn_18146
bool NAsyncDBResponseCircularQueue::View(NAsyncDBWork*& out_Data)
{
	NSyncObject sync(m_CS);
	return templateNCircularQueue<NAsyncDBWork*>::View(out_Data);
}

// OFFSET: 0x006D20A2
// FUNCTION: fn_18138
void NAsyncDBResponseCircularQueue::Clear()
{
	NSyncObject sync(m_CS);
	templateNCircularQueue<NAsyncDBWork*>::Clear();
}

// OFFSET: 0x006D20D9
// FUNCTION: fn_18139
unsigned int NAsyncDBResponseCircularQueue::GetLastWriteTime()
{
	NSyncObject sync(m_CS);
	return templateNCircularQueue<NAsyncDBWork*>::GetLastWriteTime();
}

// OFFSET: 0x006D214F
// FUNCTION: fn_18141
int NAsyncDBResponseCircularQueue::GetNum()
{
	NSyncObject sync(m_CS);
	return templateNCircularQueue<NAsyncDBWork*>::GetNum();
}

// OFFSET: 0x006D2114
// FUNCTION: fn_18140
int NAsyncDBResponseCircularQueue::GetMaxNum()
{
	NSyncObject sync(m_CS);
	return templateNCircularQueue<NAsyncDBWork*>::GetMaxNum();
}
