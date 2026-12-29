// The same class as CHPAmount, for SP. LTCG passes `this` in eax to all but the destructor, and the amount in ecx;
// SetForceAmout's is always 0.
#include "CSPAmount.h"

CSPAmount::CSPAmount()
	: m_Amount(0), m_RecoveryProhibitionRefCnt(0)
{
}

CSPAmount::~CSPAmount()
{
}

// FOLDED: fn_03620
CSPAmount& CSPAmount::operator+=(const int in_Amount)
{
	if (m_RecoveryProhibitionRefCnt > 0 && in_Amount > 0)
		return *this;
	m_Amount += in_Amount;
	return *this;
}

// FOLDED: fn_03619
CSPAmount& CSPAmount::operator=(const int in_Amount)
{
	if (m_RecoveryProhibitionRefCnt > 0 && in_Amount > m_Amount)
		return *this;
	m_Amount = in_Amount;
	return *this;
}

// FOLDED: fn_03622
void CSPAmount::Init()
{
	m_RecoveryProhibitionRefCnt = 0;
	m_Amount = 0;
}

// FOLDED: fn_03624
void CSPAmount::RecoveryProhibitionSet()
{
	++m_RecoveryProhibitionRefCnt;
}

// FOLDED: fn_03623
void CSPAmount::RecoveryProhibitionReset()
{
	--m_RecoveryProhibitionRefCnt;
}

// FOLDED: fn_03625
void CSPAmount::SetForceAmout(const int in_Amount)
{
	m_Amount = in_Amount;
}
