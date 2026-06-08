#pragma once
#include <cstdint>

// ГПСЧ 2: Модифицированный Xorshift128+
// Модификация: нелинейный финалайзер MX3 после стандартного шага xorshift128+ - улучшает распределение бит
class ModifiedXorshift {
public:
    uint64_t s0, s1;

    explicit ModifiedXorshift(uint64_t seed1 = 987654321ULL,
        uint64_t seed2 = 123456789ULL);

    // Возвращает следующее сырое 64-битное число
    uint64_t next();

    // Возвращает число в диапазоне [0, range)
    uint64_t nextRange(uint64_t range);
};
