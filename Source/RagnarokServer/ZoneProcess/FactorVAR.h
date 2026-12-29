// FactorVAR: a player's factor variables (FactorVAR.cpp, base build PDB): values kept per index, summed, maxed or
// counted, and histories of values by the source that set them. Parameter names are ours.
// Their destructors are virtual through Fvar and written without the word (this goes on the stack, as in the base build).
#pragma once
#include "AegisBuilds.h"
#include <map>
#include <vector>
#include <utility>
#include <tuple>

namespace FactorVAR
{
	class Fvar
	{
public:
		virtual void Init() = 0;
		Fvar() {}
		virtual ~Fvar() {}
	};

	class INDvar : public Fvar
	{
public:
		int operator()(const int in_Ind) const;
		void Set(const int in_Ind, const int in_Value);
		virtual void Init() { m_Tbl.clear(); }
		INDvar() {}
		~INDvar() {}
private:
		std::map<int, int> m_Tbl;
	};

	// ASB7's variables of the item options. The ..._Restrict ones keep the whole sum and cut it when it is read: not under
	// a negative limit, not over a positive one; 0 is no limit (the limit is [ITEM] "Option Restrictions")
	class INDvar_Restrict : public Fvar
	{
	public:
		// OFFSET: 0x006849C2
		// FUNCTION: fn_16121
		INDvar_Restrict() : m_Limit(0) {}
		// OFFSET: 0x0068586D
		// FUNCTION: fn_16148
		virtual ~INDvar_Restrict() {}
		// OFFSET: 0x0068604A
		// FUNCTION: fn_16188
		virtual void Init() { m_Tbl.clear(); }
		int operator()(const int in_Ind) const;  // 0x47980f
		void Set(const int in_Ind, const int in_Value);  // 0x47a0b9
		void SetLimit(const int in_Limit) { m_Limit = in_Limit; }

	private:
		int m_Limit;
		std::map<int, int> m_Tbl;
	};

	class NonKeySUMvar : public Fvar
	{
	public:
		NonKeySUMvar() : m_Sum(0) {}
		virtual ~NonKeySUMvar() {}
		virtual void Init() { m_Sum = 0; }
		int operator()() const { return m_Sum; }
		void Set(const int in_Value);  // 0x4371a1

	private:
		int m_Sum;
	};

	class NonKeySUMvar_Restrict : public Fvar
	{
	public:
		// OFFSET: 0x00684B1B
		// FUNCTION: fn_16127
		NonKeySUMvar_Restrict() : m_Sum(0), m_Limit(0) {}
		virtual ~NonKeySUMvar_Restrict() {}
		// OFFSET: 0x00686052
		// FUNCTION: fn_16189
		virtual void Init() { m_Sum = 0; }
		int operator()() const;  // 0x47989a
		void Set(const int in_Value);
		void SetLimit(const int in_Limit) { m_Limit = in_Limit; }

	private:
		int m_Sum;
		int m_Limit;
	};

	class NonKeySUMvarArray : public Fvar
	{
	public:
		NonKeySUMvarArray() {}
		virtual ~NonKeySUMvarArray() {}
		virtual void Init() { m_Tbl.clear(); }
		int operator()(const int in_Ind) const;
		void Set(const int in_Ind, const int in_Value);

	private:
		std::map<int, int> m_Tbl;
	};

	class NonKeySUMvarArray_Restrict : public Fvar
	{
	public:
		NonKeySUMvarArray_Restrict() : m_Limit(0) {}
		virtual ~NonKeySUMvarArray_Restrict() {}
		virtual void Init() { m_Tbl.clear(); }
		int operator()(const int in_Ind);  // 0x47985e
		void Set(const int in_Ind, const int in_Value);
		void SetLimit(const int in_Limit) { m_Limit = in_Limit; }

	private:
		std::map<int, int> m_Tbl;
		int m_Limit;
	};

