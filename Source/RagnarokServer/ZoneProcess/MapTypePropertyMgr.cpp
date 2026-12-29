#include "MapTypePropertyMgr.h"
#include "ITPMgr.h"
#include "SkillTypeInfoMgr.h"
#include "EStateTypeInfoMgr.h"
#include <new>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>

extern CITPMgr g_itpMgr;

const std::string CMapTypePropertyMgr::m_MapTypePropertyFileName = "MapTypeProperty.txt";
CMapTypePropertyMgr* CMapTypePropertyMgr::m_cpSelf = NULL;

namespace
{
	typedef N2FTALexicalAnalyzer::FTARet FTARet;

	// The base build keeps only a stub here: every name/version matches.
	// 0x614fc1: a SIEGETIME_VERSION of 15 (2013's; ASB6's kinds are 1 to 3) stops the start
	std::pair<bool, std::string> IsMatchNameAndVersion(std::string in_Name, int in_Value)
	{
		if (in_Name == "SIEGETIME_VERSION" && in_Value == 15)
			return std::make_pair(false, "Check zone/MapTypeProperty.txt -> SIEGETIME_VERSION");
		return std::make_pair(true, "");
	}
}

// OFFSET: 0x0069E5CF
// FUNCTION: fn_16921
CMapTypePropertyMgr::CMapTypePropertyMgr() : m_NullProperty(-1)
{
	m_bOK = false;
	if (Create())
		m_bOK = true;
}

// OFFSET: 0x0069E82F
// FUNCTION: fn_16929
CMapTypePropertyMgr::~CMapTypePropertyMgr()
{
}

// OFFSET: 0x006A03A2
// FUNCTION: fn_16948
bool CMapTypePropertyMgr::Create()
{
	if (Anaysis(m_MapTypePropertyFileName))
		return true;
	return false;
}

// OFFSET: 0x006A03E4
// FUNCTION: fn_16949
bool CMapTypePropertyMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CMapTypePropertyMgr();
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x006A0451
// FUNCTION: fn_16950
void CMapTypePropertyMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x006A054C
// FUNCTION: fn_16953
CMapTypeProperty& CMapTypePropertyMgr::GetProperty(const int in_mapType)
{
	std::map<int, CMapTypeProperty>::iterator it = m_Container.find(in_mapType);
	if (it == m_Container.end())
		return m_NullProperty;
	return it->second;
}

// OFFSET: 0x006A0469
// FUNCTION: fn_16951
void CMapTypePropertyMgr::ErrorMessageBox(std::string in_Title, const char* in_Format, ...)
{
	char buffer[0x800 + 1] = { 0 };
	va_list args;
	va_start(args, in_Format);
	_vsnprintf(buffer, 0x800, in_Format, args);
	va_end(args);
	MessageBoxA(NULL, buffer, in_Title.c_str(), 0);
}

// OFFSET: 0x006A0581
// FUNCTION: fn_16954
int CMapTypePropertyMgr::GetSKID(std::string in_Name)
{
	return g_skillTypeInfoMgr.GetSKID(in_Name.c_str());
}

// FOLDED: fn_16957
std::string CMapTypePropertyMgr::GetTokenInfoStr(N2FTAToken& in_Token, N2FTAFile& in_File)
{
	char buffer[0x800 + 1] = { 0 };
	_snprintf(buffer, 0x800, "file:%s(line:%d Col:%d)\n\n\n%3d:%s\n%3d:%s\n%3d:%s\n%3d:%s\n%3d:%s\n",
		in_Token.GetSourceFileName().c_str(), in_Token.GetSourceFileLine(), in_Token.GetSourceFileCol(),
		in_Token.GetSourceFileLine() - 2, in_File.GetLineStr(in_Token.GetSourceFileLine() - 2).c_str(),
		in_Token.GetSourceFileLine() - 1, in_File.GetLineStr(in_Token.GetSourceFileLine() - 1).c_str(),
		in_Token.GetSourceFileLine(), in_File.GetLineStr(in_Token.GetSourceFileLine()).c_str(),
		in_Token.GetSourceFileLine() + 1, in_File.GetLineStr(in_Token.GetSourceFileLine() + 1).c_str(),
		in_Token.GetSourceFileLine() + 2, in_File.GetLineStr(in_Token.GetSourceFileLine() + 2).c_str());
	return buffer;
}

