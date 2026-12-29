// ASB6 only (AEGIS_ASB6): CZoneProcessConfigMgr (its RTTI name; ASB6 0x4169e4-0x417180): the databases' passwords from
// RO.inf. They are encrypted with NStringCrypt, not with 2013's Decrypt, so an old RO.inf needs them written anew. Included in
// ZoneProcess2nd.cpp; the getters' names are ours.
#pragma once
#include <string>
#include <utility>

class CZoneProcessConfigMgr
{
private:
	static CZoneProcessConfigMgr* m_cpSelf;  // ASB6 0x86080c

	bool m_bOK;  // +0x4
	std::string m_CharacterPwd;  // +0x8: character.dsn; RO.inf ETC/DB
	std::string m_LogPwd;  // +0x24: log.dsn; ETC/DB
	std::string m_IPInfoPwd;  // +0x40: ipinfo.dsn; ETC/DB
	std::string m_ScriptPwd;  // +0x5c: script.dsn; ETC/GLOBAL_DB
	std::string m_UnknownPwd;  // +0x78: ETC/GLOBAL_DB; no reader found
	std::string m_GlobalInfoPwd;  // +0x94: globalinfo.dsn; ETC/GLOBAL_DB
	std::string m_CashShopPwd;  // +0xb0: cashshop.dsn; ETC/DBPWD_CASHITEMSHOP
	std::string m_UnknownPwd2;  // +0xcc: only made empty and destroyed
	bool m_bRefiningEvent;  // ASB7 +0xc8: RO.inf ETC/"refining percentage increase event" = 1

private:
	CZoneProcessConfigMgr();
	// OFFSET: 0x0043CA40
	// FUNCTION: fn_01890
	virtual ~CZoneProcessConfigMgr() {}
	std::pair<bool, std::string> Init();

public:
	static bool CreateInstance();
	static void DestroyInstance();
	static CZoneProcessConfigMgr* GetObj() { return m_cpSelf; }

	// FOLDED: fn_12164
	std::string GetCharacterPwd() const { return m_CharacterPwd; }
	// OFFSET: 0x00688F8C
	// FUNCTION: fn_16337
	std::string GetLogPwd() const { return m_LogPwd; }
	// OFFSET: 0x0068EAEB
	// FUNCTION: fn_16453
	std::string GetIPInfoPwd() const { return m_IPInfoPwd; }
	// FOLDED: fn_16457
	std::string GetScriptPwd() const { return m_ScriptPwd; }
	// OFFSET: 0x0068E9E6
	// FUNCTION: fn_16451
	std::string GetGlobalInfoPwd() const { return m_GlobalInfoPwd; }
	// OFFSET: 0x0068E9AA
	// FUNCTION: fn_16450
	std::string GetCashShopPwd() const { return m_CashShopPwd; }
	bool IsRefiningEvent() const  // the name is ours
	{
		if (this == NULL)
			return false;
		return m_bRefiningEvent;
	}
};
