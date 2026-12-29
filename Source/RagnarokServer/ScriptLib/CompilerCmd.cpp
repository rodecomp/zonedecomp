#include	"compiler.h"
#include "../shared/AegisChanges.h"

// OFFSET: 0x00751ECA
// FUNCTION: fn_21748
bool	CCompiler :: CheckSwitchBlock() 
{
	if (0 < m_nSwitch) 
    {
		if (m_isCase) 
            return	true;
		else if( m_nCmd==CMD_ENDIF) 
            return	true;
		else 
        {
//			Error("in a switch-endswitch block, commands may be used only inside case-break");
			Error(" file name : %s - at switch-endswitch just can use command in case-break!", m_fileName);
			return	false;
		}
	}
	return	true;
}

// OFFSET: 0x00751EFC
// FUNCTION: fn_21749
bool	CCompiler :: CmdBlockBreak(CScriptLine &line) 
{
	char	info[256];
	m_block.GetStrInfo(info, sizeof(info));
//	Error("current block info - %s", info);
	Error("current block info - %s", info);
	return	false;
}

// OFFSET: 0x00752156
// FUNCTION: fn_21753
bool	CCompiler :: CmdDefCmd(CScriptLine &line) 
{
	if (!CheckSwitchBlock()) return	false;

	char	name[STR_MAXLEN];
	char	data[STR_MAXLEN];
	line.Skip(" \t");
	if (!line.GetWord(name, " \t")) {
//		Error("no command to define");
		Error("there are no define command");
		return	false;
	}

	line.Skip(" \t");
	if (!line.GetWord(data, " \t")) {
//		Error("no base command");
		Error("there are no base command");
		return	false;
	}

	TokenInfoPointer	pTokenInfo;
	if (!m_tokenMap->Get(data, pTokenInfo)) {
//		Error("there is no command called %s", data);
		Error("%s not exist", data);
		return	false;
	}
	m_tokenMap->Set(name, pTokenInfo->type, pTokenInfo->num, pTokenInfo->GetStr());
	return	true;
}

// OFFSET: 0x007526D5
// FUNCTION: fn_21766
bool	CCompiler :: GetDefVar(CScriptLine &line, char *data, int &isNum) 
{
	if (!CheckSwitchBlock()) return	false;

	if (!line.GetWord(data, " \t+-")) {
//		Error("no definition or number");
		Error("there are no define or number");
		return	false;
	}

	if (IsNum(data)) {
		isNum = 1;
		return	true;
	}
	TokenInfoPointer	pTokenInfo;
	if (!m_tokenMap->Get(data, pTokenInfo)) {
//		Error("%s is an undefined token", data);
		Error("%s - not defined token", data);
		return	false;
	}

	strcpy(data, pTokenInfo->str.c_str());
	isNum = pTokenInfo->num;

	char	op[STR_MAXLEN];
	if (line.GetOperator(op, "+-") && isNum) {
		char	num[STR_MAXLEN];
		int		n = atoi(data);
		if (!strcmp(op, "++")) n++;
		else if (!strcmp(op, "--")) n--;
		else {
//			Error("%s is not a usable definition operator", op);
			Error("%s can not use define operater", op);
			return	false;
		}
		sprintf_s(num, sizeof(num), "%d\n", n);
		pTokenInfo->str = num;
	}	
	return	true;
}

// OFFSET: 0x00752248
// FUNCTION: fn_21755
bool	CCompiler :: CmdDefine(CScriptLine &line) 
{
	if (!CheckSwitchBlock()) return	false;

	char	name[STR_MAXLEN];
	char	data[STR_MAXLEN];
	int		isNum;
	line.Skip(" \t");
	if (!line.GetWord(name, " \t")) {
//		Error("no definition name");
		Error("no define name");
		return	false;
	}
	line.Skip(" \t");
	if (line.GetParse(data, '"')) isNum = 0;
	else if (!GetDefVar(line, data, isNum)) {
//		Error("problem in the declared value of the definition");
		Error("problem of define value");
		return	false;
	}

	m_tokenMap->Set(name, TOKENTYPE_DEFINE, isNum, data);

	m_asm.Commentf("define %s %s", name, data);
	return	true;
}

