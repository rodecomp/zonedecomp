// C2InterServerClient: the zone's connection to the inter server, a singleton (Client\InterServerClient\
// C2InterServerClient.cpp, base build PDB). A C2Client with its packet handler and a scheduler of three tasks: the live
// ping (every 3 s), the state report (every 60 s) and the authentication time out. Process runs from the main loop and
// walks the connection's steps (running, closing, waiting for the stream, disconnected).
#pragma once
#include "Client/C2Client.h"
#include "N3Scheduler.h"
#include "Client/InterServerClient/C2InterServerClientPacketHandler.h"

class C2InterServerClient : public C2Client
{
	class lcProcessStep
	{
	public:
		// OFFSET: 0x00747EE2
		// FUNCTION: fn_21355
		lcProcessStep() : m_Step(0) { m_Time = timeGetTime(); }
		// OFFSET: 0x00747FEF
		// FUNCTION: fn_21359
		virtual ~lcProcessStep() {}
		int operator()() const { return m_Step; }
		void operator()(const int in_Step)
		{
			m_Step = in_Step;
			m_Time = timeGetTime();
		}

		int m_Step;
		unsigned long m_Time;
	};

	static C2InterServerClient* m_cpSelf;

	lcProcessStep m_ProcessStep;
	bool m_bOK;
public:
	// (the scheduler's tasks, local to the unit, read them)
	C2InterServerClientPacketHandler m_PacketHandler;
private:
	N3Scheduler<C2InterServerClient> m_Scheduler;
public:
	bool m_bAuthenticated;
	unsigned long m_dwLastSendTM;
	bool Init(const unsigned int in_hSocket);
	virtual void Process();
	void Send(int in_Length, const char* in_pBuffer);
	bool isAuth() const { return m_bAuthenticated; }
private:
	void MessageProcess();
	void ProcessCleanup();
public:
	static bool CreateInstance(N3IPAddr in_ServerIPAddr, int in_ServerPortNum);
	static void DestroyInstance();
private:
	C2InterServerClient(N3IPAddr in_ServerIPAddr, int in_ServerPortNum);
	virtual ~C2InterServerClient();
public:
	static C2InterServerClient* GetObj() { return m_cpSelf; }
};
