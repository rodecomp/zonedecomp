// CMercenarySkillMgr (MercenarySkillMgr.h, base build PDB): the mercenaries' skills per job, read from a script file;
// a singleton. MercenarySkillMgr.cpp is in source (npc42).
#pragma once
#include <map>
#include <string>
#include <vector>
#include "FTToken.h"

class CNpcMercenary;
class CFTLexicalAnaysis;

class CMercenarySkillMgr
{
public:
	class SKILLINFO
	{
	public:
		int SKID;
		int Level;
		SKILLINFO() : SKID(0), Level(0) {}
	};
	typedef std::vector<SKILLINFO> SKILLLIST;
	typedef SKILLLIST::iterator SKILLLISTITOR;
	typedef std::map<int, SKILLLIST> JOBSKILLCONTAINER;
	typedef JOBSKILLCONTAINER::iterator JOBSKILLCONTAINERITOR;

	class ANAYSISRET
	{
	public:
		enum enumCode
		{
			CODE_SUCCESS = 0,
			CODE_ERROR = 1,
			CODE_ERROR_LEXICALANALYSIS_INITIALIZE = 2,
			CODE_ERROR_GET_TOKEN = 3,
			CODE_ERROR_SYNTAX = 4,
			CODE_ERROR_INVALID_JOBCODE = 5,
			CODE_ERROR_INVALID_SKID = 6,
			CODE_ERROR_INVALID_LEVEL = 7,
			CODE_ERROR_ADD = 8,
			CODE_ERROR_UNKNOWN = 9,
		};

		ANAYSISRET(const enumCode in_Code) : Code(in_Code) {}
		// FOLDED: fn_01815
		ANAYSISRET(const enumCode in_Code, CFTToken& in_Token) : Code(in_Code) { Token = in_Token; }

		CFTToken Token;
		enumCode Code;
	};

private:
	static CMercenarySkillMgr* m_cpSelf;
	bool m_bOK;  // +4
	JOBSKILLCONTAINER m_JobSkillContainer;  // +8

	bool Create();
	void Destory();
	ANAYSISRET Anaysis(const std::string in_strFileName);
	ANAYSISRET Anaysis_JobBlock(CFTLexicalAnaysis& in_Lex, const int in_Job);

public:
	bool isOK() const;
	void AddSkill(const CNpcMercenary* in_cpMercenary) const;
	static bool CreateInstance();
	static void DestoryInstance();
	static CMercenarySkillMgr* GetObj() { return m_cpSelf; }

private:
	CMercenarySkillMgr();
	virtual ~CMercenarySkillMgr();
};
