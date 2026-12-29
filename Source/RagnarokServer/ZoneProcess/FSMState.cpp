#include <string.h>
#include "FSMState.h"
#include "AegisChanges.h"

// OFFSET: 0x0053C129
// FUNCTION: fn_06591
CFSMState::CFSMState()
{
	memset(m_table, 0, sizeof(m_table));
}

// OFFSET: 0x0053C149
// FUNCTION: fn_06592
CFSMState::~CFSMState()
{
	Destroy();
}

// OFFSET: 0x0053C200
// FUNCTION: fn_06597
void CFSMState::Init(unsigned long in_state)
{
	Destroy();
	m_count = 0;
	memset(m_table, 0, sizeof(m_table));
}

// OFFSET: 0x0053C1A8
// FUNCTION: fn_06595
void CFSMState::Destroy()
{
	for (int i = 0; i < 64; ++i)
	{
		if (m_table[i] != NULL)
			delete m_table[i];
	}
}

// OFFSET: 0x0053C1CB
// FUNCTION: fn_06596
int CFSMState::GetOutput(unsigned long in_input, unsigned long& out_outputType, unsigned long& out_outputState)
{
	if (in_input < 64 && m_table[in_input] != NULL)
	{
		unsigned long outputType = m_table[in_input]->outputType;
		out_outputType = outputType;
		unsigned long outputState = m_table[in_input]->outputState;
		out_outputState = outputState;
		return 1;
	}

	return 0;
}

// OFFSET: 0x0053C179
// FUNCTION: fn_06594
void CFSMState::AddTransition(unsigned long in_input, unsigned long in_outputType, unsigned long in_outputState)
{
	OUTPUT_DATA* output = new OUTPUT_DATA;
	output->outputState = in_outputState;
	output->outputType = in_outputType;
	m_table[in_input] = output;
	m_transition[m_count] = in_input;
	m_count++;
}
