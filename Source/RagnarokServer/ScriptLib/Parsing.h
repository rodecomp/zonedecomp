#ifndef __PARSING__ 
#define	__PARSING__

//	Parsing
//	=======

//	

//	Revision History
//	2002.07.05	unwook		source coding style changes

#include	<stdio.h>
#include	<stdarg.h>
#include	"standef.h"

#pragma warning(disable:4786)

#include	<string>
#include	<stack>

using namespace		std;

class	CParsing {
	public:
				CParsing();
				~CParsing();
		bool	Run(char *line, char *reg);
		bool	Get(char *line);
		char *	Get(int pos);
		int		GetNum();

	private:
		deque<string>	m_phase;

		char	m_form[STR_MAXLEN]; 
		char *	Form(char *str, ...);
};

#endif 
