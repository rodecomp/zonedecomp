// CStaticNPCAIDGenerator: the pool of account IDs for NPCs and monsters placed by scripts. Members as the base
// build's PDB declares them.
#pragma once
#include "AegisBuilds.h"

#include "CObjectAIDGenerator.h"
typedef CObjectAIDGenerator CStaticNPCAIDGenerator;

class CStaticNPCAID
{
public:
	// INLINED
	CStaticNPCAID(const int in_AID) : m_aid(in_AID) {}
	// OFFSET: 0x00567568
	// FUNCTION: fn_07427
	virtual ~CStaticNPCAID() { CStaticNPCAIDGenerator::GetObj()->Free(m_aid); }
	int m_aid;
};
