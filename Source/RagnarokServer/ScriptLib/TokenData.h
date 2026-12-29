#ifndef __TOKEN_DATA__ 
#define	__TOKEN_DATA__

//	TokenData
//	=========

//	

//	Revision History
//	2002.07.05	unwook		source coding style changes

#pragma warning(disable:4786)

#include	<string>

#include	"standef.h"

using namespace std;

struct	TokenData {
	enum {
		NUM, 
		STR, 
		FLOAT, 
		DOUBLE, 
	};

	string	str;
	SCRIPTNUM	num;
	char	type;

			TokenData();
			TokenData(const TokenData &data);

	void	SetType(int t);
	void	Set(const char *s);
	void	Set(const int n);
	void	Set(const __int64 n);
	void	Set(const float f);
	void	Set(const double d);

	char *	GetStr();
	SCRIPTNUM	GetNum();
	float	GetFloat();
	double	GetDouble();

	bool	IsNum();
	bool	IsStr();
	bool	IsFloat();

				operator char*() { return GetStr(); }
				operator const char*() { return (const char *)GetStr(); }
				operator int() { return	(int)GetNum(); }	
				operator float() { return GetFloat(); }
				operator double() { return	GetDouble(); }

	TokenData&	operator+(TokenData &tokenData);
	TokenData&	operator-(TokenData &tokenData);
	TokenData&	operator*(TokenData &tokenData);
	TokenData&	operator/(TokenData &tokenData);
	TokenData&	operator%(TokenData &tokenData);
	TokenData&	operator++(int);	// a++
	TokenData&	operator++();		// ++a
	TokenData&	operator--(int);	// a--
	TokenData&	operator--();		// --a

	void		operator=(const int n);
	void		operator=(const __int64 n);
	void		operator=(const char *s);
	void		operator=(const float f);
	void		operator=(const double d);
	void		operator=(string& s);
	void		operator=(const TokenData& data);

	void		operator+=(TokenData &tokenData);
	void		operator-=(TokenData &tokenData);
	void		operator*=(TokenData &tokenData);
	void		operator/=(TokenData &tokenData);
	void		operator%=(TokenData &tokenData);

	bool		operator==(TokenData &tokenData);
	bool		operator>=(TokenData &tokenData);
	bool		operator<=(TokenData &tokenData);
	bool		operator!=(TokenData &tokenData);
	bool		operator>(TokenData &tokenData);
	bool		operator<(TokenData &tokenData);
	bool		operator&&(TokenData &tokenData);
	bool		operator||(TokenData &tokenData);
};

// OFFSET: 0x0074D3E6
// FUNCTION: fn_21551
inline	TokenData :: TokenData() 
{
	str = "";
	num = 0;
	type = 0;
}

// OFFSET: 0x0074D39B
// FUNCTION: fn_21550
inline	TokenData :: TokenData(const TokenData &data) 
{
	str = data.str;
	num = data.num;
	type = data.type;
}

// OFFSET: 0x0074D432
// FUNCTION: fn_21552
inline void	TokenData :: operator=(const TokenData& data)
{
	str = data.str;
	num = data.num;
	type = data.type;
}
#endif 
