// LTCG folds the arguments every caller passes alike (g_dataPath, g_remoteAccount, g_remotePassword) into
// IsRemotePath and AddConnection, and passes CancelConnection's path in ecx, Init's in eax (`this` in ecx) and
// SetFileName's in eax (`this` in edi).
#include "AegisChanges.h"
#include "Path.h"
#include <windows.h>
#include <direct.h>
#include <string.h>


bool CPath::IsRemotePath(const char* path)
{
	if (NULL != path && path[0] == '\\' && path[1] == '\\')
		return true;
	return false;
}

unsigned long CPath::AddConnection(const char* path, const char* account, const char* password)
{
	if (NULL == path || NULL == account || NULL == password)
		return -1;

	char remoteName[MAX_PATH];
	memcpy_s(remoteName, MAX_PATH, path, MAX_PATH);
	remoteName[MAX_PATH - 1] = '\0';

	NETRESOURCEA netResource;
	netResource.dwType = RESOURCETYPE_ANY;
	netResource.lpLocalName = NULL;
	netResource.lpRemoteName = remoteName;
	netResource.lpProvider = NULL;

	DWORD result = WNetAddConnection2A(&netResource, password, account, 0);
	if (result == ERROR_SESSION_CREDENTIAL_CONFLICT)
	{
		CancelConnection(remoteName);
		result = WNetAddConnection2A(&netResource, password, account, 0);
	}
	return result;
}

unsigned long CPath::CancelConnection(const char* path)
{
	if (path == NULL)
		return -1;

	char remoteName[MAX_PATH];
	memcpy_s(remoteName, MAX_PATH, path, MAX_PATH);
	remoteName[MAX_PATH - 1] = '\0';
	return WNetCancelConnection2A(remoteName, CONNECT_UPDATE_PROFILE, TRUE);
}

// OFFSET: 0x0068DEA8
// FUNCTION: fn_16426
void CPathData::Init(const char* path)
{
	if (path == NULL)
		return;

	m_path = path;
	if (m_path.size() > 0)
		m_path += "/";

	_mkdir("./itemdata");
	_mkdir("./npcdata");
	_mkdir("./scriptdata");
}

// OFFSET: 0x0068DE5B
// FUNCTION: fn_16425
CPathData::operator const char*()
{
	m_filePath = m_path + m_fileName;
	return m_filePath.c_str();
}

// OFFSET: 0x0068DDF1
// FUNCTION: fn_16424
CPathData::operator const std::string()
{
	m_filePath = m_path + m_fileName;
	return m_filePath;
}

// OFFSET: 0x0068DF0E
// FUNCTION: fn_16427
CPathData& CPathData::SetFileName(const char* fileName)
{
	if (fileName != NULL)
		m_fileName = fileName;
	return *this;
}

