// LTCG passes `this` in eax to Free and Alloc and on the stack to the constructor, and folds in the one range
// CreateInstance is called with (CProcessMgr's ZsvrStartup2st: 50001 to 99999).
#include <new>
#include "CStaticNPCAIDGenerator.h"
#include "NCriticalErrorLog.h"
#include "AegisChanges.h"

