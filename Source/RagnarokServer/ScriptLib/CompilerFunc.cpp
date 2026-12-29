#include	"compiler.h"
#include "../shared/AegisChanges.h"
#include	<windows.h>

// OFFSET: 0x00752BD4
// FUNCTION: fn_21771
bool	CCompiler :: OnFunc(CScriptLine &line, int func, char *parm) 
{
	if (!CheckSwitchBlock()) return	false;

	if (m_blockCheckMap.find(func) != m_blockCheckMap.end()) {
		if (!m_block.IsComplete()) {
			//Error("an if or multiple-choice block above is not complete.\n check with __block");
			return	0;
		}		
	}

	WriteCode(CODE_FUNC);
	WriteFunc(func);

	char *	pc = parm;
	while (*pc) {
		if (*pc == '.') break;
		else if (*pc == 't') {
			char	temp[STR_MAXLEN];
			line.Skip(" \t");
			line.GetWord(temp, " \t");
			pc++;
			continue;
		}
		WriteType(*pc);

		bool	flag;
		if (*pc == '?') flag = false;
		else flag = true; 

		if (!Value(line, flag)) {
            if (flag) {
                char temp[STR_MAXLEN];
                sprintf_s(temp, sizeof(temp), "\xc7\xd4\xbc\xf6 \xc6\xc4\xb6\xf3\xb9\xcc\xc5\xcd \xbf\xa1\xb7\xaf %s [%c]", parm, *pc);
                Error(temp);
            } else {
				WriteVar("NULL");
				WriteOp(";");
				break;
			}
			return	false;
		}	
		if (flag) pc++;
	}
	WriteType(';');
	return	true;
}
