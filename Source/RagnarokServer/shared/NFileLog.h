// NFileLog: a daily log file under <current directory>\<folder>, split into <name>(yyyymmdd)-nnnn.txt files of
// 3 MB (the lobby server's common/NFileLog.* are empty: decompiled from the base build).
#pragma once
#include <windows.h>

class NFileLog
{
public:
	bool isOK() const { return m_bOK; }
	void SetOutput(bool in_bOutput);
	bool GetOutput() const;
	void WriteFmt(const char* in_pSourceFileName, int in_SourceLineNum, const char* in_pFmt, ...);
	// 0x753dd1, name ours: the same without asking whether the log is on
	void WriteFmtAlways(const char* in_pSourceFileName, int in_SourceLineNum, const char* in_pFmt, ...);
private:
	enum enumDate { DATE_YEAR = 0, DATE_MONTH, DATE_DAY, DATE_COUNT };

	bool Create(const char* in_pFolder, const char* in_pName);  // 0x753962
	int GetFileIndex();
	void GetFileName(char (&out_FileName)[1024], int in_Year, int in_Month, int in_Day, int in_FileIndex);  // name ours
	void Write(const char* in_pSourceFileName, int in_SourceLineNum, const char* in_pText);  // name ours: in line in both WriteFmt
	void DeleteLogFile(const char* in_pPath, const char* in_pName, int in_Days);
public:
	NFileLog(const char* in_pFolder, const char* in_pName, bool in_bOutput);  // 0x7538b5
	virtual ~NFileLog();
protected:
	bool m_bOK;
private:
	bool m_bOutput;
	RTL_CRITICAL_SECTION m_CS;
	char m_Path[1024];
	char m_FileName[1024];
	// +0x820, names ours: the day of the file being written (0x7539fe sets them, 0x753ebc compares them with today)
	int m_Date[DATE_COUNT];
	int m_FileIndex;
	int m_FileSize;
};
