// LTCG passes InitPosition's `this` in esi.
#include <windows.h>
#include <mmsystem.h>
#include "HostPathFinder.h"

// OFFSET: 0x00698824
// FUNCTION: fn_16707
void CHostPathInfo::InitPosition(int x, int y, unsigned char dir)
{
	m_moveInfo.xPos = x;
	m_moveInfo.yPos = y;
	m_moveInfo.dxPos = x;
	m_moveInfo.dyPos = y;
	m_startPointX = static_cast<float>(x);
	m_startPointY = static_cast<float>(y);
	m_moveInfo.dir = dir;
	m_moveInfo.state = 3;  // the name of this state is not known yet
	m_moveInfo.LastTime = timeGetTime();
}
