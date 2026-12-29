// CAmpOnActorInit: the asynchronous monopoly process that finishes a player's actor init (AmpOnActorInit.cpp, base
// build PDB). The constructor is inline (CPCPacketHandler::OnActorInit); the step functions are in AmpOnActorInit.cpp.
#pragma once
#include "AmpLogonPermit.h"

class CAmpOnActorInit : public CAsyncMonopolyProcess
{
public:
	virtual bool operator()();
private:
	bool StepFunc_Start();
	bool StepFunc_NotifyItem();
	bool StepFunc_Notify();
	bool StepFunc_Map();
	bool StepFunc_End();
	bool StepFunc_Complete();  // name ours
public:
	// OFFSET: 0x0050AD05
	// FUNCTION: fn_05787
	CAmpOnActorInit(CPC* in_cpPlayer) : CAsyncMonopolyProcess(1), m_pc(in_cpPlayer), m_Step(0) {}
	virtual ~CAmpOnActorInit() {}
private:
	CPC* m_pc;
	int m_Step;
};
