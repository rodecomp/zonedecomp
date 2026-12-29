// CPubScheduler: a character's jobs scheduled by time (CPC's member, run from CPC::OnProcess). Members as the base
// build's PDB declares them.
#pragma once
#include <map>

class CPC;

class CPubSchedulerJob
{
public:
	typedef void (*FUNCPTR)(CPC* pc, CPubSchedulerJob* job);

public:
	CPubSchedulerJob() : m_FuncPtr(NULL) {}
	~CPubSchedulerJob() {}

public:
	FUNCPTR m_FuncPtr;
};

class CPubScheduler
{
public:
	void Add(unsigned long time, CPubSchedulerJob job) { m_JobContainer.insert(std::make_pair(time, job)); }
	void Init();
	void Process(unsigned long time, CPC* pc);
	CPubScheduler();
	virtual ~CPubScheduler();
private:
	std::multimap<unsigned long, CPubSchedulerJob> m_JobContainer;
};
