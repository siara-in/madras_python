#pragma once
// madras_key_convert.hpp
// Shared value <-> sortable-key conversion, used by madras_cli and the Python
// bindings. No dependency beyond madras/dv1.

#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <string>
#include "madras/dv1/reader/key_encoder.hpp"

#include "madras/dv1/common.hpp"
#include "madras/dv1/reader/static_table_map.hpp"

namespace madras_cli {

using namespace madras::dv1;

// A literal's text form (as it appeared in SQL, quotes already stripped)
// as a value of a column of type data_type, for the core's lookups
// (lookup_index(), lookup_index_range()), which make the key
inline void LiteralToValue(const std::string &value, char data_type, single_value &out) {
    if (data_type == MST_TEXT || data_type == MST_BIN)
        out.set_text(value.data(), value.size());
    else if (data_type == MST_DECV || (data_type >= MST_DEC0 && data_type <= MST_DEC9))
        out.set_number(strtod(value.c_str(), nullptr), data_type);
    else
        out.set_number((int64_t) strtoll(value.c_str(), nullptr, 10), data_type);
}

// Formats a single column value (already fetched via get_col_val) as text.
inline void AppendColValueText(char data_type, const col_value_ptr &cv, std::string &out) {
    if (cv.length == UINT32_MAX) return; // NULL -> empty field
    switch (data_type) {
        case MST_TEXT:
        case MST_BIN:
            out.append((const char *) cv.u8_ptr, cv.length);
            break;
        case MST_INT:
        case MST_DATE:
            out += std::to_string(*cv.i32_ptr);
            break;
        case MST_BIGINT:
        case MST_TIME: case MST_TIME_TZ:
        case MST_TIMESTAMP: case MST_TIMESTAMP_TZ:
        case MST_TIMESTAMP_MS: case MST_TIMESTAMP_NS:
        case MST_TIMESTAMP_SEC:
            out += std::to_string(*cv.i64_ptr);
            break;
        case MST_DECV:
        case MST_DEC0: case MST_DEC1: case MST_DEC2: case MST_DEC3: case MST_DEC4:
        case MST_DEC5: case MST_DEC6: case MST_DEC7: case MST_DEC8: case MST_DEC9:
            out += std::to_string(*cv.dbl_ptr);
            break;
        default:
            break;
    }
}

} // namespace madras_cli
