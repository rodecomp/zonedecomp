// CCreatePackageScript (CreatePackageScript.cpp): see CreatePackageScript.h.
#include "AegisChanges.h"
#include "CreatePackageScript.h"
#include "FTLexicalAnaysis.h"
#include "CheckUseItemList.h"
#include "ITPMgr.h"
#include "NeoPackageItem.h"
#include "Path.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

extern CPathData g_pathData;

CCreatePackageScript* CCreatePackageScript::m_cpSelf = NULL;

// OFFSET: 0x00439E60
// FUNCTION: fn_01816
CCreatePackageScript::CCreatePackageScript() : m_bOK(true)
{
}

// OFFSET: 0x0043A138
// FUNCTION: fn_01827
CCreatePackageScript::~CCreatePackageScript()
{
}

// OFFSET: 0x0043B890
// FUNCTION: fn_01851
bool CCreatePackageScript::isOK() const
{
	return m_bOK;
}

// OFFSET: 0x0043B309
// FUNCTION: fn_01838
bool CCreatePackageScript::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CCreatePackageScript;
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->isOK())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x0043B37A
// FUNCTION: fn_01839
void CCreatePackageScript::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0043B392
// FUNCTION: fn_01840
bool CCreatePackageScript::Init()
{
	ANAYSISRET ret = this->Anaysis(g_pathData.SetFileName("CreatePackage.txt"));
	if (ret.Code != ANAYSISRET::CODE_SUCCESS)
	{
		char szMessage[260] = "unknown syntex error";
		switch (ret.Code)
		{
		case ANAYSISRET::CODE_ERROR_LEXICALANALYSIS_INITIALIZE:
			_snprintf(szMessage, sizeof(szMessage), "lexical anaysis initialize error");
			break;
		case ANAYSISRET::CODE_ERROR:
			_snprintf(szMessage, sizeof(szMessage), "error found\n \"%s\"(Line:%d,Col:%d)",
				ret.Token.GetSTRING().c_str(), ret.Token.GetLine(), ret.Token.GetCol());
			break;
		case ANAYSISRET::CODE_ERROR_GET_TOKEN:
			_snprintf(szMessage, sizeof(szMessage), "can't get token\n \"%s\"(Line:%d,Col:%d)",
				ret.Token.GetSTRING().c_str(), ret.Token.GetLine(), ret.Token.GetCol());
			break;
		case ANAYSISRET::CODE_ERROR_SYNTAX:
			_snprintf(szMessage, sizeof(szMessage), "syntax error\n \"%s\"(Line:%d,Col:%d)",
				ret.Token.GetSTRING().c_str(), ret.Token.GetLine(), ret.Token.GetCol());
			break;
		case ANAYSISRET::CODE_ERROR_INSERT_PACKAGE:
			_snprintf(szMessage, sizeof(szMessage), "insert package error");
			break;
		case ANAYSISRET::CODE_ERROR_INSERT_ITEM:
			_snprintf(szMessage, sizeof(szMessage), "insert box error");
			break;
		case ANAYSISRET::CODE_ERROR_UNKNOWN_ITEMID:
			_snprintf(szMessage, sizeof(szMessage), "unknown item id\n \"%s\"(Line:%d,Col:%d)",
				ret.Token.GetSTRING().c_str(), ret.Token.GetLine(), ret.Token.GetCol());
			break;
		case ANAYSISRET::CODE_ERROR_FOPEN:
			return true; // base: a missing CreatePackage.txt is not an error (no message box)
		case ANAYSISRET::CODE_ERROR_EQUIP_COUNT:
			_snprintf(szMessage, sizeof(szMessage), "equip item must have count is one\n \"%s\"(Line:%d,Col:%d)",
				ret.Token.GetSTRING().c_str(), ret.Token.GetLine(), ret.Token.GetCol());
			break;
		}
		MessageBoxA(NULL, szMessage, "CreatePackage.txt", MB_OK);
		return false;
	}
	return true;
}

// how many of an item a box line gives

// OFFSET: 0x0043A270
// FUNCTION: fn_01833
CCreatePackageScript::ANAYSISRET CCreatePackageScript::Anaysis(std::string in_strFileName)
{
	FILE* fp = fopen(in_strFileName.c_str(), "r");
	if (fp == NULL)
		return ANAYSISRET(ANAYSISRET::CODE_ERROR_FOPEN);
	fclose(fp);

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
		if (token.GetType() != CFTToken::SYMBOL)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);
		if (!(token.GetSTRING() == "PACKAGE"))
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);

		if (!lex.GetToken(token))
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_GET_TOKEN, token);
		if (token.GetType() != CFTToken::STRING)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);

		int ITID = g_itpMgr.GetITID(token.GetSTRING().c_str());
		if (0 == ITID)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_UNKNOWN_ITEMID, token);

		ANAYSISRET ret = this->Anaysis_Package(ITID, lex);
		if (ret.Code != ANAYSISRET::CODE_SUCCESS)
			return ret;
		CCheckUseItemList::GetObj()->AddItemID_Create(ITID);
	}
}