// OFFSET: 0x00751FC4
// FUNCTION: fn_21752
bool	CCompiler :: CmdDeclare(CScriptLine &line) 
{
	if (!CheckSwitchBlock()) return	false;

	int		isNum = 0;
	char	func[STR_MAXLEN];
	char	parm[STR_MAXLEN];
	char	code[STR_MAXLEN];
	char	sp[STR_MAXLEN];
	
	line.Skip(" \t");

	if (!line.GetWord(func, " \t")) {
//		Error("no function name");
		Error("no func name");
		return	false;
	}
	line.Skip(" \t");
	if (!line.GetWord(parm, " \t")) {
//		Error("no parameter info");
		Error("no parameter info");
		return	false;
	}
	line.Skip(" \t");
	if (!GetDefVar(line, code, isNum)) {
//		Error("problem in the function code");
		Error("there are problem func code part");
		return	false;
	}
	line.Skip(" \t");
	line.GetWord(sp, " \t");
	if (!isNum) {
//		Error("a function code can only be a number");
		Error("just only number at func code");
		return	false;
	}

	m_tokenMap->Set(func, TOKENTYPE_FUNC, atoi(code), parm);
	m_asm.Commentf("declare %s %s %s", func, parm, code);

	if (!strcmp(sp, "blockcheck")) {
		m_blockCheckMap[atoi(code)] = true;
		m_asm.Comment("block check func");
	}
	return	true;
}

// OFFSET: 0x007525AD
// FUNCTION: fn_21764
bool	CCompiler :: CmdVar(CScriptLine &line) 
{
	if (!CheckSwitchBlock()) return	false;

	char	var[STR_MAXLEN];

	line.Skip(" \t");
	if (!line.GetWord(var, "= \t")) {
		//Error("no variable name");
		Error("no value name");
		return	false;
	}
	m_tokenMap->Set(var, TOKENTYPE_VAR);
	if (!OnVar(line, var)) return	false;
	m_asm.Commentf("int %s", var);
	return	true;
}

// OFFSET: 0x0075265C
// FUNCTION: fn_21765
bool	CCompiler :: CmdWhile(CScriptLine &line) 
{
	if (!CheckSwitchBlock()) return	false;

	m_whileStack.push(m_whileBlock); 

	WriteCode(CODE_CMP);
	if (!Value(line)) {
//		Error("if error");
		Error("if error"); 
		return	false;
	}
	m_asm.Putf("not ");

	m_whileBlock = m_block.GetEndId();
	WriteGotoBlock(m_whileBlock); 
	return	true;
}

// OFFSET: 0x00752491
// FUNCTION: fn_21761
bool	CCompiler :: CmdExitWhile(CScriptLine &line) 
{
	if (!CheckSwitchBlock()) return	false;
	Goto(m_whileBlock); 
	return	true;
}

// OFFSET: 0x0075243C
// FUNCTION: fn_21760
bool	CCompiler :: CmdEndWhile(CScriptLine &line) 
{
	if (!CheckSwitchBlock()) return	false;
	if (m_whileStack.size() == 0) {
//		Error("while-endwhile counts do not match");
		Error("while - endwhile not match number");
		return	false;
	}
	m_whileBlock = m_whileStack.top();
	m_whileStack.pop();
	return	true;
}

// OFFSET: 0x007524B0
// FUNCTION: fn_21762
bool	CCompiler :: CmdIf(CScriptLine &line) 
{
	if (!CheckSwitchBlock()) return	false;

	WriteCode(CODE_CMP);
	if (!Value(line)) {
//		Error("if error");
		Error("if error"); 
		return	false;
	}
	m_asm.Putf("not ");
	m_nIf++;
	WriteGotoBlock(m_block.GetNextId());
	return	true;
}

