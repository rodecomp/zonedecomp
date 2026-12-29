// _SKILL_ACTIVE_INFO (base build PDB, 36 bytes): the skills a player's items activate and deactivate.
#pragma once
#include <list>
#include <map>
#include "SKILL_ACTIVE.h"
#include "SKILL_ACTIVE_OPTION.h"

struct _SKILL_ACTIVE_INFO
{
	std::map<unsigned long, std::list<SKILL_ACTIVE> > skillActiveList;
	std::list<SKILL_ACTIVE_OPTION> skillDeactiveList;  // +0x10
	unsigned long lastActivatedSkill;  // +0x1c
	unsigned long lastDeactivatedSkill;  // +0x20
};