// OFFSET: 0x006A04D8
// FUNCTION: fn_16952
bool CMapTypePropertyMgr::GetFTAToken(N2FTALexicalAnalyzer& in_Lex, FTARet& in_Ret, N2FTAToken::enumTYPE in_Type)
{
	in_Ret = in_Lex.GetToken();
	if (in_Ret.GetResult() != FTARet::RETURNCODE_SUCCESS)
		return false;
	if (in_Ret.GetToken().GetType() != in_Type)
		return false;
	return true;
}

// OFFSET: 0x006A0902
// FUNCTION: fn_16960
bool CMapTypePropertyMgr::PeekFTAToken(N2FTALexicalAnalyzer& in_Lex, FTARet& in_Ret, N2FTAToken::enumTYPE in_Type)
{
	in_Ret = in_Lex.ViewToken();
	if (in_Ret.GetResult() != FTARet::RETURNCODE_SUCCESS)
		return false;
	if (in_Ret.GetToken().GetType() != in_Type)
		return false;
	return true;
}

// OFFSET: 0x0069EB35
// FUNCTION: fn_16939
bool CMapTypePropertyMgr::Anaysis(std::string in_FileName)
{
	N2FTAFile file;
	if (!file.Load(in_FileName))
	{
		ErrorMessageBox(in_FileName, "Loading Error : %s", in_FileName.c_str());
		return false;
	}
	N2FTALexicalAnalyzer lex(file);
	if (!lex.isOK())
	{
		ErrorMessageBox(in_FileName, "Lexical Analyzer Initialize Error \n %s", in_FileName.c_str());
		return false;
	}
	FTARet ret;
	for (;;)
	{
		if (true == PeekFTAToken(lex, ret, N2FTAToken::TYPE_EOF))
			return true;
		if (!GetFTAToken(lex, ret, N2FTAToken::TYPE_SYMBOL))
			break;
		if (ret.GetToken().GetValue() != N2FTAVar(std::string("MAPTYPE")))
			break;
		if (!GetFTAToken(lex, ret, N2FTAToken::TYPE_NUMBER))
			break;
		int mapType = ret.GetToken().GetValue();
		if (!GetFTAToken(lex, ret, N2FTAToken::TYPE_LEFT_BRACE))
			break;
		std::pair<std::map<int, CMapTypeProperty>::iterator, bool> inserted
			= m_Container.insert(std::make_pair(mapType, CMapTypeProperty(mapType)));
		if (!inserted.second)
		{
			ErrorMessageBox(ret.GetSourceFileName(), "insert container error");
			return false;
		}
		CMapTypeProperty& property = inserted.first->second;
		bool ok = true;
		while (true != PeekFTAToken(lex, ret, N2FTAToken::TYPE_RIGHT_BRACE))
		{
			if (!GetFTAToken(lex, ret, N2FTAToken::TYPE_SYMBOL))
			{
				ok = false;
				break;
			}
			bool result;
			if (ret.GetToken().GetValue() == N2FTAVar(std::string("ADD_BLOCK_SKILL")))
				result = Anaysis_ADD_BLOCK_SKILL(lex, property, ret);
			else if (ret.GetToken().GetValue() == N2FTAVar(std::string("ADD_BLOCK_ITEM")))
				result = Anaysis_ADD_BLOCK_ITEM(lex, property, ret);
			else if (ret.GetToken().GetValue() == N2FTAVar(std::string("ADD_PROPERTY")))
				result = Anaysis_ADD_PROPERTY(lex, property, ret);
			else if (ret.GetToken().GetValue() == N2FTAVar(std::string("ADD_PROPERTY_VALUE")))
				result = Anaysis_ADD_PROPERTY_VALUE(lex, property, ret);
			else if (ret.GetToken().GetValue() == N2FTAVar(std::string("ADJUST_TRAP_DURATION")))
				result = Anaysis_ADJUST_TRAP_DURATION(lex, property, ret);
			else if (ret.GetToken().GetValue() == N2FTAVar(std::string("ADJUST_SKILL_DAMAGE")))
				result = Anaysis_ADJUST_SKILL_DAMAGE(lex, property, ret);
			else if (ret.GetToken().GetValue() == N2FTAVar(std::string("ADD_BLOCK_EQUIPITEM")))
				result = Anaysis_ADD_BLOCK_EQUIPITEM(lex, property, ret);
			else if (ret.GetToken().GetValue() == N2FTAVar(std::string("ADD_BLOCK_BUFF")))
				result = Anaysis_ADD_BLOCK_BUFF(lex, property, ret);
			else if (ret.GetToken().GetValue() == N2FTAVar(std::string("ADD_INEFFECTIVE_EQUIPITEM")))
				result = Anaysis_ADD_INEFFECTIVE_EQUIPITEM(lex, property, ret);
			else
			{
				ok = false;
				break;
			}
			if (!result)
			{
				ok = false;
				break;
			}
		}
		if (!ok)
			break;
		if (!GetFTAToken(lex, ret, N2FTAToken::TYPE_RIGHT_BRACE))
			break;
	}
	ErrorMessageBox(ret.GetSourceFileName(), "syntax error \n %s", GetTokenInfoStr(ret.GetToken(), file).c_str());
	return false;
}

