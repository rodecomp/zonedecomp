// CJobCodeForItem: the job codes of JobCodeForItem.scp. A code is a set of jobs; SET2 builds one from groups made by
// SETGROUP. The code SETJC_ALL names fits every job, the one SETJC_EXN names fits every job but group 0's. Group 4
// (first class) and 6 (second class) together are the jobs that can use arrows.
#include "JobCodeForItem.h"
#include "AegisChanges.h"
#include "../../common/JobNames.h"
#include "ScriptFileName.h"
#include "Path.h"
#include <windows.h>
#include "../ScriptLib/Compiler.h"
#include "../ScriptLib/BinBuf.h"
#include "../ScriptLib/TokenData.h"

extern CPathData g_pathData;

// g_jobCodeForItem: ZoneProcess2nd.cpp (its dynamic initializer is there in the base build)


// OFFSET: 0x00445C1D
// FUNCTION: fn_02249
CJobCodeForItem::CJobCodeForItem()
{
}

// OFFSET: 0x00445E13
// FUNCTION: fn_02256
CJobCodeForItem::~CJobCodeForItem()
{
}

// OFFSET: 0x00446565
// FUNCTION: fn_02269
bool CJobCodeForItem::Init()
{
	m_mapJob.clear();
	m_mapGroup.clear();
	m_jcAll = -1;
	m_jcExn = -1;
	if (!Compile())
		return false;

	CBinBuf bin;
	if (!bin.Load("JobCodeForItem.bin"))
		MessageBoxA(NULL, "JobCodeForItem.bin file load error", "error", MB_OK);
	m_interpreter.RegisterHandler(this);
	m_interpreter.Run(&bin, 0, false);
	while (m_interpreter.Proc())
		;
	return true;
}

// OFFSET: 0x00445F80
// FUNCTION: fn_02263
bool CJobCodeForItem::Compile()
{
	CCompiler compiler;
	if (!compiler.LoadDef(GetScriptFileName(SCRIPT_FILE_NPCSPR_DEF)))
	{
		MessageBoxA(NULL, "npcspr.def open error", "error", MB_OK);
		return false;
	}
	if (!compiler.SetBin("JobCodeForItem.bin"))
	{
		MessageBoxA(NULL, "JobCodeForItem.bin file open error", "error", MB_OK);
		return false;
	}
	if (!compiler.SetAsm("JobCodeForItem.asm"))
	{
		MessageBoxA(NULL, "JobCodeForItem.asm file open error", "error", MB_OK);
		return false;
	}
	if (!compiler.Run(g_pathData.SetFileName("JobCodeForItem.scp")))
	{
		MessageBoxA(NULL, "JobCodeForItem.scp file open error", "error", MB_OK);
		return false;
	}
	compiler.Optimize();
	return true;
}

// OFFSET: 0x00446719
// FUNCTION: fn_02272
bool CJobCodeForItem::OnFunc(int func, ParmQ& parm, TokenData& ret)
{
	switch (func)
	{
	case 0:
		return FuncSet(parm);
	case 1:
		return FuncSetJC_EXN(parm);
	case 2:
		return FuncSetJC_ALL(parm);
	case 3:
		return FuncSetGroup(parm);
	case 4:
		return FuncSet2(parm);
	}
	return false;
}

// FOLDED: fn_01372
void CJobCodeForItem::OnError(const char* str)
{
}

// OFFSET: 0x0044626D
// FUNCTION: fn_02265
bool CJobCodeForItem::FuncSet(ParmQ& parm)
{
	const int count = (int)parm.size() - 1;
	if (count < 2)
	{
		MessageBoxA(NULL, "JobCodeForItem.scp SET needs no less than 2 argument", "script error", MB_OK);
		return false;
	}

	const int code = parm[0].GetNum();
	std::map<int, std::set<short> >::iterator iter = m_mapJob.find(code);
	if (m_mapJob.end() == iter)
	{
		std::set<short> jobs;
		for (int i = 1; i < count; ++i)
			jobs.insert((unsigned short)parm[i].GetNum());
		m_mapJob[code] = jobs;
	}
	else
	{
		for (int i = 1; i < count; ++i)
			iter->second.insert((unsigned short)parm[i].GetNum());
	}
	return true;
}

