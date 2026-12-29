// CPVP2MapRes (PVP2MapRes.cpp): a PvP map with a ranking of its players by their points, Gravity's text of 2005.
// The 2013 zone's PDB still declares every member of it, but nothing makes the map type any more, so the linker drops all of its
// own code (/OPT:REF). What the exe keeps of the unit is the template code it instantiated first, in module order
// (CMemoryMgr<WINPOINT>, list<WINPOINT*>, map<unsigned long, WINPOINT*>), which CMapPropertyCountPK uses, having taken over the
// same members; and the class is the second user that keeps those helpers calls in CMapPropertyCountPK's functions.

#include "../../RagnarokServer/ZoneProcess/PVP2MapRes.cpp"
