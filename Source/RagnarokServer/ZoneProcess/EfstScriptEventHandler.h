#pragma once
#include "ScriptEventHandler.h"

// the script handler of the status icon (EFST) scripts: its functions 0x290..0x2ab answer with the identity
class CEfstScriptEventHandler : public CScriptEventHandler
{
public:
	void Set(int ownerID, unsigned int identity);
	bool Run(CBinBuf* binBuf, int pos) { return m_interpreter.Run(binBuf, pos, false); }  // (EStateTypeInfoMgr::RunScript)
private:
	virtual bool OnFunc(int func, ParmQ& parm, TokenData& ret);
public:
	CEfstScriptEventHandler();
	virtual ~CEfstScriptEventHandler();
private:

	unsigned int m_Identity;
};
