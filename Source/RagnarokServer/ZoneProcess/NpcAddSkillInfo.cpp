// CNPCAddSkillInfo: the mobskill file's lines are `monster state skill level rate castTime delay [NO_DISPEL] [fsm-state]
// [SEND_EMOTICON n | SEND_CHAT n] condition value`; sscanf fills thirteen words and a line needs seven of them. The
// keyword table (FSM states, IF_ conditions, BODY_ and HEALTH_ states) is built at every Load.
#include "AegisBuilds.h"
#include "NpcAddSkillInfo.h"
#include "FSMMgr.h"
#include "MonParameterMgr.h"
#include "SkillTypeInfoMgr.h"
#include "EStateTypeInfoMgr.h"
#include "Path.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#include <windows.h>

extern CPathData g_pathData;

// g_npcAddSkillInfo: ZoneProcess2nd.cpp (its dynamic initializer is there in the base build)

#include "AegisChanges.h"

// OFFSET: 0x0044FA8F
// FUNCTION: fn_02552
CNPCAddSkillInfo::~CNPCAddSkillInfo()
{
	Free();
}

// OFFSET: 0x0044FB8C
// FUNCTION: fn_02555
void CNPCAddSkillInfo::Free()
{
	for (std::map<unsigned long, std::map<unsigned long, std::vector<NPCSKILLINFO*>*> >::iterator iter = m_mapSkill.begin();
		iter != m_mapSkill.end(); ++iter)
	{
		// 0x44fba7: the lists and their entries go too
		for (std::map<unsigned long, std::vector<NPCSKILLINFO*>*>::iterator skills = iter->second.begin();
			skills != iter->second.end(); ++skills)
		{
			if (skills->second == NULL)
				continue;
			for (std::vector<NPCSKILLINFO*>::iterator info = skills->second->begin(); info != skills->second->end(); ++info)
			{
				delete *info;
				*info = NULL;
			}
			skills->second->clear();
			delete skills->second;
			skills->second = NULL;
		}
		iter->second.clear();
	}
	m_mapSkill.clear();
}

// OFFSET: 0x0045070D
// FUNCTION: fn_02559
std::vector<NPCSKILLINFO*>* CNPCAddSkillInfo::InsertNewSkill(int job, int state)
{
	std::vector<NPCSKILLINFO*>* list = new std::vector<NPCSKILLINFO*>();
	std::map<unsigned long, std::map<unsigned long, std::vector<NPCSKILLINFO*>*> >::iterator iter = m_mapSkill.find(job);
	if (iter == m_mapSkill.end())
	{
		std::map<unsigned long, std::vector<NPCSKILLINFO*>*> states;
		states.insert(std::make_pair(state, list));
		m_mapSkill.insert(std::make_pair(job, states));
		return list;
	}

	std::map<unsigned long, std::vector<NPCSKILLINFO*>*>::iterator found = iter->second.find(state);
	if (found == iter->second.end())
	{
		iter->second.insert(std::make_pair(state, list));
		return list;
	}
	delete list;
	return found->second;
}

int CNPCAddSkillInfo::SetSkillInfo(NPCSKILLINFO* info, char** const words)
{
	info->fsm = -1;
	info->emoticon = -1;
	info->chat = -1;

	int index = 0;
	if (strcmp(words[0], "NO_DISPEL") == 0)
	{
		info->noDispel = 1;
		index = 1;
	}
	else
		info->noDispel = 0;

	unsigned long fsm = g_fsmMgr.GetKeyWord(words[index]);
	if (fsm != -1)
	{
		info->fsm = fsm;
		++index;
	}

	if (strcmp(words[index], "SEND_EMOTICON") == 0)
	{
		info->emoticon = atoi(words[index + 1]);
		index += 2;
	}
	else if (strcmp(words[index], "SEND_CHAT") == 0)
	{
		info->chat = atoi(words[index + 1]);
		index += 2;
	}

	char** word = &words[index];
	info->condition = GetKeyWord(*word);
	if (info->condition == -1)
	{
		if (**word != '\0')
			return 0;
		info->conditionValue = 0;
		return 1;
	}

	if (info->condition == 0 || info->condition == 6 || info->condition == 3 || info->condition == 9 ||
		info->condition == 2 || info->condition == 14)
		info->conditionValue = atoi(words[index + 1]);
	else if (info->condition == 7)
		info->conditionValue = g_skillTypeInfoMgr.GetSKID(words[index + 1]);
	// 0x450e0f: a number for these, a job's name for IF_JOBCHECK, a state's for IF_EFSTCHECK
	else if (info->condition == 16 || info->condition == 17 || info->condition == 18 || info->condition == 21)
		info->conditionValue = atoi(words[index + 1]);
	else if (info->condition == 19)
		info->conditionValue = g_monParameter.GetJobID(std::string(words[index + 1]));
	else if (info->condition == 20)
		info->conditionValue = EStateTypeInfoMgr::GetObj()->GetEStateID(words[index + 1]);
	else
		info->conditionValue = GetKeyWord(words[index + 1]);
	return 1;
}

