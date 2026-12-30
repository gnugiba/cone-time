#include "timer.h"

namespace conetime {

namespace {
std::int64_t epoch_now() {
    using namespace std::chrono;
    return duration_cast<seconds>(system_clock::now().time_since_epoch()).count();
}
}

Timer::Timer(std::uint32_t target_duration_ms)
    : target_duration_ms_(target_duration_ms) {}

void Timer::start() {
    start_epoch_ = epoch_now();
    banked_ = std::chrono::milliseconds{0};
    begin_ = std::chrono::steady_clock::now();
    running_ = true;
}

void Timer::pause() {
    if (!running_) return;
    banked_ = std::chrono::milliseconds{elapsed_ms()};
    running_ = false;
}

void Timer::resume() {
    if (running_) return;
    begin_ = std::chrono::steady_clock::now();
    running_ = true;
}

std::uint32_t Timer::elapsed_ms() const {
    using namespace std::chrono;
    auto total = banked_;
    if (running_) total += duration_cast<milliseconds>(steady_clock::now() - begin_);
    return static_cast<std::uint32_t>(total.count());
}

std::uint32_t Timer::remaining_ms() const {
    const auto elapsed = elapsed_ms();
    return elapsed >= target_duration_ms_ ? 0 : target_duration_ms_ - elapsed;
}

ConeTime Timer::result() const {
    return ConeTime(start_epoch_, epoch_now(), elapsed_ms());
}

}
