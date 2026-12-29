// CQuestTFile: QuestMission.txt read whole, cut into its quest blocks and parsed (QustTFile.cpp, base build PDB).
// Members as the PDB declares them.
#pragma once
#include <list>
#include "QVar.h"

class CQuestTFSector;

class CQuestTFile
{
public:
	CQuestTFile();
	virtual ~CQuestTFile();
	void Clear();
	bool Load(const char* fileName);
	bool BlockCutting();
	bool GeneratorSector();
private:
	bool CuttingNote();
	char* m_buff;
	CQVar m_var;
	int m_size;
	int m_pos;
	std::list<CQVar> m_list;
	std::list<CQuestTFSector*> m_lsSector;
	bool m_note;
};
