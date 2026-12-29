#pragma once
#include <string>
#include <vector>

namespace
{
class CStringModulatorPseudoRandom
{
private:
	unsigned long m_Random;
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
	const unsigned long m_Seed;
	const unsigned long m_Multiplier;
	const unsigned long m_Increment;
	const std::string m_Key;

public:
	NStringCrypt(const std::string in_Key);
	NStringCrypt(const unsigned long in_Seed, const unsigned long in_Multiplier, const unsigned long in_Increment, const std::string in_Key);
	virtual ~NStringCrypt();

	std::pair<bool, std::string> Decrypt(const std::string in_Text) const;
};
