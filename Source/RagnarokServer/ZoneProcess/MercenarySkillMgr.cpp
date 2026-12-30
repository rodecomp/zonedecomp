// CMercenarySkillMgr (MercenarySkillMgr.cpp): see MercenarySkillMgr.h.
#include "stdafx.h"
#include "MercenarySkillMgr.h"
#include "FTLexicalAnaysis.h"
#include "MonParameterMgr.h"
#include "SkillTypeInfoMgr.h"
#include "SkillTypeInfo.h"
#include "SKILLINFO.h"
#include "NPCMercenaryV2.h"
#include "CharacterMgr.h"
#include "ZoneEnums.h"
#include "Path.h"
#include <stdio.h>
#include <string.h>
#include <windows.h>

extern CPathData g_pathData;

CMercenarySkillMgr* CMercenarySkillMgr::m_cpSelf;

// OFFSET: 0x00570A66
// FUNCTION: fn_07682
CMercenarySkillMgr::CMercenarySkillMgr()
{
	m_bOK = false;
	if (this->Create())
		m_bOK = true;
}

// OFFSET: 0x00570AA8
// FUNCTION: fn_07683
CMercenarySkillMgr::~CMercenarySkillMgr()
{
}

// FOLDED: fn_01124
bool CMercenarySkillMgr::isOK() const
{
	return m_bOK;
}

void CMercenarySkillMgr::DestoryInstance()
{
	if (m_cpSelf)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x00571302
// FUNCTION: fn_07689
bool CMercenarySkillMgr::CreateInstance()
{
	if (m_cpSelf)
		return false;
	m_cpSelf = new CMercenarySkillMgr;
	if (!m_cpSelf)
		return false;
	if (!m_cpSelf->isOK())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

void CMercenarySkillMgr::Destory()
{
	// TODO(npc42): not present in the cut object (never called); the container is destroyed with the object.
}

// OFFSET: 0x0057105A
// FUNCTION: fn_07688
bool CMercenarySkillMgr::Create()
{
	ANAYSISRET ret = this->Anaysis(g_pathData.SetFileName("MercenarySkill.txt"));
	if (ret.Code != ANAYSISRET::CODE_SUCCESS)
	{
		char buffer[260] = "unknown syntex error";
		switch (ret.Code)
		{
		case ANAYSISRET::CODE_ERROR_LEXICALANALYSIS_INITIALIZE:
			_snprintf(buffer, sizeof(buffer), "lexical anaysis initialize error");
			break;
		case ANAYSISRET::CODE_ERROR_GET_TOKEN:
			_snprintf(buffer, sizeof(buffer), "can't get token\n \"%s\"(Line:%d,Col:%d)",
				ret.Token.GetSTRING().c_str(), ret.Token.GetLine(), ret.Token.GetCol());
			break;
		case ANAYSISRET::CODE_ERROR_SYNTAX:
			_snprintf(buffer, sizeof(buffer), "syntax error\n \"%s\"(Line:%d,Col:%d)",
				ret.Token.GetSTRING().c_str(), ret.Token.GetLine(), ret.Token.GetCol());
			break;
		case ANAYSISRET::CODE_ERROR_INVALID_JOBCODE:
			_snprintf(buffer, sizeof(buffer), "invalid job code\n \"%s\"(Line:%d,Col:%d)",
				ret.Token.GetSTRING().c_str(), ret.Token.GetLine(), ret.Token.GetCol());
			break;
		case ANAYSISRET::CODE_ERROR_INVALID_SKID:
			_snprintf(buffer, sizeof(buffer), "invalid skill id found\n \"%s\"(Line:%d,Col:%d)",
				ret.Token.GetSTRING().c_str(), ret.Token.GetLine(), ret.Token.GetCol());
			break;
		case ANAYSISRET::CODE_ERROR_INVALID_LEVEL:
			_snprintf(buffer, sizeof(buffer), "invalid skill level found\n \"%s\"(Line:%d,Col:%d)",
				ret.Token.GetSTRING().c_str(), ret.Token.GetLine(), ret.Token.GetCol());
			break;
		case ANAYSISRET::CODE_ERROR_ADD:
			_snprintf(buffer, sizeof(buffer), "error container add\n \"%s\"(Line:%d,Col:%d)",
				ret.Token.GetSTRING().c_str(), ret.Token.GetLine(), ret.Token.GetCol());
			break;
		default:
			_snprintf(buffer, sizeof(buffer), "unknown error\n \"%s\"(Line:%d,Col:%d)",
				ret.Token.GetSTRING().c_str(), ret.Token.GetLine(), ret.Token.GetCol());
			break;
		}
		MessageBoxA(NULL, buffer, "MercenarySkill.txt", MB_OK);
		return false;
	}
	return true;
}

// OFFSET: 0x00570C23
// FUNCTION: fn_07686
CMercenarySkillMgr::ANAYSISRET CMercenarySkillMgr::Anaysis(const std::string in_strFileName)
{
	CFTLexicalAnaysis lex(in_strFileName);
	if (!lex.isOK())
		return ANAYSISRET(ANAYSISRET::CODE_ERROR_LEXICALANALYSIS_INITIALIZE);

	CFTToken token;
	for (int count = 1; count <= 100; ++count)
	{
		if (!lex.GetToken(token))
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_GET_TOKEN, token);
		if (token.GetType() == CFTToken::EOF_)
			return ANAYSISRET(ANAYSISRET::CODE_SUCCESS, token);
		if (token.GetType() != CFTToken::STRING)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);

		int job = g_monParameter.GetJobID(token.GetSTRING().c_str());
		if (job == -1)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_INVALID_JOBCODE, token);

		ANAYSISRET ret = this->Anaysis_JobBlock(lex, job);
		if (ret.Code != ANAYSISRET::CODE_SUCCESS)
			return ret;
	}
	return ANAYSISRET(ANAYSISRET::CODE_ERROR, token);
}

