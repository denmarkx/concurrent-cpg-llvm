#pragma once

#include <cstdint>
enum ClosureRule : uint8_t {
    NONE,
    EXACT,
    CALL_OPERATOR
};

enum class Language : uint8_t {
    UNKNOWN,
    C,
    CXX,
    RUST,
};
