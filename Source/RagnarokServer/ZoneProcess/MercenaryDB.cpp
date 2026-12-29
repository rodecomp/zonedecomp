// LTCG builds the constructor for its one object, g_merceDB (ZoneProcess2nd.cpp), and the queries use it too: their
// callers (CNpcHomun, AmpLogonPermit) pass g_merceDB. The queries use CODBC's own statement handle.
#include "MercenaryDB.h"
#include "AegisBuilds.h"
#include <new>
#include "AegisChanges.h"
#include "NCriticalErrorLog.h"
#include <vector>
#include <algorithm>

// the functions' file and class in the log
#define HOMUN_DB_FILE AEGIS_FILE("MercenaryDB.cpp")
#define HOMUN_DB_CLASS "CMerceDB"

namespace
{
	std::vector<int> GetHoumunJobList()
	{
		int InitTbl[] = {
			6048, 6049, 6050, 6051, 6052,
			6001, 6002, 6003, 6004, 6005, 6006, 6007, 6008, 6009, 6010, 6011, 6012, 6013, 6014, 6015, 6016,
		};
		std::vector<int> List;
		List.insert(List.end(), InitTbl, InitTbl + sizeof(InitTbl) / sizeof(InitTbl[0]));
		return List;
	}

	bool IsHomunJob(const int in_Job)
	{
		static std::vector<int> Tbl = GetHoumunJobList();
		return Tbl.end() != std::find(Tbl.begin(), Tbl.end(), in_Job);
	}
}

CMerceDB* CMerceDB::m_cpSelf = NULL;



// 2005's procedures take the homunculus's own number first
#define HOMUN_PARAM(n) n

CMerceDB::CMerceDB()
{
	m_bOK = true;
}

CMerceDB::~CMerceDB()
{
}

bool CMerceDB::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new (std::nothrow) CMerceDB();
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

void CMerceDB::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

#include "MercenaryDBAsb6.inl"
