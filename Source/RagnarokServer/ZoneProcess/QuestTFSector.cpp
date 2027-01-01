// CQuestTFSector (base build: QuestTFSector.obj): one quest block of QuestMission.txt, "name(arg, arg...);" lines.
#include "MonParameterMgr.h"  // first: ODBC.h before windows.h
#include "QuestTFSector.h"
#include "QuestEventMgr.h"
#include "ITPMgr.h"
#include "CMonParameterFlagger.h"
#include "AegisChanges.h"
#define QUEST_ERROR_TITLE "(QuestMission.txt) ERROR"
#define QUEST_SIZE_TITLE "(QuestMission.txt) Error"
#define QUEST_DROP_TITLE "(qeustmission.txt) ERROR"  // (sic)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

using namespace std;

// OFFSET: 0x00710E92
// FUNCTION: fn_19753
CQuestTFSector::CQuestTFSector()
{
	m_buff = NULL;
	m_size = 0;
}

// OFFSET: 0x00710ED5
// FUNCTION: fn_19754
CQuestTFSector::~CQuestTFSector()
{
	if (m_buff != NULL)
		delete[] m_buff;
	m_buff = NULL;
	m_size = 0;
}

// OFFSET: 0x007121BD
// FUNCTION: fn_19765
bool CQuestTFSector::SetData(const char* buf, int size)
{
	if (buf == NULL || size < 1)
		return false;

	m_var = buf;
	return true;
}

// OFFSET: 0x007120E5
// FUNCTION: fn_19764
bool CQuestTFSector::Parse()
{
	m_var.Replace("\n", ";");
	while (m_var.length() > 0)
	{
		CQVar line(m_var.SpanExcluding(";"));
		m_var.Delete(line.length() + 1);
		if (LineComfile(line.o_str(), line.length()) == -1)
			return false;
	}

	if (m_questMission.questID < 1)
	{
		MessageBoxA(NULL, "Have No QuestID", QUEST_ERROR_TITLE, MB_OK);
		return false;
	}
	return g_questEventMgr.AddQuest(m_questMission.questID, &m_questMission);
}

// OFFSET: 0x00710F6C
// FUNCTION: fn_19756
int CQuestTFSector::LineComfile(const char* line, int size)
{
	CQVar text((string(line)));
	CQVar args[5] = { 0 };

	char delim = '(';
	int pos = text.FindToken(delim);
	if (pos < 1)
		return 0;

	CQVar name(text.SubStr(pos));
	name.Replace(" ", "");
	name.Replace("\t", "");
	text.Delete(pos + 1);
	if (text.length() > 0)
	{
		CQVar* arg = args;
		do
		{
			delim = ',';
			int end = text.FindToken(delim);
			if (end == -1)
			{
				delim = ')';
				end = text.FindToken(delim);
				if (end == -1)
				{
					string rest = text.SubStr(1);
					if (rest == ";")
						break;
					text.Delete(1);
					continue;
				}
			}

			CQVar token(text.SubStr(end));
			delim = '"';
			int quotePos = token.FindToken(delim);
			if (quotePos == -1)
			{
				token.Replace("\t", "");
				token.Replace(" ", "");
				*arg = atoi(token.o_str());
			}
			else
			{
				token.Delete(quotePos + 1);
				delim = '"';
				quotePos = token.FindToken(delim);
				CQVar value(token.SubStr(quotePos));
				*arg = value;
			}
			text.Delete(end + 1);
			++arg;
		} while (text.length() > 0);
	}

	char* func = name.o_str();
	if (OnFunc(func, args) != -1)
		return 1;
	return -1;
}

// OFFSET: 0x007112BE
// FUNCTION: fn_19757
int CQuestTFSector::OnFunc(const char* name, CQVar* args)
{
	int result = -1;
	if (strcmp(name, "quest_info") == 0)
		result = OnFuncQuest(args[0], args[1]);
	else if (strcmp(name, "hunt") == 0)
		result = OnFuncHunt(args[0], args[1]);
	else if (strcmp(name, "time") == 0)
		result = OnFuncTime(args[0]);
	else if (strcmp(name, "qitem") == 0)
		result = OnFuncDropItem(args[0], args[1], args[2]);
	else if (strcmp(name, "hunt_type") == 0 || strcmp(name, "hunt_ex") == 0)
		result = OnFuncHuntEx(args[0], args[1], args[2], args[3], args[4]);
	else if (strcmp(name, "fixedtime") == 0)
		result = OnFuncFixedTime(args[0], args[1], args[2], args[3]);
	else
		MessageBoxA(NULL, name, "QuestSector Error. check script cmd", MB_OK);
	return result;
}