// OFFSET: 0x00439F77
// FUNCTION: fn_01820
__declspec(noinline) CCreatePackageScript::IPBox::IPBox()
{
	m_mode = MODE_NONE;
	m_items.clear();
	m_rate = 1;
}

// OFFSET: 0x0043AE30
// FUNCTION: fn_01836
CCreatePackageScript::ANAYSISRET CCreatePackageScript::Anaysis_Package(const int in_ITID, CFTLexicalAnaysis& in_lex)
{
	CFTToken token;
	IPPackage package;

	if (!in_lex.GetToken(token))
		return ANAYSISRET(ANAYSISRET::CODE_ERROR_GET_TOKEN, token);
	if (token.GetType() != CFTToken::LEFT_BRACE)
		return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);

	for (;;)
	{
		if (!in_lex.GetToken(token))
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_GET_TOKEN, token);

		if (token.GetType() == CFTToken::RIGHT_BRACE)
			break;
		if (token.GetType() != CFTToken::SYMBOL)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);

		if (token.GetSTRING() == "MUST")
		{
			ANAYSISRET ret = this->Anaysis_Box_Must(package, in_lex);
			if (ret.Code != ANAYSISRET::CODE_SUCCESS)
				return ret;
			continue;
		}
		else if (token.GetSTRING() == "RANDOM")
		{
			ANAYSISRET ret = this->Anaysis_Box_Random(package, in_lex);
			if (ret.Code != ANAYSISRET::CODE_SUCCESS)
				return ret;
			continue;
		}
	}

	if (package.GetBoxCount() <= 0)
		return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);
	std::pair<std::map<int, IPPackage>::iterator, bool> ret = m_mapPackage.insert(std::make_pair(in_ITID, package));
	if (!ret.second)
		ANAYSISRET(ANAYSISRET::CODE_ERROR_INSERT_PACKAGE, token); // base: built and dropped, no return
	return ANAYSISRET(ANAYSISRET::CODE_SUCCESS); // base: no token copy
}

// OFFSET: 0x0043A50A
// FUNCTION: fn_01834
CCreatePackageScript::ANAYSISRET CCreatePackageScript::Anaysis_Box_Must(IPPackage& in_Package, CFTLexicalAnaysis& in_lex)
{
	IPBox box;
	CFTToken token;
	box.m_mode = MODE_MUST;

	if (!in_lex.GetToken(token))
		return ANAYSISRET(ANAYSISRET::CODE_ERROR_GET_TOKEN, token);
	if (token.GetType() != CFTToken::LEFT_BRACE)
		return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);

	IPBox::Item item;
	for (;;)
	{
		if (!in_lex.GetToken(token))
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_GET_TOKEN, token);
		if (token.GetType() == CFTToken::RIGHT_BRACE)
			break;
		if (token.GetType() != CFTToken::STRING)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);

		item.ITID = (ITEMID)g_itpMgr.GetITID(token.GetSTRING().c_str());
		if (0 == item.ITID)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_UNKNOWN_ITEMID, token);

		if (!in_lex.GetToken(token))
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_GET_TOKEN, token);
		if (token.GetType() != CFTToken::COMMA)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);

		if (!in_lex.GetToken(token))
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_GET_TOKEN, token);
		if (token.GetType() != CFTToken::NUMBER)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);
		item.Cnt = token.GetINT();

		if (g_itpMgr.GetInventoryItemType((ITEMID)item.ITID) == 3 && item.Cnt != 1)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_EQUIP_COUNT, token);

		if (!in_lex.GetToken(token))
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_GET_TOKEN, token);
		if (token.GetType() != CFTToken::COMMA)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);

		if (!in_lex.GetToken(token))
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_GET_TOKEN, token);
		if (token.GetType() != CFTToken::NUMBER)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);
		item.HireHour = token.GetINT();

		if (in_lex.ViewToken(token) == true && token.GetType() == CFTToken::COMMA)
		{
			in_lex.GetToken(token);
			if (!in_lex.GetToken(token))
				return ANAYSISRET(ANAYSISRET::CODE_ERROR_GET_TOKEN, token);
			if (token.GetType() != CFTToken::NUMBER)
				return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);
			item.bBroadcasting = token.GetBOOL();
		}

		if (!box.Insert(item))
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_INSERT_ITEM);  // base: no token copy
		item.Reset();
	}

	if (box.GetItemCount() <= 0)
		return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);
	if (!in_Package.Insert(box))
		return ANAYSISRET(ANAYSISRET::CODE_ERROR_INSERT_PACKAGE, token);
	return ANAYSISRET(ANAYSISRET::CODE_SUCCESS); // base: no token copy
}

