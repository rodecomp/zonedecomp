// FactorVAR's variables (base build: FactorVAR.obj).
#include <algorithm>
#include <numeric>
#include "FactorVAR.h"

namespace FactorVAR
{
	namespace
	{
		// a history by its factor
		template <class T> struct HistoryFactorIs
		{
			int m_Factor;
			explicit HistoryFactorIs(const int in_Factor) : m_Factor(in_Factor) {}
			bool operator()(const T& in_History) const { return in_History.HistoryFactor == m_Factor; }
		};

		struct HistoryIs
		{
			int m_History;
			explicit HistoryIs(const int in_History) : m_History(in_History) {}
			bool operator()(const INDHISTORYvar::tagData& in_Data) const { return m_History == in_Data.history; }
		};
	}

	// FOLDED: fn_03528
	bool INDMAXHISTORYvarCompare(const INDMAXHISTORYvar::tagData::tagHistory& in_lhs,
		const INDMAXHISTORYvar::tagData::tagHistory& in_rhs)
	{
		return in_lhs.Value < in_rhs.Value;
	}

	// MAXvar's comparison (identical to INDMAXHISTORYvarCompare: the base build's ICF keeps that one's name)
	// OFFSET: 0x00479A0E
	// FUNCTION: fn_03528
	static bool MAXvarCompare(const std::pair<const int, int>& in_lhs, const std::pair<const int, int>& in_rhs)
	{
		return in_lhs.second < in_rhs.second;
	}

	// OFFSET: 0x0047977F
	// FUNCTION: fn_03516
	int INDvar::operator()(const int in_Ind) const
	{
		std::map<int, int>::const_iterator iter = m_Tbl.find(in_Ind);
		if (iter == m_Tbl.end())
			return 0;
		return iter->second;
	}

	// OFFSET: 0x0047A097
	// FUNCTION: fn_03550
	void INDvar::Set(const int in_Ind, const int in_Value)
	{
		m_Tbl[in_Ind] += in_Value;
	}

	static inline int Restrict(const int in_Limit, const int in_Value)
	{
		if (in_Limit < 0)
			return in_Limit > in_Value ? in_Limit : in_Value;
		if (in_Limit > 0)
			return in_Limit < in_Value ? in_Limit : in_Value;
		return in_Value;
	}

	// OFFSET: 0x0047980F
	// FUNCTION: fn_03519
	int INDvar_Restrict::operator()(const int in_Ind) const
	{
		std::map<int, int>::const_iterator iter = m_Tbl.find(in_Ind);
		if (iter == m_Tbl.end())
			return 0;
		return Restrict(m_Limit, iter->second);
	}

	// OFFSET: 0x0047A0B9
	// FUNCTION: fn_03551
	void INDvar_Restrict::Set(const int in_Ind, const int in_Value)
	{
		m_Tbl[in_Ind] += in_Value;
	}

	// OFFSET: 0x004371A1
	// FUNCTION: fn_01715
	void NonKeySUMvar::Set(const int in_Value)
	{
		m_Sum += in_Value;
	}

	// OFFSET: 0x0047989A
	// FUNCTION: fn_03521
	int NonKeySUMvar_Restrict::operator()() const
	{
		return Restrict(m_Limit, m_Sum);
	}

	void NonKeySUMvar_Restrict::Set(const int in_Value)
	{
		m_Sum += in_Value;
	}

	// OFFSET: 0x0056B375
	// FUNCTION: fn_07552
	int NonKeySUMvarArray::operator()(const int in_Ind) const
	{
		std::map<int, int>::const_iterator iter = m_Tbl.find(in_Ind);
		if (iter == m_Tbl.end())
			return 0;
		return iter->second;
	}

	// FOLDED: fn_03550
	void NonKeySUMvarArray::Set(const int in_Ind, const int in_Value)
	{
		m_Tbl[in_Ind] += in_Value;
	}

