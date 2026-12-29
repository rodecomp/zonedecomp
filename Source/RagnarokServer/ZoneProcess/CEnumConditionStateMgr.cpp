// EnumConditionState::CEnumConditionStateMgr (ASB7, see the header).
#include "CEnumConditionStateMgr.h"

#include <new>

namespace EnumConditionState
{
CEnumConditionStateMgr* CEnumConditionStateMgr::m_cpSelf = NULL;

// OFFSET: 0x004245B7
// FUNCTION: fn_01117
CEnumConditionStateMgr::CEnumConditionStateMgr()
{
	m_bOK = false;
	if (Create())
		m_bOK = true;
}

// OFFSET: 0x004245F9
// FUNCTION: fn_01118
CEnumConditionStateMgr::~CEnumConditionStateMgr()
{
}

// FOLDED: fn_01124
const bool CEnumConditionStateMgr::isOK() const
{
	return m_bOK;
}

// OFFSET: 0x00424667
// FUNCTION: fn_01120
bool CEnumConditionStateMgr::Create()
{
	AddAll();
	return true;
}

// OFFSET: 0x004246F2
// FUNCTION: fn_01123
void CEnumConditionStateMgr::AddAll()
{
	m_List.insert(1);
	m_List.insert(2);
	m_List.insert(3);
	m_List.insert(4);
	m_List.insert(5);
	m_List.insert(6);
	m_List.insert(7);
	m_List.insert(8);
	m_List.insert(9);
	m_List.insert(10);
	m_List.insert(11);
	m_List.insert(12);
	m_List.insert(29);
	m_List.insert(30);
	m_List.insert(31);
	m_List.insert(32);
	m_List.insert(33);
	m_List.insert(34);
	m_List.insert(35);
	m_List.insert(37);
	m_List.insert(39);
}

// OFFSET: 0x0042466F
// FUNCTION: fn_01121
bool CEnumConditionStateMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new CEnumConditionStateMgr;
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->isOK())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x004246DA
// FUNCTION: fn_01122
void CEnumConditionStateMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}
}
