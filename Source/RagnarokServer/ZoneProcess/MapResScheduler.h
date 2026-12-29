// MapResScheduler: a map's timed tasks (CMapRes's scheduler: mob respawns, tombs), N3Scheduler (shared/N3Scheduler.h)
// made by hand for CMapRes, with an identity generator for tasks made without one (MapResScheduler.cpp, base build
// PDB).
#pragma once
#include <windows.h>
#include <set>
#include <memory>

class CMapRes;

namespace MapResScheduler
{
	class CTask
	{
protected:
		unsigned long m_Identity;
		unsigned long m_Time;
public:
		unsigned long GetExecuteTime() const { return m_Time; }
		unsigned long GetIdentity() const { return m_Identity; }
		// FOLDED: fn_00123
		virtual bool operator()(CMapRes* in_cpMapRes) { return true; }
private:
		CTask(const CTask&);
		CTask();
public:
		CTask(const unsigned long in_Identity, const unsigned long in_Time);
		virtual ~CTask() {}
private:
		CTask& operator=(CTask&);
	};

	class CScheduler
	{
	private:
		class lcTaskPriority
		{
		public:
			bool operator()(const std::tr1::shared_ptr<CTask>& in_lhs, const std::tr1::shared_ptr<CTask>& in_rhs) const
			{
				const CTask* lhs = in_lhs.get();
				const CTask* rhs = in_rhs.get();
				return lhs->GetExecuteTime() < rhs->GetExecuteTime();
			}
		};
		typedef std::multiset<std::tr1::shared_ptr<CTask>, lcTaskPriority> TASKCONTAINER;
		TASKCONTAINER m_Tasks;

	public:
		void Process(CMapRes* in_cpMapRes);
		void Insert(const std::tr1::shared_ptr<CTask>& in_Task, const bool in_bUnused = false);
		void Init();
		void Delete(const unsigned long in_Identity);
		CTask* GetTask(const unsigned long in_Identity);

	public:
		// OFFSET: 0x00698CF9
		// FUNCTION: fn_16723
		CScheduler() {}
		// OFFSET: 0x00698F7E
		// FUNCTION: fn_16731
		virtual ~CScheduler() { m_Tasks.clear(); }
	};
}
