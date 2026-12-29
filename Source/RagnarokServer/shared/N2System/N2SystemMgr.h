

#ifndef _N2SYSTEMMGR_H
#define _N2SYSTEMMGR_H


class N2SystemMgr  
{
	private:
		static N2SystemMgr* m_cpSelf;
		bool m_bOK;

	private:
		bool Create(void);
		void Destory(void);


	public:
		const bool isOK(void) const;

	public:
		//static N2SystemMgr* GetObj(void);
		static bool CreateInstance(void);
		static void DestoryInstance(void);
		friend inline N2SystemMgr* InstanceN2SystemMgr(void){ return m_cpSelf; };

	private:
		N2SystemMgr(void);
		virtual ~N2SystemMgr(void);

};

#endif