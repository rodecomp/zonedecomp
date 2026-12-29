// CFTLexicalAnaysis: the formatted text file's lexer (base build: FTLexicalAnaysis.obj). The whole file is read into
// tokens when the object is made (Init); GetToken and ViewToken walk them. It is the N2FTA lexer's cousin: the same
// classes of characters (a name starts with a letter, a number with a digit or a sign, strings are quoted, ',' '{' '}'
// are tokens of their own) read through CFTFile's ReadByte and UndoByte.
#include "stdafx.h"
#include <windows.h>
#include <stdio.h>
#include "FTLexicalAnaysis.h"

inline CFTLexicalAnaysis::FTLARETURN::FTLARETURN(enumReturnCode in_Code)
{
	m_Code = in_Code;
}

// OFFSET: 0x006A21F1
// FUNCTION: fn_17017
inline CFTLexicalAnaysis::FTLARETURN::FTLARETURN(enumReturnCode in_Code, CFTToken in_Token)
{
	m_Code = in_Code;
	m_Token = in_Token;
}

// OFFSET: 0x006A2160
// FUNCTION: fn_17016
CFTLexicalAnaysis::CFTLexicalAnaysis(std::string in_strFileName)
	: CFTFile(in_strFileName)
{
	m_bOK = false;
	m_CurReadyTokenItor = m_TokenList.begin();
	if (CFTFile::isOK())
	{
		if (Init())
			m_bOK = true;
	}
}

// OFFSET: 0x006A228B
// FUNCTION: fn_17020
CFTLexicalAnaysis::~CFTLexicalAnaysis()
{
}

// OFFSET: 0x006A34B9
// FUNCTION: fn_17042
bool CFTLexicalAnaysis::isOK() const
{
	return m_bOK;
}

// OFFSET: 0x006A263D
// FUNCTION: fn_17024
bool CFTLexicalAnaysis::GetToken(CFTToken& out_Token)
{
	if (m_CurReadyTokenItor != m_TokenList.end())
	{
		out_Token = *m_CurReadyTokenItor++;
		return true;
	}
	return false;
}

// OFFSET: 0x006A30F5
// FUNCTION: fn_17031
bool CFTLexicalAnaysis::ViewToken(CFTToken& out_Token)
{
	if (m_CurReadyTokenItor != m_TokenList.end())
	{
		out_Token = *m_CurReadyTokenItor;
		return true;
	}
	return false;
}

// reads the whole file: the tokens up to the EOF token; an unknown character is reported with the last ten tokens
// OFFSET: 0x006A2661
// FUNCTION: fn_17025
bool CFTLexicalAnaysis::Init()
{
	while (true)
	{
		FTLARETURN ret = Anaysis();
		if (ret.m_Code == FTLARETURN::RETURNCODE_SUCCESS)
		{
			m_TokenList.push_back(ret.m_Token);
			if (ret.m_Token.GetType() == CFTToken::EOF_)
			{
				m_CurReadyTokenItor = m_TokenList.begin();
				return true;
			}
		}
		else
		{
			if (m_TokenList.empty())
			{
				MessageBoxA(NULL, "\n==> found unknown token at first character <==", GetFileName().c_str(), 0);
			}
			else
			{
				std::vector<CFTToken> lastTokens;
				int count = 0;
				for (std::vector<CFTToken>::reverse_iterator iter = m_TokenList.rbegin(); iter != m_TokenList.rend(); ++iter)
				{
					if (count >= 10)
						break;
					lastTokens.push_back(*iter);
					++count;
				}

				std::string text;
				for (std::vector<CFTToken>::reverse_iterator it = lastTokens.rbegin(); it != lastTokens.rend(); ++it)
				{
					CFTToken token = *it;
					char buffer[0x104] = { 0 };
					_snprintf(buffer, sizeof(buffer), "\n%s(Line:%d,Col:%d)", it->GetSTRING().c_str(), it->GetLine(),
						it->GetCol());
					text = text + std::string(buffer);
				}
				text = text + std::string("\n==> found unknown token at next character <==");
				MessageBoxA(NULL, text.c_str(), GetFileName().c_str(), 0);
			}
			return false;
		}
	}
}

// OFFSET: 0x006A2C48
// FUNCTION: fn_17028
int CFTLexicalAnaysis::RemoveGarbage()
{
	static const std::string SkipCharTable(" \r\n\t");
	char ch = ' ';
	if (!ReadByte(ch))
		return -1;
	if (isLetter(ch) == 0 && SkipCharTable.find(ch) != std::string::npos)
		return 1;
	UndoByte();
	return 0;
}

