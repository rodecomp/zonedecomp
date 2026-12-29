// ActorScheduler: an actor's timed tasks (skills' and effect states' timers, identities in ActorSchedulerIdentity),
// N3Scheduler (shared/N3Scheduler.h) made by hand for CActor (ActorScheduler.cpp, base build PDB).
#pragma once
#include <windows.h>
#include <set>
#include <memory>

class CActor;

namespace ActorScheduler
{
	class CTask
	{
protected:
		const unsigned long m_Identity;
		unsigned long m_Time;
public:
		unsigned long GetExecuteTime() const { return m_Time; }
		unsigned long GetIdentity() const { return m_Identity; }
		// FOLDED: fn_00123
		virtual bool operator()(CActor* in_cpActor) { return true; }
private:
		CTask(const CTask&);
		CTask();
public:
		CTask(const unsigned long in_Identity, const unsigned long in_Time)
			: m_Identity(in_Identity), m_Time(in_Time) {}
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
		void Process(CActor* in_cpActor);
		void Insert(const std::tr1::shared_ptr<CTask>& in_Task);
		void Init();
		void Delete(const unsigned long in_Identity);

	public:
		// OFFSET: 0x0056AF4E
		// FUNCTION: fn_07541
		CScheduler() {}
		// OFFSET: 0x0056B20C
		// FUNCTION: fn_07548
		virtual ~CScheduler() { m_Tasks.clear(); }
	};
}
