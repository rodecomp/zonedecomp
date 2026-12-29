// CSpecialItemScanner (specialitemscanner.cpp, base build PDB): the script interpreter's scan of the special items'
// script: its items, the events they create and the variables of those. Members as the PDB declares them (0xb8
// bytes); the scan state after m_itemMgr is the manager's, copied, and unused here.
#pragma once
#include "../AegisBuilds.h"  // ITEMID
#include "../../ScriptLib/Interpreter.h"
#include "specialitem.h"
#include "specialitemmgr.h"

class CBinBuf;

class CSpecialItemScanner : public CInterpretHandler
{
public:
	CSpecialItemScanner(CSpecialItemMgr* mgr, CBinBuf* binBuf);
	virtual ~CSpecialItemScanner();

	bool Run();

private:
	virtual bool OnFunc(int func, ParmQ& parm, TokenData& ret);
	virtual void OnError(const char* str);

private:
	bool FuncItem(int id, bool isUseEvent);

	CInterpreter m_interpreter;  // +0x8
	bool m_isError;  // +0x48
	SpecialItemEvent* m_event;  // +0x4c
	CSpecialItem* m_item;
	CSpecialItemMgr* m_itemMgr;
	char* m_strScanItem;
	int m_nScanEvent;
	int m_nItemParam[10];
	int m_nRetItemFunc;
	int m_nRetItemFuncParam[10];
	bool m_bFindItem;
	bool m_bFindEvent;
	ITEMID m_currentItemID;  // +0xb6
};