// -1: error, 0: no comment, 1: a comment removed
// OFFSET: 0x006A2B4D
// FUNCTION: fn_17027
int CFTLexicalAnaysis::RemoveComment()
{
	char ch = ' ';
	if (false == ReadByte(ch))
		return -1;
	if (TRUE != IsDBCSLeadByte(ch) && ch == '/')
	{
		if (ReadByte(ch))
		{
			if (0 != isLetter(ch))
			{
				UndoByte();
				UndoByte();
				return 0;
			}
			if (ch == '/')
			{
				while (true)
				{
					if (true == isEOF())
						return 1;
					if (false == ReadByte(ch))
						return -1;
					if (TRUE == IsDBCSLeadByte(ch))
					{
						if (false == ReadByte(ch))
							return -1;
						continue;
					}
					if ((ch == '\r') || (ch == '\n'))
						return 1;
				}
				return -1;
			}
			if (ch == '*')
			{
				bool bFindFirstMark = false;
				while (true)
				{
					if (false == ReadByte(ch))
						return -1;
					if (TRUE == IsDBCSLeadByte(ch))
					{
						bFindFirstMark = false;
						if (false == ReadByte(ch))
							return -1;
						continue;
					}
					if (ch == '*')
					{
						bFindFirstMark = true;
						continue;
					}
					if ((ch == '/') && (true == bFindFirstMark))
						return 1;
				}
				return -1;
			}
		}
	}
	UndoByte();
	return 0;
}

// OFFSET: 0x006A3284
// FUNCTION: fn_17038
bool CFTLexicalAnaysis::isAlpha(const char in_ch)
{
	static const std::string AlphaTable("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_");
	if (TRUE == IsDBCSLeadByte(in_ch))
		return false;
	if (-1 != AlphaTable.find(in_ch))
		return true;
	return false;
}

// 0: nothing, 1: a letter, 2: an extended (double byte) character
// OFFSET: 0x006A33DC
// FUNCTION: fn_17040
int CFTLexicalAnaysis::isLetter(const char in_ch)
{
	if (TRUE == IsDBCSLeadByte(in_ch))
		return 2;
	return true == isAlpha(in_ch) ? 1 : 0;
}

// OFFSET: 0x006A3330
// FUNCTION: fn_17039
bool CFTLexicalAnaysis::isDelimiter(const char in_ch)
{
	static const std::string DelimiterTable(" \r\n\t");
	if (TRUE == IsDBCSLeadByte(in_ch))
		return false;
	if (-1 != DelimiterTable.find(in_ch))
		return true;
	return false;
}

// OFFSET: 0x006A340D
// FUNCTION: fn_17041
bool CFTLexicalAnaysis::isNumeric(const char in_ch)
{
	static const std::string NumericTable("0123456789.+-");
	if (TRUE == IsDBCSLeadByte(in_ch))
		return false;
	if (-1 != NumericTable.find(in_ch))
		return true;
	return false;
}

// OFFSET: 0x006A2D1B
// FUNCTION: fn_17029
CFTLexicalAnaysis::FTLARETURN CFTLexicalAnaysis::StringAnaysisV2()
{
	char ch = ' ';
	char PreCh = ' ';
	if (!ReadByte(ch))
		return FTLARETURN(FTLARETURN::RETURNCODE_ERROR);
	if ('\"' != ch)
		return FTLARETURN(FTLARETURN::RETURNCODE_ERROR);

	std::string Value = "";
	while (true)
	{
		if (!ReadByte(ch))
		{
			if (Value.size() == 0)
				return FTLARETURN(FTLARETURN::RETURNCODE_ERROR);
			return FTLARETURN(FTLARETURN::RETURNCODE_SUCCESS,
				CFTToken(CFTToken::STRING, Value, GetCurLine(), GetCurCol()));
		}
		if (2 == isLetter(ch))
		{
			Value += ch;
			if (!ReadByte(ch))
				return FTLARETURN(FTLARETURN::RETURNCODE_ERROR);
			Value += ch;
			PreCh = ' ';
			continue;
		}
		if ('\"' == ch)
		{
			if ('\\' != PreCh)
			{
				if (Value.size() == 0)
					return FTLARETURN(FTLARETURN::RETURNCODE_ERROR);
				return FTLARETURN(FTLARETURN::RETURNCODE_SUCCESS,
					CFTToken(CFTToken::STRING, Value, GetCurLine(), GetCurCol()));
			}
			Value.erase(Value.size() - 1, 1);
		}
		Value += ch;
		PreCh = ch;
	}
	return FTLARETURN(FTLARETURN::RETURNCODE_ERROR);
}

