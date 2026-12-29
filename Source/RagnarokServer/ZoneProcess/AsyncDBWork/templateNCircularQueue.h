// templateNCircularQueue<TYPE>: a fixed-size circular queue (AsyncDBWork, base build PDB): the lobby server's
// N2CircularQueue (shared/N2System/N2CircularQueue.h) under the zone's name.



#ifndef _TEMPLATENCIRCULARQUEUE_H
#define _TEMPLATENCIRCULARQUEUE_H

#include <windows.h>
#include <string>
using namespace std;

template<typename TYPE> class templateNCircularQueue
{
	protected:		
		const int		m_MaxEleNum;

	protected:
		bool			m_bOK;		
		int				m_Rear;
		int				m_Front;
		TYPE*           m_pBuffer;
		int				m_Number;
		unsigned int	m_LastWriteTime;
		
	private:
		bool Init(void);	

	public:
		bool isOK(void) const;
		virtual bool isFull(void);
		virtual bool isEmpty(void);
		virtual bool Write(const TYPE in_Data);
		virtual bool Read(TYPE& out_Data);
		virtual bool View(TYPE& out_Data);
		virtual void Clear(void);
		virtual unsigned int GetLastWriteTime(void);
		virtual int  GetNum(void);
		virtual int  GetMaxNum(void);


	public:
		templateNCircularQueue(const string in_strName,const int in_MaxEleNum);
		virtual ~templateNCircularQueue(void);
};


// OFFSET: 0x006D1EF3
// FUNCTION: fn_18131
template<typename TYPE>
templateNCircularQueue<TYPE>::
templateNCircularQueue(const string in_strName,const int in_MaxEleNum) : m_MaxEleNum(in_MaxEleNum)
{	
	m_bOK=false;	
	m_Rear = 1;
	m_Front = 1;
	m_pBuffer = NULL;
	m_Number =0;
	m_LastWriteTime = ::GetTickCount();

	if(false == templateNCircularQueue<TYPE>::Init()) return;

	m_bOK=true;
	
}


// OFFSET: 0x006D1FCF
// FUNCTION: fn_18133
template<typename TYPE>
templateNCircularQueue<TYPE>::
~templateNCircularQueue(void)
{
	if(NULL != m_pBuffer){ 
		delete[] m_pBuffer;
		m_pBuffer=NULL; 
	}	
}



// OFFSET: 0x006D218A
// FUNCTION: fn_18142
template<typename TYPE>
bool templateNCircularQueue<TYPE>::Init(void)
{
	m_pBuffer = new TYPE[m_MaxEleNum];
	if(NULL == m_pBuffer) return false;

	return true;
}


// OFFSET: 0x006D2366
// FUNCTION: fn_18151
template<typename TYPE>
bool templateNCircularQueue<TYPE>::isFull(void)
{
	int rear = m_Rear +1;
	if(rear > m_MaxEleNum) rear = 1;
	if(rear == m_Front) return true;
	return false;
}



// OFFSET: 0x006D2321
// FUNCTION: fn_18149
template<typename TYPE>
bool templateNCircularQueue<TYPE>::isEmpty(void)
{
	if(m_Rear == m_Front) return true;
	return false;
}


// OFFSET: 0x006D229C
// FUNCTION: fn_18147
template<typename TYPE>
bool templateNCircularQueue<TYPE>::
Write(const TYPE in_Data)
{
	if(true == templateNCircularQueue<TYPE>::isFull()) return false;

	m_Rear +=1;
	if(m_Rear > m_MaxEleNum) m_Rear=1;
	m_pBuffer[m_Rear-1] = in_Data;
	m_Number+=1;

	m_LastWriteTime = ::GetTickCount();
	return true;
}



// OFFSET: 0x006D21AF
// FUNCTION: fn_18143
template<typename TYPE>
bool templateNCircularQueue<TYPE>::
Read(TYPE& out_Data)
{
	if(true == templateNCircularQueue<TYPE>::isEmpty()) return false;

	m_Front +=1;
	if(m_Front > m_MaxEleNum) m_Front=1;

	out_Data = m_pBuffer[m_Front-1];
	m_Number-=1;
	return true;
}


// OFFSET: 0x006D2229
// FUNCTION: fn_18145
template<typename TYPE>
bool templateNCircularQueue<TYPE>::
View(TYPE& out_Data)
{
	if(true == templateNCircularQueue<TYPE>::isEmpty()) return false;

	int front = m_Front + 1;	
	if(front > m_MaxEleNum) front=1;
	out_Data = m_pBuffer[front-1];
	return true;
}


// OFFSET: 0x006D2087
// FUNCTION: fn_18137
template<typename TYPE>
void templateNCircularQueue<TYPE>::Clear(void)
{
	m_Rear = 1;
	m_Front = 1;	
	m_Number =0;
	m_LastWriteTime = ::GetTickCount();
}


// FOLDED: fn_01172
template<typename TYPE>
unsigned int templateNCircularQueue<TYPE>::
GetLastWriteTime(void)
{
	return m_LastWriteTime;
}


// OFFSET: 0x006D23B5
// FUNCTION: fn_18153
template<typename TYPE>
bool templateNCircularQueue<TYPE>::
isOK(void) const
{
	return m_bOK;
}


// OFFSET: 0x00561EDB
// FUNCTION: fn_07307
template<typename TYPE>
int templateNCircularQueue<TYPE>::
GetNum(void)
{
	return m_Number;
}


// FOLDED: fn_17049
template<typename TYPE>
int templateNCircularQueue<TYPE>::
GetMaxNum(void)
{
	return m_MaxEleNum;
}

#endif
