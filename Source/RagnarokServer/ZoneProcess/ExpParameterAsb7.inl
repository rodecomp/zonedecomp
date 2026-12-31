// CExpParameter in ASB7 (its file name is ExpParameter_old.cpp): experience counts in 64 bits, a job's own tables come
// first (usp_get_jobexp, and usp_get_TribeExp for the base level), and the levels go to 185. Included by
// ExpParameter.cpp. Target: 0x442aa6-0x445082, 0x68eb2a.
#include "../shared/FuncResult.h"
#include "../shared/ThreadText.h"

// OFFSET: 0x0068EB24
// FUNCTION: fn_16454
int GetMaxCharacterLevel()  // 0x68eb24
{
	return MAX_CHARACTER_LEVEL;
}

// The highest base level by job (0x68f75f). The Dorams' comes from usp_get_TribeExp.
// OFFSET: 0x0068F75F
// FUNCTION: fn_16465
static std::map<int, int> GetMaxCharacterLevelTable()
{
	std::map<int, int> table;
	const int maxExpandedLevel = MAX_CHARACTER_LEVEL;
	for (int job = JT_RUNE_KNIGHT, maxLevel = GetMaxCharacterLevel(); job < JT_MADOGEAR_B + 1; ++job)
		table[job] = maxLevel;
	table[4215] = maxExpandedLevel;
	table[4229] = maxExpandedLevel;
	table[JT_KAGEROU] = maxExpandedLevel;
	table[4223] = maxExpandedLevel;
	table[JT_OBORO] = maxExpandedLevel;
	table[4224] = maxExpandedLevel;
	const int maxSuperNoviceLevel = GetMaxCharacterLevel();
	table[JT_SUPERNOVICE2] = maxSuperNoviceLevel;
	table[JT_SUPERNOVICE2_B] = maxSuperNoviceLevel;
	table[4218] = g_expParameter.GetMaxTribeLevel(4218);
	table[4220] = g_expParameter.GetMaxTribeLevel(4218);  // 4218 both times
	table[4239] = maxExpandedLevel;
	table[4241] = maxExpandedLevel;
	table[4240] = maxExpandedLevel;
	table[4242] = maxExpandedLevel;
	return table;
}

// OFFSET: 0x0068EB2A
// FUNCTION: fn_16455
int GetMaxCharacterLevel(int job)  // 0x68eb2a
{
	static const std::map<int, int> table = GetMaxCharacterLevelTable();
	std::map<int, int>::const_iterator iter = table.find(job);
	if (iter != table.end())
		return iter->second;
	return 99;
}

// The highest job level usp_get_jobexp must hold for a job (0x443959)
// OFFSET: 0x00443959
// FUNCTION: fn_02204
static std::map<int, int> GetMaxJobLevelTable()
{
	std::map<int, int> table;
	table[JT_SUPERNOVICE] = 99;
	table[JT_SUPERNOVICE_B] = 99;
	table[JT_STAR] = 50;
	table[4226] = 50;
	table[JT_KAGEROU] = 60;
	table[4223] = 60;
	table[JT_OBORO] = 60;
	table[4224] = 60;
	table[4215] = 60;
	table[4229] = 60;
	table[JT_SUPERNOVICE2] = 50;
	table[JT_SUPERNOVICE2_B] = 50;
	table[4218] = 50;
	table[4220] = 50;
	table[4239] = 60;
	table[4241] = 60;
	table[4240] = 60;
	table[4242] = 60;
	return table;
}

// OFFSET: 0x004438C1
// FUNCTION: fn_02203
int CExpParameter::GetMaxJobLevel(int job)  // 0x4438c1; 0 for any other job
{
	static const std::map<int, int> table = GetMaxJobLevelTable();
	std::map<int, int>::const_iterator iter = table.find(job);
	if (table.end() != iter)
		return iter->second;
	return 0;
}

