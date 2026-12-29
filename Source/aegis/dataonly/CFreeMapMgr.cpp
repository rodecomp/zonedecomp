// Not Gravity's: stands in for the base build's own/CFreeMapMgr.obj, CFreeMapMgr (the free maps' list, a vector of
// map names read from a text file), whose own code the base build's linker dropped (/OPT:REF: nothing called it).
// What the base build keeps of the unit, its module being the third linked, is what its code used first and later
// units use too: the string literals "Error", "rt" and "%d" (the first object linked keeps a literal, /GF), and the
// code of std::vector<std::string> (push_back, reserve, the destructor) and string's default constructor. Gravity's
// code isn't recovered: the function below reads a list as CFreeMapMgr::Load would, with those literals and members,
// so that this unit has them first; nothing calls it, and the test image's linker drops it as Gravity's dropped theirs.

#include <stdio.h>
#include <string>
#include <vector>
#include <windows.h>

int AegisFreeMapMgrLoad(const char* fileName)
{
	std::vector<std::string> freeMapList;
	FILE* fp = fopen(fileName, "rt");
	if (fp == NULL)
	{
		MessageBoxA(NULL, fileName, "Error", MB_OK);
		return 0;
	}
	char line[256];
	int count = 0;
	while (fgets(line, sizeof(line), fp) != NULL)
	{
		if (sscanf(line, "%d", &count) == 1)
			freeMapList.reserve(count);
		else
		{
			std::string name;
			name = line;
			freeMapList.push_back(name);
		}
	}
	fclose(fp);
	return (int)freeMapList.size();
}
