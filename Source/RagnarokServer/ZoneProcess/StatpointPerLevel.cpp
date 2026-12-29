// LTCG folds g_statpointPerLevel, the one object (ZoneProcess2nd.cpp's in the base build), in for `this`. The file is
// read word by word as Gravity's table loaders do (the lobby's MapInfoTable.cpp): a level, then its status points;
// `//` and `/* */` comments skipped.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "Path.h"
#include "StatpointPerLevel.h"
#include "AegisChanges.h"

extern CPathData g_pathData;


// OFFSET: 0x0046E6A0
// FUNCTION: fn_03227
CStatpointPerLevel::CStatpointPerLevel()
	: m_szpLoadFileName("statpointperlevel3rd.scp")
{
}

// OFFSET: 0x0046E6D6
// FUNCTION: fn_03228
CStatpointPerLevel::~CStatpointPerLevel()
{
}

void CStatpointPerLevel::Init()
{
	m_statpointPerLevel.clear();  // ASB6 has no Init
}

// OFFSET: 0x0046E744
// FUNCTION: fn_03230
BOOL CStatpointPerLevel::LoadStatpointPerLevel()
{
	FILE* fp = fopen(g_pathData.SetFileName(m_szpLoadFileName), "rt");
	if (fp == NULL)
	{
		MessageBoxA(NULL, "Error", "Load CStatpointPerLevel::LoadStatpointPerLevel() Failed!", MB_OK);
		ExitProcess(0);
	}

	char buf[256];
	int level = -1;
	while (1)
	{
		if (fscanf(fp, "%s", buf) == EOF)
			break;

		if (strstr(buf, "//"))
		{
			while (1)
			{
				char tmpChar = getc(fp);
				if (tmpChar == EOF)
				{
					fclose(fp);
					return TRUE;
				}
				if (tmpChar == '\n')
					break;
			}
		}
		else if (strstr(buf, "/*"))
		{
			while (1)
			{
				if (fscanf(fp, "%s", buf) == EOF)
				{
					fclose(fp);
					return TRUE;
				}
				if (strstr(buf, "*/"))
					break;
			}
		}
		else
		{
			if (level == -1)
				level = atoi(buf);
			else
			{
				m_statpointPerLevel[level] = atoi(buf);
				level = -1;
			}
		}
	}

	fclose(fp);
	return TRUE;
}
