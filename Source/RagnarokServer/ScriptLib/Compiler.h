#ifndef __COMPILER__ 
#define	__COMPILER__

//	Compiler
//	========

//

//	Revision History
//	2002.07.04	unwook		source coding style changes

#pragma warning(disable:4786)

#include	<stack>
#include    <vector>
#include	<map>
#include	<string>

using namespace		std;

#include	"script.h"
#include	"block.h"
#include	"asm.h"
#include	"bin.h"
#include	"codeenum.h"
#include	"openum.h"
#include	"standef.h"

#define    MAX_SWITCH	30

typedef void (*GLOBAL_ERROR_FUNC)(const char*); 

class	CCompiler : public CScriptHandler {
	public:
		enum {
			CMD_END, 
			CMD_VAR, 
			CMD_IF, 
			CMD_ELSEIF, 
			CMD_ELSE, 
			CMD_ENDIF, 
			CMD_DECLARE, 
			CMD_DEFINE, 
			CMD_SWITCH, 
			CMD_CASE, 
			CMD_BREAK, 
			CMD_DEFAULT, 
			CMD_ENDSWITCH, 
			CMD_DEFCMD, 
			CMD_BLOCKBREAK, 
			CMD_WHILE, 
			CMD_ENDWHILE, 
			CMD_EXITWHILE, 
		};

		struct	GotoInfo {
			int		pos;
			int		id;
		};

				CCompiler();
				~CCompiler();

		bool	LoadEnum(const char *fName, int verDate = 0);
		bool	LoadDef(char *fName);
		bool	SetBin(char *fName);
		bool	SetAsm(char *fName);
		bool	Run(const char *fName, int verDate = 0);
		void	Optimize();
		void	SetCmd(int cmd, char *str);
		void	Release();
		void	SetGlobalErrorFunc(GLOBAL_ERROR_FUNC func);

		bool	OnControl(CScriptLine &line, int cmd);
		bool	OnCommand(CScriptLine &line, int cmd);
		bool	OnFunc(CScriptLine &line, int func, char *parm);
		bool	OnVar(CScriptLine &line, char *var);

	private:
		bool	CmdBlockBreak(CScriptLine &line);
		bool	CmdVar(CScriptLine &line);
		bool	CmdIf(CScriptLine &line);
		bool	CmdElseIf(CScriptLine &line);
		bool	CmdElse(CScriptLine &line);
		bool	CmdEndIf(CScriptLine &line);
		bool	CmdEnd(CScriptLine &line);
		bool	CmdDeclare(CScriptLine &line);
		bool	CmdDefine(CScriptLine &line);
		bool	CmdSwitch(CScriptLine &line);
		bool	CmdCase(CScriptLine &line);
		bool	CmdBreak(CScriptLine &line);
		bool	CmdDefault(CScriptLine &line);
		bool	CmdEndSwitch(CScriptLine &line);
		bool	CmdDefCmd(CScriptLine &line);
		bool	CmdWhile(CScriptLine &line);
		bool	CmdEndWhile(CScriptLine &line);
		bool	CmdExitWhile(CScriptLine &line);

		void	WriteGotoBlock(int block);
		void	WriteCode(int code);
		void	WriteFunc(int func);
		void	WriteCall(char *func);
		void	WriteType(char type);
		void	WriteVar(char *var);
		void	WriteNum(SCRIPTNUM n);
		void	WriteStr(char *str);
		bool	WriteOp(char *op);

		bool	GetDefVar(CScriptLine &line, char *data, int &isNum);

		bool	Value(CScriptLine &line, bool	flag = true);

		bool	IsNum(char *str);
		void	Goto(int block);
		void	Error(char *str, ...);

		bool	CheckSwitchBlock();
		bool	m_isError;
		int 	m_nSwitch;
		bool	m_isCase;

		CBlock		m_block;
		CScript		m_script;
		CAsm		m_asm;
		CBin		m_bin;

//		deque<GotoInfo>		m_gotoInfo;
		vector<GotoInfo>	m_gotoInfo;
		deque<int>			m_label;
		map<int, bool>		m_blockCheckMap;

		stack<int>			m_whileStack; 
		int					m_nIf;
		int					m_nSwitchInIf[MAX_SWITCH];
		int					m_whileBlock; 
		int					m_nCmd;

		GLOBAL_ERROR_FUNC	m_globalErrorFunc;
		char				m_fileName[256];
	public:
		// the names LoadEnum read and their numbers, +0x250 (the first of a name counts)
		const map<string, int>&	GetEnumMap() const { return m_enumMap; }
		void	GetEnumMap(map<string, int> &enumMap) const;

	private:
		map<string, int>	m_enumMap;
};

#endif 
