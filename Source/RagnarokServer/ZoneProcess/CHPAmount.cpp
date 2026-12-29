// LTCG passes `this` in eax to all but the destructor, and the amount in ecx.
#include "CHPAmount.h"

CHPAmount::CHPAmount()
	: m_Amount(0), m_RecoveryProhibitionRefCnt(0)
{
}

CHPAmount::~CHPAmount()
{
}

// OFFSET: 0x0047B24C
// FUNCTION: fn_03620
CHPAmount& CHPAmount::operator+=(const int in_Amount)
{
	if (m_RecoveryProhibitionRefCnt > 0 && in_Amount > 0)
		return *this;
	m_Amount += in_Amount;
	return *this;
}

// OFFSET: 0x0047B232
// FUNCTION: fn_03619
CHPAmount& CHPAmount::operator=(const int in_Amount)
{
	if (m_RecoveryProhibitionRefCnt > 0 && in_Amount > m_Amount)
		return *this;
	m_Amount = in_Amount;
	return *this;
}

// OFFSET: 0x0047B287
// FUNCTION: fn_03622
void CHPAmount::Init()
{
	m_RecoveryProhibitionRefCnt = 0;
	m_Amount = 0;
}

// OFFSET: 0x0047B294
// FUNCTION: fn_03624
void CHPAmount::RecoveryProhibitionSet()
{
	++m_RecoveryProhibitionRefCnt;
}

// FOLDED: fn_03623
void CHPAmount::RecoveryProhibitionReset()
{
	--m_RecoveryProhibitionRefCnt;
}

// FOLDED: fn_03625
void CHPAmount::SetForceAmout(const int in_Amount)
{
	m_Amount = in_Amount;
}
