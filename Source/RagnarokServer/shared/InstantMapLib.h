// InstantMapLib: the lobby server's copy, as the base build has it: its instant map names are "###@<map>" (the
// lobby's are "#####@<map>", and look the map up in MapResReplace). GetInstantMapName and GetInstantMapFactor, which
// the base build doesn't have, are left out.
#pragma once

#include <string>
using namespace std;

namespace InstantMap
{
	string GetPhysicalMapName(const string in_NickName);
	bool   IsInstantMap(const string in_MapName);

};//namespace InstantMap
