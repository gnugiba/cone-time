#include "timer.h"

#include <chrono>
#include <thread>

namespace conetime {

Timer::Timer(std::uint32_t target_duration_ms)
    : target_duration_ms_(target_duration_ms) {}

ConeTime Timer::run_timer() {
    using namespace std::chrono;

    auto epoch_now = [] {
        return static_cast<std::int64_t>(
            duration_cast<seconds>(system_clock::now().time_since_epoch()).count());
    };

    const auto start_epoch = epoch_now();
    const auto begin = steady_clock::now();

    std::this_thread::sleep_until(begin + milliseconds(target_duration_ms_));

    const auto elapsed = duration_cast<milliseconds>(steady_clock::now() - begin);
    return ConeTime(start_epoch, epoch_now(),
                    static_cast<std::uint32_t>(elapsed.count()));
}

}
