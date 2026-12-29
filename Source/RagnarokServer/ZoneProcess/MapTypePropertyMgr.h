// CMapTypePropertyMgr (MapTypePropertyMgr.cpp, base build PDB): the map types' properties (MapTypeProperty.txt:
// MAPTYPE n { ADD_BLOCK_SKILL(...); ADD_PROPERTY(NAME, TRUE); ... } blocks). CMapRes and CMapResMgr ask it for the
// property of a map's type; a type it doesn't know gets the empty property made with type -1.
#pragma once
#include "AegisBuilds.h"
#include <map>
#include <string>

#include "MapTypeProperty.h"
#include "N2System/FTA_Formated_Text_Analyzer/N2FTALexicalAnalyzer.h"

class CMapTypePropertyMgr
{
	bool Create();
	bool GetFTAToken(N2FTALexicalAnalyzer& in_Lex, N2FTALexicalAnalyzer::FTARet& in_Ret, N2FTAToken::enumTYPE in_Type);
	bool PeekFTAToken(N2FTALexicalAnalyzer& in_Lex, N2FTALexicalAnalyzer::FTARet& in_Ret, N2FTAToken::enumTYPE in_Type);
	bool Anaysis(std::string in_FileName);
	bool Anaysis_ADD_BLOCK_SKILL(N2FTALexicalAnalyzer& in_Lex, CMapTypeProperty& in_Property, N2FTALexicalAnalyzer::FTARet& in_Ret);
	bool Anaysis_ADD_BLOCK_ITEM(N2FTALexicalAnalyzer& in_Lex, CMapTypeProperty& in_Property, N2FTALexicalAnalyzer::FTARet& in_Ret);
	bool Anaysis_ADD_PROPERTY(N2FTALexicalAnalyzer& in_Lex, CMapTypeProperty& in_Property, N2FTALexicalAnalyzer::FTARet& in_Ret);
	bool Anaysis_ADD_PROPERTY_VALUE(N2FTALexicalAnalyzer& in_Lex, CMapTypeProperty& in_Property, N2FTALexicalAnalyzer::FTARet& in_Ret);
	bool Anaysis_ADJUST_TRAP_DURATION(N2FTALexicalAnalyzer& in_Lex, CMapTypeProperty& in_Property, N2FTALexicalAnalyzer::FTARet& in_Ret);
	bool Anaysis_ADJUST_SKILL_DAMAGE(N2FTALexicalAnalyzer& in_Lex, CMapTypeProperty& in_Property, N2FTALexicalAnalyzer::FTARet& in_Ret);
	bool Anaysis_ADD_BLOCK_EQUIPITEM(N2FTALexicalAnalyzer& in_Lex, CMapTypeProperty& in_Property, N2FTALexicalAnalyzer::FTARet& in_Ret);
	bool Anaysis_ADD_BLOCK_BUFF(N2FTALexicalAnalyzer& in_Lex, CMapTypeProperty& in_Property, N2FTALexicalAnalyzer::FTARet& in_Ret);
	bool Anaysis_ADD_INEFFECTIVE_EQUIPITEM(N2FTALexicalAnalyzer& in_Lex, CMapTypeProperty& in_Property, N2FTALexicalAnalyzer::FTARet& in_Ret);
	void ErrorMessageBox(std::string in_Title, const char* in_Format, ...);
	std::string GetTokenInfoStr(N2FTAToken& in_Token, N2FTAFile& in_File);
	int GetSKID(std::string in_Name);
public:
	CMapTypeProperty& GetProperty(const int in_mapType);
	static bool CreateInstance();
	static void DestroyInstance();
	static CMapTypePropertyMgr* GetObj() { return m_cpSelf; }
private:
	CMapTypePropertyMgr();
	virtual ~CMapTypePropertyMgr();

	bool m_bOK;  // +4
	std::map<int, CMapTypeProperty> m_Container;  // +8
	CMapTypeProperty m_NullProperty;  // +0x18

	static const std::string m_MapTypePropertyFileName;
	static CMapTypePropertyMgr* m_cpSelf;
};
