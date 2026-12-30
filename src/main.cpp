#include <cctype>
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

bool run(conetime::Timer& timer, const char* label, bool is_focus);

int read_key() {
    return std::tolower(_getch());
}

void save(const char* path, const conetime::ConeTime& record) {
    if (!conetime::append_csv(path, record)) {
        std::cerr << "Could not save to " << path << '\n';
    }
}

// Only a finished break is counted. Returns false if the user quits
bool take_break(bool is_long) {
    conetime::Timer rest((is_long ? kLongBreak : kShortBreak) * 1000);
    if (!run(rest, is_long ? "Long break" : "Short break", false)) return false;
    if (rest.finished()) {
        save(is_long ? "long_breaks.csv" : "short_breaks.csv", rest.result());
    }
    return true;
}

// Returns false if the user quits
bool run(conetime::Timer& timer, const char* label, bool is_focus) {
    const char* options = is_focus ? "[B] short  [L] long  [R] reset  [Q] quit"
                                   : "[R] skip  [Q] quit";
    timer.start();
    while (!timer.finished()) {
        if (_kbhit()) {
            const int key = read_key();
            if (key == 'q') return false;
            if (key == 'r') {
                if (!is_focus) break;
                timer.start();
            }
            if (is_focus && (key == 'b' || key == 'l')) {
                timer.pause();
                std::cout << '\n';
                if (!take_break(key == 'l')) return false;

                std::cout << "[C] continue  [R] reset  [Q] quit\n";
                int choice = 0;
                do {
                    choice = read_key();
                } while (choice != 'c' && choice != 'r' && choice != 'q');

                if (choice == 'q') return false;
                if (choice == 'r') timer.start();
                else timer.resume();
            }
        }
        std::cout << '\r' << label << ": " << (timer.remaining_ms() + 999) / 1000
                  << " s  " << options << "   " << std::flush;
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    std::cout << '\n';
    return true;
}

void show_profile() {
    std::cout << "\nSessions today:     " << conetime::count_today("sessions.csv")
              << "\nShort breaks today: " << conetime::count_today("short_breaks.csv")
              << "\nLong breaks today:  " << conetime::count_today("long_breaks.csv")
              << "\n[Enter] focus  [B] short break  [L] long break  [Q] quit\n";
}

}

int main() {
    while (true) {
        show_profile();

        int key = 0;
        do {
            key = read_key();
        } while (key != '\r' && key != 'b' && key != 'l' && key != 'q');

        if (key == 'q') break;
        if (key == 'b' || key == 'l') {
            if (!take_break(key == 'l')) break;
            continue;
        }

        conetime::Timer focus(kFocus * 1000);
        if (!run(focus, "Focus", true)) break;
        save("sessions.csv", focus.result());

        const int done = conetime::count_today("sessions.csv");
        std::cout << "Session complete! Suggested: "
                  << (done % 4 == 0 ? "long break (L)" : "short break (B)") << '\n';
    }
}
