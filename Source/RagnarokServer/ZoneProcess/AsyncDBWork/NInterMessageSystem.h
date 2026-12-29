// NInterMessageSystem: the zone's inter-thread message dispatcher (AsyncDBWork/NInterMessageSystem.cpp, base build
// PDB): the lobby server's N2InterMessageSystem as the zone has it, its messages received by an NInter.
#pragma once

#include <windows.h>
#include <map>

class NInter;

class NInterMessageSystem
{
	static NInterMessageSystem* m_cpSelf;
	CRITICAL_SECTION m_CS;
	bool m_bOK;

	typedef std::map<unsigned int, NInter*> IOBJCONTAINER;
	typedef IOBJCONTAINER::iterator IOBJCONTAINERITOR;
	IOBJCONTAINER m_InterObjContainer;
public:
	bool isOK() const;
	bool Insert(const unsigned int in_hID, NInter* in_cpInter);
	void Remove(const unsigned int in_hID, NInter* in_cpInter);
	bool PostInterMessage(const unsigned int in_ToInter, const unsigned int in_FromInter, const unsigned long in_Msg,
		const int in_wParam, const int in_lParam, const int in_Param);
	static NInterMessageSystem* GetObj();
	static bool CreateInstance();
	static void DestoryInstance();
protected:
	NInterMessageSystem();
	virtual ~NInterMessageSystem();
};
