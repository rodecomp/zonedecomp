// The base build's linker folded (ICF) Process, Insert, Init and the multiset's members with N3Scheduler's identical
// instances (N3Scheduler<C2CharacterServerClient>...), keeping Process here and the rest in other units. LTCG passes
// the CTask constructor's `this` in eax and its arguments in ecx and edx. Insert's bool isn't in the base build's
// code (LTCG drops it, or Gravity never used it): its name is ours.
#include "MapResScheduler.h"
#include <mmsystem.h>

namespace
{
	class CIdentityGenerator
	{
	private:
		unsigned long m_IdentityCnt;

	public:
		unsigned long operator()()
		{
			++m_IdentityCnt;
			if (m_IdentityCnt < 1000)
				m_IdentityCnt = 1000;
			return m_IdentityCnt;
		}

	public:
		CIdentityGenerator() : m_IdentityCnt(1000) {}
		~CIdentityGenerator() {}
	};

	CIdentityGenerator gIdentityGenerator;
}

// OFFSET: 0x0069BE6B
// FUNCTION: fn_16830
MapResScheduler::CTask::CTask(const unsigned long in_Identity, const unsigned long in_Time)
	: m_Identity(in_Identity), m_Time(in_Time)
{
	if (in_Identity == 0)
		m_Identity = gIdentityGenerator();
}

// OFFSET: 0x0069BEC5
// FUNCTION: fn_16832
void MapResScheduler::CScheduler::Process(CMapRes* in_cpMapRes)
{
	TASKCONTAINER::iterator iter = m_Tasks.begin();
	if (iter != m_Tasks.end())
	{
		std::tr1::shared_ptr<CTask> task = *iter;
		if (task->GetExecuteTime() <= timeGetTime())
		{
			m_Tasks.erase(iter);
			if ((*task)(in_cpMapRes) == false)
				this->Insert(task);
		}
	}
}

// OFFSET: 0x0069BEA2
// FUNCTION: fn_16831
void MapResScheduler::CScheduler::Insert(const std::tr1::shared_ptr<CTask>& in_Task, const bool in_bUnused)
{
	if (in_Task.get() == NULL)
		return;
	m_Tasks.insert(in_Task);
}

// FOLDED: fn_07660
void MapResScheduler::CScheduler::Init()
{
	m_Tasks.clear();
}
