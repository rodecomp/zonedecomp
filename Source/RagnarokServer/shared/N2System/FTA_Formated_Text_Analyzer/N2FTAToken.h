
#pragma once



#include "N2FTAVar.h"
class N2FTAToken  
{
	public:
		enum enumTYPE{
			TYPE_NONE=0,
			TYPE_EOF,
			TYPE_STRING,
			TYPE_SYMBOL,
			TYPE_NUMBER,
			TYPE_LEFT_BRACE,//"{"
			TYPE_RIGHT_BRACE,//"}"
			TYPE_COMMA,//","
			TYPE_SHARP,//'#'
			TYPE_COLON,//':'
			TYPE_SEMICOLON,//';'
			TYPE_LEFT_BRACKETS,//'['
			TYPE_RIGHT_BRACKETS,//']'
			TYPE_LEFT_PARENTHESIS,//'('
			TYPE_RIGHT_PARENTHESIS,//')'
			TYPE_ADD,//'+'
			TYPE_SUB,//'-'
			TYPE_MUL,//'*'
			TYPE_DIV,//'/'
			TYPE_EQUAL,//'='
			TYPE_NOT,//'!'
			TYPE_AND,//'&'
			TYPE_OR,//'|'
		};
	private:
		enum enumTYPE   m_Type;
		N2FTAVar          m_Value;
		int				m_SourceFileLine;
		int				m_SourceFileCol;
		string			m_SourceFileName;
	public:
		const int    GetSourceFileCol(void) const{ return m_SourceFileCol; };
		const int    GetSourceFileLine(void) const{ return m_SourceFileLine; };
		// OFFSET: 0x0068EC7C
		// FUNCTION: fn_16457
		const string GetSourceFileName(void) const{ return m_SourceFileName; };
		const enum enumTYPE GetType(void) const{ return m_Type; };
		// OFFSET: 0x006A0854
		// FUNCTION: fn_16958
		N2FTAVar       GetValue(void){ return m_Value; };

	public:
		N2FTAToken(void);
		N2FTAToken(
			const enum enumTYPE   in_Type,
			N2FTAVar                in_Value,
			const string          in_SourceFileName="",
			const int			  in_SourceFileLine=0,
			const int			  in_SourceFileCol=0);

		virtual ~N2FTAToken(void);

};

