#include	"interpreter.h"
#include	"standef.h"

#include	<windows.h>
#include	<deque>


// OFFSET: 0x007507B8
// FUNCTION: fn_21683
bool	CInterpreter :: CheckType(char c) 
{
	BYTE	chk;
	if (!GetByte(chk)) {
		Error("CheckType: \xc0\xd0\xb1\xe2 \xbf\xa1\xb7\xaf");
		return	false;
	}
	if (chk != c) {
		Error("CheckType: \xbf\xf8\xc7\xcf\xb4\xc2 \xc5\xb8\xc0\xd4 [%d][%c] != \xc0\xd0\xc0\xba \xc5\xb8\xc0\xd4 [%d][%c]", c, c, chk, chk);
		return	false;
	}
	return	true;
}

// OFFSET: 0x00750804
// FUNCTION: fn_21684
bool	CInterpreter :: ReadCode(int &c) 
{
	if (!CheckType('c')) {
		Error("ReadCode: \xc5\xb8\xc0\xd4 \xbf\xa1\xb7\xaf");
		return	false;
	}

	BYTE	code;
	if (!GetByte(code)) {
		Error("ReadCode: \xc4\xda\xb5\xe5 \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
		return	false;
	}
	c = code;
	return	true;
}

// OFFSET: 0x0075084D
// FUNCTION: fn_21685
bool	CInterpreter :: ReadNum(SCRIPTNUM &num) 
{
	if (!CheckType('n')) {
		Error("ReadNum: \xc5\xb8\xc0\xd4\xbf\xa1\xb7\xaf");
		return	false;
	}
	if (!GetNum(num)) {
		Error("ReadNum: \xbc\xf6\xc4\xa1 \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
		return	false;
	}
	return	true;
}

// OFFSET: 0x00750E64
// FUNCTION: fn_21688
bool	CInterpreter :: ReadVar(char *var, int varSize) 
{
	if (!CheckType('v')) {
		Error("ReadVar: \xc5\xb8\xc0\xd4 \xbf\xa1\xb7\xaf");
		return	false;
	}
	if (!GetStr(var, varSize)) {
		Error("ReadVar: \xba\xaf\xbc\xf6 \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
		return	false;
	}
	return	true;
}

// OFFSET: 0x0075088B
// FUNCTION: fn_21686
bool	CInterpreter :: ReadStr(char *str, int strSize) 
{
	if (!CheckType('s')) {
		Error("ReadStr: \xc5\xb8\xc0\xd4 \xbf\xa1\xb7\xaf");
		return	false;
	}
	if (!GetStr(str, strSize)) {
		Error("ReadStr: \xb9\xae\xc0\xda\xbf\xad \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
		return	false;
	}
	return	true;
}

// OFFSET: 0x007508CC
// FUNCTION: fn_21687
bool	CInterpreter :: ReadValue(TokenData &ret) 
{
#ifdef GLOBAL_STL_POOL
    deque<TokenData , wwgame::stl_pool_allocator<TokenData> >	dataQ;
	deque<BYTE , wwgame::stl_pool_allocator<BYTE> >			opQ;
#else
    deque<TokenData  >	dataQ;
	deque<BYTE >			opQ;
#endif
	TokenData	data;
	BYTE		type;
	BYTE		op;
	char		str[STR_MAXLEN];
	SCRIPTNUM	num;
	int			code;

	while (1) 
    {
		if (!PeekByte(type)) 
        {
			Error("ReadValue: \xc5\xb8\xc0\xd4 \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
			return	false;
		}
		switch (type) 
        {
			case	's':
				if (!ReadStr(str, sizeof(str))) 
                {
					Error("ReadValue: \xb9\xae\xc0\xda\xbf\xad \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
					return	false;
				}
				data.Set(str);
				break;
			case	'n':				
				if (!ReadNum(num)) 
                {
					Error("ReadValue: \xbc\xf6\xc4\xa1 \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
					return	false;
				}
				data.Set(num);
				break;
			case	'v':				
				if (!ReadVar(str, sizeof(str))) 
                {
					Error("ReadValue: \xba\xaf\xbc\xf6 \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
					return	false;
				}					

				if (!m_varMap.Get(str, data)) 
                {
/*					if (str[0] == '$') data = 0;

					else {
						Error("ReadValue: \xc1\xb8\xc0\xe7\xc7\xcf\xc1\xf6 \xbe\xca\xb4\xc2 \xba\xaf\xbc\xf6 [%s]", str);
						return	false;
					} */
					data = 0;
				}
				break;
			case	'f':
				GetByte(type);
				if (!ReadCode(code)) 
                {
					Error("ReadValue: \xc7\xd4\xbc\xf6 \xbd\xc7\xc7\xe0 \xc4\xda\xb5\xe5 \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0");
					return	false;
				}
				if (code != CODE_FUNC) 
                {
					Error("ReadValue: \xc0\xdf\xb8\xf8\xb5\xc8 \xc7\xd4\xbc\xf6 \xc4\xda\xb5\xe5 %d", code);
					return	false;
				}
				if (!CodeFunc(data)) 
                {
					Error("ReadValue: \xc7\xd4\xbc\xf6 \xbd\xc7\xc7\xe0 \xbf\xa1\xb7\xaf");
					return	false;
				}			
				break;
			default:
				Error("ReadValue: \xbe\xcb\xbc\xf6 \xbe\xf8\xb4\xc2 \xc5\xb8\xc0\xd4 c[%c] d[%d] h[%x] ", type, type, type);
				return	false;
				break;
		}

		dataQ.push_back(data);
		if (!GetByte(op)) 
        {
			Error("ReadValue: \xbf\xc0\xc6\xdb\xb7\xb9\xc0\xcc\xc5\xcd \xc0\xd0\xb1\xe2 \xbd\xc7\xc6\xd0 %c", type);
			return	false;
		}
		if (op == OP_END) break;
		opQ.push_back(op);
	}

    int count = opQ.size();
	for (int i=0; i<count; i++) 
    {
		switch (opQ[i]) 
        {
			case	OP_MUL:				
				dataQ[i+1] = dataQ[i] * dataQ[i+1];
				dataQ[i].Set(0);
				opQ[i] = OP_ADD;
				break;
			case	OP_DIV:
				dataQ[i+1] = dataQ[i] / dataQ[i+1];
				dataQ[i].Set(0);
				opQ[i] = OP_ADD;
				break;
		}
	}

	while (!opQ.empty()) 
    {
		TokenData	d1 = dataQ.front();		
        dataQ.pop_front();
		TokenData	d2 = dataQ.front();		
        dataQ.pop_front();
		TokenData	result;					
        result.Set(0);

		switch (opQ.front()) 
        {
			case	OP_ADD:				result = d1 + d2; break;
			case	OP_SUB:				result = d1 - d2; break;
			case	OP_MOD:				result = d1 % d2; break;
			case	OP_EQUAL:			result.Set(d1 == d2); break;
			case	OP_NOTEQUAL:		result.Set(d1 != d2); break;
			case	OP_LARGE:			result.Set(d1 > d2); break;
			case	OP_SMALL:			result.Set(d1 < d2); break;
			case	OP_LARGE_OR_EQUAL:	result.Set(d1 >= d2); break;
			case	OP_SMALL_OR_EQUAL:	result.Set(d1 <= d2); break;
			case	OP_AND:				result.Set(d1 && d2); break;
			case	OP_OR:				result.Set(d1 || d2); break;
		}

		dataQ.push_front(result);
		opQ.pop_front();
	}
	ret = dataQ.front();
	return	true;
}

int          CInterpreter ::   GetPos()
{
    return m_pos ;
}