	int NonKeySUMvarArray_Restrict::operator()(const int in_Ind)
	{
		return Restrict(m_Limit, m_Tbl[in_Ind]);
	}

	void NonKeySUMvarArray_Restrict::Set(const int in_Ind, const int in_Value)
	{
		m_Tbl[in_Ind] += in_Value;
	}

	// OFFSET: 0x0047A273
	// FUNCTION: fn_03557
	void SUMvar::Set(const int in_Ind, const int in_Value)
	{
		m_Sum -= m_Tbl[in_Ind];
		m_Tbl[in_Ind] = in_Value;
		m_Sum += in_Value;
	}
	// FOLDED: fn_03533
	void SUMvar::Reset(const int in_Ind)
	{
		std::map<int, int>::iterator iter = m_Tbl.find(in_Ind);
		if (iter == m_Tbl.end())
			return;
		m_Sum -= iter->second;
		m_Tbl.erase(iter);
	}


	// OFFSET: 0x0047A138
	// FUNCTION: fn_03553
	void MAXvar::Set(const int in_Ind, const int in_Value)
	{
		m_Tbl[in_Ind] = in_Value;
		std::map<int, int>::iterator iter;
		iter = std::max_element(m_Tbl.begin(), m_Tbl.end(), MAXvarCompare);
		m_Max = (iter != m_Tbl.end()) ? iter->second : 0;
	}

	// OFFSET: 0x00479D65
	// FUNCTION: fn_03540
	void MAXvar::Reset(const int in_Ind)
	{
		std::map<int, int>::iterator iter;
		iter = m_Tbl.find(in_Ind);
		if (iter == m_Tbl.end())
			return;
		m_Tbl.erase(in_Ind);
		iter = std::max_element(m_Tbl.begin(), m_Tbl.end(), MAXvarCompare);
		m_Max = (iter != m_Tbl.end()) ? iter->second : 0;
	}

	// OFFSET: 0x0047A188
	// FUNCTION: fn_03554
	void MINvar::Set(const int in_Ind, const int in_Value)
	{
		m_Tbl[in_Ind] = in_Value;
		std::map<int, int>::iterator iter;
		iter = std::min_element(m_Tbl.begin(), m_Tbl.end(), MAXvarCompare);
		m_Min = (iter != m_Tbl.end()) ? iter->second : 0;
	}

	// OFFSET: 0x00479DC3
	// FUNCTION: fn_03541
	void MINvar::Reset(const int in_Ind)
	{
		m_Tbl.erase(in_Ind);
		std::map<int, int>::iterator iter;
		iter = std::min_element(m_Tbl.begin(), m_Tbl.end(), MAXvarCompare);
		m_Min = (iter != m_Tbl.end()) ? iter->second : 0;
	}

	// OFFSET: 0x00479E90
	// FUNCTION: fn_03544
	void BOOLvar::Set(const int in_Ind)
	{
		++m_Tbl[in_Ind];
		++m_RefCnt;
	}

	// OFFSET: 0x00479A5A
	// FUNCTION: fn_03533
	void BOOLvar::Reset(const int in_Ind)
	{
		std::map<int, int>::iterator iter;
		iter = m_Tbl.find(in_Ind);
		if (iter == m_Tbl.end())
			return;
		m_RefCnt -= iter->second;
		m_Tbl.erase(iter);
	}

	void INDHISTORYvar::Init()
	{
		m_Tbl.clear();
	}

	// OFFSET: 0x00479EE0
	// FUNCTION: fn_03546
	void INDHISTORYvar::Set(const int in_Ind, const int in_History, const int in_Value)
	{
		m_Tbl[in_Ind].push_back(tagData(in_History, in_Value));
	}