// OFFSET: 0x00446528
// FUNCTION: fn_02268
bool CJobCodeForItem::FuncSetJC_EXN(ParmQ& parm)
{
	if ((int)parm.size() < 1)
	{
		MessageBoxA(NULL, "JobCodeForItem.scp SetJC_EXN needs no less than 1 argument", "script error", MB_OK);
		return false;
	}
	m_jcExn = parm[0].GetNum();
	return true;
}

// OFFSET: 0x004464EB
// FUNCTION: fn_02267
bool CJobCodeForItem::FuncSetJC_ALL(ParmQ& parm)
{
	if ((int)parm.size() < 1)
	{
		MessageBoxA(NULL, "JobCodeForItem.scp SetJC_ALL needs no less than 1 argument", "script error", MB_OK);
		return false;
	}
	m_jcAll = parm[0].GetNum();
	return true;
}

// OFFSET: 0x004463AC
// FUNCTION: fn_02266
bool CJobCodeForItem::FuncSetGroup(ParmQ& parm)
{
	const int count = (int)parm.size() - 1;
	if (count < 2)
	{
		MessageBoxA(NULL, "JobCodeForItem.scp SetGroup needs no less than 2 argument", "script error", MB_OK);
		return false;
	}

	const int group = parm[0].GetNum();
	std::map<int, std::set<short> >::iterator iter = m_mapGroup.find(group);
	if (m_mapGroup.end() == iter)
	{
		std::set<short> jobs;
		for (int i = 1; i < count; ++i)
			jobs.insert((unsigned short)parm[i].GetNum());
		m_mapGroup[group] = jobs;
	}
	else
	{
		for (int i = 1; i < count; ++i)
			iter->second.insert((unsigned short)parm[i].GetNum());
	}
	return true;
}

// OFFSET: 0x00446064
// FUNCTION: fn_02264
bool CJobCodeForItem::FuncSet2(ParmQ& parm)
{
	const int count = (int)parm.size() - 1;
	if (count < 2)
	{
		MessageBoxA(NULL, "JobCodeForItem.scp SET2 needs no less than 2 argument", "script error", MB_OK);
		return false;
	}

	const int code = parm[0].GetNum();
	std::map<int, std::set<short> >::iterator iter = m_mapJob.find(code);
	if (m_mapJob.end() == iter)
	{
		std::set<short> jobs;
		for (int i = 1; i < count; ++i)
		{
			std::map<int, std::set<short> >::iterator group = m_mapGroup.find(parm[i].GetNum());
			if (group == m_mapGroup.end())
			{
				MessageBoxA(NULL, "JobCodeForItem.scp SET2 invalid job group parameter", "script error", MB_OK);
				return false;
			}
			for (std::set<short>::iterator job = group->second.begin(); job != group->second.end(); ++job)
				jobs.insert(*job);
		}
		m_mapJob[code] = jobs;
	}
	else
	{
		for (int i = 1; i < count; ++i)
		{
			std::map<int, std::set<short> >::iterator group = m_mapGroup.find(parm[i].GetNum());
			if (group == m_mapGroup.end())
			{
				MessageBoxA(NULL, "JobCodeForItem.scp SET2 invalid job group parameter", "script error", MB_OK);
				return false;
			}
			for (std::set<short>::iterator job = group->second.begin(); job != group->second.end(); ++job)
				iter->second.insert(*job);
		}
	}
	return true;
}

// OFFSET: 0x00446691
// FUNCTION: fn_02271
bool CJobCodeForItem::IsJobForEquip(short job, unsigned long jobCode)
{
	if ((int)jobCode == m_jcAll)
		return true;

	if ((int)jobCode == m_jcExn)
	{
		std::map<int, std::set<short> >::iterator group = m_mapGroup.find(0);
		if (group->second.find(job) == group->second.end())
			return true;
		return false;
	}

	std::map<int, std::set<short> >::iterator iter = m_mapJob.find((int)jobCode);
	if (m_mapJob.end() == iter)
		return false;
	if (iter->second.find(job) != iter->second.end())
		return true;
	return false;
}

// OFFSET: 0x004465FD
// FUNCTION: fn_02270
bool CJobCodeForItem::IsJobForArrow(short job)
{
	bool result = false;
	std::map<int, std::set<short> >::iterator first = m_mapGroup.find(4);
	if (first == m_mapGroup.end())
		return false;
	std::map<int, std::set<short> >::iterator second = m_mapGroup.find(6);
	if (second == m_mapGroup.end())
		return false;
	if (first->second.find(job) != first->second.end())
		result = true;
	if (second->second.find(job) != second->second.end())
		result = true;
	return result;
}
