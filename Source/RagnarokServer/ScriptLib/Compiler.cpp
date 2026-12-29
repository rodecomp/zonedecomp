#include	"compiler.h"
#include	<stdarg.h>

#pragma warning ( disable : 4996 )

// OFFSET: 0x0074EBDE
// FUNCTION: fn_21623
void	CCompiler :: Error(char *str, ...) 
{
	m_isError = true;

	char		buf[STR_MAXLEN] = {0};
	va_list		args;

	va_start(args, str);
	vsnprintf_s(buf, sizeof(buf), _TRUNCATE, str, args);
	va_end(args);

//	Trace(buf);
	m_asm.Error(buf);
	
	if (NULL != m_globalErrorFunc) 
    {
		char temp[256] = {0};
		_snprintf_s(temp, sizeof(temp), _TRUNCATE, "%s, %s", m_fileName, buf);
		m_globalErrorFunc(temp);
	}
}

// OFFSET: 0x0074EC98
// FUNCTION: fn_21624
void	CCompiler :: GetEnumMap(map<string, int> &enumMap) const
{
	enumMap = m_enumMap;
}

// OFFSET: 0x0074EFB7
// FUNCTION: fn_21627
void	CCompiler :: Optimize() 
{
	WriteCode(CODE_END);

	m_asm.Put("\n\n\n");
	m_asm.Comment("optimize");
	m_asm.Comment("===================================================================");

    int count = m_gotoInfo.size();
	for (int i=0; i<count; i++) {
		int		addr;
		m_bin.Seek(m_gotoInfo[i].pos);
		m_block.GetInfo(m_gotoInfo[i].id, addr);
		m_asm.Commentf("optimize: move %x - block %d -> addr hex %x:dec ", m_gotoInfo[i].pos, m_gotoInfo[i].id, addr);
		WriteNum(addr);
	}
}

// OFFSET: 0x0074F1E6
// FUNCTION: fn_21634
void	SplitString(const string &stSrc, deque<string> &sqRet, const char *szDiv) 
{
	int		len = stSrc.size();

	string stTemp="";
	for (int i=0; i<len; i++) {
		char	c = stSrc[i];
		if (strchr(szDiv, c)) {
			if (stTemp == "") continue;
			sqRet.push_back(stTemp);
			stTemp = "";
		}
		else stTemp += stSrc[i]; 
	}
	if (stTemp != "") sqRet.push_back(stTemp);
}

// OFFSET: 0x0074ED5C
// FUNCTION: fn_21626
bool	CCompiler :: LoadEnum(const char *fName, int verDate) 
{
	int		iter = 0, date;

	FILE *	fp = fopen(fName, "r");
	if (!fp) return	false;

	if (verDate != 0) 
    {
		fscanf_s(fp, "%d\n", &date);
		if (date != verDate) 
        {
			//return false;	 2008.02.26 changed to ignore the date: the check failed often on overseas versions (scriptdata\enum_v2.sc etc.)
		}
	}

	while (1) 
    {
		char	line[256];

		if (!fgets(line, 256, fp)) 
            break;
		if (line[0] == ';') 
            continue;
		else if (line[0] == '#') 
        {
			char chk;
			sscanf_s(line, "%c %d", &chk, (unsigned)sizeof(chk), &iter);
		} 
        else 
        {
			deque<string>	wordQ;
			SplitString(line, wordQ, ", \t\n");

            int count = wordQ.size();
			for (int i=0; i<count; i++) 
            {
				if (wordQ[i].substr(2) == "//") break;
				char	num[STR_MAXLEN];
				sprintf_s(num, sizeof(num), "%d\n", iter);
				m_tokenMap->Set(wordQ[i].c_str(), TOKENTYPE_DEFINE, 1, num);
				m_enumMap.insert(pair<const string, int>(wordQ[i].c_str(), atoi(num)));
//				Trace("%s %d", wordQ[i].c_str(), iter);
				iter++;
			}
		}
	}
	fclose(fp);
	return	true;
}

