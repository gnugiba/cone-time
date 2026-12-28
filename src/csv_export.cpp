#include "csv_export.h"

#include <filesystem>
#include <fstream>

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

}
