

#include "../../stdafx.h"
#include <windows.h>
#include "N2FTALexicalAnalyzer.h"



N2FTALexicalAnalyzer::N2FTALexicalAnalyzer(N2FTAFile& in_SourceFile) :
// OFFSET: 0x0076CB4F
// FUNCTION: fn_22451
m_SourceFile(in_SourceFile)
{
	m_bOK = false;
	m_bOK = true;
}

// OFFSET: 0x0076CC64
// FUNCTION: fn_22455
N2FTALexicalAnalyzer::~N2FTALexicalAnalyzer(void)
{

}

// FOLDED: fn_18153
const bool N2FTALexicalAnalyzer::isOK(void) const
{
	return m_bOK;
}



//字母是肯定的。 
//return value
//       0 ：没有的性质。 
//       1 ：是一个字母字符。 
//       2 ：是一个扩展字符。 
// OFFSET: 0x0076E32A
// FUNCTION: fn_22471
bool N2FTALexicalAnalyzer::isAlpha(const char in_ch)
{
	static const string AlphaTable("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_");

	if(IsDBCSLeadByte(in_ch)) return false;
	if(-1 != AlphaTable.find(in_ch)) return true;
	return false;
}



//性质确定。 
//return value
//       0 ：没有的性质。 
//       1 ：是一个字母字符。 
//       2 ：是一个扩展字符。 
// OFFSET: 0x0076E480
// FUNCTION: fn_22473
int N2FTALexicalAnalyzer::isLetter(const char in_ch)
{
	if(TRUE == IsDBCSLeadByte(in_ch)) return 2;
	if(true == isAlpha(in_ch)) return 1;
	return 0;	
}




//返回值 
//    -1 : Error
//      0 ：垃圾没有。 
//      1 ：清除垃圾 
// OFFSET: 0x0076DCC3
// FUNCTION: fn_22461
int N2FTALexicalAnalyzer::RemoveGarbage(void)
{
	static const string SkipCharTable(" \r\n\t");
	char ch=' ';
	if(false == m_SourceFile.ViewByte(ch)) return -1;//-1 : Error
	if(0 != isLetter(ch)){ return 0; }
	if(-1 != SkipCharTable.find(ch)){ m_SourceFile.GetByte(ch); return 1; }
	return 0;//0 ：垃圾没有。 
}

// return value
//      -1 : error found
//       0 : not found comment and normal exit
//       1 : found commnet and remove
// OFFSET: 0x0076DB7A
// FUNCTION: fn_22460
int N2FTALexicalAnalyzer::RemoveComment(void)
{
	char ch=' ';	
	if(false == m_SourceFile.ViewByte(ch)) return -1;//-1 : error found
	if(0 != isLetter(ch)) return 0;//0 : not found comment and normal exit

	if(ch != '/') return 0;//0 : not found comment and normal exit

	
	if(false == m_SourceFile.ViewByte(ch,m_SourceFile.GetCurIdx()+1)) return 0;//0 : not found comment and normal exit	
	if(0 != isLetter(ch)) return 0;//0 : not found comment and normal exit


	if(ch == '/'){
		//2 ("//")删除这些字符。 
		if(false == m_SourceFile.GetByte(ch)) return -1;//-1 : error found
		if(false == m_SourceFile.GetByte(ch)) return -1;//-1 : error found

		while(true){
			if(true  == m_SourceFile.isEOF()) return 1;//1 : found commnet and remove
			if(false == m_SourceFile.GetByte(ch)) return -1;//-1 : error found
			if(IsDBCSLeadByte(ch)){
				if(false == m_SourceFile.GetByte(ch)) return -1;//-1 : error found
				continue;
			}
			if((ch == '\r') || (ch == '\n')){
				return 1;//1 : found commnet and remove
			}
		}
		return -1;//-1 : error found
	}

	if(ch == '*'){
		//2 ("/*")删除这些字符。 
		if(false == m_SourceFile.GetByte(ch)) return -1;//-1 : error found
		if(false == m_SourceFile.GetByte(ch)) return -1;//-1 : error found

		bool bFindFirstMark = false;
		while(true){
			if(false == m_SourceFile.GetByte(ch)) return -1;//-1 : error found
			if(IsDBCSLeadByte(ch)){
				bFindFirstMark = false;
				if(false == m_SourceFile.GetByte(ch)) return -1;//-1 : error found
				continue;
			}
			if(ch == '*'){ bFindFirstMark = true; continue; }
			if((ch == '/') && (true == bFindFirstMark)) return 1;//1 : found commnet and remove;
		}
		return -1;//-1 : error found;
	}
	
	return -1;//-1 : error found;

}