// OFFSET: 0x0043A9B0
// FUNCTION: fn_01835
CCreatePackageScript::ANAYSISRET CCreatePackageScript::Anaysis_Box_Random(IPPackage& in_Package, CFTLexicalAnaysis& in_lex)
{
	CFTToken token;
	IPBox box;
	box.m_mode = MODE_RANDOM;

	if (!in_lex.GetToken(token))
		return ANAYSISRET(ANAYSISRET::CODE_ERROR_GET_TOKEN, token);
	if (token.GetType() != CFTToken::LEFT_BRACE)
		return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);

	IPBox::Item item;
	for (;;)
	{
		if (!in_lex.GetToken(token))
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_GET_TOKEN, token);
		if (token.GetType() == CFTToken::RIGHT_BRACE)
			break;
		if (token.GetType() != CFTToken::NUMBER)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);
		item.Gift_Number = token.GetINT();

		if (!in_lex.GetToken(token))
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_GET_TOKEN, token);
		if (token.GetType() != CFTToken::COMMA)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);

		if (!in_lex.GetToken(token))
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_GET_TOKEN, token);
		if (token.GetType() != CFTToken::STRING)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);

		item.ITID = (ITEMID)g_itpMgr.GetITID(token.GetSTRING().c_str());
		if (0 == item.ITID)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_UNKNOWN_ITEMID, token);

		if (!in_lex.GetToken(token))
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_GET_TOKEN, token);
		if (token.GetType() != CFTToken::COMMA)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);

		if (!in_lex.GetToken(token))
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_GET_TOKEN, token);
		if (token.GetType() != CFTToken::NUMBER)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);
		item.Cnt = token.GetINT();

		if (g_itpMgr.GetInventoryItemType((ITEMID)item.ITID) == 3 && item.Cnt != 1)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_EQUIP_COUNT, token);

		if (!in_lex.GetToken(token))
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_GET_TOKEN, token);
		if (token.GetType() != CFTToken::COMMA)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);

		if (!in_lex.GetToken(token))
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_GET_TOKEN, token);
		if (token.GetType() != CFTToken::NUMBER)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);
		item.HireHour = token.GetINT();

		if (in_lex.ViewToken(token) == true && token.GetType() == CFTToken::COMMA)
		{
			in_lex.GetToken(token);
			if (!in_lex.GetToken(token))
				return ANAYSISRET(ANAYSISRET::CODE_ERROR_GET_TOKEN, token);
			if (token.GetType() != CFTToken::NUMBER)
				return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);
			item.bBroadcasting = token.GetBOOL();
		}

		if (!box.Insert(item))
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_INSERT_ITEM);  // base: no token copy
		item.Reset();
	}

	if (box.GetItemCount() <= 0)
		return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);
	if (!in_Package.Insert(box))
		return ANAYSISRET(ANAYSISRET::CODE_ERROR_INSERT_PACKAGE, token);
	return ANAYSISRET(ANAYSISRET::CODE_SUCCESS); // base: no token copy
}

// OFFSET: 0x0043B148
// FUNCTION: fn_01837
bool CCreatePackageScript::Convert_NeoPakcageItem()
{
	char buf[10] = {0};
	for (std::map<int, IPPackage>::iterator pit = m_mapPackage.begin(); pit != m_mapPackage.end(); ++pit)
	{
		int i = 1;
		for (std::vector<IPBox>::iterator bit = pit->second.m_boxes.begin(); bit != pit->second.m_boxes.end(); ++i, ++bit)
		{
			for (std::vector<IPBox::Item>::iterator iit = bit->m_items.begin(); iit != bit->m_items.end(); ++iit)
			{
				NEO_PACKAGEITEM::InItem item;
				item.bBroadcasting = iit->bBroadcasting;
				item.ITID = iit->ITID;
				item.Cnt = iit->Cnt;
				item.HireHour = iit->HireHour;
				// base: InItem.Rndrate takes the box line's number (Item+0x14, Gift_Number here). InItem.Gift_Number is not set here (InsertItem's table clears it).
				item.Rndrate = iit->Gift_Number;
				item.bGUID = false; // base: constant false, Item.bGUID is not read

				if (bit->m_mode == MODE_RANDOM)
				{
					memset(buf, 0, 10);
					_itoa(i, buf, 10);
					std::string name = std::string("random") + std::string(buf);
					if (!NEO_PACKAGEITEM::CActualNeoPackageItem::GetObj()->ConvertLua_AddPackageItem(pit->first, &item, name))
						return false;
				}
				else
				{
					if (!NEO_PACKAGEITEM::CActualNeoPackageItem::GetObj()->ConvertLua_AddPackageItem(pit->first, &item, "must"))
						return false;
				}
			}
		}
	}
	return true;
}
