// LTCG folds g_botMngr, the one object (ZoneProcess2nd.cpp's in the base build), into the constructor.
#include "AegisChanges.h"
#include <windows.h>
#include <stdio.h>
#include "BotMngr.h"
#include "Character.h"
#include "CharacterMgr.h"
#include "ZoneProcessStuff.h"
#include "ZoneEnums.h"
#include "AegisBuilds.h"
#line 9

CBotMngr::CBotMngr()
{
}

CBotMngr::~CBotMngr()
{
}

// The functions below are Gravity's of 2005. The 2013 zone's PDB still declares them; nothing calls them any more, so the linker drops
// them, but they are the second users that keep the maps' helpers calls in the constructor and the destructor.
void CBotMngr::Init(char const *file)
{
	m_skills.clear();
	m_aidBotData.clear();
	m_maxWarning = 3;
	m_penalty = 3;
	m_penaltyTerm = 600000;
	LoadInf(file);
	SetSkills();
}

void CBotMngr::SetSkills()
{
}

void CBotMngr::LoadInf(char const *file)
{
	char buf[256];
	if (file != NULL) {
		int percent = GetPrivateProfileInt("BOT", "AS_PERCENT", 100, file);
		int warning = GetPrivateProfileInt("BOT", "MAX_WARNING", 0, file);
		int penalty = GetPrivateProfileInt("BOT", "PENALTY", 0, file);
		int term = GetPrivateProfileInt("BOT", "PENALTY_TERM", 10, file);
		m_maxWarning = warning;
		m_atmPercent = percent;
		m_penalty = penalty;
		m_penaltyTerm = term * 60000;
		sprintf(buf, "AS_PERCENT:%d,WARNING:%d,PENALTY:%d,PENALTY_TERM:%d\n", percent, warning, penalty, term);
	}
}

bool CBotMngr::Check(int aid, short skill, unsigned long hits, unsigned long tries)
{
	bool ret;
	if (m_skills.find(skill) == m_skills.end()) {
		ret = true;
	} else {
		std::map<int, _BOTDATA>::iterator it = m_aidBotData.find(aid);
		if (it == m_aidBotData.end()) {
			_BOTDATA data;
			m_aidBotData[aid] = data;
			ret = true;
		} else {
			_BOTDATA &d = it->second;
			if (d.penalty == 0) {
				if (hits < (m_atmPercent * tries) / 100) {
					if (m_penalty != 0) {
						d.warning++;
						if ((unsigned long)d.warning >= m_maxWarning) {
							d.penalty = (short)m_penalty;
							d.penaltyTime = timeGetTime() + m_penaltyTerm;
							ProcessPenalty(aid);
						}
					}
				} else {
					return true;
				}
			} else {
				if (d.penaltyTime < timeGetTime()) {
					d.penalty = 0;
					d.penaltyTime = 0;
					d.warning = 0;
					return true;
				}
			}
			ret = false;
		}
	}
	return ret;
}

int CBotMngr::ProcessPenalty(int aid)
{
	CCharacter *ch = CCharacterMgr::GetObj()->FindCharacter(aid, 0);
	if (ch == NULL)
		return 0;
	if (m_penalty == 1) {
		if (IsSetting(1)) {
			ch->SetEffective(EFST_NOACTION, m_penaltyTerm, 1, 0, 0, 0);
			CCharacterMgr::GetObj()->SendMsg(ch, ch, CM_NOTIFY_MANNER_POINT_GIVEN, 1, 10, 0 , MSGpar::CVar());
			return m_penalty;
		}
	} else if (m_penalty == 2) {
		ch->AddErrorCnt("BotMngr.cpp", __LINE__, 4, timeGetTime());
	}
	return m_penalty;
}
