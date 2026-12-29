// CQFile: a file read whole (QFile.cpp, base build PDB): Open gives whether it opened and its size.
#pragma once
#include <stdio.h>
#include <string>
#include <utility>

class CQFile
{
	FILE* m_fp;
public:
	std::pair<bool, int> Open(std::string fileName);
	void Close();
	int Read(char* buf, int size);
	CQFile();
	virtual ~CQFile();
};
