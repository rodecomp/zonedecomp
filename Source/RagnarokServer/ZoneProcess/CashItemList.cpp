// CCashItemList (CashItemList.cpp): see CashItemList.h.
#include "CashItemList.h"
#include "FTLexicalAnaysis.h"
#include "ITPMgr.h"
#include "ITP.h"
#include "Path.h"
#include <stdio.h>
#include <string.h>
#include <windows.h>

extern CPathData g_pathData;

// OFFSET: 0x006A0B96
// FUNCTION: fn_16970
CCashItemList::CCashItemList()
{
}

// OFFSET: 0x006A0B9F
// FUNCTION: fn_16971
CCashItemList::~CCashItemList()
{
}

// OFFSET: 0x006A0BC8
// FUNCTION: fn_16973
CCashItemList::ANAYSISRET CCashItemList::Anaysis(std::string in_strFileName)
{
	CFTLexicalAnaysis lex(in_strFileName);
	if (!lex.isOK())
		return ANAYSISRET(ANAYSISRET::CODE_ERROR_LEXICALANALYSIS_INITIALIZE);

	CFTToken token;
	for (;;)
	{
		if (!lex.GetToken(token))
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_GET_TOKEN, token);
		if (token.GetType() == CFTToken::EOF_)
			return ANAYSISRET(ANAYSISRET::CODE_SUCCESS, token);
		if (token.GetType() != CFTToken::STRING)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);

		ITEMID ITID = g_itpMgr.GetITID(token.GetSTRING().c_str());
		if (0 == ITID)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_UNKNOWN_ITEMID, token);

		CITP* itp = g_itpMgr.GetITP(ITID);
		if (itp == NULL)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_UNKNOWN_ITEMID, token);
		itp->m_bCashItem = true;
	}
}

// OFFSET: 0x006A0D2C
// FUNCTION: fn_16974
bool CCashItemList::Load()
{
	ANAYSISRET ret = this->Anaysis(g_pathData.SetFileName("CashItemList.txt"));
	if (ret.Code != ANAYSISRET::CODE_SUCCESS)
	{
		char szMessage[260] = "unknown syntex error";
		switch (ret.Code)
		{
		case ANAYSISRET::CODE_ERROR:
			_snprintf(szMessage, sizeof(szMessage), "error found\n \"%s\"(Line:%d,Col:%d)",
				ret.Token.GetSTRING().c_str(), ret.Token.GetLine(), ret.Token.GetCol());
			break;
		case ANAYSISRET::CODE_ERROR_LEXICALANALYSIS_INITIALIZE:
			_snprintf(szMessage, sizeof(szMessage), "lexical anaysis initialize error");
			break;
		case ANAYSISRET::CODE_ERROR_SYNTAX:
			_snprintf(szMessage, sizeof(szMessage), "syntax error\n \"%s\"(Line:%d,Col:%d)",
				ret.Token.GetSTRING().c_str(), ret.Token.GetLine(), ret.Token.GetCol());
			break;
		case ANAYSISRET::CODE_ERROR_GET_TOKEN:
			_snprintf(szMessage, sizeof(szMessage), "can't get token\n \"%s\"(Line:%d,Col:%d)",
				ret.Token.GetSTRING().c_str(), ret.Token.GetLine(), ret.Token.GetCol());
			break;
		case ANAYSISRET::CODE_ERROR_UNKNOWN_ITEMID:
			_snprintf(szMessage, sizeof(szMessage), "unknown item id\n \"%s\"(Line:%d,Col:%d)",
				ret.Token.GetSTRING().c_str(), ret.Token.GetLine(), ret.Token.GetCol());
			break;
		default:
			_snprintf(szMessage, sizeof(szMessage), "unknown error found\n \"%s\"(Line:%d,Col:%d)",
				ret.Token.GetSTRING().c_str(), ret.Token.GetLine(), ret.Token.GetCol());
			break;
		}
		MessageBoxA(NULL, szMessage, "CashItemList.txt", MB_OK);
		return false;
	}
	return true;
}
