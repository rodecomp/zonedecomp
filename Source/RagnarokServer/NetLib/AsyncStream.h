// Gravity's CAsyncStream and CAsyncOperation (lobby server, NetLib/AsyncStream.h) as the zone's NetLib has them (base
// build PDB): 10 KB operation buffers, virtual members, Close(bool), Send2/IsSendable2 (not in the base build: its
// linker dropped them), the completion keys and the IOCP from NNetworkMgr instead of the lobby's own proactor.
#ifndef	__ASYNCSTREAM
#define	__ASYNCSTREAM

#include <winsock2.h>
#include "PacketQueue.h"

class	CPacketHandler;


const	int ASYNCSTREAM_RECV_DEFAULTSIZE = 1024*20;
const	int ASYNCSTREAM_SEND_DEFAULTSIZE = 1024*100;

#define	OPERATION_SIZE	 10*1024



class	CAsyncStream;

struct	CAsyncOperation : public OVERLAPPED {
	WSABUF			m_dataBuf;
	char			m_buffer[OPERATION_SIZE];
	enum			{RECV,SEND};
	int				m_type;			//	recv or send
	SOCKET			m_socket;

	CAsyncStream*   m_stream;
};

class	CAsyncStream {
	public:
						CAsyncStream();
						CAsyncStream(int recvSize, int sendSize);
						~CAsyncStream();

		virtual void	Init(CPacketHandler * handler);
		virtual bool	Open(SOCKET socket);
		void			Send(int len, const char *buf);
		bool			Send2(const unsigned char* in_pData, const int in_Len);
		bool			IsSendable2(const int in_Len);
		virtual BOOL	Close(const char* in_File, const int in_Line, const bool in_bGraceful);

		SOCKET			GetSocket()          { return m_socket;}
		void			SetRecvQueueSize(int size);
		void			SetSendQueueSize(int size);
		DWORD			GetIP();
		virtual void	OnComplete(BOOL result, DWORD transferSize, CAsyncOperation * op);
		DWORD			GetLastError() { return m_lastError;}
		CPacketQueue*   GetRecvQueuePtr(void){ return &m_recvQueue; };
		DWORD			m_completionKey;

		enum			{ERR_NONE,ERR_RECVQUEUEOVERFLOW,ERR_SENDQUEUEOVERFLOW};

		// the zone's server clients put a fake connect (0x29c8) or disconnect (0x29c9) packet in the receive queue
		// for their packet handler (base: resetANDinsert on stream+0x38)
		friend class	C2InterServerClient;
		friend class	C2CharacterServerClient;

	protected:

		virtual BOOL	SendDataInQueue(int size);
		virtual BOOL	OnRecvCompletion(long len);
		virtual BOOL	OnSendCompletion(long len);

		DWORD			GenerateCompletionKey();

		SOCKET			    m_socket;
		CPacketQueue		m_sendQueue;
		CPacketQueue		m_recvQueue;
		CRITICAL_SECTION	m_csLock;
		CAsyncOperation		m_recvOperation;
		CAsyncOperation     m_sendOperation;
		CPacketHandler *	m_packetHandler;
		DWORD				m_lastError;
};

#endif
