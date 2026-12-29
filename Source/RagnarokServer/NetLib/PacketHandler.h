// Gravity's CPacketHandler (lobby server, NetLib/PacketHandler.h); the zone's adds SetLastError (base build PDB).
#ifndef	__PACKETHANDLER
#define	__PACKETHANDLER

#include <windows.h>

class	CPacketQueue;

class	CPacketHandler {
	public:
		virtual int		OnProcess(void);
						CPacketHandler();

		// FOLDED: fn_01347
		virtual int		OnRecvHook(int byteTransferred, char *buf) { return 0; }

		// FOLDED: fn_01372
		virtual	void	OnRecvOverflow(int byteTransferred) {};
		// FOLDED: fn_01372
		virtual	void	OnRecv(int byteTransferred) {};				//	derive me!
		// FOLDED: fn_00591
		virtual	void	OnClose() {}								//	derive me!
		// OFFSET: 0x005190E3
		// FUNCTION: fn_06029
		virtual	void	OnCloseByReason(DWORD reason) { OnClose(); }	//	0x5190e3, name ours
		// FOLDED: fn_01372
		virtual void	SetLastError(DWORD error) {};
		// FOLDED: fn_01372
		virtual void	AddSendBytes(int) {};
		void			Reset();

		virtual void	SetQueue(CPacketQueue *queue);

		friend class	CZSAcceptHandler;


	protected:
		CPacketQueue *	m_recvQueue;

		friend class	CSyncStream;
		friend class	CAsyncStream;
};

#endif
