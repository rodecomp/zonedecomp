// ASB6 only (AEGIS_ASB6): NStringCrypt (its RTTI name; ASB6 0x68b186-0x68b428). A text is written with the characters of
// the key: each letter as three digits of the base "key length - 1", the first digits first, after an exclusive or with
// the low byte of a pseudo random number (CStringModulatorPseudoRandom).
#pragma once
#include <string>
#include <vector>

namespace
{
class CStringModulatorPseudoRandom
{
private:
	unsigned long m_Random;  // names ours
	const unsigned long m_Multiplier;
	const unsigned long m_Increment;

public:
	CStringModulatorPseudoRandom(const unsigned long in_Seed, const unsigned long in_Multiplier, const unsigned long in_Increment)
		: m_Random(in_Seed), m_Multiplier(in_Multiplier), m_Increment(in_Increment) {}
	virtual ~CStringModulatorPseudoRandom() {}

	unsigned char Get()
	{
		m_Random = m_Random * m_Multiplier + m_Increment;
		return (unsigned char)m_Random;
	}
};
}

class NStringCrypt
{
private:
	const unsigned long m_Seed;  // +0x4; names ours
	const unsigned long m_Multiplier;
	const unsigned long m_Increment;
	const std::string m_Key;  // +0x10

public:
	NStringCrypt(const std::string in_Key);
	virtual ~NStringCrypt();

	// false and "radix error" when the length is not a multiple of three. Characters outside the key are left out
	std::pair<bool, std::string> Decrypt(const std::string in_Text) const;
};
