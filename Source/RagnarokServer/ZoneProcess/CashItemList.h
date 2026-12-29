// CCashItemList: the cash shop's item list (CashItemList.cpp, base build PDB): CashItemList.txt names the items,
// one string token each, that CITPMgr marks as cash items. Members as the base build's PDB declares them.
#pragma once
#include "FTToken.h"
#include <string>

class CCashItemList
{
public:
	class ANAYSISRET
	{
	public:
		enum enumCode
		{
			CODE_SUCCESS = 0,
			CODE_ERROR = 1,
			CODE_ERROR_LEXICALANALYSIS_INITIALIZE = 2,
			CODE_ERROR_GET_TOKEN = 3,
			CODE_ERROR_SYNTAX = 4,
			CODE_ERROR_UNKNOWN = 5,
			CODE_ERROR_UNKNOWN_ITEMID = 6,
		};

		ANAYSISRET(enumCode in_Code) : Code(in_Code) {}
		// FOLDED: fn_01815
		ANAYSISRET(enumCode in_Code, const CFTToken& in_Token) : Code(in_Code) { Token = in_Token; }

		CFTToken Token;
		enumCode Code;
	};
private:
	ANAYSISRET Anaysis(std::string in_strFileName);
public:
	bool Load();
	CCashItemList();
	virtual ~CCashItemList();
};
