
#pragma once



#pragma once

#pragma warning(disable : 4786)
#include <map>
#include <string>
using namespace std;

class N2FTAFile  
{
	private:
		const int      m_TABSIZE;
		unsigned char* m_pBuffer;
		int			   m_TotalBytes;		
		string		   m_strFileName;

		struct tagCur{
			int Idx;
			int Line;
			int Col;
		};
		struct tagCur  m_Cur;		

		class CLineInfo{
			public:
				unsigned char* m_pBuffer;
				int            m_Bytes;
			public:
				CLineInfo(unsigned char* in_pBuffer,int in_Bytes):m_pBuffer(in_pBuffer),m_Bytes(in_Bytes){};
				~CLineInfo(void){};
		};
		
		typedef map<int,CLineInfo> LINEINFOCONTAINER;
		typedef LINEINFOCONTAINER::iterator LINEINFOCONTAINERITER;
		LINEINFOCONTAINER m_LineInfoContainer;
		

	private:
		void Clear(void);
		bool ParseLine(void);
	public:
		bool Load(const string in_strFileName);
		bool Write(const string in_strFileName);		
		bool isEOF(void);
		bool GetByte(char& out_ch);
		
		const int  GetCurIdx(void) const{ return m_Cur.Idx; };

		const bool ViewByte(char& out_ch) const;
		const bool ViewByte(char& out_ch,const int in_Idx) const;
		
		
		const int    GetLine(void) const;
		const int	 GetCol(void) const;
		const string GetLineStr(const int in_Line);
		// OFFSET: 0x0073A847
		// FUNCTION: fn_20831
		const string GetFileName(void) const{ return m_strFileName; };
		

	public:
		N2FTAFile(const int in_TABSIZE=4);
		virtual ~N2FTAFile(void);

};



