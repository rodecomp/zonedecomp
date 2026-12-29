// CCashItemShopScript (CashItemShopScript.cpp): see CashItemShopScript.h.
#include "CashItemShopScript.h"
#include "FTLexicalAnaysis.h"
#include "ITPMgr.h"
#include "Path.h"
#include <algorithm>
#include <stdio.h>
#include <string.h>
#include <windows.h>

extern CPathData g_pathData;

CCashItemShopScript* CCashItemShopScript::m_cpSelf = NULL;

// OFFSET: 0x006A12DA
// FUNCTION: fn_16983
CCashItemShopScript::CCashItemShopScript()
{
}

// OFFSET: 0x006A13E8
// FUNCTION: fn_16987
CCashItemShopScript::~CCashItemShopScript()
{
}

// OFFSET: 0x006A1824
// FUNCTION: fn_16991
CCashItemShopScript* CCashItemShopScript::GetObj()
{
	if (m_cpSelf == NULL)
		m_cpSelf = new CCashItemShopScript;
	return m_cpSelf;
}

// OFFSET: 0x006A1456
// FUNCTION: fn_16989
CCashItemShopScript::ANAYSISRET CCashItemShopScript::Anaysis(std::string in_strFileName, int in_nVersion)
{
	CFTLexicalAnaysis lex(in_strFileName);
	if (!lex.isOK())
		return ANAYSISRET(ANAYSISRET::CODE_ERROR_LEXICALANALYSIS_INITIALIZE);

	CFTToken token;
	if (!lex.GetToken(token))
		return ANAYSISRET(ANAYSISRET::CODE_ERROR_GET_TOKEN, token);
	if (token.GetType() != CFTToken::NUMBER)
		return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);
	if (token.GetINT() != in_nVersion)
		return ANAYSISRET(ANAYSISRET::CODE_ERROR_VERSION_MISMATCH, token);

	while (true)
	{
		if (!lex.GetToken(token))
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_GET_TOKEN, token);
		if (token.GetType() == CFTToken::EOF_)
			return ANAYSISRET(ANAYSISRET::CODE_SUCCESS, token);
		if (token.GetType() != CFTToken::STRING)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);

		std::string shopName = token.GetSTRING();
		if (!lex.GetToken(token))
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_GET_TOKEN, token);

		const int ITID = g_itpMgr.GetITID(token.GetSTRING().c_str());
		if (0 == ITID)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_UNKNOWN_ITEMID, token);

		if (!lex.GetToken(token))
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_GET_TOKEN, token);
		if (token.GetType() != CFTToken::NUMBER)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);

		const int price = token.GetINT();
		std::map<std::string, std::vector<CProduct> >::iterator it = m_mapStand.find(shopName);
		if (it == m_mapStand.end())
		{
			std::vector<CProduct> products;
			products.push_back(CProduct(ITID, price));
			std::pair<std::map<std::string, std::vector<CProduct> >::iterator, bool> ret = m_mapStand.insert(std::make_pair(shopName, products));
			if (!ret.second)
				return ANAYSISRET(ANAYSISRET::CODE_ERROR_INSERT_STAND, token);
		}
		else
		{
			it->second.push_back(CProduct(ITID, price));
		}
	}
}

