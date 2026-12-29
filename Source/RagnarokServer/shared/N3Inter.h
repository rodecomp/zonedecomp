// N3Inter: what receives N3MessageMgr's messages (base build PDB: a vftable only; its implementers, CProcessMgr,
// NNetworkWorkThread and others, define Receive). The lobby server's N2Inter is its ancestor.
#pragma once

class N3Inter
{
public:
	virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) = 0;

public:
	N3Inter() {}
	// OFFSET: 0x00402507
	// FUNCTION: fn_00120
	virtual ~N3Inter() {}
};
