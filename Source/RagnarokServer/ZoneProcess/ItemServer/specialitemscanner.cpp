// CSpecialItemScanner: the scan of the special items' script (base build: specialitemscanner.obj). Every caller
// passes g_specialItmMgr, which LTCG folds in for the manager.
#include "AegisChanges.h"
#include "stdafx.h"
#include <stdio.h>
#include "specialitemscanner.h"
#include "CheckUseItemList.h"
#include "ITPMgr.h"
#include "ITP.h"
#include "ScriptFunc.h"

// OFFSET: 0x0072562F
// FUNCTION: fn_20317
CSpecialItemScanner::CSpecialItemScanner(CSpecialItemMgr* mgr, CBinBuf* binBuf)
{
	m_isError = false;
	m_itemMgr = mgr;
	m_interpreter.RegisterHandler(this);
	m_interpreter.Scan(binBuf, 0);
	m_currentItemID = 0;
}

// OFFSET: 0x0072568E
// FUNCTION: fn_20318
CSpecialItemScanner::~CSpecialItemScanner()
{
}

// OFFSET: 0x00725874
// FUNCTION: fn_20323
bool CSpecialItemScanner::Run()
{
	while (m_interpreter.Proc())
		;
	if (m_isError)
		return false;
	return true;
}

// OFFSET: 0x0072574D
// FUNCTION: fn_20322
bool CSpecialItemScanner::OnFunc(int func, ParmQ& parm, TokenData& ret)
{
	switch (func)
	{
	case SF_item2:
		if (parm.size() != 1)
			return false;
		m_currentItemID = (ITEMID)parm[0].GetNum();
		return FuncItem(parm[0].GetNum(), true);
	case SF_item:
		if (parm.size() != 1)
			return false;
		m_currentItemID = (ITEMID)parm[0].GetNum();
		return FuncItem(parm[0].GetNum(), false);
	case SF_event:
	{
		if (parm.size() != 1 || m_item == NULL)
			return false;
		const int id = parm[0].GetNum();
		m_event = m_item->CreateEvent(id, m_interpreter.GetCurPos());
		break;
	}
	case SF_get:
		if (parm.size() != 1 || m_item == NULL || m_event == NULL)
			return false;
		m_event->varList.push_back(parm[0].GetNum());
		break;
	case SF_CreateItem:
	case SF_ItemCreate:
	case SF_Cooking:
		CCheckUseItemList::GetObj()->AddItemID_Create(m_currentItemID);
		break;
	}
	return true;
}

// OFFSET: 0x00725739
// FUNCTION: fn_20321
void CSpecialItemScanner::OnError(const char* str)
{
	m_isError = true;
	printf(str);
}

// OFFSET: 0x00725707
// FUNCTION: fn_20320
bool CSpecialItemScanner::FuncItem(int id, bool isUseEvent)
{
	CITP* itp = g_itpMgr.GetITP((ITEMID)id);
	if (itp != NULL)
		itp->m_isUseEvent = isUseEvent;
	m_item = m_itemMgr->CreateItem(id);
	return true;
}

// FOLDED: fn_00181
CSendSpecialItemInfoMsg::CSendSpecialItemInfoMsg()
{
}

// FOLDED: fn_00591
CSendSpecialItemInfoMsg::~CSendSpecialItemInfoMsg()
{
}
