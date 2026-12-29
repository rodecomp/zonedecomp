#include	"compiler.h"
#include "../shared/AegisChanges.h"

// OFFSET: 0x00752F42
// FUNCTION: fn_21774
bool	CCompiler :: Value(CScriptLine &line, bool flag) 
{
	char	data[STR_MAXLEN];
	char	op[STR_MAXLEN];
	while (1) 
    {
		line.Skip(" \t[");

		if (line.GetParse(data, '"')) 
        {
			if (strlen(data) >= 250) 
            {
				Error("Value: 250 \xba\xb8\xb4\xd9 \xb1\xe4 \xb9\xae\xc0\xda\xbf\xad %s", data);
				return	false;
			}
			WriteStr(data);
		} else if (line.GetParse(data, '#')) 
        {
			TokenInfoPointer	tokenInfo;
			if (!m_tokenMap->Get(data, tokenInfo)) 
            {
				Error("Value: [%s]  is not in a token map - GetParse", data);
				return	false;
			}
			if (tokenInfo->num) 
                WriteNum(atoi(tokenInfo->GetStr()));
			else WriteStr (tokenInfo->GetStr());
		} 
        else if (line.GetWord(data, "%!=+-/*&|>< \t[],")) 
        {
			if (IsNum(data)) WriteNum(atoi(data));
			else 
            {
				TokenInfoPointer	tokenInfo;

				if (!m_tokenMap->Get(data, tokenInfo)) 
                {
					Error("Value: [%s] is not in a token map - GetWord", data);
					return	false;
				}
				switch (tokenInfo->type) 
                {
					case	TOKENTYPE_VAR:
						WriteVar(data);
						break;
					case	TOKENTYPE_DEFINE:
						if (tokenInfo->num)
                        {
                            WriteNum(atoi(tokenInfo->GetStr()));
                        }
						else 
                        {
                            WriteStr (tokenInfo->GetStr());
                        }
						break;
					case	TOKENTYPE_FUNC:					
						WriteCall(data);
						if (!OnFunc(line, tokenInfo->num, tokenInfo->GetStr())) 
                        {
							Error("Value: Func \xbf\xa1\xb7\xaf");
							return	false;
						}
						break;
                    default: {
//						    Error("Value: token %s can not be used line:%s", data, line.GetBase());
                            char buff[2048];
                            sprintf_s(buff, sizeof(buff), "Value: %s \xc5\xe4\xc5\xab\xc0\xba \xbb\xe7\xbf\xeb\xb5\xc9\xbc\xf6 \xbe\xf8\xbd\xc0\xb4\xcf\xb4\xd9 line:%s", data, line.GetBase());
                            Error(buff);
						    return	false;
                        }
						break;
				}										
			}
		} else {
//			if (flag) Error("Value: no value line:%s", line.GetBase());
			return	false;
		}

		line.Skip(" \t,");
		if (!line.GetOperator(op, "%=+-/*&|><!")) break;

		if (!WriteOp(op)) {
			Error("Value: \xbf\xac\xbb\xea\xc0\xda\xb0\xa1 \xbe\xf8\xbd\xc0\xb4\xcf\xb4\xd9");
			return	false;
		}
	}	
	line.Skip("]");
	WriteOp(";");
	return	true;
}

// OFFSET: 0x00752D97
// FUNCTION: fn_21773
bool	CCompiler :: OnVar(CScriptLine &line, char *name) 
{
	char	op[STR_MAXLEN];
	line.Skip(" \t");
	if (!line.GetOperator(op, "=+-*/%")) {
		if (!op[0]) return	true;
        Error("OnVar1: [%s] \xb4\xc2 \xbb\xe7\xbf\xeb\xc7\xd2 \xbc\xf6 \xbe\xf8\xb4\xc2 \xbf\xac\xbb\xea\xc0\xda\xc0\xd4\xb4\xcf\xb4\xd9", op);
		return	false;
	}

	int		code = 0;
	if (!strcmp(op, "="))		code = CODE_MOV;
	else if (!strcmp(op, "+=")) code = CODE_ADD;
	else if (!strcmp(op, "-=")) code = CODE_SUB;
	else if (!strcmp(op, "*=")) code = CODE_MUL;
	else if (!strcmp(op, "/=")) code = CODE_DIV;
	else if (!strcmp(op, "++")) code = CODE_INC;
	else if (!strcmp(op, "--")) code = CODE_DEC;
	else if (!strcmp(op, "%=")) code = CODE_MOD;
	else {
		Error("OnVar2: [%s] \xb4\xc2 \xbb\xe7\xbf\xeb\xc7\xd2 \xbc\xf6 \xbe\xf8\xb4\xc2 \xbf\xac\xbb\xea\xc0\xda\xc0\xd4\xb4\xcf\xb4\xd9", op);
		return	false;
	}
	WriteCode(code);
	WriteVar(name);
	if (code==CODE_INC || code==CODE_DEC) return	true;
	if (!Value(line)) {
        Error("%s \xb4\xeb\xc0\xd4\xbf\xa1 \xc7\xca\xbf\xe4\xc7\xd1 \xb0\xaa\xc0\xcc \xbe\xf8\xbd\xc0\xb4\xcf\xb4\xd9", name);
		return	false;
	}
	return	true;
}

// OFFSET: 0x00752D41
// FUNCTION: fn_21772
bool	CCompiler :: IsNum(char *str) 
{
	char	tmp[11] = "0123456789";

	while (*str) {
//		if (!isdigit(*str)) return	false;
		if (strchr(tmp, *str) == NULL) return	false;
		str++;
	}
	return	true;
}
