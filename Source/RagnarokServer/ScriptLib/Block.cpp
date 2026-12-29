#include	"block.h"
#include	<stdio.h>
#include	"standef.h"
#include "../shared/AegisChanges.h"

// OFFSET: 0x00751B18
// FUNCTION: fn_21726
bool	CBlock :: IsComplete() 
{
	if (m_depth != 0) return	false;
	return	true;
}

// OFFSET: 0x00751AF5
// FUNCTION: fn_21725
void	CBlock :: GetStrInfo(char *buf, int bufSize) 
{
	sprintf_s(buf, bufSize, "index %d-%d depth %d", m_pos, m_step, m_depth);
}

// OFFSET: 0x00751AAA
// FUNCTION: fn_21722
bool	CBlock :: GetInfo(int id, int &info) 
{
	map<int, int>::iterator		mapi = m_infoMap.find(id);
	if (mapi == m_infoMap.end()) return	false;

	info = mapi->second;
	return	true;
}

// OFFSET: 0x00751AEE
// FUNCTION: fn_21724
int		CBlock :: GetStartId() 
{
	return	(m_pos<<8) | 0;
}

// OFFSET: 0x00751A94
// FUNCTION: fn_21720
int		CBlock :: GetCurId() 
{
	return	(m_pos<<8) | m_step;
}

// OFFSET: 0x00751AE1
// FUNCTION: fn_21723
int		CBlock :: GetNextId() 
{
	return	(m_pos<<8) | (m_step+1);
}

// OFFSET: 0x00751A9E
// FUNCTION: fn_21721
int		CBlock :: GetEndId() 
{
	return	(m_pos<<8) | 0xff;
}

// OFFSET: 0x00751B20
// FUNCTION: fn_21727
void CBlock :: Label(int id, int info) 
{
	m_infoMap[id] = info;
}

// OFFSET: 0x00751B71
// FUNCTION: fn_21729
bool	CBlock :: Start(int info) 
{
	if (m_alloc >= 0xffffff) return	false;

	m_stepStack.push(m_step);
	m_posStack.push(m_pos);
	m_pos = m_alloc; 
	m_alloc++;
	m_step = 0;
	m_depth++;

	Label(GetCurId(), info);
	return	true;
}

// OFFSET: 0x00751B42
// FUNCTION: fn_21728
bool	CBlock :: Link(int info) 
{
	if (m_step >= 255) return	false;

	m_step++;
	Label(GetCurId(), info);
	return	true;
}

// OFFSET: 0x00751A39
// FUNCTION: fn_21719
bool	CBlock :: End(int info) 
{
	Label(GetEndId(), info);

	if (m_depth == 0) return	false;
	m_step = m_stepStack.top(); m_stepStack.pop();
	m_pos = m_posStack.top(); m_posStack.pop();
	m_depth--;
	if (m_depth<0) return	false;
	return	true;
}

// OFFSET: 0x00751968
// FUNCTION: fn_21717
CBlock :: CBlock() 
{
	m_alloc	= 0;
	m_pos	= 0;
	m_step	= 0;
	m_depth	= 0;
}

// OFFSET: 0x007519C5
// FUNCTION: fn_21718
CBlock :: ~CBlock() 
{
}

