// CRemainderProcess (ASB7 only; the class name is Gravity's, RTTI): something CProcessMgr does a little of at the end
// of each turn of its loop (0x6898f1), such as filling a pool of objects. Its method names are ours.
#pragma once
#include "AegisBuilds.h"

#include <string>

class CRemainderProcess  // virtual table 0x815178
{
public:
	virtual void Process() = 0;
	virtual std::string GetName() const = 0;
	virtual ~CRemainderProcess() {}  // 0x41d62c
};
