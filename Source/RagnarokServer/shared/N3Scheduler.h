// N3Scheduler<T>: the N3 system's scheduler of timed tasks for one owner type T (C2ClientMgr, C2CharacterServerClient,
// C2InterServerClient), a multiset of tasks ordered by their execution time (n3scheduler.h, base build PDB; not in the
// lobby source). Reconstructed from the PDB's types and the base build's code: Process runs the earliest task once
// it's due and inserts it again when it returns false (it has rescheduled itself); Delete removes every task of an
// identity. MapResScheduler and ActorScheduler are hand-made copies of it (MapResScheduler.h, ActorScheduler.h),
// whose identical functions the base build's linker folded (ICF) with these.
#pragma once
#include <windows.h>
#include <mmsystem.h>
#include <set>
#include <memory>
#include <algorithm>
#include <functional>

template <typename T> class N3SchedulerTask
{
protected:
	const unsigned long m_Identity;
	unsigned long m_Time;

public:
	unsigned long GetExecuteTime() const { return m_Time; }
	unsigned long GetIdentity() const { return m_Identity; }
	// OFFSET: 0x0040258D
	// FUNCTION: fn_00123
	virtual bool operator()(T* in_cpOwner) { return true; }

private:
	N3SchedulerTask(const N3SchedulerTask&);
	N3SchedulerTask();
	N3SchedulerTask& operator=(N3SchedulerTask&);

public:
	N3SchedulerTask(const unsigned long in_Identity, const unsigned long in_Time)
		: m_Identity(in_Identity), m_Time(in_Time) {}
	// OFFSET: 0x00746AB4
	// FUNCTION: fn_21313
	// OFFSET: 0x00746C42
	// FUNCTION: fn_21318
	// OFFSET: 0x0041E396
	// FUNCTION: fn_00902
	virtual ~N3SchedulerTask() {}
};

template <typename T> class N3Scheduler
{
public:
	typedef std::tr1::shared_ptr<N3SchedulerTask<T> > TASKPTR;

private:
	class lcTaskPriority
	{
	public:
		bool operator()(const TASKPTR& in_lhs, const TASKPTR& in_rhs) const
		{
			return in_lhs->GetExecuteTime() < in_rhs->GetExecuteTime();
		}
	};
	typedef std::multiset<TASKPTR, lcTaskPriority> TASKCONTAINER;
	TASKCONTAINER m_Tasks;

public:
	void Process(T* in_cpOwner);
	void Insert(const TASKPTR& in_Task);
	void Init();
	bool IsSchedul(const unsigned long in_Identity);
	void Delete(const unsigned long in_Identity);

public:
	// OFFSET: 0x00401DD3
	// FUNCTION: fn_00095
	// OFFSET: 0x0068777D
	// FUNCTION: fn_16257
	// OFFSET: 0x00746961
	// FUNCTION: fn_21309
	// OFFSET: 0x00747DD7
	// FUNCTION: fn_21353
	// OFFSET: 0x00749A21
	// FUNCTION: fn_21404
	N3Scheduler() {}
	// OFFSET: 0x004020F0
	// FUNCTION: fn_00105
	// OFFSET: 0x00687A8C
	// FUNCTION: fn_16266
	// OFFSET: 0x00746A59
	// FUNCTION: fn_21312
	// OFFSET: 0x00747EFC
	// FUNCTION: fn_21356
	// OFFSET: 0x00749B3F
	// FUNCTION: fn_21407
	// OFFSET: 0x00746C20
	// FUNCTION: fn_21317
	virtual ~N3Scheduler() { m_Tasks.clear(); }
};

// OFFSET: 0x00403136
// FUNCTION: fn_00157
template <typename T> void N3Scheduler<T>::Process(T* in_cpOwner)
{
	typename TASKCONTAINER::iterator iter = m_Tasks.begin();
	if (iter == m_Tasks.end())
		return;

	TASKPTR task = *iter;
	if (task->GetExecuteTime() > timeGetTime())
		return;

	m_Tasks.erase(iter);
	if ((*task)(in_cpOwner) == false)
		this->Insert(task);
}

// OFFSET: 0x00402F7C
// FUNCTION: fn_00153
template <typename T> void N3Scheduler<T>::Insert(const TASKPTR& in_Task)
{
	if (in_Task.get() == NULL)
		return;
	m_Tasks.insert(in_Task);
}

// FOLDED: fn_07660
template <typename T> void N3Scheduler<T>::Init()
{
	m_Tasks.clear();
}

template <typename T> bool N3Scheduler<T>::IsSchedul(const unsigned long in_Identity)
{
	for (typename TASKCONTAINER::iterator iter = m_Tasks.begin(); iter != m_Tasks.end(); ++iter)
		if ((*iter)->GetIdentity() == in_Identity)
			return true;
	return false;
}

// OFFSET: 0x00570138
// FUNCTION: fn_07659
template <typename T> void N3Scheduler<T>::Delete(const unsigned long in_Identity)
{
	class CTaskCompare : public std::binary_function<TASKPTR, unsigned long, bool>
	{
	public:
		bool operator()(const TASKPTR& in_Task, const unsigned long& in_Identity) const
		{
			return in_Task->GetIdentity() == in_Identity;
		}
	};

	typename TASKCONTAINER::iterator iter = m_Tasks.begin();
	do
	{
		iter = std::find_if(iter, m_Tasks.end(), std::bind2nd(CTaskCompare(), in_Identity));
		if (iter == m_Tasks.end())
			break;
		iter = m_Tasks.erase(iter);
	} while (iter != m_Tasks.end());
}
