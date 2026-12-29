#ifndef __BLOCK__ 
#define	__BLOCK__

//	Block
//	=====

//

//	Revision History
//	2002.07.04	unwook		source coding style changes

#pragma warning(disable:4786)

#include	<stack>
#include	<map>

using namespace		std;

class	CBlock {
	public:
				CBlock();
				~CBlock();
		bool	Start(int info = 0);
		bool	Link(int info = 0);
		bool	End(int info = 0);
		int		GetStartId();
		int		GetCurId();
		int		GetNextId();
		int		GetEndId();
		bool	GetInfo(int id, int &info);
		void	GetStrInfo(char *buf, int bufSize);
		bool	IsComplete();

	private:
		void	Label(int id, int info);

		int		m_alloc;
		int		m_pos;
		int		m_step;
		int		m_depth;

		stack<int>		m_posStack;
		stack<int>		m_stepStack;
		map<int, int>	m_infoMap;
};

#endif 
