// The base build's linker folded (ICF) Init and the multiset's _Insert with N3Scheduler's identical instances
// (shared/N3Scheduler.h): Init is kept in another unit, _Insert here under N3Scheduler<C2CharacterServerClient>'s
// name.
#include "ActorScheduler.h"
#include <mmsystem.h>
#include <algorithm>
#include <functional>

// OFFSET: 0x0057019A
// FUNCTION: fn_07661
void ActorScheduler::CScheduler::Insert(const std::tr1::shared_ptr<CTask>& in_Task)
{
	if (in_Task.get() == NULL)
		return;
	m_Tasks.insert(in_Task);
}

namespace
{
	class CTaskCompare : public std::binary_function<std::tr1::shared_ptr<ActorScheduler::CTask>, unsigned long, bool>
	{
	public:
		bool operator()(const std::tr1::shared_ptr<ActorScheduler::CTask>& in_Task, const unsigned long& in_Identity) const
		{
			return in_Task->GetIdentity() == in_Identity;
		}
	};
}

// FOLDED: fn_07659
void ActorScheduler::CScheduler::Delete(const unsigned long in_Identity)
{
	TASKCONTAINER::iterator iter = m_Tasks.begin();
	do
	{
		iter = std::find_if(iter, m_Tasks.end(), std::bind2nd(CTaskCompare(), in_Identity));
		if (iter == m_Tasks.end())
			break;
		iter = m_Tasks.erase(iter);
	} while (iter != m_Tasks.end());
}

// OFFSET: 0x005701BD
// FUNCTION: fn_07662
void ActorScheduler::CScheduler::Process(CActor* in_cpActor)
{
	TASKCONTAINER::iterator iter = m_Tasks.begin();
	if (iter == m_Tasks.end())
		return;

	std::tr1::shared_ptr<CTask> task = *iter;
	if (task->GetExecuteTime() > timeGetTime())
		return;

	m_Tasks.erase(iter);
	if ((*task)(in_cpActor) == false)
		this->Insert(task);
}

// OFFSET: 0x00570192
// FUNCTION: fn_07660
void ActorScheduler::CScheduler::Init()
{
	m_Tasks.clear();
}
