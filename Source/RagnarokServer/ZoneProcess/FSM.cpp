// LTCG passes `this` on the stack to the constructor and AddFSMState, in eax to Init, in edi to Destroy.
#include "FSM.h"
#include "AegisChanges.h"


// OFFSET: 0x00535B93
// FUNCTION: fn_06572
CFSM::CFSM()
{
}

// OFFSET: 0x00535BBE
// FUNCTION: fn_06573
CFSM::~CFSM()
{
	this->Destroy();
}

// OFFSET: 0x00535D44
// FUNCTION: fn_06578
void CFSM::Init(unsigned long in_fsmID)
{
	this->Destroy();
	m_fsmID = in_fsmID;
}

// OFFSET: 0x00535D12
// FUNCTION: fn_06577
CFSMState* CFSM::GetFSMState(unsigned long in_stateID)
{
	std::map<unsigned long, CFSMState*>::const_iterator iter = m_fsmState.find(in_stateID);
	if (iter != m_fsmState.end())
		return iter->second;
	return NULL;
}

// OFFSET: 0x00535C39
// FUNCTION: fn_06575
void CFSM::AddFSMState(unsigned long in_stateID, unsigned long in_input, unsigned long in_outputType,
	unsigned long in_outputState)
{
	std::map<unsigned long, CFSMState*>::const_iterator iter = m_fsmState.find(in_stateID);
	if (iter != m_fsmState.end())
	{
		iter->second->AddTransition(in_input, in_outputType, in_outputState);
		return;
	}

	CFSMState* state = new CFSMState;
	state->Init(in_stateID);
	state->AddTransition(in_input, in_outputType, in_outputState);
	m_fsmState[in_stateID] = state;
}

// OFFSET: 0x00535CD5
// FUNCTION: fn_06576
void CFSM::Destroy()
{
	std::map<unsigned long, CFSMState*>::iterator iter = m_fsmState.begin();
	while (iter != m_fsmState.end())
	{
		iter->second->Destroy();
		delete iter->second;
		iter = m_fsmState.erase(iter);
	}
}

