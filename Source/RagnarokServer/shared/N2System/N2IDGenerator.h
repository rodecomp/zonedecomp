
#pragma once


#include <map>
#include <queue>
using namespace std;

class N2IDGenerator  
{
	private:
		const unsigned int     m_MinID;
		const unsigned int     m_MaxID;
		const unsigned int     m_GroupID;

	private:
		typedef map<unsigned int,bool> IDCONTAINER;
		typedef IDCONTAINER::iterator  IDCONTAINERITOR;
		typedef queue<unsigned int>    STANDBYIDQUEUE;

		STANDBYIDQUEUE         m_StandbyIDqueue;			
		IDCONTAINER		       m_IDContainer;
		bool                   m_bOK;

	public:
		const bool isOK(void) const { return m_bOK; };
		unsigned int Alloc(void);
		void         Free(const unsigned int in_ID);
		const int    GetGroupID(void){ return m_GroupID; };

	public:
		N2IDGenerator(
			const unsigned int in_GroupID,
			const unsigned int in_MinID,
			const unsigned int in_MaxID);
		virtual ~N2IDGenerator(void);
};





