// CCSAuth2 (base build PDB, 0x2c bytes): GameGuard's server-side authentication of one player (CPC::m_GameGuardAuth).
// Partial: its unit (GameGuard's library) has no source.
#pragma once

struct _GG_AUTH_PROTOCOL;

struct _GG_AUTH_DATA  // (field names ours)
{
	unsigned long dwIndex;
	unsigned long dwValue1;
	unsigned long dwValue2;
	unsigned long dwValue3;
};

class CCSAuth2
{
public:
	CCSAuth2();  // GameGuard's library, no source: CPC::CPC and ~CPC call them
	~CCSAuth2();
	void Init();
	unsigned long GetAuthQuery();  // GameGuard's library, no source
	unsigned long CheckAuthAnswer();

	_GG_AUTH_PROTOCOL* m_pProtocol;
	unsigned long m_bPrtcRef;
	unsigned long m_dwUserFlag;
	_GG_AUTH_DATA m_AuthQuery;
	_GG_AUTH_DATA m_AuthAnswer;
};