// OFFSET: 0x0069FC7B
// FUNCTION: fn_16944
bool CMapTypePropertyMgr::Anaysis_ADD_PROPERTY(N2FTALexicalAnalyzer& in_Lex, CMapTypeProperty& in_Property, FTARet& in_Ret)
{
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_LEFT_PARENTHESIS))
		return false;
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_SYMBOL))
		return false;
	std::string name = in_Ret.GetToken().GetValue();
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_COMMA))
		return false;
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_SYMBOL))
		return false;
	bool enable;
	if (in_Ret.GetToken().GetValue() == N2FTAVar(std::string("TRUE")))
		enable = true;
	else if (in_Ret.GetToken().GetValue() == N2FTAVar(std::string("FALSE")))
		enable = false;
	else
		return false;
	if (!in_Property.AddProperty(name, enable))
		return false;
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_RIGHT_PARENTHESIS))
		return false;
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_SEMICOLON))
		return false;
	return true;
}

// OFFSET: 0x0069FEE4
// FUNCTION: fn_16945
bool CMapTypePropertyMgr::Anaysis_ADD_PROPERTY_VALUE(N2FTALexicalAnalyzer& in_Lex, CMapTypeProperty& in_Property, FTARet& in_Ret)
{
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_LEFT_PARENTHESIS))
		return false;
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_SYMBOL))
		return false;
	std::string name = in_Ret.GetToken().GetValue();
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_COMMA))
		return false;
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_NUMBER))
		return false;
	int value = in_Ret.GetToken().GetValue();
	std::pair<bool, std::string> match = IsMatchNameAndVersion(name, value);
	if (!match.first)
	{
		MessageBoxA(NULL, match.second.c_str(), "Error", 0);
		return false;
	}
	if (!in_Property.AddPropertyValue(name, value))
		return false;
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_RIGHT_PARENTHESIS))
		return false;
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_SEMICOLON))
		return false;
	return true;
}

// OFFSET: 0x0069F79E
// FUNCTION: fn_16942
bool CMapTypePropertyMgr::Anaysis_ADD_BLOCK_ITEM(N2FTALexicalAnalyzer& in_Lex, CMapTypeProperty& in_Property, FTARet& in_Ret)
{
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_LEFT_PARENTHESIS))
		return false;
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_STRING))
		return false;
	std::string name = in_Ret.GetToken().GetValue();
	int itid = g_itpMgr.GetITID(name.c_str());
	if (itid == 0)
		return false;
	if (!in_Property.AddBlockItem(itid))
		return false;
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_RIGHT_PARENTHESIS))
		return false;
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_SEMICOLON))
		return false;
	return true;
}

// OFFSET: 0x0069F6AF
// FUNCTION: fn_16941
bool CMapTypePropertyMgr::Anaysis_ADD_BLOCK_EQUIPITEM(N2FTALexicalAnalyzer& in_Lex, CMapTypeProperty& in_Property, FTARet& in_Ret)
{
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_LEFT_PARENTHESIS))
		return false;
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_STRING))
		return false;
	std::string name = in_Ret.GetToken().GetValue();
	int itid = g_itpMgr.GetITID(name.c_str());
	if (itid == 0)
		return false;
	if (!in_Property.AddBlockEquipItem(itid))
		return false;
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_RIGHT_PARENTHESIS))
		return false;
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_SEMICOLON))
		return false;
	return true;
}

// OFFSET: 0x0069F5BE
// FUNCTION: fn_16940
bool CMapTypePropertyMgr::Anaysis_ADD_BLOCK_BUFF(N2FTALexicalAnalyzer& in_Lex, CMapTypeProperty& in_Property, FTARet& in_Ret)
{
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_LEFT_PARENTHESIS))
		return false;
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_STRING))
		return false;
	std::string name = in_Ret.GetToken().GetValue();
	int buff = EStateTypeInfoMgr::GetObj()->GetEStateID(name.c_str());
	if (buff == -1)
		return false;
	if (!in_Property.AddBlockBuff(buff))
		return false;
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_RIGHT_PARENTHESIS))
		return false;
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_SEMICOLON))
		return false;
	return true;
}

