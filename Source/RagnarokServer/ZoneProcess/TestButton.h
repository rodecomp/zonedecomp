// CTestButton: a push button of the zone's window (TestButton.cpp, base build PDB). Parameter names are ours.
#pragma once

#include <windows.h>

class CTestButton
{
public:
	void OnCreate(HWND in_hParentWnd, HINSTANCE in_hInstance, int in_X, int in_Y, int in_Width, int in_Height,
		const char* in_pText);
	int GetX() const { return m_X; }
	int GetWidth() const { return m_Width; }
	int GetY() const { return m_Y; }
	CTestButton(HMENU const in_hMenu);
	~CTestButton();
private:
	HWND m_hWnd;
	HMENU m_hMenu;
	int m_X;
	int m_Y;
	int m_Width;
	int m_Height;
};
