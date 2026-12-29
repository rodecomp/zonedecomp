#include "CFontShopMgr.h"
#include "PC.h"
#include "ITPMgr.h"
#include "ITP.h"
#include "Path.h"
#include <new>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>

extern CPathData g_pathData;

CFontShopMgr* CFontShopMgr::m_cpSelf = NULL;

namespace
{
	const unsigned short HEADER_ZC_FONT = 0x2ef;

#pragma pack(push, 1)
	struct PACKET_ZC_FONT
	{
		short PacketType;
		unsigned long AID;
		short font;
	};
#pragma pack(pop)

	__forceinline void SendFont(CPC* in_cpPlayer)
	{
		PACKET_ZC_FONT packet = { 0 };
		packet.PacketType = HEADER_ZC_FONT;
		packet.AID = in_cpPlayer->GetAccountID();
		packet.font = in_cpPlayer->m_characterInfo.font;
		in_cpPlayer->Send(sizeof(packet), reinterpret_cast<char*>(&packet));
		in_cpPlayer->MultiCast(reinterpret_cast<char*>(&packet), sizeof(packet));
	}
}

// OFFSET: 0x0073BB80
// FUNCTION: fn_20896
CFontShopMgr::CFontShopMgr()
{
	m_bOK = false;
	if (Create())
		m_bOK = true;
}

// OFFSET: 0x0073BBCE
// FUNCTION: fn_20897
CFontShopMgr::~CFontShopMgr()
{
}

// OFFSET: 0x0073C189
// FUNCTION: fn_20901
bool CFontShopMgr::Create()
{
	if (!Anaysis("FontShop.txt"))
		return false;
	return true;
}

// OFFSET: 0x0073C1C3
// FUNCTION: fn_20902
bool CFontShopMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CFontShopMgr();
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

// OFFSET: 0x0073C22D
// FUNCTION: fn_20903
void CFontShopMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0073C245
// FUNCTION: fn_20904
void CFontShopMgr::ErrorMessageBox(const char* in_Format, ...)
{
	char buffer[0x800 + 1] = { 0 };
	va_list args;
	va_start(args, in_Format);
	_vsnprintf(buffer, 0x800, in_Format, args);
	va_end(args);
	MessageBoxA(NULL, buffer, "Font Shop", 0);
}

// OFFSET: 0x006A062B
// FUNCTION: fn_16957
std::string CFontShopMgr::GetTokenInfoStr(N2FTAToken& in_Token, N2FTAFile& in_File)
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

// FOLDED: fn_16952
bool CFontShopMgr::GetFTAToken(N2FTALexicalAnalyzer& in_Lex, N2FTALexicalAnalyzer::FTARet& in_Ret,
	N2FTAToken::enumTYPE in_Type)
{
	in_Ret = in_Lex.GetToken();
	if (in_Ret.GetResult() != N2FTALexicalAnalyzer::FTARet::RETURNCODE_SUCCESS)
		return false;
	if (in_Ret.GetToken().GetType() != in_Type)
		return false;
	return true;
}

// FOLDED: fn_16960
bool CFontShopMgr::PeekFTAToken(N2FTALexicalAnalyzer& in_Lex, N2FTALexicalAnalyzer::FTARet& in_Ret,
	N2FTAToken::enumTYPE in_Type)
{
	in_Ret = in_Lex.ViewToken();
	if (in_Ret.GetResult() != N2FTALexicalAnalyzer::FTARet::RETURNCODE_SUCCESS)
		return false;
	if (in_Ret.GetToken().GetType() != in_Type)
		return false;
	return true;
}

