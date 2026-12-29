#include	"parsing.h"


#pragma warning ( disable : 4996 )

int		CParsing :: GetNum() 
{
	return	m_phase.size();
}

// OFFSET: 0x0075368E
// FUNCTION: fn_21786
bool	CParsing :: Get(char *line) 
{
	if (m_phase.empty()) return	false;
	strcpy(line, (*m_phase.begin()).c_str());
	m_phase.pop_front();
	return	true;
}

char *	CParsing :: Get(int pos) 
{
	return	(char *)(m_phase[pos].c_str());
}

// OFFSET: 0x007536E7
// FUNCTION: fn_21787
bool	CParsing :: Run(char *line, char *reg) 
{
	m_phase.clear();

	stack<string>	phase;
	int				flag = 0;
	int				depth = 0;
	int				regPos = 0;
	char *			pc = line;
	string			cur = "";

	while (*pc) {
		if (flag) {
			if (*pc == '"') flag = 0;
			cur += *pc;
		} else {
			switch (*pc) {
				case	'"':
					cur += *pc;
					flag = 1;
					break;
				case	'(':
					cur += " ";
					cur += Form("%s%d", reg, regPos);
					phase.push(cur);
					cur = Form("%s%d=", reg, regPos);
					regPos++;
					depth++;
					break;
				case	')':
					if (depth <= 0) return	false;
					m_phase.push_back(cur);
					cur = phase.top();
					phase.pop();
					depth--;
					break;
				default:
					cur += *pc;
					break;
			}
		}
		pc++;
	}
	m_phase.push_back(cur);

	if (depth) return	false;
	return	true;
}

// OFFSET: 0x0075366B
// FUNCTION: fn_21785
char *	CParsing :: Form(char *str, ...) 
{
	va_list		args;
	va_start(args, str);
	vsprintf(m_form,str,args); 
	va_end(args);
	return	m_form; 
}

// OFFSET: 0x007535FF
// FUNCTION: fn_21783
CParsing :: CParsing() 
{
	m_form[0] = 0; 
}

// OFFSET: 0x0075362F
// FUNCTION: fn_21784
CParsing :: ~CParsing() 
{
}
