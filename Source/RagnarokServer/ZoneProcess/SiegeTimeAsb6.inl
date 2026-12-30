// ASB6 only (AEGIS_ASB6_LOGIC), included by AgitMapRes.cpp: CSiegeTime and CSiegeMgr (SiegeTimeAsb6.h), ASB6
// 0x67bc16-0x67c242.
CSiegeMgr* CSiegeMgr::m_cpSelf = NULL;

// OFFSET: 0x0074A939
// FUNCTION: fn_21434
CSiegeTime::CSiegeTime(int in_period, int in_seconds, const int* in_wait, const int* in_isDay, const int* in_next, const int* in_hour)
{
	m_period = in_period;
	m_seconds = in_seconds;
	memset(m_wait, 0, sizeof(m_wait));
	memcpy_s(m_wait, sizeof(m_wait), in_wait, sizeof(m_wait));
	memset(m_isDay, 0, sizeof(m_isDay));
	memcpy_s(m_isDay, sizeof(m_isDay), in_isDay, sizeof(m_isDay));
	memset(m_next, 0, sizeof(m_next));
	memcpy_s(m_next, sizeof(m_next), in_next, sizeof(m_next));
	memset(m_hour, 0, sizeof(m_hour));
	memcpy_s(m_hour, sizeof(m_hour), in_hour, sizeof(m_hour));
}

// OFFSET: 0x0074AA29
// FUNCTION: fn_21436
bool CSiegeTime::IsSiege() const
{
	time_t now = GetServerTime();
	struct tm* t = localtime(&now);
	if (m_isDay[t->tm_wday] == 0)
		return false;
	return t->tm_hour >= m_hour[t->tm_wday] && t->tm_hour < m_period + m_hour[t->tm_wday];
}

// while a siege runs this is its own start
// OFFSET: 0x0074A9C1
// FUNCTION: fn_21435
long CSiegeTime::GetNext() const
{
	time_t now = time(NULL);
	struct tm* t = localtime(&now);
	int h;  // hours, then minutes, then seconds
	if (m_isDay[t->tm_wday] != 0 && t->tm_hour < m_period + m_hour[t->tm_wday])
		h = m_hour[t->tm_wday] - t->tm_hour;
	else
		h = m_hour[m_next[t->tm_wday]] + (m_wait[t->tm_wday] + 1) * 24 - t->tm_hour;
	h *= 60;
	now += 60 - t->tm_sec;
	h -= t->tm_min;
	h *= 60;
	now += h - 60;
	return now;
}

// OFFSET: 0x0074ACBE
// FUNCTION: fn_21441
CSiegeMgr::CSiegeMgr()
{
	m_bOK = false;
	if (Create())
		m_bOK = true;
}

// OFFSET: 0x0074ADCD
// FUNCTION: fn_21445
CSiegeMgr::~CSiegeMgr()
{
}

// FOLDED: fn_00608
bool CSiegeMgr::Create()
{
	return true;
}

// OFFSET: 0x0074B081
// FUNCTION: fn_21447
bool CSiegeMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new(std::nothrow) CSiegeMgr;
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x0074B0F5
// FUNCTION: fn_21448
void CSiegeMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// "SUN19MON21" style text: 5 chars per entry (3-letter day, 2-digit hour). A kind is set once; a second call for it
// returns false.
bool CSiegeMgr::Set(int in_kind, const char* in_str, int in_period)
{
	int n = (int)(strlen(in_str) / 5);
	if (n < 1 || n > 7)
		return false;
	int hours[7] = { 0 };
	int days[7] = { -1, -1, -1, -1, -1, -1, -1 };
	const char* names[7] = { "SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT" };
	for (int d = 0; d < 7; ++d)
	{
		for (int i = 0; i < n; ++i)
		{
			const char* p = in_str + i * 5;
			if (memcmp(p, names[d], 3) == 0)
			{
				days[i] = d;
				char tmp[3] = { 0 };
				tmp[0] = p[3];
				tmp[1] = p[4];
				hours[i] = atoi(tmp);
			}
		}
	}
	for (int i = 0; i < n; ++i)
	{
		if (days[i] == -1 || hours[i] < 0 || hours[i] >= 24)
			return false;
	}
	int hour[7] = { 0 };
	for (int i = 0; i < n; ++i)
		hour[days[i]] = hours[i];
	int isDay[7] = { 0 };
	for (int i = 0; i < n; ++i)
		isDay[days[i]] = 1;
	int pos = days[0];
	int next[7] = { 0 };
	int wait[7] = { 0 };
	for (int i = 0; i < n; ++i)
	{
		int nextDay = (i != n - 1) ? days[i + 1] : days[0];
		int gap = nextDay - days[i];
		if (gap <= 0)
			gap += 7;
		while (gap > 0)
		{
			--gap;
			next[pos] = nextDay;
			wait[pos] = gap;
			pos = (pos + 1) % 7;
		}
	}
	return m_map.insert(std::map<int, CSiegeTime>::value_type(in_kind, CSiegeTime(in_period, in_period * 3600, wait, isDay, next, hour))).second;
}

// OFFSET: 0x0074B17F
// FUNCTION: fn_21451
bool CSiegeMgr::IsSiege(int in_kind)
{
	std::map<int, CSiegeTime>::iterator it = m_map.find(in_kind);
	if (it != m_map.end())
		return it->second.IsSiege();
	return false;
}

// OFFSET: 0x0074B14A
// FUNCTION: fn_21450
long CSiegeMgr::GetNext(int in_kind)
{
	std::map<int, CSiegeTime>::iterator it = m_map.find(in_kind);
	if (it != m_map.end())
		return it->second.GetNext();
	return 0;
}

// the siege's length in seconds
// OFFSET: 0x0074B11A
// FUNCTION: fn_21449
int CSiegeMgr::GetSeconds(int in_kind)
{
	std::map<int, CSiegeTime>::iterator it = m_map.find(in_kind);
	return it != m_map.end() ? it->second.GetSeconds() : 0;
}

// FOLDED: fn_08617
bool CSiegeMgr::IsExist(int in_kind) const
{
	std::map<int, CSiegeTime>::const_iterator it = m_map.find(in_kind);
	return it != m_map.end();
}