// OFFSET: 0x00711F97
// FUNCTION: fn_19762
int CQuestTFSector::OnFuncQuest(unsigned long questID, const char* questName)
{
	if (questID < 1 || questName == NULL || questName == "")
		return -1;

	if (strlen(questName) > 63)
	{
		char buf[256] = { 0 };
		wsprintfA(buf, "Over Size QuestName = %s \n", questName);
		MessageBoxA(NULL, buf, QUEST_SIZE_TITLE, MB_OK);
		return -1;
	}

	m_questMission.questID = questID;
	m_questMission.questName = questName;
	return 1;
}

// OFFSET: 0x0071190E
// FUNCTION: fn_19760
int CQuestTFSector::OnFuncHunt(const char* spriteName, int count)
{
	if (strcmp(spriteName, "") == 0 || count < 1)
		return -1;

	unsigned long spriteID = g_monParameter.GetJobID(string(spriteName));
	const char* mobName = g_monParameter.GetMonsterName(spriteID);
	if (mobName == NULL)
	{
		char buf[256] = { 0 };
		wsprintfA(buf, "QuestMission.txt\nMonster Name Is NULL, questID = %d, SpriteName = %s, SptiteID = %d \n",
			m_questMission.questID, spriteName, spriteID);
		MessageBoxA(NULL, buf, QUEST_ERROR_TITLE, MB_OK);
		return -1;
	}

	if (strcmp(mobName, "") == 0)
	{
		char buf[256] = { 0 };
		wsprintfA(buf, "Mob Name Is , questID = %d, SpriteName = %s, SptiteID = %d \n", m_questMission.questID,
			spriteName, spriteID);
		MessageBoxA(NULL, buf, QUEST_ERROR_TITLE, MB_OK);
		return -1;
	}

	if (m_questMission.questID < 1)
	{
		char buf[256] = { 0 };
		wsprintfA(buf, "This Mission Have No QuestID, SpriteName = %s, SptiteID = %d \n", spriteName, spriteID);
		MessageBoxA(NULL, buf, QUEST_ERROR_TITLE, MB_OK);
		return -1;
	}

	if (spriteID == 0 || (unsigned int)m_questMission.hunt_count > 2)
	{
		char buf[256] = { 0 };
		sprintf_s(buf, "This Mission's hunt count is Out Of Range OR spriteID is less than 0 spriteName = %s, "
			"spriteID = %d, Input Count = %d \n", spriteName, spriteID, m_questMission.hunt_count);
		MessageBoxA(NULL, buf, QUEST_ERROR_TITLE, MB_OK);
		return -1;
	}

	m_questMission.hunt[m_questMission.hunt_count].huntIdent =
		MakeQuestHuntIdent(m_questMission.questID, m_questMission.hunt_count);
	m_questMission.hunt[m_questMission.hunt_count].mobIdent = spriteID;
	m_questMission.hunt[m_questMission.hunt_count].mobName = mobName;
	m_questMission.hunt[m_questMission.hunt_count].max_huntCount = count;
	++m_questMission.hunt_count;
	return 1;
}

