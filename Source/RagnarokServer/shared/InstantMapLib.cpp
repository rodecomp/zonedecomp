#include "stdafx.h"
#include "InstantMapLib.h"

namespace InstantMap
{
// OFFSET: 0x0075D9F8
// FUNCTION: fn_22237
string GetPhysicalMapName(const string in_NickName)
{
	if(in_NickName.length() < 9)
		return "";
	if(in_NickName[4] != '@')
		return "";

	return in_NickName.substr(3,in_NickName.length()-3);
};

// OFFSET: 0x0075DA6F
// FUNCTION: fn_22238
bool IsInstantMap(const string in_MapName)
{
	if(in_MapName.length() < 9) return false;
	if(in_MapName[4] != '@') return false;
	return true;
}

};//namespace InstantMap
