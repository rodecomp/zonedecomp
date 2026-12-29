// CNPCAddSkillInfo (NpcAddSkillInfo.cpp, base build PDB): the skills a monster adds to its AI (mobskill file, one line per
// skill: monster, state, skill name, three numbers, a flag word and up to six more words) and what monsters say
// (Mobchat.txt). Members as the PDB declares them; the one instance is g_npcAddSkillInfo. Names of the fields are ours.
#pragma once
#include <map>
#include <string>
#include <vector>

// one skill of a monster's AI: used in `state` (its FSM state) when `condition` holds
struct NPCSKILLINFO
{
	unsigned long state;
	unsigned short SKID;
	int level;
	int rate;
	int castTime;
	unsigned long delay;
	int noDispel;       // 1: "NO_DISPEL"
	unsigned long fsm;  // the FSM keyword that follows, or -1
	int emoticon;       // SEND_EMOTICON's number, or -1
	int chat;           // SEND_CHAT's number, or -1
	unsigned long condition;  // IF_...'s keyword, or -1
	unsigned long conditionValue;
};

// what a monster says (Mobchat.txt): its flags and its words
struct NPC_CHAT_INFO
{
	unsigned long flag;
	char text[256];
	// OFFSET: 0x0044F99D
	// FUNCTION: fn_02548
	NPC_CHAT_INFO() : flag(0) { memset(text, 0, sizeof(text)); }
};

class CNPCAddSkillInfo
{
public:
	virtual ~CNPCAddSkillInfo();
	std::vector<NPCSKILLINFO*>* Find(int job, int state);
	int Load(const char* fileName);
	const char* GetNPCChat(int chat, unsigned long& out_flag);
private:
	int LoadEntry(char* const monster, char* const state, char* const skill, int level, int rate, int castTime,
		unsigned long delay, char* const word1, char* const word2, char* const word3, char* const word4,
		char* const word5, char* const word6);
	int SetSkillInfo(NPCSKILLINFO* info, char** const words);
	void InitKeyword();
	unsigned long GetKeyWord(const char* word) const;
	std::vector<NPCSKILLINFO*>* InsertNewSkill(int job, int state);
	void Free();
	bool LoadNPCChat();

	std::map<std::string, unsigned long> m_mapKeyword;
	std::map<unsigned long, std::map<unsigned long, std::vector<NPCSKILLINFO*>*> > m_mapSkill;
	std::map<unsigned long, NPC_CHAT_INFO> m_mapChat;
};

extern CNPCAddSkillInfo g_npcAddSkillInfo;
