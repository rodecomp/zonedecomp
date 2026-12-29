// CSkillLog: the skills characters learn, logged to the database.
#pragma once
#include "DatabaseLog.h"

class CPC;

// ASB6 has no CSkillLog: the ADL (AdvancedDBLog/) writes these records
class CSkillLog
{
public:
	void AddSkillLog(CPC* pc, unsigned long skillID, unsigned long skillLevel, unsigned long extraSkillPoint);
};

#include "AdvancedDBLog/LogDBWorks.h"