// OFFSET: 0x0074ECAE
// FUNCTION: fn_21625
bool	CCompiler :: LoadDef(char *fName) 
{
	FILE *	fp = fopen(fName, "r");
	if (!fp) return	false;
	while (1) {
		char	line[STR_MAXLEN];
		if (!fgets(line, 256, fp)) break;
		char	name[STR_MAXLEN];
		char	num[STR_MAXLEN];
		sscanf_s(line, "%s %s", name, sizeof(name), num, sizeof(num));
		m_tokenMap->Set(name, TOKENTYPE_DEFINE, 1, num);
	}
	fclose(fp);
	return	true;
}

// OFFSET: 0x0074F0A7
// FUNCTION: fn_21629
bool	CCompiler :: Run(const char *fName, int verDate) 
{
	m_isError	= false;
	m_nSwitch	= 0;
	m_nIf = 0;
    int i ;
	for( i=0;i<MAX_SWITCH;i++ ) 
    {
		m_nSwitchInIf[i] = 0;
	}
	m_nCmd = 0;
	m_isCase	= false;
	m_asm.Comment("===================================================================\n");
	m_asm.Commentf("Load %s", fName);
	
	memset(m_fileName, 0, 256);
	strcpy(m_fileName, fName);

	if (!m_script.Load(fName, verDate)) 
    {
		Error("Load Error %s", fName);
		return	false;
	}
	m_asm.Comment("===================================================================\n");
	for (i=0; i<m_script.GetLineNum(); i++) 
    {
		if (!m_script.Analyze(i) || m_isError) 
        {
//            char buf[2048];
//            sprintf(buf, "file %s line %d: %s", fName, i+1, m_script.GetLine(i));
//            m_asm.Error(buf);
            Error("file %s line %d: %s", fName, i+1, m_script.GetLine(i));
			return	false;
		}
    }
	return	true;
}

// OFFSET: 0x0074F1BA
// FUNCTION: fn_21632
void	CCompiler :: SetCmd(int cmd, char *str) 
{
	m_tokenMap->Set(str, TOKENTYPE_COMMAND, cmd);
}

// OFFSET: 0x0074F1AB
// FUNCTION: fn_21631
bool	CCompiler :: SetBin(char *fName) 
{
	return	m_bin.Set(fName);
}

// OFFSET: 0x0074F19F
// FUNCTION: fn_21630
bool	CCompiler :: SetAsm(char *fName) 
{
	return	m_asm.Set(fName);
}

// OFFSET: 0x0074F070
// FUNCTION: fn_21628
void	CCompiler :: Release()
{
	m_asm.Release();
	m_bin.Release();
	m_gotoInfo.erase(m_gotoInfo.begin(), m_gotoInfo.end());
}

// OFFSET: 0x0074F1D6
// FUNCTION: fn_21633
void	CCompiler :: SetGlobalErrorFunc(GLOBAL_ERROR_FUNC func)
{
	m_globalErrorFunc = func;
}

// OFFSET: 0x0074E91C
// FUNCTION: fn_21621
CCompiler :: CCompiler() 
{
	m_script.RegisterHandler(this);
	m_globalErrorFunc = NULL;

	SetCmd(CMD_BLOCKBREAK, "__block");
	SetCmd(CMD_END, "end");
	SetCmd(CMD_VAR, "var");
	SetCmd(CMD_IF, "if"); 
	SetCmd(CMD_ELSEIF, "elseif"); 
	SetCmd(CMD_ELSE, "else"); 
	SetCmd(CMD_ENDIF, "endif"); 
	SetCmd(CMD_DECLARE, "declare");
	SetCmd(CMD_DEFINE, "define");
	SetCmd(CMD_SWITCH, "choose");
	SetCmd(CMD_CASE, "case");
	SetCmd(CMD_BREAK, "break");
	SetCmd(CMD_DEFAULT, "default");
	SetCmd(CMD_ENDSWITCH, "endchoose");
	SetCmd(CMD_DEFCMD, "defcmd");
	SetCmd(CMD_WHILE, "while"); 
	SetCmd(CMD_ENDWHILE, "endwhile"); 
	SetCmd(CMD_EXITWHILE, "exitwhile"); 

    m_whileBlock = 0;
    m_nSwitch = 0 ;
}

// OFFSET: 0x0074EAED
// FUNCTION: fn_21622
CCompiler :: ~CCompiler() 
{
	m_enumMap.clear();
}
