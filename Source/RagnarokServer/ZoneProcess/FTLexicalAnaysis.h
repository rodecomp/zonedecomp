// CFTLexicalAnaysis: the formatted text analyzer's lexer (FTLexicalAnaysis.cpp, base build PDB): reads a file
// (CFTFile) into tokens (CFTToken). Declarations as the base build's PDB has them; parameter names are ours.
#pragma once
#include "FTFile.h"
#include "FTToken.h"
#include <vector>

class CFTLexicalAnaysis : public CFTFile
{
public:
	class FTLARETURN
	{
	public:
		enum enumReturnCode
		{
			RETURNCODE_SUCCESS = 0,
			RETURNCODE_ERROR = 1,
		};

		FTLARETURN(enumReturnCode in_Code);
		FTLARETURN(enumReturnCode in_Code, CFTToken in_Token);

		enumReturnCode m_Code;
		CFTToken m_Token;
	};
private:
	bool isNumeric(const char in_ch);
	bool isDelimiter(const char in_ch);
	int isLetter(const char in_ch);
	bool isAlpha(const char in_ch);
	bool Init();
	FTLARETURN StringAnaysisV2();
	FTLARETURN SymbolAnaysisV2();
	FTLARETURN NumberAnaysisV2();
	FTLARETURN Anaysis();
	int RemoveComment();
	int RemoveGarbage();
public:
	bool isOK() const;
	bool GetToken(CFTToken& out_Token);
	bool ViewToken(CFTToken& out_Token);
	CFTLexicalAnaysis(std::string in_strFileName);
	virtual ~CFTLexicalAnaysis();
private:

	bool m_bOK;
	std::vector<CFTToken> m_TokenList;
	std::vector<CFTToken>::iterator m_CurReadyTokenItor;
};