// 0x443b8a, name ours
// OFFSET: 0x00443B8A
// FUNCTION: fn_02205
int CExpParameter::GetMaxTribeLevel(int job) const
{
	std::map<int, JOB_EXP_DATA>::const_iterator iter = m_tribeExpData.find(job);
	if (iter != m_tribeExpData.end())
		return iter->second.maxLevel;
	return 0;
}

// usp_get_TribeExp (0x4448ad): the base level's experience by job
// OFFSET: 0x004448AD
// FUNCTION: fn_02214
std::pair<bool, std::string> CExpParameter::GetTribeExp()
{
	NODBCSessionHandler handler(DBNAME::script);
	SQLRETURN ret = handler.ExecDirect("usp_get_TribeExp");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\expparameter_old.cpp", 2200, NULL);
			handler.Disconnect();
		}
		return std::make_pair(false, "usp_get_TribeExp - Failed");
	}

	short level = 0;
	PARAMVALUE exp = 0;
	char jobName[100] = { 0 };
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbStr = SQL_NTS;
	handler.BindCol(1, SQL_C_CHAR, jobName, sizeof(jobName), &cbStr);
	handler.BindCol(2, SQL_C_SSHORT, &level, 0, &cbInt);
	handler.BindCol(3, SQL_C_SBIGINT, &exp, 0, &cbInt);
	for (ret = handler.Fetch(); SQL_NO_DATA != ret; ret = handler.Fetch())
	{
		if (SQL_SUCCESS == ret || SQL_SUCCESS_WITH_INFO == ret)
		{
			const int job = g_monParameter.GetJobID(jobName);
			if (job < 0)
				return std::make_pair(false, std::string("Failed\n") + std::string("usp_get_TribeExp - unknown job name found!"));
			m_tribeExpData[job].Insert(level, exp);
		}
		else
		{
			NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\expparameter_old.cpp", 2253, "%s", handler.GetErrorString().c_str());
			handler.Disconnect();
			return std::make_pair(false, "usp_get_TribeExp - Failed");
		}
	}
	return std::pair<bool, std::string>(true, "");
}

