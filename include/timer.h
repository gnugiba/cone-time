#pragma once

#include <chrono>
#include <cstdint>
#include "conetime.h"

namespace conetime {

class Timer {
public:
    explicit Timer(std::uint32_t target_duration_ms);

    void start();  // call before the other functions; call again to reset
	void pause();
    void resume();
    [[nodiscard]] std::uint32_t remaining_ms() const;
    [[nodiscard]] bool finished() const { return remaining_ms() == 0; }
    [[nodiscard]] ConeTime result() const;

private:
    [[nodiscard]] std::uint32_t elapsed_ms() const;

    std::uint32_t target_duration_ms_;
    std::chrono::steady_clock::time_point begin_{};
    std::int64_t start_epoch_{0};
	std::chrono::milliseconds banked_{0};
    bool running_{false};
};

}
