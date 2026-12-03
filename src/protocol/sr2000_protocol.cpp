#include "sr2000_protocol.h"

const char* SR2000Protocol::CMD_LON  = "LON\r";
const char* SR2000Protocol::CMD_LOFF = "LOFF\r";

SR2000Protocol::ParseResult SR2000Protocol::parseResponse(const String &response, const char* expectedCmd) {
    if (response.length() == 0) return PARSE_INCOMPLETE;

    // Keyence SR-2000 biasanya mengembalikan ACK "OK" atau echo command; error biasanya "ER..."
    if (response.indexOf("ER") != -1) return PARSE_ERROR;
    if (response.indexOf("OK") != -1) return PARSE_OK;

    String expected = String(expectedCmd ? expectedCmd : "");
    expected.trim();
    if (expected.length() > 0 && response.indexOf(expected) != -1) return PARSE_OK;

    // shortcut: protokol SR-2000 bisa bervariasi; response tak dikenal dianggap error agar tidak false-success.
    return PARSE_ERROR;
}