// 0x443e19
// OFFSET: 0x00443E19
// FUNCTION: fn_02208
PARAMVALUE CExpParameter::GetNextJobExp(short level, short job)
{
	std::map<int, JOB_EXP_DATA>::const_iterator dataIter = m_jobExpData.find(job);
	if (dataIter != m_jobExpData.end())
	{
		if (level >= dataIter->second.maxLevel)
			return MAX_JOB_EXP;
		return dataIter->second.GetNextExp(level + 1);
	}

	std::map<short, PARAMVALUE>::iterator iter;
	int nextLevel;
	switch (job)
	{
	case JT_NOVICE:
	case JT_NOVICE_B:
		if (level >= 10)
			return MAX_JOB_EXP;
		iter = m_jobNoviceExpValue.find(level + 1);
		if (iter != m_jobNoviceExpValue.end())
			return iter->second;
		return 0;
	case JT_SWORDMAN:
	case JT_MAGICIAN:
	case JT_ARCHER:
	case JT_ACOLYTE:
	case JT_MERCHANT:
	case JT_THIEF:
	case JT_SWORDMAN_B:
	case JT_MAGICIAN_B:
	case JT_ARCHER_B:
	case JT_ACOLYTE_B:
	case JT_MERCHANT_B:
	case JT_THIEF_B:
	case JT_TAEKWON:
	case 4225:
		if (level >= 50)
			return MAX_JOB_EXP;
		iter = m_jobFirstJobExpValue.find(level + 1);
		if (iter != m_jobFirstJobExpValue.end())
			return iter->second;
		return 0;
	case JT_SUPERNOVICE:
	case JT_SUPERNOVICE_B:
		if (level >= 99)
			return MAX_JOB_EXP;
		iter = m_jobFirstJobExpValue.find(level + 1);
		if (iter != m_jobFirstJobExpValue.end())
			return iter->second;
		if (level < 50)
			return 0;
		iter = m_jobFirstJobExpValue.find(49);
		if (iter != m_jobFirstJobExpValue.end())
			return level * 10000 + iter->second;
		return 0;
	case JT_STAR:
	case 4226:
		if (level >= 50)
			return MAX_JOB_EXP;
		nextLevel = level + 1;
		if (nextLevel < 20)
		{
			iter = m_jobSecondExpValue.find(20);
			if (iter != m_jobSecondExpValue.end())
				return iter->second;
			return 0;
		}
		iter = m_jobSecondExpValue.find(nextLevel);
		if (iter != m_jobSecondExpValue.end())
			return iter->second * 2;
		return 0;
	case JT_GUNSLINGER:
	case JT_NINJA:
	case 4222:
	case 4228:
		if (level >= 70)
			return MAX_JOB_EXP;
		iter = m_job_Ninja_Gunner_ExpValue.find(level + 1);
		if (iter != m_job_Ninja_Gunner_ExpValue.end())
			return iter->second;
		return 0;
	case JT_NOVICE_H:
		if (level >= 10)
			return MAX_JOB_EXP;
		iter = m_jobNoviceExpValue2.find(level + 1);
		if (iter != m_jobNoviceExpValue2.end())
			return iter->second;
		return 0;
	case JT_SWORDMAN_H:
	case JT_MAGICIAN_H:
	case JT_ARCHER_H:
	case JT_ACOLYTE_H:
	case JT_MERCHANT_H:
	case JT_THIEF_H:
		if (level >= 50)
			return MAX_JOB_EXP;
		iter = m_jobFirstJobExpValue2.find(level + 1);
		if (iter != m_jobFirstJobExpValue2.end())
			return iter->second;
		return 0;
	case JT_KNIGHT_H:
	case JT_PRIEST_H:
	case JT_WIZARD_H:
	case JT_BLACKSMITH_H:
	case JT_HUNTER_H:
	case JT_ASSASSIN_H:
	case JT_CRUSADER_H:
	case JT_MONK_H:
	case JT_SAGE_H:
	case JT_ROGUE_H:
	case JT_ALCHEMIST_H:
	case JT_BARD_H:
	case JT_DANCER_H:
		if (level >= 70)
			return MAX_JOB_EXP;
		iter = m_jobSecondExpValue2.find(level + 1);
		if (iter != m_jobSecondExpValue2.end())
			return iter->second;
		return 0;
	}

	nextLevel = level + 1;
	if (IsThirdJob(job))
	{
		iter = m_thirdJobExpValue.find(nextLevel);
		if (iter != m_thirdJobExpValue.end())
			return iter->second;
	}
	iter = m_jobSecondExpValue.find(nextLevel);
	if (iter != m_jobSecondExpValue.end())
		return iter->second;
	return MAX_JOB_EXP;
}

// 0x443bbc
// OFFSET: 0x00443BBC
// FUNCTION: fn_02206
PARAMVALUE CExpParameter::GetNextExp(short in_level, short in_job) const
{
	std::map<int, JOB_EXP_DATA>::const_iterator dataIter = m_tribeExpData.find(in_job);
	if (dataIter != m_tribeExpData.end())
	{
		if (in_level >= dataIter->second.maxLevel)
			return 999999999;
		return dataIter->second.GetNextExp(in_level + 1);
	}
	if (in_level >= GetMaxCharacterLevel(in_job))
		return 99999999;

	const int nextLevel = in_level + 1;
	if (IsThirdJob(in_job))
	{
		std::map<short, PARAMVALUE>::const_iterator iter = m_expValue3.find(nextLevel);
		return iter != m_expValue3.end() ? iter->second : 0;
	}
	switch (in_job)
	{
	case JT_SUPERNOVICE2:
	case JT_SUPERNOVICE2_B:
	{
		std::map<short, PARAMVALUE>::const_iterator iter = m_expValue3.find(nextLevel);
		return iter != m_expValue3.end() ? iter->second : 0;
	}
	case JT_KAGEROU:
	case JT_OBORO:
	case 4223:
	case 4224:
	{
		std::map<short, PARAMVALUE>::const_iterator iter = m_expValue3.find(nextLevel);
		return iter != m_expValue3.end() ? iter->second : 0;
	}
	case 4215:
	case 4229:
	{
		std::map<short, PARAMVALUE>::const_iterator iter = m_expValue3.find(nextLevel);
		return iter != m_expValue3.end() ? iter->second : 0;
	}
	}
	if (in_job >= JT_NOVICE_H && in_job <= JT_DANCER_H)
	{
		std::map<short, PARAMVALUE>::const_iterator iter = m_expValue2.find(nextLevel);
		return iter != m_expValue2.end() ? iter->second : 0;
	}
	std::map<short, PARAMVALUE>::const_iterator iter = m_expValue.find(nextLevel);
	return iter != m_expValue.end() ? iter->second : 0;
}

