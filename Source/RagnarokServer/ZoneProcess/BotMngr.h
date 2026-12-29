// CBotMngr: the bot (macro) detection: the skills it watches and each account's warnings and penalty (g_botMngr).
// Members as the base build's PDB declares them; only the constructor and the destructor are in the exe.
#pragma once
#include <map>
#include <set>

struct _BOTDATA
{
	short penalty;
	unsigned long penaltyTime;
	short warning;

	_BOTDATA() { Init(); }
	~_BOTDATA() {}
	void Init() { penalty = 0; penaltyTime = 0; warning = 0; }
};

class CBotMngr
{
public:
	CBotMngr();
	virtual ~CBotMngr();
	bool Check(int aid, short skill, unsigned long hits, unsigned long tries);
	void Init(const char* file);
	void LoadInf(const char* file);
protected:
	void SetSkills();
	int ProcessPenalty(int aid);
private:
	std::set<short> m_skills;
	std::map<int, _BOTDATA> m_aidBotData;
	unsigned long m_atmPercent;
	unsigned long m_maxWarning;
	unsigned long m_penaltyTerm;
	unsigned long m_penalty;
};

extern CBotMngr g_botMngr;
