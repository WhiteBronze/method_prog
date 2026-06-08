#include "xorshift.h"

ModifiedXorshift::ModifiedXorshift(uint64_t seed1, uint64_t seed2)
    : s0(seed1), s1(seed2)
{
    if (s0 == 0) s0 = 1;
    if (s1 == 0) s1 = 1;
}

uint64_t ModifiedXorshift::next() {
    uint64_t t = s0;
    const uint64_t s = s1;
    s0 = s;
    t ^= t << 23;
    t ^= t >> 17;
    t ^= s ^ (s >> 26);
    s1 = t;
    uint64_t result = t + s;

    result ^= result >> 32;
    result *= 0xbea225f9eb34556dULL;
    result ^= result >> 29;
    result *= 0x94d049bb133111ebULL;
    result ^= result >> 32;
    return result;
}

uint64_t ModifiedXorshift::nextRange(uint64_t range) {
    return next() % range;
}