// OFFSET: 0x00752336
// FUNCTION: fn_21756
bool	CCompiler :: CmdElseIf(CScriptLine &line) 
{
	if (!CheckSwitchBlock()) return	false;

	WriteCode(CODE_CMP);
	if (!Value(line)) {
//		Error("if error");
		Error("if error"); 
		return	false;
	}
	m_asm.Putf("not ");
	WriteGotoBlock(m_block.GetNextId());
	return	true;
}

// FOLDED: fn_21754
bool	CCompiler :: CmdElse(CScriptLine &line) 
{
	if (!CheckSwitchBlock()) return	false;
	return	true;
}

// OFFSET: 0x007523B6
// FUNCTION: fn_21758
bool	CCompiler :: CmdEndIf(CScriptLine &line) 
{
	if (!CheckSwitchBlock()) return	false;

	if( m_nSwitchInIf[m_nIf]>0 ) {
		Error("there are not endchoose commanded in if block!");
	}
	m_nIf--;
	return	true;
}

// OFFSET: 0x0075239B
// FUNCTION: fn_21757
bool	CCompiler :: CmdEnd(CScriptLine &line) 
{
	if (!CheckSwitchBlock()) return	false;

	WriteCode(CODE_END);
	return	true;
}

// OFFSET: 0x0075251B
// FUNCTION: fn_21763
bool	CCompiler :: CmdSwitch(CScriptLine &line) 
{
	if (!CheckSwitchBlock()) return	false;

	WriteCode(CODE_PUSH);
	WriteVar("$case");

	WriteCode(CODE_MOV);
	WriteVar("$case");

	if (!Value(line)) {
//		Error("switch error");
		Error("switch error"); 
		return	false;
	}

	m_nSwitch++;
	if( m_nIf>0 ) {
		if( m_nSwitchInIf[m_nIf]<MAX_SWITCH ) {
			m_nSwitchInIf[m_nIf]++;
		}
		else {
			Error("too many choosemenu command in if block");
		}
	}
	return	true;
}

// OFFSET: 0x00751F68
// FUNCTION: fn_21751
bool	CCompiler :: CmdCase(CScriptLine &line) 
{
	WriteCode(CODE_CASE);
	if (!Value(line)) {
//		Error("case error");
		Error("case error");
		return	false;
	}
	m_asm.Putf("not ");
	WriteGotoBlock(m_block.GetNextId());
	m_isCase = true;
	return	true;
}

// OFFSET: 0x00751F4C
// FUNCTION: fn_21750
bool	CCompiler :: CmdBreak(CScriptLine &line) 
{
	if (!CheckSwitchBlock()) return	false;

	if( m_nSwitch==1 ) m_isCase = false;
	return	true;
}

// OFFSET: 0x0075223B
// FUNCTION: fn_21754
bool	CCompiler :: CmdDefault(CScriptLine &line) 
{
	if (!CheckSwitchBlock()) return	false;
	return	true;
}

// OFFSET: 0x007523F2
// FUNCTION: fn_21759
bool	CCompiler :: CmdEndSwitch(CScriptLine &line) 
{
	if ( m_nSwitch==0 ) {
		Error("none choosemenu commanded before");
	}
	m_nSwitch--;
	if( m_nIf>0 ) {
		m_nSwitchInIf[m_nIf]--;
	}
	WriteCode(CODE_POP);
	WriteVar("$case");
	return	true;
}

