#include <new>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <windows.h>
#include "LoadDGScriptList.h"
#include "CList.h"
#include "QVar.h"
#include "StlWipe.h"

// OFFSET: 0x00692DA9
// FUNCTION: fn_16515
CList::CList()
{
}

CList::~CList()
{
}

// OFFSET: 0x00693039
// FUNCTION: fn_16524
bool CList::AddScript(const char* script)
{
	std::string s(script);
	m_list.push_back(s);
	return true;
}

// OFFSET: 0x006930F7
// FUNCTION: fn_16527
bool CList::GetList(std::list<std::string>& out)
{
	while (m_list.size() != 0)
	{
		std::string s = m_list.front();
		m_list.erase(m_list.begin());
		out.push_back(s);
	}
	return true;
}

// OFFSET: 0x00692D72
// FUNCTION: fn_16514
CDungeonScript::CDungeonScript()
{
	m_map.clear();
}

// OFFSET: 0x00692E02
// FUNCTION: fn_16517
CDungeonScript::~CDungeonScript()
{
	WipeSecond(m_map);
}

// OFFSET: 0x0069320C
// FUNCTION: fn_16531
bool CDungeonScript::Insert(const char* name)
{
	std::map<std::string, CList*>::iterator iter;
	iter = m_map.find(name);
	if (iter == m_map.end())
	{
		CList* list = new(std::nothrow) CList();
		if (list != NULL)
		{
			m_map.insert(std::make_pair(name, list));
			return true;
		}
	}
	return false;
}

// OFFSET: 0x00692F75
// FUNCTION: fn_16523
bool CDungeonScript::AddScript(const char* name, const char* script)
{
	std::map<std::string, CList*>::iterator iter;
	iter = m_map.find(name);
	if (iter != m_map.end())
	{
		if (iter->second != NULL)
		{
			iter->second->AddScript(script);
			return true;
		}
	}
	else
	{
		CList* list = new(std::nothrow) CList();
		if (list != NULL)
		{
			list->AddScript(script);
			m_map.insert(std::make_pair(name, list));
			return true;
		}
	}
	return false;
}

// OFFSET: 0x0069307B
// FUNCTION: fn_16525
const char* CDungeonScript::GetDungeonName()
{
	std::map<std::string, CList*>::iterator iter = m_map.begin();
	if (iter != m_map.end())
	{
		return iter->first.c_str();
	}
	return NULL;
}

// OFFSET: 0x00693093
// FUNCTION: fn_16526
bool CDungeonScript::GetList(const char* name, std::list<std::string>& out)
{
	out.clear();
	std::map<std::string, CList*>::iterator iter;
	iter = m_map.find(name);
	if (iter != m_map.end() && iter->second != NULL)
	{
		return iter->second->GetList(out);
	}
	return false;
}

// OFFSET: 0x00693189
// FUNCTION: fn_16529
void CDungeonScript::GetNext()
{
	std::map<std::string, CList*>::iterator iter = m_map.begin();
	if (iter != m_map.end())
	{
		std::string name = iter->first;
		if (iter->second != NULL)
		{
			delete iter->second;
		}
		m_map.erase(name.c_str());
	}
}

// OFFSET: 0x00692DD7
// FUNCTION: fn_16516
CLoadDGScriptList::CLoadDGScriptList()
{
}

// OFFSET: 0x00692ECA
// FUNCTION: fn_16519
CLoadDGScriptList::~CLoadDGScriptList()
{
}

// 0x607d54: reads and parses the list, without the lines that have a "//" anywhere. A parse error shows the message box
// of a missing file, too. The exe doesn't close the file.
// OFFSET: 0x006932AE
// FUNCTION: fn_16532
bool CLoadDGScriptList::Load(const char* file)
{
	if (NULL == file)
	{
		return false;
	}
	FILE* fp = fopen(file, "r");
	if (fp != NULL)
	{
		std::string text;
		char line[256] = { 0 };
		while (fgets(line, sizeof(line), fp) != NULL)
		{
			if (strstr(line, "//") == NULL)
			{
				text += std::string(line);
			}
		}
		if (this->Parsing(text) == true)
		{
			return true;
		}
	}
	MessageBoxA(NULL, "Can't Open DungeonList.txt", "SCRIPT COMPILER ERROR", MB_OK);
	return false;
}

// OFFSET: 0x0069340B
// FUNCTION: fn_16533
bool CLoadDGScriptList::Parsing(const std::string in_text)  // 0x607eb9
{
	CQVar all(in_text.c_str());
	all.Trim_Right();
	if (all.length() >= 1)
	{
		char space = ' ';
		do
		{
			all.Trim_Left();
			int pos = all.FindToken(space);
			CQVar token(all.SubStr(0, pos));
			if (strncmp(token.o_str(), "//", 2) == 0)
			{
				int end = all.FindToken("\n");
				if (end == -1)
				{
					all.Delete(0, all.length());
					break;
				}
				CQVar line(all.SubStr(0, end));
				int count;
				if (line.FindToken("instantmap") != -1)
					count = all.FindToken("}") + 1;
				else
					count = end + 1;
				all.Delete(0, count);
			}
			else
			{
				char* command = token.o_str();
				if (strcmp(command, "instantmap") == 0)
				{
					all.Delete(0, pos + 1);
					all.Trim_Left();
					int open = all.FindToken("{");
					CQVar name(all.SubStr(0, open));
					all.Delete(0, open);
					name.Replace("\"", "");
					name.Replace("\n", "");
					name.Replace("\t", "");
					name.Replace(" ", "");
					int begin = all.FindToken("{");
					int close = all.FindToken("}");
					if (begin == -1 || close < begin)
					{
						MessageBoxA(NULL, "DungeonList.txt Brace( { or } ) Error", "SCRIPT COMPILER ERROR", MB_OK);
						return false;
					}
					CQVar body(all.SubStr(begin + 2, close));
					all.Delete(0, close + 1);
					body.Replace(" ", "");
					body.Replace("\n", "");
					body.Replace("\t", "");
					m_script.Insert(name.o_str());
					while (body.length() >= 1)
					{
						int semi = body.FindToken(";");
						if (semi < 1)
						{
							break;
						}
						CQVar stmt(body.SubStr(0, semi));
						body.Delete(0, semi + 1);
						const bool isComment = stmt.SubStr(0, 2).compare("//") == 0;
						if (!isComment)
						{
							stmt.Replace(" ", "");
							m_script.AddScript(name.o_str(), stmt.o_str());
						}
					}
				}
				else
				{
					MessageBoxA(NULL, "Have Not Command \"instantmap\" ", "SCRIPT COMPILER ERROR", MB_OK);
					return false;
				}
			}
		} while (all.length() >= 1);
	}
	return true;
}

// OFFSET: 0x00693165
// FUNCTION: fn_16528
const char* CLoadDGScriptList::GetList(std::list<std::string>& out)
{
	const char* name = m_script.GetDungeonName();
	m_script.GetList(name, out);
	return name;
}

// OFFSET: 0x00693204
// FUNCTION: fn_16530
void CLoadDGScriptList::GetNext()
{
	m_script.GetNext();
}
