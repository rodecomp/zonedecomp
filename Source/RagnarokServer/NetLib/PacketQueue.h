// Gravity's CPacketQueue (lobby server, NetLib/PacketQueue.h); the zone's adds resetANDinsert (base build PDB).
#ifndef	__PACKETQUEUE
#define	__PACKETQUEUE

#include <windows.h>


class	CPacketQueue {
public:
		void			Init(int capacity);
		void			Reset();
		int				InsertData(int len, const char *src);
		int				RemoveData(int len);
		void			PeekData(int len, char *dst);
		int				GetData(int len, char *dst);
		int				GetSize();
		int				GetFreeSize();
		int				resetANDinsert(const int in_len, const char* in_src);
						CPacketQueue();
						CPacketQueue(int size);
						~CPacketQueue();
private:
		char *			m_buf;
		int				m_capacity;
		int				m_front, m_rear;
		int				m_size;
		CRITICAL_SECTION	m_cs;
};


#endif
