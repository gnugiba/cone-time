#include <cstdint>
#include <iostream>
#include <chrono>
#include <conio.h>
#include <thread>
#include "timer.h"
#include "csv_export.h"

int main() {
    std::cout << "Input desired seconds to wait : ";

    int sched_time = 0;
    if (!(std::cin >> sched_time) || sched_time <= 0 || sched_time > 86400) {
        std::cerr << "Please enter 1 to 86400 seconds.\n";
        return 1;
    }

    std::cout << "Task started... waiting for " << sched_time << " seconds.\n";

    conetime::Timer timer(static_cast<std::uint32_t>(sched_time) * 1000u);
	std::cout << "Press R to reset, Q to quit.\n";
    timer.start();

    while (!timer.finished()) {
        if (_kbhit()) {
            const int key = _getch();
            if (key == 'r' || key == 'R') timer.start();
            if (key == 'q' || key == 'Q') return 0;  // not saved
        }
        std::cout << "\rTime left: " << (timer.remaining_ms() + 999) / 1000
                  << " s   " << std::flush;
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    std::cout << '\n';

    const conetime::ConeTime result = timer.result();

    std::cout << "Task finished.\n"
              << "start_epoch : " << result.start_epoch() << '\n'
              << "end_epoch   : " << result.end_epoch() << '\n'
              << "duration_ms : " << result.duration_ms() << '\n';

    if (!conetime::append_csv("sessions.csv", result)) {
        std::cerr << "Could not save the session.\n";
        return 1;
    }
}
