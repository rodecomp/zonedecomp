// SK_DANCER: a job's skills' base class (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "SkillTypeInfo.h"

class SK_DANCER : public CSkillTypeInfo
{
public:
	virtual void Init() = 0;
	virtual short GetMaxLevel()
	{
		return 10;
	}
	virtual int IsAvailableJob(short job)
	{
		return job == JT_DANCER;
	}
	virtual short GetSPCost(short level)
	{
		return 0;
	}
	virtual short GetPreDelayTime(short level)
	{
		return 0;
	}
};
