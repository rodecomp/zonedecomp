#include	"tokendata.h"
#include	"standef.h"
#include "../shared/AegisChanges.h"


#pragma warning ( disable : 4996 )

// OFFSET: 0x0074DB67
// FUNCTION: fn_21570
bool	TokenData :: operator&&(TokenData &tokenData) 
{
	switch (type) {
		case	STR:	return (GetStr()[0] && tokenData.GetStr()[0]); break;
		case	NUM:	return (GetNum() && tokenData.GetNum()); break;
		case	FLOAT:	return (GetFloat() && tokenData.GetFloat()); break;
		case	DOUBLE:	return (GetDouble() && tokenData.GetDouble()); break;
	}
	return	false;
}

// OFFSET: 0x0074DC32
// FUNCTION: fn_21571
bool	TokenData :: operator||(TokenData &tokenData) 
{
	switch (type) {
		case	STR:	return (GetStr()[0] || tokenData.GetStr()[0]); break;
		case	NUM:	return (GetNum() || tokenData.GetNum()); break;
		case	FLOAT:	return (GetFloat()  || tokenData.GetFloat()); break;
		case	DOUBLE:	return (GetDouble()  || tokenData.GetDouble()); break;
	}
	return	false;
}

// OFFSET: 0x0074D496
// FUNCTION: fn_21557
bool	TokenData :: operator==(TokenData& tokenData) 
{
	switch (type) {
//		case	STR:	return (GetStr() == tokenData.GetStr()); break;
		case	STR:	return (strcmp(GetStr(),tokenData.GetStr()) == 0); break;
		case	NUM:	return (GetNum() == tokenData.GetNum()); break;
		case	FLOAT:	return (GetFloat() == tokenData.GetFloat()); break;
		case	DOUBLE:	return (GetDouble() == tokenData.GetDouble()); break;
	}
	return	false;
}

// OFFSET: 0x0074DAB3
// FUNCTION: fn_21569
bool	TokenData :: operator>=(TokenData& tokenData) 
{
	switch (type) {
//		case	STR:	return (GetStr() >= tokenData.GetStr()); break;
		case	STR:	return (strcmp(GetStr(),tokenData.GetStr()) >= 0); break;
		case	NUM:	return (GetNum() >= tokenData.GetNum()); break;
		case	FLOAT:	return (GetFloat() >= tokenData.GetFloat()); break;
		case	DOUBLE:	return (GetDouble() >= tokenData.GetDouble()); break;
	}
	return	false;
}

// OFFSET: 0x0074D94B
// FUNCTION: fn_21567
bool	TokenData :: operator<=(TokenData& tokenData) 
{
	switch (type) {
//		case	STR:	return (GetStr() <= tokenData.GetStr()); break;
		case	STR:	return (strcmp(GetStr(),tokenData.GetStr()) <= 0); break;
		case	NUM:	return (GetNum() <= tokenData.GetNum()); break;
		case	FLOAT:	return (GetFloat() <= tokenData.GetFloat()); break;
		case	DOUBLE:	return (GetDouble() <= tokenData.GetDouble()); break;
	}
	return	false;
}

// OFFSET: 0x0074D54C
// FUNCTION: fn_21558
bool	TokenData :: operator!=(TokenData& tokenData) 
{
	switch (type) {
//		case	STR:	return (GetStr() != tokenData.GetStr()); break;
		case	STR:	return (strcmp(GetStr(),tokenData.GetStr()) != 0); break;
		case	NUM:	return (GetNum() != tokenData.GetNum()); break;
		case	FLOAT:	return (GetFloat() != tokenData.GetFloat()); break;
		case	DOUBLE:	return (GetDouble() != tokenData.GetDouble()); break;
	}
	return	false;
}

// OFFSET: 0x0074D9FF
// FUNCTION: fn_21568
bool	TokenData :: operator>(TokenData& tokenData) 
{
	switch (type) {
//		case	STR:	return (GetStr() > tokenData.GetStr()); break;
		case	STR:	return (strcmp(GetStr(),tokenData.GetStr()) > 0); break;
		case	NUM:	return (GetNum() > tokenData.GetNum()); break;
		case	FLOAT:	return (GetFloat() > tokenData.GetFloat()); break;
		case	DOUBLE:	return (GetDouble() > tokenData.GetDouble()); break;
	}
	return	false;
}

