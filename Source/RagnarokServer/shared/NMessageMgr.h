// NMessageMgr: ASB6's second message dispatcher (0x69a73c-0x69a9xx, instance 0x860e48), for the asynchronous work threads and
// the time event thread. The same class as N3MessageMgr under its older name.
#pragma once

#include <windows.h>
#include <map>

namespace NSYSTEM
{
	class NInter;
}

class NMessageMgr
{
private:
	static NMessageMgr* m_cpSelf;
	CRITICAL_SECTION m_CS;
	bool m_bOK;

	typedef std::map<unsigned int, NSYSTEM::NInter* const> OBJCONTAINER;
	typedef OBJCONTAINER::iterator OBJCONTAINERITOR;
	OBJCONTAINER m_ObjContainer;

public:
	bool isOK() const { return m_bOK; }
	bool Insert(const unsigned int in_hID, NSYSTEM::NInter* in_cpInter);
	void Remove(const unsigned int in_hID, NSYSTEM::NInter* in_cpInter);
	bool Post(const unsigned int in_ToInter, const unsigned int in_Msg, const unsigned int in_wParam,
		const unsigned int in_lParam);

public:
	static bool CreateInstance();
	static void DestroyInstance();
	static NMessageMgr* GetObj() { return m_cpSelf; }

private:
	NMessageMgr();
	virtual ~NMessageMgr();
};
