// The bargain sale's DB works and their completions (ASB6 only), part of NAsyncDBMgr.cpp: see BargainSaleADBWorks.h.
#define BARGAINSALE_C_ITID SQL_C_SLONG  // item numbers have 4 bytes

// OFFSET: 0x006C50B3
// FUNCTION: fn_17791
CBargainSaleItemInsertADBWork::CBargainSaleItemInsertADBWork()
	: NAsyncDBWork(TYPE_INSERT_BARGAIN_SALE), m_AID(0), m_ITID(0), m_Price(0), m_Count(0), m_StartTime(0), m_EndTime(0),
	  m_State(0), m_Result(BARGAINSALE_ADB_ERROR)
{
}

// OFFSET: 0x006C50FE
// FUNCTION: fn_17792
CBargainSaleItemInsertADBWork::~CBargainSaleItemInsertADBWork()
{
}

// 0x63fd6f
// OFFSET: 0x006C5297
// FUNCTION: fn_17795
void CBargainSaleItemInsertADBWork::Init(const unsigned long in_AID, const ITEMID in_ITID, const int in_Price,
	const int in_Count, const int in_StartTime, const int in_EndTime , const int in_State)
{
	this->NAsyncDBWork::Init(in_ITID);
	m_AID = in_AID;
	m_ITID = in_ITID;
	m_Price = in_Price;
	m_Count = in_Count;
	m_StartTime = in_StartTime;
	m_EndTime = in_EndTime;
	m_State = in_State;
}

// 0x63fda8
// OFFSET: 0x006C5162
// FUNCTION: fn_17794
bool CBargainSaleItemInsertADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, BARGAINSALE_C_ITID, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_ITID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_Price, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_Count, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_StartTime, 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_EndTime, 0, &cbInt);
	Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_State, 0, &cbInt);
	const SQLRETURN ret = Handler.ExecDirect("{ call usp_insert_bargainsale_item( ?, ?, ?, ?, ?, ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cbargainsaleiteminsertadbwork.cpp", 0x37, NULL);
		m_Result = BARGAINSALE_ADB_ERROR;
		return false;
	}
	m_Result = BARGAINSALE_ADB_SUCCESS;
	return true;
}

// OFFSET: 0x006C54B7
// FUNCTION: fn_17800
CBargainSaleItemUpdateADBWork::CBargainSaleItemUpdateADBWork()
	: NAsyncDBWork(TYPE_UPDATE_BARGAIN_SALE), m_ITID(0), m_Price(0), m_Count(0), m_StartTime(0), m_EndTime(0), m_State(0),
	  m_Result(BARGAINSALE_ADB_ERROR)
{
}

// OFFSET: 0x006C54FF
// FUNCTION: fn_17801
CBargainSaleItemUpdateADBWork::~CBargainSaleItemUpdateADBWork()
{
}

// 0x6401c7
// OFFSET: 0x006C5698
// FUNCTION: fn_17804
void CBargainSaleItemUpdateADBWork::Init(const ITEMID in_ITID, const int in_Price, const int in_Count,
	const int in_StartTime, const int in_EndTime, const int in_State)
{
	this->NAsyncDBWork::Init(in_ITID);
	m_ITID = in_ITID;
	m_Price = in_Price;
	m_Count = in_Count;
	m_StartTime = in_StartTime;
	m_EndTime = in_EndTime;
	m_State = in_State;
}

// 0x6401fc
// OFFSET: 0x006C5563
// FUNCTION: fn_17803
bool CBargainSaleItemUpdateADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, BARGAINSALE_C_ITID, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_ITID, 0, &cbInt);
	Handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_Price, 0, &cbInt);
	Handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_Count, 0, &cbInt);
	Handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_StartTime, 0, &cbInt);
	Handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_EndTime, 0, &cbInt);
	Handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_State, 0, &cbInt);
	const SQLRETURN ret = Handler.ExecDirect("{ call usp_update_bargainsale_item( ?, ?, ?, ?, ?, ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cbargainsaleitemupdateadbwork.cpp", 0x35, NULL);
		m_Result = BARGAINSALE_ADB_ERROR;
		return false;
	}
	m_Result = BARGAINSALE_ADB_SUCCESS;
	return true;
}

