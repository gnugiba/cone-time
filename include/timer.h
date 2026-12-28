#pragma once

#include <cstdint>
#include "conetime.h"

namespace conetime {

class Timer {
public:
    explicit Timer(std::uint32_t target_duration_ms);
    ConeTime run_timer();

    [[nodiscard]] std::uint32_t target_duration_ms() const { return target_duration_ms_; }
    void set_target_duration_ms(std::uint32_t duration) { target_duration_ms_ = duration; }

private:
    std::uint32_t target_duration_ms_;
};

}
