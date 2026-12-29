// CCashItemShopDB (decompiled from the base build).
#include "stdafx.h"
#include "AegisBuilds.h"
#include "CashItemShopDB.h"
#include "ODBCV2Handler.h"
#include "ODBCV2Util.h"
#include "NCriticalErrorLog.h"
#include "AegisChanges.h"
#include <string.h>

#ifndef max
#define max(a, b) (((a) > (b)) ? (a) : (b))
#endif

CCashItemShopDB* CCashItemShopDB::m_cpSelf;

CCashItemShopDB::CCashItemShopDB()
{
	m_bOK = true;
}

CCashItemShopDB::~CCashItemShopDB()
{
}

bool CCashItemShopDB::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new CCashItemShopDB;
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

void CCashItemShopDB::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}


// The PDB names the out parameters out_Error_code and out_Cash, in that order: the first column goes to the second.



void CCashItemShopDB::Log(CCashItemShopLogRecord::enumACTION in_Action, CPC* in_cpPlayer, CNPC* in_cpShopNPC,
	IVItItem* in_cpItem, int in_ItemCashPrice, int in_ViewCash, int in_BeforeCash, int in_AfterCash)
{
	CCashItemShopLogRecord Record;
	Record.m_Action = in_Action;
	Record.SetShopIdentity(in_cpShopNPC);
	Record.SetPlayerIdentity(in_cpPlayer);
	Record.SetItemIdentity(in_cpItem);
	Record.SetCashIdentity(in_ItemCashPrice, in_ViewCash, in_BeforeCash, in_AfterCash);
	if (!InsertLog(Record))
		NCriticalErrorLog::GetObj()->WriteFmt("CashItemShopDB.cpp", 485, "%s", Record.GetStringFromat().c_str());
}

#include "CashItemShopDBAsb6.inl"
