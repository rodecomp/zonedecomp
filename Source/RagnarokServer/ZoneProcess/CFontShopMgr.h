// CFontShopMgr (CFontShopMgr.cpp, base build PDB): the font items (FontShop.txt: font, name, item, item name per line).
// A character wears a font while it keeps the item; Change toggles it, Expire takes it off when the item is gone.
#pragma once
#include <map>
#include <string>

#include "N2System/FTA_Formated_Text_Analyzer/N2FTALexicalAnalyzer.h"

class CPC;

class CFontShopMgr
{
	void ErrorMessageBox(const char* in_Format, ...);
	std::string GetTokenInfoStr(N2FTAToken& in_Token, N2FTAFile& in_File);
	bool GetFTAToken(N2FTALexicalAnalyzer& in_Lex, N2FTALexicalAnalyzer::FTARet& in_Ret, N2FTAToken::enumTYPE in_Type);
	bool PeekFTAToken(N2FTALexicalAnalyzer& in_Lex, N2FTALexicalAnalyzer::FTARet& in_Ret, N2FTAToken::enumTYPE in_Type);
	bool Anaysis(std::string in_FileName);
	bool Create();
public:
	bool Change(CPC* in_cpPlayer, int in_Item);
	void Expire(CPC* in_cpPlayer, int in_Item);
	short GetValidFont(CPC* in_cpPlayer, short in_Font);
	static bool CreateInstance();
	static void DestroyInstance();
	static CFontShopMgr* GetObj() { return m_cpSelf; }
private:
	CFontShopMgr();
	virtual ~CFontShopMgr();

	bool m_bOK;  // +4
	std::map<int, int> m_FontListMap;  // +8
	std::map<int, int> m_Font2ITIDMap;  // +0x18

	static CFontShopMgr* m_cpSelf;
};
