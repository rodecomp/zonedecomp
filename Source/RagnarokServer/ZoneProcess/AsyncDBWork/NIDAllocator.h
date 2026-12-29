// NIDAllocator: hands out object IDs by named group (AsyncDBWork/NIDAllocator.cpp, base build PDB): the lobby
// server's N2IDAllocator as the zone has it, its groups keyed by name, an ID the group's number in the top byte.
#pragma once
#include <windows.h>
#include <map>
#include <queue>
#include <string>

class NIDAllocator
{
public:
	class NIDGenerator
	{
	private:
		const unsigned int m_MinID;
		const unsigned int m_MaxID;
		const unsigned char m_GroupID;

	private:
		typedef std::map<unsigned int, bool> IDCONTAINER;
		typedef IDCONTAINER::iterator IDCONTAINERITOR;
		typedef std::queue<unsigned int> STANDBYIDQUEUE;

		STANDBYIDQUEUE m_StandbyIDqueue;
		IDCONTAINER m_IDContainer;
		bool m_bOK;

	public:
		bool isOK() const;
		unsigned int Alloc();
		void Free(const unsigned int in_ID);
		int GetGroupID() { return m_GroupID; }

	public:
		NIDGenerator(const unsigned int in_GroupID, const unsigned int in_MinID, const unsigned int in_MaxID);
		virtual ~NIDGenerator();
	};

private:
	static NIDAllocator* m_cpSelf;
	CRITICAL_SECTION m_CS;
	bool m_bOK;

	typedef std::map<std::string, NIDGenerator*> GROUPCONTAINER;
	typedef GROUPCONTAINER::iterator GROUPCONTAINERITOR;
	GROUPCONTAINER m_GroupContainer;
	unsigned int m_LastAlloGroupNum;

private:
	bool Create();
	void Destory();

public:
	bool isOK() const;
	bool RegisterGroup(const std::string in_strGroupName, const unsigned int in_MinID, const unsigned int in_MaxID);
	unsigned int Alloc(const std::string in_strGroupName);
	void Free(const std::string in_strGroupName, const unsigned int in_ID);
	const int GetGroupID(const unsigned int in_ID);
	const int GetGroupID(const std::string in_strGroupName);

public:
	static NIDAllocator* GetObj();
	static bool CreateInstance();
	static void DestoryInstance();

protected:
	NIDAllocator();
	virtual ~NIDAllocator();
};
