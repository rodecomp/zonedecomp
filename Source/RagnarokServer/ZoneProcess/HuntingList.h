// CHuntingList: a character's hunting list (monster job to hunted count, at most 10), saved as binary in the
// character DB, as CTimeList is. Members as the base build's PDB declares them.
#pragma once
#include <map>
#include <string>

class CHuntingList
{
public:
	CHuntingList();
	virtual ~CHuntingList();

public:
	bool IsHuntingListFull();
	int FindHuntingList(int mobID);
	int AddHuntingList(int mobID);
	bool DeleteHuntingList(int mobID);
	bool SetHuntingList(int mobID, int count);
	void ClearHuntingList();
	int ReadBinary(unsigned char* buf, int len);
	int WriteBinary(unsigned char* buf, int& len);
	bool PlusOneCount(int mobID);
	void DisplayHuntingList(std::string& out);
	void DisplayHuntingList2(std::string& out);
	int UseHuntingList();
	int CheckHuntingList(int mobID);

private:
	enum { MAX_HUNTINGLIST = 10 };
	std::map<int, int> m_mob2Count;
};