//DBCS : double-byte character set 
//MBCS : multi-byte character set
//  字符组成的1个或2个字节。一些地区被用作铅字节。带头字节 
//  下面的字节作为一个单一的2字节宽字符已配置规格 
//  BOOL IsDBCSLeadByte(BYTE TestChar);
// OFFSET: 0x0076DD9C
// FUNCTION: fn_22462
N2FTALexicalAnalyzer::FTARet N2FTALexicalAnalyzer::StringAnaysis(void)
{
	char   ch=' ';
	if((false == m_SourceFile.GetByte(ch)) || ('\"' != ch)){
		return FTARet(FTARet::RETURNCODE_ERROR,
					          m_SourceFile.GetFileName(),
							  m_SourceFile.GetLine(),
							  m_SourceFile.GetCol());		
	}


	string Value ="";
	while(true){
		if(false == m_SourceFile.GetByte(ch)){
			//Batdeusi宣布结束字符串' \ “ '字符应。 
			return FTARet(FTARet::RETURNCODE_ERROR,
					          m_SourceFile.GetFileName(),
							  m_SourceFile.GetLine(),
							  m_SourceFile.GetCol());
			
		}

		if(2 == isLetter(ch)){//MBCS （多字节字符集）和扩展字符 
			Value += ch;
			if(false == m_SourceFile.GetByte(ch)){
				return FTARet(FTARet::RETURNCODE_ERROR,
					          m_SourceFile.GetFileName(),
							  m_SourceFile.GetLine(),
							  m_SourceFile.GetCol());
			}
			Value += ch;
			continue;
		}

		if('\"' == ch){

			char PreCh=' ';
			if((true == m_SourceFile.ViewByte(PreCh,m_SourceFile.GetCurIdx()-1)) && ('\\' == PreCh)){
				Value.erase(Value.size()-1,1);//已读' \ '字符将被删除。 
			}else{
				return FTARet(FTARet::RETURNCODE_SUCCESS,
			             N2FTAToken(N2FTAToken::TYPE_STRING,
						          N2FTAVar(Value),
						          m_SourceFile.GetFileName(),
								  m_SourceFile.GetLine(),
								  m_SourceFile.GetCol()));


			}			
		}		
		Value += ch;
	}

	return FTARet(FTARet::RETURNCODE_ERROR,
					          m_SourceFile.GetFileName(),
							  m_SourceFile.GetLine(),
							  m_SourceFile.GetCol());	
}


//确定和区分令牌分离。 
// OFFSET: 0x0076E3D5
// FUNCTION: fn_22472
bool N2FTALexicalAnalyzer::isDelimiter(const char in_ch)
{
	const static string DelimiterTable = " \r\n\t";

	if(IsDBCSLeadByte(in_ch)) return false;
	if(-1 != DelimiterTable.find(in_ch)) return true;
	return false;
}


//请确认这个数字。 
// OFFSET: 0x0076E4B1
// FUNCTION: fn_22474
bool N2FTALexicalAnalyzer::isNumeric(const char in_ch)
{
	const static string NumericTable="0123456789.+-";

	if(IsDBCSLeadByte(in_ch)) return false;
	if(-1 != NumericTable.find(in_ch)) return true;
	return false;
}


