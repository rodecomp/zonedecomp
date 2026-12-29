#include	"script.h"
#include	"parsing.h"

//#define LIBRARY_VER_B // added for the Russian scripts.. remove this define if scripts appear in countries other than Russia

#include	<stdio.h>


#pragma warning ( disable : 4996 )

const char *	BLOCKCOMMENT_BEGIN	= "/*";
const char *	BLOCKCOMMENT_END	= "*/";
const char *	LINECOMMENT			= "//";
const char *	STRING_BEGIN		= "\"";
const char *	STRING_END			= "\"";

// OFFSET: 0x0074FA0A
// FUNCTION: fn_21658
bool	IsJapaneseSpace(char *pc) 
{
	//return false;
	// //// if Not LIBRARY_VER_B return false;
	unsigned char	b = pc[0];
	if (b == 0x81)
		if (pc[1] == 0x40) return	true;
	return	false;
}

/////////////////////////////////////////////////////////////////////////////////////////////
// OFFSET: 0x0074FC01
// FUNCTION: fn_21662
void	CScriptLine :: Skip(char *filter) 
{
	while (*m_cur) {
		if (IsJapaneseSpace(m_cur)) {
			m_cur += 2;
			continue;
		}
		else if (!strchr(filter, *m_cur)) break;

		m_cur++;
	}
}

bool	CScriptLine :: GetNum(int &n, char *sep) 
{
	char	word[STR_MAXLEN];
	if (!GetWord(word, sep)) return	false;
	n = atoi(word);
	return	true;
}

bool	CScriptLine :: GetFloat(float &f, char *sep) 
{
	char	word[STR_MAXLEN];
	if (!GetWord(word, sep)) return	false;
	if (!strchr(word, '.')) strcat(word, ".0");
	sscanf(word, "%f", &f);
	return	true;
}

// OFFSET: 0x0074F94D
// FUNCTION: fn_21656
bool	CScriptLine :: GetParse(char *str, char div) 
{
	if (*m_cur != div) return	false;
	m_cur++;

	char *	pc = str;
	while (1) {
		if (*m_cur == 0) return	false;
		if (*m_cur == div) {
			m_cur++;
			break;
		}
		unsigned char	b = *m_cur;
		//// if LIBRARY_VER_B
		if (b & 0x80) {
#if defined LIBRARY_VER_B
			if ( m_cur[1] != 0x22 && m_cur[2] !=0x20 ) {
				*pc++ = *m_cur++;
			}
#else
			*pc++ = *m_cur++;
#endif
			*pc++ = *m_cur++;
		}
		else 
			*pc++ = *m_cur++; 
	}
	*pc=0;

	return	true;
}

bool	CScriptLine :: GetParse(char *str, char start, char end) 
{
	if (*m_cur != start) return	false;
	m_cur++;

	char	*pc = str;
	int		counter = 1;
	while (*m_cur) {
		if (*m_cur == start) counter++;
		else if (*m_cur == end) {
			counter--;
			if (counter == 0) break;
		} 

		unsigned char b = *m_cur;
		//// if LIBRARY_VER_B 
		if (b & 0x80) {
#if defined LIBRARY_VER_B
			if ( m_cur[1] != 0x22 && m_cur[2] !=0x20 ) {
				*pc++ = *m_cur++;
			}
#else
			*pc++ = *m_cur++;
#endif
			*pc++ = *m_cur++;
		}
		else 
			*pc++ = *m_cur++; 
	}
	*pc = 0;
	if (pc == str) 
		return	false;
	if (counter) 
		return	false;

	return	true;
}

// OFFSET: 0x0074F9A6
// FUNCTION: fn_21657
bool	CScriptLine :: GetWord(char *word, char *sep) 
{
	char *	pc = word;
	while (*m_cur) {
		if (strchr(sep, *m_cur)) break;

		unsigned char	b = *m_cur;
		if (b & 0x80) {
#if defined LIBRARY_VER_B
			if ( m_cur[1] != 0x22 && m_cur[2] !=0x20 ) {
				*pc++ = *m_cur++;
			}
#else
			*pc++ = *m_cur++;
#endif
			*pc++ = *m_cur++;
		}
		else
			*pc++ = *m_cur++; 
	}
	*pc = 0;
	if (pc == word) return	false;
	return	true;
}

