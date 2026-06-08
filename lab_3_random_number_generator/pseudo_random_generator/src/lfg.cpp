#include "lfg.h"

ModifiedLFG::ModifiedLFG(uint64_t seed) : idx(0) {
    uint64_t s = seed;
    for (int i = 0; i < P; ++i) {
        s = 6364136223846793005ULL * s + 1442695040888963407ULL;
        table[i] = s;
    }
}

uint64_t ModifiedLFG::next() {
    int j = (idx + P - Q) % P;
    uint64_t val = table[idx] ^ table[j];

    val ^= val >> 21;
    val ^= val << 35;
    val ^= val >> 4;
    val *= 2685821657736338717ULL;

    table[idx] = val;
    idx = (idx + 1) % P;
    return val;
}

uint64_t ModifiedLFG::nextRange(uint64_t range) {
    return next() % range;
}