// OFFSET: 0x006C4B89
// FUNCTION: fn_17778
CBargainSaleItemDeleteADBWork::CBargainSaleItemDeleteADBWork()
	: NAsyncDBWork(TYPE_DELETE_BARGAIN_SALE), m_ITID(0), m_Result(BARGAINSALE_ADB_ERROR)
{
}

// OFFSET: 0x006C4BC2
// FUNCTION: fn_17779
CBargainSaleItemDeleteADBWork::~CBargainSaleItemDeleteADBWork()
{
}

// 0x63ff97 (one body with the select's)
// OFFSET: 0x006C4496
// FUNCTION: fn_17768
void CBargainSaleItemDeleteADBWork::Init(const ITEMID in_ITID)
{
	this->NAsyncDBWork::Init(in_ITID);
	m_ITID = in_ITID;
}

// 0x63f817
// OFFSET: 0x006C4C26
// FUNCTION: fn_17781
bool CBargainSaleItemDeleteADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, BARGAINSALE_C_ITID, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_ITID, 0, &cbInt);
	const SQLRETURN ret = Handler.ExecDirect("{ call usp_delete_bargainsale_item( ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cbargainsaleitemdeleteadbwork.cpp", 0x27, NULL);
		m_Result = BARGAINSALE_ADB_ERROR;
		return false;
	}
	m_Result = BARGAINSALE_ADB_SUCCESS;
	return true;
}

// OFFSET: 0x006C4E5E
// FUNCTION: fn_17786
CBargainSaleItemInitADBWork::CBargainSaleItemInitADBWork()
	: NAsyncDBWork(TYPE_INIT_BARGAIN_SALE), m_Result(BARGAINSALE_ADB_ERROR)
{
}

// OFFSET: 0x006C4EA1
// FUNCTION: fn_17787
CBargainSaleItemInitADBWork::~CBargainSaleItemInitADBWork()
{
}

// 0x63f981
// OFFSET: 0x006C50A0
// FUNCTION: fn_17790
void CBargainSaleItemInitADBWork::Init()
{
	this->NAsyncDBWork::Init(timeGetTime());
}

// 0x63f98c
// OFFSET: 0x006C4F17
// FUNCTION: fn_17789
bool CBargainSaleItemInitADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	SQLRETURN ret = Handler.ExecDirect("{ call usp_init_bargainsale_item }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cbargainsaleiteminitadbwork.cpp", 0x23, NULL);
		m_Result = BARGAINSALE_ADB_ERROR;
		return false;
	}

	int ITID = 0;
	int price = 0;
	int count = 0;
	int startTime = 0;
	int endTime = 0;
	int state = 0;
	Handler.BindCol(1, BARGAINSALE_C_ITID, &ITID, 0, &cbInt);
	Handler.BindCol(2, SQL_C_SLONG, &price, 0, &cbInt);
	Handler.BindCol(3, SQL_C_SLONG, &count, 0, &cbInt);
	Handler.BindCol(4, SQL_C_SLONG, &startTime, 0, &cbInt);
	Handler.BindCol(5, SQL_C_SLONG, &endTime, 0, &cbInt);
	Handler.BindCol(6, SQL_C_SLONG, &state, 0, &cbInt);
	for (;;)
	{
		ret = Handler.Fetch();
		if (SQL_NO_DATA == ret)
			break;
		if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cbargainsaleiteminitadbwork.cpp", 0x3b, NULL);
			m_Result = BARGAINSALE_ADB_ERROR;
			return false;
		}
		const BARGAIN_SALE_DBITEM item((ITEMID)ITID, price, count, startTime, endTime, state);
		m_List.push_back(item);
	}
	m_Result = BARGAINSALE_ADB_SUCCESS;
	return true;
}

// OFFSET: 0x006C52D4
// FUNCTION: fn_17796
CBargainSaleItemSelectADBWork::CBargainSaleItemSelectADBWork()
	: NAsyncDBWork(TYPE_SELECT_BARGAIN_SALE), m_ITID(0), m_Price(0), m_Count(0), m_StartTime(0), m_EndTime(0), m_State(0),
	  m_Result(BARGAINSALE_ADB_ERROR)
{
}

// OFFSET: 0x006C531C
// FUNCTION: fn_17797
CBargainSaleItemSelectADBWork::~CBargainSaleItemSelectADBWork()
{
}

