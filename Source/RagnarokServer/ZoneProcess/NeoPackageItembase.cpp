// LTCG passes Box's constructor `this` on the stack (map<string, Box>::operator[]'s temporary) and GetBox's in eax.
#include "NeoPackageItembase.h"

namespace
{
	class CBoxIDGernator
	{
		unsigned int m_BoxID;
public:
		CBoxIDGernator() : m_BoxID(0) {}
		~CBoxIDGernator() {}
		unsigned int operator()() { return ++m_BoxID; }
	};

	CBoxIDGernator BoxIDGernator;
}

// OFFSET: 0x006A8ED6
// FUNCTION: fn_17194
NEO_PACKAGEITEM::Box::Box()
	: BoxID(BoxIDGernator())
{
}

// OFFSET: 0x006A8F09
// FUNCTION: fn_17195
std::pair<std::string, NEO_PACKAGEITEM::Box*> NEO_PACKAGEITEM::Package::FindBox(unsigned int in_BoxID)
{
	for (std::map<std::string, Box>::iterator iter = BoxList.begin(); iter != BoxList.end(); ++iter)
	{
		if (iter->second.BoxID == in_BoxID)
			return std::make_pair(iter->first, &iter->second);
	}
	return std::make_pair("", (Box*)NULL);
}

// OFFSET: 0x006A8F86
// FUNCTION: fn_17196
void NEO_PACKAGEITEM::Package::ResetGiftNumber()
{
	for (std::map<std::string, Box>::iterator box = BoxList.begin(); box != BoxList.end(); ++box)
	{
		box->second.Gift_Number = 0;
		for (std::vector<InItem>::iterator item = box->second.ItemList.begin(); item != box->second.ItemList.end(); ++item)
			item->Gift_Number = 0;
	}
}