// OFFSET: 0x00450AC5
// FUNCTION: fn_02561
int CNPCAddSkillInfo::LoadEntry(char* const monster, char* const state, char* const skill, int level, int rate,
	int castTime, unsigned long delay, char* const word1, char* const word2, char* const word3, char* const word4,
	char* const word5, char* const word6)
{
	const int job = g_monParameter.GetJobID(std::string(monster));
	if (job == -1)
		return 0;

	const unsigned long stateKeyword = GetKeyWord(state);
	const int SKID = g_skillTypeInfoMgr.GetSKID(skill);
	if (stateKeyword == -1 || SKID == 0)
		return 0;

	std::vector<NPCSKILLINFO*>* list = InsertNewSkill(job, stateKeyword);
	if (list == NULL)
		return 0;

	NPCSKILLINFO* info = new (std::nothrow) NPCSKILLINFO;
	if (info == NULL)
		return 0;
	info->state = stateKeyword;
	info->SKID = SKID;
	info->level = level;
	info->rate = rate;
	info->castTime = castTime;
	info->delay = delay;
	char* words[6];
	words[0] = word1;
	words[1] = word2;
	words[2] = word3;
	words[3] = word4;
	words[4] = word5;
	words[5] = word6;
	if (SetSkillInfo(info, words))
	{
		list->emplace_back(info);
		return 1;
	}
	delete info;
	return 0;
}

// OFFSET: 0x00450865
// FUNCTION: fn_02560
int CNPCAddSkillInfo::Load(const char* fileName)
{
	FILE* file = fopen(fileName, "rt");
	if (file == NULL)
		return 0;

	InitKeyword();

	char line[1024];
	char monster[256];
	char state[256];
	char skill[256];
	char word1[256];
	char word2[256];
	char word3[256];
	char word4[256];
	char word5[256];
	char word6[256];
	int level;
	int rate;
	int castTime;
	long delay;
	while (fgets(line, 1024, file) != NULL)
	{
		if (lstrlenA(line) < 3)
			continue;
		if (line[0] == '/' && line[1] == '/')
			continue;
		if (strstr(line, "/*") != NULL)
		{
			while (!feof(file))
			{
				if (strstr(line, "*/") != NULL)
					break;
				fgets(line, 1024, file);
			}
			continue;
		}
		if (strstr(line, "*/") != NULL)
			return 0;

		strcpy(word1, "");
		strcpy(word2, "");
		strcpy(word3, "");
		strcpy(word4, "");
		strcpy(word5, "");
		strcpy(word6, "");
		const int count = sscanf(line, "%s %s %s %d %d %d %ld %s %s %s %s %s %s", monster, state, skill, &level, &rate,
			&castTime, &delay, word1, word2, word3, word4, word5, word6);
		if (count <= 0 || count < 7)
			continue;
		LoadEntry(monster, state, skill, level, rate, castTime, delay, word1, word2, word3, word4, word5, word6);
	}
	fclose(file);
	LoadNPCChat();
	return 1;
}

// OFFSET: 0x0044FB34
// FUNCTION: fn_02554
std::vector<NPCSKILLINFO*>* CNPCAddSkillInfo::Find(int job, int state)
{
	std::map<unsigned long, std::map<unsigned long, std::vector<NPCSKILLINFO*>*> >::iterator iter = m_mapSkill.find(job);
	if (iter != m_mapSkill.end())
	{
		std::map<unsigned long, std::vector<NPCSKILLINFO*>*>::iterator found = iter->second.find(state);
		if (found != iter->second.end())
			return found->second;
	}
	return NULL;
}