// OFFSET: 0x0069EA4A
// FUNCTION: fn_16938
bool CMapTypePropertyMgr::Anaysis_ADD_INEFFECTIVE_EQUIPITEM(N2FTALexicalAnalyzer& in_Lex, CMapTypeProperty& in_Property, FTARet& in_Ret)
{
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_LEFT_PARENTHESIS))
		return false;
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_STRING))
		return false;
	std::string name = in_Ret.GetToken().GetValue();
	ITEMID itid = g_itpMgr.GetITID(name.c_str());
	if (0 == itid)
		return false;
	in_Property.AddIneffectiveEquipItem(itid);
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_RIGHT_PARENTHESIS))
		return false;
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_SEMICOLON))
		return false;
	return true;
}

// OFFSET: 0x006A022F
// FUNCTION: fn_16947
bool CMapTypePropertyMgr::Anaysis_ADJUST_TRAP_DURATION(N2FTALexicalAnalyzer& in_Lex, CMapTypeProperty& in_Property, FTARet& in_Ret)
{
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_LEFT_PARENTHESIS))
		return false;
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_SYMBOL))
		return false;
	int skid = GetSKID(in_Ret.GetToken().GetValue());
	if (skid == 0)
		return false;
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_COMMA))
		return false;
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_NUMBER))
		return false;
	int percent = in_Ret.GetToken().GetValue();
	if (!in_Property.AddTrapDurationPercent(skid, percent))
		return false;
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_RIGHT_PARENTHESIS))
		return false;
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_SEMICOLON))
		return false;
	return true;
}

// OFFSET: 0x006A00BC
// FUNCTION: fn_16946
bool CMapTypePropertyMgr::Anaysis_ADJUST_SKILL_DAMAGE(N2FTALexicalAnalyzer& in_Lex, CMapTypeProperty& in_Property, FTARet& in_Ret)
{
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_LEFT_PARENTHESIS))
		return false;
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_SYMBOL))
		return false;
	int skid = GetSKID(in_Ret.GetToken().GetValue());
	if (skid == 0)
		return false;
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_COMMA))
		return false;
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_NUMBER))
		return false;
	int percent = in_Ret.GetToken().GetValue();
	if (!in_Property.AddSkillDamagePercent(skid, percent))
		return false;
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_RIGHT_PARENTHESIS))
		return false;
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_SEMICOLON))
		return false;
	return true;
}

// OFFSET: 0x0069F88D
// FUNCTION: fn_16943
bool CMapTypePropertyMgr::Anaysis_ADD_BLOCK_SKILL(N2FTALexicalAnalyzer& in_Lex, CMapTypeProperty& in_Property, FTARet& in_Ret)
{
	if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_LEFT_PARENTHESIS))
		return false;
	{
		if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_SYMBOL))
			return false;
		int skid = GetSKID(in_Ret.GetToken().GetValue());
		if (skid == 0)
			return false;
		if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_COMMA))
			return false;
		CMapTypeProperty::tagSelectedObject selected;
		selected.bPlayer = 0;
		selected.bMonster = 0;
		selected.bHomun = 0;
		selected.bMercenary = 0;
		while (true != PeekFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_RIGHT_PARENTHESIS))
		{
			if (true == PeekFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_OR))
			{
				if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_OR))
					return false;
			}
			if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_SYMBOL))
				return false;
			if (in_Ret.GetToken().GetValue() == N2FTAVar(std::string("PLAYER")))
				selected.bPlayer = 1;
			else if (in_Ret.GetToken().GetValue() == N2FTAVar(std::string("MONSTER")))
				selected.bMonster = 1;
			else if (in_Ret.GetToken().GetValue() == N2FTAVar(std::string("HOMUN")))
				selected.bHomun = 1;
			else if (in_Ret.GetToken().GetValue() == N2FTAVar(std::string("MERCENARY")))
				selected.bMercenary = 1;
			else
				return false;
		}
		if (!in_Property.AddBlockSkill(skid, selected))
			return false;
		if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_RIGHT_PARENTHESIS))
			return false;
		if (!GetFTAToken(in_Lex, in_Ret, N2FTAToken::TYPE_SEMICOLON))
			return false;
		return true;
	}
	return false;
}