	// OFFSET: 0x00479AE6
	// FUNCTION: fn_03535
	void INDHISTORYvar::Reset(const int in_Ind, const int in_History)
	{
		std::map<int, std::vector<tagData> >::iterator iter = m_Tbl.find(in_Ind);
		if (iter == m_Tbl.end())
			return;
		std::vector<tagData>& datas = iter->second;
		std::vector<tagData>::iterator dataIter = std::find_if(datas.begin(), datas.end(), HistoryIs(in_History));
		if (dataIter != datas.end())
			datas.erase(dataIter);
	}

	// OFFSET: 0x0047971C
	// FUNCTION: fn_03515
	std::pair<bool, int> INDHISTORYvar::operator()(const int in_Ind) const
	{
		std::map<int, std::vector<tagData> >::const_iterator iter = m_Tbl.find(in_Ind);
		if (iter == m_Tbl.end())
			return std::pair<bool, int>(false, 0);
		return (iter->second.begin() == iter->second.end()) ? std::pair<bool, int>(false, 0)
		                                                    : std::pair<bool, int>(true, iter->second.back().value);
	}

	// OFFSET: 0x00479F15
	// FUNCTION: fn_03547
	void INDMAXHISTORYvar::Set(const int in_Ind, const int in_HistoryFactor, const int in_Value)
	{
		tagData& data = m_Tbl[in_Ind];
		tagData::tagHistory history(in_HistoryFactor, in_Value);
		std::vector<tagData::tagHistory>::iterator iter = std::find_if(data.History.begin(), data.History.end(),
			HistoryFactorIs<tagData::tagHistory>(in_HistoryFactor));
		if (iter != data.History.end())
			iter->Value = in_Value;
		else
			data.History.push_back(history);
		iter = std::max_element(data.History.begin(), data.History.end(), INDMAXHISTORYvarCompare);
		data.Max = (iter == data.History.end()) ? 0 : iter->Value;
	}

	// OFFSET: 0x00479B37
	// FUNCTION: fn_03536
	void INDMAXHISTORYvar::Reset(const int in_Ind, const int in_HistoryFactor)
	{
		std::map<int, tagData>::iterator tblIter = m_Tbl.find(in_Ind);
		if (tblIter == m_Tbl.end())
			return;
		tagData& data = tblIter->second;
		std::vector<tagData::tagHistory>::iterator iter = std::find_if(data.History.begin(), data.History.end(),
			HistoryFactorIs<tagData::tagHistory>(in_HistoryFactor));
		if (iter != data.History.end())
			data.History.erase(iter);
		iter = std::max_element(data.History.begin(), data.History.end(), INDMAXHISTORYvarCompare);
		data.Max = (iter == data.History.end()) ? 0 : iter->Value;
	}

	// FOLDED: fn_03516
	int INDMAXHISTORYvar::operator()(const int in_Ind) const
	{
		std::map<int, tagData>::const_iterator iter = m_Tbl.find(in_Ind);
		if (iter == m_Tbl.end())
			return 0;
		return iter->second.Max;
	}

	// OFFSET: 0x00479A22
	// FUNCTION: fn_03529
	bool INDMINHISTORYvarCmp(const INDMINHISTORYvar::lcData::lcHistory& in_lhs,
		const INDMINHISTORYvar::lcData::lcHistory& in_rhs)
	{
		return in_lhs.m_Value < in_rhs.m_Value;
	}

	// OFFSET: 0x00479FB0
	// FUNCTION: fn_03548
	void INDMINHISTORYvar::Set(const int in_Ind, const int in_Factor, const int in_Value)
	{
		lcData& data = m_Tbl[in_Ind];
		lcData::lcHistory history(in_Factor, in_Value);
		std::vector<lcData::lcHistory>::iterator iter = std::find(data.m_History.begin(), data.m_History.end(), history);
		if (iter != data.m_History.end())
			iter->m_Value = in_Value;
		else
			data.m_History.push_back(history);
		iter = std::min_element(data.m_History.begin(), data.m_History.end(), INDMINHISTORYvarCmp);
		data.m_Min = (iter == data.m_History.end()) ? 0 : iter->m_Value;
	}