// OFFSET: 0x0076DFCC
// FUNCTION: fn_22463
N2FTALexicalAnalyzer::FTARet N2FTALexicalAnalyzer::SymbolAnaysis(void)
{
	string Value="";
	char ch = ' ';

	while(true){
		if(false  == m_SourceFile.ViewByte(ch)) break;
		if(true   == isDelimiter(ch)) break;
		if((false == isNumeric(ch)) && (false == isAlpha(ch))) break;

		Value += ch;
		if(false == m_SourceFile.GetByte(ch)){
			return FTARet(FTARet::RETURNCODE_ERROR,
					          m_SourceFile.GetFileName(),
							  m_SourceFile.GetLine(),
							  m_SourceFile.GetCol());
		}
		
	}

	if(true == Value.empty()){
		return FTARet(FTARet::RETURNCODE_ERROR,
					  m_SourceFile.GetFileName(),
					  m_SourceFile.GetLine(),
					  m_SourceFile.GetCol());	

	}
	return FTARet(FTARet::RETURNCODE_SUCCESS,
			     N2FTAToken(N2FTAToken::TYPE_SYMBOL,
						  N2FTAVar(Value),
						  m_SourceFile.GetFileName(),
						  m_SourceFile.GetLine(),
						  m_SourceFile.GetCol()));

}


// OFFSET: 0x0076D9F1
// FUNCTION: fn_22459
N2FTALexicalAnalyzer::FTARet N2FTALexicalAnalyzer::NumberAnaysis(void)
{
	char ch = ' ';
	string Value = "";

	while(true){
		if(false == m_SourceFile.ViewByte(ch)) break;
		if(true == isDelimiter(ch)) break;
		if(false == isNumeric(ch)) break;
		Value += ch;
		if(false == m_SourceFile.GetByte(ch)){
			return FTARet(FTARet::RETURNCODE_ERROR,
					          m_SourceFile.GetFileName(),
							  m_SourceFile.GetLine(),
							  m_SourceFile.GetCol());
		}
	}

	if(true == Value.empty()){
		return FTARet(FTARet::RETURNCODE_ERROR,
					  m_SourceFile.GetFileName(),
					  m_SourceFile.GetLine(),
					  m_SourceFile.GetCol());	

	}
	return FTARet(FTARet::RETURNCODE_SUCCESS,
			     N2FTAToken(N2FTAToken::TYPE_NUMBER,
						  N2FTAVar(Value),
						  m_SourceFile.GetFileName(),
						  m_SourceFile.GetLine(),
						  m_SourceFile.GetCol()));
}

