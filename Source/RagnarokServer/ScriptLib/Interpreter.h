#ifndef __INTERPRETER__ 
#define	__INTERPRETER__

//	Interpreter
//	===========

//

//	Revision History
//	2002.07.04	unwook		source coding style changes

#pragma warning(disable:4786)

#include	<deque>
#include	<string>
#include	<map>
#include	<stack>

using namespace std;

#include	"codeenum.h"
#include	"openum.h"
#include	"tokendata.h"
#include	"standef.h"

typedef unsigned char	BYTE;
typedef unsigned short	WORD;
typedef unsigned long	DWORD;

typedef deque<TokenData>	ParmQ;

class	CBinBuf;

struct	VarMap {
	map<string, TokenData>	data;
			// OFFSET: 0x0074E13B
			// FUNCTION: fn_21593
			VarMap() { Clear(); }
	bool	IsEmpty() { return	data.empty(); }
	void	Clear();
	AEGIS_NOINLINE void	Set(const char *str, const TokenData &t);  // the base build keeps it out of line (CodePop calls it)
	bool	Get(const char *str, TokenData &t);
	bool	IsExist(const char *str);
};

// OFFSET: 0x0074E35A
// FUNCTION: fn_21602
inline void		VarMap :: Clear()
{
	data.clear();
	data["NULL"] = 0;
}

// OFFSET: 0x0074E68B
// FUNCTION: fn_21609
inline void		VarMap :: Set(const char *str, const TokenData &t) 
{
	data[str] = t;
}

// OFFSET: 0x0074E3FF
// FUNCTION: fn_21604
inline bool		VarMap :: Get(const char *str, TokenData &t) 
{
	map<string, TokenData>::iterator	mapi = data.find(str);
	if (mapi == data.end()) return	false;
	t = mapi->second;
	return	true;
}

inline bool		VarMap :: IsExist(const char *str) 
{
	map<string, TokenData>::iterator	mapi = data.find(str);
	if (mapi == data.end()) return	false;
	return	true;
}

class	CInterpretHandler {
	public:
						CInterpretHandler();
						~CInterpretHandler();

		void			SetVarMap(VarMap *varMap);

		virtual bool	OnFunc(int func, ParmQ &parm, TokenData &ret) = 0;
		virtual void	OnError(const char *str) = 0;

	protected:
		VarMap *		m_varMap;
};

class	CInterpreter {
	public:
				CInterpreter();
				~CInterpreter();

		void	Clear();
		void	RegisterHandler(CInterpretHandler *handler);

		bool	Scan(CBinBuf *binBuf, int pos);
		bool	Run(CBinBuf *binBuf, int pos, bool gotoLock = false);

		bool	Proc();
		int		GetCurPos();
		void	SetVar(const char *var, int value);
         int            GetPos() ;

	protected:
		virtual bool	CodeFunc(TokenData &ret);
		virtual bool	CodeMov();
		virtual bool	CodeAdd();
		virtual bool	CodeSub();
		virtual bool	CodeMul();
		virtual bool	CodeDiv();
		virtual bool	CodeMod();
		virtual bool	CodeInc();
		virtual bool	CodeDec();
		virtual bool	CodeCmp();
		virtual bool	CodeGoto();
		virtual bool	CodePush();
		virtual bool	CodePop();
		virtual bool	CodeCase();

		bool			CheckType(char c);
		bool			ReadCode(int &c);
		bool			ReadNum(SCRIPTNUM &n);
		bool			ReadStr(char *str, int strSize);
		bool			ReadValue(TokenData &ret);
		bool			ReadVar(char *var, int varSize);

		void			Error(char *str, ...);
       
		VarMap			m_varMap;

	private:
		bool	Goto(int pos);

		bool	PeekByte(BYTE &data);
		bool	GetByte(BYTE &data);
		bool	GetWord(WORD &data);
		bool	GetDword(DWORD &data);
		bool	GetNum(SCRIPTNUM &data);
		bool	GetStr(char *str, int strSize);

		stack<TokenData>		m_tokenDataStack;
		CInterpretHandler *		m_handler;

		char *	m_bin;
		int		m_pos;
		int		m_size;

		bool	m_scan;
		bool	m_gotoLock;
};


#endif 
