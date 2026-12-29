// NSystemMgr: creates the ID allocator (with its "Thread" group) and the inter-thread message system
// (AsyncDBWork/NSystemMgr.cpp, base build PDB): the lobby server's N2SystemMgr as the zone has it.
#pragma once

class NSystemMgr
{
private:
	static NSystemMgr* m_cpSelf;
	bool m_bOK;

private:
	bool Create();
	void Destory();

public:
	const bool isOK() const;

public:
	static bool CreateInstance();
	static void DestoryInstance();

private:
	NSystemMgr();
	virtual ~NSystemMgr();
};
