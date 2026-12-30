// ASB6 only (AEGIS_ASB6): the functions of NStringCrypt (NStringCrypt.h); the exe has them outside the class. Included in
// CZoneProcessConfigMgrAsb6.inc.

// 0x68b186
NStringCrypt::NStringCrypt(const std::string in_Key)
	: m_Seed(0x0a5c0a01), m_Multiplier(0x40b00502), m_Increment(0x030ed253), m_Key(in_Key)
{
}

// 0x68b1f9
NStringCrypt::~NStringCrypt()
{
}

// OFFSET: 0x0075B97D
// FUNCTION: fn_22138
std::pair<bool, std::string> NStringCrypt::Decrypt(const std::string in_Text) const
{
	if (in_Text.size() % 3 != 0)
		return std::make_pair(false, "radix error");

	CStringModulatorPseudoRandom modulator(m_Seed, m_Multiplier, m_Increment);
	std::vector<int> digits;
	for (std::string::const_iterator iter = in_Text.begin(); iter != in_Text.end(); ++iter)
	{
		for (unsigned int i = 0; i < m_Key.size(); ++i)
		{
			if (m_Key[i] == *iter)
			{
				digits.push_back(static_cast<int>(i));
				break;
			}
		}
	}

	std::string text;
	const int radix = m_Key.size() - 1;
	const unsigned int count = digits.size() / 3;
	for (unsigned int i = 1; i <= count; ++i)
	{
		const int index = (i - 1) * 3;
		int value = (digits[index] * radix + digits[index + 1]) * radix + digits[index + 2];
		value ^= modulator.Get();
		text += (char)value;
	}
	return std::make_pair(true, text);
}