// 0x63ff97: the numbers of the object's last use stay when the query finds no row
// FOLDED: fn_17768
void CBargainSaleItemSelectADBWork::Init(const ITEMID in_ITID)
{
	this->NAsyncDBWork::Init(in_ITID);
	m_ITID = in_ITID;
}

// 0x63ffa8
// OFFSET: 0x006C5380
// FUNCTION: fn_17799
bool CBargainSaleItemSelectADBWork::ExecQuery(NODBCCtrl& in_ODBCCtrl)
{
	NODBCHandler Handler(in_ODBCCtrl);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, BARGAINSALE_C_ITID, SQL_INTEGER, 0, 0, (SQLPOINTER)&m_ITID, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{ call usp_select_bargainsale_item( ? ) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cbargainsaleitemselectadbwork.cpp", 0x2b, NULL);
		m_Result = BARGAINSALE_ADB_ERROR;
		return false;
	}
	Handler.BindCol(1, SQL_C_SLONG, &m_Price, 0, &cbInt);
	Handler.BindCol(2, SQL_C_SLONG, &m_Count, 0, &cbInt);
	Handler.BindCol(3, SQL_C_SLONG, &m_StartTime, 0, &cbInt);
	Handler.BindCol(4, SQL_C_SLONG, &m_EndTime, 0, &cbInt);
	Handler.BindCol(5, SQL_C_SLONG, &m_State, 0, &cbInt);
	ret = Handler.Fetch();
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret && SQL_NO_DATA != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\asyncdbwork\\cbargainsaleitemselectadbwork.cpp", 0x3a, NULL);
		m_Result = BARGAINSALE_ADB_ERROR;
		return false;
	}
	m_Result = BARGAINSALE_ADB_SUCCESS;
	return true;
}

// 0x6433c2: the GM's answer; the inter server tells every zone to read the new item
// OFFSET: 0x006D01A0
// FUNCTION: fn_18083
void NAsyncDBMgr::ProcessDBWork_INSERT_BARGAINSALE_ITEM(CBargainSaleItemInsertADBWork* const in_cpWork)
{
	CPC* cpPC = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_cpWork->m_AID, PC_TYPE);
	if (NULL == cpPC)
		return;
	cpPC->ResetEffective(EFST_NOACTION_WAIT, cpPC->GetAccountID());
	struct { short PacketType; short result; } packet = { 0 };  // ZC_ACK_APPLY_BARGAIN_SALE_ITEM
	packet.PacketType = 0x9af;
	if (BARGAINSALE_ADB_SUCCESS == in_cpWork->m_Result)
	{
		PACKET_ZI_BARGAIN_SALE_ITEM relay = { 0 };
		relay.PacketType = 0x2abd;
		relay.ITID = in_cpWork->m_ITID;
		CCharacterMgr::GetObj()->SendToIServer(sizeof(relay), (const char*)&relay);
		packet.result = 0;
		cpPC->Send(sizeof(packet), (const char*)&packet);
	}
	else
	{
		packet.result = 1;
		cpPC->Send(sizeof(packet), (const char*)&packet);
	}
}

// 0x643367
void NAsyncDBMgr::AddBargainSaleItems(CBargainSaleItemInitADBWork* const in_cpWork)
{
	std::vector<BARGAIN_SALE_ITEM> List;
	const std::vector<BARGAIN_SALE_DBITEM> rows = in_cpWork->GetItemList();
	for (std::vector<BARGAIN_SALE_DBITEM>::const_iterator it = rows.begin(); it != rows.end(); ++it)
	{
		const BARGAIN_SALE_ITEM item(it->ITID, it->price, it->count, it->startTime, it->endTime, it->state);
		List.push_back(item);
	}
	const std::vector<BARGAIN_SALE_ITEM> copied = List;
	for (std::vector<BARGAIN_SALE_ITEM>::const_iterator it = copied.begin(); it != copied.end(); ++it)
		CCashBargainSaleMgr::GetObj()->Add(it->ITID, it->price, it->count, it->startTime, it->endTime);
}

// not in the unit of CCashBargainSaleMgr, which calls it
// FOLDED: fn_00591
BARGAIN_SALE_ITEM::~BARGAIN_SALE_ITEM()
{
}
