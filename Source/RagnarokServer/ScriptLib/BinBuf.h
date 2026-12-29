#ifndef __BIN_BUF__
#define __BIN_BUF__

//	BinBuf
//	======

//

//	Revision History
//	2002.07.04	unwook		source coding style changes

class	CBinBuf {
	public:
				CBinBuf();
				~CBinBuf();

		void	Clear();
		bool	Load(char *fName);
		char *	GetBase();
		int		GetSize();
	private:
		char *	m_buf;
		int		m_bufSize;
};

#endif
