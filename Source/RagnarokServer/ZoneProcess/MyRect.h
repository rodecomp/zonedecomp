// CMyRect: a rectangle (x, y, width, height; base build PDB, the fields the units in source use). IsMyPoint and
// IsIntersection are in PC3rd2_Genetic.cpp.
#pragma once

class CMyPoint;

class CMyRect
{
public:
	CMyRect() : m_x(0), m_y(0), m_width(0), m_height(0) {}
	CMyRect(int in_x, int in_y, int in_width, int in_height) : m_x(in_x), m_y(in_y), m_width(in_width), m_height(in_height) {}
	bool IsMyPoint(const CMyPoint& in_Point) const;  // PC3rd2_Genetic.cpp
	bool IsIntersection(const CMyRect& in_Rect) const;
	int centerXpos() const { return m_x + m_width / 2; }
	int centerYpos() const { return m_y + m_height / 2; }

	int m_x;  // +0x0
	int m_y;  // +0x4
	int m_width;  // +0x8
	int m_height;  // +0xc
};
#include "CMyPoint.h"

// OFFSET: 0x004A69D3
// FUNCTION: fn_04486
inline bool CMyRect::IsMyPoint(const CMyPoint& in_Point) const
{
	return m_x <= in_Point.x() && in_Point.x() <= m_x + m_width - 1 ? m_y <= in_Point.y() && in_Point.y() <= m_y + m_height - 1 : false;
}

// OFFSET: 0x004C846D
// FUNCTION: fn_04780
inline bool CMyRect::IsIntersection(const CMyRect& in_Rect) const
{
	return IsMyPoint(CMyPoint(in_Rect.m_x, in_Rect.m_y))
		|| IsMyPoint(CMyPoint(in_Rect.m_x, in_Rect.m_y + in_Rect.m_height - 1))
		|| IsMyPoint(CMyPoint(in_Rect.m_x + in_Rect.m_width - 1, in_Rect.m_y))
		|| IsMyPoint(CMyPoint(in_Rect.m_x + in_Rect.m_width - 1, in_Rect.m_y + in_Rect.m_height - 1))
		|| in_Rect.IsMyPoint(CMyPoint(m_x, m_y))
		|| in_Rect.IsMyPoint(CMyPoint(m_x, m_y + m_height - 1))
		|| in_Rect.IsMyPoint(CMyPoint(m_x + m_width - 1, m_y))
		|| in_Rect.IsMyPoint(CMyPoint(m_x + m_width - 1, m_y + m_height - 1));
}