// OFFSET: 0x0074F8E9
// FUNCTION: fn_21655
bool	CScriptLine :: GetOperator(char *op, char *filter) 
{
	char *	pc = op;
	while (*m_cur) {
		if (!strchr(filter, *m_cur)) break;

		unsigned char b = *m_cur;
		if (b & 0x80) {
#if defined LIBRARY_VER_B
			if ( m_cur[1] != 0x22 && m_cur[2] !=0x20 ) {
				*pc++ = *m_cur++;
			}
#else
			*pc++ = *m_cur++;
#endif
			*pc++ = *m_cur++;
		}
		else 
			*pc++ = *m_cur++; 
	}
	*pc = 0;
	if (pc == op) return	false;
	return	true;
}

char *	CScriptLine :: GetCur() 
{
	return	m_cur;
}

// OFFSET: 0x0074E8B5
// FUNCTION: fn_21619
char *	CScriptLine :: GetBase() 
{
	return	m_line;
}

bool	CScriptLine :: IsEmpty() 
{
	if (*m_cur) return	false;
	return	true;
}

// OFFSET: 0x0074F4A9
// FUNCTION: fn_21645
CScriptLine :: CScriptLine(char *line) 
{
	m_line = line;
	m_cur = line;
}

// FOLDED: fn_00591
CScriptLine :: ~CScriptLine() 
{
}

/////////////////////////////////////////////////////////////////////////////////////////////
// OFFSET: 0x0074F6EB
// FUNCTION: fn_21651
bool	CScriptHandler :: AnalyzeParse(char *str) 
{
	CScriptLine		line(str);
	char			word[STR_MAXLEN];

	line.Skip(" \t");
	if (!line.GetWord(word, " \t(=+-*/%[")) return	true;

	TokenInfoPointer	tokenInfo;
	if (!m_tokenMap->Get(word, tokenInfo)) 
    {
		if (word[0]!='$') 
        {
			Error("AnalyzeParse - 1:[%s] is not in a tokenMap", word);
			return	false;
		}
		m_tokenMap->Set(word, TOKENTYPE_VAR);
		
        if (!m_tokenMap->Get(word, tokenInfo)) 
        {
			Error("AnalyzeParse - 2:[%s] is not in a tokenMap", word);
			return	false;
		}
	}

	switch (tokenInfo->type) 
    {
		case	TOKENTYPE_COMMAND: 
			return	OnCommand(line, tokenInfo->num);
			break;
		case	TOKENTYPE_FUNC:
			return	OnFunc(line, tokenInfo->num, (char *)tokenInfo->str.c_str());
			break;
		case	TOKENTYPE_VAR:
			return	OnVar(line, word);
			break;
	}
	Error("[%s] \xb4\xc2 \xbe\xcb\xbc\xf6 \xbe\xf8\xb4\xc2 \xc5\xb8\xc0\xd4 %d \xc0\xbb \xb0\xa1\xc1\xf6\xb0\xed \xc0\xd6\xbd\xc0\xb4\xcf\xb4\xd9", word, tokenInfo->type);
	return	false;
}

// OFFSET: 0x0074F568
// FUNCTION: fn_21650
bool	CScriptHandler :: AnalyzeLine(char *str) 
{
	CScriptLine		line(str);
	char			word[STR_MAXLEN];

	line.Skip(" \t");
	if (!line.GetWord(word, " \t(=+-*/[")) return	true;

	TokenInfoPointer	tokenInfo;
	if (!m_tokenMap->Get(word, tokenInfo)) {
		Error("AnalyzeLine - [%s] is not a tokenMap", word);
		return	false;
	}

	if (tokenInfo->type == TOKENTYPE_COMMAND) 
		if (!OnControl(line, tokenInfo->num)) return	false;

	CParsing	Parse;
	if (!Parse.Run(line.GetBase(), "$")) {
		Error("(,) \xb0\xb3\xbc\xf6\xb0\xa1 \xb8\xc2\xc1\xf6 \xbe\xca\xbd\xc0\xb4\xcf\xb4\xd9");
		return	false;
	}

	char	buf[0x1000];  // 0x74f67e
	memset(buf, 0, sizeof(buf));
	while (Parse.Get(buf)) 
		if (!AnalyzeParse(buf)) return	false;

	return	true;
}

// FOLDED: fn_03625
void	CScriptHandler :: SetTokenMap(CTokenMap *tokenMap) 
{
	m_tokenMap = tokenMap;
}