// OFFSET: 0x00570E11
// FUNCTION: fn_07687
CMercenarySkillMgr::ANAYSISRET CMercenarySkillMgr::Anaysis_JobBlock(CFTLexicalAnaysis& in_Lex, const int in_Job)
{
	CFTToken token;
	if (!in_Lex.GetToken(token))
		return ANAYSISRET(ANAYSISRET::CODE_ERROR_GET_TOKEN, token);
	if (token.GetType() != CFTToken::LEFT_BRACE)
		return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);

	SKILLLIST list;
	for (int count = 1; count <= 100; ++count)
	{
		SKILLINFO entry;
		if (!in_Lex.GetToken(token))
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_GET_TOKEN, token);
		if (token.GetType() == CFTToken::RIGHT_BRACE)
		{
			std::pair<JOBSKILLCONTAINERITOR, bool> res = m_JobSkillContainer.insert(JOBSKILLCONTAINER::value_type(in_Job, list));
			if (!res.second)
				return ANAYSISRET(ANAYSISRET::CODE_ERROR_ADD, token);
			return ANAYSISRET(ANAYSISRET::CODE_SUCCESS, token);
		}
		if (token.GetType() != CFTToken::STRING)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);

		entry.SKID = g_skillTypeInfoMgr.GetSKID(token.GetSTRING().c_str());
		if (entry.SKID == -1)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_INVALID_SKID, token);
		CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo(entry.SKID);
		if (info == NULL)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_INVALID_SKID, token);

		if (!in_Lex.GetToken(token))
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_GET_TOKEN, token);
		if (token.GetType() != CFTToken::COMMA)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);

		if (!in_Lex.GetToken(token))
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_GET_TOKEN, token);
		if (token.GetType() != CFTToken::NUMBER)
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_SYNTAX, token);

		entry.Level = token.GetINT();
		if (entry.Level > info->GetMaxLevel())
			return ANAYSISRET(ANAYSISRET::CODE_ERROR_INVALID_LEVEL, token);

		list.push_back(entry);
	}
	return ANAYSISRET(ANAYSISRET::CODE_ERROR, token);
}

// OFFSET: 0x00570B16
// FUNCTION: fn_07685
void CMercenarySkillMgr::AddSkill(const CNpcMercenary* in_cpMercenary) const
{
	JOBSKILLCONTAINER::const_iterator jobIter = m_JobSkillContainer.find(in_cpMercenary->GetJob());
	if (jobIter == m_JobSkillContainer.end())
		return;

	for (SKILLLIST::const_iterator iter = jobIter->second.begin(); iter != jobIter->second.end(); ++iter)
	{
		CSkillTypeInfo* pInfo = g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)iter->SKID);
		if (pInfo == NULL)
			continue;

		::SKILLINFO data;
		data.SKID = pInfo->GetSKID();
		data.type = 0;
		data.level = (short)iter->Level;
		data.spcost = pInfo->GetSPCost((short)iter->Level);
		data.attackRange = pInfo->GetAttackRange(iter->Level);
		memcpy_s(data.skillName, sizeof(data.skillName), pInfo->GetName(), sizeof(data.skillName));
		data.upgradable = false;
		CCharacterMgr::GetObj()->SendMsg(NULL, (CCharacter*)in_cpMercenary, CM_ADDSKILL, (int)&data, 0, 0, MSGpar::CVar());
	}
}
