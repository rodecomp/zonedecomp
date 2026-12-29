// CPollTimer (base build PDB, 8 bytes): a tick and its period (CPC::m_emoticonTM)
#pragma once

class CPollTimer
{
public:
	unsigned long m_tick;
	unsigned long m_period;

	void Init(unsigned long in_CurTM, unsigned long in_Period)
	{
		m_tick = in_CurTM + in_Period;
		m_period = in_Period;
	}

	bool CheckTimeout(unsigned long in_CurTM)
	{
		if (in_CurTM > m_tick)
		{
			m_tick = in_CurTM + m_period;
			return true;
		}
		return false;
	}
};
