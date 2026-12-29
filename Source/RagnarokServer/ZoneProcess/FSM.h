// CFSM: an NPC type's finite state machine, its states by ID (FSM.cpp, base build PDB). Parameter names are ours.
#pragma once
#include "AegisChanges.h"
#include <map>
#include "FSMState.h"

class CFSM
{
public:
	CFSM();
	virtual ~CFSM();

	void Init(unsigned long in_fsmID);
	CFSMState* GetFSMState(unsigned long in_stateID);
	void AddFSMState(unsigned long in_stateID, unsigned long in_input, unsigned long in_outputType,
		unsigned long in_outputState);
	void Destroy();

private:
	unsigned long m_fsmID;
	std::map<unsigned long, CFSMState*> m_fsmState;
};