	class SUMvar : public Fvar
	{
public:
		int operator()() const { return m_Sum; }
		void Set(const int in_Ind, const int in_Value);
		virtual void Init() { m_Tbl.clear(); m_Sum = 0; }
		SUMvar() : m_Sum(0) {}
		~SUMvar() {}
		void Reset(const int in_Ind);  // 0x479a5a
private:
		std::map<int, int> m_Tbl;
		int m_Sum;
	};

	class MAXvar : public Fvar
	{
public:
		int operator()() const { return m_Max; }
		void Set(const int in_Ind, const int in_Value);
		void Reset(const int in_Ind);
		virtual void Init() { m_Tbl.clear(); m_Max = 0; }
		MAXvar() : m_Max(0) {}
		~MAXvar() {}
private:
		std::map<int, int> m_Tbl;
		int m_Max;
	};

	// ASB6 has a MAXvar's twin that keeps the smallest value (constructor 0x5fa407, Set 0x4377c5); the name is ours
	class MINvar : public Fvar
	{
public:
		int operator()() const { return m_Min; }
		bool IsSet() const { return !m_Tbl.empty(); }  // name ours: ASB7's readers ask this, a value of 0 counts
		int GetCount() const { return m_Tbl.size(); }  // name ours
		void Set(const int in_Ind, const int in_Value);
		void Reset(const int in_Ind);
		virtual void Init() { m_Tbl.clear(); m_Min = 0; }
		MINvar() : m_Min(0) {}
		~MINvar() {}
private:
		std::map<int, int> m_Tbl;
		int m_Min;
	};

	class BOOLvar : public Fvar
	{
public:
		bool operator()() const { return m_RefCnt != 0; }  // base compares with 0 at all nine call sites
		void Set(const int in_Ind);
		void Reset(const int in_Ind);
		virtual void Init() { m_Tbl.clear(); m_RefCnt = 0; }
		BOOLvar() : m_RefCnt(0) {}
		~BOOLvar() {}
private:
		std::map<int, int> m_Tbl;
		int m_RefCnt;
	};

	class INDHISTORYvar : public Fvar
	{
public:
		struct tagData
		{
			int history;
			int value;
			tagData(const int in_history, const int in_value) : history(in_history), value(in_value) {}
		};
		virtual void Init();
		void Set(const int in_Ind, const int in_History, const int in_Value);
		void Reset(const int in_Ind, const int in_History);
		std::pair<bool, int> operator()(const int in_Ind) const;
		INDHISTORYvar() {}
		~INDHISTORYvar() {}
private:
		std::map<int, std::vector<tagData> > m_Tbl;
	};

	class INDMAXHISTORYvar : public Fvar
	{
public:
		struct tagData
		{
			struct tagHistory
			{
				int HistoryFactor;
				int Value;
				tagHistory(const int in_HistoryFactor, const int in_Value) : HistoryFactor(in_HistoryFactor), Value(in_Value) {}
			};
			int Max;
			std::vector<tagHistory> History;
		};
		virtual void Init() { m_Tbl.clear(); }
		void Set(const int in_Ind, const int in_HistoryFactor, const int in_Value);
		void Reset(const int in_Ind, const int in_HistoryFactor);
		int operator()(const int in_Ind) const;
		INDMAXHISTORYvar() {}
		~INDMAXHISTORYvar() {}
private:
		std::map<int, tagData> m_Tbl;
	};

	class INDMINHISTORYvar : public Fvar
	{
public:
		class lcData
		{
		public:
			class lcHistory
			{
			public:
				int m_Factor;
				int m_Value;
				lcHistory(const int in_Factor, const int in_Value) : m_Factor(in_Factor), m_Value(in_Value) {}
				virtual ~lcHistory() {}
				bool operator==(const lcHistory& in_rhs) const { return m_Factor == in_rhs.m_Factor; }
			};
			int m_Min;
			std::vector<lcHistory> m_History;
			lcData() {}
			virtual ~lcData() {}
		};
		virtual void Init() { m_Tbl.clear(); }
		void Set(const int in_Ind, const int in_Factor, const int in_Value);
		void Reset(const int in_Ind, const int in_Factor);
		int operator()(const int in_Ind) const;
		INDMINHISTORYvar() {}
		virtual ~INDMINHISTORYvar() {}
private:
		std::map<int, lcData> m_Tbl;
	};

