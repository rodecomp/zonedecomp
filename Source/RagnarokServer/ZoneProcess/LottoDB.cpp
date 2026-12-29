// LTCG builds the constructor for its one object, g_lottoDB (ZoneProcess2nd.cpp), and the queries use it too:
// every caller passes g_lottoDB. The queries take numbers in ecx. GetLotto compares its return codes constant first
// (`xor ecx,ecx; cmp cx,ax`) and traces a failure after the fact, from ret.
#include "LottoDB.h"
#include "AegisBuilds.h"
#include "AegisChanges.h"
#include <new>

CLottoDB* CLottoDB::m_cpSelf = NULL;

CLottoDB::CLottoDB()
{
	m_bOK = true;
}

CLottoDB::~CLottoDB()
{
}

bool CLottoDB::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new (std::nothrow) CLottoDB();
	if (m_cpSelf == NULL)
		return false;

	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// Gravity's test is the wrong way round: the object is never destroyed
void CLottoDB::DestroyInstance()
{
	if (m_cpSelf == NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

#include "LottoDBAsb6.inl"
