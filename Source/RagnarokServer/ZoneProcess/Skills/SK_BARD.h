// SK_BARD: a job's skills' base class (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "SkillTypeInfo.h"

class SK_BARD : public CSkillTypeInfo
{
public:
	virtual void Init() = 0;
	virtual short GetMaxLevel()
	{
		return 10;
	}
	virtual int IsAvailableJob(short job)
	{
		return job == JT_BARD;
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
