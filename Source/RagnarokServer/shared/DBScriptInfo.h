#ifndef	__DBSCRIPTINFO
#define	__DBSCRIPTINFO

//	DBScriptInfo
//	======

//	

//	Revision History
//2002年7月4日unwook修改源编码风格 
//01年12月28日neolith bunriham在现有CCharacter 


//typedef 	DBScriptInfoIterator;

class	CDBScriptInfo {
	public:
						CDBScriptInfo();
		virtual			~CDBScriptInfo();
        BOOL            Load(const char *fileName);
        const char *	Search(const char * type);

	protected:
        map<string, string>    m_map;
};


#endif // __DBSCRIPTINFO