// OFFSET: 0x0074D897
// FUNCTION: fn_21566
bool	TokenData :: operator<(TokenData& tokenData) 
{
	switch (type) {
//		case	STR:	return (GetStr() < tokenData.GetStr()); break;
		case	STR:	return (strcmp(GetStr(),tokenData.GetStr()) < 0); break;
		case	NUM:	return (GetNum() < tokenData.GetNum()); break;
		case	FLOAT:	return (GetFloat() < tokenData.GetFloat()); break;
		case	DOUBLE:	return (GetDouble() < tokenData.GetDouble()); break;
	}
	return	false;
}

// OFFSET: 0x0074D472
// FUNCTION: fn_21554
void	TokenData :: operator=(const int n) 
{
	Set(n);
}

// 0x74d484
// OFFSET: 0x0074D484
// FUNCTION: fn_21556
void	TokenData :: operator=(const __int64 n) 
{
	Set(n);
}

// OFFSET: 0x0074D47B
// FUNCTION: fn_21555
void	TokenData :: operator=(const char *s) 
{
	Set(s);
}

// OFFSET: 0x0074D45A
// FUNCTION: fn_21553
void	TokenData :: operator=(string& s) 
{
//	Set((char *)str.c_str());
	Set((char *)s.c_str());
}

void	TokenData :: operator=(const float f) 
{
	Set(f);
}

void	TokenData :: operator=(const double d) 
{
	Set(d);
}

// OFFSET: 0x0074DD18
// FUNCTION: fn_21573
void	TokenData :: operator+=(TokenData &tokenData) 
{
	*this = *this + tokenData;
}

// OFFSET: 0x0074DD33
// FUNCTION: fn_21574
void	TokenData :: operator-=(TokenData &tokenData) 
{
	*this = *this - tokenData;
}

// OFFSET: 0x0074DCFD
// FUNCTION: fn_21572
void	TokenData :: operator*=(TokenData &tokenData) 
{
	*this = *this * tokenData;
}

// OFFSET: 0x0074DD4E
// FUNCTION: fn_21575
void	TokenData :: operator/=(TokenData &tokenData) 
{
	*this = *this / tokenData;
}

// OFFSET: 0x0074DD69
// FUNCTION: fn_21576
void	TokenData :: operator%=(TokenData &tokenData) 
{
	*this = *this % tokenData;
}

// OFFSET: 0x0074D869
// FUNCTION: fn_21565
TokenData &		TokenData :: operator%(TokenData &tokenData) 
{
	switch (type) {
		case	STR:	break;
		case	NUM:	num %= tokenData.GetNum(); break;
		case	FLOAT:	break;
		case	DOUBLE:	break;
	}
	return	*this;
}

// OFFSET: 0x0074D71C
// FUNCTION: fn_21563
TokenData &		TokenData :: operator+(TokenData &tokenData) 
{
	switch (type) {
		case	STR:		str += tokenData.GetStr(); break;
		case	NUM:		num += tokenData.GetNum(); break;
		case	FLOAT:		Set(GetFloat() + tokenData.GetFloat()); break;
		case	DOUBLE:		Set(GetDouble() + tokenData.GetDouble()); break;
	}
	return	*this;
}

// OFFSET: 0x0074D6AA
// FUNCTION: fn_21562
TokenData &		TokenData :: operator-(TokenData &tokenData) 
{
	switch (type) {
		case	STR:	break;
		case	NUM:	num -= tokenData.GetNum(); break;
		case	FLOAT:	Set(GetFloat()-tokenData.GetFloat()); break;
		case	DOUBLE:	Set(GetDouble()-tokenData.GetDouble()); break;
	}
	return	*this;
}

// OFFSET: 0x0074D601
// FUNCTION: fn_21559
TokenData &		TokenData :: operator*(TokenData &tokenData) 
{
	switch (type) {
		case	STR:	break;
		case	NUM:	num *= tokenData.GetNum(); break;
		case	FLOAT:	Set(GetFloat() * tokenData.GetFloat()); break;
		case	DOUBLE:	Set(GetDouble() * tokenData.GetDouble()); break;
	}
	return	*this;
}

// OFFSET: 0x0074D7B4
// FUNCTION: fn_21564
TokenData &		TokenData :: operator/(TokenData &tokenData) 
{
	switch (type) {
		case	STR:	break;
		case	NUM: {	
			int i = tokenData.GetNum();
			if (i != 0)
				num /= i; 
			break;
		}
		case	FLOAT: {
			float f = tokenData.GetFloat();
			if (f != 0)
				Set(GetFloat() / f); 
			break;
		}
		case	DOUBLE:	
			double d = tokenData.GetDouble();
			if (d != 0)
				Set(GetDouble() / d); 
			break;
	}
	return	*this;
}

