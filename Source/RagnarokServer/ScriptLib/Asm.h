#ifndef __ASM__
#define __ASM__

//	Asm
//	===

//

//	Revision History
//	2002.07.04	unwook		source coding style changes

#include	<stdio.h>

class	CAsm {
	public:
				CAsm();
				~CAsm();
		bool	Set(char *fName);
		void	Release();

		void	Line(int addr);
		void	Put(char *str);
		void	Putf(char *str, ...);
		void	Error(char *str);
		void	Errorf(char *str, ...);
		void	Comment(char *str);
		void	Commentf(char *str, ...);

	private:
		FILE *	m_fp;
		int		m_linePos;
};

#endif