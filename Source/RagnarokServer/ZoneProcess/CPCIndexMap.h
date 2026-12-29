// CPCIndexMap: finds the key of a player in CPCSessionMap by account, character or name (ASB7 0x6ffe85-0x700257). ASB7
// only; before it CCharacterMgr had one map by account. The class name is Gravity's (RTTI), the names of members and
// methods are ours.
#pragma once
#include "AegisBuilds.h"

#include <map>
#include <string>

class CPC;

class CPCIndexMap  // 0x1c bytes, virtual table 0x875cbc
{
public:
	CPCIndexMap();  // 0x6ffe85
	virtual ~CPCIndexMap();  // 0x6ffffa

	void Remove(CPC* in_pPC);  // 0x70001c
	__int64 FindByAID(const unsigned int in_AID) const;  // 0x70008a, 0: none
	__int64 FindByGID(const unsigned int in_GID) const;  // 0x7000c1
	__int64 FindByName(const std::string in_Name) const;  // 0x7000f8
	bool Add(CPC* in_pPC);  // 0x70014f: again once the name is known; false when no name was added

private:
	std::map<unsigned int, __int64> m_ByAID;  // +0x4
	std::map<unsigned int, __int64> m_ByGID;  // +0xc
	std::map<std::string, __int64> m_ByName;  // +0x14
};
