// N2InterMessageSystem: the lobby server's copy without Insert, Remove and PostInterMessage, which the base build
// doesn't have.
#ifndef _N2INTERMESSAGESYSTEM_H
#define _N2INTERMESSAGESYSTEM_H

#include <map>
using namespace std;
class N2Inter;

class N2InterMessageSystem  
{
	private:
		static N2InterMessageSystem* m_cpSelf;
		CRITICAL_SECTION    m_CS;
		bool			    m_bOK;		

		typedef map<unsigned int,N2Inter*>  IOBJCONTAINER;
		typedef IOBJCONTAINER::iterator     IOBJCONTAINERITOR;
		IOBJCONTAINER m_InterObjContainer;

	public:
		bool isOK(void) const;

	public:
		//static N2InterMessageSystem* GetObj(void);
		static bool CreateInstance(void);
		static void DestoryInstance(void);
		static inline N2InterMessageSystem* InstanceN2InterMessageSystem(void){ return m_cpSelf; };

	protected:
		N2InterMessageSystem(void);
		virtual ~N2InterMessageSystem(void);

};

#endif
