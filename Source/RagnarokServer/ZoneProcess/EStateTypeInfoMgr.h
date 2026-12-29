// EStateTypeInfoMgr (EStateTypeInfoMgr.cpp, base build PDB): the effect states by ID and by name, their flags from
// EFSTconfig.lua and their scripts from buff.bin.
#pragma once

#include <map>
#include <string>
#include "AegisChanges.h"
#include "../ScriptLib/BinBuf.h"

class ESTATE;
class CActor;
struct EFFECTIVE_INFO;

class EStateTypeInfoMgr
{
	static EStateTypeInfoMgr* m_cpSelf;

	bool m_bOK;                                      // +0x4
	std::map<int, ESTATE*> m_EStateMap;              // +0x8
	std::map<std::string, ESTATE*> m_EStateNameMap;  // +0x18
	CBinBuf m_binBuf;                                // +0x28: buff.bin
	bool Create();
	bool LoadConfigFile();
	void Destroy();
public:
	bool InitScript();
	bool IsSave(const unsigned long in_CurTime, const int in_EfstID, const EFFECTIVE_INFO& in_Info);
	bool IsSaveInfinitTimeEfst(const int in_EfstID) const;
	void SetComplete(const int in_EfstID, CActor* in_cpActor, const int in_Time, const int in_Val1, const int in_Val2, const int in_Val3);
	bool SetCheckup(const int in_EfstID, CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_Val3);
	bool ResetCheckup(const int in_EfstID, CActor* in_cpActor, const int in_Val, EFFECTIVE_INFO* in_pInfo);
	void ResetComplete(const int in_EfstID, CActor* in_cpActor, const int in_Val1, const int in_Val2, const int in_Val3);
	void Process(const int in_EfstID, CActor* in_cpActor, EFFECTIVE_INFO* in_pInfo);
	ESTATE* GetPtr(const int in_EfstID);
	ESTATE* GetPtr(const char* in_Name);  // NULL when the name is unknown
	bool RunScript(const unsigned long in_AID, const int in_Event, const int in_EfstID);
	int GetEStateID(const char* in_Name);  // -1 when the name is unknown
	static bool CreateInstance();
	static void DestoryInstance();
	static EStateTypeInfoMgr* GetObj() { return m_cpSelf; }
private:
	EStateTypeInfoMgr();
	virtual ~EStateTypeInfoMgr();
};