// The highest homunculus level by the owner's job (0x4438a4, name ours)
// OFFSET: 0x004438A4
// FUNCTION: fn_02202
int CExpParameter::GetMaxHomunLevel(int in_OwnerJob)
{
	return IsThirdJob(in_OwnerJob) ? g_expParameter.m_maxHomunLevel : 99;
}


// OFFSET: 0x00442B58
// FUNCTION: fn_02192
std::pair<bool, std::string> CExpParameter::CheckIntegrity() const
{
	for (std::map<int, JOB_EXP_DATA>::const_iterator iter = m_jobExpData.begin(); iter != m_jobExpData.end(); ++iter)
	{
		const int job = iter->first;
		const JOB_EXP_DATA& data = iter->second;
		if (data.GetSize() < GetMaxJobLevel(job))
			return std::make_pair(false, ThreadText(
				"%s\n\nCExpParameter::CheckIntegrity()\n[JobExpData.GetSize() < GetMaxJobLevel( JobID )]\nJob ID(%d) : (%d)/(%d)",
				SourceLineText("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\expparameter_old.cpp", 0x77b), job, GetMaxJobLevel(job), data.GetSize()));
		if (data.GetMaxJobLevel() < GetMaxJobLevel(job))
			return std::make_pair(false, ThreadText(
				"%s\n\nCExpParameter::CheckIntegrity()\n[JobExpData.GetMaxJobLevel() < GetMaxJobLevel( JobID )]\nJob ID(%d) : (%d)/(%d)",
				SourceLineText("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\expparameter_old.cpp", 0x78a), job, GetMaxJobLevel(job), data.GetMaxJobLevel()));
		if (!data.CheckIntegrity())
		{
			char text[256] = { 0 };
			sprintf_s(text, sizeof(text), "CExpParameter::CheckIntegrity() Job ID(%d) -> JobExpData.CheckIntegrity() Failed!!!",
				GetMaxJobLevel(job));  // the level, not the job: Gravity's
			return std::make_pair(false, std::string(text));
		}
	}
	return std::make_pair(true, std::string("ok"));
}

// The loaders (0x442dc9-0x4448ad), but for the guild's and Getexp3's, which are ASB6's: ExpParameterAsb6.inc
// OFFSET: 0x00443057
// FUNCTION: fn_02196
void CExpParameter::GetExpParameter()
{
	NODBCSessionHandler handler(DBNAME::script);
	SQLRETURN ret = handler.ExecDirect("{call Getexp}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\expparameter_old.cpp", 137, NULL);
			handler.Disconnect();
		}
		return;
	}

	SQLINTEGER cbInt = 0;
	short level = 0;
	PARAMVALUE exp = 0;
	handler.BindCol(1, SQL_C_SSHORT, &level, 0, &cbInt);
	handler.BindCol(2, SQL_C_SBIGINT, &exp, 0, &cbInt);
	for (ret = handler.Fetch(); ret != SQL_NO_DATA; ret = handler.Fetch())
	{
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			if (SQL_NO_DATA != ret)
			{
				NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\expparameter_old.cpp", 163, "%s", handler.GetErrorString().c_str());
				handler.Disconnect();
			}
			return;
		}
		m_expValue[level] = exp;
	}
}

