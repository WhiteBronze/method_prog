#include "lcg.h"

ModifiedLCG::ModifiedLCG(uint64_t seed) : state(seed) {}

uint64_t ModifiedLCG::next() {
    
    state = A1 * state + C1;
    state = A2 * state + C2;

    state ^= (state >> 17);
    state ^= (state << 31);
    state ^= (state >> 8);
    return state;
}

uint64_t ModifiedLCG::nextRange(uint64_t range) {
    return next() % range;
}
