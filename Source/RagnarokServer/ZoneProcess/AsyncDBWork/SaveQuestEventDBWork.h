// CSaveQuestEventDBWork: saves a character's quests (AsyncDBWork/SaveQuestEventDBWork.cpp, base build PDB). Partial:
// NAsyncDBMgr only gives it back to its recycle pool; its unit has no source.
#pragma once
#include "NAsyncDBWork.h"

class CSaveQuestEventDBWork : public NAsyncDBWork
{
public:
	virtual ~CSaveQuestEventDBWork();
};
