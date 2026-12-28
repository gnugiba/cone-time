#pragma once

#include <cstdint>

namespace conetime {

// Start and end are UTC epoch seconds
class ConeTime {
public:
    ConeTime(std::int64_t start, std::int64_t end, std::uint32_t duration)
        : start_epoch_s_(start), end_epoch_s_(end), duration_ms_(duration) {}

    // Getters
    [[nodiscard]] std::int64_t start_epoch() const { return start_epoch_s_; }
    [[nodiscard]] std::int64_t end_epoch() const { return end_epoch_s_; }
    [[nodiscard]] std::uint32_t duration_ms() const { return duration_ms_; }

    // Setters
    void set_start_epoch(std::int64_t start) { start_epoch_s_ = start; }
    void set_end_epoch(std::int64_t end) { end_epoch_s_ = end; }
    void set_duration_ms(std::uint32_t duration) { duration_ms_ = duration; }

private:
    std::int64_t start_epoch_s_;
    std::int64_t end_epoch_s_;
    std::uint32_t duration_ms_;
};

}
