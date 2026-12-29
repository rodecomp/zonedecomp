// The last packet dispatch and async DB message before a crash, written to StackDump.txt by the unhandled
// exception handler (CUnhandledExceptionZsvrLog.cpp, base build PDB). Parameter names are ours.
#pragma once

void SetDispatchPacketLog(unsigned int in_AID, unsigned int in_GID, int in_Header);
void SetNAsyncDBMgrLog(unsigned int in_AID, unsigned int in_Type, int in_GID);
void UnhandledExceptionZsvrLogOutput();