// OFFSET: 0x0044FCC9
// FUNCTION: fn_02558
void CNPCAddSkillInfo::InitKeyword()
{
	m_mapKeyword["IDLE_ST"] = 0;
	m_mapKeyword["RMOVE_ST"] = 1;
	m_mapKeyword["FOLLOW_ST"] = 2;
	m_mapKeyword["ANGRY_ST"] = 3;
	m_mapKeyword["RUSH_ST"] = 4;
	m_mapKeyword["BERSERK_ST"] = 7;
	m_mapKeyword["FIGHT_ST"] = 8;
	m_mapKeyword["MOVEENEMY_ST"] = 9;
	m_mapKeyword["MOVEHELP_ST"] = 10;
	m_mapKeyword["SEARCH_ST"] = 6;
	m_mapKeyword["FOLLOW_SEARCH_ST"] = 5;
	m_mapKeyword["DEAD_ST"] = 11;
	m_mapKeyword["MOVEITEM_ST"] = 12;
	m_mapKeyword["ABNORMAL_ST"] = 13;
	m_mapKeyword["IF_HP"] = 0;
	m_mapKeyword["IF_CONDITION"] = 1;
	m_mapKeyword["IF_SLAVENUM"] = 2;
	m_mapKeyword["IF_MAGICLOCKED"] = 3;
	m_mapKeyword["IF_RANGEATTACKED"] = 4;
	m_mapKeyword["IF_COMRADECONDITION"] = 5;
	m_mapKeyword["IF_ENEMYCOUNT"] = 6;
	m_mapKeyword["IF_SKILLUSE"] = 7;
	m_mapKeyword["IF_HIDING"] = 8;
	m_mapKeyword["IF_COMRADEHP"] = 9;
	m_mapKeyword["IF_RUDEATTACK"] = 10;
	m_mapKeyword["IF_ALCHEMIST"] = 11;
	m_mapKeyword["IF_TRICKCASTING"] = 12;
	m_mapKeyword["IF_MASTERATTACKED"] = 13;
	m_mapKeyword["IF_MASTERHP"] = 14;
	m_mapKeyword["IF_ENEMYFIND"] = 15;
	m_mapKeyword["IF_PATROLTIME"] = 16;  // CNPCSkill::IsCondition has no case for it: always true
	m_mapKeyword["IF_MONSTERCOUNT"] = 17;  // 0x44fcc9
	m_mapKeyword["IF_GROUNDATTACKCHECK"] = 18;
	m_mapKeyword["IF_JOBCHECK"] = 19;
	m_mapKeyword["IF_EFSTCHECK"] = 20;
	m_mapKeyword["IF_HEAVYDAMAGE"] = 21;
	m_mapKeyword["BODY_STONECURSE"] = 1;
	m_mapKeyword["BODY_FREEZING"] = 2;
	m_mapKeyword["BODY_STUN"] = 3;
	m_mapKeyword["BODY_SLEEP"] = 4;
	m_mapKeyword["BODY_UNDEAD"] = 5;
	m_mapKeyword["HEALTH_POISON"] = 6;
	m_mapKeyword["HEALTH_CURSE"] = 7;
	m_mapKeyword["HEALTH_SILENCE"] = 8;
	m_mapKeyword["HEALTH_CONFUSION"] = 9;
	m_mapKeyword["HEALTH_BLIND"] = 10;
	m_mapKeyword["BODY_ALL"] = 11;
}

// OFFSET: 0x0044FC31
// FUNCTION: fn_02556
unsigned long CNPCAddSkillInfo::GetKeyWord(const char* word) const
{
	std::map<std::string, unsigned long>::const_iterator iter;
	iter = m_mapKeyword.find(word);
	unsigned long result = -1;
	if (iter != m_mapKeyword.end())
		result = iter->second;
	return result;
}

// OFFSET: 0x0044FC81
// FUNCTION: fn_02557
const char* CNPCAddSkillInfo::GetNPCChat(int chat, unsigned long& out_flag)
{
	out_flag = 0;
	std::map<unsigned long, NPC_CHAT_INFO>::iterator iter = m_mapChat.find(chat);
	if (iter == m_mapChat.end())
		return NULL;
	NPC_CHAT_INFO* info = &iter->second;
	if (info == NULL)
		return NULL;
	out_flag = info->flag;
	return info->text;
}

// OFFSET: 0x00450BDF
// FUNCTION: fn_02562
bool CNPCAddSkillInfo::LoadNPCChat()
{
	FILE* file = fopen(g_pathData.SetFileName("Mobchat.txt"), "r");
	if (file == NULL)
		return false;

	char line[1024] = { 0 };
	while (!feof(file))
	{
		if (fgets(line, 1024, file) == NULL)
			break;

		NPC_CHAT_INFO chat;
		char* token = strtok(line, " \t\n");
		if (token != NULL && strstr(token, "//") == NULL)
		{
			const int key = atoi(token);
			token = strtok(NULL, " \t\n");
			if (token != NULL)
			{
				sscanf(token, "%x", &chat.flag);
				token = strtok(NULL, "\n");
				if (token != NULL)
				{
					strncpy(chat.text, token, sizeof(chat.text));
					m_mapChat[key] = chat;
				}
			}
		}
	}
	fclose(file);
	return true;
}
