// NInter: what a thread posts and peeks inter-thread messages through (AsyncDBWork/NInter.cpp, base build PDB).
// The two message functions are pure: their names and types come from the PDB (NInter's type and the overrides in
// NAsyncDBMgr and NAsyncDBThread), their parameter names are ours. They come before the virtual destructor, as in
// the base build's vtable.
#pragma once

class NInter
{
public:
	virtual void PostInterMessage(const unsigned int in_ToInter, const unsigned long in_Msg, const int in_wParam,
		const int in_lParam, const int in_Param) = 0;
	virtual bool PeekInterMessage(const unsigned long in_WaitTime, unsigned int& out_FromInter, int& out_wParam,
		int& out_lParam, int& out_Param, const bool in_bRemove) = 0;
	NInter();
	virtual ~NInter();
};
