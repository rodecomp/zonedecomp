// CZsvrSchedulerIdentity: hands out the zone scheduler's identities, a singleton (CZsvrSchedulerIdentity.cpp, base
// build PDB).
#pragma once

class CZsvrSchedulerIdentity
{
	bool m_bOK;
	unsigned int m_IdentityCnt;
	static CZsvrSchedulerIdentity* m_cpSelf;
public:
	unsigned int Get();
	static bool CreateInstance();
	static void DestroyInstance();
private:
	CZsvrSchedulerIdentity();
	virtual ~CZsvrSchedulerIdentity();
public:
	friend CZsvrSchedulerIdentity* InstanceCZsvrSchedulerIdentity();
};

// the instance: the PDB lists no GetObj member, and its callers read m_cpSelf
inline CZsvrSchedulerIdentity* InstanceCZsvrSchedulerIdentity() { return CZsvrSchedulerIdentity::m_cpSelf; }