// OFFSET: 0x004442F9
// FUNCTION: fn_02210
void CExpParameter::GetNoviceExpParameter()
{
	NODBCSessionHandler handler(DBNAME::script);
	SQLRETURN ret = handler.ExecDirect("{call GetNoviceJobExp}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\expparameter_old.cpp", 217, NULL);
			handler.Disconnect();
		}
		return;
	}

	short level = 0;
	SQLINTEGER cbInt = 0;
	PARAMVALUE exp = 0;
	handler.BindCol(1, SQL_C_SSHORT, &level, 0, &cbInt);
	handler.BindCol(2, SQL_C_SBIGINT, &exp, 0, &cbInt);
	for (ret = handler.Fetch(); ret != SQL_NO_DATA; ret = handler.Fetch())
	{
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			if (SQL_NO_DATA != ret)
			{
				NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\expparameter_old.cpp", 244, "%s", handler.GetErrorString().c_str());
				handler.Disconnect();
			}
			return;
		}
		m_jobNoviceExpValue[level] = exp;
	}
}

// OFFSET: 0x00443331
// FUNCTION: fn_02198
void CExpParameter::GetFirstJobExpParameter()
{
	NODBCSessionHandler handler(DBNAME::script);
	SQLRETURN ret = handler.ExecDirect("{call GetFirstJobExp}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\expparameter_old.cpp", 299, NULL);
			handler.Disconnect();
		}
		return;
	}

	short level = 0;
	SQLINTEGER cbInt = 0;
	PARAMVALUE exp = 0;
	handler.BindCol(1, SQL_C_SSHORT, &level, 0, &cbInt);
	handler.BindCol(2, SQL_C_SBIGINT, &exp, 0, &cbInt);
	for (ret = handler.Fetch(); ret != SQL_NO_DATA; ret = handler.Fetch())
	{
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			if (SQL_NO_DATA != ret)
			{
				NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\expparameter_old.cpp", 326, "%s", handler.GetErrorString().c_str());
				handler.Disconnect();
			}
			return;
		}
		m_jobFirstJobExpValue[level] = exp;
	}
}

// OFFSET: 0x00444466
// FUNCTION: fn_02211
void CExpParameter::GetSecondExpParameter()
{
	NODBCSessionHandler handler(DBNAME::script);
	SQLRETURN ret = handler.ExecDirect("{call GetSecondJobExp}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\expparameter_old.cpp", 382, NULL);
			handler.Disconnect();
		}
		return;
	}

	short level = 0;
	SQLINTEGER cbInt = 0;
	PARAMVALUE exp = 0;
	handler.BindCol(1, SQL_C_SSHORT, &level, 0, &cbInt);
	handler.BindCol(2, SQL_C_SBIGINT, &exp, 0, &cbInt);
	for (ret = handler.Fetch(); ret != SQL_NO_DATA; ret = handler.Fetch())
	{
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			if (SQL_NO_DATA != ret)
			{
				NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\expparameter_old.cpp", 409, "%s", handler.GetErrorString().c_str());
				handler.Disconnect();
			}
			return;
		}
		m_jobSecondExpValue[level] = exp;
	}
}

