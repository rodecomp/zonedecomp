// N3DataTransferMgr: data handed between threads under a numeric key (kept 30 seconds at most); a singleton.
// Decompiled (no lobby copy); names and layout from the base build's PDB.
#pragma once
#include <windows.h>
#include <string>
#include <vector>
#include <map>

class N3DataTransferMgr
{
public:
	class lcData
	{
	public:
		std::vector<unsigned char> m_data;
		unsigned long m_Time;

	public:
		// OFFSET: 0x007692AB
		// FUNCTION: fn_22329
		lcData() : m_Time(0) {}
		// OFFSET: 0x00769271
		// FUNCTION: fn_22328
		lcData(const std::vector<unsigned char>& in_data, const unsigned long in_Time)
			: m_data(in_data), m_Time(in_Time) {}
		// OFFSET: 0x0076941F
		// FUNCTION: fn_22334
		virtual ~lcData() {}
	};

private:
	static N3DataTransferMgr* m_cpSelf;
	bool m_bOK;
	CRITICAL_SECTION m_CS;
	typedef std::map<unsigned int, lcData> DATAMAP;
	DATAMAP m_DataMap;

public:
	bool isOK() const { return m_bOK; }
	unsigned int Put(std::vector<unsigned char>& in_data);
	unsigned int Put(std::string in_str);
	std::vector<unsigned char> Get(const unsigned int in_Key);
	std::string GetStr(const unsigned int in_Key);

public:
	static bool CreateInstance();
	static void DestroyInstance();
	static N3DataTransferMgr* GetObj() { return m_cpSelf; }

private:
	N3DataTransferMgr();
	virtual ~N3DataTransferMgr();
};