// OFFSET: 0x006A2F14
// FUNCTION: fn_17030
CFTLexicalAnaysis::FTLARETURN CFTLexicalAnaysis::SymbolAnaysisV2()
{
	std::string Value = "";
	char ch = ' ';
	while (true)
	{
		if (false == ReadByte(ch))
		{
			if (Value.size() == 0)
				return FTLARETURN(FTLARETURN::RETURNCODE_ERROR);
			return FTLARETURN(FTLARETURN::RETURNCODE_SUCCESS,
				CFTToken(CFTToken::SYMBOL, Value, GetCurLine(), GetCurCol()));
		}
		if (true == isDelimiter(ch))
		{
			UndoByte();
			if (Value.size() == 0)
				return FTLARETURN(FTLARETURN::RETURNCODE_ERROR);
			return FTLARETURN(FTLARETURN::RETURNCODE_SUCCESS,
				CFTToken(CFTToken::SYMBOL, Value, GetCurLine(), GetCurCol()));
		}
		if (!isNumeric(ch) && !isAlpha(ch))
		{
			UndoByte();
			if (Value.size() == 0)
				return FTLARETURN(FTLARETURN::RETURNCODE_ERROR);
			return FTLARETURN(FTLARETURN::RETURNCODE_SUCCESS,
				CFTToken(CFTToken::SYMBOL, Value, GetCurLine(), GetCurCol()));
		}
		Value += ch;
	}
	return FTLARETURN(FTLARETURN::RETURNCODE_ERROR);
}

// OFFSET: 0x006A297A
// FUNCTION: fn_17026
CFTLexicalAnaysis::FTLARETURN CFTLexicalAnaysis::NumberAnaysisV2()
{
	char ch = ' ';
	std::string Value = "";
	while (true)
	{
		if (false == ReadByte(ch))
		{
			if (Value.size() == 0)
				return FTLARETURN(FTLARETURN::RETURNCODE_ERROR);
			return FTLARETURN(FTLARETURN::RETURNCODE_SUCCESS,
				CFTToken(CFTToken::NUMBER, Value, GetCurLine(), GetCurCol()));
		}
		if (true == isDelimiter(ch))
		{
			UndoByte();
			if (Value.size() == 0)
				return FTLARETURN(FTLARETURN::RETURNCODE_ERROR);
			return FTLARETURN(FTLARETURN::RETURNCODE_SUCCESS,
				CFTToken(CFTToken::NUMBER, Value, GetCurLine(), GetCurCol()));
		}
		if (!isNumeric(ch))
		{
			UndoByte();
			if (Value.size() == 0)
				return FTLARETURN(FTLARETURN::RETURNCODE_ERROR);
			return FTLARETURN(FTLARETURN::RETURNCODE_SUCCESS,
				CFTToken(CFTToken::NUMBER, Value, GetCurLine(), GetCurCol()));
		}
		Value += ch;
	}
	return FTLARETURN(FTLARETURN::RETURNCODE_ERROR);
}

// OFFSET: 0x006A2340
// FUNCTION: fn_17023
CFTLexicalAnaysis::FTLARETURN CFTLexicalAnaysis::Anaysis()
{
	while (true)
	{
		if (true == isEOF())
			return FTLARETURN(FTLARETURN::RETURNCODE_SUCCESS,
				CFTToken(CFTToken::EOF_, "EOF", GetCurLine(), GetCurCol()));

		switch (RemoveGarbage())
		{
		default:
		case -1:
			return FTLARETURN(FTLARETURN::RETURNCODE_ERROR);
		case 0:
			break;
		case 1:
			continue;
		}

		switch (RemoveComment())
		{
		default:
		case -1:
			return FTLARETURN(FTLARETURN::RETURNCODE_ERROR);
		case 0:
			break;
		case 1:
			continue;
		}

		if (true == isEOF())
			return FTLARETURN(FTLARETURN::RETURNCODE_SUCCESS,
				CFTToken(CFTToken::EOF_, "EOF", GetCurLine(), GetCurCol()));

		char ch = ' ';
		if (!ViewByte(ch))
			return FTLARETURN(FTLARETURN::RETURNCODE_ERROR);

		if ('\"' == ch)
			return StringAnaysisV2();
		if (true == isAlpha(ch))
			return SymbolAnaysisV2();
		if (true == isNumeric(ch))
			return NumberAnaysisV2();

		if (!IsDBCSLeadByte(ch))
		{
			switch (ch)
			{
			case '{':
				ReadByte(ch);
				return FTLARETURN(FTLARETURN::RETURNCODE_SUCCESS,
					CFTToken(CFTToken::LEFT_BRACE, "{", GetCurLine(), GetCurCol()));
			case '}':
				ReadByte(ch);
				return FTLARETURN(FTLARETURN::RETURNCODE_SUCCESS,
					CFTToken(CFTToken::RIGHT_BRACE, "}", GetCurLine(), GetCurCol()));
			case ',':
				ReadByte(ch);
				return FTLARETURN(FTLARETURN::RETURNCODE_SUCCESS,
					CFTToken(CFTToken::COMMA, ",", GetCurLine(), GetCurCol()));
			}
		}
		return FTLARETURN(FTLARETURN::RETURNCODE_ERROR);
	}
	return FTLARETURN(FTLARETURN::RETURNCODE_ERROR);
}
