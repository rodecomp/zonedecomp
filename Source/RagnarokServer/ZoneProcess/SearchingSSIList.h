// CSearchingSSIList: the search store item list's searches (SearchingSSIList.cpp, base build PDB): the found store
// items by the searching player's AID (m_List2), and each searcher's store type and next allowed search time.
// CSSIList (SSIList.cpp, no source yet) owns one.
#pragma once

#include <map>
#include <vector>
#include "SSIListBase.h"

struct SearchingInfo
{
	unsigned char StoreType;
	unsigned int Time;

	SearchingInfo() : StoreType(0), Time(0) {}
};

class CSearchingSSIList
{
public:
	CSearchingSSIList();
	~CSearchingSSIList();

	void InsertData(const unsigned int AID, SSIListInfo* inData);
	void SearchData(const unsigned int AID, std::vector<ResultItemInfo>& rOut_list, const int Size);
	void DeleteData(const SSIListInfo* pData);
	void DeleteDataFromReqAID(const unsigned int AID);
	void DeleteSearchInfo(const unsigned int AID);
	void SetSearchingInfo(const unsigned int AID, unsigned char StoreType);
	const unsigned char GetSearchingStoretype(const unsigned int AID);
	const bool PossibleTime(const unsigned int AID);
	const int GetCurSearchingDataCnt(const unsigned int AID);
	void Sort(const unsigned int AID);
	void OutPut();

private:
	std::map<unsigned int, std::vector<SSIListInfo*> > m_List2;
	std::map<unsigned int, SearchingInfo> m_SearchingInfoList;
};
