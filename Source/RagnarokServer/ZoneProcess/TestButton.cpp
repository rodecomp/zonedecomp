// LTCG passes the constructor's `this` in eax and the menu in edx; OnCreate's `this` in esi and x, y and width in
// edx, ecx and eax, and folds in the height every caller passes (21, OnWM_CREATE in ZoneProcess2nd.cpp).
#include "TestButton.h"

CTestButton::CTestButton(HMENU const in_hMenu)
	: m_hWnd(NULL), m_hMenu(in_hMenu), m_X(0), m_Y(0), m_Width(0), m_Height(0)
{
}

// Empty, and every call inlined (the atexit destructors of ZoneProcess2nd's buttons): the base build's linker dropped it.
CTestButton::~CTestButton()
{
}

// OFFSET: 0x006C17E7
// FUNCTION: fn_17674
void CTestButton::OnCreate(HWND in_hParentWnd, HINSTANCE in_hInstance, int in_X, int in_Y, int in_Width,
	int in_Height, const char* in_pText)
{
	m_X = in_X;
	m_Y = in_Y;
	m_Width = in_Width;
	m_Height = in_Height;
	m_hWnd = CreateWindowExA(0, "button", in_pText, WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON, in_X, in_Y, in_Width,
		in_Height, in_hParentWnd, m_hMenu, in_hInstance, NULL);
}
