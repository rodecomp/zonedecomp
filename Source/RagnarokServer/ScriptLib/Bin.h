#ifndef __BIN__
#define __BIN__

//	Bin
//	===

//

//	Revision History
//	2002.07.04	unwook		source coding style changes

#include <stdio.h>
#include "standef.h"

class	CBin {
	public:
				CBin();
				~CBin();
		bool	Set(char *fName);
		void	Release();
		
		int		GetPos();
		void	Seek(int pos);
		void	WriteByte(int n);
		void	WriteWord(int n);
		void	WriteDword(int n);
		void	WriteNum(SCRIPTNUM n);
		void	WriteStr(char *str);

	private:
		FILE *	m_fp;
};

#endif
