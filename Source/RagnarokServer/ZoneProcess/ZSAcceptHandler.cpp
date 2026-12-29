#include "AegisChanges.h"
#include "PC.h"  // first: winsock2.h before windows.h
#include "CZSAcceptHandler.h"
#include "CharacterMgr.h"
#include "PCPacketHandler.h"
#include "Client/C2StreamObject.h"
#include "CAsyncStreamRecycleMgr.h"
#include "CRecyclePCObjectMgr.h"


// g_zsAcceptHandler: ZoneProcess2nd.cpp (its dynamic initializer is there in the base build)


// OFFSET: 0x0069281C
// FUNCTION: fn_16495
CZSAcceptHandler::CZSAcceptHandler() : m_acceptable(0)
{
}

// OFFSET: 0x0069284C
// FUNCTION: fn_16496
CZSAcceptHandler::~CZSAcceptHandler()
{
}

// OFFSET: 0x006928B0
// FUNCTION: fn_16498
BOOL CZSAcceptHandler::OnConnect(SOCKET s, DWORD ip)
{
	if (m_acceptable == 0)
	{
		return FALSE;
	}
	CAsyncStream* stream = CAsyncStreamRecycleMgr::GetObj()->Alloc();
	if (stream == NULL)
	{
		return FALSE;
	}
	CPC* pc = CRecyclePCObjectMgr::GetObj()->Alloc();
	if (pc == NULL)
	{
		CAsyncStreamRecycleMgr::GetObj()->Free(stream);
		return FALSE;
	}
	stream->Init((CPacketHandler*)pc->GetPacketHandler());  // a CPacketHandler (PCPacketHandler.h is partial)
	pc->Init(stream, ip);
	if (!CCharacterMgr::GetObj()->AddCharacter(pc))
	{
		CCharacterMgr::GetObj()->Free(pc);
		CAsyncStreamRecycleMgr::GetObj()->Free(stream);
		return FALSE;
	}
	if (!stream->Open(s))
	{
		CCharacterMgr::GetObj()->RemoveCharacter(pc);  // the base does not free the stream here
		return FALSE;
	}
	return TRUE;
}



// PDB: declared, not in the exe: nothing calls it, so the linker drops it