	// OFFSET: 0x00479BE0
	// FUNCTION: fn_03537
	void INDMINHISTORYvar::Reset(const int in_Ind, const int in_Factor)
	{
		std::map<int, lcData>::iterator tblIter = m_Tbl.find(in_Ind);
		if (tblIter == m_Tbl.end())
			return;
		lcData& data = tblIter->second;
		std::vector<lcData::lcHistory>::iterator iter =
			std::find(data.m_History.begin(), data.m_History.end(), lcData::lcHistory(in_Factor, 0));
		if (iter != data.m_History.end())
			data.m_History.erase(iter);
		iter = std::min_element(data.m_History.begin(), data.m_History.end(), INDMINHISTORYvarCmp);
		data.m_Min = (iter == data.m_History.end()) ? 0 : iter->m_Value;
	}

	int INDMINHISTORYvar::operator()(const int in_Ind) const
	{
		std::map<int, lcData>::const_iterator iter = m_Tbl.find(in_Ind);
		if (iter == m_Tbl.end())
			return 0;
		return iter->second.m_Min;
	}

	// OFFSET: 0x004796E7
	// FUNCTION: fn_03514
	std::pair<bool, int> HISTORYvar::operator()() const
	{
		return m_History.empty() ? std::pair<bool, int>(false, 0) : std::pair<bool, int>(true, m_Value);
	}

	// OFFSET: 0x00479EB6
	// FUNCTION: fn_03545
	void HISTORYvar::Set(const int in_HistoryFactor, const int in_Value)
	{
		m_History.push_back(tagHistory(in_HistoryFactor, in_Value));
		m_Value = in_Value;
	}

	// OFFSET: 0x00479A9B
	// FUNCTION: fn_03534
	void HISTORYvar::Reset(const int in_HistoryFactor)
	{
		std::vector<tagHistory>::iterator iter = std::find_if(m_History.begin(), m_History.end(),
			HistoryFactorIs<tagHistory>(in_HistoryFactor));
		if (iter == m_History.end())
			return;
		m_History.erase(iter);
		m_Value = m_History.empty() ? 0 : m_History.back().Value;
	}

	namespace
	{
		// the histories' sum: a history holding the sum of the values
		struct SUMHISTORYvarAdd
		{
			SUMHISTORYvar::tagHistory operator()(const SUMHISTORYvar::tagHistory& in_lhs,
				const SUMHISTORYvar::tagHistory& in_rhs) const
			{
				return SUMHISTORYvar::tagHistory(0, in_lhs.Value + in_rhs.Value);
			}
		};
	}

	// OFFSET: 0x00479A36
	// FUNCTION: fn_03530
	void SUMHISTORYvar::Init()
	{
		m_History.clear();
		m_Value = 0;
	}

	// OFFSET: 0x0047A230
	// FUNCTION: fn_03556
	void SUMHISTORYvar::Set(const int in_HistoryFactor, const int in_Value)
	{
		m_History.push_back(tagHistory(in_HistoryFactor, in_Value));
		m_Value = std::accumulate(m_History.begin(), m_History.end(), tagHistory(0, 0), SUMHISTORYvarAdd()).Value;
	}

	// OFFSET: 0x00479E3C
	// FUNCTION: fn_03543
	void SUMHISTORYvar::Reset(const int in_HistoryFactor)
	{
		std::vector<tagHistory>::iterator iter = std::find_if(m_History.begin(), m_History.end(),
			HistoryFactorIs<tagHistory>(in_HistoryFactor));
		if (iter == m_History.end())
			return;
		m_History.erase(iter);
		m_Value = std::accumulate(m_History.begin(), m_History.end(), tagHistory(0, 0), SUMHISTORYvarAdd()).Value;
	}

	struct MAXHISTORYvarLess
	{
		bool operator()(const MAXHISTORYvar::lcHistory& in_lhs, const MAXHISTORYvar::lcHistory& in_rhs) const
		{
			return in_lhs.m_Value < in_rhs.m_Value;
		}
	};

