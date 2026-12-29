// PCSkillDB: the database connection of the characters' skills (base build PDB; its queries are inlined into
// their callers or gone from the base build).
#pragma once
#include "AegisChanges.h"
#include "ODBC.h"

class CPCSkillDB : public CODBC
{
public:
	CPCSkillDB();
	virtual ~CPCSkillDB();
};