// OFFSET: 0x0074F49C
// FUNCTION: fn_21644
CScriptHandler :: CScriptHandler() 
{
	m_tokenMap = NULL;
}

CScriptHandler :: ~CScriptHandler() 
{
}

/////////////////////////////////////////////////////////////////////////////////////////////
// FOLDED: fn_01172
int		CScript :: GetLineNum() 
{
	return	m_line.size();
}

// OFFSET: 0x0074F8D5
// FUNCTION: fn_21654
char *	CScript :: GetLine(int pos) 
{
	return	m_line[pos];
}

// OFFSET: 0x0074F548
// FUNCTION: fn_21649
bool	CScript :: Analyze(int pos) 
{
	return	m_handler->AnalyzeLine(m_line[pos]);
}

// OFFSET: 0x0074FA23
// FUNCTION: fn_21659
bool	CScript :: Load(const char *fName, int verDate) 
{
    Clear();
    
	int		date;

	FILE *		fp = fopen(fName, "rb");
	if (!fp) 
		return	false;

	if (verDate != 0) 
	{
		fscanf(fp, "%d\n", &date);
		if (date != verDate) 
		{
			//return	false;
		}
	}
	fseek(fp, 0, SEEK_END);
	m_bufSize = ftell(fp);
	fseek(fp, 0, SEEK_SET);

	if (verDate != 0) 
	{ // a version date, if there is one, is left out of the count
		fseek(fp, 8, SEEK_CUR); // XXXXXXXX(year XXXX, month XX, day XX)
		m_bufSize -= 8;
	}

	m_buf = new char[m_bufSize+1];
	fread(m_buf, m_bufSize, 1, fp);
	m_buf[m_bufSize] = 0;
	fclose(fp);

	DivideLine();
	RemoveComment();
	return	true;
}

// OFFSET: 0x0074F879
// FUNCTION: fn_21653
void	 CScript :: DivideLine() 
{
	m_line.clear();
	char *	base = m_buf;
	char *	next = m_buf;
	while (1) {
		char *	pc = base;
		while (*pc) {
			if (*pc == '\r') {
				*pc++ = 0;
				*pc++ = 0;
				break;
			}
			if (*pc == '\n') {
				*pc++ = 0;
				break;
			}
			pc++;
		}
		if (pc == base) break;
		m_line.push_back(base);
		base = pc;

	}
	m_line.push_back(base);
}

// OFFSET: 0x0074FAF3
// FUNCTION: fn_21661
void	CScript :: RemoveComment() 
{
	int		flag = 0;
	int		comment = 0;
    int     count = m_line.size();

	for (int r=0; r<count; r++) 
    {
		char *		pc = m_line[r];
		while (*pc) {
			if (comment) {
				if (!strncmp(pc, BLOCKCOMMENT_END, strlen(BLOCKCOMMENT_END))) {
					comment = 0;
					*pc = ' ';
					pc++;
				}	
				*pc = ' ';
			} else {
				if (flag) {
					if (strchr(STRING_END, *pc)) 
						flag = 0;
				} else {
					if (strchr(STRING_BEGIN, *pc)) {
						flag = 1;
					} else if (!strncmp(pc, BLOCKCOMMENT_BEGIN, strlen(BLOCKCOMMENT_BEGIN))) {
						comment = 1;
						*pc = ' ';
						pc++;
						*pc = ' ';
					} else if (!strncmp(pc, LINECOMMENT, strlen(LINECOMMENT))) {
						*pc = 0;
						break;
					} else if (*pc=='\n' || *pc=='\r') *pc = 0;
				}
			}
			pc++;
		}
	}
}

// OFFSET: 0x0074F854
// FUNCTION: fn_21652
void	CScript :: Clear() 
{
    if (m_buf) {
        delete [] m_buf;
       	m_buf		= NULL;
    }

	m_line.clear();
	m_bufSize	= 0;
	m_comment	= 0;
}

// OFFSET: 0x0074FADB
// FUNCTION: fn_21660
void	 CScript :: RegisterHandler(CScriptHandler *handler) 
{
	m_handler = handler;
	m_handler->SetTokenMap(&m_tokenMap);
}

// OFFSET: 0x0074F457
// FUNCTION: fn_21643
CScript :: CScript() 
{
	m_buf = NULL;
	Clear();
}

// OFFSET: 0x0074F4BA
// FUNCTION: fn_21646
CScript :: ~CScript() 
{
	Clear();
}

