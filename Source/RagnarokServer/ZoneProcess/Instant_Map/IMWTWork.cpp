// LTCG passes the constructor's `this` in eax and folds its only caller's type (TYPE_LOADMAP, IMWTWork_LoadMap) in.
#include "IMWTWork.h"

// OFFSET: 0x0073AD1B
// FUNCTION: fn_20845
CIMWTWork::CIMWTWork(const enumTYPE in_Type)
	: m_Type(in_Type)
{
}

// FOLDED: fn_00591
void CIMWTWork::Run()
{
}

CIMWTWork::~CIMWTWork()
{
}
