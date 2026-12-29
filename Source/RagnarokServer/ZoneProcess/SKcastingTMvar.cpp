// CSKcastingTMvar and its amount and permill lists (base build: SKcastingTMvar.obj).
#include <algorithm>
#include <functional>
#include <stdlib.h>
#include "SKcastingTMvar.h"
#include "NCriticalErrorLog.h"
#include "AegisChanges.h"

// OFFSET: 0x00534DE6
// FUNCTION: fn_06534
CSKcastingTMvar::CSKcastingTMvar()
{
}

// OFFSET: 0x00534F48
// FUNCTION: fn_06539
CSKcastingTMvar::~CSKcastingTMvar()
{
}

// OFFSET: 0x00535232
// FUNCTION: fn_06548
int CSKcastingTMvar::Get(const int in_castingTM, const int in_SKID)
{
	int castingTM = (m_Amount.Get(in_SKID) + in_castingTM < 0) ? 0 : m_Amount.Get(in_SKID) + in_castingTM;
	return (int)(castingTM * (m_Permill.Get(in_SKID) + 1000) / 1000.0);
}

namespace SKcastingTMvarStuff
{
	namespace
	{
		// an item from the given source
		class ItemCompareFunctor : public std::binary_function<std::tr1::shared_ptr<CItem>, CIdentity, bool>
		{
		public:
			bool operator()(const std::tr1::shared_ptr<CItem>& in_Item, const CIdentity& in_Identity) const
			{
				return in_Item->m_Identity == in_Identity;
			}
		};

		// collects the values of the items that apply to a skill
		struct APPLYfunctor
		{
			std::vector<int>* m_ActiveDatas;
			int m_SKID;
			void operator()(const std::tr1::shared_ptr<CItem>& in_Item)
			{
				if ((*in_Item->m_cpApply)(m_SKID))
					m_ActiveDatas->push_back(in_Item->m_Value);
			}
			APPLYfunctor(std::vector<int>& io_ActiveDatas, const int in_SKID)
				: m_ActiveDatas(&io_ActiveDatas), m_SKID(in_SKID)
			{
			}
		};
	}

	// OFFSET: 0x00534EB2
	// FUNCTION: fn_06537
	CAmount::~CAmount()
	{
		m_Amounts.clear();
	}

	// OFFSET: 0x00535288
	// FUNCTION: fn_06549
	void CAmount::Init()
	{
		m_Amounts.clear();
	}

	// OFFSET: 0x00535066
	// FUNCTION: fn_06544
	void CAmount::Add(const std::tr1::shared_ptr<CItem>& in_Item)
	{
		std::vector<std::tr1::shared_ptr<CItem> >::iterator iter;
		iter = std::find_if(m_Amounts.begin(), m_Amounts.end(),
			std::binder2nd<ItemCompareFunctor>(ItemCompareFunctor(), in_Item->m_Identity));
		if (iter != m_Amounts.end())
		{
			// a second item with the same script counts, it no longer adds its value (0x4e7fc1)
			if (in_Item->m_Identity.m_Kind == IDENTITY_ITEM)
				++(*iter)->m_RefCount;
			else
				(*iter)->m_Value += in_Item->m_Value;
		}
		else
			m_Amounts.push_back(in_Item);
	}

	// OFFSET: 0x00535290
	// FUNCTION: fn_06550
	void CAmount::Remove(const CIdentity& in_Identity)
	{
		if (in_Identity.m_Kind == IDENTITY_ITEM)
		{
			std::vector<std::tr1::shared_ptr<CItem> >::iterator item = std::find_if(m_Amounts.begin(), m_Amounts.end(),
				std::binder2nd<ItemCompareFunctor>(ItemCompareFunctor(), in_Identity));
			if (item != m_Amounts.end())
			{
				--(*item)->m_RefCount;
				if ((*item)->m_RefCount <= 0)
					m_Amounts.erase(item);
			}
			return;
		}
		std::vector<std::tr1::shared_ptr<CItem> >::iterator iter = m_Amounts.begin();
		do
		{
			iter = std::find_if(iter, m_Amounts.end(), std::binder2nd<ItemCompareFunctor>(ItemCompareFunctor(), in_Identity));
			if (iter == m_Amounts.end())
				return;
			iter = m_Amounts.erase(iter);
		} while (iter != m_Amounts.end());
	}

	// The sum's loop is inline code, not Get's own: a loop of Get's own with APPLYfunctor's 8-byte temporaries gives Get
	// an alignment need (GLOSSARY) and an `and esp,-8` frame; the base build's Get has none (__EH_prolog3)
	inline void AddAll(int& io_Sum, std::vector<int>& in_Datas)
	{
		for (std::vector<int>::iterator iter = in_Datas.begin(); iter != in_Datas.end(); ++iter)
			io_Sum += *iter;
	}

	// OFFSET: 0x00535154
	// FUNCTION: fn_06546
	int CAmount::Get(const int in_SKID) const
	{
		int sum = 0;
		std::vector<int> datas;
		std::for_each(m_Amounts.begin(), m_Amounts.end(), APPLYfunctor(datas, in_SKID));
		AddAll(sum, datas);
		return sum;
	}

	// OFFSET: 0x005351AE
	// FUNCTION: fn_06547
	int CPermill::Get(const int in_SKID) const
	{
		std::vector<int> datas;
		std::for_each(m_Amounts.begin(), m_Amounts.end(), APPLYfunctor(datas, in_SKID));
		std::vector<int>::iterator maxIter, minIter;
		maxIter = std::max_element(datas.begin(), datas.end());
		minIter = std::min_element(datas.begin(), datas.end());
		int plus = (maxIter != datas.end() && *maxIter > 0) ? *maxIter : 0;
		int minus = (minIter != datas.end() && *minIter < 0) ? *minIter : 0;
		return plus + minus;
	}

	// OFFSET: 0x005350E7
	// FUNCTION: fn_06545
	void CPermill::Add(const std::tr1::shared_ptr<CItem>& in_Item)
	{
		if (abs(in_Item->m_Value) > 1000)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("SKcastingTMvar.cpp", 154,
				"\xbc\xf6\xc4\xa1\xb0\xaa\xc0\xc7 \xc0\xfd\xb4\xeb\xb0\xaa\xc0\xcc 1000 \xba\xb8\xb4\xd9 \xc4\xbf\xbc\xad\xb4\xc2 \xbe\xca\xb5\xcb\xb4\xcf\xb4\xd9.(%d)",
				in_Item->m_Value);
			NCriticalErrorLog::GetObj()->WriteFmt("SKcastingTMvar.cpp", 155, "Kind(%d) ID(%d)", in_Item->m_Identity.m_Kind,
				in_Item->m_Identity.m_ID);
			return;
		}
		CAmount::Add(in_Item);
	}
}
