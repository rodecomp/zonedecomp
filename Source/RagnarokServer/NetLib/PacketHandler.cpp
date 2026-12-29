#include "../shared/AegisChanges.h"
#include	"StdAfx.h"
#include	"PacketHandler.h"
#include	"PacketQueue.h"



// OFFSET: 0x0074D13E
// FUNCTION: fn_21544
CPacketHandler :: CPacketHandler()
{
	m_recvQueue = NULL;
}

// OFFSET: 0x0047B298
// FUNCTION: fn_03625
void	CPacketHandler :: SetQueue(CPacketQueue *queue)
{
	m_recvQueue = queue;
}

void	CPacketHandler :: Reset()
{
	m_recvQueue->Reset();
}

// FOLDED: fn_01346
int		CPacketHandler :: OnProcess()
{
	return 0;
}

