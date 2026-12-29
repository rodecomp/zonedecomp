// EnumConditionState::CEnumConditionStateMgr: which numbers of the states are real ones (1 to 12, 29 to 35, 37 and 39).
// ASB7 only; before it everything from 0 to 41 was let through. The names of the class and its namespace are Gravity's
// (RTTI), the members' are ours.
#pragma once
#include "AegisBuilds.h"

#include <set>

namespace EnumConditionState
{
class CEnumConditionStateMgr  // 0x10 bytes
{
public:
	static bool CreateInstance();  // 0x42466f
	static void DestroyInstance();  // 0x4246da
	static CEnumConditionStateMgr* GetObj() { return m_cpSelf; }

	// OFFSET: 0x004DF240
	// FUNCTION: fn_05161
	bool IsExist(int in_State) const { return m_List.find(in_State) != m_List.end(); }  // 0x4df240
	// OFFSET: 0x005A5117
	// FUNCTION: fn_09125
	std::set<int> GetList() const { return m_List; }  // 0x5a5117

private:
	CEnumConditionStateMgr();  // 0x4245b7
	virtual ~CEnumConditionStateMgr() {}
	const bool isOK() const;  // 0x424925
	bool Create();  // 0x424667
	void AddAll();  // 0x4246f2

private:
	static CEnumConditionStateMgr* m_cpSelf;  // 0x9767ec

	bool m_bOK;  // +0x4
	std::set<int> m_List;  // +0x8
};
}
