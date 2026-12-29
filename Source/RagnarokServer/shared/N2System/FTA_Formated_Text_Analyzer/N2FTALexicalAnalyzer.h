


#pragma once

#include <vector>
#include <list>
using namespace std;
#include "N2FTAToken.h"
#include "N2FTAFile.h"

class N2FTALexicalAnalyzer  
{
	public:
		class FTARet{
			public:
				enum enumReturnCode{
					RETURNCODE_SUCCESS,
					RETURNCODE_ERROR,					
				};
			private:
				enum enumReturnCode m_Code;
				N2FTAToken            m_Token;
				int					m_SourceFileLine;
				int					m_SourceFileCol;
				string				m_SourceFileName;
			public:
				const enum enumReturnCode GetResult(void) const{ return m_Code; };
				// OFFSET: 0x006A05F9
				// FUNCTION: fn_16956
				N2FTAToken GetToken(void) const{ return m_Token; };
				// OFFSET: 0x006A05C0
				// FUNCTION: fn_16955
				const string GetSourceFileName(void) const{ return m_SourceFileName; };

			public:
				// OFFSET: 0x0076CAC2
				// FUNCTION: fn_22450
				FTARet(const enum enumReturnCode in_Code,N2FTAToken in_Token):m_Code(in_Code),m_Token(in_Token)
				{
					m_SourceFileCol  = m_Token.GetSourceFileCol();
					m_SourceFileLine = m_Token.GetSourceFileLine();
					m_SourceFileName = m_Token.GetSourceFileName();				
				};

				// OFFSET: 0x0076CA63
				// FUNCTION: fn_22449
				FTARet(const enum enumReturnCode in_Code,
					   const string in_SourceFileName,
					   const int	in_SourceFileLine,
					   const int	in_SourceFileCol) : m_Code(in_Code),m_SourceFileName(in_SourceFileName),m_SourceFileLine(in_SourceFileLine),m_SourceFileCol(in_SourceFileCol){};
				// OFFSET: 0x0069E61F
				// FUNCTION: fn_16922
				FTARet(void) : m_Code(RETURNCODE_ERROR),m_SourceFileName(""),m_SourceFileLine(0),m_SourceFileCol(0){};			
				
		};

	private:
		N2FTAFile&     m_SourceFile;
		bool		   m_bOK;
		typedef list<FTARet>   FTARetCONTAINER;
		FTARetCONTAINER        m_Container;	
	
	private:
		int    isLetter(const char in_ch);
		bool   isAlpha(const char in_ch);
		bool   isDelimiter(const char in_ch);
		bool   isNumeric(const char in_ch);
	private:
		int    RemoveGarbage(void);
		int	   RemoveComment(void);
	private:
		FTARet Anaysis(void);
		FTARet StringAnaysis(void);
		FTARet SymbolAnaysis(void);
		FTARet NumberAnaysis(void);
	public:
		const bool   isOK(void) const;
		FTARet	 GetToken(void);
		FTARet	 ViewToken(void);
		const int    GetLine(void) const{ return m_SourceFile.GetLine();} ;
		const string GetLineStr(const int in_Line){ return m_SourceFile.GetLineStr(in_Line); };

	public:
		N2FTALexicalAnalyzer(N2FTAFile& in_SourceFile);
		virtual ~N2FTALexicalAnalyzer(void);

};


