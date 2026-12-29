#include "../shared/AegisChanges.h"
#include	"StdAfx.h"
#include	"PacketQueue.h"
#include	"NSyncObject.h"



// OFFSET: 0x0074CE23
// FUNCTION: fn_21534
CPacketQueue :: CPacketQueue()
{
	InitializeCriticalSection(&m_cs);
	m_buf = NULL;
}

CPacketQueue :: CPacketQueue(int capacity)
{
	InitializeCriticalSection(&m_cs);
	m_buf = NULL;
	Init(capacity);
}

// OFFSET: 0x0074CE37
// FUNCTION: fn_21535
CPacketQueue :: ~CPacketQueue()
{
	if (m_buf) {
		delete	[] m_buf;
		m_buf = NULL;
	}
	DeleteCriticalSection(&m_cs);
}

// OFFSET: 0x0074CF4D
// FUNCTION: fn_21538
void	CPacketQueue :: Init(int capacity)
{
	EnterCriticalSection(&m_cs);
	m_front    = 0;
	m_rear     = 0;
    m_size     = 0;
	m_capacity = capacity;

	if (m_buf)
		delete	[] m_buf;
	m_buf = new char[m_capacity];
	LeaveCriticalSection(&m_cs);
}


//------------------------------
// Empties the queue.
//------------------------------
// OFFSET: 0x0074D0D1
// FUNCTION: fn_21542
void	CPacketQueue :: Reset()
{
	EnterCriticalSection(&m_cs);
	m_front    = 0;
	m_rear     = 0;
    m_size     = 0;
	LeaveCriticalSection(&m_cs);
}


// FOLDED: fn_01712
int		CPacketQueue :: GetSize()
{
	return m_size;
}


// OFFSET: 0x0074D0F4
// FUNCTION: fn_21543
int		CPacketQueue :: resetANDinsert(const int in_len, const char* in_src)
{
	NSyncObject sync(m_cs);
	this->Reset();
	return this->InsertData(in_len, in_src);
}


//----------------------------------------------------------
// InsertData: appends len bytes of src to the queue.
// Returns the queue's size, or -1 if they don't fit.
//----------------------------------------------------------
// OFFSET: 0x0074CF95
// FUNCTION: fn_21539
int		CPacketQueue :: InsertData(int len, const char *src)
{
	EnterCriticalSection(&m_cs);


    if (m_size + len > m_capacity)
    {
    	LeaveCriticalSection(&m_cs);
        return -1;
    }

    m_size += len;
    int space = m_capacity - m_rear;
    if (len <= space)
    {
        memcpy(m_buf + m_rear, src, len);

        m_rear += len;
        if (m_rear >= m_capacity)
            m_rear -= m_capacity;

	}
    else
    {
        memcpy(m_buf + m_rear, src        , space      );  // 1st
        memcpy(m_buf + 0     , src + space, len - space);  // 2nd

        m_rear = len - space;
	}
	len = m_size;
	LeaveCriticalSection(&m_cs);

	return	len;
}

//-------------------------------------------------
// GetData: moves len bytes from the queue's front to dst.
// Returns len, or -1 if the queue holds fewer.
//-------------------------------------------------
// OFFSET: 0x0074CE84
// FUNCTION: fn_21536
int		CPacketQueue :: GetData(int len, char *dst)
{
	EnterCriticalSection(&m_cs);

	if ( len < 0 || len > m_size) {
		LeaveCriticalSection(&m_cs);
		return -1;
	}
    m_size -= len;
    if (m_front + len <= m_capacity)  {
        memcpy(dst, m_buf + m_front, len);
        m_front += len;
        if (m_front >= m_capacity)
            m_front -= m_capacity;
    } else {
        int     part = m_capacity - m_front;
        memcpy(dst       , m_buf + m_front, part);
        memcpy(dst + part, m_buf          , len-part);
        m_front = len-part;
    }

    LeaveCriticalSection(&m_cs);
	return	len;
}


//--------------------------------------------------
// PeekData: copies len bytes from the queue's front to dst
// without removing them.
//--------------------------------------------------
// OFFSET: 0x0074D02A
// FUNCTION: fn_21540
void	CPacketQueue :: PeekData(int len, char *dst)
{
	EnterCriticalSection(&m_cs);

    if (m_front + len <= m_capacity)  {
        memcpy(dst, m_buf + m_front, len);
    } else {
        int     part = m_capacity - m_front;
        memcpy(dst       , m_buf + m_front, part);
        memcpy(dst + part, m_buf          , len-part);
    }

    LeaveCriticalSection(&m_cs);
}

//-------------------------------------------
// RemoveData: drops len bytes from the queue's front.
// Returns the queue's size.
//-------------------------------------------
// OFFSET: 0x0074D093
// FUNCTION: fn_21541
int	    CPacketQueue :: RemoveData(int len)
{
	EnterCriticalSection(&m_cs);

    m_size -= len;
    m_front += len;
    if (m_front >= m_capacity)
        m_front -= m_capacity;

	len = m_size;
	LeaveCriticalSection(&m_cs);
    return len;
}

// OFFSET: 0x0074CF2B
// FUNCTION: fn_21537
int		CPacketQueue :: GetFreeSize()
{
	EnterCriticalSection(&m_cs);
	int		result = m_capacity-m_size;
	LeaveCriticalSection(&m_cs);
	return	result;
}
