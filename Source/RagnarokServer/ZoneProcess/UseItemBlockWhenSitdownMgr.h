// CUseItemBlockWhenSitdownMgr: the items a sitting player can't use (UseItemBlockWhenSitdownMgr.cpp, base build PDB),
// read from UseItemBlockWhenSitdown.lua's main(), which calls add(ITID, name) once per item. A singleton made by the
// zone's startup.
#pragma once
#include <vector>

class CUseItemBlockWhenSitdownMgr
{
public:
	typedef std::vector<int> BLOCKITEMLIST;
	bool isOK() const { return m_bOK; }
	void Add(const int in_ITID);
	bool IsBlockItem(const int in_ITID) const;
	static bool CreateInstance();
	static void DestroyInstance();
	static CUseItemBlockWhenSitdownMgr* GetObj() { return m_cpSelf; }
private:
	static CUseItemBlockWhenSitdownMgr* m_cpSelf;
	bool m_bOK;
	BLOCKITEMLIST m_ItemList;
	CUseItemBlockWhenSitdownMgr();
	~CUseItemBlockWhenSitdownMgr();
	bool Create();
	bool Init();
};