// OFFSET: 0x0074D684
// FUNCTION: fn_21560
TokenData &		TokenData :: operator++(int) 
{
	switch (type) {
		case	STR:	break;
		case	NUM:	num++; break;
		case	FLOAT:	break;
		case	DOUBLE:	break;
	}
	return	*this;
}

TokenData &		TokenData :: operator++() 
{
	switch (type) {
		case	STR:	break;
		case	NUM:	num++; break;
		case	FLOAT:	break;
		case	DOUBLE:	break;
	}
	return	*this;
}

// OFFSET: 0x0074D697
// FUNCTION: fn_21561
TokenData &		TokenData :: operator--(int) 
{
	switch (type) {
		case	STR:	break;
		case	NUM:	num--; break;
		case	FLOAT:	break;
		case	DOUBLE:	break;
	}
	return	*this;
}

TokenData &		TokenData :: operator--() 
{
	switch (type) {
		case	STR:	break;
		case	NUM:	num--; break;
		case	FLOAT:	break;
		case	DOUBLE:	break;
	}
	return	*this;
}

// OFFSET: 0x0074DFF8
// FUNCTION: fn_21587
void	TokenData :: SetType(int t) 
{
	if (type == t) return;
	switch (t) {
		case	STR:
			str = GetStr();
			type = t;
			break;
		case	NUM:
			num = GetNum();
			type = t;
			break;
		case	FLOAT:
			Set(GetFloat());
			type = t;
			break;
		case	DOUBLE:
			Set(GetDouble());
			type = t;
			break;
	}
}

// OFFSET: 0x0074DFB3
// FUNCTION: fn_21585
void	TokenData :: Set(const char *s) 
{
	if (s == NULL)
	{
		str = "";
		type = STR;
	}
	else
	{
		str = s;
		type = STR;
	}
}

// OFFSET: 0x0074DEC9
// FUNCTION: fn_21582
void	TokenData :: Set(const int n) 
{
	num = n;
	type = NUM;
}

// 0x74dfe1
// OFFSET: 0x0074DFE1
// FUNCTION: fn_21586
void	TokenData :: Set(const __int64 n) 
{
	num = n;
	type = NUM;
}

// OFFSET: 0x0074DEDE
// FUNCTION: fn_21583
void	TokenData :: Set(const float f) 
{
	char	temp[STR_MAXLEN];
	sprintf_s(temp, STR_MAXLEN, "%f", f);
	str = temp;
	type = NUM;
}

// OFFSET: 0x0074DF4A
// FUNCTION: fn_21584
void	TokenData :: Set(const double d) 
{
	char	temp[STR_MAXLEN];
	sprintf_s(temp, STR_MAXLEN, "%f", d);
	str = temp;
	type = NUM;
}

// OFFSET: 0x0074DE42
// FUNCTION: fn_21580
char *	TokenData :: GetStr() 
{
	if (type == NUM) {
		char	temp[STR_MAXLEN] = {0};
		sprintf_s(temp, STR_MAXLEN, "%I64d", num);
		str = temp;
	}
	return	(char *)str.c_str();
}

// OFFSET: 0x0074DE0D
// FUNCTION: fn_21579
SCRIPTNUM	TokenData :: GetNum() 
{
	if (type == STR) 
    {
		if (str.empty()) 
			return -1;
		num = _atoi64(str.c_str());
	}
	return	num;
}

// OFFSET: 0x0074DDC7
// FUNCTION: fn_21578
float	TokenData :: GetFloat() 
{
	if (type == NUM) return	(float)num;

	float	f = 0;
	sscanf_s(str.c_str(), "%f", &f);
	return	f;
}

// OFFSET: 0x0074DD84
// FUNCTION: fn_21577
double	TokenData :: GetDouble() 
{
	if (type == NUM) return	(double)num;

	float	f = 0;  // 0x74dd84: a float is read
	sscanf_s(str.c_str(), "%f", &f);
	return	f;
}

bool	TokenData :: IsNum() 
{
	if (type == NUM) return	true;
	return	false;
}

// OFFSET: 0x0074DEC1
// FUNCTION: fn_21581
bool	TokenData :: IsStr() 
{
	if (type == STR) return	true;
	return	false;
}

bool    TokenData :: IsFloat()
{
    if (type == FLOAT) return	true;
    return	false;
}
