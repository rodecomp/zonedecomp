// CMyPoint: a map position (base build PDB), partial: the two coordinates m_x and m_y and their accessors x() and y()
// (the PDB lists both). The readers use the accessors: they are inline functions of their own under LTCG, so a reader
// is compiled after them, as in the base build (SK_WL_EARTHSTRAIN::GetDirection: a leaf without them, it was compiled
// before pow(double, int) and took PCProperty_Japan's 1.0; lit83).
#pragma once

class CMyPoint
{
public:
	CMyPoint() {}
	CMyPoint(int in_X, int in_Y) : m_x(in_X), m_y(in_Y) {}

	int x() const { return m_x; }
	int y() const { return m_y; }

	int m_x;
	int m_y;
};