// OFFSET: 0x0073BC54
// FUNCTION: fn_20899
bool CFontShopMgr::Anaysis(std::string in_FileName)
{
	N2FTAFile file;
	if (!file.Load(g_pathData.SetFileName(in_FileName.c_str())))
	{
		ErrorMessageBox("Loading Error : %s", in_FileName.c_str());
		return false;
	}
	N2FTALexicalAnalyzer lex(file);
	if (!lex.isOK())
	{
		ErrorMessageBox("Lexical Analyzer Initialize Error \n %s", in_FileName.c_str());
		return false;
	}
	N2FTALexicalAnalyzer::FTARet ret;
	for (;;)
	{
		if (true == PeekFTAToken(lex, ret, N2FTAToken::TYPE_EOF))
			return true;
		if (!GetFTAToken(lex, ret, N2FTAToken::TYPE_NUMBER))
			break;
		int font = ret.GetToken().GetValue();
		if (!GetFTAToken(lex, ret, N2FTAToken::TYPE_COMMA))
			break;
		if (!GetFTAToken(lex, ret, N2FTAToken::TYPE_STRING))
			break;
		std::string fontName = ret.GetToken().GetValue();
		if (!GetFTAToken(lex, ret, N2FTAToken::TYPE_COMMA))
			break;
		if (!GetFTAToken(lex, ret, N2FTAToken::TYPE_NUMBER))
			break;
		int itemID = ret.GetToken().GetValue();
		if (!GetFTAToken(lex, ret, N2FTAToken::TYPE_COMMA))
			break;
		if (!GetFTAToken(lex, ret, N2FTAToken::TYPE_STRING))
			break;
		std::string itemName = ret.GetToken().GetValue();
		CITP* itp = g_itpMgr.GetITP(itemID);
		if (itp == NULL || strcmp(itp->m_name, itemName.c_str()) != 0)
			break;
		if (!m_FontListMap.insert(std::make_pair(itemID, font)).second)
			break;
		if (!m_Font2ITIDMap.insert(std::make_pair(font, itemID)).second)
			break;
	}
	ErrorMessageBox("syntax error \n %s", GetTokenInfoStr(ret.GetToken(), file).c_str());
	return false;
}

// OFFSET: 0x0073C0FA
// FUNCTION: fn_20900
bool CFontShopMgr::Change(CPC* in_cpPlayer, int in_Item)
{
	std::map<int, int>::iterator it = m_FontListMap.find(in_Item);
	if (it == m_FontListMap.end())
		return false;
	const short font = (short)it->second;
	in_cpPlayer->m_characterInfo.font = in_cpPlayer->m_characterInfo.font == font ? 0 : font;
	PACKET_ZC_FONT packet = { 0 };
	packet.PacketType = HEADER_ZC_FONT;
	packet.AID = in_cpPlayer->GetAccountID();
	packet.font = in_cpPlayer->m_characterInfo.font;
	in_cpPlayer->Send(sizeof(packet), reinterpret_cast<char*>(&packet));
	in_cpPlayer->MultiCast(reinterpret_cast<char*>(&packet), sizeof(packet));
	return true;
}

// OFFSET: 0x0073C2AA
// FUNCTION: fn_20905
void CFontShopMgr::Expire(CPC* in_cpPlayer, int in_Item)
{
	std::map<int, int>::iterator it = m_FontListMap.find(in_Item);
	if (it == m_FontListMap.end())
		return;
	if (in_cpPlayer->m_characterInfo.font != (short)it->second)
		return;
	if (in_cpPlayer->m_pcitemInventoryMgr.SearchItemByID(0, (ITEMID)in_Item) != NULL)
		return;
	in_cpPlayer->m_characterInfo.font = 0;
	SendFont(in_cpPlayer);
}

// OFFSET: 0x0073C342
// FUNCTION: fn_20906
short CFontShopMgr::GetValidFont(CPC* in_cpPlayer, short in_Font)
{
	if (0 == in_Font)
		return 0;
	std::map<int, int>::iterator it = m_Font2ITIDMap.find(in_Font);
	if (it == m_Font2ITIDMap.end())
		return 0;
	if (in_cpPlayer->m_pcitemInventoryMgr.SearchItemByID(0, (ITEMID)it->second) == NULL)
		return 0;
	return in_Font;
}
