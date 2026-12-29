// CFTFile: a formatted text file read whole, byte by byte with its line and column (FTFile.cpp, base build PDB); the
// base of CFTLexicalAnaysis. Parameter names are ours.
#pragma once
#include <string>

class CFTFile
{
	bool Load();
	long GetLength() const;
protected:
	bool isOK() const;
	bool ReadByte(char& out_ch);
	void UndoByte();
	bool ViewByte(char& out_ch);
	int GetCurLine();
	int GetCurCol();
	bool isEOF();
	const std::string GetFileName() const { return m_strFileName; }
	CFTFile(std::string in_strFileName);
	virtual ~CFTFile();
private:

	std::string m_strFileName;
	char* m_pBuffer;
	int m_TotalBytes;
	bool m_bOK;
	int m_ReadPositionIdx;
	int m_Line;
	int m_Col;
};
