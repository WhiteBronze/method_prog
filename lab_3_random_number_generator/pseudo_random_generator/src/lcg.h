#pragma once
#include <cstdint>

class ModifiedLCG {
public:
    uint64_t state;

    static constexpr uint64_t A1 = 6364136223846793005ULL;
    static constexpr uint64_t C1 = 1442695040888963407ULL;
    static constexpr uint64_t A2 = 2862933555777941757ULL;
    static constexpr uint64_t C2 = 3037000493ULL;

    explicit ModifiedLCG(uint64_t seed = 12345ULL);
    uint64_t next();
    uint64_t nextRange(uint64_t range);
};
