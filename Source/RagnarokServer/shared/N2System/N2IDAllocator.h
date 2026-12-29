// N2IDAllocator: the lobby server's copy without RegisterGroup, Alloc and Free, which the base build doesn't have.
#pragma once


#include <windows.h>
#include <queue>
#include <map>
#include <string>
using namespace std;
#include "N2IDGenerator.h"


class N2IDAllocator  
{
		static N2IDAllocator* m_cpSelf;
		CRITICAL_SECTION      m_CS;
		bool m_bOK;		
		//Key : GroupID
		typedef map<unsigned short int,N2IDGenerator*>  GROUPCONTAINER;
		typedef GROUPCONTAINER::iterator    GROUPCONTAINERITOR;
		GROUPCONTAINER	m_GroupContainer;		
		bool Create(void);
		void Destroy(void);
public:
		bool		 isOK(void) const{ return m_bOK; };
		static inline N2IDAllocator* InstanceN2IDAllocator(void){ return m_cpSelf; };
		static inline unsigned short int GetGroupID(const unsigned int in_ID){ return (in_ID >> 16) & 0xffff; };
		//static N2IDAllocator* GetObj(void);
		static bool CreateInstance(void);
		static void DestoryInstance(void);
protected:
		N2IDAllocator(void);
		virtual ~N2IDAllocator(void);

};


