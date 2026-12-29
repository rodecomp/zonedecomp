// Gravity's N2SyncObject (lobby server, shared/N2System/N2SyncObject.h) as the zone's N3 system names it.
#ifndef _N3SYSNCOBJECT_H
#define _N3SYSNCOBJECT_H

#include <windows.h>
#include "NSystemAsb6.h"
class N3SyncObject
{
	private:
		CRITICAL_SECTION& m_CS;
	public:
		N3SyncObject(CRITICAL_SECTION& in_CS);
		virtual ~N3SyncObject(void);

};


#endif
