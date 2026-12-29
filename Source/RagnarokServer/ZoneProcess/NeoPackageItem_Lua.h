// NEO_PACKAGEITEM::CNeoPackageItem_Lua: reads the package tables (PackageItem.lua, Number_of_outgoing_item.lua) through
// the Lua functions InsertPackage and SetGiftNumber into CNeoPackageItem. An empty class (base build PDB: 1 byte).
#pragma once

namespace NEO_PACKAGEITEM
{
	class CNeoPackageItem_Lua
	{
	public:
		CNeoPackageItem_Lua();
		~CNeoPackageItem_Lua() {}
		bool Load_PackageItem();
		bool Load_Gift_NumberInfo();
	};
}
