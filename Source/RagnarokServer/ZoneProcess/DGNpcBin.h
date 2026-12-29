#ifndef __DGNPCBIN_H__
#define __DGNPCBIN_H__

#include "../ScriptLib/BinBuf.h"

class CDGNpcBin
{
public:
	CDGNpcBin();
	virtual ~CDGNpcBin();

	bool LoadScriptBin(const char* name);

private:
	friend class CNpcSvr;
	CBinBuf m_binBuf;
};

#endif
