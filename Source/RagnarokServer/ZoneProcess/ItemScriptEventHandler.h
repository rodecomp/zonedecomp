#pragma once
#include "ScriptEventHandler.h"
#include "../NetLib/MemoryMgr.h"

class CSpecialItemMgr;

// the script handler of the special items' scripts (CSpecialItemMgr's scan state is its identity); handed out of
// g_itemHandlerPool, which takes it back in Free
class CItemScriptEventHandler : public CScriptEventHandler
{
public:
	void Set(CSpecialItemMgr* itemMgr, int* param, int charId, int scanItem, unsigned int identity);
	bool Run(CBinBuf* binBuf, int pos);
	// OFFSET: 0x00724CF8
	// FUNCTION: fn_20299
	CItemScriptEventHandler() : m_Identity(0) {}
	virtual ~CItemScriptEventHandler();
private:
	virtual bool OnFunc(int func, ParmQ& parm, TokenData& ret);
	virtual void OnError(const char* str);
	virtual void Free();

	int* m_pParam;
	int m_nRetParam[10];
	CSpecialItemMgr* m_ptrItemMgr;
	int m_CharId;
	int m_nScanItem;
	unsigned int m_Identity;
};

extern CMemoryMgr<CItemScriptEventHandler> g_itemHandlerPool;
