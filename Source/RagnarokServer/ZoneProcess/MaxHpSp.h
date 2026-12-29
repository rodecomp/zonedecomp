// CMaxHpSp: the jobs' maximum HP and SP by level (MaxHpSp.cpp, base build PDB; one object, g_maxHpSp): the old
// tables (maxhp2.scp, maxsp2.scp: 21 jobs by 101 levels) and the new ones (maxhp3.scp, maxsp3.scp: a header of job
// names, then one row per level). Members as the PDB declares them.
#pragma once
#include "AegisBuilds.h"
#include <map>

class CMaxHpSp
{
public:
	CMaxHpSp();
	virtual ~CMaxHpSp();

public:
	void Init();
	int LoadMaxHPSP();
	int LoadSp2();
	int LoadHp2();
	int GetSp2(int job, int level);
	int GetHp2(int job, int level);

private:

	typedef std::map<int, int> Value;
	std::map<unsigned long, Value> m_maxSPValue;
	std::map<unsigned long, Value> m_maxHPValue;
};

extern CMaxHpSp g_maxHpSp;
