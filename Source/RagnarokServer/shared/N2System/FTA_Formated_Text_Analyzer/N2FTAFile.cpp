




#include "../../stdafx.h"

#include <windows.h>
#include <Winnls.h>
#include "N2FTAFile.h"
#include <stdio.h>
#include <io.h>
#include <assert.h>




N2FTAFile::N2FTAFile(const int in_TABSIZE) :
// OFFSET: 0x0076C0B1
// FUNCTION: fn_22423
m_TABSIZE(in_TABSIZE),
m_pBuffer(NULL),
m_TotalBytes(0),
m_strFileName("")
{
	Clear();

}

// OFFSET: 0x0076C108
// FUNCTION: fn_22424
N2FTAFile::~N2FTAFile(void)
{
	Clear();
}

// OFFSET: 0x0076C3EB
// FUNCTION: fn_22430
bool N2FTAFile::ParseLine(void)
{
	m_LineInfoContainer.clear();
	int Line = 1;
	int Col  = 1;
	int ParseBytes = 1;
	unsigned char* pLineBuffer = &m_pBuffer[ParseBytes-1];

	while(true){	
		if(ParseBytes > m_TotalBytes){
			if(Col <= 1) break;//没有数据的当前行。 
			pair<LINEINFOCONTAINERITER,bool> ret = m_LineInfoContainer.insert(make_pair(Line,CLineInfo(pLineBuffer,Col-1)));
			if(false == ret.second) return false;
			break;
		}
		if(IsDBCSLeadByte(pLineBuffer[Col-1])){ Col+=2; ParseBytes+=2; continue; }
		if(NULL != strchr("\r\n",pLineBuffer[Col-1])){			
			Col++; ParseBytes++;
			if(ParseBytes > m_TotalBytes) continue;//如果pailuikkeut 
			if(NULL != strchr("\r\n",pLineBuffer[Col-1])){ Col++; ParseBytes++;};
			
			pair<LINEINFOCONTAINERITER,bool> ret = m_LineInfoContainer.insert(make_pair(Line,CLineInfo(pLineBuffer,Col-1)));
			if(false == ret.second) return false;
			pLineBuffer = &m_pBuffer[ParseBytes-1];
			Line += 1;
			Col   = 1;
			continue;
		}else{
			ParseBytes+=1;
			Col+=1;
		}
	};
	return true;
}


// OFFSET: 0x0076C313
// FUNCTION: fn_22429
bool N2FTAFile::Load(const string in_strFileName)
{
	Clear();

	assert(NULL == m_pBuffer);
	assert(0 == m_TotalBytes);

	FILE* fp = fopen(in_strFileName.c_str(),"rb");
	if(NULL == fp) return false;
	
	fseek(fp,0L,SEEK_END);
	m_TotalBytes = ftell(fp);
	fseek(fp,0L,SEEK_SET);

	m_pBuffer = new unsigned char[m_TotalBytes];	
	if(NULL == m_pBuffer){
		if(NULL != fp){ fclose(fp); fp=NULL; }
		return false;
	}	
	fread(m_pBuffer,sizeof(unsigned char),m_TotalBytes,fp);
	if(NULL != fp){ fclose(fp); fp=NULL; }

	ParseLine();	
	LINEINFOCONTAINERITER iter = m_LineInfoContainer.find(1);
	if(iter == m_LineInfoContainer.end()) return false;

	
	m_strFileName = in_strFileName;
	m_Cur.Idx  = 0;
	m_Cur.Line = 1;
	m_Cur.Col  = 1;
	return true;
}

// OFFSET: 0x0076C193
// FUNCTION: fn_22426
void N2FTAFile::Clear(void)
{
	if(NULL != m_pBuffer){ delete[] m_pBuffer; m_pBuffer=NULL; }
	m_TotalBytes = 0;
	m_Cur.Idx  = 0;
	m_Cur.Line = 1;
	m_Cur.Col  = 1;
}

bool N2FTAFile::Write(const string in_strFileName)
{
	FILE* fp = fopen(in_strFileName.c_str(),"wb");
	if(NULL == fp) return false;

	for(LINEINFOCONTAINERITER iter = m_LineInfoContainer.begin();iter != m_LineInfoContainer.end(); ++iter){
		fwrite((iter->second).m_pBuffer,sizeof(unsigned char),(iter->second).m_Bytes,fp);
	}
	if(NULL != fp){ fclose(fp); fp=NULL; }
	return true;
}


// OFFSET: 0x0076C550
// FUNCTION: fn_22433
bool N2FTAFile::isEOF(void)
{	
	if(m_Cur.Idx >= m_TotalBytes) return true;	
	return false;
}

// OFFSET: 0x0076C52C
// FUNCTION: fn_22432
const bool N2FTAFile::ViewByte(char& out_ch,const int in_Idx) const
{
	if(in_Idx < 0) return false;
	if(m_TotalBytes <= in_Idx) return false;
	out_ch = m_pBuffer[in_Idx];	
	return true;
}

// OFFSET: 0x0076C51A
// FUNCTION: fn_22431
const bool N2FTAFile::ViewByte(char& out_ch) const
{
	return ViewByte(out_ch,GetCurIdx());
	/*
	if(m_Cur.Idx < 0) return false;
	if(m_TotalBytes <= m_Cur.Idx) return false;

	out_ch = m_pBuffer[m_Cur.Idx];	
	return true;
	/**/
}

// OFFSET: 0x0076C1BC
// FUNCTION: fn_22427
bool N2FTAFile::GetByte(char& out_ch)
{
	if(m_Cur.Idx < 0) return false;
	if(m_TotalBytes <= m_Cur.Idx) return false;

	out_ch = m_pBuffer[m_Cur.Idx++];
	switch(out_ch){
		case '\n':
			m_Cur.Line += 1;
			break;
		case '\r':
			m_Cur.Col = 1;
			break;
		case '\t':
			m_Cur.Col += m_TABSIZE;
			break;
		default:
			m_Cur.Col ++;
			break;
	}
	return true;
}

// OFFSET: 0x006A1E17
// FUNCTION: fn_17003
const int N2FTAFile::GetLine(void) const
{
	return m_Cur.Line;
}

// OFFSET: 0x006A1E13
// FUNCTION: fn_17002
const int N2FTAFile::GetCol(void) const
{
	return m_Cur.Col;
}

// OFFSET: 0x0076C210
// FUNCTION: fn_22428
const string N2FTAFile::GetLineStr(const int in_Line)
{
	LINEINFOCONTAINERITER iter = m_LineInfoContainer.find(in_Line);
	if(iter == m_LineInfoContainer.end()) return "";

	char* pTempBuffer = new char[(iter->second).m_Bytes+1];
	if(NULL == pTempBuffer) return false;
	memcpy(pTempBuffer,(iter->second).m_pBuffer,(iter->second).m_Bytes);
	pTempBuffer[(iter->second).m_Bytes] = NULL;

	if(NULL != strchr(pTempBuffer,'\n')) *strchr(pTempBuffer,'\n') = NULL;
	if(NULL != strchr(pTempBuffer,'\r')) *strchr(pTempBuffer,'\r') = NULL;

	string strTemp = pTempBuffer;
	if(NULL != pTempBuffer){ delete pTempBuffer; pTempBuffer=NULL; }

	return strTemp;
}