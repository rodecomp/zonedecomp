// CPath, CPathData: the zone's data folder (g_dataPath, possibly a network share reached with g_remoteAccount and
// g_remotePassword) and the file paths under it. Members as the base build's PDB declares them.
#pragma once
#include <string>

class CPath
{
public:
	CPath() {}
	virtual ~CPath() {}

public:
	static bool IsRemotePath(const char* path);
	static unsigned long AddConnection(const char* path, const char* account, const char* password);
	static unsigned long CancelConnection(const char* path);
};

class CPathData : private CPath  // private in the 2013 RTTI (attributes 0x4d)
{
public:
	// OFFSET: 0x0068E33F
	// FUNCTION: fn_16441
	CPathData() {}
	// OFFSET: 0x0068E42D
	// FUNCTION: fn_16445
	virtual ~CPathData() {}

public:
	void Init(const char* path);
	CPathData& SetFileName(const char* fileName);
	operator const char*();
	operator const std::string();

private:
	std::string m_path;
	std::string m_fileName;
	std::string m_filePath;
};