// OFFSET: 0x006A18A6
// FUNCTION: fn_16993
bool CCashItemShopScript::Init()
{
	ANAYSISRET ret = this->Anaysis(g_pathData.SetFileName("CashItemShopScript.txt"), 20060921);
	if (ret.Code != ANAYSISRET::CODE_SUCCESS)
	{
		char szMessage[260] = "unknown syntex error";
		switch (ret.Code)
		{
		case ANAYSISRET::CODE_ERROR:
			_snprintf(szMessage, sizeof(szMessage), "error found\n \"%s\"(Line:%d,Col:%d)",
				ret.Token.GetSTRING().c_str(), ret.Token.GetLine(), ret.Token.GetCol());
			break;
		case ANAYSISRET::CODE_ERROR_SYNTAX:
			_snprintf(szMessage, sizeof(szMessage), "syntax error\n \"%s\"(Line:%d,Col:%d)",
				ret.Token.GetSTRING().c_str(), ret.Token.GetLine(), ret.Token.GetCol());
			break;
		case ANAYSISRET::CODE_ERROR_LEXICALANALYSIS_INITIALIZE:
			_snprintf(szMessage, sizeof(szMessage), "lexical anaysis initialize error");
			break;
		case ANAYSISRET::CODE_ERROR_GET_TOKEN:
			_snprintf(szMessage, sizeof(szMessage), "can't get token\n \"%s\"(Line:%d,Col:%d)",
				ret.Token.GetSTRING().c_str(), ret.Token.GetLine(), ret.Token.GetCol());
			break;
		case ANAYSISRET::CODE_ERROR_UNKNOWN_ITEMID:
			_snprintf(szMessage, sizeof(szMessage), "unknown item id\n \"%s\"(Line:%d,Col:%d)",
				ret.Token.GetSTRING().c_str(), ret.Token.GetLine(), ret.Token.GetCol());
			break;
		case ANAYSISRET::CODE_ERROR_VERSION_MISMATCH:
			_snprintf(szMessage, sizeof(szMessage), "version mismatch\n \"%s\"(Line:%d,Col:%d)",
				ret.Token.GetSTRING().c_str(), ret.Token.GetLine(), ret.Token.GetCol());
			break;
		case ANAYSISRET::CODE_ERROR_INSERT_STAND:
			_snprintf(szMessage, sizeof(szMessage), "error insert stand\n \"%s\"(Line:%d,Col:%d)",
				ret.Token.GetSTRING().c_str(), ret.Token.GetLine(), ret.Token.GetCol());
			break;
		case ANAYSISRET::CODE_ERROR_INSERT_ITEMSTANDSHOP:
			_snprintf(szMessage, sizeof(szMessage), "error insert itemstandshop\n \"%s\"(Line:%d,Col:%d)",
				ret.Token.GetSTRING().c_str(), ret.Token.GetLine(), ret.Token.GetCol());
			break;
		default:
			_snprintf(szMessage, sizeof(szMessage), "unknown error found\n \"%s\"(Line:%d,Col:%d)",
				ret.Token.GetSTRING().c_str(), ret.Token.GetLine(), ret.Token.GetCol());
			break;
		}
		MessageBoxA(NULL, szMessage, "CashItemShopScript.txt", MB_OK);
		return false;
	}
	return true;
}

// OFFSET: 0x006A1863
// FUNCTION: fn_16992
std::vector<CCashItemShopScript::CProduct>* CCashItemShopScript::GetStandMapPtr(std::string in_ShopName)
{
	std::map<std::string, std::vector<CProduct> >::iterator it = m_mapStand.find(in_ShopName);
	if (it == m_mapStand.end())
		return NULL;
	return &it->second;
}

namespace
{
	struct ProductIs  // name ours
	{
		ProductIs(const ITEMID in_ITID) : ITID(in_ITID) {}
		bool operator()(const CCashItemShopScript::CProduct& in_Product) const { return in_Product.ITID == ITID; }
		const ITEMID ITID;
	};
}

// OFFSET: 0x006A17B3
// FUNCTION: fn_16990
int CCashItemShopScript::GetItemPrice(std::string in_ShopName, ITEMID in_ITID)
{
	std::map<std::string, std::vector<CProduct> >::iterator it = m_mapStand.find(in_ShopName);
	if (it == m_mapStand.end())
		return -1;
	if (it->second.size() < 1)
		return -1;
	std::vector<CProduct>::iterator p = std::find_if(it->second.begin(), it->second.end(), ProductIs(in_ITID));
	if (p == it->second.end())
		return -1;
	return p->price;
}
