// CIMWTWork (IMWTWork.cpp, base build PDB): a job of the instant map worker thread.
#pragma once

class CIMWTWork
{
public:
	enum enumTYPE
	{
		TYPE_LOADMAP = 0,
	};
	virtual void Run();
	const enumTYPE GetType() const { return m_Type; }
	CIMWTWork(const enumTYPE in_Type);
	virtual ~CIMWTWork();
	// --- end svc44 additions ---
private:
	enumTYPE m_Type;
};
