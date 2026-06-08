#pragma once
#include <cstdint>

class ModifiedLFG {
public:
    static constexpr int P = 55;
    static constexpr int Q = 24;

    uint64_t table[P];
    int idx;

    explicit ModifiedLFG(uint64_t seed = 777777777ULL);
    uint64_t next();
    uint64_t nextRange(uint64_t range);
};