	class HISTORYvar : public Fvar
	{
public:
		struct tagHistory
		{
			int HistoryFactor;
			int Value;
			tagHistory(const int in_HistoryFactor, const int in_Value) : HistoryFactor(in_HistoryFactor), Value(in_Value) {}
		};
		std::pair<bool, int> operator()() const;
		void Set(const int in_HistoryFactor, const int in_Value);
		void Reset(const int in_HistoryFactor);
		virtual void Init() { m_History.clear(); m_Value = 0; }
		HISTORYvar() {}
		~HISTORYvar() {}
private:
		std::vector<tagHistory> m_History;
		int m_Value;
	};

	class SUMHISTORYvar : public Fvar
	{
public:
		struct tagHistory
		{
			int HistoryFactor;
			int Value;
			tagHistory(const int in_HistoryFactor, const int in_Value) : HistoryFactor(in_HistoryFactor), Value(in_Value) {}
		};
		int operator()() const { return m_Value; }
		void Set(const int in_HistoryFactor, const int in_Value);
		void Reset(const int in_HistoryFactor);
		virtual void Init();
		// OFFSET: 0x004794E6
		// FUNCTION: fn_03504
		SUMHISTORYvar() {}
		// OFFSET: 0x00479641
		// FUNCTION: fn_03510
		~SUMHISTORYvar() {}

		std::vector<tagHistory> m_History;
		int m_Value;
	};

	// ASB7's (Set 0x47a0db, Reset 0x479ce6): the largest of the values in effect; a source may be in it more than once
	class MAXHISTORYvar : public Fvar
	{
	public:
		class lcHistory
		{
		public:
			int m_Factor;
			int m_Value;
			lcHistory(const int in_Factor, const int in_Value) : m_Factor(in_Factor), m_Value(in_Value) {}
			virtual ~lcHistory() {}
			bool operator==(const lcHistory& in_other) const { return m_Factor == in_other.m_Factor; }
		};

		// OFFSET: 0x006849FB
		// FUNCTION: fn_16122
		MAXHISTORYvar() : m_Max(0) {}
		// OFFSET: 0x00479A49
		// FUNCTION: fn_03532
		virtual void Init() { m_History.clear(); m_Max = 0; }
		virtual ~MAXHISTORYvar() {}
		int operator()() const { return m_Max; }
		void Set(const int in_Factor, const int in_Value);
		void Reset(const int in_Factor);

	private:
		std::vector<lcHistory> m_History;
		int m_Max;
	};

	class INDSUMHISTORYvar : public Fvar
	{
public:
		virtual void Init() { m_Tbl.clear(); }
		void Set(const int in_Ind, const int in_HistoryFactor, const int in_Value);
		void Reset(const int in_Ind, const int in_HistoryFactor);
		int operator()(const int in_Ind) const;
		INDSUMHISTORYvar() {}
		~INDSUMHISTORYvar() {}
private:
		std::map<int, SUMHISTORYvar> m_Tbl;
	};

	// the passive skills' HP/SP recovery: (skill, time, value) entries, the best value per time in effect
	class PassiveSKHPSPRecovery : public Fvar
	{
public:
		// OFFSET: 0x00686057
		// FUNCTION: fn_16190
		virtual void Init() { m_Tbl.clear(); m_Time = 0; m_Value = 0; }
		void Set(const int in_SKID, const int in_Time, const int in_Value);
		void Reset(const int in_SKID);
		int GetTime() const { return m_Time; }
		int GetValue() const { return m_Value; }
private:
		void Evaluation();
public:
		// OFFSET: 0x00684B4D
		// FUNCTION: fn_16128
		PassiveSKHPSPRecovery() {}
		~PassiveSKHPSPRecovery() {}
private:

		int m_Time;
		int m_Value;
		std::vector<std::tr1::tuple<int, int, int> > m_Tbl;
	};
}
