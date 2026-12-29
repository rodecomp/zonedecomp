// CCashItemShopScript (CashItemShopScript.cpp, base build PDB): the cash shops' products and prices, by shop name.
// A singleton (GetObj); CashItemShopScript.txt is read by Init. Members as the base build's PDB declares them.
#pragma once
#include "AegisBuilds.h"
#include "FTToken.h"
#include <map>
#include <string>
#include <vector>

class CCashItemShopScript
{
public:
	class CProduct  // 8 bytes
	{
	public:
		CProduct() {}
		CProduct(const ITEMID in_ITID, const int in_Price) : ITID(in_ITID), price(in_Price) {}
		~CProduct() {}

		ITEMID ITID;
		int price;
	};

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
			CODE_ERROR_VERSION_MISMATCH = 7,
			CODE_ERROR_INSERT_STAND = 8,
			CODE_ERROR_INSERT_ITEMSTANDSHOP = 9,
		};

		ANAYSISRET(enumCode in_Code) : Code(in_Code) {}
		// FOLDED: fn_01815
		ANAYSISRET(enumCode in_Code, const CFTToken& in_Token) : Code(in_Code) { Token = in_Token; }

		CFTToken Token;
		enumCode Code;
	};
private:
	ANAYSISRET Anaysis(std::string in_strFileName, int in_nVersion);
public:
	static CCashItemShopScript* GetObj();
	std::vector<CProduct>* GetStandMapPtr(std::string in_ShopName);
	int GetItemPrice(std::string in_ShopName, ITEMID in_ITID);
	bool Init();
private:
	CCashItemShopScript();
	virtual ~CCashItemShopScript();

	static CCashItemShopScript* m_cpSelf;
	std::map<std::string, std::vector<CProduct> > m_mapStand;
};