// hunt_ex(monster, "FLAG|FLAG...", lowest level, highest level, count): without flags and levels the one monster, else
// every monster that has all the flags and a level in the range
// OFFSET: 0x00711B04
// FUNCTION: fn_19761
int CQuestTFSector::OnFuncHuntEx(const char* spriteName, const char* flags, int minLevel, int maxLevel, int count)
{
	const unsigned long questID = m_questMission.questID;
	if (questID < 1)
	{
		char buf[256] = { 0 };
		wsprintfA(buf, "!! [QuestID : %d] questID is invalid. from spriteName %s \n", questID, spriteName);
		MessageBoxA(NULL, buf, QUEST_ERROR_TITLE, MB_OK);
		return -1;
	}
	if (count < 1)
	{
		char buf[256] = { 0 };
		wsprintfA(buf, "!! [QuestID : %d] MonsterCounter is 0. from spriteName %s \n", questID, spriteName);
		MessageBoxA(NULL, buf, QUEST_ERROR_TITLE, MB_OK);
		return -1;
	}

	// (only the one-monster form tests the count: a fourth hunt's options are written to the list's empty hunt)
	if (strlen(flags) == 0 && minLevel == 0 && maxLevel == 0)
	{
		const unsigned long spriteID = g_monParameter.GetJobID(string(spriteName));
		const char* mobName = g_monParameter.GetMonsterName(spriteID);
		if (mobName == NULL)
		{
			char buf[256] = { 0 };
			wsprintfA(buf, "!! [QuestID : %d] mobName is null. from spriteName %s spriteID %d\n", m_questMission.questID,
				spriteName, spriteID);
			MessageBoxA(NULL, buf, QUEST_ERROR_TITLE, MB_OK);
			return -1;
		}
		if ((unsigned int)m_questMission.hunt_count > 2)
			return -1;

		TDATA_HUNT& hunt = m_questMission.hunt[m_questMission.hunt_count];
		hunt.huntIdent = MakeQuestHuntIdent(m_questMission.questID, m_questMission.hunt_count);
		hunt.mobIdent = spriteID;
		hunt.mobName = mobName;
		hunt.max_huntCount = count;
		++m_questMission.hunt_count;
		return 1;
	}

	bool hasOption = false;
	if (flags != NULL)
	{
		hasOption = true;
		string rest(flags);
		string separator("|");
		string name;
		unsigned int flag = 0;
		while (name != rest)
		{
			name = rest.substr(0, rest.find_first_of(separator, 0));
			rest = rest.substr(rest.find_first_of(separator, 0) + 1);  // without a separator the whole text: name and rest are the same
			const unsigned int value = CMonParameterFlagger::GetObj()->GetFlag(name.c_str());
			if (value == 0)
			{
				char buf[256] = { 0 };
				wsprintfA(buf, "!! [QuestID : %d] no flag with %s.\n", m_questMission.questID, name.c_str());
				MessageBoxA(NULL, buf, QUEST_ERROR_TITLE, MB_OK);
				return -1;
			}
			flag |= value;
		}
		m_questMission.hunt[m_questMission.hunt_count].flag = flag;
	}
	if (minLevel > 0)
	{
		hasOption = true;
		m_questMission.hunt[m_questMission.hunt_count].minLevel = (unsigned short)minLevel;
	}
	if (maxLevel > 0)
	{
		hasOption = true;
		m_questMission.hunt[m_questMission.hunt_count].maxLevel = (unsigned short)maxLevel;
	}
	if (hasOption == true)
	{
		m_questMission.hunt[m_questMission.hunt_count].huntIdent =
			MakeQuestHuntIdent(m_questMission.questID, m_questMission.hunt_count);
		m_questMission.hunt[m_questMission.hunt_count].max_huntCount = count;
		++m_questMission.hunt_count;
		return 1;
	}
	else
	{
		char buf[256] = { 0 };
		wsprintfA(buf, "!! [QuestID : %d] no option.\n", m_questMission.questID);
		MessageBoxA(NULL, buf, QUEST_ERROR_TITLE, MB_OK);
		return -1;
	}
}

// OFFSET: 0x0071203D
// FUNCTION: fn_19763
int CQuestTFSector::OnFuncTime(unsigned long time)
{
	if (time < 1)
		return -1;

	if (m_questMission.questID < 1)
	{
		char buf[128] = { 0 };
		wsprintfA(buf, "This Mission Have No QuestID, time = %d \n", time);
		MessageBoxA(NULL, buf, QUEST_ERROR_TITLE, MB_OK);
		return -1;
	}

	if (m_questMission.fixedTime.kind > 0)
	{
		char buf[128] = { 0 };
		wsprintfA(buf, "Duplicate FixedTime, questID(%d).", m_questMission.questID);
		MessageBoxA(NULL, buf, QUEST_ERROR_TITLE, MB_OK);
		return -1;
	}

	m_questMission.time = time;
	return 1;
}

