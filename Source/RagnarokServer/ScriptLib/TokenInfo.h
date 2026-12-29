#ifndef __TOKEN_INFO__ 
#define __TOKEN_INFO__

//	TokenInfo
//	=========

//	

//	Revision History
//	2002.07.05	unwook		source coding style changes

#pragma warning(disable:4786)

#include	<string>
#include	<map>

using namespace		std;

enum {
	TOKENTYPE_NONE, 
	TOKENTYPE_COMMAND, 
	TOKENTYPE_FUNC, 
	TOKENTYPE_VAR, 
	TOKENTYPE_DEFINE, 
};

struct	TokenInfo {
	long			num;
	unsigned long	type;
	string			str;
	void			Set(char t, long n, char *s = "");
	char *			GetStr();
};

typedef	TokenInfo *		TokenInfoPointer;

class	CTokenMap {
	public:
				CTokenMap();
				~CTokenMap();

		void	Set(const char *name, int type, int num = 0, char *str = "");
		void	Set(const char *name, TokenInfo &info);
		bool	Get(const char *name, TokenInfoPointer &pInfo);
	private:
		map<string, TokenInfo>	m_tokenMap;
};

#endif 
