// NLuaMonsterAI: one monster's Lua AI app (NLuaMonsterAI.cpp, base build PDB): its Lua thread, the reference and name
// of its script, the step of its process function, and the messages the zone sends it (attacked, dead...), which the
// script takes one at a time (GetAsyncMsg). NLuaMonsterAIMgr (no source yet) makes, runs and destroys them.
#pragma once
#include <windows.h>
#include <list>
#include <memory>
#include <string>
#include <utility>

class NLuaThread;
struct lua_State;

namespace LuaMonsterAIStuff
{
	enum enumMSGID
	{
		MSGID_NONE = 0,
		MSGID_ATTACKED = 1,
		MSGID_DEAD = 2,
		MSGID_LOG = 3,
		MSGID_TELEPORT = 4,
		MSGID_USER = 5,
	};

	class NMSG
	{
public:
		enumMSGID GetMSGID() const { return m_MSGID; }
		NMSG(const enumMSGID in_MSGID) : m_MSGID(in_MSGID) {}
		// OFFSET: 0x0073C86B
		// FUNCTION: fn_20922
		virtual ~NMSG() {}
private:
		enumMSGID m_MSGID;
	};

	class NMSG_ATTACKED : public NMSG
	{
	public:
		// OFFSET: 0x0073C6F4
		// FUNCTION: fn_20917
		NMSG_ATTACKED(const unsigned long in_AID, const int in_Damage)
			: NMSG(MSGID_ATTACKED), m_AID(in_AID), m_Damage(in_Damage)
		{
		}
		virtual ~NMSG_ATTACKED() {}

		const unsigned long m_AID;
		const int m_Damage;
	};

	class NMSG_DEAD : public NMSG
	{
	public:
		// OFFSET: 0x0073C734
		// FUNCTION: fn_20918
		NMSG_DEAD(const unsigned long in_AID) : NMSG(MSGID_DEAD), m_AID(in_AID) {}
		virtual ~NMSG_DEAD() {}

		const unsigned long m_AID;
	};
}

class NLuaMonsterAI
{
public:
	enum enumProcessFuncStep
	{
		PROCESSFUNC_STEP_NONE = 0,
		PROCESSFUNC_STEP_EXEC = 1,
		PROCESSFUNC_STEP_EXIT = 2,
		PROCESSFUNC_STEP_ERROR = 3,
	};

	class NStep
	{
	public:
		NStep() : m_Step(PROCESSFUNC_STEP_NONE), m_Time(timeGetTime()) {}
		~NStep() {}
		enumProcessFuncStep Get() const { return m_Step; }
		void Set(enumProcessFuncStep in_Step)
		{
			m_Step = in_Step;
			m_Time = timeGetTime();
		}
		unsigned long GetTime() const { return m_Time; }

	private:
		enumProcessFuncStep m_Step;
		unsigned long m_Time;
	};

	void InsertMSG_ATTACKED(const unsigned long in_AID, const int in_Damage);
	void InsertMSG_DEAD(const unsigned long in_AID);
	void InsertMSG_LOG();
	void InsertMSG_TELEPORT(const int in_X, const int in_Y, const char* in_MapName);
	void SetProcessFuncStep(const enumProcessFuncStep in_Step) { m_ProcFuncStep.Set(in_Step); }
	enumProcessFuncStep GetProcessFuncStep() const { return m_ProcFuncStep.Get(); }
	unsigned long GetProcessFuncStepTime() const { return m_ProcFuncStep.GetTime(); }
	lua_State* GetStatePtr();
	bool IsForceProcessing() const { return m_bForceProcessing; }
	const int GetID() const { return m_ID; }
	const char* GetNamePtr() const { return m_Name.c_str(); }
	const int GetRef() const { return m_Ref; }
	unsigned long GetAID() const { return m_AID; }
	std::pair<bool, std::tr1::shared_ptr<LuaMonsterAIStuff::NMSG> > GetAsyncMsg();
	// OFFSET: 0x0073E43C
	// FUNCTION: fn_20971
	void Init(const std::string in_Name, NLuaThread* in_pThread, const int in_Ref)
	{
		m_Name = in_Name;
		m_pThread = in_pThread;
		m_Ref = in_Ref;
	}

private:
	friend class NLuaMonsterAIMgr;
	NLuaMonsterAI(const int in_ID, const unsigned long in_AID, const bool in_bForceProcessing);
	virtual ~NLuaMonsterAI();

	std::list<std::tr1::shared_ptr<LuaMonsterAIStuff::NMSG> > m_MessageQueue;
	NLuaThread* m_pThread;
	int m_Ref;
	std::string m_Name;
	const int m_ID;
	NStep m_ProcFuncStep;
	const unsigned long m_AID;
	const bool m_bForceProcessing;
};
