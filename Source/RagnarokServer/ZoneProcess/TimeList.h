// CTimeList: a character's timed entries (index to start time, at most 50), saved as binary in the character DB.
// Members as the base build's PDB declares them.
#pragma once
#include <map>
#include <string>

class CTimeList
{
public:
	CTimeList();
	virtual ~CTimeList();

public:
	bool IsTimeListFull();
	long FindTimeList(int index);
	int AddTimeList(int index);
	bool DeleteTimeList(int index);
	bool SetTimeList(int index, int time);
	void ClearTimeList();
	int ReadBinary(unsigned char* buf, int len);
	int WriteBinary(unsigned char* buf, int& len);
	void DisplayTimeList(std::string& out);

private:
	enum { MAX_TIMELIST = 50 };
	std::map<int, long> m_index2Time;
};