// OFFSET: 0x007116B1
// FUNCTION: fn_19759
int CQuestTFSector::OnFuncFixedTime(int month, int day, const char* wday, int hour)
{
	const unsigned long questID = m_questMission.questID;
	TQUEST_FIXEDTIME& fixedTime = m_questMission.fixedTime;
	if (questID < 1)
	{
		char buf[128] = { 0 };
		wsprintfA(buf, "Invalid questID(%d)", questID);
		MessageBoxA(NULL, buf, QUEST_ERROR_TITLE, MB_OK);
		return -1;
	}
	if (m_questMission.time > 0)
	{
		char buf[128] = { 0 };
		wsprintfA(buf, "Duplicate Time, questID(%d), time(%d)", questID, m_questMission.time);
		MessageBoxA(NULL, buf, QUEST_ERROR_TITLE, MB_OK);
		return -1;
	}
	if (wday == NULL)
	{
		char buf[128] = { 0 };
		wsprintfA(buf, "Invanlid fixedtime wday, questID(%d)", questID);
		MessageBoxA(NULL, buf, QUEST_ERROR_TITLE, MB_OK);
		return -1;
	}
	if (month >= 0 && day >= 0 && hour >= 0)
	{
		fixedTime.date.month = (unsigned short)month;
		fixedTime.date.day = (unsigned short)day;
		fixedTime.date.hour = (unsigned short)hour;
		if (month > 0 && hour > 0)
		{
			if (day > 0 || strcmp(wday, "") != 0)
			{
				char buf[128] = { 0 };
				wsprintfA(buf, "Invalid fixedtime parameters, questID(%d), waitingDay(%d), day(%d), time(%d), wday(%s)", m_questMission.questID,
					month, day, hour, wday);
				MessageBoxA(NULL, buf, QUEST_ERROR_TITLE, MB_OK);
				return -1;
			}
			fixedTime.kind = 2;
		}
		else if (day > 0)
		{
			fixedTime.kind = 3;
		}
		else
		{
			fixedTime.kind = 4;
			const char* wdays[7] = { "sun", "mon", "tue", "wed", "thu", "fri", "sat" };
			for (int i = 0; i < 7; ++i)
			{
				if (strcmp(wday, wdays[i]) == 0)
				{
					fixedTime.date.wday = (unsigned short)i;
					fixedTime.kind = 1;
					break;
				}
			}
		}
		return 1;
	}
	{
		char buf[128] = { 0 };
		wsprintfA(buf, "Invalid fixedtime parameters, questID(%d), waitingDay(%d), day(%d), time(%d)", questID, month, day, hour);
		MessageBoxA(NULL, buf, QUEST_ERROR_TITLE, MB_OK);
		return -1;
	}
}

// OFFSET: 0x00711468
// FUNCTION: fn_19758
int CQuestTFSector::OnFuncDropItem(const char* dbName, const char* itemName, int random)
{
	if (dbName == NULL || (unsigned int)(random - 1) > 99)
		return -1;

	if (m_questMission.questID < 1)
	{
		char buf[512] = { 0 };
		wsprintfA(buf, "Invalid quest ID(%d)", m_questMission.questID);
		MessageBoxA(NULL, buf, QUEST_DROP_TITLE, MB_OK);
		return -1;
	}

	int jobID = g_monParameter.GetJobID(string(dbName));
	static const string monsterAll("MONSTER_ALL");  // 0x97f8bc
	const int isNotAllMonster = monsterAll.compare(dbName);
	if (jobID == -1 && isNotAllMonster != 0)
	{
		char buf[512] = { 0 };
		wsprintfA(buf, "[MONSTER_ALL] Invalid DB Name(%s)", dbName);
		MessageBoxA(NULL, buf, QUEST_ERROR_TITLE, MB_OK);
		return -1;
	}

	ITEMID itid = g_itpMgr.GetITID(itemName);
	if (0 == itid)
	{
		char buf[512] = { 0 };
		wsprintfA(buf, "[MONSTER_ALL] Invalid Item Name(%s)", itemName);
		MessageBoxA(NULL, buf, QUEST_ERROR_TITLE, MB_OK);
		return -1;
	}

	if (isNotAllMonster == 0)
	{
		if (!g_questEventMgr.AddDropItemMonsterAll(m_questMission.questID, itid, random))
		{
			char buf[512] = { 0 };
			wsprintfA(buf, "Quest AddDropItemMonsterAll fail dbName(%s), QID(%d), ItemName(%s), Random(%d)", dbName,
				m_questMission.questID, itemName, random);
			MessageBoxA(NULL, buf, QUEST_ERROR_TITLE, MB_OK);
			return -1;
		}
		return 1;
	}
	if (!g_questEventMgr.AddDropItem(jobID, m_questMission.questID, itid, random))
	{
		char buf[512] = { 0 };
		wsprintfA(buf, "Quest AddDropItem fail dbName(%s), QID(%d), ItemName(%s), Random(%d)", dbName,
			m_questMission.questID, itemName, random);
		MessageBoxA(NULL, buf, QUEST_ERROR_TITLE, MB_OK);
		return -1;
	}
	return 1;
}
