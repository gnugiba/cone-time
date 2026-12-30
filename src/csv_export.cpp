#include "csv_export.h"

#include <ctime>
#include <filesystem>
#include <fstream>
#include <sstream>

namespace conetime {

bool append_csv(const std::string& path, const ConeTime& session) {
    const bool is_new = !std::filesystem::exists(path);

    std::ofstream out(path, std::ios::app);
    if (!out) return false;

    if (is_new) out << "start_epoch,end_epoch,duration_ms\n";
    out << session.start_epoch() << ',' << session.end_epoch() << ','
        << session.duration_ms() << '\n';
    out.flush();
    return out.good();
}

int count_today(const std::string& path) {
    const std::time_t now = std::time(nullptr);
    const std::tm today = *std::localtime(&now);

    std::ifstream in(path);
    std::string line;
    int count = 0;

    while (std::getline(in, line)) {
        std::istringstream row(line);
        std::int64_t start = 0;
        if (!(row >> start)) continue;  // skips the header

        const auto time = static_cast<std::time_t>(start);
        const std::tm day = *std::localtime(&time);
        if (day.tm_year == today.tm_year && day.tm_yday == today.tm_yday) {
            ++count;
        }
    }
    return count;
}

}
