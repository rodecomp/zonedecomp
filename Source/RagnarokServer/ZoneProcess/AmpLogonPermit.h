// CAmpLogonPermit: the asynchronous monopoly process that logs a character on from its CLogonPermitADBWork
// (AmpLogonPermit.cpp, base build PDB). The state machine: thirteen steps.
#pragma once
#include "AegisBuilds.h"

class CPC;
class CMapRes;
class CLogonPermitADBWork;
struct HOMUN_DBINFO;

class CAsyncMonopolyProcess
{
public:
	virtual bool operator()();  // slot 0 (a real body returning true in the base build, not pure), before the destructor (??_7CAmpLogonPermit@@6B@: operator(), then ??_G)
	int GetType() const { return m_Type; }  // the enum is AsyncMonopolyProcess::enumType (PC.h)
	CAsyncMonopolyProcess() : m_Type(0) {}
	CAsyncMonopolyProcess(int in_Type) : m_Type(in_Type) {}  // inline in CPCPacketHandler's unit (new CAmpOnActorInit)
	virtual ~CAsyncMonopolyProcess() {}
private:
	int m_Type;
};

// something the log-on sends a player in turns (vftables 0x875ce8 and 0x875f20); names ours
class CLogonSendTask
{
public:
	virtual bool operator()(CPC* in_cpPlayer) = 0;  // true: all is sent
	// OFFSET: 0x00701045
	// FUNCTION: fn_19318
	virtual ~CLogonSendTask() {}
};

class CLogonSendTaskPtr
{
public:
	CLogonSendTaskPtr() : m_cpTask(NULL) {}
	~CLogonSendTaskPtr()
	{
		if (m_cpTask != NULL)
		{
			delete m_cpTask;
			m_cpTask = NULL;
		}
	}
	void Reset()
	{
		if (m_cpTask != NULL)
			delete m_cpTask;
		m_cpTask = NULL;
	}
	void Set(CLogonSendTask* in_cpTask)
	{
		if (m_cpTask != NULL)
			delete m_cpTask;
		m_cpTask = in_cpTask;
	}
	bool Process(CPC* in_cpPlayer);  // 0x7015d2: false when there is nothing more to send
private:
	CLogonSendTask* m_cpTask;
};

class CAmpLogonPermit : public CAsyncMonopolyProcess
{
public:
	virtual bool operator()();
private:
	bool preliminary_inspection();
	bool mercenary();
	bool actor_infomation_first();
	bool actor_infomation_second();
	bool protect();
	bool unknown_first();
	bool skill();
	bool item();
	bool quest();
	bool wedding();
	bool unknown_second();
	bool effect();
	bool client_setting();  // 0x651c91, name ours
	static bool CanEnterInstantMap(const std::string in_AccountName, const unsigned long in_AID, const int in_PartyID, const std::string in_MapName);
	bool friend_and_achievement();  // 0x701636
	bool nothing();  // 0x702aeb, name ours: only the next step
	bool attendance();  // 0x701fb3
	bool item_list();  // 0x702438
	bool item_list_send();  // 0x702520
	bool expost();
public:
	CAmpLogonPermit(CPC* in_cpPlayer, CLogonPermitADBWork* in_cpLogonPermitADBWork);
	~CAmpLogonPermit();
private:

	CLogonSendTaskPtr m_SendTask;  // +0x8
	CPC* m_cpPlayer;
	CLogonPermitADBWork* m_cpLogonPermitADBWork;
	const unsigned long m_AID;
	const unsigned long m_GID;
	int m_Step;
};
