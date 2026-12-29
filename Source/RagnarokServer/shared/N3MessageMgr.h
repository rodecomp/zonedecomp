// N3MessageMgr: the N3 system's message dispatcher (base build PDB; no lobby copy): the lobby server's
// N2InterMessageSystem as the zone's N3 system has it, its messages received by an N3Inter.
#pragma once

#include <windows.h>
#include <map>

class N3Inter;

class N3MessageMgr
{
private:
	static N3MessageMgr* m_cpSelf;
	CRITICAL_SECTION m_CS;
	bool m_bOK;

	typedef std::map<unsigned int, N3Inter*> OBJCONTAINER;
	typedef OBJCONTAINER::iterator OBJCONTAINERITOR;
	OBJCONTAINER m_ObjContainer;

public:
	bool isOK() const { return m_bOK; }
	bool Insert(const unsigned int in_hID, N3Inter* in_cpInter);
	void Remove(const unsigned int in_hID, N3Inter* in_cpInter);
	bool Post(const unsigned int in_ToInter, const unsigned int in_Msg, const unsigned int in_wParam,
		const unsigned int in_lParam);

public:
	static bool CreateInstance();
	static void DestroyInstance();
	static N3MessageMgr* GetObj() { return m_cpSelf; }

private:
	N3MessageMgr();
	virtual ~N3MessageMgr();
};
