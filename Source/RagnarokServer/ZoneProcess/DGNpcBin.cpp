// LTCG passes the constructor's `this` on the stack and LoadScriptBin's name in edi.
#include <stdio.h>
#include "DGNpcBin.h"

// OFFSET: 0x0069294B
// FUNCTION: fn_16499
CDGNpcBin::CDGNpcBin()
{
}

// OFFSET: 0x00692976
// FUNCTION: fn_16500
CDGNpcBin::~CDGNpcBin()
{
}

// OFFSET: 0x006929DD
// FUNCTION: fn_16502
bool CDGNpcBin::LoadScriptBin(const char* name)
{
	char fileName[256] = { 0 };
	sprintf_s(fileName, sizeof(fileName), ".\\scriptbin\\%s.bin", name);
	return m_binBuf.Load(fileName);
}