// OFFSET: 0x00442DC9
// FUNCTION: fn_02194
void CExpParameter::GetExpParameter2()
{
	NODBCSessionHandler handler(DBNAME::script);
	SQLRETURN ret = handler.ExecDirect("{call Getexp2}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\expparameter_old.cpp", 1053, NULL);
			handler.Disconnect();
		}
		return;
	}

	short level = 0;
	SQLINTEGER cbInt = 0;
	PARAMVALUE exp = 0;
	handler.BindCol(1, SQL_C_SSHORT, &level, 0, &cbInt);
	handler.BindCol(2, SQL_C_SBIGINT, &exp, 0, &cbInt);
	int maxLevel = 0;
	for (ret = handler.Fetch(); ret != SQL_NO_DATA; ret = handler.Fetch())
	{
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			if (SQL_NO_DATA != ret)
			{
				NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\expparameter_old.cpp", 1082, "%s", handler.GetErrorString().c_str());
				handler.Disconnect();
			}
			return;
		}
		m_expValue2[level] = exp;
		if (maxLevel < level)
			maxLevel = level;
	}
	m_maxLevel = maxLevel;
}

// OFFSET: 0x0044418C
// FUNCTION: fn_02209
void CExpParameter::GetNoviceExpParameter2()
{
	NODBCSessionHandler handler(DBNAME::script);
	SQLRETURN ret = handler.ExecDirect("{call GetNoviceJobExp2}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\expparameter_old.cpp", 1139, NULL);
			handler.Disconnect();
		}
		return;
	}

	short level = 0;
	SQLINTEGER cbInt = 0;
	PARAMVALUE exp = 0;
	handler.BindCol(1, SQL_C_SSHORT, &level, 0, &cbInt);
	handler.BindCol(2, SQL_C_SBIGINT, &exp, 0, &cbInt);
	for (ret = handler.Fetch(); ret != SQL_NO_DATA; ret = handler.Fetch())
	{
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			if (SQL_NO_DATA != ret)
			{
				NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\expparameter_old.cpp", 1166, "%s", handler.GetErrorString().c_str());
				handler.Disconnect();
			}
			return;
		}
		m_jobNoviceExpValue2[level] = exp;
	}
}

// OFFSET: 0x004431C4
// FUNCTION: fn_02197
void CExpParameter::GetFirstJobExpParameter2()
{
	NODBCSessionHandler handler(DBNAME::script);
	SQLRETURN ret = handler.ExecDirect("{call GetFirstJobExp2}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\expparameter_old.cpp", 1220, NULL);
			handler.Disconnect();
		}
		return;
	}

	short level = 0;
	SQLINTEGER cbInt = 0;
	PARAMVALUE exp = 0;
	handler.BindCol(1, SQL_C_SSHORT, &level, 0, &cbInt);
	handler.BindCol(2, SQL_C_SBIGINT, &exp, 0, &cbInt);
	for (ret = handler.Fetch(); ret != SQL_NO_DATA; ret = handler.Fetch())
	{
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			if (SQL_NO_DATA != ret)
			{
				NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\expparameter_old.cpp", 1246, "%s", handler.GetErrorString().c_str());
				handler.Disconnect();
			}
			return;
		}
		m_jobFirstJobExpValue2[level] = exp;
	}
}

// OFFSET: 0x00444BE6
// FUNCTION: fn_02215
void CExpParameter::Get_Ninja_Gunner_JobExpParameter()
{
	NODBCSessionHandler handler(DBNAME::script);
	SQLRETURN ret = handler.ExecDirect("{call GetFirstJobExp3}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\expparameter_old.cpp", 1299, NULL);
			handler.Disconnect();
		}
		return;
	}

	short level = 0;
	SQLINTEGER cbInt = 0;
	PARAMVALUE exp = 0;
	handler.BindCol(1, SQL_C_SSHORT, &level, 0, &cbInt);
	handler.BindCol(2, SQL_C_SBIGINT, &exp, 0, &cbInt);
	for (ret = handler.Fetch(); ret != SQL_NO_DATA; ret = handler.Fetch())
	{
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			if (SQL_NO_DATA != ret)
			{
				NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\expparameter_old.cpp", 1325, "%s", handler.GetErrorString().c_str());
				handler.Disconnect();
			}
			return;
		}
		m_job_Ninja_Gunner_ExpValue[level] = exp;
	}
}

