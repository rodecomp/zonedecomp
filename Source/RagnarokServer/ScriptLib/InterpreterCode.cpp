#include	"interpreter.h"
#include	"standef.h"
#include	<deque>

// OFFSET: 0x0075033B
// FUNCTION: fn_21673
bool	CInterpreter :: CodeMov() 
{
	char		var[STR_MAXLEN];
	TokenData	data;

	if (!ReadVar(var, sizeof(var))) {
		Error("CodeMov : \xba\xaf\xbc\xf6 \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
		return	false;
	}
	if (!ReadValue(data)) {
		Error("CodeMov : \xb5\xa5\xc0\xcc\xc5\xcd \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
		return	false;
	}
	if (m_scan) return	true;

	m_varMap.data[var] = data;
	return	true;
}

// OFFSET: 0x0074FC84
// FUNCTION: fn_21664
bool	CInterpreter :: CodeAdd() 
{
	char		var[STR_MAXLEN];
	TokenData	data;

	if (!ReadVar(var, sizeof(var))) {
		Error("CodeAdd : \xba\xaf\xbc\xf6 \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
		return	false;
	}
	if (!ReadValue(data)) {
		Error("CodeAdd : \xb5\xa5\xc0\xcc\xc5\xcd \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
		return	false;
	}
	if (m_scan) return	true;

	m_varMap.data[var] += data;
	return	true;
}

// OFFSET: 0x007505E7
// FUNCTION: fn_21677
bool	CInterpreter :: CodeSub() 
{
	char		var[STR_MAXLEN];
	TokenData	data;

	if (!ReadVar(var, sizeof(var))) {
		Error("CodeSub : \xba\xaf\xbc\xf6 \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
		return	false;
	}
	if (!ReadValue(data)) {
		Error("CodeSub : \xb5\xa5\xc0\xcc\xc5\xcd \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
		return	false;
	}
	if (m_scan) return	true;

	m_varMap.data[var] -= data;
	return	true;
}

// OFFSET: 0x00750408
// FUNCTION: fn_21674
bool	CInterpreter :: CodeMul() 
{
	char		var[STR_MAXLEN];
	TokenData	data;

	if (!ReadVar(var, sizeof(var))) {
		Error("CodeMul : \xba\xaf\xbc\xf6 \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
		return	false;
	}
	if (!ReadValue(data)) {
		Error("CodeMul : \xb5\xa5\xc0\xcc\xc5\xcd \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
		return	false;
	}
	if (m_scan) return	true;

	m_varMap.data[var] *= data;
	return	true;
}

// OFFSET: 0x0075026E
// FUNCTION: fn_21672
bool	CInterpreter :: CodeMod() 
{
	char		var[STR_MAXLEN];
	TokenData	data;

	if (!ReadVar(var, sizeof(var))) {
		Error("CodeMod : \xba\xaf\xbc\xf6 \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
		return	false;
	}
	if (!ReadValue(data)) {
		Error("CodeMod : \xb5\xa5\xc0\xcc\xc5\xcd \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
		return	false;
	}
	if (m_scan) return	true;

	m_varMap.data[var] %= data;
	return	true;
}

// OFFSET: 0x0074FF69
// FUNCTION: fn_21668
bool	CInterpreter :: CodeDiv() 
{
	char		var[STR_MAXLEN];
	TokenData	data;
	if (!ReadVar(var, sizeof(var))) {
		Error("CodeDiv : \xba\xaf\xbc\xf6 \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
		return	false;
	}
	if (!ReadValue(data)) {
		Error("CodeDiv : \xb5\xa5\xc0\xcc\xc5\xcd \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
		return	false;
	}
	if (m_scan) return	true;

	m_varMap.data[var] /= data;
	return	true;
}

// OFFSET: 0x007501DE
// FUNCTION: fn_21671
bool	CInterpreter :: CodeInc() 
{
	char	var[STR_MAXLEN];
	if (!ReadVar(var, sizeof(var))) {
		Error("CodeInc : \xba\xaf\xbc\xf6 \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
		return	false;
	}
	if (m_scan) return	true;

	m_varMap.data[var]++;
	return	true;
}

// OFFSET: 0x0074FED9
// FUNCTION: fn_21667
bool	CInterpreter :: CodeDec() 
{
	char	var[STR_MAXLEN];
	if (!ReadVar(var, sizeof(var))) {
		Error("CodeDec : \xba\xaf\xbc\xf6 \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
		return	false;
	}
	if (m_scan) return	true;

	m_varMap.data[var]--;
	return	true;
}

// OFFSET: 0x0074FE31
// FUNCTION: fn_21666
bool	CInterpreter :: CodeCmp() 
{
	TokenData	data;
	if (!ReadValue(data)) {
		Error("CodeCmp : \xb0\xaa \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
		return	false;
	}

	SCRIPTNUM	addr;
	if (!ReadNum(addr)) {
		Error("CodeCmp : not goto \xc1\xd6\xbc\xd2 \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
		return	false;
	}
	if (m_scan) return	true;

	if (!data.GetNum())		// only when the compared value is false..
		if (!Goto(addr)) {
			Error("CodeCmp : goto addr: hex[%x] dec[%d] \xbd\xc7\xc6\xd0", addr, addr);
			return	false;
		}
	return	true;
}

// OFFSET: 0x0075054E
// FUNCTION: fn_21676
bool	CInterpreter :: CodePush() 
{
	char	var[STR_MAXLEN];
	if (!ReadVar(var, sizeof(var))) {
		Error("CodePop : \xba\xaf\xbc\xf6 \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
		return	false;
	}
	if (m_scan) return	true;

	TokenData	data;
	if (!m_varMap.Get(var, data)) data = 0;
	m_tokenDataStack.push(data);
	return	true;
}

// OFFSET: 0x007504D5
// FUNCTION: fn_21675
bool	CInterpreter :: CodePop() 
{
	char	var[STR_MAXLEN];
	if (!ReadVar(var, sizeof(var))) {
		Error("CodePop : \xba\xaf\xbc\xf6 \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
		return	false;
	}
	if (m_scan) return	true;

	if (m_tokenDataStack.empty())
		return false;

	m_varMap.Set(var, m_tokenDataStack.top());
	m_tokenDataStack.pop();
	return	true;
}

// OFFSET: 0x0074FD51
// FUNCTION: fn_21665
bool	CInterpreter :: CodeCase() 
{
	TokenData	data;
	if (!ReadValue(data)) {
		Error("CodeCase : \xb0\xaa \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
		return	false;
	}
	SCRIPTNUM	addr;
	if (!ReadNum(addr)) {
		Error("CodeCmp : not goto \xc1\xd6\xbc\xd2 \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
		return	false;
	}
	if (m_scan) return	true;

	if (m_varMap.data["$case"] != data) {
		if (!Goto(addr)) {
			Error("CodeCase : goto addr: hex[%x] dec[%d] \xbd\xc7\xc6\xd0", addr, addr);
			return	false;
		}
	}
	return	true;
}

// OFFSET: 0x0075017B
// FUNCTION: fn_21670
bool	CInterpreter :: CodeGoto() 
{
	SCRIPTNUM	addr = 0;
	if (!ReadNum(addr)) {
		Error("CodeGoto : \xc1\xd6\xbc\xd2 \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
		return	false;
	}
	if (m_scan) return	true;

	if (!Goto(addr)) {
		Error("CodeGoto : goto addr: hex[%x] dec[%d] \xbd\xc7\xc6\xd0", addr, addr);
		return	false;
	}
	return	true;
}

// OFFSET: 0x007506B4
// FUNCTION: fn_21678
bool	CInterpreter :: Goto(int pos) 
{
	if (!m_gotoLock) {
		if (pos < 0) {
			Error("Goto : \xb9\xfc\xc0\xa7\xb8\xa6 \xb9\xfe\xbe\xee\xb3\xb5\xbd\xc0\xb4\xcf\xb4\xd9 %d", pos);
			return	false;
		}
		if (pos > m_size) {
			Error("Goto : \xb9\xfc\xc0\xa7\xb8\xa6 \xb9\xfe\xbe\xee\xb3\xb5\xbd\xc0\xb4\xcf\xb4\xd9 %d", pos);
			return	false;
		}
		m_pos = pos;
	}
	return	true;
}

#include "windows.h"

// OFFSET: 0x00750036
// FUNCTION: fn_21669
bool	CInterpreter :: CodeFunc(TokenData &ret) 
{
	WORD	func;
	if (!GetWord(func)) {
		Error("CodeFunc : \xc7\xd4\xbc\xf6 \xc4\xda\xb5\xe5 \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
		return	false;
	}

	ParmQ	parm;

	while (1) {
		TokenData	data;
		BYTE		type;
		if (!GetByte(type)) {
			Error("CodeFunc : \xc7\xd4\xbc\xf6 \xc6\xc4\xb6\xf3\xb9\xcc\xc5\xcd \xc5\xb8\xc0\xd4 \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
			return	false;
		}
		if (type == ';') break;

		if (!strchr("snfv?", type)) {
			Error("CodeFunc: %c \xb4\xc2 \xbb\xe7\xbf\xeb\xc7\xd2 \xbc\xf6 \xc0\xd6\xb4\xc2 \xc0\xda\xb7\xe1\xc7\xfc\xc0\xcc \xbe\xc6\xb4\xd5\xb4\xcf\xb4\xd9", type);
			return	false;
		}
		if (!ReadValue(data)) {
			Error("CodeFunc: \xc6\xc4\xb6\xf3\xb9\xcc\xc5\xcd\xb0\xaa \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
			return	false;
		}
		switch (type) {
			case	's':
				data.SetType(TokenData::STR);
				break;
			case	'n':
				data.SetType(TokenData::NUM);
				break;
			case	'f':				
				break;
		}	
		parm.push_back(data);
	}

    bool ret1 = m_handler->OnFunc(func, parm, ret) ;
	return	ret1 ;
}