	// OFFSET: 0x0047A0DB
	// FUNCTION: fn_03552
	void MAXHISTORYvar::Set(const int in_Factor, const int in_Value)
	{
		m_History.push_back(lcHistory(in_Factor, in_Value));
		std::vector<lcHistory>::iterator iter = std::max_element(m_History.begin(), m_History.end(), MAXHISTORYvarLess());
		if (iter != m_History.end())
			m_Max = iter->m_Value;
	}

	// OFFSET: 0x00479CE6
	// FUNCTION: fn_03539
	void MAXHISTORYvar::Reset(const int in_Factor)
	{
		std::vector<lcHistory>::iterator iter = std::find(m_History.begin(), m_History.end(), lcHistory(in_Factor, 0));
		if (iter == m_History.end())
			return;
		m_History.erase(iter);
		iter = std::max_element(m_History.begin(), m_History.end(), MAXHISTORYvarLess());
		if (iter != m_History.end())
			m_Max = iter->m_Value;
		else
			m_Max = 0;
	}

	// OFFSET: 0x0047A06D
	// FUNCTION: fn_03549
	void INDSUMHISTORYvar::Set(const int in_Ind, const int in_HistoryFactor, const int in_Value)
	{
		m_Tbl[in_Ind].Set(in_HistoryFactor, in_Value);
	}

	// OFFSET: 0x00479CB2
	// FUNCTION: fn_03538
	void INDSUMHISTORYvar::Reset(const int in_Ind, const int in_HistoryFactor)
	{
		std::map<int, SUMHISTORYvar>::iterator iter = m_Tbl.find(in_Ind);
		if (iter != m_Tbl.end())
			iter->second.Reset(in_HistoryFactor);
	}

	// OFFSET: 0x004797DF
	// FUNCTION: fn_03518
	int INDSUMHISTORYvar::operator()(const int in_Ind) const
	{
		std::map<int, SUMHISTORYvar>::const_iterator iter = m_Tbl.lower_bound(in_Ind);
		if (iter == m_Tbl.end() || in_Ind < iter->first)
			return 0;
		return iter->second.m_Value;
	}

	// OFFSET: 0x004799CB
	// FUNCTION: fn_03527
	void PassiveSKHPSPRecovery::Evaluation()
	{
		m_Time = 0;
		m_Value = 0;
		float best = 0.0f;
		for (std::vector<std::tr1::tuple<int, int, int> >::iterator iter = m_Tbl.begin(); iter != m_Tbl.end(); ++iter)
		{
			const int time = std::tr1::get<1>(*iter);
			const int value = std::tr1::get<2>(*iter);
			const float rate = (float)value / time;
			if (rate > best)
			{
				m_Time = time;
				m_Value = value;
				best = rate;
			}
		}
	}

	// OFFSET: 0x0047A1D8
	// FUNCTION: fn_03555
	void PassiveSKHPSPRecovery::Set(const int in_SKID, const int in_Time, const int in_Value)
	{
		for (std::vector<std::tr1::tuple<int, int, int> >::iterator iter = m_Tbl.begin(); iter != m_Tbl.end(); ++iter)
		{
			if (std::tr1::get<0>(*iter) == in_SKID)
			{
				m_Tbl.erase(iter);
				break;
			}
		}
		m_Tbl.push_back(std::tr1::make_tuple(in_SKID, in_Time, in_Value));
		Evaluation();
	}

	// OFFSET: 0x00479E04
	// FUNCTION: fn_03542
	void PassiveSKHPSPRecovery::Reset(const int in_SKID)
	{
		for (std::vector<std::tr1::tuple<int, int, int> >::iterator iter = m_Tbl.begin(); iter != m_Tbl.end(); ++iter)
		{
			if (in_SKID == std::tr1::get<0>(*iter))
			{
				m_Tbl.erase(iter);
				Evaluation();
				return;
			}
		}
	}
}
