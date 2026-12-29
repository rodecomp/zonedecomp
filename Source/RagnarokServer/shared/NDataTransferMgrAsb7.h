// NDataTransferMgr (RTTI): data handed on under a number (kept 30 seconds at most); Get takes it out. ASB7 has it beside
// N3DataTransferMgr, which serves the C2 clients only (0x769230). Member names as N3DataTransferMgr's in the base build's PDB.
#pragma once
#include <windows.h>
#include <deque>
#include <vector>

class NDataTransferMgr
{
public:
	class lcData
	{
	public:
		unsigned int m_Key;  // +0x4
		unsigned long m_Time;
		std::vector<unsigned char> m_data;

	public:
		// OFFSET: 0x0075ABA6
		// FUNCTION: fn_22099
		lcData(const unsigned int in_Key, const unsigned long in_Time, const std::vector<unsigned char>& in_data)
			: m_Key(in_Key), m_Time(in_Time), m_data(in_data) {}  // 0x75aba6
		// OFFSET: 0x0075AC8B
		// FUNCTION: fn_22102
		virtual ~lcData() {}
	};

private:
	static NDataTransferMgr* m_cpSelf;  // 0x97fb3c
	bool m_bOK;
	CRITICAL_SECTION m_CS;  // +0x8
	std::deque<lcData> m_DataList;  // +0x20

public:
	bool isOK() const { return m_bOK; }
	unsigned int Put(const unsigned char* const in_cpBegin, const unsigned char* const in_cpEnd);  // 0x75af3b
	std::vector<unsigned char> Get(const unsigned int in_Key);  // 0x75ae01: empty for an unknown number

public:
	static bool CreateInstance();  // 0x75ad7f
	static void DestroyInstance();  // 0x75ade9
	static NDataTransferMgr* GetObj() { return m_cpSelf; }

private:
	NDataTransferMgr();  // 0x75ab1f
	virtual ~NDataTransferMgr();  // 0x75ac34
};
