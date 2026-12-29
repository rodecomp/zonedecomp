#include "AegisChanges.h"
#include	"stdafx.h"
#include	"DBScriptInfo.h"

/////////////////////////////////////////////////////////////////////////
// CDBScriptInfo
/////////////////////////////////////////////////////////////////////////


CDBScriptInfo :: CDBScriptInfo() 
{
}

CDBScriptInfo :: ~CDBScriptInfo() 
{
}


BOOL    CDBScriptInfo :: Load(const char *fileName)
{
	FILE* fp;
	if ((fp = fopen(fileName, "rt")) == NULL) 
        return FALSE;

	char	buf[256], type[200], dbname[200];
		
	fgets(buf, 256, fp);
	while ((strstr(buf, "//") || strlen(buf) < 5) && !feof(fp))
		fgets(buf, 256, fp);	
	
	while (!feof(fp)) {
		if ((strstr(buf, "//") || strlen(buf) < 5)) {
			fgets(buf, 256, fp);	
			continue;
		}
		sscanf(buf, "%s%s", type, dbname);
    	m_map[type] = dbname;
		fgets(buf, 256, fp);
	}

    fclose(fp);
    return TRUE;
}

const char * CDBScriptInfo :: Search(const char * type)
{
	map<string, string>::iterator	iter;
	
	if ((iter = m_map.find(type)) != m_map.end()) {
		return	iter->second.c_str();
	}

	return	NULL;
}

