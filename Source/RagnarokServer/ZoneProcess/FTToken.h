// CFTToken: a token of the formatted text analyzer (FTToken.cpp, base build PDB): its type, its text, and where it
// was read. Parameter names are ours.
#pragma once
#include <string>

class CFTToken
{
public:
	enum enumType
	{
		NONE,
		STRING,
		NUMBER,
		SYMBOL,
		LEFT_BRACE,
		RIGHT_BRACE,
		COMMA,
		EOF_,
	};
	enumType GetType() const;
	int GetINT() const;
	bool GetBOOL() const;
	std::string GetSTRING() const;
	int GetLine() const;
	int GetCol() const;
	CFTToken();
	CFTToken(enumType in_Type, std::string in_Value, int in_Line, int in_Col);
	virtual ~CFTToken();
private:
	enumType m_Type;
	std::string m_Value;
	int m_Line;
	int m_Col;
};
