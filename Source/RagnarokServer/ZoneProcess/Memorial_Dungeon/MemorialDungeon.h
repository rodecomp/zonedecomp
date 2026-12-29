// CMemorialDungeon: a party's memorial dungeon as the zone knows it. Members as the base build's PDB declares them.
#pragma once
#include <string>

class CMemorialDungeon
{
public:
	CMemorialDungeon(const unsigned long in_ExistZSID, const std::string in_Name, const unsigned long in_hPartyID,
		const std::string in_PartyName, const unsigned long in_MemorialDungeonID, const int in_Factor);
	virtual ~CMemorialDungeon();

public:
	const unsigned long m_ExistZSID;
	const std::string m_Name;
	const unsigned long m_hPartyID;
	const std::string m_PartyName;
	const unsigned long m_MemorialDungeonID;
	const int m_Factor;
};
