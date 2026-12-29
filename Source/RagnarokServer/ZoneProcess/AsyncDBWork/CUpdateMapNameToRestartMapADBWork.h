// CUpdateMapNameToRestartMapADBWork: puts a character that can't enter its instant map any more on its restart map, in
// the database (ASB7). The class and file names are Gravity's (strings); the members are ours. ASB7 only.
#pragma once
#include "../AegisBuilds.h"

#include "NAsyncWork.h"

class CUpdateMapNameToRestartMapADBWork : public NAsyncWork
{
public:
	// OFFSET: 0x006CE828
	// FUNCTION: fn_18052
	CUpdateMapNameToRestartMapADBWork() : NAsyncWork(WORKNAME::UpdateMapNameToRestartMapADBWork), m_Result(1), m_GID(0) {}
	// FOLDED: fn_17898
	virtual void Reset() { m_GID = 0; m_Result = 1; }  // 0x6c8c49
	virtual bool Operate();  // 0x6ce8f5
	// FOLDED: fn_00591
	virtual void Answer() {}
	virtual ~CUpdateMapNameToRestartMapADBWork();

	void Init(const unsigned long in_AID, const unsigned long in_GID);  // 0x6ce8de

private:
	int m_Result;  // +0x28: 0 done, 1 database error
	unsigned long m_GID;  // +0x2c
};
