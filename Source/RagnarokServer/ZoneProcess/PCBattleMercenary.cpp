// LTCG passes `this` on the stack to the constructor, in esi to Clear, the getters, UpdateTypicalJobInfo and SubFaith,
// in edi to InsertTypicalJobInfo (the job in eax) and operator= (the data in esi), in eax to SetCall and AddFaith.
#include "PCBattleMercenary.h"

// OFFSET: 0x0057526A
// FUNCTION: fn_07806
CPCBattleMercenary::CPCBattleMercenary()
{
	this->Clear();
}

// OFFSET: 0x005752A4
// FUNCTION: fn_07807
CPCBattleMercenary::~CPCBattleMercenary()
{
}

// OFFSET: 0x0057541A
// FUNCTION: fn_07812
void CPCBattleMercenary::Clear()
{
	m_bCall = false;
	m_bModify = false;
	m_TypicalJobInfoContainer.clear();
	m_ProxyDB.m_bLoad = false;
	m_WorkStep = WORKSTEP_NONE;
}

// OFFSET: 0x00575499
// FUNCTION: fn_07815
bool CPCBattleMercenary::GetTypicalJobInfo(const int in_Job, TypicalJobInfo& out_Info)
{
	std::map<int, TypicalJobInfo>::iterator iter = m_TypicalJobInfoContainer.find(in_Job);
	if (iter == m_TypicalJobInfoContainer.end())
		return false;

	out_Info = iter->second;
	return true;
}

// OFFSET: 0x00575574
// FUNCTION: fn_07819
void CPCBattleMercenary::UpdateTypicalJobInfo(const int in_Job, TypicalJobInfo in_Info)
{
	std::map<int, TypicalJobInfo>::iterator iter = m_TypicalJobInfoContainer.find(in_Job);
	if (iter == m_TypicalJobInfoContainer.end())
		return;

	iter->second = in_Info;
	m_bModify = true;
}

// OFFSET: 0x005754D8
// FUNCTION: fn_07816
bool CPCBattleMercenary::InsertTypicalJobInfo(const int in_Job, TypicalJobInfo in_Info)
{
	std::pair<std::map<int, TypicalJobInfo>::iterator, bool> ret =
		m_TypicalJobInfoContainer.insert(std::map<int, TypicalJobInfo>::value_type(in_Job, in_Info));
	if (!ret.second)
		return false;

	m_bModify = true;
	return true;
}

// OFFSET: 0x0057551D
// FUNCTION: fn_07817
void CPCBattleMercenary::SetCall(const int in_bCall)
{
	m_bCall = false;
	m_bModify = true;
	if (in_bCall != 0)
		m_bCall = true;
}

// OFFSET: 0x00575467
// FUNCTION: fn_07814
int CPCBattleMercenary::GetTotalSummonNum(const int in_Job) const
{
	std::map<int, TypicalJobInfo>::const_iterator iter = m_TypicalJobInfoContainer.find(in_Job);
	if (iter == m_TypicalJobInfoContainer.end())
		return 0;
	return iter->second.tatal_call_number;
}

// OFFSET: 0x00575534
// FUNCTION: fn_07818
void CPCBattleMercenary::SubFaith(const int in_Job, const int in_Value)
{
	std::map<int, TypicalJobInfo>::iterator iter = m_TypicalJobInfoContainer.find(in_Job);
	if (iter == m_TypicalJobInfoContainer.end())
		return;

	iter->second.faith = iter->second.faith <= in_Value ? 0 : iter->second.faith - in_Value;
}

// OFFSET: 0x005753D4
// FUNCTION: fn_07811
void CPCBattleMercenary::AddFaith(const int in_Job, const int in_Value)
{
	std::map<int, TypicalJobInfo>::iterator iter = m_TypicalJobInfoContainer.find(in_Job);
	if (iter == m_TypicalJobInfoContainer.end())
		return;

	int faith = iter->second.faith;
	if (0x7FFFFFFF - faith <= in_Value)
		faith = 0x7FFFFFFF;
	else
		faith += in_Value;
	iter->second.faith = faith;
}

// OFFSET: 0x00575435
// FUNCTION: fn_07813
int CPCBattleMercenary::GetFaith(const int in_Job) const
{
	std::map<int, TypicalJobInfo>::const_iterator iter = m_TypicalJobInfoContainer.find(in_Job);
	if (iter == m_TypicalJobInfoContainer.end())
		return 0;
	return iter->second.faith;
}

// OFFSET: 0x005752F0
// FUNCTION: fn_07808
CPCBattleMercenary& CPCBattleMercenary::operator=(const tagDBData& in_Data)
{
	this->SetCall(in_Data.m_Call);
	this->InsertTypicalJobInfo(JOB_ARCHER, in_Data.m_arch);
	this->InsertTypicalJobInfo(JOB_SPEARMAN, in_Data.m_spear);
	this->InsertTypicalJobInfo(JOB_SWORDMAN, in_Data.m_sword);
	this->InsertTypicalJobInfo(JOB_UNUSED, TypicalJobInfo());
	m_bModify = false;
	return *this;
}

// OFFSET: 0x00575353
// FUNCTION: fn_07809
CPCBattleMercenary::operator tagDBData()
{
	tagDBData data;
	data.m_Call = 1;
	this->GetTypicalJobInfo(JOB_ARCHER, data.m_arch);
	this->GetTypicalJobInfo(JOB_SPEARMAN, data.m_spear);
	this->GetTypicalJobInfo(JOB_SWORDMAN, data.m_sword);
	return data;
}
