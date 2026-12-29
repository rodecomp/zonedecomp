// CSKcastingTMvar: a player's casting time modifiers (SKcastingTMvar.cpp, base build PDB): items that add an amount
// or a permill to a skill's casting time, each from a source (skill, status, item) and applying to the skills its
// CApply accepts. Parameter names are ours.
#pragma once
#include <vector>
#include <memory>
#include "AegisBuilds.h"

namespace SKcastingTMvarStuff
{
	enum enumIDENTITY
	{
		IDENTITY_NONE = 0,
		IDENTITY_SKILL = 1,
		IDENTITY_EFST = 2,
		IDENTITY_ITEM = 3,
	};

	class CIdentity
	{
public:
		enumIDENTITY m_Kind;
		int m_ID;
		// OFFSET: 0x00534FAB
		// FUNCTION: fn_06540
		bool operator==(const CIdentity& in_rhs) const
		{
			return m_Kind == in_rhs.m_Kind && m_ID == in_rhs.m_ID;
		}
		CIdentity(const enumIDENTITY in_Kind, const int in_ID) : m_Kind(in_Kind), m_ID(in_ID) {}
		virtual ~CIdentity() {}
	};

	// which skills an item applies to (CSKCastingApplyObjMgr's appliers)
	class CApply
	{
public:
		virtual bool operator()(const int in_SKID) const = 0;
		CApply() {}
		virtual ~CApply() {}
	};

	class CItem
	{
	public:
		CIdentity m_Identity;
		const CApply* m_cpApply;
		int m_Value;
		int m_RefCount;  // +0x18, name ours: how many of the same item give it (IDENTITY_ITEM only)

		// OFFSET: 0x0043F371
		// FUNCTION: fn_02008
		CItem(CIdentity in_Identity, const CApply* in_cpApply, int in_Value)
			: m_Identity(in_Identity), m_cpApply(in_cpApply), m_Value(in_Value)
			, m_RefCount(1)
		{
		}
		virtual ~CItem() {}
	};

	class CAmount
	{
public:
		virtual int Get(const int in_SKID) const;
		virtual void Add(const std::tr1::shared_ptr<CItem>& in_Item);
		void Remove(const CIdentity& in_Identity);
		void Init();
		CAmount() {}
		virtual ~CAmount();
protected:
		std::vector<std::tr1::shared_ptr<CItem> > m_Amounts;
	};

	class CPermill : public CAmount
	{
public:
		virtual void Add(const std::tr1::shared_ptr<CItem>& in_Item);
		virtual int Get(const int in_SKID) const;
		// OFFSET: 0x00534DAD
		// FUNCTION: fn_06533
		CPermill() {}
		// OFFSET: 0x00534F06
		// FUNCTION: fn_06538
		virtual ~CPermill() {}
	};
}

class CSKcastingTMvar
{
public:
	virtual int Get(const int in_castingTM, const int in_SKID);
	CSKcastingTMvar();
	virtual ~CSKcastingTMvar();

	SKcastingTMvarStuff::CAmount m_Amount;
	SKcastingTMvarStuff::CPermill m_Permill;
};
