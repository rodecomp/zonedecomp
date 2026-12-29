// CExpParameter: the experience tables (base, job, guild, homunculus), read from the script database's stored
// procedures and from Homun.scp (g_expParameter). Members as the base build's PDB declares them.
#pragma once
#include "AegisBuilds.h"
#include <map>
#include <string>
#include "ODBC.h"
#include "../../common/packet.h"

// the third jobs, JT_RUNE_KNIGHT to JT_MADOGEAR_B
inline bool IsThirdJob(unsigned short job)
{
	return job >= JT_RUNE_KNIGHT && job <= JT_MADOGEAR_B ? true : false;
}

enum { MAX_CHARACTER_LEVEL = AEGIS_LEVEL7(185, 200) };  // 0x68eb24
int GetMaxCharacterLevel(int job);
int GetMaxCharacterLevel();  // 0x68eb24, name ours: of any job

// GetNextJobExp's answer when the job level has reached its limit
const PARAMVALUE MAX_JOB_EXP = 999999999999999999;

class CExpParameter  // no connection of its own (pooled sessions)
{
public:
	CExpParameter();
	virtual ~CExpParameter();

public:
	void Init();
	void GetExpParameter();
	void GetNoviceExpParameter();
	void GetSecondExpParameter();
	void GetFirstJobExpParameter();
	PARAMVALUE GetNextJobExp(short level, short job);
	void GetGuildExpParameter();
	int GetGuildNextExp(short level);
	PARAMVALUE GetNextExp(short in_level, short in_job) const;
	void GetExpParameter2();
	void GetNoviceExpParameter2();
	void GetFirstJobExpParameter2();
	void Get_Ninja_Gunner_JobExpParameter();
	void GetSecondJobExpParameter2();
	void GetExpParameter3();
	void GetThirdJobExpParameter();

private:
	int m_maxLevel;  // +0x4: the highest level in Getexp2 (0x442ed8), name ours
	int m_maxHomunLevel;  // +0x8: Homun.scp's MaxLevel
	std::map<short, PARAMVALUE> m_expValue3;
	std::map<short, PARAMVALUE> m_thirdJobExpValue;

public:
	void InitExpTable_Homun(char* fileName);
	int GetNextExp_Homun(short in_Level, int in_OwnerJob);

private:
	std::map<short, PARAMVALUE> m_expValue;
	std::map<short, PARAMVALUE> m_jobNoviceExpValue;
	std::map<short, PARAMVALUE> m_jobFirstJobExpValue;
	std::map<short, PARAMVALUE> m_jobSecondExpValue;
	std::map<short, int> m_guildexpValue;
	std::map<short, PARAMVALUE> m_expValue2;
	std::map<short, PARAMVALUE> m_jobNoviceExpValue2;
	std::map<short, PARAMVALUE> m_jobFirstJobExpValue2;
	std::map<short, PARAMVALUE> m_job_Ninja_Gunner_ExpValue;
	std::map<short, PARAMVALUE> m_jobSecondExpValue2;
	std::map<short, int> m_expVal_Homun;

private:
	struct JOB_EXP_DATA  // 0x20 bytes with its key, name ours; ASB6's messages call it JobExpData
	{
		JOB_EXP_DATA() : maxLevel(0) {}
		// OFFSET: 0x00445050
		// FUNCTION: fn_02218
		void Insert(const short in_level, const PARAMVALUE in_exp)
		{
			if (maxLevel < in_level)
				maxLevel = in_level;
			exp[in_level] = in_exp;
		}
		int GetSize() const { return exp.size(); }
		int GetMaxJobLevel() const { return maxLevel; }
		// OFFSET: 0x00442D9A
		// FUNCTION: fn_02193
		PARAMVALUE GetNextExp(const short in_level) const  // 0x442d9a, name ours
		{
			std::map<short, PARAMVALUE>::const_iterator iter = exp.find(in_level);
			if (iter != exp.end())
				return iter->second;
			return 0;
		}
		// the levels and what they need must rise
		// OFFSET: 0x00442ACB
		// FUNCTION: fn_02191
		bool CheckIntegrity() const
		{
			PARAMVALUE lastExp = 0;
			__int64 lastLevel = 0;
			for (std::map<short, PARAMVALUE>::const_iterator iter = exp.begin(); iter != exp.end(); ++iter)
			{
				const short level = iter->first;
				const PARAMVALUE need = iter->second;
				if (lastExp > need || lastLevel >= level)
					return false;
				lastExp = need;
				lastLevel = level;
			}
			return true;
		}

		int maxLevel;
		std::map<short, PARAMVALUE> exp;  // by level
	};
	std::map<int, JOB_EXP_DATA> m_jobExpData;  // 0x863334: the job experience by job

	static int GetMaxJobLevel(int job);  // 0x419995
	std::pair<bool, std::string> CheckIntegrity() const;  // 0x4199f0
	std::pair<bool, std::string> LoadJobExp();  // 0x419c6d, name ours

public:
	int GetMaxTribeLevel(int job) const;
	static int GetMaxHomunLevel(int in_OwnerJob);

private:
	std::pair<bool, std::string> GetTribeExp();

	std::map<int, JOB_EXP_DATA> m_tribeExpData;  // ASB7 +0x7c: the base level's experience by job
};

extern CExpParameter g_expParameter;
