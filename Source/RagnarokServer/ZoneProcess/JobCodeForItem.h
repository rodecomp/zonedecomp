// CJobCodeForItem (JobCodeForItem.cpp, base build PDB): which jobs may equip an item. JobCodeForItem.scp (compiled at
// startup, run by Init) calls SET(code, job...), SET2(code, group...), SETGROUP(group, job...), SETJC_ALL(code) and
// SETJC_EXN(code); the item database's job code then asks IsJobForEquip. Members as the PDB declares them; the one
// instance is g_jobCodeForItem, so LTCG passes no `this` to its members.
#pragma once
#include <map>
#include <set>
#include "../ScriptLib/Interpreter.h"

class CJobCodeForItem : public CInterpretHandler
{
public:
	CJobCodeForItem();
	virtual ~CJobCodeForItem();
	bool Init();
	bool IsJobForEquip(short job, unsigned long jobCode);
	bool IsJobForArrow(short job);
	virtual bool OnFunc(int func, ParmQ& parm, TokenData& ret);
	virtual void OnError(const char* str);
protected:
	bool Compile();
	bool FuncSet(ParmQ& parm);
	bool FuncSetJC_EXN(ParmQ& parm);
	bool FuncSetJC_ALL(ParmQ& parm);
	bool FuncSetGroup(ParmQ& parm);
	bool FuncSet2(ParmQ& parm);
private:
	CInterpreter m_interpreter;
	std::map<int, std::set<short> > m_mapJob;
	std::map<int, std::set<short> > m_mapGroup;
	int m_jcAll;
	int m_jcExn;
};

extern CJobCodeForItem g_jobCodeForItem;