// OFFSET: 0x0076CCCB
// FUNCTION: fn_22457
N2FTALexicalAnalyzer::FTARet N2FTALexicalAnalyzer::Anaysis(void)
{
	
	while(true){
		if(true == m_SourceFile.isEOF()) 
			return FTARet(FTARet::RETURNCODE_SUCCESS,
			             N2FTAToken(N2FTAToken::TYPE_EOF,
						          N2FTAVar("EOF"),
						          m_SourceFile.GetFileName(),
								  m_SourceFile.GetLine(),
								  m_SourceFile.GetCol()));

		switch(RemoveGarbage()){
			default:
			case -1: //    -1 : Error
				return FTARet(FTARet::RETURNCODE_ERROR,
					          m_SourceFile.GetFileName(),
							  m_SourceFile.GetLine(),
							  m_SourceFile.GetCol());

			case  0: break;
			case  1: continue;
		}
		
		switch(RemoveComment()){
			default:
			case -1: 
				return FTARet(FTARet::RETURNCODE_ERROR,
					          m_SourceFile.GetFileName(),
							  m_SourceFile.GetLine(),
							  m_SourceFile.GetCol());
			case  0: break;
			case  1: continue;
		}
	

		if(true == m_SourceFile.isEOF()) 
			return FTARet(FTARet::RETURNCODE_SUCCESS,
			             N2FTAToken(N2FTAToken::TYPE_EOF,
						          N2FTAVar("EOF"),
						          m_SourceFile.GetFileName(),
								  m_SourceFile.GetLine(),
								  m_SourceFile.GetCol()));


		char ch = ' ';
		if(false == m_SourceFile.ViewByte(ch)){
			return FTARet(FTARet::RETURNCODE_ERROR,
					          m_SourceFile.GetFileName(),
							  m_SourceFile.GetLine(),
							  m_SourceFile.GetCol());		
		}

		if('\"' == ch){
			return StringAnaysis();
		}
		if(true == isAlpha(ch)){
			return SymbolAnaysis();
		}		

		if(true == isNumeric(ch)){
			return NumberAnaysis();
		}

		if(!IsDBCSLeadByte(ch)){
			switch(ch){
				case '='://TYPE_EQUAL,//'='
					m_SourceFile.GetByte(ch);
					return FTARet(FTARet::RETURNCODE_SUCCESS,
								  N2FTAToken(N2FTAToken::TYPE_EQUAL,
										   N2FTAVar("="),
						                   m_SourceFile.GetFileName(),
								           m_SourceFile.GetLine(),
								           m_SourceFile.GetCol()));

				case '!'://TYPE_NOT,//'!'
					m_SourceFile.GetByte(ch);
					return FTARet(FTARet::RETURNCODE_SUCCESS,
								  N2FTAToken(N2FTAToken::TYPE_NOT,
										   N2FTAVar("!"),
						                   m_SourceFile.GetFileName(),
								           m_SourceFile.GetLine(),
								           m_SourceFile.GetCol()));
				case '&'://TYPE_AND,//'&'
					m_SourceFile.GetByte(ch);
					return FTARet(FTARet::RETURNCODE_SUCCESS,
								  N2FTAToken(N2FTAToken::TYPE_AND,
										   N2FTAVar("&"),
						                   m_SourceFile.GetFileName(),
								           m_SourceFile.GetLine(),
								           m_SourceFile.GetCol()));

				case '|'://TYPE_OR,//'|'
					m_SourceFile.GetByte(ch);
					return FTARet(FTARet::RETURNCODE_SUCCESS,
								  N2FTAToken(N2FTAToken::TYPE_OR,
										   N2FTAVar("|"),
						                   m_SourceFile.GetFileName(),
								           m_SourceFile.GetLine(),
								           m_SourceFile.GetCol()));

				case '+'://TYPE_ADD,//'+'
					m_SourceFile.GetByte(ch);
					return FTARet(FTARet::RETURNCODE_SUCCESS,
								  N2FTAToken(N2FTAToken::TYPE_ADD,
										   N2FTAVar("+"),
						                   m_SourceFile.GetFileName(),
								           m_SourceFile.GetLine(),
								           m_SourceFile.GetCol()));

				case '-'://TYPE_SUB,//'-'
					m_SourceFile.GetByte(ch);
					return FTARet(FTARet::RETURNCODE_SUCCESS,
								  N2FTAToken(N2FTAToken::TYPE_SUB,
										   N2FTAVar("-"),
						                   m_SourceFile.GetFileName(),
								           m_SourceFile.GetLine(),
								           m_SourceFile.GetCol()));

				case '*'://TYPE_MUL,//'*'
					m_SourceFile.GetByte(ch);
					return FTARet(FTARet::RETURNCODE_SUCCESS,
								  N2FTAToken(N2FTAToken::TYPE_MUL,
										   N2FTAVar("*"),
						                   m_SourceFile.GetFileName(),
								           m_SourceFile.GetLine(),
								           m_SourceFile.GetCol()));

				case '/'://TYPE_DIV,//'/'
					m_SourceFile.GetByte(ch);
					return FTARet(FTARet::RETURNCODE_SUCCESS,
								  N2FTAToken(N2FTAToken::TYPE_DIV,
										   N2FTAVar("/"),
						                   m_SourceFile.GetFileName(),
								           m_SourceFile.GetLine(),
								           m_SourceFile.GetCol()));


				case '('://TYPE_LEFT_PARENTHESIS,//'('
					m_SourceFile.GetByte(ch);
					return FTARet(FTARet::RETURNCODE_SUCCESS,
								  N2FTAToken(N2FTAToken::TYPE_LEFT_PARENTHESIS,
										   N2FTAVar("("),
						                   m_SourceFile.GetFileName(),
								           m_SourceFile.GetLine(),
								           m_SourceFile.GetCol()));

				case ')'://TYPE_RIGHT_PARENTHESIS,//')'
					m_SourceFile.GetByte(ch);
					return FTARet(FTARet::RETURNCODE_SUCCESS,
								  N2FTAToken(N2FTAToken::TYPE_RIGHT_PARENTHESIS,
										   N2FTAVar(")"),
						                   m_SourceFile.GetFileName(),
								           m_SourceFile.GetLine(),
								           m_SourceFile.GetCol()));


				case '['://TYPE_LEFT_BRACKETS,//'['
					m_SourceFile.GetByte(ch);
					return FTARet(FTARet::RETURNCODE_SUCCESS,
								  N2FTAToken(N2FTAToken::TYPE_LEFT_BRACKETS,
										   N2FTAVar("["),
						                   m_SourceFile.GetFileName(),
								           m_SourceFile.GetLine(),
								           m_SourceFile.GetCol()));

				case ']'://TYPE_RIGHT_BRACKETS,//']'
					m_SourceFile.GetByte(ch);
					return FTARet(FTARet::RETURNCODE_SUCCESS,
								  N2FTAToken(N2FTAToken::TYPE_RIGHT_BRACKETS,
										   N2FTAVar("]"),
						                   m_SourceFile.GetFileName(),
								           m_SourceFile.GetLine(),
								           m_SourceFile.GetCol()));

				case ':'://TYPE_COLON,//':'
					m_SourceFile.GetByte(ch);
					return FTARet(FTARet::RETURNCODE_SUCCESS,
								  N2FTAToken(N2FTAToken::TYPE_COLON,
										   N2FTAVar(":"),
						                   m_SourceFile.GetFileName(),
								           m_SourceFile.GetLine(),
								           m_SourceFile.GetCol()));

				case ';'://TYPE_SEMICOLON,//';'
					m_SourceFile.GetByte(ch);
					return FTARet(FTARet::RETURNCODE_SUCCESS,
								  N2FTAToken(N2FTAToken::TYPE_SEMICOLON,
										   N2FTAVar(";"),
						                   m_SourceFile.GetFileName(),
								           m_SourceFile.GetLine(),
								           m_SourceFile.GetCol()));

				case '#':
					m_SourceFile.GetByte(ch);
					return FTARet(FTARet::RETURNCODE_SUCCESS,
								  N2FTAToken(N2FTAToken::TYPE_SHARP,
										   N2FTAVar("#"),
						                   m_SourceFile.GetFileName(),
								           m_SourceFile.GetLine(),
								           m_SourceFile.GetCol()));

				case '{':
					m_SourceFile.GetByte(ch);
					return FTARet(FTARet::RETURNCODE_SUCCESS,
								  N2FTAToken(N2FTAToken::TYPE_LEFT_BRACE,
										   N2FTAVar("{"),
						                   m_SourceFile.GetFileName(),
								           m_SourceFile.GetLine(),
								           m_SourceFile.GetCol()));
				case '}':
					m_SourceFile.GetByte(ch);
					return FTARet(FTARet::RETURNCODE_SUCCESS,
								  N2FTAToken(N2FTAToken::TYPE_RIGHT_BRACE,
										   N2FTAVar("}"),
						                   m_SourceFile.GetFileName(),
								           m_SourceFile.GetLine(),
								           m_SourceFile.GetCol()));					
				case ',':
					m_SourceFile.GetByte(ch);
					return FTARet(FTARet::RETURNCODE_SUCCESS,
								  N2FTAToken(N2FTAToken::TYPE_COMMA,
										   N2FTAVar(","),
						                   m_SourceFile.GetFileName(),
								           m_SourceFile.GetLine(),
								           m_SourceFile.GetCol()));					
			}
		}
	
		return FTARet(FTARet::RETURNCODE_ERROR,
		          m_SourceFile.GetFileName(),
				  m_SourceFile.GetLine(),
				  m_SourceFile.GetCol());
	}

	return FTARet(FTARet::RETURNCODE_ERROR,
		          m_SourceFile.GetFileName(),
				  m_SourceFile.GetLine(),
				  m_SourceFile.GetCol());	
}


// OFFSET: 0x0076D95C
// FUNCTION: fn_22458
N2FTALexicalAnalyzer::FTARet N2FTALexicalAnalyzer::GetToken(void)
{
	if(true == m_Container.empty())	return Anaysis();	
	FTARet ret = m_Container.front();
	m_Container.pop_front();
	return ret;
}


// OFFSET: 0x0076E163
// FUNCTION: fn_22464
N2FTALexicalAnalyzer::FTARet N2FTALexicalAnalyzer::ViewToken(void)
{
	if(true == m_Container.empty()) m_Container.push_back(Anaysis());	
	return m_Container.front();
}














