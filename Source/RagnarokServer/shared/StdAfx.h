// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//

#if !defined(AFX_STDAFX_H__006EA492_7257_4FA9_BD3C_598F6A988C42__INCLUDED_)
#define AFX_STDAFX_H__006EA492_7257_4FA9_BD3C_598F6A988C42__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#pragma warning(disable : 4786)  
#pragma warning(disable : 4291)
#endif // _MSC_VER > 1000

//#define PROFILE_ENABLE

#define WIN32_LEAN_AND_MEAN		// Exclude rarely-used stuff from Windows headers
#include <windows.h>
#include <winsock2.h>
#include <sql.h>				////////////////////////
#include <sqlext.h>				//	ODBC header file  //
#include <sqltypes.h>			////////////////////////
#include <map>
#include <list>
#include <queue>
#include <string>
#include <set>
#include "mmsystem.h"
using namespace std;

//#include	"mmgr.h"
// TODO: reference additional headers your program requires here

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#pragma warning( disable : 4996 )

#endif // !defined(AFX_STDAFX_H__006EA492_7257_4FA9_BD3C_598F6A988C42__INCLUDED_)
