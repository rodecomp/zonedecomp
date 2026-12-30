// CUIDGenerator: the items' unique identity numbers (base build: UIDGeneratorV4.obj). LTCG passes `this` in eax to
// the constructor and Get. The log names this file as Gravity's build saw it.
#include "stdafx.h"
#include "AegisBuilds.h"
#include <new>
#include <stdlib.h>
#include "UIDGenerator.h"
#include "ODBCV2.h"
#include "ODBCV2Handler.h"
#include "ODBCV2Util.h"
#include "DSNFiles.h"
#include "NCriticalErrorLog.h"
#include "AegisChanges.h"

const char* const GetCharDBPwd();  // CProcessMgr.cpp

CUIDGenerator* CUIDGenerator::m_cpSelf = NULL;

CUIDGenerator::CUIDGenerator()
{
	m_ServerBootSequeceNum = 0;
	m_SequenceNum = 0xffffffff;
	m_bOK = true;
}

CUIDGenerator::~CUIDGenerator()
{
}


// FOLDED: fn_01851
bool CUIDGenerator::isOK() const
{
	return m_bOK;
}

bool CUIDGenerator::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new(std::nothrow) CUIDGenerator;
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->isOK())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x006A580A
// FUNCTION: fn_24753
void CUIDGenerator::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

#include "UIDGeneratorV4Asb6.inl"

// OFFSET: 0x006A5868
// FUNCTION: fn_17096
bool CUIDGenerator::Init()
{
	if (!LoadBootingSequenceNum())
	{
		MessageBox(NULL, "CUIDGenerator::Init() Error check critical log file", "UID Generator Error", MB_OK);
		return false;
	}
	m_SequenceNum = 0;
	return true;
}

// OFFSET: 0x006A5822
// FUNCTION: fn_17095
__int64 CUIDGenerator::Get()
{
	if (m_SequenceNum >= 0xffffffff)
	{
		if (!LoadBootingSequenceNum())
		{
			MessageBox(NULL, "CUIDGenerator::LoadBootingSequenceNum()\n must be server restart...", "UID Generator Error",
				MB_OK);
			exit(0);
		}
		m_SequenceNum = 0;
	}
	else
		++m_SequenceNum;
	return ((__int64)m_ServerBootSequeceNum << 32) + m_SequenceNum;
}