// OFFSET: 0x0075286C
// FUNCTION: fn_21768
bool	CCompiler :: OnCommand(CScriptLine &line, int cmd) 
{
	m_nCmd = cmd;

	switch (cmd) {
		case	CMD_END:		return	CmdEnd(line); break;
		case	CMD_VAR:		return	CmdVar(line); break;
		case	CMD_IF:			return  CmdIf(line); break;
		case	CMD_ELSEIF:		return	CmdElseIf(line); break;
		case	CMD_ELSE:		return	CmdElse(line); break;
		case	CMD_ENDIF:		return	CmdEndIf(line); break;
		case	CMD_DECLARE:	return	CmdDeclare(line); break;
		case	CMD_DEFINE:		return	CmdDefine(line); break;
		case	CMD_SWITCH:		return	CmdSwitch(line); break;
		case	CMD_CASE:		return	CmdCase(line); break;
		case	CMD_BREAK:		return	CmdBreak(line); break;
		case	CMD_DEFAULT:	return	CmdDefault(line); break;
		case	CMD_ENDSWITCH:	return	CmdEndSwitch(line); break;
		case	CMD_DEFCMD:		return	CmdDefCmd(line); break;
		case	CMD_BLOCKBREAK:	return	CmdBlockBreak(line); break;
		case	CMD_WHILE:		return	CmdWhile(line); break;
		case	CMD_ENDWHILE:	return	CmdEndWhile(line); break;
		case	CMD_EXITWHILE:	return	CmdExitWhile(line); break;
		default:	
//			Error("unknown command code %d", cmd);
			Error("cant identify func code%d",cmd); 
			break;
	}	
	return	false;
}

// OFFSET: 0x007529AC
// FUNCTION: fn_21769
bool	CCompiler :: OnControl(CScriptLine &line, int cmd) 
{
	switch (cmd) {
		case	CMD_WHILE:
		case	CMD_SWITCH:
		case	CMD_IF:
			if (!m_block.Start(m_bin.GetPos())) {
//				Error("too many blocks");
				Error("too many block number");
				return	false;
			}
			m_asm.Commentf("block %d-%d id%d  addr hex[%d]", m_block.GetCurId()>>8, m_block.GetCurId()&0xff, m_block.GetCurId(), m_bin.GetPos());
			break;
		case	CMD_BREAK:
			Goto(m_block.GetEndId());
			break;
		case	CMD_DEFAULT:
		case	CMD_CASE:
			if (!m_block.Link(m_bin.GetPos())) {
//				Error("too many linked blocks");
				Error("too many linked block number");
				return	false;
			}
			m_asm.Commentf("block %d-%d id%d  addr hex[%d]", m_block.GetCurId()>>8, m_block.GetCurId()&0xff, m_block.GetCurId(), m_bin.GetPos());
			break;
		case	CMD_ELSEIF:
		case	CMD_ELSE:			
			Goto(m_block.GetEndId());
			if (!m_block.Link(m_bin.GetPos())) {
//				Error("too many linked blocks");
				Error("too many linked block number");
				return	false;
			}
			m_asm.Commentf("block %d-%d id%d  addr hex[%d]", m_block.GetCurId()>>8, m_block.GetCurId()&0xff, m_block.GetCurId(), m_bin.GetPos());
			break;
		case	CMD_ENDWHILE:
			Goto(m_block.GetStartId());
		case	CMD_ENDSWITCH:
		case	CMD_ENDIF:		
			if (!m_block.Link(m_bin.GetPos())) {
//				Error("too many linked blocks");
				Error("too many linked block number");
				return	false;
			}
			m_asm.Commentf("block %d-%d id%d  addr hex[%d]", m_block.GetCurId()>>8, m_block.GetCurId()&0xff, m_block.GetCurId(), m_bin.GetPos());
			m_asm.Commentf("block %d-255 id%d  addr hex[%d]", m_block.GetCurId()>>8, ((m_block.GetCurId()>>8)<<8) | 0xff, m_bin.GetPos());
			if (!m_block.End(m_bin.GetPos())) {
//				Error("block {} counts do not match");
				Error("block {} not match number");
				return	false;
			}			
			break;
	}
	return	true;
}

// OFFSET: 0x00752850
// FUNCTION: fn_21767
void	CCompiler :: Goto(int block) 
{
	WriteCode(CODE_GOTO);
	WriteGotoBlock(block);
}

// OFFSET: 0x00752B73
// FUNCTION: fn_21770
void	CCompiler :: WriteGotoBlock(int block) 
{
	GotoInfo gotoInfo = { m_bin.GetPos(), block };
	m_gotoInfo.push_back(gotoInfo);
	m_asm.Putf("[addr %x] goto %d-%d\tid", gotoInfo.pos, block>>8, block&0xff);
	WriteNum(block);
}
