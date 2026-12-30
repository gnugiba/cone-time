#include <chrono>
#include <conio.h>
#include <cstdint>
#include <iostream>
#include <thread>
#include "csv_export.h"
#include "timer.h"

namespace {

// Seconds. Short for testing; use 30 * 60, 5 * 60, 10 * 60 later.
constexpr std::uint32_t kFocus = 10;
constexpr std::uint32_t kShortBreak = 3;
constexpr std::uint32_t kLongBreak = 5;

// Returns false if the user quits
bool run(conetime::Timer& timer, const char* label, bool is_focus) {
    timer.start();
    while (!timer.finished()) {
        if (_kbhit()) {
            const int key = _getch();
            if (key == 'q' || key == 'Q') return false;
            if (key == 'r' || key == 'R') {
                if (!is_focus) break;  // R skips a break
                timer.start();         // R restarts focus
            }
        }
        std::cout << '\r' << label << ": " << (timer.remaining_ms() + 999) / 1000
                  << " s   " << std::flush;
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    std::cout << '\n';
    return true;
}

void save(const char* path, const conetime::ConeTime& record) {
    if (!conetime::append_csv(path, record)) {
        std::cerr << "Could not save to " << path << '\n';
    }
}

}

int main() {
    while (true) {
        std::cout << "Sessions today: " << conetime::count_today("sessions.csv")
                  << "\nBreaks today:   " << conetime::count_today("breaks.csv")
                  << "\nEnter to focus, Q to quit\n";

        int key = 0;
        do {
            key = _getch();
        } while (key != '\r' && key != 'q' && key != 'Q');
        if (key != '\r') break;

        conetime::Timer focus(kFocus * 1000);
        if (!run(focus, "Focus", true)) break;
        save("sessions.csv", focus.result());

        const int done = conetime::count_today("sessions.csv");
        const bool is_long = done > 0 && done % 4 == 0;
        conetime::Timer rest((is_long ? kLongBreak : kShortBreak) * 1000);
        if (!run(rest, "Break", false)) break;
        if (rest.finished()) save("breaks.csv", rest.result());
    }
}
