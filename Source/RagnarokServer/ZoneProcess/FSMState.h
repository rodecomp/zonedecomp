// CFSMState: one state of a CFSM, its transitions by input (FSMState.cpp, base build PDB). Parameter names are ours.
#pragma once

struct OUTPUT_DATA
{
	unsigned long outputType;
	unsigned long outputState;
};

class CFSMState
{
public:
	// --- npc41 additions ---
	friend class CNPCStateUpdater;  // CheckInput reads the transitions
	CFSMState();
	virtual ~CFSMState();
	void AddTransition(unsigned long in_input, unsigned long in_outputType, unsigned long in_outputState);
	int GetOutput(unsigned long in_input, unsigned long& out_outputType, unsigned long& out_outputState);
	void Init(unsigned long in_state);
private:
	friend class CFSM;
	void Destroy();
	int m_count;
	unsigned long m_transition[10];
	OUTPUT_DATA* m_table[64];
};