// OFFSET: 0x004445D3
// FUNCTION: fn_02212
void CExpParameter::GetSecondJobExpParameter2()
{
	NODBCSessionHandler handler(DBNAME::script);
	SQLRETURN ret = handler.ExecDirect("{call GetSecondJobExp2}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\expparameter_old.cpp", 1379, NULL);
			handler.Disconnect();
		}
		return;
	}

	short level = 0;
	SQLINTEGER cbInt = 0;
	PARAMVALUE exp = 0;
	handler.BindCol(1, SQL_C_SSHORT, &level, 0, &cbInt);
	handler.BindCol(2, SQL_C_SBIGINT, &exp, 0, &cbInt);
	for (ret = handler.Fetch(); ret != SQL_NO_DATA; ret = handler.Fetch())
	{
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			if (SQL_NO_DATA != ret)
			{
				NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\expparameter_old.cpp", 1405, "%s", handler.GetErrorString().c_str());
				handler.Disconnect();
			}
			return;
		}
		m_jobSecondExpValue2[level] = exp;
	}
}

// OFFSET: 0x00444740
// FUNCTION: fn_02213
void CExpParameter::GetThirdJobExpParameter()
{
	NODBCSessionHandler handler(DBNAME::script);
	SQLRETURN ret = handler.ExecDirect("{call GetThirdJobExp}");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\expparameter_old.cpp", 1737, NULL);
			handler.Disconnect();
		}
		return;
	}

	short level = 0;
	SQLINTEGER cbInt = 0;
	PARAMVALUE exp = 0;
	handler.BindCol(1, SQL_C_SSHORT, &level, 0, &cbInt);
	handler.BindCol(2, SQL_C_SBIGINT, &exp, 0, &cbInt);
	for (ret = handler.Fetch(); ret != SQL_NO_DATA; ret = handler.Fetch())
	{
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			if (SQL_NO_DATA != ret)
			{
				NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\expparameter_old.cpp", 1764, "%s", handler.GetErrorString().c_str());
				handler.Disconnect();
			}
			return;
		}
		m_thirdJobExpValue[level] = exp;
	}
}

// OFFSET: 0x004435EF
// FUNCTION: fn_02201
std::pair<bool, std::string> CExpParameter::LoadJobExp()
{
	NODBCSessionHandler handler(DBNAME::script);
	SQLRETURN ret = handler.ExecDirect("usp_get_jobexp");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\expparameter_old.cpp", 2066, NULL);
			handler.Disconnect();
		}
		return std::make_pair(false, "usp_get_jobexp - Failed");
	}

	short level = 0;
	PARAMVALUE exp = 0;
	char jobName[100] = { 0 };
	SQLINTEGER cbInt = 0;
	SQLINTEGER cbStr = SQL_NTS;
	handler.BindCol(1, SQL_C_CHAR, jobName, sizeof(jobName), &cbStr);
	handler.BindCol(2, SQL_C_SSHORT, &level, 0, &cbInt);
	handler.BindCol(3, SQL_C_SBIGINT, &exp, 0, &cbInt);
	for (ret = handler.Fetch(); SQL_NO_DATA != ret; ret = handler.Fetch())
	{
		if (SQL_SUCCESS == ret || SQL_SUCCESS_WITH_INFO == ret)
		{
			const int job = g_monParameter.GetJobID(jobName);
			if (job < 0)
				return std::make_pair(false,
					ThreadText("Failed \n usp_get_jobexp - unknown job name found! \n %s", jobName));
			m_jobExpData[job].Insert(level, exp);
		}
		else
		{
			NCriticalErrorLog::GetObj()->WriteFmtAlways("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\expparameter_old.cpp", 2120, "%s", handler.GetErrorString().c_str());
			handler.Disconnect();
			return std::make_pair(false, "usp_get_jobexp - Failed");
		}
	}
	return this->CheckIntegrity();
}
