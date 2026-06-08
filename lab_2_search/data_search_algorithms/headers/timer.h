#pragma once
/**
 * @file timer.h
 * @brief Простой таймер на основе std::chrono.
 */

#include <chrono>

/**
 * @class Timer
 * @brief Таймер для замера времени выполнения операций.
 */
class Timer {
public:
    /** @brief Запускает таймер при создании объекта. */
    Timer() : start_(std::chrono::high_resolution_clock::now()) {}

    /** @brief Перезапускает таймер. */
    void reset() { start_ = std::chrono::high_resolution_clock::now(); }

    /** @brief Возвращает прошедшее время в миллисекундах. */
    double elapsed_ms() const {
        auto end = std::chrono::high_resolution_clock::now();
        return std::chrono::duration<double, std::milli>(end - start_).count();
    }

    /** @brief Возвращает прошедшее время в микросекундах. */
    double elapsed_us() const {
        auto end = std::chrono::high_resolution_clock::now();
        return std::chrono::duration<double, std::micro>(end - start_).count();
    }

private:
    std::chrono::high_resolution_clock::time_point start_; ///< Момент старта
};
