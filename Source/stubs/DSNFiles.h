// Stand-in for the header (not identified yet) that defines the zone's ODBC file DSN names: `const` arrays, so each
// unit that includes it has its own copy (the base build's PDB has them as the LTCG module's statics, e.g.
// SCRIPT_DSN_FILE). Only what the rebuilt units use.
#pragma once

const char SCRIPT_DSN_FILE[] = "script.dsn";
const char CHARACTER_DSN_FILE[] = "character.dsn";
const char CASHSHOT_DSN_FILE[] = "cashshop.dsn";
