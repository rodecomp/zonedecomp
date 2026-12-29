// CMercenaryDBV2 (decompiled). LTCG passes `this` to the constructor in ebx and folds m_cpSelf into isOK, whose one
// caller is CreateInstance (CProcessMgr's ZsvrStartup3st, no source: a stand-in).
#include "stdafx.h"
#include "MercenaryDBV2.h"

CMercenaryDBV2* CMercenaryDBV2::m_cpSelf = NULL;

CMercenaryDBV2::CMercenaryDBV2(const std::string in_strFileDSN, const std::string in_strPWD,
	const enum CODBCV2Connector::enumConncetType in_eConnectType)
{
	m_bOK = false;
	if (true == this->CODBCV2::Init(in_strFileDSN.c_str(), in_strPWD.c_str(), in_eConnectType, true))
		m_bOK = true;
}

CMercenaryDBV2::~CMercenaryDBV2()
{
}

bool CMercenaryDBV2::isOK() const
{
	return m_bOK;
}

bool CMercenaryDBV2::CreateInstance(const std::string in_strFileDSN, const std::string in_strPWD,
	const enum CODBCV2Connector::enumConncetType in_eConnectType)
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new CMercenaryDBV2(in_strFileDSN, in_strPWD, in_eConnectType);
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

void CMercenaryDBV2::DestoryInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}
