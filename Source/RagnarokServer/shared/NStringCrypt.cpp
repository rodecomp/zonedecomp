#include "NStringCrypt.h"

// OFFSET: 0x0075B893
// FUNCTION: fn_22133
NStringCrypt::NStringCrypt(const unsigned long in_Seed, const unsigned long in_Multiplier, const unsigned long in_Increment, const std::string in_Key)
	: m_Seed(in_Seed), m_Multiplier(in_Multiplier), m_Increment(in_Increment), m_Key(in_Key)
{
}
