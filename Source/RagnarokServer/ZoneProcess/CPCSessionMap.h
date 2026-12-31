// CPCSessionMap: the players who are connected, by the number their connection got (CPC::GetLoginKey), so in the order
// they came (ASB7 0x7007f5-0x700998). ASB7 only; before it CCharacterMgr had an array of them. The class name is
// Gravity's (RTTI), the names of members and methods are ours.
#pragma once
#include "AegisBuilds.h"

#include <map>

class CPC;

class CPCSessionMap  // 0xc bytes, virtual table 0x875cc8
{
public:
	CPCSessionMap();  // 0x7007f5
	virtual ~CPCSessionMap();  // 0x70089e

	void Remove(const unsigned __int64 in_Key);  // 0x7008c0
	CPC* Find(const unsigned __int64& in_Key);  // 0x7008d3
	CPC* First() const;  // 0x7008fb
	CPC* Next(const unsigned __int64& in_Key) const;  // 0x70090b: the first after in_Key, which may be gone by now
	bool Add(CPC* in_pPC);  // 0x700945

private:
	std::map<unsigned __int64, CPC*> m_Map;  // +0x4
};
