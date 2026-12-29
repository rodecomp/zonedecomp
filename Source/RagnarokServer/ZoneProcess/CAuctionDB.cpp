// The queries use CODBC's own statement handle. Their callers are the real CAuctionCtrl's (CAuctionCtrl.cpp), each on
// its m_AuctionDB, so `this` comes in a register or on the stack as LTCG chose for each.
#include "CAuctionDB.h"
#include "AegisChanges.h"
