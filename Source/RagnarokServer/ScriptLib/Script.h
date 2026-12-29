#ifndef __SCRIPT__ 
#define	__SCRIPT__

//	Script
//	======

//	

//	Revision History
//	2002.07.05	unwook		source coding style changes

#pragma warning(disable:4786)

#include	<deque>

using namespace std;

#include	"tokeninfo.h"

class	CScriptLine {
	public:
				CScriptLine(char *line);
				~CScriptLine();

		bool	IsEmpty();
		bool	GetWord(char *word, char *sep);
		bool	GetNum(int &n, char *sep);
		bool	GetFloat(float &f, char *sep);
		bool	GetOperator(char *op, char *filter);
		bool	GetParse(char *str, char start, char end);
		bool	GetParse(char *str, char div);
		void	Skip(char *filter);
		char *	GetCur();
		char *	GetBase();

	private:
		char *	m_line;
		char *	m_cur;
};

class	CScriptHandler {
	public:
						CScriptHandler();
						~CScriptHandler();

		virtual bool	OnControl(CScriptLine &line, int cmd) = 0;
		virtual bool	OnCommand(CScriptLine &line, int cmd) = 0;
		virtual bool	OnFunc(CScriptLine &line, int func, char *parm) = 0;
		virtual bool	OnVar(CScriptLine &line, char *var) = 0;

		void			SetTokenMap(CTokenMap *tokenMap);
		bool			AnalyzeLine(char *str);

	protected:
		CTokenMap *		m_tokenMap;

		bool			AnalyzeParse(char *str);

		virtual void	Error(char *str, ...) = 0;
};

class	CScript {
	public:
				CScript();
				~CScript();
		void	Clear();
		bool	Load(const char *fName, int verDate);
		bool	Analyze(int pos);
		void	RegisterHandler(CScriptHandler *handler);

		int		GetLineNum();
		char *	GetLine(int pos);

	private:		

		void	DivideLine();
		void	RemoveComment();

		char *	m_buf;
		int		m_bufSize;

		bool	m_comment;

		deque<char *>		m_line;
		CTokenMap			m_tokenMap;
		CScriptHandler *	m_handler;
};

#endif 