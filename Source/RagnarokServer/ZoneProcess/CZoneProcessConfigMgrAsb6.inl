// ASB6 only (AEGIS_ASB6): the databases' passwords (see CZoneProcessConfigMgr.h). Included in ZoneProcess2nd.cpp.
#include "CZoneProcessConfigMgr.h"
#include "NStringCrypt.h"
#include "NStringCryptAsb6.inl"
#include <new>

CZoneProcessConfigMgr* CZoneProcessConfigMgr::m_cpSelf = NULL;

namespace
{
class CStringCrypt : public NStringCrypt  // its RTTI name
{
public:
	CStringCrypt(const unsigned long in_Seed, const unsigned long in_Multiplier, const unsigned long in_Increment, const std::string in_Key);
	virtual ~CStringCrypt();
};

// OFFSET: 0x0043C410
// FUNCTION: fn_01878
CStringCrypt::CStringCrypt(const unsigned long in_Seed, const unsigned long in_Multiplier, const unsigned long in_Increment, const std::string in_Key)
	: NStringCrypt(in_Seed, in_Multiplier, in_Increment, in_Key)
{
}

// OFFSET: 0x0043C481
// FUNCTION: fn_01879
CStringCrypt::~CStringCrypt()
{
}
}

// OFFSET: 0x0043C94A
// FUNCTION: fn_01889
CZoneProcessConfigMgr::CZoneProcessConfigMgr()
	: m_bOK(false)
	, m_bRefiningEvent(false)
{
	m_bOK = false;
	std::pair<bool, std::string> result = this->Init();
	if (!result.first)
	{
		MessageBoxA(NULL, result.second.c_str(), "ZoneProcessConfig Error", MB_OK);
		return;
	}
	m_bOK = true;
}

// OFFSET: 0x0043CB0E
// FUNCTION: fn_01892
std::pair<bool, std::string> CZoneProcessConfigMgr::Init()
{
	const CStringCrypt crypt(0x0a5c0a01, 0x40b00502, 0x030ed253, "G1F2AEBJKNHLCD3IM");
	{
		char dbPwd[0x80] = { 0 };
		GetPrivateProfileStringA("ETC", "DB", "", dbPwd, sizeof(dbPwd), ".\\RO.inf");
		const std::pair<bool, std::string> db = crypt.Decrypt(dbPwd);
		if (!db.first)
			return std::make_pair(false, db.second + std::string("\n") + std::string("db password fail RO.inf->ETC->DB"));
		m_LogPwd = db.second;
		m_IPInfoPwd = db.second;
		m_CharacterPwd = db.second;

		char globalPwd[0x80] = { 0 };
		GetPrivateProfileStringA("ETC", "GLOBAL_DB", dbPwd, globalPwd, sizeof(globalPwd), ".\\RO.inf");
		const std::pair<bool, std::string> global = crypt.Decrypt(globalPwd);
		if (!global.first)
			return std::make_pair(false, global.second + std::string("\n") + std::string("db password fail RO.inf->ETC->GLOBAL_DB"));
		m_ScriptPwd = global.second;
		m_UnknownPwd = global.second;
		m_GlobalInfoPwd = global.second;
	}
	{
		char cashShopPwd[0x80] = { 0 };
		GetPrivateProfileStringA("ETC", "DBPWD_CASHITEMSHOP", "", cashShopPwd, sizeof(cashShopPwd), ".\\RO.inf");
		const std::pair<bool, std::string> cashShop = crypt.Decrypt(cashShopPwd);
		if (!cashShop.first)
			return std::make_pair(false, cashShop.second + std::string("\n") + std::string("db password fail RO.inf->ETC->DBPWD_CASHITEMSHOP"));
		m_CashShopPwd = cashShop.second;
	}
	m_bRefiningEvent = GetPrivateProfileIntA("ETC", "refining percentage increase event", 0, ".\\RO.inf") == 1;
	return std::make_pair(true, "good");
}

// OFFSET: 0x0043D034
// FUNCTION: fn_01893
bool CZoneProcessConfigMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CZoneProcessConfigMgr;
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

// OFFSET: 0x0043D0A1
// FUNCTION: fn_01894
void CZoneProcessConfigMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}
