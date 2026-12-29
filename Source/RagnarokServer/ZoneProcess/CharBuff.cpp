// LTCG passes UpdateParameterValue's `this` in esi, and both functions' parameter ID in dx.
#include <string.h>
#include "CharBuff.h"
#include "Character.h"
#include "ZoneEnums.h"

// OFFSET: 0x00474684
// FUNCTION: fn_03392
void CCharBuff::Reset()
{
	m_owner = NULL;
	memset(&m_status, 0, sizeof(m_status));
	memset(&m_heal, 0, sizeof(m_heal));
	memset(&m_aspd, 0, sizeof(m_aspd));
	memset(&m_immuneMagic, 0, sizeof(m_immuneMagic));
}

// OFFSET: 0x004746C3
// FUNCTION: fn_03393
void CCharBuff::UpdateParameterValue(unsigned short in_varID, __int64 in_value)
{
	switch (in_varID)
	{
	case VAR_BASICAVOIDANCE:
		m_status.flee += in_value;
		m_owner->UpdateParameterValue(in_varID, 0);
		break;
	case VAR_ATTPOWER:
		m_status.atk += in_value;
		m_owner->UpdateParameterValue(in_varID, 0);
		break;
	case VAR_MAXHPPERCENT:
		m_status.mhpPercent += in_value;
		m_owner->UpdateParameterValue(in_varID, 0);
		m_owner->UpdateParameterValue(VAR_MAXHP, 0);
		break;
	case VAR_MAXSPPERCENT:
		m_status.mspPercent += in_value;
		m_owner->UpdateParameterValue(in_varID, 0);
		m_owner->UpdateParameterValue(VAR_MAXSP, 0);
		break;
	case VAR_HITSUCCESSVALUE:
		m_status.hit += in_value;
		m_owner->UpdateParameterValue(in_varID, 0);
		break;
	case VAR_PLUSASPDPERCENT:
		m_aspd.plusAttackSpeedPercent += in_value;
		m_owner->UpdateParameterValue(VAR_ASPD, 0);
		break;
	}

}

// OFFSET: 0x0047463A
// FUNCTION: fn_03391
int CCharBuff::GetParameterValue(unsigned short in_varID)
{
	int value = 0;

	switch (in_varID)
	{
	case VAR_BASICAVOIDANCE:
		value = m_status.flee;
		break;
	case VAR_ATTPOWER:
		value = m_status.atk;
		break;
	case VAR_MAXHPPERCENT:
		value = m_status.mhpPercent;
		break;
	case VAR_MAXSPPERCENT:
		value = m_status.mspPercent;
		break;
	case VAR_HITSUCCESSVALUE:
		value = m_status.hit;
		break;
	case VAR_PLUSASPDPERCENT:
		value = m_aspd.plusAttackSpeedPercent;
		break;
	}

	return value;
}
