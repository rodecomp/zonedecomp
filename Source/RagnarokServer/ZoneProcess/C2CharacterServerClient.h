// C2CharacterServerClient: the zone's connection to the character server, a singleton (Client\CharacterServerClient\
// C2CharacterServerClient.cpp, base build PDB). The twin of C2InterServerClient: a C2Client with its packet handler
// and a scheduler of two tasks (the live ping every 5 s, the authentication time out), walked through the same
// steps. SetAuth is called when the character server accepts the zone.
#pragma once
#include "Client/C2Client.h"
#include "N3Scheduler.h"
#include "Client/CharacterServerClient/C2CharacterServerClientPacketHandler.h"

class C2CharacterServerClient : public C2Client
{
	class lcProcessStep
	{
	public:
		// OFFSET: 0x00749B25
		// FUNCTION: fn_21406
		lcProcessStep() : m_Step(0) { m_Time = timeGetTime(); }
		// OFFSET: 0x00749C32
		// FUNCTION: fn_21410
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

	static C2CharacterServerClient* m_cpSelf;

	lcProcessStep m_ProcessStep;
	bool m_bOK;
public:
	// (the scheduler's tasks, local to the unit, read them)
	C2CharacterServerClientPacketHandler m_PacketHandler;
private:
	N3Scheduler<C2CharacterServerClient> m_Scheduler;
public:
	bool m_bAuthenticated;
	unsigned long m_dwLastSendTM;
	bool Init(const unsigned int in_hSocket);
	void Send(int in_Length, const char* in_pBuffer);
	virtual void Process();
	bool isAuth() const { return m_bAuthenticated; }
	void SetAuth(const bool in_bAuthenticated);
private:
	void MessageProcess();
	void ProcessCleanUp();
public:
	static bool CreateInstance(N3IPAddr in_ServerIPAddr, int in_ServerPortNum);
	static void DestroyInstance();
private:
	C2CharacterServerClient(N3IPAddr in_ServerIPAddr, int in_ServerPortNum);
	~C2CharacterServerClient();
public:
	static C2CharacterServerClient* GetObj() { return m_cpSelf; }
};
